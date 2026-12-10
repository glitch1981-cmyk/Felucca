#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile the 16-frame original LXR mixer -> FM-1 PCM adapter for pi32v2.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
LXR="$ROOT/firmware/lxr"
SRC="$LXR/mainboard/LxrStm32/src"
DSP="$SRC/DSPAudio"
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
OUT="$HERE/build/render_adapter"
mkdir -p "$OUT"
CFLAGS="-target $TARGET ${LXR_CPU_FLAGS:-} -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra"
INCLUDES="-I$HERE/include -I$DSP -I$SRC"
echo "CC LXR-to-ALNK0 render adapter"
# shellcheck disable=SC2086
"$CC" $CFLAGS $INCLUDES -c "$HERE/render_adapter.c" -o "$OUT/render_adapter.o"
"$OBJDUMP" -t "$OUT/render_adapter.o" > "$OUT/render_adapter.symbols"
if ! grep -Eq "[[:space:]]lxr_fm1_render_audio_half$" "$OUT/render_adapter.symbols"; then
    echo "error: FM-1 render callback missing" >&2
    exit 1
fi
if ! grep -Eq "UND.*[[:space:]]mixer_calcNextSampleBlock$" "$OUT/render_adapter.symbols"; then
    echo "error: original LXR mixer link dependency missing" >&2
    exit 1
fi
echo "PASS: 16-frame LXR mixer output adapter compiled for $TARGET."
echo "NOTE: mixer and six-voice DSP objects are not yet linked."
