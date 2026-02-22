# GhostBrowser Setup Script - Simplified
# Automates the installation of all required tools

Write-Host "=== GhostBrowser Development Environment Setup ===" -ForegroundColor Cyan
Write-Host ""

# 1. Install Rust
Write-Host "[1/3] Installing Rust..." -ForegroundColor Yellow
if (Test-Path "dependencies\tools\rustup-init.exe") {
    Start-Process "dependencies\tools\rustup-init.exe" -ArgumentList "-y", "--default-toolchain", "stable" -Wait
    Write-Host "  checkmark Rust installation completed" -ForegroundColor Green
}
else {
    Write-Host "  x Rust installer not found" -ForegroundColor Red
}

# 2. Install QEMU
Write-Host "[2/3] Installing QEMU..." -ForegroundColor Yellow
if (Test-Path "dependencies\tools\qemu-w64-setup-20231224.exe") {
    Write-Host "  ! QEMU requires manual installation (needs admin)" -ForegroundColor Yellow
    Write-Host "  Run: dependencies\tools\qemu-w64-setup-20231224.exe" -ForegroundColor Cyan
}
else {
    Write-Host "  x QEMU installer not found" -ForegroundColor Red
}

# 3. Verify downloads
Write-Host "[3/3] Verifying downloads..." -ForegroundColor Yellow
if (Test-Path "dependencies\alpine\alpine-minirootfs-3.19.1-x86_64.tar.gz") {
    Write-Host "  checkmark Alpine Linux ready" -ForegroundColor Green
}
if (Test-Path "dependencies\tools\protoc\bin\protoc.exe") {
    Write-Host "  checkmark Protobuf compiler ready" -ForegroundColor Green
}

Write-Host ""
Write-Host "=== Next Steps ===" -ForegroundColor Cyan
Write-Host "1. Restart your terminal" -ForegroundColor White
Write-Host "2. Run: .\scripts\verify-tools.ps1" -ForegroundColor White
Write-Host ""
