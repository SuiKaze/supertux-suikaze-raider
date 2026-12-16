#!/bin/sh
cd "$(dirname "$0")"
export SUPERTUX_USER_DIR="$PWD/.supertux"
if [ "$(uname -m)" = "aarch64" ]; then
  BIN_DIR="binarm64"
else
  BIN_DIR="bin64"
fi
exec "./$BIN_DIR/supertux" "$@"
