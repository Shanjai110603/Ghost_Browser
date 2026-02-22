#include "../include/whpx_wrapper.h"
#include <WinHvPlatform.h>
#include <Windows.h>
#include <cstring>
#include <iostream>


// Placeholder for VM Manager
// Will be implemented with WHPX integration

int main(int argc, char *argv[]) {
  // Suppress unused parameter warnings
  (void)argc;
  (void)argv;
  std::cout << "GhostBrowser VM Manager v0.1.0" << std::endl;
  std::cout << "===============================" << std::endl;
  std::cout << std::endl;

  // Check if WHPX is available
  WHV_CAPABILITY capability;
  UINT32 writtenSize;
  HRESULT hr = WHvGetCapability(WHvCapabilityCodeHypervisorPresent, &capability,
                                sizeof(capability), &writtenSize);

  if (FAILED(hr)) {
    std::cerr << "Error: Failed to query WHPX capability" << std::endl;
    std::cerr << "HRESULT: 0x" << std::hex << hr << std::endl;
    return 1;
  }

  if (!capability.HypervisorPresent) {
    std::cerr << "Error: Windows Hypervisor Platform (WHPX) is not available"
              << std::endl;
    std::cerr << "Please enable it in Windows Features:" << std::endl;
    std::cerr << "  1. Open 'Turn Windows features on or off'" << std::endl;
    std::cerr << "  2. Check 'Windows Hypervisor Platform'" << std::endl;
    std::cerr << "  3. Restart your computer" << std::endl;
    return 1;
  }

  std::cout << "✓ WHPX is available and enabled" << std::endl;
  std::cout << std::endl;

  // ========================================================================
  // Test 1: Partition Creation
  // ========================================================================
  std::cout << "Test 1: Partition Creation" << std::endl;
  std::cout << "===========================" << std::endl;

  ghost::whpx::Partition partition;

  std::cout << "  Creating partition... ";
  if (!partition.Create()) {
    std::cerr << "Failed!" << std::endl;
    std::cerr << "  Error: " << partition.GetLastError() << std::endl;
    return 1;
  }
  std::cout << "✓" << std::endl;

  std::cout << "  Setting processor count (2)... ";
  if (!partition.SetProcessorCount(2)) {
    std::cerr << "Failed!" << std::endl;
    std::cerr << "  Error: " << partition.GetLastError() << std::endl;
    return 1;
  }
  std::cout << "✓" << std::endl;

  std::cout << "  Validating memory size (2048 MB)... ";
  if (!partition.SetMemorySize(2048)) {
    std::cerr << "Failed!" << std::endl;
    std::cerr << "  Error: " << partition.GetLastError() << std::endl;
    return 1;
  }
  std::cout << "✓" << std::endl;

  std::cout << "  Setting up partition... ";
  if (!partition.Setup()) {
    std::cerr << "Failed!" << std::endl;
    std::cerr << "  Error: " << partition.GetLastError() << std::endl;
    return 1;
  }
  std::cout << "✓" << std::endl;

  std::cout << std::endl;
  std::cout << "✓ Partition created and configured!" << std::endl;
  std::cout << std::endl;

  // ========================================================================
  // Test 2: Virtual CPU Creation
  // ========================================================================
  std::cout << "Test 2: Virtual CPU Creation" << std::endl;
  std::cout << "=============================" << std::endl;

  ghost::whpx::VirtualProcessor vcpu0(partition, 0);
  ghost::whpx::VirtualProcessor vcpu1(partition, 1);

  std::cout << "  Creating vCPU 0... ";
  if (!vcpu0.Create()) {
    std::cerr << "Failed!" << std::endl;
    return 1;
  }
  std::cout << "✓" << std::endl;

  std::cout << "  Creating vCPU 1... ";
  if (!vcpu1.Create()) {
    std::cerr << "Failed!" << std::endl;
    return 1;
  }
  std::cout << "✓" << std::endl;

  std::cout << std::endl;
  std::cout << "✓ Created 2 virtual CPUs!" << std::endl;
  std::cout << std::endl;

  // ========================================================================
  // Test 3: Memory Management
  // ========================================================================
  std::cout << "Test 3: Memory Management" << std::endl;
  std::cout << "=========================" << std::endl;

  ghost::whpx::MemoryManager memMgr(partition);

  // Map 16 MB of guest memory at address 0 (low memory)
  std::cout << "  Mapping 16 MB at guest address 0x0... ";
  UINT64 memSize = 16 * 1024 * 1024; // 16 MB
  if (!memMgr.MapGuestMemory(0x0, memSize)) {
    std::cerr << "Failed!" << std::endl;
    return 1;
  }
  std::cout << "✓" << std::endl;

  // Map 128 MB of guest memory at 1 MB (for kernel)
  std::cout << "  Mapping 128 MB at guest address 0x100000 (1 MB)... ";
  UINT64 kernelMemSize = 128 * 1024 * 1024; // 128 MB
  if (!memMgr.MapGuestMemory(0x100000, kernelMemSize)) {
    std::cerr << "Failed!" << std::endl;
    return 1;
  }
  std::cout << "✓" << std::endl;

  std::cout << std::endl;
  std::cout << "✓ Mapped " << (memSize + kernelMemSize) / (1024 * 1024)
            << " MB of guest memory!" << std::endl;
  std::cout << std::endl;

  // ========================================================================
  // Test 4: Memory Read/Write
  // ========================================================================
  std::cout << "Test 4: Memory Read/Write" << std::endl;
  std::cout << "=========================" << std::endl;

  // Write test pattern to guest memory
  const char *testData = "GhostBrowser VM Manager - WHPX Test";
  std::cout << "  Writing test data to guest memory... ";
  if (!memMgr.WriteGuestMemory(0x100000, testData, strlen(testData) + 1)) {
    std::cerr << "Failed!" << std::endl;
    return 1;
  }
  std::cout << "✓" << std::endl;

  // Read back and verify
  char readBuffer[100] = {0};
  std::cout << "  Reading test data back... ";
  if (!memMgr.ReadGuestMemory(0x100000, readBuffer, strlen(testData) + 1)) {
    std::cerr << "Failed!" << std::endl;
    return 1;
  }
  std::cout << "✓" << std::endl;

  std::cout << "  Verifying data integrity... ";
  if (strcmp(testData, readBuffer) != 0) {
    std::cerr << "Failed!" << std::endl;
    std::cerr << "  Expected: " << testData << std::endl;
    std::cerr << "  Got: " << readBuffer << std::endl;
    return 1;
  }
  std::cout << "✓" << std::endl;

  std::cout << "  Data read: \"" << readBuffer << "\"" << std::endl;

  std::cout << std::endl;
  std::cout << "✓ Memory read/write working perfectly!" << std::endl;
  std::cout << std::endl;

  // ========================================================================
  // Test 5: Register Access
  // ========================================================================
  std::cout << "Test 5: Register Access" << std::endl;
  std::cout << "=======================" << std::endl;

  // Set RIP (instruction pointer) to 0x100000
  WHV_REGISTER_NAME regNames[1] = {WHvX64RegisterRip};
  WHV_REGISTER_VALUE regValues[1] = {};
  regValues[0].Reg64 = 0x100000;

  std::cout << "  Setting RIP register to 0x100000... ";
  if (!vcpu0.SetRegisters(regNames, regValues, 1)) {
    std::cerr << "Failed!" << std::endl;
    return 1;
  }
  std::cout << "✓" << std::endl;

  // Read back RIP
  WHV_REGISTER_VALUE readRegValues[1] = {};
  std::cout << "  Reading RIP register back... ";
  if (!vcpu0.GetRegisters(regNames, readRegValues, 1)) {
    std::cerr << "Failed!" << std::endl;
    return 1;
  }
  std::cout << "✓" << std::endl;

  std::cout << "  Verifying RIP value... ";
  if (readRegValues[0].Reg64 != 0x100000) {
    std::cerr << "Failed!" << std::endl;
    std::cerr << "  Expected: 0x100000" << std::endl;
    std::cerr << "  Got: 0x" << std::hex << readRegValues[0].Reg64 << std::endl;
    return 1;
  }
  std::cout << "✓" << std::endl;

  std::cout << "  RIP = 0x" << std::hex << readRegValues[0].Reg64 << std::dec
            << std::endl;

  std::cout << std::endl;
  std::cout << "✓ Register access working!" << std::endl;
  std::cout << std::endl;

  // ========================================================================
  // Summary
  // ========================================================================
  std::cout << "==========================================" << std::endl;
  std::cout << "✓✓✓ ALL TESTS PASSED! ✓✓✓" << std::endl;
  std::cout << "==========================================" << std::endl;
  std::cout << std::endl;

  std::cout << "Summary:" << std::endl;
  std::cout << "  - Partition: Created and configured" << std::endl;
  std::cout << "  - vCPUs: 2 created successfully" << std::endl;
  std::cout << "  - Memory: " << (memSize + kernelMemSize) / (1024 * 1024)
            << " MB mapped" << std::endl;
  std::cout << "  - Read/Write: Working perfectly" << std::endl;
  std::cout << "  - Registers: Access working" << std::endl;
  std::cout << std::endl;

  // Clean up
  std::cout << "Cleaning up..." << std::endl;
  partition.Destroy();
  std::cout << "✓ Done!" << std::endl;
  std::cout << std::endl;

  std::cout << "VM Manager is ready!" << std::endl;
  std::cout << std::endl;

  std::cout << "Next steps:" << std::endl;
  std::cout << "  1. Implement WHPX partition creation" << std::endl;
  std::cout << "  2. Implement memory management" << std::endl;
  std::cout << "  3. Implement virtual processor handling" << std::endl;
  std::cout << "  4. Load and boot Alpine Linux kernel" << std::endl;
  std::cout << "  5. Integrate gRPC server for launcher communication"
            << std::endl;
  std::cout << std::endl;

  // TODO: Start gRPC server
  // TODO: Wait for VM control commands

  std::cout << "Press Enter to exit..." << std::endl;
  std::cin.get();

  return 0;
}
