#!/usr/bin/env python3
"""Source-level guard for the LXR-only FM-1 panel/UI integration."""
from pathlib import Path

root = Path(__file__).resolve().parents[2]
ui = (root / "firmware/src/ui_input.c").read_text()
ui_core = (root / "firmware/src/ui.c").read_text()
draw = (root / "firmware/src/ui_draw.c").read_text()
build = (root / "tools/build.py").read_text()

required_ui = (
    "lxr_fm1_ui_state_turn_algorithm(state, s)",
    "lxr_fm1_ui_state_turn_select(state, s)",
    "lxr_fm1_ui_state_turn_knob(",
    "case B_EDIT:",
    "case B_ENV:",
    "case B_LFO:",
    "case B_FX:",
    "case B_SCL:",
    "led_put(nl, panel.btn[B_HOME]",
    "led_put(nl, panel.btn[B_SEQ]",
    "led_put(nl, panel.btn[B_EDIT]",
    "led_put(nl, panel.btn[B_LFO]",
    "led_put(nl, panel.btn[B_SCL]",
    "selected_step_active = lxr_fm1_step_is_active(&selected_step)",
    "lxr_fm1_ui_state_enter_seq(state)",
    "lxr_fm1_ui_state_toggle_seq_step(state)",
    "lxr_fm1_ui_state_toggle_seq_bank(state)",
    "lxr_fm1_seq_app_start(fm1_ms)",
    "lxr_fm1_seq_app_stop()",
    "lxr_fm1_seq_app_running()",
)
missing = [token for token in required_ui if token not in ui]
if missing:
    raise SystemExit("missing LXR panel/UI routing: " + ", ".join(missing))

required_drawing = (
    '#include "../lxr_fm1/include/lxr_fm1_seq_app.h"',
    "static void draw_lxr_seq_graph(",
    "static void draw_lxr_seq_footer(",
    "LXR_SEQ_SUBSTEPS",
    "lxr_fm1_seq_app_step_read(",
    "draw_lxr_seq_graph(state)",
)
missing_drawing = [token for token in required_drawing
                   if token not in (ui_core if token.startswith("#include") else draw)]
if missing_drawing:
    raise SystemExit("missing LXR sequencer drawing integration: " +
                     ", ".join(missing_drawing))

if '"-Ifirmware/lxr/front/LxrAvr"' not in build:
    raise SystemExit("LXR app compile is missing the upstream Parameters.h include path")

print("LXR FM-1 panel/UI source wiring checks passed")
