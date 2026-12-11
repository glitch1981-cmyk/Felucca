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
OBJDUMP="$LXR_OBJDUMP"
LD="${LXR_LD:-$JIELI_TOOLCHAIN/pi32v2/bin/ld}"
NM="${LXR_NM:-$JIELI_TOOLCHAIN/pi32v2/bin/nm}"
for tool in "$LD" "$NM" "$OBJDUMP"; do
    if [ ! -x "$tool" ] && ! command -v "$tool" >/dev/null 2>&1; then
        echo "error: tool not found: $tool" >&2
        exit 1
    fi
done

sh "$HERE/build_dsp_objects.sh"
sh "$HERE/build_audio_host.sh"

OUT="$HERE/build/target_link"
mkdir -p "$OUT"
CC="${LXR_CC:-$JIELI_TOOLCHAIN/pi32v2/bin/clang}"
TARGET="${LXR_TARGET:-pi32v2}"
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_sequencer_edit.c" \
    -o "$OUT/lxr_fm1_sequencer_edit.o"
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_dsp_command_queue.c" \
    -o "$OUT/lxr_fm1_dsp_command_queue.o"
"$OBJDUMP" -d "$OUT/lxr_fm1_dsp_command_queue.o" > "$OUT/lxr_fm1_dsp_command_queue.dis"
"$OBJDUMP" -r "$OUT/lxr_fm1_dsp_command_queue.o" > "$OUT/lxr_fm1_dsp_command_queue.relocations.txt"
"$NM" -u "$OUT/lxr_fm1_dsp_command_queue.o" > "$OUT/lxr_fm1_dsp_command_queue.undefined.txt"
if grep -Eq '[[:space:]]memcpy
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_sequencer_playback.c" \
    -o "$OUT/lxr_fm1_sequencer_playback.o"
"$CC" -target "$TARGET" -mcpu=r3 -mfprev1 -ffp-contract=off -std=c11 -Os \
    -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_sequencer_clock.c" \
    -o "$OUT/lxr_fm1_sequencer_clock.o"
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_sequencer_record.c" \
    -o "$OUT/lxr_fm1_sequencer_record.o"
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_automation_bridge.c" \
    -o "$OUT/lxr_fm1_automation_bridge.o"
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_sequencer_automation.c" \
    -o "$OUT/lxr_fm1_sequencer_automation.o"
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_sequencer_dispatch.c" \
    -o "$OUT/lxr_fm1_sequencer_dispatch.o"
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_sequencer_runtime.c" \
    -o "$OUT/lxr_fm1_sequencer_runtime.o"
LXR_SRC="$(cd "$HERE/../lxr/mainboard/LxrStm32/src" && pwd)"
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -I"$LXR_SRC/DSPAudio" -I"$LXR_SRC/MIDI" -I"$LXR_SRC" \
    -c "$HERE/src/lxr_fm1_seq_dsp_adapter.c" \
    -o "$OUT/lxr_fm1_seq_dsp_adapter.o"

"$LD" -r -o "$OUT/lxr_fm1_target.reloc.o" \
    "$HERE/build/dsp_link/lxr_dsp_host.reloc.o" \
    "$HERE/build/audio_host/audio_host.o" \
    "$HERE/build/audio_host/fm1_isr.o" \
    "$OUT/lxr_fm1_sequencer_edit.o" \
    "$OUT/lxr_fm1_dsp_command_queue.o" \
    "$OUT/lxr_fm1_sequencer_playback.o" \
    "$OUT/lxr_fm1_sequencer_clock.o" \
    "$OUT/lxr_fm1_sequencer_record.o" \
    "$OUT/lxr_fm1_automation_bridge.o" \
    "$OUT/lxr_fm1_sequencer_automation.o" \
    "$OUT/lxr_fm1_sequencer_dispatch.o" \
    "$OUT/lxr_fm1_sequencer_runtime.o" \
    "$OUT/lxr_fm1_seq_dsp_adapter.o"
"$NM" -u "$OUT/lxr_fm1_target.reloc.o" > "$OUT/undefined-symbols.txt"

for required in lxr_fm1_rng_init lxr_fm1_rng32; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/undefined-symbols.txt"; then
        echo "error: expected external platform boundary missing: $required" >&2
        exit 1
    fi
done
for forbidden in isr_alnk0 GPIO trigger_isGateModeOn trigger_triggerVoice trigger_tickPhaseCounter voiceControl_noteOff seq_tick seq_getBpm sampleMemory_ calcUserSampleOsc __get_APSR Drum_trigger Snare_trigger Cymbal_trigger HiHat_trigger; do
    if grep -q "$forbidden" "$OUT/undefined-symbols.txt"; then
        echo "error: excluded platform/sample dependency remains unresolved: $forbidden" >&2
        exit 1
    fi
done

echo "PASS: six-voice LXR DSP, CPU0 ALNK0 host, sequencer runtime and seven-track DSP trigger adapter compiled and relocatably linked for pi32v2."
echo "Remaining external symbols (app fault/vector hooks, C runtime and production RNG):"
cat "$OUT/undefined-symbols.txt"
echo "NOTE: this is not a final application link, flashable image, timing proof or physical-device test."
 "$OUT/lxr_fm1_dsp_command_queue.undefined.txt"; then
    echo "error: DSP command queue must not call memcpy from the ALNK0 audio path" >&2
    exit 1
fi
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_sequencer_playback.c" \
    -o "$OUT/lxr_fm1_sequencer_playback.o"
"$CC" -target "$TARGET" -mcpu=r3 -mfprev1 -ffp-contract=off -std=c11 -Os \
    -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_sequencer_clock.c" \
    -o "$OUT/lxr_fm1_sequencer_clock.o"
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_sequencer_record.c" \
    -o "$OUT/lxr_fm1_sequencer_record.o"
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_automation_bridge.c" \
    -o "$OUT/lxr_fm1_automation_bridge.o"
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_sequencer_automation.c" \
    -o "$OUT/lxr_fm1_sequencer_automation.o"
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_sequencer_dispatch.c" \
    -o "$OUT/lxr_fm1_sequencer_dispatch.o"
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -c "$HERE/src/lxr_fm1_sequencer_runtime.c" \
    -o "$OUT/lxr_fm1_sequencer_runtime.o"
LXR_SRC="$(cd "$HERE/../lxr/mainboard/LxrStm32/src" && pwd)"
"$CC" -target "$TARGET" -std=c11 -Os -ffunction-sections -fdata-sections -Wall -Wextra \
    -I"$HERE/include" -I"$LXR_SRC/DSPAudio" -I"$LXR_SRC/MIDI" -I"$LXR_SRC" \
    -c "$HERE/src/lxr_fm1_seq_dsp_adapter.c" \
    -o "$OUT/lxr_fm1_seq_dsp_adapter.o"

"$LD" -r -o "$OUT/lxr_fm1_target.reloc.o" \
    "$HERE/build/dsp_link/lxr_dsp_host.reloc.o" \
    "$HERE/build/audio_host/audio_host.o" \
    "$HERE/build/audio_host/fm1_isr.o" \
    "$OUT/lxr_fm1_sequencer_edit.o" \
    "$OUT/lxr_fm1_dsp_command_queue.o" \
    "$OUT/lxr_fm1_sequencer_playback.o" \
    "$OUT/lxr_fm1_sequencer_clock.o" \
    "$OUT/lxr_fm1_sequencer_record.o" \
    "$OUT/lxr_fm1_automation_bridge.o" \
    "$OUT/lxr_fm1_sequencer_automation.o" \
    "$OUT/lxr_fm1_sequencer_dispatch.o" \
    "$OUT/lxr_fm1_sequencer_runtime.o" \
    "$OUT/lxr_fm1_seq_dsp_adapter.o"
"$NM" -u "$OUT/lxr_fm1_target.reloc.o" > "$OUT/undefined-symbols.txt"

for required in lxr_fm1_rng_init lxr_fm1_rng32; do
    if ! grep -Eq "[[:space:]]$required$" "$OUT/undefined-symbols.txt"; then
        echo "error: expected external platform boundary missing: $required" >&2
        exit 1
    fi
done
for forbidden in isr_alnk0 GPIO trigger_isGateModeOn trigger_triggerVoice trigger_tickPhaseCounter voiceControl_noteOff seq_tick seq_getBpm sampleMemory_ calcUserSampleOsc __get_APSR Drum_trigger Snare_trigger Cymbal_trigger HiHat_trigger; do
    if grep -q "$forbidden" "$OUT/undefined-symbols.txt"; then
        echo "error: excluded platform/sample dependency remains unresolved: $forbidden" >&2
        exit 1
    fi
done

echo "PASS: six-voice LXR DSP, CPU0 ALNK0 host, sequencer runtime and seven-track DSP trigger adapter compiled and relocatably linked for pi32v2."
echo "Remaining external symbols (app fault/vector hooks, C runtime and production RNG):"
cat "$OUT/undefined-symbols.txt"
echo "NOTE: this is not a final application link, flashable image, timing proof or physical-device test."
