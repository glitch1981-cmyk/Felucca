#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Native host tests for the FM-1 ARM DSP compatibility primitives.
set -eu

HERE="$(cd "$(dirname "$0")" && pwd)"
CC="${CC:-cc}"
TMP="${TMPDIR:-/tmp}/lxr-fm1-arm-compat-$$"
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
mkdir -p "$TMP"

"$CC" -std=c11 -Wall -Wextra -Werror \
    -I"$HERE/include" \
    "$HERE/tests/test_arm_compat.c" \
    -o "$TMP/test_arm_compat"
"$TMP/test_arm_compat"
echo "PASS: packed QADD16/QSUB16 and CMSIS CLZ compatibility tests"
