#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Run all host-side compatibility and repeatability checks.
set -eu
HERE="$(cd "$(dirname "$0")" && pwd)"
sh "$HERE/test_arm_compat.sh"
sh "$HERE/test_midi_detune.sh"
sh "$HERE/test_rng_provider.sh"
sh "$HERE/test_dither_host.sh"
sh "$HERE/test_output_24lj.sh"
sh "$HERE/test_tempo_provider.sh"
sh "$HERE/test_audio_host.sh"
sh "$HERE/prepare_oscillator.sh"
sh "$HERE/prepare_mixer.sh"
sh "$HERE/prepare_voices.sh"
echo "PASS: all host compatibility checks and DSP source preparation completed."
echo "NOTE: this does not compile with pi32v2, link firmware, or test FM-1 audio."
