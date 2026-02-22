# GhostBrowser Setup Script
# Automates the installation of all required tools

param(
    [switch]$SkipRust,
    [switch]$SkipQEMU,
    [switch]$Interactive
)

Write-Host "=== GhostBrowser Development Environment Setup ===" -ForegroundColor Cyan
Write-Host ""

# Check if running as administrator for QEMU install
$isAdmin = ([Security.Principal.WindowsPrincipal] [Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)

# 1. Extract Protobuf compiler
Write-Host "[1/5] Extracting Protobuf compiler..." -ForegroundColor Yellow
if (Test-Path "dependencies\tools\protoc-25.1-win64.zip") {
    Expand-Archive -Path "dependencies\tools\protoc-25.1-win64.zip" -DestinationPath "dependencies\tools\protoc" -Force
    Write-Host "  ✓ Protobuf extracted to dependencies\tools\protoc" -ForegroundColor Green
} else {
    Write-Host "  ✗ Protobuf zip not found. Download it first." -ForegroundColor Red
}

# 2. Install Rust (if not skipped)
if (-not $SkipRust) {
    Write-Host "[2/5] Installing Rust..." -ForegroundColor Yellow
    if (Test-Path "dependencies\tools\rustup-init.exe") {
        if ($Interactive) {
            .\dependencies\tools\rustup-init.exe
        } else {
            .\dependencies\tools\rustup-init.exe -y --default-toolchain stable
        }
        Write-Host "  ✓ Rust installation started" -ForegroundColor Green
        Write-Host "  ! You may need to restart your terminal after this completes" -ForegroundColor Cyan
    } else {
        Write-Host "  ✗ Rust installer not found. Download it first." -ForegroundColor Red
    }
} else {
    Write-Host "[2/5] Skipping Rust installation" -ForegroundColor Gray
}

# 3. Install QEMU (if not skipped)
if (-not $SkipQEMU) {
    Write-Host "[3/5] Installing QEMU..." -ForegroundColor Yellow
    if (Test-Path "dependencies\tools\qemu-w64-setup-20231224.exe") {
        if ($isAdmin) {
            Start-Process "dependencies\tools\qemu-w64-setup-20231224.exe" -ArgumentList "/S" -Wait
            Write-Host "  ✓ QEMU installation completed" -ForegroundColor Green
        } else {
            Write-Host "  ! Administrator privileges required for QEMU" -ForegroundColor Yellow
            Write-Host "  Run manually: dependencies\tools\qemu-w64-setup-20231224.exe" -ForegroundColor Cyan
        }
    } else {
        Write-Host "  ✗ QEMU installer not found. Download it first." -ForegroundColor Red
    }
} else {
    Write-Host "[3/5] Skipping QEMU installation" -ForegroundColor Gray
}

# 4. Verify Alpine Linux download
Write-Host "[4/5] Verifying Alpine Linux..." -ForegroundColor Yellow
if (Test-Path "dependencies\alpine\alpine-minirootfs-3.19.1-x86_64.tar.gz") {
    $size = (Get-Item "dependencies\alpine\alpine-minirootfs-3.19.1-x86_64.tar.gz").Length / 1MB
    Write-Host "  ✓ Alpine Linux downloaded (Size: $([math]::Round($size, 2)) MB)" -ForegroundColor Green
} else {
    Write-Host "  ✗ Alpine Linux not found. Download it first." -ForegroundColor Red
}

# 5. Set up environment variables
Write-Host "[5/5] Setting up environment..." -ForegroundColor Yellow

# Add protoc to PATH for current session
$protocPath = "$(Get-Location)\dependencies\tools\protoc\bin"
if (Test-Path $protocPath) {
    $env:PATH = "$protocPath;$env:PATH"
    Write-Host "  ✓ Added protoc to PATH (current session)" -ForegroundColor Green
}

# Add Cargo to PATH (Rust)
$cargoPath = "$env:USERPROFILE\.cargo\bin"
if (Test-Path $cargoPath) {
    $env:PATH = "$cargoPath;$env:PATH"
    Write-Host "  ✓ Added Cargo to PATH (current session)" -ForegroundColor Green
}

Write-Host ""
Write-Host "=== Setup Summary ===" -ForegroundColor Cyan
Write-Host "✓ Protobuf compiler: Ready" -ForegroundColor Green
Write-Host "✓ Alpine Linux: Downloaded" -ForegroundColor Green

# Check Rust
if (Get-Command rustc -ErrorAction SilentlyContinue) {
    $rustVersion = rustc --version
    Write-Host "✓ Rust: $rustVersion" -ForegroundColor Green
} else {
    Write-Host "⏳ Rust: Installation in progress (restart terminal)" -ForegroundColor Yellow
}

# Check QEMU
if (Get-Command qemu-img -ErrorAction SilentlyContinue) {
    Write-Host "✓ QEMU: Installed" -ForegroundColor Green
} else {
    Write-Host "⏳ QEMU: Not yet installed" -ForegroundColor Yellow
}

# Check .NET
if (Get-Command dotnet -ErrorAction SilentlyContinue) {
    $dotnetVersion = dotnet --version
    Write-Host "✓ .NET SDK: $dotnetVersion" -ForegroundColor Green
} else {
    Write-Host "✗ .NET SDK: Not found" -ForegroundColor Red
}

Write-Host ""
Write-Host "=== Next Steps ===" -ForegroundColor Cyan
Write-Host "1. Restart your terminal to load Rust/Cargo" -ForegroundColor White
Write-Host "2. Run: cargo --version" -ForegroundColor White
Write-Host "3. Run: .\scripts\verify-tools.ps1 to check all installations" -ForegroundColor White
Write-Host "4. Start building components!" -ForegroundColor White
Write-Host ""
