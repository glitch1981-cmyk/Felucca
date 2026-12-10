#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Exercise the production timer-seeded PRNG with a host-supplied timer value.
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
    -DLXR_FM1_RNG_HOST_TEST -I"$HERE/include" -I"$HERE/tests/host_bsp" -I"$DSP" -I"$SRC" \
    "$HERE/random_fm1.c" "$HERE/lxr_fm1_rng_timer.c" "$HERE/tests/test_rng_provider.c" \
    -o "$TMP/test_rng_provider"
"$TMP/test_rng_provider"
echo "PASS: timer-seeded LXR RNG provider"
