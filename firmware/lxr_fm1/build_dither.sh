#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile the original LXR dither helper for the FM-1 target.
# The RNG provider is intentionally a separate unresolved platform dependency.
# Usage: JIELI_TOOLCHAIN=/path/to/jieli/toolchain sh firmware/lxr_fm1/build_dither.sh
set -eu

HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
LXR="$ROOT/firmware/lxr"
SRC="$LXR/mainboard/LxrStm32/src"
DSP="$SRC/DSPAudio"
INC="$HERE/include"
OUT="$HERE/build/dither"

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

echo "CC dither.c (pinned upstream source)"
# shellcheck disable=SC2086
"$CC" $CFLAGS $INCLUDES -c "$DSP/dither.c" -o "$OUT/dither.o"
"$OBJDUMP" -t "$OUT/dither.o" > "$OUT/dither.symbols"

if ! grep -Eq '[[:space:]]dither_process$' "$OUT/dither.symbols"; then
    echo "error: dither_process symbol was not emitted" >&2
    exit 1
fi
if ! grep -Eq 'UND.*[[:space:]]GetRngValue "$OUT/dither.symbols"; then
    echo "error: expected unresolved GetRngValue provider not found" >&2
    exit 1
fi

echo "PASS: original dither.c compiled; dither_process exported; GetRngValue remains an explicit provider dependency."
echo "NOTE: compile/symbol check only; no RNG implementation, final link or device audio test."
 "$OUT/dither.symbols"; then
    echo "error: expected unresolved GetRngValue provider not found" >&2
    exit 1
fi

echo "PASS: original dither.c compiled; dither_process exported; GetRngValue remains an explicit provider dependency."
echo "NOTE: compile/symbol check only; no RNG implementation, final link or device audio test."
