#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Build the pinned LXR DSP for the host, then exercise all six voices through
# the original mixer with a deterministic test-only RNG provider.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
export LXR_CC="${LXR_CC:-clang}"
CC="${CC:-$LXR_CC}"
export JIELI_TOOLCHAIN="${JIELI_TOOLCHAIN:-/usr}"
export LXR_TARGET="${LXR_TARGET:-x86_64-linux-gnu}"
export LXR_OBJDUMP="${LXR_OBJDUMP:-objdump}"
export LXR_LD="${LXR_LD:-ld}"
export LXR_NM="${LXR_NM:-nm}"

sh "$HERE/build_dsp_objects.sh"

DSP="$ROOT/firmware/lxr/mainboard/LxrStm32/src/DSPAudio"
SRC="$ROOT/firmware/lxr/mainboard/LxrStm32/src"
OUT="$HERE/build/dsp_render_test"
mkdir -p "$OUT"
"$CC" -std=c11 -fgnu89-inline -Wall -Wextra -Werror \
    -I"$HERE/include" -I"$DSP" -I"$SRC/MIDI" -I"$SRC" \
    "$HERE/tests/test_dsp_render.c" "$HERE/tests/lxr_test_rng.c" \
    "$HERE/src/lxr_fm1_automation_bridge.c" \
    "$HERE/src/lxr_fm1_sequencer_automation.c" \
    "$HERE/build/dsp_link/lxr_dsp_host.reloc.o" -lm \
    -o "$OUT/test_dsp_render"
"$OUT/test_dsp_render"
