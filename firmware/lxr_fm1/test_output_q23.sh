#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Host-test the LXR dual-stereo-bus to FM-1 signed-Q23 output adapter.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
CC="${CC:-cc}"
TMP="${TMPDIR:-/tmp}/lxr-fm1-q23-$$"
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
mkdir -p "$TMP"
"$CC" -std=c11 -Wall -Wextra -Werror -I"$HERE/include" \
    "$HERE/tests/test_output_q23.c" -o "$TMP/test_output_q23"
"$TMP/test_output_q23"
echo "PASS: LXR stereo buses convert and sum to signed FM-1 Q23"
