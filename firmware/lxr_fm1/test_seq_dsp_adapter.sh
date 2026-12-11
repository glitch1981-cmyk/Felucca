#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
CC="${CC:-cc}"
TMP="${TMPDIR:-/tmp}/lxr-fm1-seq-dsp-adapter-$$"
trap 'rm -f "$TMP"' EXIT HUP INT TERM
"$CC" -std=c11 -Wall -Wextra -Werror -pedantic \
  -I"$ROOT/firmware/lxr_fm1/tests/stubs" \
  -I"$ROOT/firmware/lxr_fm1/include" \
  "$ROOT/firmware/lxr_fm1/src/lxr_fm1_seq_dsp_adapter.c" \
  "$ROOT/firmware/lxr_fm1/tests/test_seq_dsp_adapter.c" -o "$TMP"
"$TMP"
echo "LXR sequencer-to-DSP voice mapping tests passed"
