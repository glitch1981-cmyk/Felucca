#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Prepare source-identical LXR DSP copies with float-typed constants.

The AC791N r3 FPU executes single precision in hardware. These expressions
operate on float state, so unsuffixed constants would promote the calculation
to software double. Only the literal suffix changes; the equations and DSP
structure remain unchanged.
"""
import argparse
from pathlib import Path

PATCHES = {
    "ResonantFilter.c": (
        ("tanhXdX(0.5*in)", "tanhXdX(0.5f*in)"),
        ("(1-filter->q) *1.4 + (1-filter->q) / (1.0 - f_lp2)",
         "(1-filter->q) *1.4f + (1-filter->q) / (1.0f - f_lp2)"),
    ),
    "lfo.c": (
        ("bpm > 0.0 ?", "bpm > 0.0f ?"),
    ),
}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--source", type=Path, required=True)
    ap.add_argument("--out", type=Path, required=True)
    args = ap.parse_args()

    name = args.source.name
    if name not in PATCHES:
        raise SystemExit(f"no float-constant patch defined for {name}")
    content = args.source.read_text()
    for old, new in PATCHES[name]:
        if content.count(old) != 1:
            raise SystemExit(f"{name}: expected one occurrence of {old!r}")
        content = content.replace(old, new, 1)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(content)
    print(f"PREPARED {name}: float literal suffixes only")


if __name__ == "__main__":
    main()
