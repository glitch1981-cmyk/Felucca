#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Prepare a source-faithful FM-1 Oscillator copy without user-sample playback."""
from pathlib import Path
import argparse
import re

parser = argparse.ArgumentParser()
parser.add_argument("--source", required=True, type=Path)
parser.add_argument("--header", required=True, type=Path)
parser.add_argument("--out-dir", required=True, type=Path)
args = parser.parse_args()

source = args.source.read_text(encoding="utf-8")
header = args.header.read_text(encoding="utf-8")

sample_include = '#include "../SampleRom/SampleMemory.h"'
if header.count(sample_include) != 1:
    raise SystemExit("error: expected exactly one SampleMemory.h include in pinned Oscillator.h")
header = header.replace(sample_include + "\n", "", 1)

proto_pattern = re.compile(
    r"(?m)^void calcUserSampleOscFmBlock\([^\n]*\);\r?\n"
    r"[-/]+\r?\n"
    r"void calcUserSampleOscBlock\([^\n]*\);\r?\n"
    r"[-/]+\r?\n"
)
header, proto_count = proto_pattern.subn("", header)
if proto_count != 1:
    raise SystemExit(f"error: expected one pair of user-sample prototypes, found {proto_count}")

fm_default = """\t\tdefault:
\t\t\tcalcUserSampleOscFmBlock(osc,modBuffer,buf,size,gain);
\t\t\tbreak;"""
fm_replacement = """\t\tdefault:
\t\t\tfor (uint8_t i = 0; i < size; ++i) buf[i] = 0;
\t\t\tbreak;"""
if source.count(fm_default) != 1:
    raise SystemExit("error: expected one FM user-sample switch branch")
source = source.replace(fm_default, fm_replacement, 1)

sample_default = """\t\tdefault://sample playback
\t\t\tif( osc->waveform - OSC_SAMPLE_START > sampleMemory_getNumSamples() ) return; // return if out of range

\t\t\tcalcUserSampleOscBlock(osc,buf,size, gain);
\t\t\tbreak;"""
sample_replacement = """\t\tdefault:
\t\t\tfor (uint8_t i = 0; i < size; ++i) buf[i] = 0;
\t\t\tbreak;"""
if source.count(sample_default) != 1:
    raise SystemExit("error: expected one user-sample block switch branch")
source = source.replace(sample_default, sample_replacement, 1)

start_marker = "void calcUserSampleOscFmBlock("
end_marker = "void calcSampleOscBlock("
if source.count(start_marker) != 1 or source.count(end_marker) != 1:
    raise SystemExit("error: expected one contiguous user-sample implementation block")
start = source.index(start_marker)
end = source.index(end_marker, start)
source = source[:start] + (
    "/* FM-1: user-sample playback code intentionally excluded. */\n"
    "//---------------------------------------------------------------\n"
) + source[end:]

for forbidden, text in (
    ("sampleMemory_", source),
    ("SampleInfo", source),
    ("calcUserSampleOsc", source),
    ("SampleMemory.h", header),
    ("calcUserSampleOsc", header),
):
    if forbidden in text:
        raise SystemExit(f"error: user-sample dependency remains: {forbidden}")

if "case CRASH:" not in source or "crashSample" not in source:
    raise SystemExit("error: built-in Crash oscillator path was unexpectedly removed")

args.out_dir.mkdir(parents=True, exist_ok=True)
(args.out_dir / "Oscillator.c").write_text(source, encoding="utf-8")
(args.out_dir / "Oscillator.h").write_text(header, encoding="utf-8")
print("PASS: prepared Oscillator.c/.h; user samples excluded; built-in Crash retained.")
