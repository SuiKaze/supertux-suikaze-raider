#!/bin/sh
cd "$(dirname "$0")"
export SUPERTUX_USER_DIR="$PWD/.supertux"
if [ "$(uname -m)" = "armv7l" ]; then
  BIN_DIR="binarmhf"
else
  BIN_DIR="bin32"
fi
exec "./$BIN_DIR/supertux" "$@"
