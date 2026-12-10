#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Create an FM-1 block-render Oscillator copy without user samples or dead scalar APIs.
# The pinned upstream submodule is never modified.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
LXR="$ROOT/firmware/lxr"
DSP="$LXR/mainboard/LxrStm32/src/DSPAudio"
OUT="$HERE/build/oscillator"
EXPECTED_LXR=dee49689f3f0cdf8f9b7b5e79628cfdca1b79394
ACTUAL_LXR="$(git -C "$LXR" rev-parse HEAD)"
if [ "$ACTUAL_LXR" != "$EXPECTED_LXR" ]; then
    echo "error: firmware/lxr is at $ACTUAL_LXR, expected $EXPECTED_LXR" >&2
    exit 1
fi
python3 "$HERE/prepare_oscillator.py" \
    --source "$DSP/Oscillator.c" \
    --header "$DSP/Oscillator.h" \
    --out-dir "$OUT"
echo "NOTE: source preparation only; pi32v2 compile remains pending. The APSR path belongs to removed, unreferenced single-sample APIs."
