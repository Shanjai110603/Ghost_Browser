# VM Manager - Build and Test Guide

## Prerequisites

1. **Enable Windows Hypervisor Platform**:
   - Open "Turn Windows features on or off"
   - Check "Windows Hypervisor Platform"
   - Restart computer

2. **Install CMake** (if not already installed):
   ```powershell
   winget install Kitware.CMake
   # Restart terminal after installation
   ```

3. **Install Visual Studio Build Tools** (if needed):
   - Download from Microsoft
   - Or use full Visual Studio 2022

## Building

### Option 1: Using CMake (Command Line)

```powershell
# Navigate to VM Manager directory
cd components\vm-manager

# Configure build
cmake -B build -G "Visual Studio 17 2022"

# Build
cmake --build build --config Debug

# Or build release
cmake --build build --config Release
```

### Option 2: Using Visual Studio

```powershell
# Generate Visual Studio solution
cd components\vm-manager
cmake -B build -G "Visual Studio 17 2022"

# Open in Visual Studio
start build\GhostVMManager.sln

# In Visual Studio: Build → Build Solution (Ctrl+Shift+B)
```

## Running

### Debug Build
```powershell
.\build\bin\Debug\GhostVMManager.exe
```

### Release Build
```powershell
.\build\bin\Release\GhostVMManager.exe
```

## Expected Output

If WHPX is available and working correctly:

```
GhostBrowser VM Manager v0.1.0
===============================

✓ WHPX is available and enabled

Testing WHPX functionality...

  Creating partition... ✓
  Setting processor count (2)... ✓
  Setting memory size (2048 MB)... ✓
  Setting up partition... ✓

✓ Successfully created and configured WHPX partition!

Cleaning up...
✓ Done!

VM Manager is ready!

Next steps:
  1. Implement WHPX partition creation ✓ DONE!
  2. Implement memory management ✓ DONE!
  3. Implement virtual processor handling ✓ DONE!
  4. Load and boot Alpine Linux kernel
  5. Integrate gRPC server for launcher communication
```

## Troubleshooting

### WHPX Not Available

**Error**: "Windows Hypervisor Platform (WHPX) is not available"

**Solution**:
1. Enable "Windows Hypervisor Platform" in Windows Features
2. Restart computer
3. Run VM Manager again

### CMake Not Found

**Error**: "cmake : The term 'cmake' is not recognized"

**Solution**:
```powershell
winget install Kitware.CMake
# Close and reopen terminal
```

### Build Errors

**Error**: WinHvPlatform.h not found

**Solution**:
- Install Windows SDK via Visual Studio Installer
- Update to latest Windows SDK

**Error**: Linker errors (WinHvPlatform.lib)

**Solution**:
- Ensure Windows SDK is up to date
- Check that Windows Hypervisor Platform feature is enabled

### Runtime Errors

**Error**: Partition creation fails (HRESULT: 0x...)

**Common causes**:
1. WHPX not enabled - Check Windows Features
2. Another hypervisor running - Disable VirtualBox/VMware
3. Hyper-V conflicts - Ensure Hyper-V and WHPX can coexist

## Testing

### Manual Test
```powershell
# Run the executable
.\build\bin\Debug\GhostVMManager.exe

# Should see successful partition creation
```

### Automated Test (future)
```powershell
# Will add unit tests later
ctest --test-dir build
```

## Development

### Adding New Features

1. **Add source file**:
   ```cmake
   # In CMakeLists.txt
   set(SOURCES
       src/main.cpp
       src/whpx_wrapper.cpp
       src/your_new_file.cpp  # Add here
   )
   ```

2. **Rebuild**:
   ```powershell
   cmake --build build
   ```

### Debugging

```powershell
# Build debug version
cmake --build build --config Debug

# Run in debugger
devenv build\GhostVMManager.sln
# F5 to debug
```

## Next Steps

After successful build and test:

1. **Test vCPU creation**
2. **Test memory mapping**
3. **Load Linux kernel into memory**
4. **Set initial vCPU state**
5. **Run vCPU (boot kernel)**

## Implementation Status

- [x] WHPX availability check
- [x] Partition creation
- [x] Processor count configuration
- [x] Memory size validation
- [x] Partition setup
- [x] VirtualProcessor class
- [x] MemoryManager class
- [ ] Kernel loading
- [ ] vCPU initial state
- [ ] Boot loop
- [ ] Device emulation
- [ ] gRPC integration

---

**Status**: Core WHPX wrapper implemented and ready to test! 🚀
