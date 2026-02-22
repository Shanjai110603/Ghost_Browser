# VM Manager - WHPX Integration Research

## Overview
The VM Manager is a critical component that provides VM isolation using Windows Hypervisor Platform (WHPX).

## Windows Hypervisor Platform (WHPX)

### What is WHPX?
- Windows 10/11 native virtualization API
- Part of Windows since version 1803 (April 2018)
- Exposes Hyper-V capabilities to userspace applications
- Alternative to VirtualBox, VMware for lightweight VMs
- Used by Android Emulator, QEMU on Windows

### Key Features:
- Direct hardware virtualization (Intel VT-x / AMD-V)
- Memory management and mapping
- Virtual CPU (vCPU) control
- I/O port and MMIO handling
- No GUI overhead - perfect for our use case
- Runs alongside Hyper-V

### API Location:
- Headers: `WinHvPlatform.h`, `WinHvEmulation.h`
- Library: `WinHvPlatform.lib`
- DLL: `WinHvPlatform.dll`

## Architecture Design

```
┌─────────────────────────────────────┐
│      GhostLauncher (Rust)          │
│                                     │
│  ┌─────────────────────────────┐  │
│  │   gRPC Client               │  │
│  └───────────┬─────────────────┘  │
│              │ IPC                 │
└──────────────┼─────────────────────┘
               │
               ▼
┌─────────────────────────────────────┐
│   GhostVMManager.exe (C++)         │
│                                     │
│  ┌─────────────────────────────┐  │
│  │   gRPC Server               │  │
│  │   (VM control API)          │  │
│  └──────────┬──────────────────┘  │
│             │                      │
│  ┌──────────▼──────────────────┐  │
│  │   VM Lifecycle Manager      │  │
│  │   - Create/Destroy          │  │
│  │   - Start/Stop/Suspend      │  │
│  └──────────┬──────────────────┘  │
│             │                      │
│  ┌──────────▼──────────────────┐  │
│  │   WHPX Interface            │  │
│  │   - WHvCreatePartition      │  │
│  │   - WHvSetupPartition       │  │
│  │   - WHvRunVirtualProcessor  │  │
│  └──────────┬──────────────────┘  │
│             │                      │
└─────────────┼───────────────────────┘
              │
              ▼
     ┌────────────────────┐
     │  Windows Hyper-V   │
     │  (Kernel Mode)     │
     └────────────────────┘
```

## Core WHPX Functions We'll Use

###1. Partition Management
```cpp
// Create a VM partition (container for VM)
WHvCreatePartition(&partition);

// Set partition properties
WHvSetPartitionProperty(partition, 
    WHvPartitionPropertyCodeProcessorCount, 
    &processorCount, 
    sizeof(processorCount));

// Setup partition (commits configuration)
WHvSetupPartition(partition);
```

### 2. Memory Management
```cpp
// Map guest physical memory
WHvMapGpaRange(partition,
    sourceAddress,    // Host memory
    guestAddress,     // Guest physical address
    size,
    WHvMapGpaRangeFlagRead | WHvMapGpaRangeFlagWrite | WHvMapGpaRangeFlagExecute);
```

### 3. vCPU (Virtual Processor) Management
```cpp
// Create virtual processor
WHvCreateVirtualProcessor(partition, vpIndex, 0);

// Set initial state (registers, etc.)
WHvSetVirtualProcessorRegisters(partition, vpIndex, ...);

// Run the virtual processor
WHV_RUN_VP_EXIT_CONTEXT exitContext;
WHvRunVirtualProcessor(partition, vpIndex, &exitContext, sizeof(exitContext));
```

### 4. I/O Handling
```cpp
// Handle I/O port access (for devices)
switch (exitContext.ExitReason) {
    case WHvRunVpExitReasonX64IoPortAccess:
        // Handle port I/O
        break;
    case WHvRunVpExitReasonMemoryAccess:
        // Handle MMIO
        break;
}
```

## Minimal VM Requirements

### For Alpine Linux + Chromium:
- **Memory**: 2 GB RAM minimum
- **vCPUs**: 2 virtual processors
- **Disk**: Virtual disk image (qcow2)
- **Devices**: 
  - Framebuffer (display)
  - Keyboard/mouse (input)
  - Network (virtio-net)
  - Disk (virtio-blk)

## Implementation Strategy

### Phase 1: Basic VM Creation (Week 1)
1. Create WHPX partition
2. Allocate memory
3. Load kernel into memory
4. Set up initial CPU state
5. Run VM (bootloader stage)

### Phase 2: Device Emulation (Week 2)
1. Framebuffer device (for display)
2. Keyboard/mouse input
3. Serial console (for debugging)

### Phase 3: Storage & Network (Week 3)
1. Virtio block device (disk)
2. Virtio network device
3. Integration with net-proxy

### Phase 4: Integration (Week 4)
1. gRPC server for VM control
2. Framebuffer streaming to launcher
3. Input event handling from launcher
4. Suspend/resume support

## Code Structure

```
components/vm-manager/
├── CMakeLists.txt           # Build configuration
├── src/
│   ├── main.cpp             # Entry point, gRPC server
│   ├── whpx/
│   │   ├── partition.cpp    # Partition management
│   │   ├── vcpu.cpp         # Virtual CPU handling
│   │   ├── memory.cpp       # Memory management
│   │   └── io.cpp           # I/O handling
│   ├── devices/
│   │   ├── framebuffer.cpp  # Display device
│   │   ├── keyboard.cpp     # Keyboard input
│   │   ├── mouse.cpp        # Mouse input
│   │   ├── virtio_blk.cpp   # Disk device
│   │   └── virtio_net.cpp   # Network device
│   ├── grpc/
│   │   └── vm_service.cpp   # gRPC service implementation
│   └── kernel/
│       └── loader.cpp       # Kernel loading logic
└── include/
    ├── whpx_wrapper.h       # WHPX API wrappers
    ├── vm_manager.h         # Main VM manager class
    └── devices.h            # Device interfaces
```

## Prerequisites for Development

### Windows SDK Components:
- Windows Hypervisor Platform API headers
- Located in Windows SDK (already installed with VS Build Tools)

### Required Libraries:
- `WinHvPlatform.lib` - WHPX API
- `gRPC` (C++) - For IPC
- `Protobuf` (C++) - For message serialization

### Build Tools:
- Visual Studio 2019/2022 or Build Tools
- CMake for build configuration
- vcpkg for dependency management (optional)

## Testing Strategy

### Unit Tests:
- Partition creation/deletion
- Memory allocation/mapping
- vCPU state management

### Integration Tests:
1. Boot a minimal Linux kernel
2. Load Alpine Linux initramfs
3. Mount root filesystem
4. Start init process

### System Tests:
- Full boot to Alpine login
- Network connectivity
- Disk I/O
- Display output
- Input handling

## Security Considerations

1. **Memory Isolation**: Guest cannot access host memory
2. **WHPX Sandbox**: Kernel-enforced isolation
3. **No Shared Memory**: All communication via controlled IPC
4. **Port I/O Filtering**: Only expose necessary devices
5. **Resource Limits**: CPU and memory caps

## Performance Targets

- **Boot Time**: < 5 seconds (Alpine + Chromium)
- **Memory Overhead**: < 100 MB (VM manager process)
- **CPU Usage**: < 5% when idle
- **Framebuffer FPS**: 60 FPS minimum

## Known Challenges

1. **Complex API**: WHPX is low-level, requires deep understanding
2. **Device Emulation**: Implementing virtio devices is non-trivial
3. **Debugging**: Limited debugging tools for VM internals
4. **Documentation**: Sparse official documentation

## Resources

- [WHPX API Reference](https://docs.microsoft.com/en-us/virtualization/api/)
- [Hyper-V Architecture](https://docs.microsoft.com/en-us/virtualization/hyper-v-on-windows/)
- [Android Emulator WHPX Implementation](https://android.googlesource.com/platform/external/qemu/+/refs/heads/emu-master-dev/target/i386/whpx-all.c)
- [Virtio Specification](https://docs.oasis-open.org/virtio/virtio/v1.1/virtio-v1.1.html)

## Next Steps

1. Create C++ project structure
2. Set up CMake build
3. Write minimal WHPX wrapper
4. Test partition creation
5. Load and boot a minimal kernel

---

**Status**: Research complete, ready for implementation
