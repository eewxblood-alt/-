# VOID INTERNAL — Windows build package

Standalone offline UI/sandbox prototype. It does not attach to CS2, read/write
game memory, inject into the game, or bypass anti-cheat.

## Build without Visual Studio on your PC
1. Create a GitHub repository and upload all files in this folder.
2. Open the repository's **Actions** tab.
3. Select **Build Windows app** and click **Run workflow** (or push to `main`).
4. When the run finishes, open it and download the
   `VOID_INTERNAL-Windows-x64` artifact.
5. Extract and run `VOID_INTERNAL.exe`.

You need a GitHub account and Actions enabled for the repository.

## Local build
If CMake and a Windows C++ compiler are installed, double-click `build.bat`.
The Visual Studio IDE is not required, but a compiler is required for native
Windows builds. First configure downloads Dear ImGui, so internet is required.

## Common issue
If Windows reports a missing `VCRUNTIME140.dll`, install the Microsoft Visual
C++ Redistributable 2015–2022 (x64).
