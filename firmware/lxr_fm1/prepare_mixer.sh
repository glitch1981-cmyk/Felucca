#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Create an FM-1-safe copy of the original LXR mixer without editing the submodule.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
LXR="$ROOT/firmware/lxr"
EXPECTED_LXR=dee49689f3f0cdf8f9b7b5e79628cfdca1b79394
ACTUAL_LXR="$(git -C "$LXR" rev-parse HEAD)"
if [ "$ACTUAL_LXR" != "$EXPECTED_LXR" ]; then
    echo "error: firmware/lxr is at $ACTUAL_LXR, expected $EXPECTED_LXR" >&2
    exit 1
fi
OUT="$HERE/build/mixer"
python3 "$HERE/prepare_mixer.py" --source "$LXR/mainboard/LxrStm32/src/DSPAudio/mixer.c" --out "$OUT/mixer.c"
if grep -Eq 'GPIO|TriggerOut\.h|trigger_tickPhaseCounter' "$OUT/mixer.c"; then
    echo "error: STM32 or sequencer dependency remains in prepared mixer" >&2
    exit 1
fi
echo "PASS: FM-1 mixer source prepared from pinned LXR snapshot."
echo "NOTE: source preparation only; target compilation and DSP link are separate gates."
