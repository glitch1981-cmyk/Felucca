#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile the original LXR BufferTools unit and verify legacy inline symbols.
# Usage: JIELI_TOOLCHAIN=/path/to/jieli/toolchain sh firmware/lxr_fm1/build_buffertools.sh
set -eu

HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
LXR="$ROOT/firmware/lxr"
SRC="$LXR/mainboard/LxrStm32/src"
DSP="$SRC/DSPAudio"
INC="$HERE/include"
OUT="$HERE/build/buffertools"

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

mkdir -p "$OUT"
rm -f "$OUT"/*.o "$OUT"/*.symbols
CFLAGS="-target $TARGET -std=c11 -fgnu89-inline -Os -ffunction-sections -fdata-sections -Wall -Wextra"
INCLUDES="-I$INC -I$DSP -I$SRC"

echo "CC BufferTools.c (pinned upstream source)"
# shellcheck disable=SC2086
"$CC" $CFLAGS $INCLUDES -c "$DSP/BufferTools.c" -o "$OUT/BufferTools.o"

"$OBJDUMP" -t "$OUT/BufferTools.o" > "$OUT/BufferTools.symbols"

# In C11 mode Clang otherwise emits no external definitions for these
# upstream inline functions. Verify the compatibility flag did its job.
for symbol in \
    bufferTool_addBuffers \
    bufferTool_addBuffersSaturating \
    bufferTool_addBuffersSaturatingWithGain \
    bufferTool_subBuffersSaturating \
    bufferTool_copyWithGain \
    bufferTool_clearBuffer \
    bufferTool_addGain \
    bufferTool_addGainDithered \
    bufferTool_addGainInterpolated \
    bufferTool_mulInt \
    bufferTool_multiplyWithFloatBuffer \
    bufferTool_multiplyWithFloatBufferDithered \
    bufferTool_moveBuffer
do
    if ! grep -Eq "[[:space:]]$symbol$" "$OUT/BufferTools.symbols"; then
        echo "error: missing exported symbol: $symbol" >&2
        exit 1
    fi
done

echo "PASS: BufferTools compiled and all 13 legacy inline symbols are exported."
echo "NOTE: compile/symbol check only; dither/RNG linking, full DSP build and device audio remain unverified."
