#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile original pinned LXR dither.c with the host-only deterministic RNG.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
LXR="$HERE/../lxr"
DSP="$LXR/mainboard/LxrStm32/src/DSPAudio"
SRC="$LXR/mainboard/LxrStm32/src"
EXPECTED_LXR=dee49689f3f0cdf8f9b7b5e79628cfdca1b79394
ACTUAL_LXR="$(git -C "$LXR" rev-parse HEAD)"
if [ "$ACTUAL_LXR" != "$EXPECTED_LXR" ]; then
    echo "error: firmware/lxr is at $ACTUAL_LXR, expected $EXPECTED_LXR" >&2
    exit 1
fi
CC="${CC:-cc}"
TMP="${TMPDIR:-/tmp}/lxr-fm1-dither-$$"
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
mkdir -p "$TMP"
"$CC" -std=c11 -fgnu89-inline -Wall -Wextra -Werror \
    -I"$HERE/include" -I"$DSP" -I"$SRC" \
    "$DSP/dither.c" "$HERE/random_fm1.c" "$HERE/tests/lxr_test_rng.c" "$HERE/tests/test_dither.c" \
    -o "$TMP/test_dither"
"$TMP/test_dither"
echo "PASS: original LXR dither repeatability test with host-only RNG"
