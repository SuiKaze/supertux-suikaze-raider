@echo off
pushd "%~dp0"
set "SUPERTUX_USER_DIR=%~dp0\.supertux\"
start "" "bin64\supertux.exe" %*
popd
