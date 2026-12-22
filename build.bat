@echo off
setlocal
cd /d "%~dp0"
where cmake >nul 2>nul
if errorlevel 1 (
  echo CMake is not installed or not in PATH.
  echo Install CMake from https://cmake.org/download/ and reopen this window.
  pause
  exit /b 1
)
echo [1/2] Configuring...
cmake -S . -B build -A x64
if errorlevel 1 (
  echo Configure failed. Check internet; Dear ImGui is downloaded during setup.
  pause
  exit /b 1
)
echo [2/2] Building...
cmake --build build --config Release
if errorlevel 1 (
  echo Build failed. See the error above.
  pause
  exit /b 1
)
echo SUCCESS: build\Release\VOID_INTERNAL.exe
pause
