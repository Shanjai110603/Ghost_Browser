# GhostBrowser - Build Guide

Complete instructions for building all GhostBrowser components.

---

## Prerequisites

Ensure all tools from Phase 1 are installed:
- ✅ Rust 1.93.0 + Cargo
- ✅ .NET SDK 10.0.102
- ✅ Protobuf 25.1
- ✅ QEMU 10.2.0
- ⏳ Visual Studio Build Tools (for C++)
- ⏳ CMake (for VM Manager)

---

## Component Overview

| Component | Language | Status | Build System |
|-----------|----------|--------|--------------|
| Launcher | Rust | ✅ Building | Cargo |
| Net-Proxy | Rust | ✅ Building | Cargo |
| Updater | Rust | ⏳ Init | Cargo |
| VM Manager | C++ | 📐 Designed | CMake/VS |
| Installer | C# | 📝 Planned | csc.exe |
| Guest OS | Shell | 📝 Planned | Custom |

---

## Building Rust Components

### Build All Rust Projects

```powershell
# From project root
cd C:\Users\shanj\OneDrive\Desktop\ghost_browser

# Build entire workspace
cargo build --workspace

# Build release version
cargo build --workspace --release
```

### Build Individual Components

```powershell
# Launcher
cargo build --package ghost-launcher

# Network Proxy
cargo build --package ghost-net-proxy

# Updater
cargo build --package ghost-updater
```

### Run Components

```powershell
# Run Launcher
cargo run --package ghost-launcher

# Run Network Proxy
cargo run --package ghost-net-proxy
```

### Output Locations

- Debug: `target/debug/ghost-launcher.exe`
- Release: `target/release/ghost-launcher.exe`

---

## Building VM Manager (C++)

### Prerequisites for C++ Build

**Option 1: Visual Studio (Recommended)**
1. Install Visual Studio 2022 Community
2. Select "Desktop development with C++"
3. Ensure "Windows Hypervisor Platform" is enabled in Windows Features

**Option 2: Build Tools + CMake**
1. Install Visual Studio Build Tools
2. Install CMake: `winget install Kitware.CMake`
3. Add CMake to PATH

### Build with CMake

```powershell
cd components\vm-manager

# Configure
cmake -B build -G "Visual Studio 17 2022"

# Build
cmake --build build --config Release

# Output: build\bin\Release\GhostVMManager.exe
```

### Build with Visual Studio

````powershell
# Open in Visual Studio
start components\vm-manager

# In VS: Build → Build Solution
# Or use MSBuild:
msbuild components\vm-manager\build\GhostVMManager.sln /p:Configuration=Release
```

### Run VM Manager

```powershell
# Run the executable
.\components\vm-manager\build\bin\Release\GhostVMManager.exe

# Should display:
# ✓ WHPX is available and enabled
```

---

## Compiling Protobuf Definitions

### For Rust (Future)

```powershell
# Will use tonic-build in build.rs
# Automatically handled by Cargo
```

### For C++ (Future)

```powershell
# Generate code
dependencies\tools\protoc\bin\protoc --cpp_out=. --grpc_out=. proto\*.proto

# Add generated files to CMakeLists.txt
```

---

## Build Troubleshooting

### Rust Build Issues

**Problem**: Cargo fails with file access errors  
**Solution**: 
```powershell
# Clean and rebuild
cargo clean
cargo build --workspace
```

**Problem**: Missing dependencies  
**Solution**:
```powershell
# Update dependencies
cargo update
```

### C++ Build Issues

**Problem**: CMake not found  
**Solution**:
```powershell
# Install CMake
winget install Kitware.CMake

# Restart terminal
```

**Problem**: WHPX headers not found  
**Solution**:
- Install Windows SDK via Visual Studio Installer
- Ensure "Windows Hypervisor Platform" Windows Feature is enabled

**Problem**: WinHvPlatform.lib not found  
**Solution**:
- Update Windows SDK to latest version
- Check that Windows SDK is in Visual Studio components

---

## Testing Builds

### Test Launcher
```powershell
cargo run --package ghost-launcher

# Expected output:
# INFO: GhostBrowser Launcher v0.1.0 starting...
# INFO: Configuration loaded
# INFO: System tray initialized
# INFO: Browser window created
```

### Test Net-Proxy
```powershell
cargo run --package ghost-net-proxy

# Expected output:
# INFO: GhostBrowser Network Proxy v0.1.0 starting...
# INFO: Proxy server initialized on port 8080
```

### Test VM Manager
```powershell
.\components\vm-manager\build\bin\Release\GhostVMManager.exe

# Expected output:
# ✓ WHPX is available and enabled
# VM Manager is ready!
```

---

## Complete Build Workflow

```powershell
# 1. Clean everything
cargo clean
Remove-Item -Recurse -Force components\vm-manager\build -ErrorAction SilentlyContinue

# 2. Build Rust components
cargo build --workspace --release

# 3. Build VM Manager
cd components\vm-manager
cmake -B build -G "Visual Studio 17 2022"
cmake --build build --config Release
cd ..\..

# 4. Verify all builds
Get-ChildItem target\release\*.exe
Get-ChildItem components\vm-manager\build\bin\Release\*.exe
```

---

## Next Development Steps

1. **Install CMake** (if not already installed)
2. **Build VM Manager** to verify WHPX availability
3. **Implement WHPX wrapper** (partition.cpp, vcpu.cpp, memory.cpp)
4. **Test basic VM creation**
5. **Load Alpine Linux kernel**

---

## Quick Reference

```powershell
# Build all Rust
cargo build --workspace

# Run launcher
cargo run --package ghost-launcher

# Build VM Manager (if CMake installed)
cd components\vm-manager; cmake -B build; cmake --build build

# Check component status
cargo build --workspace 2>&1 | Select-String "Finished"
```

---

**Status**: All Rust components build successfully. VM Manager awaits CMake/VS build.
