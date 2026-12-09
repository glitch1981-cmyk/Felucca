# LXR v1 on FM-1 — port record

## Fixed project basis

- Hardware target: M-VAVE FM-1.
- Hardware/platform layer: `hugelton/felucca-bsp`, pinned to the exact submodule commit used by this repository: `9670b5d34082700d0a7413eb6264abe1756c0ece`.
- Original DSP source of truth: `SonicPotions/LXR`, snapshot `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.
- This work is an LXR v1 DSP port. XOX, AMI, CLAY, AMB, Drone, and other earlier FM-1 sound-engine work are out of scope.
- Keep the upstream LXR repository and upstream Felucca BSP repository unchanged. Changes belong only in this writable working fork/branch.
- Preserve the six original LXR voices, synthesis algorithms, parameter behavior, modulation, envelopes, and effects. Do not replace or simplify them with Felucca engines.
- The BSP is the hardware layer only. No UI, sequencer, storage, USB-MIDI mapping, or physical control layout is being designed in this DSP-port phase.

## Working Git target

- Repository: `glitch1981-cmyk/Felucca`
- Working branch: `lxr-v1-fm1`
- Branch base: `main` at Felucca 1.8.4, commit `a099e112dafc1654127ad5c9e560257dd0d31159`.
- The repository's BSP submodule pointer is pinned at `9670b5d34082700d0a7413eb6264abe1756c0ece`.
- Do not merge this work into `main` without explicit approval.

## FM-1 audio contract verified from the pinned BSP

- Entry point: `boards/fm1/fm1_audio.h`.
- Application owns a double buffer of signed `int32_t` stereo samples, 24-bit left-justified.
- `fm1_audio_init(buf, half_words, isr, prio)` starts ALNK0/I2S and attaches the interrupt wrapper.
- In the ALNK0 ISR: read `fm1_audio_pending()`, acknowledge auxiliary flags, render only into `fm1_audio_free_half()` when `FM1_AUDIO_HALF` is set, then call `fm1_audio_ack_half()`.
- Stop DMA with `fm1_audio_stop()` for shutdown/fault handling.
- The BSP is beta and deliberately contains no sound engine or UI.
- CPU1 is experimental and is not part of the initial port. Start on CPU0 only.
- The BSP build uses the JieLi pi32v2 toolchain and board/chip include paths. The BSP's `examples/hwtest` demonstrates the standalone application/linker approach; it is a hardware test, not the LXR host application.

## Clock and block-size adaptation

- The existing Felucca FM-1 audio integration declares TIMER4 ticks per I2S frame as 544 at 24 MHz, i.e. 44,117.647 Hz. This is a host-side reference to verify against the pinned BSP/real hardware before finalizing LXR's sample-rate constant.
- Original LXR uses `REAL_FS = 44002.7573529412f` and `OUTPUT_DMA_SIZE = 32`.
- Do not blindly retain either value in the FM-1 port. Establish the actual FM-1 rate and select a bounded block size from the DMA deadline; derive phase increments, LFO update rate, and time constants consistently from that rate.
- Do not change the synthesis topology or musical parameter semantics to compensate for hardware timing.

## Port sequence

1. Finish the original-source parameter map: all sound IDs, DSP field pointers, data types, user-facing ranges, conversions, voice ownership, and modulation eligibility.
2. Finish a six-voice DSP dependency map and identify every module required by the render path.
3. Build a minimal CPU0 audio host around the pinned BSP's ALNK0 double-buffer contract. No UI or sequencer yet.
4. Port the original LXR DSP modules and preserve source algorithms. Make only documented platform substitutions (clock, audio buffer format, interrupt/DMA boundary, memory placement).
5. Add deterministic host tests for parameter conversions, oscillator output, envelopes, filters, modulation ordering, and voice render output.
6. Build with the JieLi toolchain; measure code/data/BSS/RAM and worst-case render time against the DMA half-buffer deadline.
7. Only after stable CPU0 results, evaluate actual-device audio and any optional optimization. Do not enable CPU1 for the first working port.

## Verification status

- Confirmed: repository and branch; exact BSP submodule commit; original LXR source snapshot; BSP audio API and double-buffer contract; CPU0-first constraint.
- Not yet done: complete parameter table, standalone LXR app, DSP code port, JieLi build, FM-1 installation, real-device sound test, CPU/RAM measurements.
- No LXR DSP implementation files have been copied or modified yet.
