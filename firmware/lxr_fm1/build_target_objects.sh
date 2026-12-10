#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile the full LXR DSP and FM-1 ALNK0 host with JieLi's actual pi32v2 toolchain.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
: "${JIELI_TOOLCHAIN:?set JIELI_TOOLCHAIN to the JieLi Linux toolchain directory}"
: "${AC79_SDK:?set AC79_SDK to the pinned AC79 SDK checkout}"
export C_INCLUDE_PATH="$AC79_SDK/include_lib/newlib/include:$JIELI_TOOLCHAIN/pi32v2/include${C_INCLUDE_PATH:+:$C_INCLUDE_PATH}"
export LXR_NM="${LXR_NM:-$JIELI_TOOLCHAIN/pi32v2/bin/nm}"
export LXR_OBJDUMP="${LXR_OBJDUMP:-$JIELI_TOOLCHAIN/pi32v2/bin/objdump}"
LD="${LXR_LD:-$JIELI_TOOLCHAIN/pi32v2/bin/ld}"
NM="${LXR_NM:-$JIELI_TOOLCHAIN/pi32v2/bin/nm}"
CC="${LXR_CC:-$JIELI_TOOLCHAIN/pi32v2/bin/clang}"
for lib in libgcc.a libclang_rt.builtins.a; do
    path="$( "$CC" -target pi32v2 -print-file-name="$lib" 2>/dev/null || true )"
    echo "pi32v2 runtime lookup ($lib): $path"
    if [ -f "$path" ]; then
        "$NM" -g "$path" 2>/dev/null | grep -E '(__addsf3|__mulsf3|__divsf3) in "$LD" "$NM"; do
    if [ ! -x "$tool" ] && ! command -v "$tool" >/dev/null 2>&1; then
        echo "error: tool not found: $tool" >&2
        exit 1
    fi
done

sh "$HERE/build_dsp_objects.sh"
sh "$HERE/build_audio_host.sh"

OUT="$HERE/build/target_link"
mkdir -p "$OUT"
"$LD" -r -o "$OUT/lxr_fm1_target.reloc.o" \
    "$HERE/build/dsp_link/lxr_dsp_host.reloc.o" \
    "$HERE/build/audio_host/audio_host.o" \
    "$HERE/build/audio_host/fm1_isr.o"
"$NM" -u "$OUT/lxr_fm1_target.reloc.o" > "$OUT/undefined-symbols.txt"

for required in lxr_fm1_rng_init lxr_fm1_rng32; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/undefined-symbols.txt"; then
        echo "error: expected external platform boundary missing: $required" >&2
        exit 1
    fi
done
for forbidden in isr_alnk0 GPIO trigger_isGateModeOn trigger_triggerVoice trigger_tickPhaseCounter voiceControl_noteOff seq_tick seq_getBpm sampleMemory_ calcUserSampleOsc __get_APSR; do
    if grep -q "$forbidden" "$OUT/undefined-symbols.txt"; then
        echo "error: excluded platform/sample dependency remains unresolved: $forbidden" >&2
        exit 1
    fi
done

echo "PASS: complete six-voice LXR DSP and CPU0 ALNK0 host compiled and relocatably linked for pi32v2."
echo "Remaining external symbols (app fault/vector hooks, runtime helpers and production RNG):"
cat "$OUT/undefined-symbols.txt"
echo "NOTE: this is not a final application link, flashable image, timing proof or physical-device test."
 | head -n 5 || true
    fi
done
for tool in "$LD" "$NM"; do
    if [ ! -x "$tool" ] && ! command -v "$tool" >/dev/null 2>&1; then
        echo "error: tool not found: $tool" >&2
        exit 1
    fi
done

sh "$HERE/build_dsp_objects.sh"
sh "$HERE/build_audio_host.sh"

OUT="$HERE/build/target_link"
mkdir -p "$OUT"
"$LD" -r -o "$OUT/lxr_fm1_target.reloc.o" \
    "$HERE/build/dsp_link/lxr_dsp_host.reloc.o" \
    "$HERE/build/audio_host/audio_host.o" \
    "$HERE/build/audio_host/fm1_isr.o"
"$NM" -u "$OUT/lxr_fm1_target.reloc.o" > "$OUT/undefined-symbols.txt"

for required in lxr_fm1_rng_init lxr_fm1_rng32; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/undefined-symbols.txt"; then
        echo "error: expected external platform boundary missing: $required" >&2
        exit 1
    fi
done
for forbidden in isr_alnk0 GPIO trigger_isGateModeOn trigger_triggerVoice trigger_tickPhaseCounter voiceControl_noteOff seq_tick seq_getBpm sampleMemory_ calcUserSampleOsc __get_APSR; do
    if grep -q "$forbidden" "$OUT/undefined-symbols.txt"; then
        echo "error: excluded platform/sample dependency remains unresolved: $forbidden" >&2
        exit 1
    fi
done

echo "PASS: complete six-voice LXR DSP and CPU0 ALNK0 host compiled and relocatably linked for pi32v2."
echo "Remaining external symbols (app fault/vector hooks, runtime helpers and production RNG):"
cat "$OUT/undefined-symbols.txt"
echo "NOTE: this is not a final application link, flashable image, timing proof or physical-device test."
 | head -n 5 || true
    fi
done
for tool in "$LD" "$NM"; do
    if [ ! -x "$tool" ] && ! command -v "$tool" >/dev/null 2>&1; then
        echo "error: tool not found: $tool" >&2
        exit 1
    fi
done

sh "$HERE/build_dsp_objects.sh"
sh "$HERE/build_audio_host.sh"

OUT="$HERE/build/target_link"
mkdir -p "$OUT"
"$LD" -r -o "$OUT/lxr_fm1_target.reloc.o" \
    "$HERE/build/dsp_link/lxr_dsp_host.reloc.o" \
    "$HERE/build/audio_host/audio_host.o" \
    "$HERE/build/audio_host/fm1_isr.o"
"$NM" -u "$OUT/lxr_fm1_target.reloc.o" > "$OUT/undefined-symbols.txt"

for required in lxr_fm1_rng_init lxr_fm1_rng32; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/undefined-symbols.txt"; then
        echo "error: expected external platform boundary missing: $required" >&2
        exit 1
    fi
done
for forbidden in isr_alnk0 GPIO trigger_isGateModeOn trigger_triggerVoice trigger_tickPhaseCounter voiceControl_noteOff seq_tick seq_getBpm sampleMemory_ calcUserSampleOsc __get_APSR; do
    if grep -q "$forbidden" "$OUT/undefined-symbols.txt"; then
        echo "error: excluded platform/sample dependency remains unresolved: $forbidden" >&2
        exit 1
    fi
done

echo "PASS: complete six-voice LXR DSP and CPU0 ALNK0 host compiled and relocatably linked for pi32v2."
echo "Remaining external symbols (app fault/vector hooks, runtime helpers and production RNG):"
cat "$OUT/undefined-symbols.txt"
echo "NOTE: this is not a final application link, flashable image, timing proof or physical-device test."
 | head -n 5 || true
    fi
done
for tool in "$LD" "$NM"; do
    if [ ! -x "$tool" ] && ! command -v "$tool" >/dev/null 2>&1; then
        echo "error: tool not found: $tool" >&2
        exit 1
    fi
done

sh "$HERE/build_dsp_objects.sh"
sh "$HERE/build_audio_host.sh"

OUT="$HERE/build/target_link"
mkdir -p "$OUT"
"$LD" -r -o "$OUT/lxr_fm1_target.reloc.o" \
    "$HERE/build/dsp_link/lxr_dsp_host.reloc.o" \
    "$HERE/build/audio_host/audio_host.o" \
    "$HERE/build/audio_host/fm1_isr.o"
"$NM" -u "$OUT/lxr_fm1_target.reloc.o" > "$OUT/undefined-symbols.txt"

for required in lxr_fm1_rng_init lxr_fm1_rng32; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/undefined-symbols.txt"; then
        echo "error: expected external platform boundary missing: $required" >&2
        exit 1
    fi
done
for forbidden in isr_alnk0 GPIO trigger_isGateModeOn trigger_triggerVoice trigger_tickPhaseCounter voiceControl_noteOff seq_tick seq_getBpm sampleMemory_ calcUserSampleOsc __get_APSR; do
    if grep -q "$forbidden" "$OUT/undefined-symbols.txt"; then
        echo "error: excluded platform/sample dependency remains unresolved: $forbidden" >&2
        exit 1
    fi
done

echo "PASS: complete six-voice LXR DSP and CPU0 ALNK0 host compiled and relocatably linked for pi32v2."
echo "Remaining external symbols (app fault/vector hooks, runtime helpers and production RNG):"
cat "$OUT/undefined-symbols.txt"
echo "NOTE: this is not a final application link, flashable image, timing proof or physical-device test."
