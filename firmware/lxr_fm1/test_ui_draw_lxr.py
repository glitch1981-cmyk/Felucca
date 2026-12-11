#!/usr/bin/env python3
"""Static contract checks for the LXR-only sequencer overview renderer."""
from pathlib import Path

root = Path(__file__).resolve().parents[2]
draw = (root / "firmware/src/ui_draw.c").read_text()
helper_start = draw.index("static void draw_lxr_seq_graph")
helper_end = draw.index("static void draw_lxr_seq_footer", helper_start)
helper = draw[helper_start:helper_end]
footer_start = helper_end
footer_end = draw.index("#endif", footer_start)
footer = draw[footer_start:footer_end]
page_start = draw.index("static void ui_draw_page")
page = draw[page_start:]

required = [
    "for (i = 0; i < 16u; i++)",
    "sub < LXR_SEQ_SUBSTEPS",
    "lxr_fm1_seq_app_step_read",
    "lxr_fm1_step_is_active",
    "lxr_fm1_step_volume",
    "lxr_fm1_seq_app_main_step_active",
    "cv_rect(x + (int32_t)sub",
    "!main_enabled ? T_RAISE",
    "index == state->seq_step",
    "(int32_t)baseline - 7",
    "cv_blit(0, graph_y())",
]
for token in required:
    assert token in helper, f"missing LXR grid behavior: {token}"

assert "seq_steps(" not in helper, "LXR renderer must not read Felucca native sequence storage"
assert "song.seq_mode" not in helper, "LXR renderer must not use Felucca native sequencer state"
assert '"16 MAIN STEPS"' in footer
assert '"EDIT: AUTO"' in footer
assert '"EDIT: STEP"' in footer
assert "if (state && state->seq_workspace)" in page
assert "draw_lxr_seq_graph(state);" in page
assert "draw_lxr_seq_footer(state);" in page
print("LXR sequencer overview renderer contract: PASS")
