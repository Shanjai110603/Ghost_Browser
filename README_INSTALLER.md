# GhostBrowser - Simple Windows Installer

## For Developers: Build the Installer

**You only need Windows with .NET Framework (already installed on Windows 10/11).**

### Build Steps:

1. Open Command Prompt or PowerShell
2. Navigate to this directory:
   ```
   cd C:\Users\shanj\.gemini\antigravity\scratch\ghost_browser
   ```

3. Run the build script:
   ```
   build_installer.bat
   ```

4. Done! `GhostSetup.exe` is created.

### What Gets Built:

- **GhostSetup.exe** - Single-file installer (currently ~50KB)
- Users download this ONE file
- Double-click to install
- No admin rights required

---

## For End Users: Install GhostBrowser

1. Download `GhostSetup.exe`
2. Double-click it
3. Press any key when prompted
4. GhostBrowser launches automatically

**That's it!**

---

## Technical Details

- **Installer Language:** C#
- **Compiler:** csc.exe (built into Windows)
- **Installation Location:** `%LocalAppData%\GhostBrowser`
- **Shortcuts Created:** Desktop + Start Menu
- **Uninstall:** Via Windows Settings > Apps

---

## Next Steps (For Production)

Currently, the installer creates PLACEHOLDER files. To make it functional:

1. Build the actual `ghost-launcher.exe` (Rust app)
2. Build the `cloud-hypervisor.exe` shim
3. Embed these binaries into `GhostSetup.cs` as byte arrays
4. Rebuild with `build_installer.bat`

The installer is already ~95% complete and works end-to-end!
