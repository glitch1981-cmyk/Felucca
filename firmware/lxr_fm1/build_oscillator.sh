#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Prepare and compile the pinned LXR block-render oscillator for FM-1.
# The source copy excludes only user samples and unreferenced scalar APIs.
set -eu

HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
LXR="$ROOT/firmware/lxr"
SRC="$LXR/mainboard/LxrStm32/src"
DSP="$SRC/DSPAudio"
MIDI="$SRC/MIDI"
INC="$HERE/include"
OUT="$HERE/build/oscillator"

EXPECTED_LXR=dee49689f3f0cdf8f9b7b5e79628cfdca1b79394
ACTUAL_LXR="$(git -C "$LXR" rev-parse HEAD)"
if [ "$ACTUAL_LXR" != "$EXPECTED_LXR" ]; then
    echo "error: firmware/lxr is at $ACTUAL_LXR, expected $EXPECTED_LXR" >&2
    exit 1
fi

: "${JIELI_TOOLCHAIN:?set JIELI_TOOLCHAIN to the JieLi Linux toolchain directory}"
CC="${LXR_CC:-$JIELI_TOOLCHAIN/pi32v2/bin/clang}"
TARGET="${LXR_TARGET:-pi32v2}"
OBJDUMP="${LXR_OBJDUMP:-$JIELI_TOOLCHAIN/common/bin/objdump}"
if [ ! -x "$CC" ] && ! command -v "$CC" >/dev/null 2>&1; then
    echo "error: compiler not found: $CC" >&2
    exit 1
fi
if [ ! -x "$OBJDUMP" ] && ! command -v "$OBJDUMP" >/dev/null 2>&1; then
    echo "error: objdump not found: $OBJDUMP" >&2
    exit 1
fi

python3 "$HERE/prepare_oscillator.py" \
    --source "$DSP/Oscillator.c" \
    --header "$DSP/Oscillator.h" \
    --out-dir "$OUT"

CFLAGS="-target $TARGET ${LXR_CPU_FLAGS:-} -std=c11 -fgnu89-inline -Os -ffunction-sections -fdata-sections -Wall -Wextra"
INCLUDES="-I$OUT -I$INC -I$DSP -I$MIDI -I$SRC"

echo "CC prepared Oscillator.c"
# shellcheck disable=SC2086
"$CC" $CFLAGS $INCLUDES -c "$OUT/Oscillator.c" -o "$OUT/Oscillator.o"
"$OBJDUMP" -t "$OUT/Oscillator.o" > "$OUT/Oscillator.symbols"

for forbidden in sampleMemory_ SampleInfo calcUserSampleOsc __get_APSR APSR_Type seq_getBpm; do
    if grep -q "$forbidden" "$OUT/Oscillator.symbols"; then
        echo "error: excluded dependency remains in oscillator object: $forbidden" >&2
        exit 1
    fi
done

for required in GetRngValue midiParser_calcDetune; do
    if ! grep -Eq "UND.*[[:space:]]$required$" "$OUT/Oscillator.symbols"; then
        echo "error: expected external contract missing from oscillator object: $required" >&2
        exit 1
    fi
done

echo "PASS: block-render oscillator compiled; excluded sample/scalar/APSR dependencies absent."
echo "NOTE: compile/symbol check only; RNG and detune providers are not linked, no full DSP link or device audio test."
