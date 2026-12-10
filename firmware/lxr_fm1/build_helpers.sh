#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile platform-independent LXR helper translation units individually.
# Usage: JIELI_TOOLCHAIN=/path/to/jieli/toolchain sh firmware/lxr_fm1/build_helpers.sh
set -eu

HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
LXR="$ROOT/firmware/lxr"
SRC="$LXR/mainboard/LxrStm32/src"
DSP="$SRC/DSPAudio"
INC="$HERE/include"
OUT="$HERE/build/helpers"

EXPECTED_LXR=dee49689f3f0cdf8f9b7b5e79628cfdca1b79394
ACTUAL_LXR="$(git -C "$LXR" rev-parse HEAD)"
if [ "$ACTUAL_LXR" != "$EXPECTED_LXR" ]; then
    echo "error: firmware/lxr is at $ACTUAL_LXR, expected $EXPECTED_LXR" >&2
    exit 1
fi

: "${JIELI_TOOLCHAIN:?set JIELI_TOOLCHAIN to the JieLi Linux toolchain directory}"
CC="${LXR_CC:-$JIELI_TOOLCHAIN/pi32v2/bin/clang}"
TARGET="${LXR_TARGET:-pi32v2}"
if [ ! -x "$CC" ] && ! command -v "$CC" >/dev/null 2>&1; then
    echo "error: compiler not found: $CC" >&2
    exit 1
fi

mkdir -p "$OUT"
rm -f "$OUT"/*.o
CFLAGS="-target $TARGET ${LXR_CPU_FLAGS:-} -std=c11 -fgnu89-inline -Os -ffunction-sections -fdata-sections -Wall -Wextra"
INCLUDES="-I$INC -I$DSP -I$SRC"

# These four modules are self-contained DSP helpers. They contain no STM32
# peripheral access; the stub header supplies only standard fixed-width types.
for unit in Decay snapEg SlopeEg2 distortion; do
    echo "CC $unit.c"
    # shellcheck disable=SC2086
    "$CC" $CFLAGS $INCLUDES -c "$DSP/$unit.c" -o "$OUT/$unit.o"
done


# The oscillator's only MidiParser dependency is this source-identical,
# hardware-independent detune helper. Do not compile the full MidiParser.c.
echo "CC FM-1 midi_detune_compat.c"
"$CC" $CFLAGS -I"$INC" -c "$HERE/midi_detune_compat.c" -o "$OUT/midi_detune_compat.o"



# Preserve the upstream initRng()/GetRngValue() API while delegating to a
# separate platform provider. The provider symbols intentionally stay external.
echo "CC FM-1 random_fm1.c"
"$CC" $CFLAGS -I"$INC" -I"$DSP" -c "$HERE/random_fm1.c" -o "$OUT/random_fm1.o"

echo "CC FM-1 LFO tempo provider"
"$CC" $CFLAGS -I"$INC" -c "$HERE/tempo_fm1.c" -o "$OUT/tempo_fm1.o"

echo "PASS: platform-independent LXR helpers, detune, RNG API and LFO tempo adapters compiled."
echo "NOTE: compile-only; FM-1 RNG provider symbols remain unresolved."
