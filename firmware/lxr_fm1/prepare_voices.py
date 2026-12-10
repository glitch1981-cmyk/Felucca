#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Prepare the four original LXR voice files without physical trigger side effects."""
import argparse
from pathlib import Path
import re

parser = argparse.ArgumentParser()
parser.add_argument("--source-dir", required=True)
parser.add_argument("--out-dir", required=True)
args = parser.parse_args()

source_dir = Path(args.source_dir)
out_dir = Path(args.out_dir)
out_dir.mkdir(parents=True, exist_ok=True)

for name in ("DrumVoice", "Snare", "CymbalVoice", "HiHat"):
    path = source_dir / f"{name}.c"
    source = path.read_text(encoding="utf-8")
    include = '#include "TriggerOut.h"'
    if source.count(include) != 1:
        raise SystemExit(f"{name}: expected exactly one TriggerOut include")
    source = source.replace(include + "\n", "")

    gate = re.compile(
        r"\n\t//turn off trigger signal if trigger gate mode is on and volume == 0\n"
        r"\tif\(trigger_isGateModeOn\(\)\)\n\t\{.*?\n\t\}\n",
        re.DOTALL,
    )
    source, count = gate.subn(
        "\n\t/* FM-1 DSP host: physical trigger-gate output is an application service. */\n",
        source,
    )
    if count != 1:
        raise SystemExit(f"{name}: expected one physical trigger-gate block, found {count}")

    for forbidden in ("TriggerOut.h", "trigger_isGateModeOn", "trigger_triggerVoice", "voiceControl_noteOff"):
        if forbidden in source:
            raise SystemExit(f"{name}: platform side effect remains: {forbidden}")

    (out_dir / f"{name}.c").write_text(source, encoding="utf-8")
    print(f"PASS: {name}.c prepared; synthesis/envelope code retained")
