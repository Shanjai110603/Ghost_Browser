#pragma once

// Define target architecture for Windows headers
#ifndef _AMD64_
#define _AMD64_
#endif

#define WIN32_LEAN_AND_MEAN
#include <WinHvPlatform.h>
#include <Windows.h>
#include <memory>
#include <string>
#include <vector>

namespace ghost {
namespace whpx {

/**
 * WHPX Partition - Represents a VM instance
 */
class Partition {
public:
  Partition();
  ~Partition();

  // Disable copy
  Partition(const Partition &) = delete;
  Partition &operator=(const Partition &) = delete;

  /**
   * Create a new WHPX partition
   */
  bool Create();

  /**
   * Set number of virtual processors
   */
  bool SetProcessorCount(UINT32 count);

  /**
   * Set memory size in MB
   */
  bool SetMemorySize(UINT64 sizeInMB);

  /**
   * Setup partition (commits configuration)
   */
  bool Setup();

  /**
   * Delete partition
   */
  void Destroy();

  /**
   * Get partition handle
   */
  WHV_PARTITION_HANDLE GetHandle() const { return partition_; }

  /**
   * Get error message
   */
  std::string GetLastError() const { return lastError_; }

private:
  WHV_PARTITION_HANDLE partition_;
  std::string lastError_;
  bool isSetup_;
};

/**
 * Virtual Processor (vCPU)
 */
class VirtualProcessor {
public:
  VirtualProcessor(Partition &partition, UINT32 index);
  ~VirtualProcessor();

  /**
   * Create virtual processor
   */
  bool Create();

  /**
   * Run virtual processor
   * Returns exit reason
   */
  WHV_RUN_VP_EXIT_REASON Run();

  /**
   * Get exit context from last Run()
   */
  const WHV_RUN_VP_EXIT_CONTEXT &GetExitContext() const { return exitContext_; }

  /**
   * Set register values
   */
  bool SetRegisters(const WHV_REGISTER_NAME *names,
                    const WHV_REGISTER_VALUE *values, UINT32 count);

  /**
   * Get register values
   */
  bool GetRegisters(const WHV_REGISTER_NAME *names, WHV_REGISTER_VALUE *values,
                    UINT32 count);

private:
  Partition &partition_;
  UINT32 index_;
  WHV_RUN_VP_EXIT_CONTEXT exitContext_;
};

/**
 * Memory Manager - Handles guest physical memory
 */
class MemoryManager {
public:
  MemoryManager(Partition &partition);
  ~MemoryManager();

  /**
   * Allocate and map guest physical memory
   */
  bool MapGuestMemory(WHV_GUEST_PHYSICAL_ADDRESS guestAddress, UINT64 size);

  /**
   * Unmap guest physical memory
   */
  bool UnmapGuestMemory(WHV_GUEST_PHYSICAL_ADDRESS guestAddress, UINT64 size);

  /**
   * Write data to guest physical memory
   */
  bool WriteGuestMemory(WHV_GUEST_PHYSICAL_ADDRESS guestAddress,
                        const void *data, size_t size);

  /**
   * Read data from guest physical memory
   */
  bool ReadGuestMemory(WHV_GUEST_PHYSICAL_ADDRESS guestAddress, void *buffer,
                       size_t size);

private:
  Partition &partition_;
  // Memory allocation tracking
  struct MemoryRegion {
    void *hostAddress;
    WHV_GUEST_PHYSICAL_ADDRESS guestAddress;
    UINT64 size;
  };
  std::vector<MemoryRegion> regions_;
};

} // namespace whpx
} // namespace ghost
