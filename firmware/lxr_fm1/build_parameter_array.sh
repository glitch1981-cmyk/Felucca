#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile the original LXR parameter bindings plus FM-1-owned note storage.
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
OUT="$HERE/build/parameter_array"
mkdir -p "$OUT"
CFLAGS="-target $TARGET ${LXR_CPU_FLAGS:-} -std=c11 -fgnu89-inline -Os -ffunction-sections -fdata-sections -Wall -Wextra"
INCLUDES="-I$HERE/include -I$DSP -I$MIDI -I$SRC"
echo "CC original ParameterArray.c"
# shellcheck disable=SC2086
"$CC" $CFLAGS $INCLUDES -c "$MIDI/ParameterArray.c" -o "$OUT/ParameterArray.o"
"$CC" $CFLAGS $INCLUDES -c "$HERE/midi_state_fm1.c" -o "$OUT/midi_state_fm1.o"
"$OBJDUMP" -t "$OUT/ParameterArray.o" > "$OUT/ParameterArray.symbols"
"$OBJDUMP" -t "$OUT/midi_state_fm1.o" > "$OUT/midi_state_fm1.symbols"
for required in parameterArray_init paramArray_setParameter; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/ParameterArray.symbols"; then
        echo "error: original parameter-array entry point missing: $required" >&2
        exit 1
    fi
done
if ! grep -Eq "[[:space:]]midi_NoteOverride$" "$OUT/midi_state_fm1.symbols"; then
    echo "error: FM-1 note-override storage missing" >&2
    exit 1
fi
echo "PASS: original parameter bindings and FM-1 note-override storage compiled for $TARGET."
echo "NOTE: compile-only; parameter initialization order and complete DSP link remain pending."
