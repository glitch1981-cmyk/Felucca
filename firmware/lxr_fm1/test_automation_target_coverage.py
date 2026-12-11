#!/usr/bin/env python3
"""Audit the original LXR modulation target list against the FM-1 DSP bridge."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
UPSTREAM = ROOT / "firmware" / "lxr"
TARGETS = UPSTREAM / "front" / "LxrAvr" / "Menu" / "Cc2Text.c"
FRONT_PANEL = UPSTREAM / "mainboard" / "LxrStm32" / "src" / "MIDI" / "frontPanelParser.c"
DSP = ROOT / "firmware" / "lxr_fm1" / "src" / "lxr_fm1_dsp_automation.c"


def uncomment(text: str) -> str:
    # Strip // first: the original source has comment lines beginning with //**,
    # which otherwise look like the start of a /* ... */ block to a naive regex.
    text = re.sub(r"//.*?$", "", text, flags=re.MULTILINE)
    return re.sub(r"/\*[\s\S]*?\*/", "", text)


target_source = uncomment(TARGETS.read_text(encoding="utf-8"))
array_start = target_source.index("modTargets[]")
array_end = target_source.index("};", array_start)
target_names = set(re.findall(r"\bPAR_[A-Z0-9_]+\b", target_source[array_start:array_end]))
target_names.discard("PAR_NONE")
if len(target_names) != 204:
    raise SystemExit(f"expected 204 unique active UI targets, found {len(target_names)}")

dsp_source = DSP.read_text(encoding="utf-8")
dispatch_start = dsp_source.index("static uint8_t apply_lxr_parameter")
dispatch_end = dsp_source.index("static uint8_t automation_dispatch", dispatch_start)
dispatch = dsp_source[dispatch_start:dispatch_end]
supported = set(re.findall(r"\bcase\s+(PAR_[A-Z0-9_]+)", dispatch))

# These original parameter families are dispatched by bounded contiguous ranges.
for family in ("WAVE_LFO", "RETRIGGER_LFO", "SYNC_LFO", "OFFSET_LFO"):
    first = f"PAR_{family}1"
    last = f"PAR_{family}6"
    if re.search(rf"parameter\s*>=\s*{first}\s*&&\s*parameter\s*<=\s*{last}", dispatch):
        supported.update(f"PAR_{family}{voice}" for voice in range(1, 7))

unsupported = target_names - supported
expected_unsupported = {f"PAR_VEL_DEST_{voice}" for voice in range(1, 7)}
if unsupported != expected_unsupported:
    missing = sorted(unsupported - expected_unsupported)
    unexpectedly_supported = sorted(expected_unsupported - unsupported)
    raise SystemExit(
        "automation target coverage mismatch; "
        f"unimplemented={missing}, expected-special-but-dispatched={unexpectedly_supported}"
    )

ui_setter_start = dsp_source.index("uint8_t lxr_fm1_dsp_apply_sound_parameter")
ui_setter_end = dsp_source.index("uint16_t lxr_fm1_dsp_get_velocity_target", ui_setter_start)
ui_setter = dsp_source[ui_setter_start:ui_setter_end]
if "midiParser_originalCcValues[parameter] = value;" not in ui_setter:
    raise SystemExit("direct UI sound edits must refresh the original CC baseline")
if "modNode_originalValueChanged(parameter);" not in ui_setter:
    raise SystemExit("direct UI sound edits must refresh modulation baselines")

bridge_header = (ROOT / "firmware" / "lxr_fm1" / "include" / "lxr_fm1_automation_bridge.h").read_text(encoding="utf-8")
midi_state = (ROOT / "firmware" / "lxr_fm1" / "midi_state_fm1.c").read_text(encoding="utf-8")
if "#define LXR_FM1_AUTOMATION_VALUE_COUNT 228u" not in bridge_header:
    raise SystemExit("original-value table must include all 228 sound parameter slots (0..227)")
if "#define LXR_FM1_MIDI_CC_VALUE_COUNT 0xffu" not in (ROOT / "firmware" / "lxr_fm1" / "include" / "MidiParser.h").read_text(encoding="utf-8"):
    raise SystemExit("original MIDI CC baseline capacity must match upstream [0xff]")
if "midiParser_originalCcValues[LXR_FM1_MIDI_CC_VALUE_COUNT]" not in midi_state:
    raise SystemExit("FM-1 original CC storage must use the upstream 255-byte capacity")

front_panel = uncomment(FRONT_PANEL.read_text(encoding="utf-8"))
if "FRONT_CC_VELO_TARGET" not in front_panel or "modNode_setDestination" not in front_panel:
    raise SystemExit("dedicated original velocity-target assignment path not found")

print(f"PASS: {len(target_names)} active LXR UI targets; {len(supported & target_names)} have DSP CC/CC2 setters.")
print("PASS: direct UI edits refresh original CC and modulation baselines.")
print("PASS: six PAR_VEL_DEST selectors remain excluded for the dedicated modNode_setDestination path.")
