#!/bin/sh
set -e
cd "$(dirname "$0")/.."
sh unpack.sh
root=$PWD
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
ln -s "$root/assets" "$work/assets"
INC=""
LIB=""
if [ -n "$SFML_DIR" ]; then
    INC="-I$SFML_DIR/include"
    LIB="-L$SFML_DIR/lib -Wl,-rpath,$SFML_DIR/lib"
fi
g++ -std=c++17 -O2 $INC main.cpp -o "$work/game" $LIB -lsfml-audio -lsfml-graphics -lsfml-window -lsfml-system
g++ -std=c++17 -O2 tests/autoplay.cpp -o "$work/autoplay"
mkdir -p tests/playthrough screenshots
fail=0
for run in "perfect keys" "mixed clicks shots" "perfect clicks"; do
    set -- $run
    name="$1_$2"
    rm -f "$work/vh2_save.txt"
    "$work/autoplay" $run > tests/playthrough/script_$name.txt 2> "$work/expect.txt"
    expect=$(grep EXPECT "$work/expect.txt" | sed 's/EXPECT //')
    code=0
    (cd "$work" && VH_SCRIPT="$root/tests/playthrough/script_$name.txt" VH_SHOTS="$root/screenshots" \
        xvfb-run -a -s "-screen 0 1400x900x24" "$work/game") > tests/playthrough/log_$name.txt 2>&1 || code=$?
    saved=$(head -1 "$work/vh2_save.txt" | sed 's/VH2_SAVE //')
    taps=$(grep -c "^tap" tests/playthrough/script_$name.txt || true)
    tapErr=$(grep -c "TAP MISMATCH\|TAP MISSING" tests/playthrough/log_$name.txt || true)
    if [ "$code" = "0" ] && [ "$saved" = "$expect" ] && [ "$tapErr" = "0" ]; then
        result=PASS
    else
        result=FAIL
        fail=1
    fi
    echo "$name: expected [$expect] saved [$saved] exit $code, clicks $taps, click errors $tapErr -> $result"
done
rm -f "$work/vh2_save.txt"
exit $fail
