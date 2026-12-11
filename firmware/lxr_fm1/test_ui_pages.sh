#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
CC="${CC:-cc}"
OUT="${TMPDIR:-/tmp}/lxr-fm1-ui-pages-test"
"$CC" -std=c11 -Wall -Wextra -Werror \
  -I"$ROOT/firmware/lxr/front/LxrAvr" \
  -I"$ROOT/firmware/lxr_fm1/include" \
  "$ROOT/firmware/lxr_fm1/src/lxr_fm1_ui_pages.c" \
  "$ROOT/firmware/lxr_fm1/tests/test_ui_pages.c" \
  -o "$OUT"
"$OUT"
rm -f "$OUT"
echo "LXR FM-1 UI page descriptor tests passed"
