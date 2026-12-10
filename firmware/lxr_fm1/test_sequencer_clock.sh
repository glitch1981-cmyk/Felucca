#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
CC="${CC:-cc}"
TMP="${TMPDIR:-/tmp}/lxr-fm1-seq-clock-$$"
trap 'rm -f "$TMP"' EXIT HUP INT TERM
"$CC" -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g \
  -I"$ROOT/firmware/lxr_fm1/include" \
  "$ROOT/firmware/lxr_fm1/src/lxr_fm1_sequencer_clock.c" \
  "$ROOT/firmware/lxr_fm1/tests/test_sequencer_clock.c" -o "$TMP"
"$TMP"
echo "LXR sequencer clock tests passed"
