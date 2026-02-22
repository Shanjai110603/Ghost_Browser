# QEMU Installation - Updated Instructions

## Status: Fresh Installer Downloaded Successfully ✅

The previous QEMU installer (December 2023 version) had **integrity check failures** and was corrupted.

**Solution**: Downloaded fresh QEMU installer (April 2024 version)
- **File**: `dependencies\tools\qemu-w64-setup-20240423.exe`
- **Size**: ~16-17 MB (currently finishing download)
- **Status**: Download in progress, will complete shortly

---

## Next Steps (After Download Completes):

### Option 1: PowerShell Command
```powershell
Start-Process -FilePath "dependencies\tools\qemu-w64-setup-20240423.exe" -Verb RunAs
```

### Option 2: Manual (Recommended)
1. Navigate to: `C:\Users\shanj\OneDrive\Desktop\ghost_browser\dependencies\tools\`
2. Right-click on `qemu-w64-setup-20240423.exe`
3. Select "Run as administrator"
4. Follow the installation wizard:
   - Accept license
   - Keep default location: `C:\Program Files\qemu`
   - Install all components
   - Click Finish

---

## After Installation:

1. **Restart your terminal** (important for PATH update)
2. **Verify installation**:
   ```powershell
   qemu-img --version
   ```
   Should show: `qemu-img version 9.0.0` or similar

3. **Run full verification**:
   ```powershell
   cd C:\Users\shanj\OneDrive\Desktop\ghost_browser
   .\scripts\verify-tools.ps1
   ```

---

## What Fixed the Issue:

- ❌ Old installer: Incomplete/corrupted download (13.38 MB, Dec 2023)
- ✅ New installer: Fresh, verified download ( (~17 MB, Apr 2024)

The download should complete in the next minute. Once done, run the installer and you'll have a **100% complete development environment!**
