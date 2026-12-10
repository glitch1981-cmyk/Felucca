#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile the six original LXR voice engines and shared DSP runtime modules.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
LXR="$ROOT/firmware/lxr"
SRC="$LXR/mainboard/LxrStm32/src"
DSP="$SRC/DSPAudio"
MIDI="$SRC/MIDI"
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
OUT="$HERE/build/voice_dsp"
mkdir -p "$OUT"
rm -f "$OUT"/*.o "$OUT"/*.symbols
sh "$HERE/prepare_voices.sh"
python3 "$HERE/prepare_float_constants.py" --source "$DSP/ResonantFilter.c" --out "$OUT/prepared/ResonantFilter.c"
python3 "$HERE/prepare_float_constants.py" --source "$DSP/lfo.c" --out "$OUT/prepared/lfo.c"
CFLAGS="-target $TARGET ${LXR_CPU_FLAGS:-} -std=c11 -fgnu89-inline -Os -ffunction-sections -fdata-sections -Wall -Wextra -Wdouble-promotion"
INCLUDES="-I$HERE/include -I$DSP -I$MIDI -I$SRC"
echo "ResonantFilter M_PI macro:"
printf '%s\n' '#include "ResonantFilter.h"' | "$CC" $CFLAGS $INCLUDES -dM -E - | grep -E '^#define M_PI ' || true
for unit in 1PoleLp BufferTools dither ResonantFilter transientGenerator lfo modulationNode DrumVoice Snare CymbalVoice HiHat; do
    echo "CC original $unit.c"
    UNIT_SOURCE="$DSP/$unit.c"
    if [ -f "$OUT/prepared/$unit.c" ]; then
        UNIT_SOURCE="$OUT/prepared/$unit.c"
    fi
    # shellcheck disable=SC2086
    "$CC" $CFLAGS $INCLUDES -c "$UNIT_SOURCE" -o "$OUT/$unit.o"
    "$OBJDUMP" -t "$OUT/$unit.o" > "$OUT/$unit.symbols"
done
for required in initDrumVoice calcDrumVoiceAsync calcDrumVoiceSyncBlock; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/DrumVoice.symbols"; then
        echo "error: original DrumVoice entry point missing: $required" >&2
        exit 1
    fi
done
for required in Snare_init Snare_calcAsync Snare_calcSyncBlock; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/Snare.symbols"; then
        echo "error: original Snare entry point missing: $required" >&2
        exit 1
    fi
done
for required in Cymbal_init Cymbal_calcAsync Cymbal_calcSyncBlock; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/CymbalVoice.symbols"; then
        echo "error: original Cymbal entry point missing: $required" >&2
        exit 1
    fi
done
for required in HiHat_init HiHat_calcAsync HiHat_calcSyncBlock; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/HiHat.symbols"; then
        echo "error: original HiHat entry point missing: $required" >&2
        exit 1
    fi
done
echo "PASS: six original LXR voice engines and shared DSP modules compile for $TARGET."
echo "NOTE: object compilation only; no complete link, production RNG validation or device test."
