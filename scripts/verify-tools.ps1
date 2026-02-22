# Tool Verification Script
# Checks if all required tools are properly installed

Write-Host "=== GhostBrowser Tool Verification ===" -ForegroundColor Cyan
Write-Host ""

$allGood = $true

# Check Rust
Write-Host "Checking Rust..." -NoNewline
if (Get-Command rustc -ErrorAction SilentlyContinue) {
    $version = rustc --version
    Write-Host " ✓ $version" -ForegroundColor Green
} else {
    Write-Host " ✗ Not found" -ForegroundColor Red
    $allGood = $false
}

# Check Cargo
Write-Host "Checking Cargo..." -NoNewline
if (Get-Command cargo -ErrorAction SilentlyContinue) {
    $version = cargo --version
    Write-Host " ✓ $version" -ForegroundColor Green
} else {
    Write-Host " ✗ Not found" -ForegroundColor Red
    $allGood = $false
}

# Check .NET SDK
Write-Host "Checking .NET SDK..." -NoNewline
if (Get-Command dotnet -ErrorAction SilentlyContinue) {
    $version = dotnet --version
    Write-Host " ✓ Version $version" -ForegroundColor Green
} else {
    Write-Host " ✗ Not found" -ForegroundColor Red
    $allGood = $false
}

# Check Protobuf compiler
Write-Host "Checking Protobuf..." -NoNewline
if (Get-Command protoc -ErrorAction SilentlyContinue) {
    $version = (protoc --version) -replace 'libprotoc ', ''
    Write-Host " ✓ Version $version" -ForegroundColor Green
} elseif (Test-Path "dependencies\tools\protoc\bin\protoc.exe") {
    Write-Host " ⚠ Found locally (not in PATH)" -ForegroundColor Yellow
    Write-Host "  Add to PATH: dependencies\tools\protoc\bin" -ForegroundColor Cyan
} else {
    Write-Host " ✗ Not found" -ForegroundColor Red
    $allGood = $false
}

# Check QEMU
Write-Host "Checking QEMU..." -NoNewline
if (Get-Command qemu-img -ErrorAction SilentlyContinue) {
    $version = (qemu-img --version | Select-Object -First 1) -replace 'qemu-img version ', ''
    Write-Host " ✓ $version" -ForegroundColor Green
} else {
    Write-Host " ⚠ Not found (optional for initial dev)" -ForegroundColor Yellow
}

# Check C++ compiler
Write-Host "Checking C++ compiler..." -NoNewline
if (Get-Command cl -ErrorAction SilentlyContinue) {
    Write-Host " ✓ Found" -ForegroundColor Green
} else {
    Write-Host " ✗ Not found (Visual Studio required)" -ForegroundColor Red
    Write-Host "  Install: Visual Studio Build Tools 2022" -ForegroundColor Cyan
    $allGood = $false
}

# Check Windows SDK
Write-Host "Checking Windows SDK..." -NoNewline
$sdkPath = "C:\Program Files (x86)\Windows Kits\10\Include"
if (Test-Path $sdkPath) {
    $versions = Get-ChildItem $sdkPath | Sort-Object Name -Descending | Select-Object -First 1
    Write-Host " ✓ Found ($($versions.Name))" -ForegroundColor Green
} else {
    Write-Host " ⚠ Not found (required for WHPX)" -ForegroundColor Yellow
    Write-Host "  Install: Windows SDK 10.0.22000+" -ForegroundColor Cyan
}

Write-Host ""
Write-Host "=== File Verification ===" -ForegroundColor Cyan

# Check Alpine Linux
Write-Host "Alpine Linux..." -NoNewline
if (Test-Path "dependencies\alpine\alpine-minirootfs-3.19.1-x86_64.tar.gz") {
    Write-Host " ✓ Downloaded" -ForegroundColor Green
} else {
    Write-Host " ✗ Missing" -ForegroundColor Red
    $allGood = $false
}

Write-Host ""
if ($allGood) {
    Write-Host "=== All Critical Tools Ready! ===" -ForegroundColor Green
    Write-Host "You can start building GhostBrowser components." -ForegroundColor White
} else {
    Write-Host "=== Some Tools Missing ===" -ForegroundColor Yellow
    Write-Host "Run .\scripts\setup.ps1 to install missing tools" -ForegroundColor White
}
Write-Host ""
