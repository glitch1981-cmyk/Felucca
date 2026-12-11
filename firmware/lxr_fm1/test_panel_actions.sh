#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
CC="${CC:-cc}"
TMP="${TMPDIR:-/tmp}/lxr-fm1-panel-actions-$$"
trap 'rm -f "$TMP"' EXIT HUP INT TERM
"$CC" -std=c11 -Wall -Wextra -Werror -pedantic \
  -I"$ROOT/firmware/lxr_fm1/include" \
  "$ROOT/firmware/lxr_fm1/src/lxr_fm1_sequencer_edit.c" \
  "$ROOT/firmware/lxr_fm1/src/lxr_fm1_panel_actions.c" \
  "$ROOT/firmware/lxr_fm1/tests/test_panel_actions.c" -o "$TMP"
"$TMP"
echo "LXR FM-1 panel clear-action tests passed"
