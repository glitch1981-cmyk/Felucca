#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Host-test the LXR dual-stereo-bus to FM-1 signed-24-bit-left-justified output adapter.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
CC="${CC:-cc}"
TMP="${TMPDIR:-/tmp}/lxr-fm1-24lj-$$"
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
mkdir -p "$TMP"
"$CC" -std=c11 -Wall -Wextra -Werror -I"$HERE/include" \
    "$HERE/tests/test_output_24lj.c" -o "$TMP/test_output_24lj"
"$TMP/test_output_24lj"
echo "PASS: LXR stereo buses convert and sum to signed FM-1 24-bit-left-justified"
