#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Prepare the original LXR mixer with only FM-1 physical-I/O boundaries removed."""
import argparse
from pathlib import Path
import re

parser = argparse.ArgumentParser()
parser.add_argument("--source", required=True)
parser.add_argument("--out", required=True)
args = parser.parse_args()

source = Path(args.source).read_text(encoding="utf-8")
jack_pattern = re.compile(
    r"uint8_t mixer_checkOutJackAvailable\(uint8_t dest\)\s*\{.*?\n\}"
    r"(?=\n//-+)",
    re.DOTALL,
)
source, jack_count = jack_pattern.subn(
    "uint8_t mixer_checkOutJackAvailable(uint8_t dest)\n{\n\treturn dest;\n}",
    source,
)
if jack_count != 1:
    raise SystemExit(f"expected exactly one jack-detection adapter point, found {jack_count}")

trigger_include = '#include "../Hardware/TriggerOut.h"'
if source.count(trigger_include) != 1:
    raise SystemExit("expected exactly one STM32 TriggerOut include")
source = source.replace(trigger_include + "\n", "")

trigger_call = "\ttrigger_tickPhaseCounter();"
if source.count(trigger_call) != 1:
    raise SystemExit("expected exactly one sequencer/trigger phase side effect")
source = source.replace(trigger_call + "\n", "")

for forbidden in ("GPIO", "TriggerOut.h", "trigger_tickPhaseCounter"):
    if forbidden in source:
        raise SystemExit(f"platform dependency remains after mixer preparation: {forbidden}")

out = Path(args.out)
out.parent.mkdir(parents=True, exist_ok=True)
out.write_text(source, encoding="utf-8")
print("PASS: original mixer prepared; jack GPIO and trigger/sequencer side effects isolated")
