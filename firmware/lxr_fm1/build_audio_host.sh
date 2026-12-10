#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile the CPU0 ALNK0 host against the exact pinned FM-1 BSP.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
BSP="$ROOT/firmware/bsp"
EXPECTED_BSP=9670b5d34082700d0a7413eb6264abe1756c0ece
ACTUAL_BSP="$(git -C "$BSP" rev-parse HEAD)"
if [ "$ACTUAL_BSP" != "$EXPECTED_BSP" ]; then
    echo "error: firmware/bsp is at $ACTUAL_BSP, expected $EXPECTED_BSP" >&2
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
OUT="$HERE/build/audio_host"
mkdir -p "$OUT"
CFLAGS="-target $TARGET -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra"
INCLUDES="-I$HERE/include -I$BSP/chip -I$BSP/boards/fm1"
echo "CC CPU0 ALNK0 audio host"
# shellcheck disable=SC2086
"$CC" $CFLAGS $INCLUDES -c "$HERE/audio_host.c" -o "$OUT/audio_host.o"
# The BSP ISR wrapper is target assembly, not a C function. Generate only
# ALNK0's wrapper: the other BSP wrapper is TIMER5 and belongs to the system
# tick, which this audio-only stage does not start.
sed '/^[[:space:]]*FM1_ISR isr_timer5,/d' "$BSP/chip/fm1_isr.S" > "$OUT/fm1_alnk0_isr.S"
"$CC" -target "$TARGET" -c "$OUT/fm1_alnk0_isr.S" -o "$OUT/fm1_isr.o"
"$OBJDUMP" -t "$OUT/audio_host.o" > "$OUT/audio_host.symbols"
"$OBJDUMP" -t "$OUT/fm1_isr.o" > "$OUT/fm1_isr.symbols"
for required in fm1_alnk0_irq lxr_fm1_audio_start lxr_fm1_audio_stop lxr_fm1_audio_fault; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/audio_host.symbols"; then
        echo "error: required audio-host symbol missing: $required" >&2
        exit 1
    fi
done
if ! grep -Eq "[[:space:]]isr_alnk0$" "$OUT/fm1_isr.symbols"; then
    echo "error: BSP ALNK0 assembly wrapper missing isr_alnk0" >&2
    exit 1
fi
if ! grep -Eq "UND.*[[:space:]]lxr_fm1_render_audio_half$" "$OUT/audio_host.symbols"; then
    echo "error: expected renderer link boundary missing" >&2
    exit 1
fi
echo "PASS: CPU0 ALNK0 host and pinned BSP ISR assembly compiled for $TARGET."
echo "NOTE: renderer remains an explicit unresolved link boundary; no DSP link or audio device test."
