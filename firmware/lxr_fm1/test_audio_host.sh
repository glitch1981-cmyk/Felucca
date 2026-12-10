#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Host-test the ALNK0 double-buffer ISR using a host-only BSP API stub.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
CC="${CC:-cc}"
TMP="${TMPDIR:-/tmp}/lxr-fm1-audio-host-$$"
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
mkdir -p "$TMP"
"$CC" -std=c11 -Wall -Wextra -Werror \
    -I"$HERE/tests/host_bsp" -I"$HERE/include" \
    "$HERE/audio_host.c" "$HERE/tests/test_audio_host.c" -o "$TMP/test_audio_host"
"$TMP/test_audio_host"
echo "PASS: ALNK0 host ISR renders free half and handles renderer/index faults"
