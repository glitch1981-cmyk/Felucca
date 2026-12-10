#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile only immutable LXR v1 data translation units for FM-1.
# Usage: JIELI_TOOLCHAIN=/path/to/jieli/toolchain firmware/lxr_fm1/build_tables.sh
set -eu

HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
LXR="$ROOT/firmware/lxr"
SRC="$LXR/mainboard/LxrStm32/src"
DSP="$SRC/DSPAudio"
INC="$HERE/include"
OUT="$HERE/build/tables"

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

# These files contain only fixed tables/assets and no runtime peripheral I/O.
# INCCM is deliberately redirected to .rodata.lxr, which the FM-1 linker
# places in XIP Flash; do not copy these 135,794 bytes into RAM at startup.
for unit in wavetable transientTables squareRootLut Samples; do
    echo "CC $unit.c"
    # shellcheck disable=SC2086
    "$CC" $CFLAGS $INCLUDES -c "$DSP/$unit.c" -o "$OUT/$unit.o"
done

OBJDUMP="$JIELI_TOOLCHAIN/common/bin/objdump"
if [ -x "$OBJDUMP" ]; then
    for obj in "$OUT"/*.o; do
        echo "SECTIONS $(basename "$obj")"
        "$OBJDUMP" -h "$obj" | grep -E '(^Sections:|\.rodata|\.text|\.data|\.bss)' || true
    done
fi

echo "PASS: immutable LXR data translation units compiled."
echo "NOTE: this is a compile-only check; no final link, image, or device test."
