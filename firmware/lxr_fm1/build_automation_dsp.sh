#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile the narrow automation dispatcher against the pinned original LXR DSP.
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
OUT="$HERE/build/automation_dsp"
mkdir -p "$OUT"
CFLAGS="-target $TARGET ${LXR_CPU_FLAGS:-} -std=c11 -fgnu89-inline -Os -ffunction-sections -fdata-sections -Wall -Wextra -Werror"
INCLUDES="-I$HERE/include -I$DSP -I$MIDI -I$SRC"
# shellcheck disable=SC2086
"$CC" $CFLAGS $INCLUDES -c "$HERE/src/lxr_fm1_dsp_automation.c" -o "$OUT/lxr_fm1_dsp_automation.o"
echo "PASS: source-derived LXR DSP automation subset compiles for $TARGET."
