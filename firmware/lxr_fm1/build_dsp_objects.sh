#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Compile and relocatably link the complete original LXR DSP object set.
# This is a dependency-closure gate, not a final FM-1 application link.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
LXR="$ROOT/firmware/lxr"
EXPECTED_LXR=dee49689f3f0cdf8f9b7b5e79628cfdca1b79394
ACTUAL_LXR="$(git -C "$LXR" rev-parse HEAD)"
if [ "$ACTUAL_LXR" != "$EXPECTED_LXR" ]; then
    echo "error: firmware/lxr is at $ACTUAL_LXR, expected $EXPECTED_LXR" >&2
    exit 1
fi
: "${JIELI_TOOLCHAIN:?set JIELI_TOOLCHAIN to the JieLi Linux toolchain directory}"
export JIELI_TOOLCHAIN
export LXR_CC="${LXR_CC:-$JIELI_TOOLCHAIN/pi32v2/bin/clang}"
export LXR_TARGET="${LXR_TARGET:-pi32v2}"
if [ "$LXR_TARGET" = "pi32v2" ]; then
    # AC791N/WL82 CPU is r3: use its measured single-precision FPU.
    export LXR_CPU_FLAGS="${LXR_CPU_FLAGS:--mcpu=r3 -mfprev1 -ffp-contract=off}"
fi
export LXR_OBJDUMP="${LXR_OBJDUMP:-$JIELI_TOOLCHAIN/common/bin/objdump}"
LD="${LXR_LD:-$JIELI_TOOLCHAIN/pi32v2/bin/ld}"
NM="${LXR_NM:-$JIELI_TOOLCHAIN/pi32v2/bin/nm}"
for tool in "$LD" "$NM"; do
    if [ ! -x "$tool" ] && ! command -v "$tool" >/dev/null 2>&1; then
        echo "error: tool not found: $tool" >&2
        exit 1
    fi
done

sh "$HERE/build_tables.sh"
sh "$HERE/build_helpers.sh"
sh "$HERE/build_oscillator.sh"
sh "$HERE/build_mixer.sh"
sh "$HERE/build_render_adapter.sh"
sh "$HERE/build_parameter_array.sh"
sh "$HERE/build_voice_dsp.sh"
sh "$HERE/build_dsp_init.sh"
sh "$HERE/build_automation_dsp.sh"
# Audit the exact upstream CC/CC2 handler after the DSP dependency set exists.
# Its isolated relocatable slice is inspected but not yet linked into firmware.
sh "$HERE/build_midi_parser.sh"

# Identify any accidental double-precision code before the final object link.
for obj in "$HERE"/build/*/*.o; do
    if "$NM" -u "$obj" 2>/dev/null | grep -Eq '__adddf3|__subdf3|__muldf3|__divdf3|__extendsfdf2|__truncdfsf2|__addsf3|__subsf3|__mulsf3|__divsf3'; then
        echo "DOUBLE_HELPER in $obj:"
        "$NM" -u "$obj" 2>/dev/null | grep -E '__adddf3|__subdf3|__muldf3|__divdf3|__extendsfdf2|__truncdfsf2|__addsf3|__subsf3|__mulsf3|__divsf3'
    fi
done
if [ "$LXR_TARGET" = "pi32v2" ]; then
    for obj in "$HERE"/build/*/*.o; do
        if "$NM" -u "$obj" 2>/dev/null | grep -Eq '__adddf3|__subdf3|__muldf3|__divdf3|__extendsfdf2|__truncdfsf2|__addsf3|__subsf3|__mulsf3|__divsf3'; then
            echo "error: pi32v2 audio DSP must not use software double: $obj" >&2
            exit 1
        fi
    done
fi

OUT="$HERE/build/dsp_link"
mkdir -p "$OUT"
"$LD" -r -o "$OUT/lxr_dsp_host.reloc.o" \
    "$HERE/build/tables/wavetable.o" \
    "$HERE/build/tables/transientTables.o" \
    "$HERE/build/tables/squareRootLut.o" \
    "$HERE/build/tables/Samples.o" \
    "$HERE/build/helpers/Decay.o" \
    "$HERE/build/helpers/snapEg.o" \
    "$HERE/build/helpers/SlopeEg2.o" \
    "$HERE/build/helpers/distortion.o" \
    "$HERE/build/helpers/midi_detune_compat.o" \
    "$HERE/build/helpers/random_fm1.o" \
    "$HERE/build/helpers/tempo_fm1.o" \
    "$HERE/build/oscillator/Oscillator.o" \
    "$HERE/build/mixer/mixer.o" \
    "$HERE/build/render_adapter/render_adapter.o" \
    "$HERE/build/parameter_array/ParameterArray.o" \
    "$HERE/build/parameter_array/midi_state_fm1.o" \
    "$HERE/build/voice_dsp/1PoleLp.o" \
    "$HERE/build/voice_dsp/BufferTools.o" \
    "$HERE/build/voice_dsp/dither.o" \
    "$HERE/build/voice_dsp/ResonantFilter.o" \
    "$HERE/build/voice_dsp/transientGenerator.o" \
    "$HERE/build/voice_dsp/lfo.o" \
    "$HERE/build/voice_dsp/modulationNode.o" \
    "$HERE/build/voice_dsp/DrumVoice.o" \
    "$HERE/build/voice_dsp/Snare.o" \
    "$HERE/build/voice_dsp/CymbalVoice.o" \
    "$HERE/build/voice_dsp/HiHat.o" \
    "$HERE/build/dsp_init/dsp_init.o" \\
    "$HERE/build/automation_dsp/lxr_fm1_dsp_automation.o"
"$NM" -u "$OUT/lxr_dsp_host.reloc.o" > "$OUT/undefined-symbols.txt"

for required in lxr_fm1_rng_init lxr_fm1_rng32; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/undefined-symbols.txt"; then
        echo "error: expected unresolved production RNG provider not reported: $required" >&2
        exit 1
    fi
done
for forbidden in GPIO trigger_isGateModeOn trigger_triggerVoice trigger_tickPhaseCounter voiceControl_noteOff seq_tick seq_getBpm sampleMemory_ calcUserSampleOsc __get_APSR; do
    if grep -q "$forbidden" "$OUT/undefined-symbols.txt"; then
        echo "error: excluded platform/sample dependency remains unresolved: $forbidden" >&2
        exit 1
    fi
done

echo "PASS: complete original LXR DSP object set relocatably linked for $LXR_TARGET."
echo "Unresolved symbols (production RNG and application-provided C runtime):"
cat "$OUT/undefined-symbols.txt"
echo "NOTE: this is the DSP relocatable-object gate only. The app's single ALNK0 path and final package are built by tools/build.py; production RNG and physical playback remain unverified."
