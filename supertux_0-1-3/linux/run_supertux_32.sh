#!/bin/sh
cd "$(dirname "$0")"
export SUPERTUX_USER_DIR="$PWD/.supertux"
exec ./bin32/supertux "$@"
