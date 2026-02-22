#include "../include/whpx_wrapper.h"
#include <iostream>
#include <sstream>

namespace ghost {
namespace whpx {

// ============================================================================
// Partition Implementation
// ============================================================================

Partition::Partition() : partition_(nullptr), isSetup_(false) {}

Partition::~Partition() { Destroy(); }

bool Partition::Create() {
  if (partition_ != nullptr) {
    lastError_ = "Partition already exists";
    return false;
  }

  HRESULT hr = WHvCreatePartition(&partition_);
  if (FAILED(hr)) {
    std::ostringstream oss;
    oss << "WHvCreatePartition failed with HRESULT: 0x" << std::hex << hr;
    lastError_ = oss.str();
    return false;
  }

  return true;
}

bool Partition::SetProcessorCount(UINT32 count) {
  if (partition_ == nullptr) {
    lastError_ = "Partition not created";
    return false;
  }

  if (isSetup_) {
    lastError_ = "Cannot modify partition after setup";
    return false;
  }

  WHV_PARTITION_PROPERTY property = {};
  property.ProcessorCount = count;

  HRESULT hr = WHvSetPartitionProperty(partition_,
                                       WHvPartitionPropertyCodeProcessorCount,
                                       &property, sizeof(property));

  if (FAILED(hr)) {
    std::ostringstream oss;
    oss << "WHvSetPartitionProperty (ProcessorCount) failed: 0x" << std::hex
        << hr;
    lastError_ = oss.str();
    return false;
  }

  return true;
}

bool Partition::SetMemorySize(UINT64 sizeInMB) {
  if (partition_ == nullptr) {
    lastError_ = "Partition not created";
    return false;
  }

  if (isSetup_) {
    lastError_ = "Cannot modify partition after setup";
    return false;
  }

  // WHPX doesn't have a direct "set memory size" property
  // Memory is allocated and mapped via WHvMapGpaRange
  // This is just a validation/tracking method

  if (sizeInMB < 256) {
    lastError_ = "Memory size too small (minimum 256 MB)";
    return false;
  }

  if (sizeInMB > 32768) { // 32 GB max for safety
    lastError_ = "Memory size too large (maximum 32 GB)";
    return false;
  }

  // Memory will be actually allocated in MemoryManager
  return true;
}

bool Partition::Setup() {
  if (partition_ == nullptr) {
    lastError_ = "Partition not created";
    return false;
  }

  if (isSetup_) {
    lastError_ = "Partition already set up";
    return false;
  }

  HRESULT hr = WHvSetupPartition(partition_);
  if (FAILED(hr)) {
    std::ostringstream oss;
    oss << "WHvSetupPartition failed: 0x" << std::hex << hr;
    lastError_ = oss.str();
    return false;
  }

  isSetup_ = true;
  return true;
}

void Partition::Destroy() {
  if (partition_ != nullptr) {
    WHvDeletePartition(partition_);
    partition_ = nullptr;
    isSetup_ = false;
  }
}

// ============================================================================
// VirtualProcessor Implementation
// ============================================================================

VirtualProcessor::VirtualProcessor(Partition &partition, UINT32 index)
    : partition_(partition), index_(index) {
  memset(&exitContext_, 0, sizeof(exitContext_));
}

VirtualProcessor::~VirtualProcessor() {
  // WHPX automatically cleans up vCPUs when partition is deleted
}

bool VirtualProcessor::Create() {
  HRESULT hr = WHvCreateVirtualProcessor(partition_.GetHandle(), index_,
                                         0 // flags (reserved, must be 0)
  );

  if (FAILED(hr)) {
    std::cerr << "WHvCreateVirtualProcessor failed: 0x" << std::hex << hr
              << std::endl;
    return false;
  }

  return true;
}

WHV_RUN_VP_EXIT_REASON VirtualProcessor::Run() {
  HRESULT hr = WHvRunVirtualProcessor(partition_.GetHandle(), index_,
                                      &exitContext_, sizeof(exitContext_));

  if (FAILED(hr)) {
    std::cerr << "WHvRunVirtualProcessor failed: 0x" << std::hex << hr
              << std::endl;
    return WHvRunVpExitReasonNone;
  }

  return exitContext_.ExitReason;
}

bool VirtualProcessor::SetRegisters(const WHV_REGISTER_NAME *names,
                                    const WHV_REGISTER_VALUE *values,
                                    UINT32 count) {
  HRESULT hr = WHvSetVirtualProcessorRegisters(partition_.GetHandle(), index_,
                                               names, count, values);

  if (FAILED(hr)) {
    std::cerr << "WHvSetVirtualProcessorRegisters failed: 0x" << std::hex << hr
              << std::endl;
    return false;
  }

  return true;
}

bool VirtualProcessor::GetRegisters(const WHV_REGISTER_NAME *names,
                                    WHV_REGISTER_VALUE *values, UINT32 count) {
  HRESULT hr = WHvGetVirtualProcessorRegisters(partition_.GetHandle(), index_,
                                               names, count, values);

  if (FAILED(hr)) {
    std::cerr << "WHvGetVirtualProcessorRegisters failed: 0x" << std::hex << hr
              << std::endl;
    return false;
  }

  return true;
}

// ============================================================================
// MemoryManager Implementation
// ============================================================================

MemoryManager::MemoryManager(Partition &partition) : partition_(partition) {}

MemoryManager::~MemoryManager() {
  // Unmap all regions
  for (auto &region : regions_) {
    UnmapGuestMemory(region.guestAddress, region.size);

    // Free host memory
    if (region.hostAddress) {
      VirtualFree(region.hostAddress, 0, MEM_RELEASE);
    }
  }
  regions_.clear();
}

bool MemoryManager::MapGuestMemory(WHV_GUEST_PHYSICAL_ADDRESS guestAddress,
                                   UINT64 size) {
  // Allocate host memory
  void *hostMemory =
      VirtualAlloc(nullptr, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

  if (!hostMemory) {
    std::cerr << "VirtualAlloc failed: " << GetLastError() << std::endl;
    return false;
  }

  // Map to guest physical address
  HRESULT hr =
      WHvMapGpaRange(partition_.GetHandle(), hostMemory, guestAddress, size,
                     WHvMapGpaRangeFlagRead | WHvMapGpaRangeFlagWrite |
                         WHvMapGpaRangeFlagExecute);

  if (FAILED(hr)) {
    std::cerr << "WHvMapGpaRange failed: 0x" << std::hex << hr << std::endl;
    VirtualFree(hostMemory, 0, MEM_RELEASE);
    return false;
  }

  // Track the region
  MemoryRegion region;
  region.hostAddress = hostMemory;
  region.guestAddress = guestAddress;
  region.size = size;
  regions_.push_back(region);

  return true;
}

bool MemoryManager::UnmapGuestMemory(WHV_GUEST_PHYSICAL_ADDRESS guestAddress,
                                     UINT64 size) {
  HRESULT hr = WHvUnmapGpaRange(partition_.GetHandle(), guestAddress, size);

  if (FAILED(hr)) {
    std::cerr << "WHvUnmapGpaRange failed: 0x" << std::hex << hr << std::endl;
    return false;
  }

  return true;
}

bool MemoryManager::WriteGuestMemory(WHV_GUEST_PHYSICAL_ADDRESS guestAddress,
                                     const void *data, size_t size) {
  // Find the region containing this guest address
  for (const auto &region : regions_) {
    if (guestAddress >= region.guestAddress &&
        guestAddress + size <= region.guestAddress + region.size) {
      // Calculate offset into host memory
      UINT64 offset = guestAddress - region.guestAddress;
      void *hostPtr = static_cast<char *>(region.hostAddress) + offset;

      // Copy data
      memcpy(hostPtr, data, size);
      return true;
    }
  }

  std::cerr << "WriteGuestMemory: Address not mapped: 0x" << std::hex
            << guestAddress << std::endl;
  return false;
}

bool MemoryManager::ReadGuestMemory(WHV_GUEST_PHYSICAL_ADDRESS guestAddress,
                                    void *buffer, size_t size) {
  // Find the region containing this guest address
  for (const auto &region : regions_) {
    if (guestAddress >= region.guestAddress &&
        guestAddress + size <= region.guestAddress + region.size) {
      // Calculate offset into host memory
      UINT64 offset = guestAddress - region.guestAddress;
      void *hostPtr = static_cast<char *>(region.hostAddress) + offset;

      // Copy data
      memcpy(buffer, hostPtr, size);
      return true;
    }
  }

  std::cerr << "ReadGuestMemory: Address not mapped: 0x" << std::hex
            << guestAddress << std::endl;
  return false;
}

} // namespace whpx
} // namespace ghost
