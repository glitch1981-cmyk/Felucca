#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Host-test the BPM-only provider used by the original LXR LFO sync code.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
CC="${CC:-cc}"
TMP="${TMPDIR:-/tmp}/lxr-fm1-tempo-$$"
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
mkdir -p "$TMP"
"$CC" -std=c11 -Wall -Wextra -Werror -I"$HERE/include" \
    "$HERE/tempo_fm1.c" "$HERE/tests/test_tempo_provider.c" -o "$TMP/test_tempo"
"$TMP/test_tempo"
echo "PASS: LXR LFO BPM provider default and update semantics"
