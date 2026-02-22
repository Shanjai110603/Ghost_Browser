# GhostBrowser - Quick Reference

Fast reference for common tasks and commands.

---

## 🚀 Quick Start

```powershell
# Navigate to project
cd C:\Users\shanj\OneDrive\Desktop\ghost_browser

# Build everything (Rust)
cargo build --workspace

# Run launcher
cargo run --package ghost-launcher

# Run net-proxy
cargo run --package ghost-net-proxy
```

---

## 📁 Project Structure

```
ghost_browser/
├── Cargo.toml          # Rust workspace
├── components/         # All components
│   ├── launcher/       # ✅ Rust - Main UI
│   ├── net-proxy/      # ✅ Rust - Network proxy
│   ├── updater/        # ⏳ Rust - Auto-updater
│   ├── vm-manager/     # 📐 C++ - WHPX VM control
│   ├── installer/      # 📝 C# - Setup program
│   └── guest-os/       # 📝 Shell - Alpine customization
├── proto/              # ✅ IPC protocols (4 files)
├── dependencies/       # Downloaded tools & OS
└── docs/               # Full documentation
```

---

## 🔨 Build Commands

### Rust Components
```powershell
# Build all
cargo build --workspace

# Build release
cargo build --workspace --release

# Build specific component
cargo build --package ghost-launcher
cargo build --package ghost-net-proxy

# Clean build
cargo clean
```

### VM Manager (C++)
```powershell
cd components\vm-manager

# With CMake
cmake -B build -G "Visual Studio 17 2022"
cmake --build build --config Release

# With Visual Studio
# Open components\vm-manager in VS
# Build → Build Solution
```

---

## 🏃 Run Commands

```powershell
# Launcher
cargo run --package ghost-launcher

# Network Proxy  
cargo run --package ghost-net-proxy

# VM Manager (after build)
.\components\vm-manager\build\bin\Release\GhostVMManager.exe
```

---

## 📋 Component Status

| Component | Language | Status | Command |
|-----------|----------|--------|---------|
| Launcher | Rust | ✅ Working | `cargo run --package ghost-launcher` |
| Net-Proxy | Rust | ✅ Compiled | `cargo run --package ghost-net-proxy` |
| Updater | Rust | ⏳ Init | `cargo run --package ghost-updater` |
| VM Manager | C++ | 📐 Ready | Needs CMake build |

---

## 🔍 Verification Commands

```powershell
# Check tools
rustc --version      # Should show: 1.93.0
cargo --version      # Should show: 1.93.0
dotnet --version     # Should show: 10.0.102
dependencies\tools\protoc\bin\protoc --version  # Should show: 25.1
qemu-img --version   # Should show: 10.2.0

# Check build status
cargo check --workspace

# Count files
Get-ChildItem -Recurse -File | Measure-Object
```

---

## 📄 Key Files

### Documentation
- `README.md` - Project overview
- `BUILD.md` - Build instructions
- `PROGRESS.md` - Current status
- `walkthrough.md` (artifact) - Complete story

### Code
- `Cargo.toml` - Rust workspace config
- `components/launcher/src/main.rs` - Launcher entry
- `components/vm-manager/src/main.cpp` - VM Manager entry
- `proto/*.proto` - IPC definitions

### Configuration
- `components/launcher/Cargo.toml` - Launcher config
- `components/vm-manager/CMakeLists.txt` - VM Manager build

---

## 🐛 Troubleshooting

### Rust build fails
```powershell
cargo clean
cargo build --workspace
```

### VM Manager CMake not found
```powershell
winget install Kitware.CMake
# Restart terminal
```

### WHPX not available
1. Enable "Windows Hypervisor Platform" in Windows Features
2. Restart computer
3. Run VM Manager to verify

---

## 📚 Documentation Index

```
docs/                    # Brain artifacts
├── architecture.md      # System design
├── threat_model.md      # Security analysis
├── technical_specs.md   # Implementation details
├── implementation_plan.md  # Development roadmap
├── task.md             # Task tracking
└── walkthrough.md      # Complete story

Project root:
├── BUILD.md            # Build guide
├── PROGRESS.md         # Status summary
├── SETUP_COMPLETE.md   # Environment setup
└── STATUS.md           # Tool status

Components:
├── components/vm-manager/WHPX_RESEARCH.md  # WHPX deep dive
├── components/vm-manager/README.md         # VM Manager docs
└── proto/README.md                         # IPC protocol docs
```

---

## 🎯 Next Steps

1. **Build VM Manager**
   ```powershell
   cd components\vm-manager
   cmake -B build
   cmake --build build
   .\build\bin\Debug\GhostVMManager.exe
   ```

2. **Verify WHPX**
   - Check that "Windows Hypervisor Platform" is enabled
   - Run VM Manager to see "✓ WHPX is available"

3. **Implement WHPX Wrapper**
   - Create `components/vm-manager/src/whpx/partition.cpp`
   - Implement partition creation
   - Test basic VM

---

## 💡 Useful Snippets

### Check all component status
```powershell
Write-Host "=== Component Status ===" -ForegroundColor Cyan
Write-Host "Launcher: " -NoNewline
if (Test-Path "target\debug\ghost-launcher.exe") { Write-Host "✓ Built" -ForegroundColor Green } else { Write-Host "✗ Not built" -ForegroundColor Red }

Write-Host "Net-Proxy: " -NoNewline
if (Test-Path "target\debug\ghost-net-proxy.exe") { Write-Host "✓ Built" -ForegroundColor Green } else { Write-Host "✗ Not built" -ForegroundColor Red }

Write-Host "VM Manager: " -NoNewline
if (Test-Path "components\vm-manager\build\bin\Debug\GhostVMManager.exe") { Write-Host "✓ Built" -ForegroundColor Green } else { Write-Host "✗ Not built" -ForegroundColor Red }
```

### Build everything
```powershell
# Clean and build all Rust
cargo clean
cargo build --workspace --release

# Build VM Manager
cd components\vm-manager
if (Test-Path build) { Remove-Item -Recurse -Force build }
cmake -B build
cmake --build build --config Release
cd ..\..
```

---

## 📞 Quick Links

- **Architecture**: `docs/architecture.md` or brain artifacts
- **WHPX Guide**: `components/vm-manager/WHPX_RESEARCH.md`
- **IPC Protocols**: `proto/` directory
- **Build Guide**: `BUILD.md`
- **Full Story**: `walkthrough.md` (artifact)

---

**Last Updated**: February 4, 2026  
**Status**: Phase 2 ~60% Complete
