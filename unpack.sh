#!/bin/sh
set -eu
cd "$(dirname "$0")"
if [ ! -f assets/.ready ]; then
    for n in 00 01 02 03 04 05 06 07 08 09 10 11 12 13; do
        test -s "packs/escape.part$n" || { echo "Missing asset part $n" >&2; exit 1; }
    done
    cat packs/escape.part?? | tar -xzf -
    touch assets/.ready
fi
