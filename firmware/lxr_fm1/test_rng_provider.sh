#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Host-only deterministic provider test; never used by production firmware.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
LXR="$HERE/../lxr"
DSP="$LXR/mainboard/LxrStm32/src/DSPAudio"
SRC="$LXR/mainboard/LxrStm32/src"
CC="${CC:-cc}"
TMP="${TMPDIR:-/tmp}/lxr-fm1-rng-$$"
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
mkdir -p "$TMP"
"$CC" -std=c11 -fgnu89-inline -Wall -Wextra -Werror \
    -I"$HERE/include" -I"$DSP" -I"$SRC" \
    "$HERE/random_fm1.c" "$HERE/tests/lxr_test_rng.c" "$HERE/tests/test_rng_provider.c" \
    -o "$TMP/test_rng_provider"
"$TMP/test_rng_provider"
echo "PASS: deterministic host RNG provider"
