#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
CC="${CC:-cc}"
TMP="${TMPDIR:-/tmp}/lxr-fm1-seq-types-$$"
trap 'rm -f "$TMP"' EXIT HUP INT TERM
"$CC" -std=c11 -Wall -Wextra -Werror -pedantic \
  "$ROOT/firmware/lxr_fm1/tests/test_sequencer_types.c" -o "$TMP"
"$TMP"
echo "LXR sequencer storage ABI tests passed"
