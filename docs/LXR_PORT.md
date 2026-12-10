# LXR v1 on FM-1 — port record

## Fixed project basis

- Hardware target: M-VAVE FM-1.
- Hardware/platform layer: `hugelton/felucca-bsp`, pinned to the exact submodule commit used by this repository: `9670b5d34082700d0a7413eb6264abe1756c0ece`.
- Original DSP source of truth: `SonicPotions/LXR`, snapshot `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`, pinned as the `firmware/lxr` Git submodule.
- This work is an LXR v1 DSP port. XOX, AMI, CLAY, AMB, Drone, and other earlier FM-1 sound-engine work are out of scope.
- Keep the upstream LXR repository and upstream Felucca BSP repository unchanged. Changes belong only in this writable working fork/branch.
- Preserve the six original LXR voices, synthesis algorithms, parameter behavior, modulation, envelopes, and effects. Do not replace or simplify them with Felucca engines.
- **Sound identity requirement:** the FM-1 version must retain the original LXR's analog-modeled sound character and response—not merely compile the same voice names. Preserve the source algorithms and their audible behavior, including oscillator/waveform character, transients, envelopes, filters, distortion/saturation, modulation and gain response. Platform adapters and the FM-1 output mixer must be sonically transparent within the limits of the new audio format; do not add coloration, normalize, compress, or retune the voices as an unrequested “improvement.” Verify against the original LXR using repeatable reference renders and level-matched listening/tests wherever the original target can be run.
- The BSP is the hardware layer only. No UI, sequencer, storage, USB-MIDI mapping, or physical control layout is being designed in this DSP-port phase.

## Working Git target

- Repository: `glitch1981-cmyk/Felucca`
- Working branch: `lxr-v1-fm1`
- Branch base: `main` at Felucca 1.8.4, commit `a099e112dafc1654127ad5c9e560257dd0d31159`.
- The repository's BSP submodule pointer is pinned at `9670b5d34082700d0a7413eb6264abe1756c0ece`.
- The original LXR source is pinned as `firmware/lxr` at `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`; do not update it to a moving upstream branch.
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

- An earlier integration estimate used 544 TIMER4 ticks per I2S frame at 24 MHz (44,117.647 Hz). This has not been verified against the pinned BSP's actual clock setup or a physical FM-1 and must not be treated as the sample rate.
- Original LXR uses `REAL_FS = 44002.7573529412f`. Although `config.h` initially defines `OUTPUT_DMA_SIZE = 32`, `AudioCodecManager.h` sets `DMA_MODE_ACTIVE = 1`, so `config.h` overrides the effective block size to **16 frames**.
- The original LFO dispatch rate is therefore `REAL_FS / 16 ≈ 2750.17 Hz`, not ~1375 Hz. Preserve this 16-frame update cadence when batching calls into the FM-1 DMA buffer.
- Establish the actual FM-1 rate and half-buffer frame count before calculating the deadline; derive only the FM-1 output boundary from those measured values. Do not silently alter the original DSP update cadence.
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

## Continuation checkpoint — 2026-12-09

This section is the durable hand-off point for the next work session. Continue from this state; do not restart the project or create another branch.

### Current exact state

- Repository: `glitch1981-cmyk/Felucca`.
- Branch: `lxr-v1-fm1`.
- Hardware base: Felucca BSP submodule `9670b5d34082700d0a7413eb6264abe1756c0ece`.
- DSP source snapshot: Sonic Potions LXR v1 `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.
- Existing work is documentation and source analysis only. No LXR DSP source has been ported, no firmware has been built, and no FM-1 device test has been performed.
- The parameter map currently establishes the 228 sound-parameter IDs, 211 ordinary DSP bindings, 17 special/non-ordinary IDs, and the main conversion paths. It is not yet a complete per-ID range/default/encoding table.

### Immediate next task

Continue the parameter map and DSP dependency trace from the original LXR v1 source. Specifically:

1. Complete the exact per-ID table: source parameter name, ID, data type, voice/engine owner, default, user-visible range, wire encoding, conversion/setter, and modulation eligibility. Trace CC, CC2, NRPN, special pan/LFO paths, and target whitelists; do not infer missing values.
2. Trace the complete six-voice render call graph and enumerate the exact original source files and compile-time defines needed by the audio render path.
3. Inspect the pinned BSP example's linker/build/package scripts and confirm the FM-1 audio sample rate and DMA half-buffer timing.
4. Then implement the minimal CPU0 audio host and begin the source-faithful DSP port.

### Explicit second phase: original LXR v1 sequencer

The sequencer is intentionally deferred until the DSP port is built and verified on FM-1. After that milestone, inspect and port the original LXR v1 sequencer—not a replacement—including its seven tracks (six voices plus the separate open-hi-hat track), 16 main steps × 8 substeps (128 substeps), probability, per-step pitch/volume, two automation lanes per voice, per-track lengths/polyrhythm, pattern generation/chaining, and performance behavior. Verify each feature against the original source/manual before implementation. Do not begin sequencer work during the current DSP milestone.

### Hard continuation rules

- Keep using only `lxr-v1-fm1`; do not create another branch.
- Preserve all six original LXR voices and DSP behavior. No simplification, engine substitution, or silent algorithm changes.
- Felucca BSP is the hardware layer only. CPU0 first.
- No UI, sequencer, or physical-control integration until the DSP/audio host milestone is complete.
- Report actual evidence and blockers. Never describe a source analysis as a successful build or device test.

## Latest work checkpoint — 2026-12-10

- Branch HEAD verified: `3eaba6ea98ebc73d54031eb480d15421736de9d7`.
- `docs/LXR_PARAMETER_MAP.md` now records the source-verified UI knob conversion rules, datatype codes, CC/CC2/NRPN path, and dedicated LFO/velocity target message packing. Exact factory defaults and every engineering-unit range are still incomplete.
- `docs/LXR_DSP_PORT_MAP.md` now records the original mixer block render order, six voice async/sync entry points, initial DSP dependency candidate set, hardware coupling inside DSP files, and confirmed voice initialization examples.
- Source-level findings only: no DSP implementation copied, no host code written, no build, no flash and no FM-1 audio test.

### Next exact actions

1. Close the DSP dependency graph by inspecting sample/user-sample and wavetable loading, helper tables, build defines, and all conditional code paths.
2. Inspect the original preset/default initialization and finish the per-ID default and engineering-range table; keep unknown values explicitly marked unknown.
3. Inspect the pinned Felucca BSP FM-1 example's build/linker/package path and verify the actual audio clock/sample rate.
4. Only then begin the minimal CPU0 LXR audio host. Preserve the original internal 16-bit voice render path and adapt only the FM-1 output boundary.

## FM-1 standalone build/package path inspected — 2026-12-10

Pinned BSP source: `hugelton/felucca-bsp` at `9670b5d34082700d0a7413eb6264abe1756c0ece`.

- The pinned `examples/hwtest/build.sh` uses `pi32v2/bin/clang -target pi32v2`, compiles `chip/crt0.S`, `chip/fm1_vec.S`, and `chip/fm1_isr.S`, then links with the example's `app.ld`.
- The example linker layout places XIP at `0x02000120`, RAM text at `0x01C00000`, application RAM at `0x01C08000` (96 KiB), and NOINIT at `0x01C7C000`. Use the pinned example as the baseline; do not reuse the STM32 linker script.
- The build extracts `.text`, `.data`, and `.ram_text` separately and assembles the flat image using linker symbols. The RAM-text region is required for code that must execute while flash is busy.
- Packaging is separate from compiling. The BSP README requires the update loader package entry `ota.bin`, then `tools/fm1pkg.py` and `tools/fm1_install.py`; a raw loader binary is not a valid package entry.
- The pinned `boards/fm1/fm1_audio.h` exposes the ALNK0 double-buffer API and describes signed `int32_t` stereo samples in 24-bit left-justified format. Do not substitute the newer BSP's changed Q23/right-justified contract: this project is pinned to the older commit above.
- The pinned BSP snapshot does not contain the later `docs/BOARD_IO.md` audio-rate contract or `FM1_AUDIO_RATE` API. The nominal/actual FM-1 sample rate therefore remains unverified. The 544-tick / 24 MHz figure is only an earlier estimate and is not used for `REAL_FS`; the FM-1 shim retains the original LXR reference rate until a measured host rate is available.

### Updated exact state

- Latest DSP documentation commit: `a8bda5bd92d62c493b9e30d245fc995431aed5e4`.
- Parameter UI/wire protocol and the original mixer render order are now documented.
- Sample memory, STM32 RNG dependency, compile-time configuration and platform coupling have been identified.
- The BSP example's compiler/linker/image/package flow and pinned memory map have been inspected.
- The original DSP source set now compiles and relocatably links on a host target, and the CPU0 ALNK0 host/render adapter scaffolding exists. There is still no complete pi32v2 firmware link, package or flash. The production RNG provider and real-device clock/timing validation remain open.

## Continuation update — 2026-12-10 (latest)

- Current branch HEAD before this checkpoint update: `266fba47385c19787535e7e07a9e585cd785178a`.
- DSP render order and six voice entry points have been traced from the original mixer.
- DSP dependency audit now includes the embedded crash sample, user-sample storage dependency, STM32 RNG dependency, original compile-time configuration, and platform-facing trigger/GPIO coupling.
- FM-1 BSP pinned build path has been inspected: pi32v2 Clang, startup/vector/ISR assembly, example linker map, flat image extraction and separate OTA package/install process.
- Parameter defaults are now correctly classified as front-panel zero initialization, kit-file values, and DSP C initializer values. The checked-in source snapshot does not include the original factory kit bank, so per-ID factory defaults remain unverified.
- Still no DSP code port, build, flash or device audio test.

### Next action when resuming

Continue by validating the production RNG source and compiling/linking the relocatable DSP object set plus the pinned BSP audio host with the actual pi32v2 toolchain. Then verify ALNK0 rate, CPU/RAM budget, packaging and physical FM-1 playback. Do not replace the original six voice DSP with a reduced implementation.

## Continuation checkpoint — 2026-12-10, audio-host contract pass

- Latest DSP integration contract commit: `7c0b46f175d69beec11a9a698ff661b935041130`.
- The FM-1 ALNK0 API was re-read from the exact pinned BSP header. The host design now records the half-buffer word-count semantics, free-half ISR sequence, 24-bit left-justified output format, and stop-on-fault behavior.
- The earlier 32-frame / eight-block scheduling proposal is superseded: the original active LXR build uses 16-frame mixer blocks. The FM-1 batching factor remains undecided until the pinned BSP half-buffer word semantics and actual sample rate are verified.
- LXR's two internal stereo buses and original default routing were traced. The host plan keeps both buses separate through rendering and saturating-sums them only at the FM-1 single-stereo output boundary.
- STM32-only jack detection, trigger GPIO, external clock/sequencer phase, APSR overflow access, RNG and sample-ROM dependencies are now listed as explicit platform contracts.
- Potential original sample-boundary/interpolation issues are documented as golden-test targets; no original DSP code has been changed.

### Next exact actions

1. Inspect and capture the original `MidiNoteFrequencies[]`, `midiParser_calcDetune()`, `SEQ_DEFAULT_NOTE`, and exact phase-wrap/ARM intrinsic behavior needed to make the DSP core compile without STM32 headers.
2. Close the target-side random-source adapter for oscillator noise and LFO noise. User WAV sample support has since been explicitly excluded; preserve the built-in Crash asset and its oscillator path.
3. Finish source-list closure and memory budget for the six-voice DSP plus embedded crash sample, tables, sample metadata and DMA buffers.
4. Create the minimal CPU0 audio host and compatibility layer in this branch, then compile with the pinned pi32v2 toolchain.
5. Only after a clean build, run host/golden tests and measure render time against the FM-1 DMA deadline. Real-device verification remains required.

No DSP source has been ported yet; no build or device test has been performed.

### Pitch/noise compatibility audit — 2026-12-10

- Captured the original 128-note frequency table dependency, `SEQ_DEFAULT_NOTE=63`, exact fine-detune formula and coarse/fine note calculation.
- Confirmed the scalar oscillator API has no external call sites in the inspected repository search; the mixer uses block render functions. The scalar noise path nevertheless remains compiled in the original oscillator source and has a distinct APSR.V dependency that needs a tested compatibility implementation if retained.
- Documented the original scalar noise edge behavior and a test plan; no formula was changed.
- The pinned BSP source contains `fm1_ble_rng32()` backed by `FM1_RNG_LO` / `FM1_RNG_HI` in `chip/fm1_ble.h`. Treat it as a candidate only: accessibility and output behavior must be validated on the physical FM-1. A deterministic seeded provider is still required for tests.

Latest DSP map commit before the current audit: `13ebca51032be86fbf86fa3e37a0418afa564a6d`.

### Resume from here

1. Finish the remaining DSP helper/platform dependency closure, including RNG adapter validation and memory placement of immutable tables.
2. Implement the CPU0 host and thin compatibility layer, preserving all six original voices and the original 16-frame mixer update cadence.
3. Build with the pinned pi32v2 toolchain; then add deterministic tests and measure render time against the verified FM-1 DMA-half deadline.


## Superseding audit update — 2026-12-10

- User WAV sample import, SD scanning, STM32 SampleMemory and user-sample playback are excluded. The built-in Crash sample remains part of the DSP and must be preserved.
- Original active mixer block size is 16 frames because `DMA_MODE_ACTIVE=1` overrides the initial 32-frame define. The LFO dispatch rate is approximately 2750.17 Hz at original `REAL_FS`.
- Immutable original audio assets total 135,794 raw bytes across wavetables, built-in Crash, transient PCM and lookup tables. The STM32 `.ccm` preload placement must not be copied to FM-1 RAM; these immutable assets are planned for XIP/read-only Flash.
- Stock `USE_AMP_FILTER` is undefined, so the default drum path does not invoke the dithered amplitude-filter code. DSP random values are still needed for oscillator noise and LFO noise. The pinned BSP BLE header has a candidate RNG register accessor, not yet validated on device.
- All items above are source-audit findings/design constraints only. No DSP source, host, firmware build or device test has been completed.


## Original LXR source pin — 2026-12-10

- Added the upstream `SonicPotions/LXR` repository as a Git submodule at `firmware/lxr`.
- Pinned exactly to source snapshot `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`; the pin is fixed, not a floating branch.
- This preserves upstream provenance and license text while keeping the source untouched. It is not yet wired into the FM-1 build.
- The FM-1 build must select the original DSP modules and use a compatibility layer; it must not compile the STM32 firmware wholesale or pull in the sequencer/UI in this DSP-only phase.
- User WAV sample import/playback remains excluded. Built-in Crash and all six LXR voices remain in scope.


### Continuation checkpoint — 2026-12-10, compatibility layer started

- Current branch remains `lxr-v1-fm1`; no branch was created.
- Original LXR submodule remains pinned at `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.
- Added `firmware/lxr_fm1/include/config.h` and a minimal type-only `stm32f4xx.h` compatibility header. No STM32 peripheral register emulation is provided.
- Added `firmware/lxr_fm1/build_tables.sh` and README for the first compile slice. It compiles the original wavetable, transient table, square-root LUT, and built-in Crash data units individually; it verifies the source submodule SHA before compiling.
- The original `INCCM` placement is redirected to `.rodata.lxr`, collected by the FM-1 linker into XIP Flash. No immutable tables are intentionally copied into RAM.
- This is scaffolding only. The compile script has not yet been executed with the JieLi compiler; no compile, link, image, install, or device-audio success is claimed.

### Immediate next task

1. Run `sh firmware/lxr_fm1/build_tables.sh` with the JieLi toolchain and inspect section output to confirm the constants land in XIP read-only sections.
2. Add pure helper translation units in dependency order, with a compile result recorded for each.
3. Then implement the narrow RNG, trigger, note lookup, and audio host adapters; keep all changes outside the pinned upstream submodule.
4. Do not begin sequencer/UI integration or change any LXR sound algorithm in this phase.


### Compatibility-layer progress — 2026-12-10

Two incremental compile scripts are now present under `firmware/lxr_fm1/`:

- `build_tables.sh`: four immutable data units, including built-in Crash.
- `build_helpers.sh`: four platform-independent helper units (Decay, Snap EG, Slope EG2, distortion).

Both verify the exact LXR submodule pin and compile each translation unit separately. The scripts accept `LXR_CC` and `LXR_TARGET` overrides, while defaulting to the JieLi pi32v2 compiler. Neither script has been run yet; the next factual milestone is the first real compiler output, not adding more unverified modules.


### DSP dependency closure — source audit, 2026-12-10

Inspected the pinned upstream translation units and headers at
`SonicPotions/LXR@dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.
This is a source-level audit only; no compiler was available/run in this step.

**Newly confirmed integration boundaries**

- `mixer.c` is not a portable DSP unit as-is. It includes
  `AudioCodecManager.h` and `../Hardware/TriggerOut.h`; its output-routing
  path reads STM32 GPIOC/GPIOA input registers to detect jack insertion and
  routes to the original two-DAC layout. FM-1 must use a thin host/output
  adapter and must not compile this GPIO routing path unchanged.
- `DrumVoice.c` includes the original `TriggerOut.h` and parameter /
  modulation machinery. Trigger output and note-off side effects must be
  redirected at the boundary; the voice render algorithms remain upstream.
- `modulationNode.c` is not DSP-only: it accesses `parameterArray`,
  `paramArray_setParameter()`, and all six voice/LFO globals. It also
  includes the sequencer-facing declarations. It must be separated from
  the minimal sound-render host rather than pulled in wholesale.
- `lfo.c` also reaches all six voice globals, modulation targets and
  `valueShaper`; it is part of the voice dependency closure, not a standalone
  helper. Its random/noise path needs the same explicit RNG adapter as the
  oscillators.
- `Oscillator.c` depends on `MidiParser`, `MidiNoteNumbers`, and
  `sequencer.h` for detune, note lookup and `SEQ_DEFAULT_NOTE`; it also
  reads APSR through `__get_APSR()`. Those are compile blockers for the
  current type-only STM32 shim and require narrow compatibility functions,
  not fake peripheral headers.
- `random.c` directly calls STM32 RNG clock/control/register APIs. The
  pinned FM-1 BSP RNG accessor remains only a candidate until verified on
  hardware. A deterministic seeded provider is needed for repeatable host
  tests.
- `BufferTools.c` uses ARM `__QADD16` / `__QSUB16` intrinsics. These
  must be replaced by bit-exact or range-verified FM-1/compiler-compatible
  primitives and covered by boundary tests; ordinary signed C addition is
  not an equivalent saturating implementation.
- The optional dither/amplitude-filter path is configuration-dependent.
  Preserve the stock feature defines and only include dither where the
  selected compile configuration actually references it.

**Consequence for the next implementation slice**

Do not add the voice/mixer files to either existing compile script yet.
First add a separate compile-only stage for the next genuinely platform-
independent DSP modules (filter/oscillator helpers as their dependencies
permit), then implement explicit adapters for note/detune, random, ARM
saturation/overflow behavior, trigger side effects and the single-stereo
FM-1 output boundary. Keep the original six voice algorithms and built-in
Crash asset unchanged. No sequencer/UI integration in this stage.

## FM-1 software mixer decision — 2026-12-10

User-approved architecture decision:

- Do not port the original LXR `mixer.c` hardware-routing implementation as the FM-1 mixer. It is coupled to STM32 GPIO jack detection, trigger hardware, and the original two-DAC output topology.
- Implement a dedicated FM-1 software mixer/host boundary on CPU0. It will receive the six original LXR voice outputs and perform per-voice level control, bus summing, master gain, and safe output conversion for the FM-1 ALNK0 stereo DMA buffer.
- Preserve the original LXR voice DSP algorithms and their internal render/update cadence. The mixer is an integration/output layer; it must not rewrite voice synthesis or parameter behavior.
- Keep the original two internal LXR stereo buses distinct until the FM-1 output stage. At that boundary, route/sum them according to the verified original routing semantics, then convert to the pinned BSP's signed 32-bit, 24-bit-left-justified format with explicit saturation and headroom.
- Prefer software implementation using the FM-1 CPU and memory. No extra physical mixer hardware is required. If a desired feature cannot be implemented within FM-1 hardware interfaces, implement it in software where CPU/RAM/deadline measurements permit.
- Before enabling per-voice controls or effects in the host, verify the actual voice buffer format, bus routing, gain staging, clipping behavior, and render-time budget. Do not assume that adding a second gain stage is sonically transparent.
- Required tests: unity-gain bit-exact/pass-through behavior where representable; each voice independently routed; both original buses combined without overflow; positive/negative full-scale saturation; master mute/unity/headroom; DMA buffer boundary and timing tests.

This is an architecture decision, not an implementation milestone. No FM-1 mixer code, audio host, build, flash, or device-audio test is claimed by this record.

## User-interface direction — XOX-style FM-1 interface — 2026-12-10

User-approved direction for the product interface:

- The LXR sound engine and FM-1 software mixer are to be presented through the XOX-style interface, because that operating layout suits the user better.
- Treat XOX as the UI/interaction reference and host shell only. Do not import XOX sound engines, sequencer behavior, or legacy project code into the LXR DSP port unless explicitly approved.
- Preserve the original LXR six-voice sound engine and parameter semantics underneath the interface. Map controls to LXR parameters only after the source-verified parameter map is complete; do not invent or silently remap controls.
- UI and sequencer integration remain a later phase, after the CPU0 DSP/audio host builds and is verified. This sequencing does not change the agreed final UI direction.
- The eventual interface should retain the familiar XOX navigation/control approach where practical, while exposing the LXR voices, mixer levels, and master controls in a clear way. Exact screens and control assignments are to be designed against the verified parameter map and FM-1 hardware constraints.


## Continuation update — 2026-12-10, packed arithmetic adapter

- Added `firmware/lxr_fm1/include/lxr_arm_compat.h` with packed signed-16-bit saturating `__QADD16` / `__QSUB16` behavior, and included it from the minimal STM32 type bridge. The pinned upstream LXR submodule remains unchanged.
- Added host boundary tests for positive/negative saturation, independent packed lanes, mixed signs, and the scalar `int16_t` argument pattern used by original `BufferTools.c`.
- The committed test source passed native host compilation with `cc -std=c11 -Wall -Wextra -Werror`. This is a host compatibility test only; the JieLi target compiler, original ARM intrinsic comparison, full DSP build, and FM-1 audio remain unverified.
- Corrected the DSP port map's top-level block-size statement: the effective original LXR active block is 16 frames, not 32.
- Latest branch commit: `70a2ea89bdf78a47a78beaa7f2b164cb0c306d6d`; branch HEAD was checked against this exact commit.
- Next: run the compatibility tests with pi32v2, compile original `BufferTools.c` against the adapter, and close its dither/RNG references before admitting it into the voice build.


## CPU0 ALNK0 host checkpoint — 2026-12-10

- Added a CPU0 ALNK0 double-buffer host scaffold in `firmware/lxr_fm1/audio_host.c`. It follows the pinned BSP's pending/ack/free-half ISR sequence, allocates two 16-frame stereo halves, clears the DMA buffer before start, and stops audio on renderer failure.
- Added `render_adapter.c` to call the original LXR `mixer_calcNextSampleBlock()` with two separate stereo int16 scratch buses. The two buses are combined only at the final FM-1 output boundary.
- Re-read the pinned BSP audio header and corrected a format mismatch: ALNK0 is signed 24-bit left-justified in int32 words. The output adapter now uses the upper 24 bits (low eight bits zero) and saturates to `0x80000000..0x7FFFFF00`; it no longer emits right-justified Q23.
- Added source preparation for the original mixer. Only STM32 jack GPIO selection and trigger/sequencer phase side effects are isolated; original routing enum and two software buses remain.
- Added a BPM-only provider for the original LFO sync code, defaulting to the original startup tempo of 120 BPM. This is not a sequencer implementation.
- Updated the host CI matrix to compile the prepared mixer and render adapter under Clang in addition to the oscillator. The new CI run is in progress at this checkpoint.
- The pinned LXR submodule remains unchanged. No six-voice DSP link, pi32v2 firmware link/package, physical audio playback, or device timing measurement has been completed. The renderer symbol is intentionally unresolved until the DSP graph and initialization are ported.


## Complete DSP object closure — 2026-12-10

- The host CI now simulates the ALNK0 ISR using a test-only BSP stub. It verifies free-half selection, 16-frame render calls, flag acknowledgements, zeroing on render failure, and stop-on-fault behavior.
- The original six voice engines and shared DSP units compile under Clang host target. The generated voice copies remove only physical trigger-gate output and its voiceControl_noteOff side effect; the synthesis, envelopes, filters, transients and modulation remain from the pinned source.
- The source-ordered DSP initializer compiles. It follows original main.c: mixer init, parameter binding, six velocity modulation nodes, RNG init, then DrumVoice/Snare/HiHat/Cymbal initialization. Hardware trigger and sequencer startup are excluded.
- build_dsp_objects.sh completed a relocatable host link of the full DSP object set. Its only unresolved symbols are lxr_fm1_rng_init, lxr_fm1_rng32, and standard C runtime memset. No STM32 GPIO, physical trigger-gate, sequencer tick/BPM or user-sample playback dependencies remain unresolved.
- The pinned BSP contains fm1_ble_rng32() as a candidate RNG source, but its own header states the BLE/radio register path has not been tested on a physical FM-1. The provider is deliberately left unresolved rather than trusting unverified MMIO reads.
- This is a host-target relocatable link, not a pi32v2 build. The CPU0 audio host has passed its host-stub ISR simulation, but not a real BSP target compile or device test. ALNK0 clock/rate, DMA deadline, CPU/RAM budget, final linker/package and physical FM-1 audio remain open.
