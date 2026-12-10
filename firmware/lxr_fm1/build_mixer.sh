#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile the source-prepared original LXR mixer for the FM-1 pi32v2 target.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
LXR="$ROOT/firmware/lxr"
SRC="$LXR/mainboard/LxrStm32/src"
DSP="$SRC/DSPAudio"
INC="$HERE/include"
OUT="$HERE/build/mixer"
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
sh "$HERE/prepare_mixer.sh"
CFLAGS="-target $TARGET ${LXR_CPU_FLAGS:-} -std=c11 -fgnu89-inline -Os -ffunction-sections -fdata-sections -Wall -Wextra"
INCLUDES="-I$INC -I$DSP -I$SRC/MIDI -I$SRC"
echo "CC prepared original mixer.c"
# shellcheck disable=SC2086
"$CC" $CFLAGS $INCLUDES -c "$OUT/mixer.c" -o "$OUT/mixer.o"
"$OBJDUMP" -t "$OUT/mixer.o" > "$OUT/mixer.symbols"
for required in mixer_init mixer_calcNextSampleBlock mixer_audioRouting; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/mixer.symbols"; then
        echo "error: required original mixer symbol missing: $required" >&2
        exit 1
    fi
done
for forbidden in GPIO trigger_tickPhaseCounter seq_getBpm; do
    if grep -q "$forbidden" "$OUT/mixer.symbols"; then
        echo "error: forbidden hardware/sequencer dependency remains: $forbidden" >&2
        exit 1
    fi
done
echo "PASS: original LXR mixer compiled for $TARGET with FM-1 physical-I/O boundary isolated."
echo "NOTE: object compile only; six-voice DSP link, audio deadline and device playback remain unverified."
