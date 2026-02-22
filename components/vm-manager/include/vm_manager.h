#pragma once

#include "whpx_wrapper.h"
#include <functional>
#include <memory>
#include <string>


namespace ghost {

/**
 * VM Manager - High-level VM lifecycle management
 */
class VmManager {
public:
  VmManager();
  ~VmManager();

  struct VmConfig {
    UINT32 memoryMB = 2048;
    UINT32 cpuCount = 2;
    UINT32 screenWidth = 1280;
    UINT32 screenHeight = 720;
    std::string diskPath;
    std::string kernelPath;
  };

  enum class VmState { Stopped, Starting, Running, Suspended, Stopping, Error };

  /**
   * Create and start VM with given configuration
   */
  bool StartVm(const VmConfig &config);

  /**
   * Stop the VM
   */
  bool StopVm(bool force = false);

  /**
   * Suspend the VM
   */
  bool SuspendVm();

  /**
   * Resume suspended VM
   */
  bool ResumeVm();

  /**
   * Get current VM state
   */
  VmState GetState() const { return state_; }

  /**
   * Send input event to VM (keyboard/mouse)
   */
  bool SendInput(const void *inputEvent);

  /**
   * Get framebuffer data for display
   */
  bool GetFramebuffer(void *buffer, size_t &size);

  /**
   * Get error message
   */
  std::string GetLastError() const { return lastError_; }

private:
  VmState state_;
  VmConfig config_;
  std::string lastError_;

  // WHPX components
  std::unique_ptr<whpx::Partition> partition_;
  std::unique_ptr<whpx::MemoryManager> memory_;
  std::vector<std::unique_ptr<whpx::VirtualProcessor>> vcpus_;

  // Internal methods
  bool InitializePartition();
  bool LoadKernel();
  bool SetupMemory();
  bool CreateVirtualProcessors();
  void RunVmLoop();
};

} // namespace ghost
