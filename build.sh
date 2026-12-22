#!/bin/sh
set -eu
cd "$(dirname "$0")"
sh unpack.sh
if [ -n "${SFML_DIR:-}" ]; then
    set -- "-I$SFML_DIR/include" "-L$SFML_DIR/lib" "-Wl,-rpath,$SFML_DIR/lib"
else
    set --
fi
"${CXX:-g++}" -std=c++17 -O2 main.cpp -o VaultHeist2 "$@" -lsfml-audio -lsfml-graphics -lsfml-window -lsfml-system
