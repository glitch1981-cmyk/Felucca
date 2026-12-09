# LXR v1 DSP port map for FM-1

**Source of truth:** `SonicPotions/LXR`, commit `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.
**Target BSP:** `hugelton/felucca-bsp`, commit `9670b5d34082700d0a7413eb6264abe1756c0ece`.
**Working target:** `glitch1981-cmyk/Felucca`, branch `lxr-v1-fm1`.

## Source-build findings

The upstream LXR root Makefile builds two independent firmware images (STM32 Cortex-M4 and AVR front panel) and combines them with FirmwareImageBuilder. The STM32 Makefile discovers and compiles every C/C++/assembly source under `mainboard/LxrStm32`; it is not a suitable build manifest for this port.

The upstream STM32 target assumes:
- STM32F4 startup, linker script, CMSIS and ST Standard Peripheral Library.
- Cortex-M4 hard-float flags and STM32F4 peripheral headers.
- Original codec/DMA manager and STM32 interrupt/audio output.
- USB, MIDI/UART, SD/FAT, sample-ROM, sequencer, trigger I/O and other hardware services.

These are platform/application dependencies, not prerequisites for the LXR synthesis algorithms. The FM-1 build must use an explicit source list and its own entry point/linker/build rules. Do not reuse the original STM32 startup, linker script, codec driver, or old full-project Makefile.

## Six-voice render path

The original mixer renders exactly six synthesis voices in this order:
1. Drum 1
2. Drum 2
3. Drum 3
4. Snare
5. Cymbal
6. HiHat

Per block, the original mixer performs modulation baseline reset, velocity-modulation reassignment, dispatches all six LFOs, recalculates all six filters, runs each voice's asynchronous update, renders each voice's synchronous block, applies per-voice decimation, then pans/routes and sums the voice outputs.

Keep this ordering and the voice-specific render functions. The FM-1 output adapter may replace only the final legacy stereo/routing buffer boundary; it must not reorder or merge the voice DSP stages.

## DSP source inventory

The upstream `mainboard/LxrStm32/src/DSPAudio` directory is the authoritative implementation. The following source modules are in the initial DSP audit scope:

- Voice renderers: `DrumVoice.c/.h`, `Snare.c/.h`, `CymbalVoice.c/.h`, `HiHat.c/.h`.
- Oscillator and waveform data: `Oscillator.c/.h`, `wavetable.c/.h`, `Samples.c/.h`.
- Filters and envelopes: `ResonantFilter.c/.h`, `SlopeEg2.c/.h`, `Decay.c/.h`, `snapEg.c/.h`, `1PoleLp.c/.h`.
- Modulation: `lfo.c/.h`, `modulationNode.c/.h`, `automationNode.c/.h`.
- Transients and nonlinear processing: `transientGenerator.c/.h`, `transientTables.c/.h`, `distortion.c/.h`, `dither.c/.h`.
- Shared DSP utilities: `BufferTools.c/.h`, `random.c/.h`, `squareRootLut.c/.h`, `medianFilter.h`, `mixer.c/.h`.

This is an audit inventory, not yet a claim that every listed module is required by the reduced host. The final explicit manifest must be based on compile/link references and must preserve every dependency reachable from all six voice render paths and the original parameter/modulation behavior.

## Host boundary to implement

Create a minimal FM-1 CPU0 audio application around the pinned BSP:
- Static, aligned, DMA-visible stereo `int32_t` buffer with two halves; samples are 24-bit left-justified per `fm1_audio.h`.
- ALNK0 interrupt wrapper follows the BSP contract exactly: read pending flags, acknowledge auxiliary flags, render only the free half when `FM1_AUDIO_HALF` is pending, then acknowledge the half.
- Convert/scale the original LXR mixed output to the BSP's 24-bit left-justified stereo format in one explicit output adapter. Establish clipping/headroom behavior with tests; do not silently alter per-voice DSP gain.
- CPU0 only. No CPU1 dependency in the first implementation.
- No display, menu, sequencer, USB-MIDI, storage, or physical-control integration in this first audio-host milestone.
- Keep parameter setting callable through a small host API for deterministic tests; the full parameter conversion map remains a separate task.

The BSP example's build uses `pi32v2/bin/clang -target pi32v2`, JieLi `ld`, and the repository's linker script/packaging flow. The existing Felucca application build is a useful packaging/toolchain reference, but the LXR app needs its own minimal target and must not inherit Felucca's engine/UI source graph.

## Compatibility and timing gates

- LXR's original `REAL_FS` is 44002.7573529412 Hz and its original render block is 32 frames.
- Do not assume the FM-1 audio rate equals LXR's original rate or the previously estimated 44.117 kHz. Verify the actual configured rate and clock path from BSP implementation and, where needed, hardware measurement.
- Any selected sample rate and block size must be propagated consistently to oscillator phase increments, LFO update rate, envelope time calculations, transient playback, and DMA scheduling.
- Compute the half-buffer deadline from the final rate and frame count, then measure worst-case render time on CPU0 with all six voices active.
- Validate DMA buffer address/alignment and memory accessibility against the FM-1 linker/memory map before enabling audio DMA.

## Licensing gate — read before distributing or commercial use

The original LXR `LICENSE.txt` is a custom license, not an unrestricted permissive license. It expressly prohibits sale and use in a commercial product or commercial activity. It also requires modified-source redistributions to include the complete source code for the modified build and reproduce the copyright, conditions, and disclaimer.

Consequences:
- This port can only proceed under the original terms unless separate written permission is obtained from the LXR rights holder.
- Do not represent the resulting firmware as commercially redistributable.
- Before publishing/distributing a binary, verify that the complete corresponding source for that build and all required notices are present.
- The BSP's MPL-2.0 terms are separate and do not override the LXR license.

## Current status

Completed in this pass:
- Confirmed the original dual-image build architecture and why its old STM32 build cannot be reused.
- Confirmed the six-voice mixer order and block-level processing sequence directly in upstream `mixer.c`.
- Confirmed the pinned BSP's actual ALNK0 pending/ack/free-half API in `fm1_audio.h`.
- Identified the LXR non-commercial restriction and source-redistribution condition.

Not yet completed:
- Full transitive dependency/compile manifest.
- Minimal FM-1 CPU0 audio host.
- DSP source import.
- JieLi build, memory/timing measurements, or physical-device audio test.
