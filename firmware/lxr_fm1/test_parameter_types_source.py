#!/usr/bin/env python3
"""Compare the FM-1 datatype table against the pinned original LXR menu sources."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
UPSTREAM = ROOT / "firmware" / "lxr" / "front" / "LxrAvr"
MENU_C = UPSTREAM / "Menu" / "menu.c"
MENU_H = UPSTREAM / "Menu" / "menu.h"
MENU_TEXT = UPSTREAM / "Menu" / "MenuText.h"
PORT = ROOT / "firmware" / "lxr_fm1" / "src" / "lxr_fm1_ui_parameter_types.c"


def enum_values(source: str, enum_name: str) -> dict[str, int]:
    source = re.sub(r"//.*?$", "", source, flags=re.MULTILINE)
    source = re.sub(r"/\*[\s\S]*?\*/", "", source)
    match = re.search(rf"enum\s+{enum_name}\s*\{{([\s\S]*?)\}}", source)
    if not match:
        raise SystemExit(f"missing enum {enum_name}")
    values: dict[str, int] = {}
    value = -1
    for token in match.group(1).split(","):
        token = token.strip()
        if not token:
            continue
        item = re.fullmatch(r"([A-Za-z_]\w*)(?:\s*=\s*(\d+))?", token)
        if not item:
            raise SystemExit(f"unparsed {enum_name} item: {token}")
        if item.group(2) is not None:
            value = int(item.group(2))
        else:
            value += 1
        values[item.group(1)] = value
    return values


menu_c = MENU_C.read_text(encoding="utf-8")
menu_h = MENU_H.read_text(encoding="utf-8")
menu_text = MENU_TEXT.read_text(encoding="utf-8")
port = PORT.read_text(encoding="utf-8")
dtype_values = enum_values(menu_h, "Datatypes")
menu_values = {
    name: int(value)
    for name, value in re.findall(r"^#define\s+(MENU_[A-Z0-9_]+)\s+(\d+)", menu_text, re.MULTILINE)
}

lines = menu_c.splitlines()
start = next(i for i, line in enumerate(lines) if "parameter_dtypes[NUM_PARAMS]" in line)
end = next(i for i in range(start + 1, len(lines)) if lines[i].strip() == "};")
expected = []
for line in lines[start + 1:end]:
    line = re.sub(r"//.*?$", "", line)
    item = re.search(r"/\*\s*([A-Z0-9_]+)\s*\*/\s*(.*)", line)
    if not item:
        continue
    expression = item.group(2).strip().rstrip(",").strip()
    dtype = re.search(r"DTYPE_[A-Za-z0-9_]+", expression)
    menu = re.search(r"MENU_[A-Z0-9_]+", expression)
    if not dtype or dtype.group(0) not in dtype_values:
        raise SystemExit(f"unknown parameter dtype expression: {expression}")
    encoded = dtype_values[dtype.group(0)]
    if menu:
        menu_name = menu.group(0)
        if menu_name not in menu_values:
            raise SystemExit(f"unknown menu ID: {menu_name}")
        encoded |= menu_values[menu_name] << 4
    expected.append(encoded)

if len(expected) != 273:
    raise SystemExit(f"expected 273 original parameter types, found {len(expected)}")

port_match = re.search(
    r"parameter_type_codes\[LXR_FM1_UI_PARAMETER_COUNT\]\s*=\s*\{([\s\S]*?)\};",
    port,
)
if not port_match:
    raise SystemExit("FM-1 parameter type table not found")
actual = [int(value) for value in re.findall(r"\b(\d+)u\s*/\*", port_match.group(1))]
if actual != expected:
    first = next((i for i, pair in enumerate(zip(actual, expected)) if pair[0] != pair[1]), None)
    raise SystemExit(f"parameter type table differs from upstream at index {first}")

menu_arrays = {
    "MENU_FILTER": "filterTypes",
    "MENU_WAVEFORM": "waveformNames",
    "MENU_AUDIO_OUT": "outputNames",
    "MENU_ROLL_RATES": "rollRateNames",
    "MENU_SYNC_RATES": "syncRateNames",
    "MENU_LFO_WAVES": "lfoWaveNames",
    "MENU_RETRIGGER": "retriggerNames",
    "MENU_NEXT_PATTERN": "nextPatternNames",
    "MENU_SEQ_QUANT": "quantisationNames",
    "MENU_TRANS": "transientNames",
    "MENU_MIDI": "midiModes",
    "MENU_MIDI_ROUTING": "midiRoutingNames",
    "MENU_MIDI_FILTERING": "midiFilterNames",
    "MENU_PPQ": "ppqNames",
}
counts = {}
for menu_name, array_name in menu_arrays.items():
    array = re.search(
        rf"{array_name}\s*\[\]\s*\[[^]]+\]\s*PROGMEM\s*=\s*\{{\s*\{{\s*(\d+)\s*\}}",
        menu_text,
    )
    if not array:
        raise SystemExit(f"missing option count for {menu_name}/{array_name}")
    counts[menu_values[menu_name]] = int(array.group(1))

counts_match = re.search(r"menu_entry_counts\[15\]\s*=\s*\{([^}]*)\}", port)
if not counts_match:
    raise SystemExit("FM-1 menu entry count table not found")
actual_counts = [int(value) for value in re.findall(r"(\d+)u", counts_match.group(1))]
expected_counts = [0] + [counts[index] for index in range(1, 15)]
if actual_counts != expected_counts:
    raise SystemExit(f"menu entry counts differ: {actual_counts} != {expected_counts}")

print("PASS: all 273 parameter datatype/menu codes match the pinned original LXR table.")
print("PASS: all 14 menu option counts match the original MenuText.h (sample/WAV entries excluded).")
