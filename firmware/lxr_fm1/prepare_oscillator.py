#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Prepare the block-render LXR oscillator, excluding user samples and dead scalar APIs."""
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

# The oscillator uses only one MIDI parser function and one sequencer constant.
# Replace the broad headers with narrow FM-1 contracts; do not link MIDI or sequencer runtime.
for old_include, new_include in [
    ('#include "MidiParser.h"', '#include "lxr_midi_detune_compat.h"'),
    ('#include "sequencer.h"', '#include "lxr_sequencer_compat.h"'),
]:
    if source.count(old_include) != 1:
        raise SystemExit(f"error: expected exactly one {old_include} include")
    source = source.replace(old_include, new_include, 1)


def remove_function(text: str, start_marker: str, end_marker: str, label: str) -> str:
    if text.count(start_marker) != 1 or text.count(end_marker) != 1:
        raise SystemExit(f"error: expected one {label} block boundary")
    start = text.index(start_marker)
    end = text.index(end_marker, start)
    if end <= start:
        raise SystemExit(f"error: invalid {label} block order")
    return text[:start] + (
        f"/* FM-1: unreachable {label} path omitted. */\n"
        "//-----------------------------------------------------------\n"
    ) + text[end:]


# Remove the unreferenced single-sample APIs. All six original voices call
# the block render APIs; GitHub source search found no external call sites
# for these single-sample functions. This also removes calcNoise()'s APSR
# V-flag read. The active calcNoiseBlock() path is retained unchanged.
for start_marker, end_marker, label in [
    ("int16_t calcSampleOscFm(", "void calcUserSampleOscFmBlock(", "single-sample Crash FM"),
    ("int16_t calcSampleOsc(", "void osc_calcSineFreq(", "single-sample Crash"),
    ("int16_t calcNextOscSample(", "void calcWavetableOscBlock(", "single-sample oscillator"),
    ("int16_t calcWavetableOsc(", "void calcSampleOscFmBlock(", "single-sample wavetable"),
    ("int16_t calcNoise(", "void calcNextOscSampleBlock(", "single-sample noise"),
    ("int16_t calcNextOscSampleFm(", "void calcNoiseBlock(", "single-sample FM oscillator"),
    ("int16_t calcFm(", "void calcNextOscSampleFmBlock(", "single-sample FM"),
    ("int16_t calcFmSine(", "void calcFmBlock(", "single-sample FM sine"),
    ("int16_t calcSine(", "void calcFmSineBlock(", "single-sample sine"),
]:
    source = remove_function(source, start_marker, end_marker, label)

# Remove all user-sample playback code and its two block dispatch branches.
sample_include = '#include "../SampleRom/SampleMemory.h"'
if header.count(sample_include) != 1:
    raise SystemExit("error: expected exactly one SampleMemory.h include in pinned Oscillator.h")
header = header.replace(sample_include + "\n", "", 1)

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

source = remove_function(
    source,
    "void calcUserSampleOscFmBlock(",
    "void calcSampleOscBlock(",
    "user-sample playback",
)

# No sample-memory access is needed for unsupported waveform IDs.
source = remove_function(
    source,
    "void osc_calcUserSampleFreq(",
    "void osc_setFreq(",
    "user-sample frequency helper",
)
user_freq_branch = """\t\tdefault:
\t\t\tosc_calcUserSampleFreq(osc);
\t\t\tbreak;"""
if source.count(user_freq_branch) != 1:
    raise SystemExit("error: expected one user-sample frequency switch branch")
source = source.replace(user_freq_branch, """\t\tdefault:
\t\t\tbreak;""", 1)

# Remove declarations for every omitted single-sample and user-sample API.
header = header.replace("#define OSC_SAMPLE_START \t0x06\n", "")
dead_prototypes = [
    "calcSine", "calcFmSine", "calcFm", "calcWavetableOsc", "calcNoise",
    "calcSampleOscFm", "calcNextOscSample", "calcNextOscSampleFm",
    "calcSampleOsc", "calcUserSampleOscFmBlock", "calcUserSampleOscBlock",
]
for name in dead_prototypes:
    pattern = re.compile(rf"(?m)^(?:int16_t|void)\s+{name}\([^\n]*\);\r?\n(?:[ \t]*//[-]+\r?\n)?")
    header, count = pattern.subn("", header)
    if count != 1:
        raise SystemExit(f"error: expected one removed prototype for {name}, found {count}")

for forbidden, text in (
    ("sampleMemory_", source),
    ("SampleInfo", source),
    ("SampleMemory.h", header),
    ("MidiParser.h", source),
    ("sequencer.h", source),
    ("UserSample", source),
    ("OSC_SAMPLE_START", source),
    ("OSC_SAMPLE_START", header),
    ("APSR_Type", source),
    ("__get_APSR", source),
    ("int16_t calcSine(", source),
    ("int16_t calcFmSine(", source),
    ("int16_t calcFm(", source),
    ("int16_t calcWavetableOsc(", source),
    ("int16_t calcNoise(", source),
    ("int16_t calcSampleOscFm(", source),
    ("int16_t calcNextOscSample(", source),
    ("int16_t calcNextOscSampleFm(", source),
    ("int16_t calcSampleOsc(", source),
):
    if forbidden in text:
        raise SystemExit(f"error: excluded dependency remains: {forbidden}")

active = [
    "calcSineBlock(", "calcFmSineBlock(", "calcFmBlock(",
    "calcWavetableOscBlock(", "calcNoiseBlock(",
    "calcSampleOscFmBlock(", "calcNextOscSampleBlock(",
    "calcNextOscSampleFmBlock(", "calcSampleOscBlock(",
    "osc_setBaseNote(", "osc_recalcFreq(",
]
for symbol in active:
    if symbol not in source and symbol not in header:
        raise SystemExit(f"error: active block-render API missing: {symbol}")

if "case CRASH:" not in source or "crashSample" not in source:
    raise SystemExit("error: built-in Crash oscillator path was unexpectedly removed")

args.out_dir.mkdir(parents=True, exist_ok=True)
(args.out_dir / "Oscillator.c").write_text(source, encoding="utf-8")
(args.out_dir / "Oscillator.h").write_text(header, encoding="utf-8")
print("PASS: block-render oscillator prepared; single-sample/APSR and user-sample paths excluded; built-in Crash retained.")
