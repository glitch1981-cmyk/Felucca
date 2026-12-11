#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Exercise the direct UI modulation-target adapter while discarding unrelated
# DSP sections; modNode_setDestination is replaced by a recording test double.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
LXR="$ROOT/firmware/lxr"
SRC="$LXR/mainboard/LxrStm32/src"
DSP="$SRC/DSPAudio"
MIDI="$SRC/MIDI"
CC="${CC:-cc}"
OUT="${TMPDIR:-/tmp}/lxr-fm1-dsp-target-select-test"
"$CC" -std=c11 -ffunction-sections -fdata-sections -Wall -Wextra \
  -I"$HERE/include" -I"$DSP" -I"$MIDI" -I"$SRC" \
  "$HERE/src/lxr_fm1_dsp_automation.c" \
  "$HERE/tests/test_dsp_target_select.c" \
  -Wl,--gc-sections -o "$OUT"
"$OUT"
rm -f "$OUT"
echo "LXR FM-1 direct modulation-target setter tests passed"
