#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Host tests for the source-identical MIDI detune subset used by Oscillator.c.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
CC="${CC:-cc}"
TMP="${TMPDIR:-/tmp}/lxr-fm1-midi-detune-$$"
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
mkdir -p "$TMP"
"$CC" -std=c11 -Wall -Wextra -Werror -I"$HERE/include" \
    "$HERE/midi_detune_compat.c" "$HERE/tests/test_midi_detune.c" \
    -lm -o "$TMP/test_midi_detune"
"$TMP/test_midi_detune"
echo "PASS: pinned LXR MIDI detune compatibility vectors"
