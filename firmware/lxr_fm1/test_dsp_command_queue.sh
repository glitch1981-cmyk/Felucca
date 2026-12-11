#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
CC="${CC:-cc}"
TMP="${TMPDIR:-/tmp}/lxr-fm1-dsp-command-queue-$$"
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
mkdir -p "$TMP"
"$CC" -std=c11 -Wall -Wextra -Werror \
    -I"$HERE/include" \
    "$HERE/src/lxr_fm1_dsp_command_queue.c" \
    "$HERE/tests/test_dsp_command_queue.c" \
    -o "$TMP/test_dsp_command_queue"
"$TMP/test_dsp_command_queue"
