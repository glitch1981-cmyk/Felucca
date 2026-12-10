#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile the pinned original LXR MIDI parser without linking it into the FM-1 DSP image.
# This exposes the exact parser entry points and dependency surface before integration.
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
NM="${LXR_NM:-$JIELI_TOOLCHAIN/pi32v2/bin/nm}"
if [ ! -x "$CC" ] && ! command -v "$CC" >/dev/null 2>&1; then
    echo "error: compiler not found: $CC" >&2
    exit 1
fi
OUT="$HERE/build/midi_parser"
mkdir -p "$OUT"
CFLAGS="-target $TARGET ${LXR_CPU_FLAGS:-} -std=c11 -fgnu89-inline -Os -ffunction-sections -fdata-sections -Wall -Wextra"
INCLUDES="-I$HERE/include -I$DSP -I$MIDI -I$SRC/Sequencer -I$SRC/Hardware/USB -I$SRC/Hardware/SD_FAT -I$LXR/mainboard/LxrStm32/Libraries/STM32_USB_Device_Library/Core/inc -I$LXR/mainboard/LxrStm32/Libraries/STM32_USB_OTG_Driver/inc -I$SRC"
echo "CC pinned original MidiParser.c (compile-only dependency audit)"
# shellcheck disable=SC2086
"$CC" $CFLAGS $INCLUDES -c "$MIDI/MidiParser.c" -o "$OUT/MidiParser.o"
"$OBJDUMP" -t "$OUT/MidiParser.o" > "$OUT/MidiParser.symbols"
"$NM" -u "$OUT/MidiParser.o" > "$OUT/MidiParser.undefined"
for required in midiParser_ccHandler midiParser_originalCcValues; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/MidiParser.symbols"; then
        echo "error: original MIDI parser entry point missing: $required" >&2
        exit 1
    fi
done
echo "PASS: original MidiParser.c compiles for $TARGET."
echo "The object is intentionally not linked into the FM-1 image."
echo "Undefined symbols are recorded at $OUT/MidiParser.undefined for dependency review."
