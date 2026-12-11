#!/usr/bin/env python3
"""Source-level guard for the LXR-only FM-1 panel/UI integration."""
from pathlib import Path

root = Path(__file__).resolve().parents[2]
ui = (root / "firmware/src/ui_input.c").read_text()
build = (root / "tools/build.py").read_text()

required_ui = (
    "lxr_fm1_ui_state_turn_algorithm(state, s)",
    "lxr_fm1_ui_state_turn_select(state, s)",
    "lxr_fm1_ui_state_turn_knob(",
    "case B_ENV:",
    "case B_LFO:",
    "case B_FX:",
    "case B_SCL:",
    "led_put(nl, panel.btn[B_HOME]",
    "led_put(nl, panel.btn[B_EDIT]",
    "led_put(nl, panel.btn[B_LFO]",
    "led_put(nl, panel.btn[B_SCL]",
    'case B_SEQ:\\n            ui_message("LXR SEQ NOT READY");',
    "Never start Felucca's native sequencer in an LXR build.",
    "if (song.playing || chain_busy() || seq_counting())\\n                    transport_req = 2;",
    'else\\n                    ui_message("LXR SEQ NOT READY");',
)
missing = [token for token in required_ui if token not in ui]
if missing:
    raise SystemExit("missing LXR panel/UI routing: " + ", ".join(missing))

if '"-Ifirmware/lxr/front/LxrAvr"' not in build:
    raise SystemExit("LXR app compile is missing the upstream Parameters.h include path")

print("LXR FM-1 panel/UI source wiring checks passed")
