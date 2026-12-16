@echo off
pushd "%~dp0"
set "SUPERTUX_USER_DIR=%~dp0\.supertux\"
if %PROCESSOR_ARCHITECTURE%==ARM (
  set BIN_DIR="binarmhf"
) else (
  set BIN_DIR="bin32"
)
start "" "%BIN_DIR%\supertux.exe" %*
popd
