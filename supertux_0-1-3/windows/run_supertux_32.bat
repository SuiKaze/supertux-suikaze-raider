@echo off
pushd "%~dp0"
set "SUPERTUX_USER_DIR=%~dp0\.supertux\"
start "" "bin32\supertux.exe" %*
popd
