#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile source-ordered initialization for the original six LXR voices.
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
OUT="$HERE/build/dsp_init"
mkdir -p "$OUT"
CFLAGS="-target $TARGET ${LXR_CPU_FLAGS:-} -std=c11 -fgnu89-inline -Os -ffunction-sections -fdata-sections -Wall -Wextra"
INCLUDES="-I$HERE/include -I$DSP -I$MIDI -I$SRC"
echo "CC source-ordered LXR DSP initialization"
# shellcheck disable=SC2086
"$CC" $CFLAGS $INCLUDES -c "$HERE/dsp_init.c" -o "$OUT/dsp_init.o"
"$OBJDUMP" -t "$OUT/dsp_init.o" > "$OUT/dsp_init.symbols"
if ! grep -Eq "[[:space:]]lxr_fm1_dsp_init$" "$OUT/dsp_init.symbols"; then
    echo "error: DSP initialization entry point missing" >&2
    exit 1
fi
for required in mixer_init parameterArray_init modNode_init initRng initDrumVoice Snare_init HiHat_init Cymbal_init; do
    if ! grep -Eq "UND.*[[:space:]]$required$" "$OUT/dsp_init.symbols"; then
        echo "error: expected original initialization dependency missing: $required" >&2
        exit 1
    fi
done
echo "PASS: six-voice LXR DSP initialization compiled for $TARGET."
echo "NOTE: object compile only; production RNG provider and complete DSP link remain required."
