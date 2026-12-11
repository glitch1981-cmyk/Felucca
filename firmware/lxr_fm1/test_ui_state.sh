#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
CC="${CC:-cc}"
OUT="${TMPDIR:-/tmp}/lxr-fm1-ui-state-test"
"$CC" -std=c11 -Wall -Wextra -Werror \
  -I"$ROOT/firmware/lxr/front/LxrAvr" \
  -I"$ROOT/firmware/lxr_fm1/include" \
  "$ROOT/firmware/lxr_fm1/src/lxr_fm1_ui_mod_targets.c" \
  "$ROOT/firmware/lxr_fm1/src/lxr_fm1_ui_parameter_types.c" \
  "$ROOT/firmware/lxr_fm1/src/lxr_fm1_ui_parameter_dispatch.c" \
  "$ROOT/firmware/lxr_fm1/src/lxr_fm1_ui_pages.c" \
  "$ROOT/firmware/lxr_fm1/src/lxr_fm1_ui_state.c" \
  "$ROOT/firmware/lxr_fm1/src/lxr_fm1_sequencer_automation.c" \
  "$ROOT/firmware/lxr_fm1/src/lxr_fm1_ui_value_format.c" \
  "$ROOT/firmware/lxr_fm1/tests/test_ui_state.c" \
  -o "$OUT"
"$OUT"
rm -f "$OUT"
echo "LXR FM-1 normalized UI state tests passed"
