#!/bin/sh
cd "$(dirname "$0")"
export SUPERTUX_USER_DIR="$PWD/.supertux"
if [ "$(uname -m)" = "x86_64" ]; then
  BIN_DIR="bin64"
else
  BIN_DIR="bin64arm"
fi
exec "./$BIN_DIR/supertux" "$@"
