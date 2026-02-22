# VM Manager Component

**Language**: C++20  
**Build System**: CMake  
**Dependencies**: Windows Hypervisor Platform (WHPX), gRPC, Protobuf

## Purpose

The VM Manager is the core component that creates and manages the isolated VM using Windows Hypervisor Platform (WHPX). It provides:

- VM lifecycle management (start, stop, suspend, resume)
- Memory management for guest OS
- Virtual CPU (vCPU) handling
- Device emulation (framebuffer, keyboard, mouse, disk, network)
- gRPC server for IPC with launcher

## Architecture

```
VmManager (main.cpp)
    ├── WHPX Interface
    │   ├── Partition (partition.cpp)
    │   ├── VirtualProcessor (vcpu.cpp)
    │   ├── MemoryManager (memory.cpp)
    │   └── I/O Handler (io.cpp)
    ├── Devices
    │   ├── Framebuffer (framebuffer.cpp)
    │   ├── Keyboard (keyboard.cpp)
    │   ├── Mouse (mouse.cpp)
    │   ├── VirtIO Block (virtio_blk.cpp)
    │   └── VirtIO Network (virtio_net.cpp)
    └── gRPC Service (vm_service.cpp)
```

## Prerequisites

### Windows Features
Enable Windows Hypervisor Platform:
1. Open "Turn Windows features on or off"
2. Check "Windows Hypervisor Platform"
3. Restart computer

### Build Tools
- Visual Studio 2019/2022 or Build Tools
- CMake 3.20+
- Windows SDK (for WHPX headers)

### Libraries
- WinHvPlatform.lib (included with Windows SDK)
- gRPC (C++)
- Protobuf (C++)

## Building

```powershell
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..

# Build
cmake --build . --config Release

# Output: build/bin/GhostVMManager.exe
```

## Running

```powershell
# Run VM Manager
.\build\bin\Release\GhostVMManager.exe

# Check WHPX availability
# Will display error if WHPX is not enabled
```

## Implementation Status

- [x] Project structure created
- [x] CMakeLists.txt configured
- [x] WHPX availability check
- [ ] Partition management
- [ ] Memory management  
- [ ] vCPU handling
- [ ] Device emulation
- [ ] Kernel loading
- [ ] gRPC integration

## Next Steps

1. Implement `whpx::Partition` class
2. Implement `whpx::MemoryManager` class  
3. Implement `whpx::VirtualProcessor` class
4. Test creating a basic VM
5. Load and run a minimal kernel

## Resources

- [WHPX API Documentation](https://docs.microsoft.com/en-us/virtualization/api/)
- See `WHPX_RESEARCH.md` for detailed API information
