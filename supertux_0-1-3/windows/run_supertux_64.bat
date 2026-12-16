@echo off
pushd "%~dp0"
set "SUPERTUX_USER_DIR=%~dp0\.supertux\"
if %PROCESSOR_ARCHITECTURE%==ARM64 (
  set BIN_DIR="binarm64"
) else (
  set BIN_DIR="bin64"
)
start "" "%BIN_DIR%\supertux.exe" %*
popd
