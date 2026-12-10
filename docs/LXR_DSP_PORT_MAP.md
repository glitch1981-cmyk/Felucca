# LXR v1 DSP port map for FM-1

**Source of truth:** `SonicPotions/LXR`, commit `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.
**Target BSP:** `hugelton/felucca-bsp`, commit `9670b5d34082700d0a7413eb6264abe1756c0ece`.
**Working target:** `glitch1981-cmyk/Felucca`, branch `lxr-v1-fm1`.

## Current FM-1 scope

- Keep all six original LXR voices, their block-render DSP algorithms and the built-in Crash sample.
- Exclude user WAV import, SD/FAT scanning, STM32 SampleMemory storage and user-sample playback. Any earlier audit text below that proposes a user-sample provider is historical and superseded by this decision.
- Use the block-render oscillator APIs called by the six voices. The unused single-sample oscillator APIs are excluded from the FM-1 source copy; the upstream LXR submodule remains unchanged.
- Do not import XOX/AMI/CLAY/Drone code or the original LXR sequencer into this DSP stage.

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

- LXR's original `REAL_FS` is 44002.7573529412 Hz and its effective active render block is **16 frames** (`DMA_MODE_ACTIVE=1` overrides the initial 32-frame setting).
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

## Verified top-level render graph (original LXR v1)

**Source snapshot:** `SonicPotions/LXR` commit `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.

### Audio block entry and strict processing order

The original block renderer is `mixer_calcNextSampleBlock(int16_t *output, int16_t *output2)` in `DSPAudio/mixer.c`. Its order is part of the sound and must be preserved:

1. `modNode_resetTargets()` restores each modulation destination to its baseline.
2. `modNode_reassignVeloMod()` applies the current velocity modulation assignments.
3. `lfo_dispatchNextValue()` runs in this exact order: Drum 1, Drum 2, Drum 3, Snare, Cymbal, HiHat.
4. `SVF_recalcFreq()` recalculates the six voice filters after modulation.
5. Async voice updates run in this order: `calcDrumVoiceAsync(0..2)`, `Snare_calcAsync()`, `Cymbal_calcAsync()`, `HiHat_calcAsync()`.
6. `trigger_tickPhaseCounter()` updates the original trigger-I/O phase.
7. Both output arrays are cleared.
8. Each voice is rendered synchronously, decimated, panned and routed in this order: Drum 1, Drum 2, Drum 3, Snare, Cymbal, HiHat.
9. Each voice is mixed with saturating `__QADD16` operations into the selected output channel(s), using the original square-root pan table.

Do not reorder the async/modulation stages or render voices in a different sequence without a measured golden-reference comparison. The order of sequential modulation writes is observable.

### Six voice renderer entry points

| Voice | Async update | Synchronous block |
|---|---|---|
| Drum 1–3 | `calcDrumVoiceAsync(voiceNr)` | `calcDrumVoiceSyncBlock(voiceNr, buffer, size)` |
| Snare | `Snare_calcAsync()` | `Snare_calcSyncBlock(buffer, size)` |
| Cymbal | `Cymbal_calcAsync()` | `Cymbal_calcSyncBlock(buffer, size)` |
| HiHat | `HiHat_calcAsync()` | `HiHat_calcSyncBlock(buffer, size)` |

The Cymbal and HiHat voices each use two modulation oscillators, combine their outputs with saturating addition, then FM the carrier. Snare has its own tonal oscillator/noise mix path. Keep these distinct source paths.

### Initial DSP source module set identified

The following original `DSPAudio` source files are directly in the voice/render dependency area and must be included or explicitly proven unnecessary by the final call-graph audit:

- Voice/render core: `mixer.c`, `DrumVoice.c`, `Snare.c`, `CymbalVoice.c`, `HiHat.c`.
- Oscillator and tables/samples: `Oscillator.c`, `wavetable.c`, `Samples.c`.
- Modulation/time: `modulationNode.c`, `lfo.c`, `SlopeEg2.c`, `Decay.c`, `snapEg.c`.
- Voice tone/shaping: `ResonantFilter.c`, `distortion.c`, `transientGenerator.c`, `transientTables.c`.
- Shared DSP helpers/tables: `BufferTools.c`, `squareRootLut.c`, `random.c`, `dither.c` (final usage still to be confirmed).

Headers and compile-time configuration remain part of the source contract. The aggregate host build now compiles and relocatably links the selected DSP source set, including the helper/table units listed above; only the production RNG provider and standard C runtime remain unresolved.

### Hardware and non-DSP coupling found inside the source

- The generated FM-1 mixer copy replaces output-jack GPIO detection with a routing pass-through and removes the trigger/sequencer phase callback. The original two stereo buses and routing values are retained.
- Generated FM-1 copies of `DrumVoice.c`, `Snare.c`, `CymbalVoice.c` and `HiHat.c` remove only physical trigger-gate output and its `voiceControl_noteOff` side effect. The oscillator, envelope, transient, filter and modulation calculations are compiled from the original source.
- The prepared oscillator uses narrow FM-1 detune/note-frequency compatibility headers and preserves the original default-note constant. Full MIDI parser and sequencer runtime are not linked. A BPM-only provider remains for the original LFO sync getter.
- `mixer_calcNextSampleBlock()` renders fixed `OUTPUT_DMA_SIZE` blocks and writes two separate `int16_t` output arrays with interleaved left/right samples. FM-1's BSP expects signed 32-bit stereo samples, 24-bit left-justified. The output conversion belongs at the host boundary; do not alter the internal LXR voice sample format without evidence.
- The original mixer uses CMSIS-style saturating arithmetic/intrinsics (including `__QADD16`) and GPIO register access. These are not portable DSP primitives; identify and replace only the platform intrinsic/GPIO boundary with behaviorally equivalent implementations/adapters, then test against the original.

### Initialization observations

The original voice initializers establish non-neutral defaults that must be preserved. Confirmed examples:

- Three Drum voices: volume 0.8, pan 0, carrier/modulator base frequency 440 Hz, coarse note field `70 << 8`, FM amount 0.5, volume modulation on, distortion shape initialized with 2.0, pitch modulation amount 0.5, filter type 1, decimation rate 1; the three carrier waveforms are initialized as `TRI + voiceIndex` in source.
- Snare: volume 0.8, pan 0, tonal and noise oscillator base frequency 440 Hz, coarse note field `70 << 8`, volume modulation on, distortion shape 2.0, pitch modulation amount 0.5.
- Cymbal and HiHat: volume 0.8, pan 0, two modulator oscillators with initial SINE and NOISE choices respectively, FM gains 0.5 each, volume modulation on, distortion shape 2.0; carrier starts with waveform value 1 and FM enabled.
- These are initialization values from source, not claims about factory preset contents. Complete every field's default by tracing all initializers and preset load behavior before finalizing the parameter default table.

### Remaining open before target build and device test

1. Validate a production FM-1 RNG source on real hardware. The pinned BSP's `fm1_ble_rng32()` is only a candidate; its header says the BLE/radio register path is not hardware-verified.
2. Compile and link the DSP objects plus ALNK0 audio host with the pinned pi32v2 toolchain and BSP ISR assembly.
3. Verify the actual ALNK0 sample clock on the pinned BSP and physical device; the 544-tick / 24 MHz estimate is not accepted as measured truth.
4. Measure CPU render time against the 16-frame DMA deadline and audit static RAM/Flash placement for six voices, built-in Crash, tables and DMA buffers.
5. Complete the FM-1 application linker/package path and test real audio on the physical device.

## Additional dependency closure findings — sample memory and randomness

- `DSPAudio/Samples.c` contains the embedded `crashSample[32768]` waveform used by the crash/sample oscillator path. Keep the original sample bytes unchanged.
- Oscillator waveform IDs `0x00..0x05` are the built-in synthesis/noise/crash choices; IDs from `OSC_SAMPLE_START = 0x06` address user samples.
- User-sample playback in the upstream source calls `sampleMemory_getNumSamples()` and `sampleMemory_getSampleInfo()`, but this feature is explicitly excluded from the FM-1 product scope. Do not port `SampleMemory.c`, the SD/FAT import path or an equivalent sample catalog/provider. The FM-1 oscillator preparation step removes these dependencies while preserving the separate built-in Crash path.
- The STM32 sample storage path comprises `SampleMemory.c/.h`, `flash_if.c/.h` and SD/FAT import. This entire path is excluded from FM-1; do not reuse its addresses or add a replacement provider.
- `DSPAudio/random.c` is only a wrapper around the STM32 hardware RNG (`RCC_AHB2PeriphClockCmd`, `RNG_Cmd`, `RNG_GetRandomNumber`). Random oscillator/LFO behavior therefore has a hardware dependency. Replace only the random-number provider with an FM-1-compatible source while retaining the original call contract and verifying distribution/sequence-dependent DSP behavior.
- `Oscillator.h` also includes the STM32 header and SampleRom header. This confirms that the oscillator's public header currently leaks both platform and storage dependencies; isolate those declarations in a narrow FM-1 compatibility boundary rather than importing the STM32 HAL or the whole SD subsystem into the DSP host.

### Original compile-time configuration captured for the port audit

The original `mainboard/LxrStm32/src/config.h` snapshot defines or selects:

- `OUTPUT_DMA_SIZE = 32`
- `UNIT_GAIN_DRIVE = 0`
- `SET_PARAM_ARRAY_IN_PARSER = 1`
- `USE_FILTER_DRIVE = 0`
- `CALC_TONE_CONTROL = 0`
- `AMP_EG_SYNC = 0`
- `ENABLE_MIX_OSC = 1`
- `ENABLE_DRUM_SVF = 1`
- `EG_SPEED = 1`
- `PITCH_AMOUNT_FACTOR = 32`
- `USE_DAC2 = 1`
- `USE_SD_CARD = 1`
- `INTERPOLATE_OSC = 1`
- `INTERPOLATE_FM_OSC = 1`
- `USE_BOOTLOADER = 1`
- `SYNTH_FS = I2S_AudioFreq_44k`
- `REAL_FS = 44002.7573529412f`
- `NUM_VOICES = 3` (three instances of the DrumVoice class, in addition to the separate Snare, Cymbal and HiHat classes).

This is the original STM32 configuration, not the final FM-1 configuration. Any macro that changes an algorithm or feature must be kept at its original value unless a measured target constraint makes a change unavoidable and the user approves it. Timing and DMA macros may require a documented host adaptation.

### Startup-order observation

Original `main.c` calls `mixer_init()` and pre-renders one block before `CodecInit()`, `parameterArray_init()`, trigger/modulator setup, and the individual voice initializers. Then it initializes the six voices and starts the main loop. Reproduce only what is necessary for a valid FM-1 DMA start, but compare startup/silence behavior explicitly; do not blindly copy STM32 initialization order.

## FM-1 audio-host boundary design — 2026-12-10

Pinned BSP API inspected directly from `hugelton/felucca-bsp` commit `9670b5d34082700d0a7413eb6264abe1756c0ece`, file `boards/fm1/fm1_audio.h`.

### Proposed block-to-DMA schedule

- Keep original LXR `OUTPUT_DMA_SIZE = 32`: each call to `mixer_calcNextSampleBlock()` renders 32 frames per stereo bus.
- FM-1 ALNK0 owns a double buffer of signed `int32_t` stereo frames, 24-bit left-justified. The BSP `fm1_audio_init(buf, half_words, isr, prio)` takes the number of 32-bit words in **one half**, not the whole buffer.
- Proposed first host buffer: 256 stereo frames per half = 512 words per half; two halves = 1024 `int32_t` words total.
- Fill each free half by running the unchanged LXR block renderer eight times (8 × 32 = 256 frames). This keeps LXR's internal block size and gives the ISR a larger deadline window than rendering one 32-frame block per interrupt.
- At a nominal 44.1 kHz, 256 frames represent about 5.80 ms. This is a sizing estimate only; the exact FM-1 sample rate and worst-case render time must be measured before accepting this buffer size.
- ISR sequence must follow the pinned BSP contract: read `fm1_audio_pending()`; acknowledge auxiliary flags with `fm1_audio_ack_aux(p)`; if `p & FM1_AUDIO_HALF`, obtain `fm1_audio_free_half()`, render only into that free half, then call `fm1_audio_ack_half()`. Keep the ISR wrapper/priority consistent with the BSP example. Call `fm1_audio_stop()` on fatal audio-host fault.

### Internal LXR bus to FM-1 stereo mapping

- LXR `mixer_calcNextSampleBlock(output, output2)` produces two independent interleaved stereo buses. In the original enum, route 0 is `MIXER_ROUTING_DAC1_STEREO`; `mixer_init()` assigns route 0 to all six voices by default. The mixer writes DAC1 stereo into `output2` and DAC2 stereo into `output`.
- FM-1's inspected ALNK0 interface exposes one stereo stream. The host adapter should retain both original LXR buses in separate 32-frame scratch buffers, then saturating-sum corresponding L/R samples into the FM-1 stream. This preserves the original per-voice routing choices in software, while documenting that the two physical LXR stereo outputs cannot remain independently addressable on the single FM-1 stereo output.
- Convert the two interleaved signed 16-bit LXR stereo buses only at the final FM-1 boundary. Sum corresponding samples in a 64-bit intermediate, scale by 65,536 into signed 24-bit left-justified `int32_t` (valid bits 31..8), saturate to `[-0x80000000, 0x7FFFFF00]`, and leave the low eight bits zero. The earlier `* 256` note described right-justified Q23 and was incorrect for the pinned BSP. Do not change internal voice sample width or DSP gain structure.
- Jack-detection GPIO in `mixer_checkOutJackAvailable()` is STM32-specific. The FM-1 adapter must replace physical jack detection with an explicit software route policy; it must not read STM32 GPIO registers. Default all-voices-to-DAC1 behavior remains unchanged.

### Sequencer / trigger coupling that must be isolated

- `mixer_calcNextSampleBlock()` calls `trigger_tickPhaseCounter()`; the original trigger implementation uses external-clock phase tracking and calls `seq_setDeltaT(-1)`. This is sequencer timing, not voice synthesis. The first DSP-only host needs an explicit inert external-sync adapter until the original sequencer/clock phase is ported; do not import the full STM32 TriggerOut/Sequencer stack into the DSP host.
- Voice renderers call trigger/gate functions on note-off paths when gate mode is active. The host adapter must report gate mode disabled in the first DSP-only milestone, while retaining the original voice calls and a documented future trigger adapter contract. Do not edit the voice DSP code to remove these calls.
- `TriggerOut.c` is not portable: it includes STM32 GPIO, EXTI, timer and sequencer APIs. Do not compile it for FM-1.

### Remaining hardware service contracts

| Original dependency | FM-1 host contract |
|---|---|
| `GetRngValue()` / `initRng()` | Supply a 32-bit random provider with appropriate distribution and initialization. No matching RNG service was found in the inspected pinned BSP; choose and validate a target source before compiling noise paths. |
| `sampleMemory_getNumSamples()` / `sampleMemory_getSampleInfo()` | Excluded from FM-1. Remove these references from the oscillator copy; do not add a dummy or production sample provider. |
| `midiParser_calcDetune()` | Provide the exact original fine-detune conversion as a small DSP compatibility function; do not import the MIDI parser. |
| `MidiNoteFrequencies[]`, `SEQ_DEFAULT_NOTE` | Keep the original frequency table and default-note constant available without linking the sequencer. |
| `trigger_isGateModeOn()`, `trigger_triggerVoice()`, `voiceControl_noteOff()` | Gate disabled for DSP-only host; retain no-op hardware-side adapter functions for link closure, then implement real trigger behavior only with the later control/sequencer integration. |
| STM32 `__QADD16` / `__QSUB16` | Provide bit-exact packed signed-halfword saturation. The APSR read was confined to unused single-sample APIs, which are removed from the FM-1 copy. |

### Source issues requiring golden-reference tests (not silently corrected)

1. User-sample bounds and one-shot behavior are out of FM-1 scope because user-sample playback is excluded.
2. Built-in Crash interpolation reads the next table value when interpolation is enabled. Verify the final-table boundary and any required guard/padding in the Crash-only golden tests.
3. Several original interpolation expressions use `(phase & 20000) * 0.00000762939453125f`; preserve the source expression for the first baseline. Do not normalize it to a conventional phase mask without reference-output evidence.

These are audit findings and test targets, not approved DSP changes.

## Pitch compatibility closure — original formulas captured

Source: original LXR v1 `MidiParser.c`, `MidiNoteNumbers.h`, and `Sequencer/sequencer.h`.

- `SEQ_DEFAULT_NOTE = 63`.
- `MidiNoteFrequencies[]` is the original 128-entry float table for MIDI notes 0–127, from 8.1757989156 Hz through 12543.853951416 Hz. Reuse the original table verbatim; do not regenerate it with a different math library or equal-temperament formula.
- Fine-pitch byte is the low byte of `osc->midiFreq`. The exact source formula is:
  `frac = value / 127.f - 0.5f;`
  `cent = 1.f;`
  `cent += frac * (1.0594630943592952645618252949463f - 1.f);`
  The original `if (cent >= 0)` is always true because `cent` was initialized to 1, and both branches currently contain the same `SEMITONE_UP` expression. Preserve the effective source formula; do not "correct" it to use `SEMITONE_DOWN` during the port.
- Coarse note calculation is `(midiFreq >> 8) + (baseNote - 63)`, clamped to 0–127; oscillator frequency is `MidiNoteFrequencies[note] * cent`.
- A narrow FM-1 compatibility implementation can provide `midiParser_calcDetune()`, the original note-frequency table and `SEQ_DEFAULT_NOTE` without importing the MIDI parser or sequencer.

### Scalar-vs-block oscillator path

- The mixer voice renderers call the block oscillator functions. Repository-wide code search found no call site for the public scalar `calcNextOscSample()` / `calcNextOscSampleFm()` outside their declarations/definitions.
- The scalar `calcNoise()` API reads ARM `APSR.V`, while the active `calcNoiseBlock()` path detects unsigned wrap using `lastPhase > phase`.
- Source search found no external call sites for the scalar APIs; the FM-1 source-preparation step removes them. Do not port or emulate the APSR read. Preserve the block noise path exactly.
- The scalar noise code also leaves the previous output unchanged when a phase wrap occurs but the random value is `<= 0x00ff`; when no wrap occurs it sets output to zero. Preserve this detail in any scalar compatibility implementation.

### Random provider decision still open

The pinned FM-1 BSP snapshot exposes no random-number service in the inspected headers/search results. The original LXR RNG wrapper directly uses STM32 hardware RNG. Before the first build, choose a target-side provider with a documented seed source and a deterministic test mode. The provider must return 32-bit values and preserve the original callers' cast/threshold behavior. Do not replace random calls with constants or a low-quality ad hoc counter.

## User-sample storage and playback audit — original source

Source snapshot: `SonicPotions/LXR` commit `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.

### Original on-device sample pipeline

1. `SD_Manager.c` mounts FAT and scans `/samples` for 8.3 filenames whose extension is uppercase `.WAV`. It counts directory entries; it does not sort filenames.
2. `sd_setActiveSample(i)` reopens the directory and selects the i-th matching WAV in FAT enumeration order. It opens the file and scans byte-by-byte for the literal `data` chunk marker, then reads the following 32-bit data length.
3. The loader reads PCM data from that data chunk in blocks and writes it into the STM32 sample flash region. The original code does not parse/validate RIFF format, channels, bit depth, sample rate, or byte order. It effectively assumes signed little-endian 16-bit PCM and uses the raw sample values.
4. `SampleMemory.c` stores a sample count at `SAMPLE_ROM_START_ADDRESS`, then concatenated sample payloads; metadata is stored separately at `SAMPLE_INFO_START_ADDRESS`. Both addresses are STM32-specific and must never be reused on FM-1.
5. `SampleInfo` fields are `name[3]`, `uint16_t size`, `uint32_t offset`. The source comments claim 7 bytes, but the C struct may have ABI padding before the 32-bit offset. Its actual `sizeof(SampleInfo)` under the original ARM compiler must be measured/confirmed; do not serialize a guessed packed 7-byte layout.
6. Loader sets `info[i].size = len / 2`, i.e. number of signed 16-bit samples, and `info[i].offset` is a byte address into STM32 flash. The DSP casts that address to `int16_t *`.
7. User-sample playback is one-shot. Oscillator phase is converted to a sample index with `phase >> 17`; phase advances while the current sample index is below `info.size`, then freezes at end. The sample pitch/phase increment is handled by the original oscillator code.

### Consequences for FM-1 provider

No FM-1 sample provider, importer, FAT scanner, metadata catalog or sample cache will be implemented. This entire storage pipeline is excluded by the current scope decision. Keep only the built-in Crash asset and its dedicated block-render routines.

### Confirmed source hazards

The sample-import, catalog-index, FAT-order and one-shot bounds hazards above are historical findings for the excluded user-sample feature. They are not FM-1 implementation tasks. The only sample asset retained in this port is the built-in Crash table, whose interpolation boundary is covered separately.

### Crash sample is separate

- The built-in `crashSample[32768]` is a compiled 8-bit unsigned PCM-like table embedded in `DSPAudio/Samples.c`; it is not part of the SD user-sample catalog.
- The original crash oscillator maps each byte to signed amplitude with `(sample - 127) * 256`, and interpolates using the existing source expression. Keep this table byte-for-byte and keep its playback path separate from signed 16-bit user samples.

## FM-1 scope decision: user WAV samples excluded

User explicitly confirmed that loading/using personal WAV samples is not needed.

- Do not port the original SD-card WAV import pipeline, FAT directory scan, STM32 SampleMemory flash catalog, or user-sample playback/storage provider.
- Remove those dependencies from the FM-1 build closure once implementation begins.
- Preserve all six original LXR voices and their native synthesis algorithms.
- Preserve the built-in Crash table and its dedicated oscillator playback path; it is part of the original engine, not the optional user-WAV catalog.
- Keep the original oscillator waveform modes and transient tables. This decision excludes only user-loaded WAV sample support, not synthesis waveforms or built-in sound data.
- The pinned upstream submodule remains untouched. `prepare_oscillator.py` creates a separate FM-1 source copy with SampleMemory and user-sample playback references removed; the built-in Crash path remains.

## Original DMA block and static-data placement audit — 2026-12-10

### Effective original LXR block size

- `AudioCodecManager.h` defines `DMA_MODE_ACTIVE 1`.
- `config.h` initially defines `OUTPUT_DMA_SIZE 32`, then overrides it to `16` under `#if DMA_MODE_ACTIVE`.
- Therefore the active original firmware renders **16 frames per mixer block**, not 32.
- `LFO_SR = REAL_FS / OUTPUT_DMA_SIZE` is consequently about **2750.17 Hz** using the original `REAL_FS = 44002.7573529412 Hz`. The earlier 32-frame / ~1375-Hz interpretation was incorrect and is superseded.
- The FM-1 host may batch multiple original 16-frame calls to fill its DMA half, but must preserve the original LFO dispatch cadence and all per-block state updates. The FM-1 half-buffer frame count and actual sample rate still need verification before calculating the deadline.

### Immutable audio assets: measured source sizes

The original source declarations give these exact raw payload sizes (excluding alignment and object overhead):

| Asset | Bytes |
|---|---:|
| Sine table, 4097 × int16 | 8,194 |
| Saw, triangle, rectangle tables, 3 × 11 × 1024 × int16 | 67,584 |
| Built-in Crash, 32768 × int8 | 32,768 |
| Transient PCM, 12 × 2205 × int8 | 26,460 |
| Transient volume table, 69 × float | 276 |
| Square-root pan LUT, 128 × float | 512 |
| **Total** | **135,794** |

- These assets are immutable and must not be copied into the FM-1's 96-KiB application RAM.
- In the STM32 source, the immutable tables use `INCCM`, whose section is `.ccm` and is preloaded from Flash into CCM at startup. That placement is STM32-specific and cannot be carried over literally.
- On FM-1, place immutable tables/assets in XIP/read-only Flash and read them in place, subject to a real-device audio test. Keep mutable state in RAM: `INCCMZ` objects are zero-initialized state, and `ampSmoothValue` is mutable despite using `INCCM`.
- Preserve all table bytes and indexing. This is a memory-placement adaptation, not a waveform or DSP change.

### Dither and random-source closure

- `USE_AMP_FILTER` is not defined in the inspected original `config.h`. The default DrumVoice render path therefore uses `bufferTool_addGainInterpolated()`; the dithered amplitude-filter path is conditional and inactive in the stock configuration.
- `dither.c` is not required by the active stock voice-render path on that configuration. `BufferTools.c` still contains dither helper functions, so final object/link inclusion must be checked rather than assuming the entire helper object can be dropped.
- The random provider **is** required by active DSP options: oscillator noise and `LFO_NOISE` call `GetRngValue()`. Sequencer/random pattern calls are deferred with the sequencer.
- The pinned FM-1 BSP exposes `FM1_RNG_LO` / `FM1_RNG_HI` and `fm1_ble_rng32()` in its BLE hardware header. This is a candidate source for the compatibility adapter, not yet an approved production RNG: confirm register accessibility and output behavior on the actual device, and keep a deterministic seeded provider for tests.
- User WAV sample import/playback is explicitly excluded by project decision. The built-in Crash and oscillator waveforms remain required; no SD/STM32 SampleMemory provider is needed.

### Updated source-closure status

- User WAV/SD/STM32 sample-storage path: excluded by user decision.
- Immutable table placement: source sizes measured; FM-1 XIP placement specified, not implemented.
- Active dither: inactive under stock defines; final link closure pending.
- DSP RNG: required; FM-1 candidate identified but not device-validated.
- No DSP implementation, build, flash, or physical audio test has been performed.

## Source provenance

The exact upstream source snapshot is now pinned in the main repository as Git submodule `firmware/lxr` at `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`. The submodule is source provenance only; the FM-1 build source list and compatibility layer are still to be implemented.


### Crash versus user-sample playback — source-level separation

Audited directly against the pinned LXR source snapshot `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`:

- `DSPAudio/Samples.c` defines the built-in `const unsigned char crashSample[32768]`. It is a fixed 32-KiB, 8-bit mono, 32-kHz asset. `Samples.h` exports only this array. It is not loaded from SD or the user-sample flash area.
- `DSPAudio/Oscillator.h` assigns `CRASH = 0x05` and `OSC_SAMPLE_START = 0x06`. In `Oscillator.c`, Crash has its own explicit `case CRASH` in both FM and non-FM block render paths and calls `calcSampleOscFmBlock()` / `calcSampleOscBlock()`, which read `crashSample`.
- User-sample playback is a separate `default` branch for waveform IDs at or above `OSC_SAMPLE_START`. It calls `sampleMemory_getNumSamples()` and `sampleMemory_getSampleInfo()`, then reads the user sample from the legacy STM32 sample-ROM address space.
- `SampleRom/SampleMemory.c` owns that user-sample flash storage and its upload path. It calls `sdManager_init()` only under `#if USE_SD_CARD`; `sampleMemory_loadSamples()` reads SD sample data and writes the separate STM32 sample-ROM region. This path is not required for the built-in Crash.
- The DSP oscillator header currently includes the legacy SampleMemory header, so the compatibility port must remove that compile-time coupling without changing the dedicated Crash case or its sample-render routines. The excluded user-sample waveform IDs must be rejected/disabled at the host/parameter boundary; do not route them into a fake sample provider.
- Keep `Samples.c` and its exact 32,768-byte Crash payload in read-only Flash/XIP. Do not remove or rewrite it. Keep the existing oscillator and Crash rendering algorithms unchanged.

This closes the architectural distinction: **built-in Crash stays; external/user WAV sample import, SD access, and STM32 sample-ROM management go out.** No source code has been ported or compiled by this audit.


### DSP compile-boundary scan — original include dependencies

A direct include scan of the pinned source files gives the following compatibility boundaries for the first CPU0 host. This is a compile-dependency map, not yet the final object/link manifest.

- `mixer.c`: includes legacy `AudioCodecManager.h` and `Hardware/TriggerOut.h` in addition to the six voice modules, buffer helpers, and pan LUT. Replace the codec/DMA ownership with the FM-1 audio host; keep the mixer and voice DSP order unchanged.
- `DrumVoice.c`, `Snare.c`, `CymbalVoice.c`, `HiHat.c`: all include `TriggerOut.h`; DrumVoice also includes `ParameterArray.h`. Trigger side effects need a narrow host adapter. Do not remove or rewrite the render calculations.
- `Oscillator.c`: includes `MidiParser.h`, `MidiNoteNumbers.h`, and `sequencer.h` for detune, note-frequency lookup, and default-note constants. Supply only those small compatibility contracts; do not pull the complete MIDI parser or sequencer into the DSP-only host. The user-sample calls are excluded as documented above.
- `lfo.c`: depends on the six voice structures and `valueShaper.h`; keep original LFO state and dispatch order.
- `modulationNode.c`: depends on the six voice structures and sequencer declarations. Identify the exact declarations actually referenced before adding a shim; do not link the sequencer implementation in this milestone.
- `random.c`: includes the STM32 device header. Replace only the random-number provider boundary with an FM-1 adapter and a deterministic test provider.
- `1PoleLp.c`: includes `globals.h`, `config.h`, and the STM32 device header. Its active-path requirement and global dependencies still need call-graph confirmation before inclusion.
- `wavetable.c`, `ResonantFilter.c`, `SlopeEg2.c`, `Decay.c`, `snapEg.c`, `automationNode.c`, `transientGenerator.c`, `transientTables.c`, `distortion.c`, `BufferTools.c`, `squareRootLut.c`, and `Samples.c` have no direct STM32 header include in the scanned translation unit. Their transitive headers, compile defines, and link references still need checking.

### Compatibility implementation order

1. Define FM-1-owned configuration and the exact 16-frame LXR block contract.
2. Add narrow compatibility headers/adapters for STM32 scalar/intrinsic declarations, trigger I/O, codec/mixer output, RNG, note lookup/detune, and sequencer constants.
3. Compile the standalone/table/helper translation units first, then filters/envelopes, oscillator, modulation, individual voices, and finally mixer.
4. For each module, record the exact compiler command, warnings, unresolved symbols, and object size. Do not change an upstream DSP algorithm to make a compile error disappear.
5. Keep all platform replacements outside `firmware/lxr`; the pinned upstream submodule must remain unchanged.

No compatibility source files or DSP objects have been created yet. This scan is the basis for the next implementation step, not evidence of a successful compile.


### FM-1 compatibility layer — first implementation slice

Added `firmware/lxr_fm1/` without modifying the pinned upstream submodule:

- `include/config.h`: FM-1 DSP build configuration. The effective original LXR render/LFO block remains 16 frames. `USE_SD_CARD=0`; the stock DSP feature switches remain enabled/disabled as in the inspected upstream configuration.
- `INCCM` is mapped to `.rodata.lxr`, not copied into CCM/RAM. The current FM-1 linker script collects `.rodata*` into XIP `.text`, so these immutable constants remain in Flash.
- `include/stm32f4xx.h`: a deliberately minimal type-only bridge. It does not define fake peripheral registers or emulate STM32 hardware.
- `build_tables.sh`: checks the exact upstream submodule SHA and compiles the four immutable source units individually: `wavetable.c`, `transientTables.c`, `squareRootLut.c`, and `Samples.c` (built-in Crash). It accepts `LXR_CC` and `LXR_TARGET` overrides for controlled compiler checks.

**Verification boundary:** the build harness and shims are committed, but no compiler has been run in this environment. Therefore there is no compile-pass claim yet, no linked DSP host, no firmware image, and no FM-1 audio test. Next action is to run this table-only compile with the JieLi toolchain, fix only platform/build issues, then admit pure DSP helpers one translation unit at a time. Do not add a module that touches STM32 peripherals until its FM-1 adapter is explicit.


### Incremental helper compile stage added

Added `firmware/lxr_fm1/build_helpers.sh` for four source-faithful helper units with no direct STM32 peripheral dependency:

- `Decay.c`
- `snapEg.c`
- `SlopeEg2.c`
- `distortion.c`

Each source is compiled as a separate object against the FM-1 compatibility include path. The original files remain in the pinned submodule and are not edited. This stage is prepared but not yet executed with the JieLi compiler.


## Packed saturating arithmetic compatibility — 2026-12-10

Inspected the pinned original `DSPAudio/BufferTools.c` and `BufferTools.h`.

- The original `bufferTool_addBuffersSaturating()` and `bufferTool_subBuffersSaturating()` call `__QADD16` / `__QSUB16` for each `int16_t) sample. The intrinsic is a packed operation on two signed 16-bit lanes; with scalar samples promoted to `int32_t`, the low lane carries the sample result and the high lane is independently saturated.
- Ordinary signed addition/subtraction is not equivalent: it can wrap instead of saturating at -32768 / 32767.
- Added `firmware/lxr_fm1/include/lxr_arm_compat.h` with explicit signed-lane decoding and independent saturating add/subtract for both packed lanes. The existing type-only `stm32f4xx.h` bridge now includes this narrow adapter. No STM32 peripheral registers are emulated.
- Added `firmware/lxr_fm1/tests/test_arm_compat.c` and `test_arm_compat.sh`. The tests cover positive/negative saturation, independent high/low lanes, mixed-sign lanes, and the scalar-promotion call pattern used by BufferTools.
- The host test was compiled with native `cc -std=c11 -Wall -Wextra -Werror` and passed. This verifies the compatibility helper on the host compiler only; it is **not** a JieLi pi32v2 compile, a complete LXR object build, or an audio equivalence test.

### Next compatibility gates

1. Run the same tests with the JieLi compiler/target to confirm target compiler acceptance and packed result behavior.
2. Compile the original `BufferTools.c` against this adapter and record all remaining unresolved dependencies (including dither declarations).
3. Add golden vectors comparing the FM-1 helper with the original ARM intrinsic on an ARM reference build before admitting it into the full six-voice DSP path.


## RNG and dither dependency audit follow-up — 2026-12-10

Inspected the pinned original files at `SonicPotions/LXR@dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`:

- `DrumVoice.c` calls `bufferTool_multiplyWithFloatBufferDithered()` only inside `#ifdef USE_AMP_FILTER`. The stock configuration leaves `USE_AMP_FILTER` undefined, so this dithered amplitude-filter path is not active in the selected build configuration.
- `DrumVoice.h` still includes `dither.h` and retains a `Dither` member in each voice structure even when the feature is disabled. Do not remove or repack that member without a separate ABI/RAM review; the compile-time feature gate only proves the processing call is inactive.
- `BufferTools.c` itself defines the dithered helper functions unconditionally and `BufferTools.h` includes `dither.h`. Therefore, before selecting the final source list, compile and link the exact translation unit under the target compiler's inline semantics. Do not assume that disabling `USE_AMP_FILTER` automatically removes every reference to `dither_process()` from the object.
- RNG is still a required DSP dependency independently of dither: the pinned `lfo.c` calls `GetRngValue()` for `LFO_NOISE`, and `Oscillator.c` calls it for its noise paths. The LFO/oscillator random behavior must remain available; replacing the provider must not change the call sites or noise scaling.
- The pinned BSP `chip/fm1_ble.h` defines `fm1_ble_rng32()` as a read of `FM1_RNG_LO` and `FM1_RNG_HI` at `0x13B00/0x13B04`. However, that same header explicitly says its BLE register work has not run on a real FM-1, and the RNG accessor is only documented from a hardware fact sheet. It is therefore **not approved as the production RNG adapter yet**. Do not touch these registers from the audio ISR until their availability, initialization requirements, read behavior and timing are verified on the physical device.
- Keep the RNG interface narrow and injectable: deterministic seeded provider for repeatable host/golden tests; production FM-1 provider remains unresolved pending a hardware-verified source. Do not silently substitute libc `rand()` or change the original oscillator/LFO random conversion.

### Exact next compile checks

1. Determine the upstream build's C inline mode and compile flags; compile the original `BufferTools.c` with the current FM-1 headers using the pinned pi32v2 compiler.
2. Inspect the resulting object/undefined-symbol list to determine whether `dither_process()` and `GetRngValue()` remain link dependencies when `USE_AMP_FILTER` is disabled.
3. Compile the block-render oscillator copy after the RNG and note/detune interfaces are explicit. The single-sample APSR path is removed because no voice calls it. Add a seeded RNG test provider before audio golden tests.
4. Keep the production hardware RNG adapter blocked until physical FM-1 validation is available.

This checkpoint records source-level findings only. No RNG hardware test, pi32v2 compile, DSP link, firmware image, flash or audio-device test has been performed.


## C inline compatibility and BufferTools — 2026-12-10

The pinned LXR source uses a legacy external-inline pattern:

- `BufferTools.h` declares 13 `bufferTool_*` functions as `inline`;
  `BufferTools.c` supplies their `inline` definitions.
- `random.h` declares `GetRngValue()` as `__inline`;
  `random.c` supplies its `__inline` definition.
- These functions are called across translation units, including
  `bufferTool_addBuffersSaturating()`, `bufferTool_clearBuffer()`,
  `bufferTool_addGain()`, `bufferTool_addGainInterpolated()` and
  `GetRngValue()`.

The FM-1 compile scripts use `-std=c11`. C11 inline semantics do not
guarantee the external definitions expected by this legacy source layout.
A native reproduction with GCC 14 and Clang 17 showed that default C11
mode emits no global `bufferTool_clearBuffer` definition, while
`-fgnu89-inline` emits it. The flag is therefore now explicit in
`build_tables.sh`, `build_helpers.sh` and the new
`build_buffertools.sh`. It is a compiler compatibility setting only;
no upstream DSP source or algorithm is modified.

The new `build_buffertools.sh` compiles the pinned `BufferTools.c` with
the FM-1 type/ARM shim and checks that all 13 legacy inline symbols are
exported in the object. The script has not yet been run with the JieLi
pi32v2 compiler because that toolchain is not available in this runtime.

The object also contains dither helper functions, and those functions
refer to `dither_process()`. In the stock configuration the voice-level
call into the dithered amplitude-filter helper is guarded by
`USE_AMP_FILTER`, which remains undefined. Correction: the current Felucca app link does not pass `--gc-sections`, and `firmware/app.ld` collects all `*(.text*)` sections. The dither helper bodies therefore cannot be assumed to disappear merely because `USE_AMP_FILTER` is undefined. For a clean final link, either include the original `dither.c` plus a valid `GetRngValue()` provider, or deliberately exclude the optional dither helper definitions in a separately reviewed FM-1 compatibility copy. Do not modify the upstream submodule or remove the per-voice `Dither` member as an incidental workaround.

The RNG dependency is independent: the pinned LFO and oscillator sources
call `GetRngValue()`. The inline compatibility flag addresses symbol
emission, but the production FM-1 random provider remains unresolved
pending hardware validation. No RNG adapter or dither algorithm has been
changed.

Status: host compiler semantics reproduced; JieLi compile, target object
symbol audit, final link/GC proof, and device audio test remain pending.


### RNG value semantics — pinned source follow-up

The pinned call sites establish the required adapter contract:

- `GetRngValue()` returns a full unsigned 32-bit value, not a 16-bit sample.
- `lfo.c` uses the full value and normalizes it by `0xffffffff` when the noise LFO phase overflows. The cached random value is held between overflows.
- `Oscillator.c::calcNoiseBlock()` requests a new 32-bit value only when its phase wraps, stores it as the oscillator's noise output, then applies the original gain and 16-bit output conversion.
- `Oscillator.c::calcNoise()` intentionally narrows the returned value to `uint16_t` and applies the existing threshold logic. Do not replace this with a new noise formula or rescale it.
- The original `main.c` calls `initRng()` during startup. The FM-1 host must provide an initialization point before any LFO/oscillator render can request random data.

Therefore, the adapter must preserve the 32-bit unsigned return contract and leave all three existing conversion paths untouched. A deterministic test provider can be seeded and repeatable, but it is test infrastructure only; it must not be mistaken for the production hardware source or used to claim identical random noise to the original STM32 RNG.

No RNG implementation has been added to the production path. The FM-1 hardware source remains blocked pending on-device validation of register availability, startup requirements and read behavior.


## Oscillator, LFO and RNG dependency closure — 2026-12-10

Inspected the pinned `Oscillator.c/.h`, `lfo.c/.h`, `random.c/.h`, `MidiParser.c`, `MidiNoteNumbers.h` and `sequencer.h`.

### Oscillator

- `Oscillator.c` includes `random.h`, built-in `Samples.h`, `MidiParser.h`, `MidiNoteNumbers.h` and `sequencer.h`. It does not need the complete MIDI parser implementation: the only MIDI parser function called by the oscillator is `midiParser_calcDetune()`, used by `osc_setBaseNote()` and `osc_recalcFreq()`.
- The pinned detune function is a small exact formula using `SEMITONE_UP = 1.0594630943592952645618252949463f`; it computes `frac = value / 127.f - 0.5f`, then `cent = 1 + frac * (SEMITONE_UP - 1)`. Preserve the original expression and float precision; do not substitute a conventional +/-50-cent implementation or the unused `SEMITONE_DOWN` constant.
- `MidiNoteFrequencies[128]` is a static frequency table in `MidiNoteNumbers.h`; `SEQ_DEFAULT_NOTE` is the compile-time value 63. These can be isolated from the MIDI/sequencer runtime, but their values must remain source-identical.
- `fast_log2()` calls CMSIS `__CLZ`. The pinned ARM implementation uses the hardware `CLZ` instruction, whose defined result for zero is 32. Any FM-1 replacement must preserve that edge case; plain `__builtin_clz(0)` is not a safe substitute.
- The APSR V-flag read is confined to the single-sample `calcNoise()` path. Source search found no external call sites for `calcNextOscSample()`, `calcNextOscSampleFm()` or their single-sample helpers; the six original voices call the block-render APIs. The original LXR Makefile also links with `--gc-sections`, so this unreferenced single-sample path is discarded in the original build. The FM-1 preparation script removes those dead APIs and their `calcNoise()` dependency while retaining `calcNoiseBlock()` unchanged. No APSR emulation is required for the active block-render path.

### LFO

- `lfo_calc()` is mostly self-contained once its random provider and sine table are available; noise LFO requests a new 32-bit random value only when its phase wraps and holds the normalized value between wraps.
- The full `lfo.c` module is not isolated: `lfo_init()` calls `modNode_init()`, dispatch calls `modNode_updateValue()`, synced LFO rate calls `seq_getBpm()`, and `lfo_recalcSync()` / `lfo_retrigger()` directly access the LFO members of all six original voice globals (three drum voices, snare, cymbal and hi-hat). Preserve those six voice associations; do not replace them with a new generic LFO arrangement.

### RNG call sites beyond the DSP core

- DSP call sites: `lfo.c` and `Oscillator.c`; dither uses RNG only if its optional processing path is enabled and linked.
- The original LXR sequencer also calls `GetRngValue()` in `SomGenerator.c` and `sequencer.c` for generation/random pattern behavior. Those are outside the first CPU0 DSP/audio-host port; if the original LXR sequencer is ever brought over, it must use the same 32-bit provider contract.
- `initRng()` is called by original `main.c` during startup. FM-1 host startup must initialize its selected provider before any DSP or sequencer call site can request a value.
- The adapter contract remains a full unsigned 32-bit return value. Test-only deterministic seeded values are suitable for repeatable tests but do not reproduce the original STM32 hardware RNG sequence or establish production noise equivalence.

The upstream LXR submodule remains unchanged. FM-1-only support now includes the exact detune adapter, host-only deterministic RNG provider, and a source-preparation script that retains block-render oscillator code while excluding user samples and unused single-sample APIs. The production RNG source remains unresolved. No pi32v2 compile, complete DSP link or device audio test has been performed.


### Final-link correction — dither is not garbage-collected

The current Felucca app build was inspected directly:

- `tools/build.py` invokes `pi32v2/bin/ld -T firmware/app.ld ...` without `--gc-sections`.
- `firmware/app.ld` collects `*(.text*)` into the XIP `.text` output section. The fact that source objects were compiled with `-ffunction-sections` does not remove unused function sections by itself.
- Therefore, with the GNU89 external-inline semantics required by `BufferTools.c`, its dither helper bodies are emitted and their `dither_process()` reference remains part of the link. `USE_AMP_FILTER` only disables the voice call site; it does not remove those function definitions.
- The safe source-faithful route is to compile/link original `dither.c` and supply a valid 32-bit `GetRngValue()` implementation. The other route—exclude only the two optional dither helper bodies in an FM-1 compatibility copy—would need an explicit source-diff review and is not selected yet.

The original LXR Makefile does use `-Wl,--gc-sections`, but the FM-1 application build does not. Do not transfer that assumption between the two build systems. No final LXR/FM-1 link has been attempted yet.


### APSR flag investigation note

A local Clang 17 ARM-target probe showed that a C unsigned addition followed by `MRS APSR` may compile to a plain `ADD`, not `ADDS`; the original GCC code-generation behavior was not established. This investigation is now historical only: the FM-1 block-render source copy excludes the unreferenced single-sample `calcNoise()` path, so no APSR emulation is needed for the active six-voice render path.

The CMSIS `__CLZ` dependency has now been implemented in `lxr_arm_compat.h` with the ARM-defined zero result of 32, and host assertions cover 0, 1, 0x00010000, 0x7fffffff and 0x80000000. The expanded test passed under native GCC 14 and Clang 17. This is host-only verification; the pi32v2 target compile is still pending.


### Narrow MIDI detune adapter added

Added `firmware/lxr_fm1/midi_detune_compat.c` with the exact
`midiParser_calcDetune()` expression from the pinned LXR `MidiParser.c`.
This is the only function called from `MidiParser` by `Oscillator.c`; the
full MIDI parser and its UART/USB/front-panel dependencies are not required
for this oscillator dependency. The adapter preserves the original
`SEMITONE_UP` constant, float expression and existing duplicated branch
rather than replacing it with a conventional detune curve. Do not compile
the original `MidiParser.c` alongside this adapter, or the symbol will be
defined twice.

Host vectors for MIDI values 0, 63, 64 and 127 passed with GCC 14 and Clang
17. This validates the isolated formula on host compilers only; the pi32v2
compile and comparison against the complete original ARM firmware remain
pending.


### Deterministic host RNG provider added

Added a test-only `GetRngValue()` provider under `firmware/lxr_fm1/tests/`.
It uses a seeded xorshift32 sequence so host renders and dither tests can be
reproduced exactly. The test checks repeatability for a fixed seed, changing
successive outputs, zero-seed handling and the original `initRng()` entry
point. The test passed with GCC 14 and Clang 17 using
`-std=c11 -fgnu89-inline -Wall -Wextra -Werror`.

This provider is **test-only** and is not included by any production build
script. It is not a claim of matching the original STM32 hardware RNG or a
validated FM-1 hardware source. The production provider remains open; the
BSP `fm1_ble_rng32()` candidate remains blocked pending physical-device
validation.


### Original dither host link test

Added `test_dither_host.sh`, which compiles the pinned upstream
`dither.c` with the test-only seeded RNG provider and runs repeatability
vectors. The same source routine was reproduced locally with the exact
pinned function body and passed under GCC 14 and Clang 17. This confirms the
host test provider can satisfy the original dither interface and produce
repeatable output; it does not validate the production RNG, pi32v2 codegen,
or audio equivalence to the STM32 hardware RNG.


## User-sample exclusion in the oscillator source — 2026-12-10

The pinned `Oscillator.c/.h` still directly depend on `SampleMemory.h`
and `sampleMemory_getNumSamples()/getSampleInfo()` for user-sample playback.
That code cannot be linked while also excluding the SD/flash sample system.
The built-in Crash is separate: it uses the immutable `crashSample` table
from `Samples.c` and has its own `CRASH` waveform branches.

Added `prepare_oscillator.py` and `prepare_oscillator.sh`. They copy the
pinned oscillator source into the FM-1 build directory, then remove only the
user-sample header/prototypes/functions and replace unsupported user-sample
switch defaults with zero-filled output. The original `Oscillator.c/.h` in
the LXR submodule remain untouched. The script checks that no
`sampleMemory_`, `SampleInfo` or `calcUserSampleOsc` references remain and
that both the `CRASH` branch and `crashSample` reference remain present.

The transformation was checked against the exact pinned source fetched from
`SonicPotions/LXR@dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`; all six source
checks passed. The Python script has not yet been run against a local
submodule checkout, and the prepared oscillator has not been compiled. The APSR V-flag path is confined to the removed unreferenced single-sample APIs; the active block path remains. This is source preparation only.


### Six-voice call-site verification for block-only oscillator copy

Fetched the pinned voice sources and checked their oscillator calls:

- `DrumVoice.c` renders the three drum voices through `calcNextOscSampleBlock()` and `calcNextOscSampleFmBlock()`.
- `Snare.c` uses `calcNextOscSampleBlock()`.
- `CymbalVoice.c` and `HiHat.c` use the block and FM-block functions for their modulators/carriers.
- No voice module calls `calcNextOscSample()`, `calcNextOscSampleFm()`, `calcNoise()`, or the single-sample waveform helpers. Repository code search for these APIs returned only `Oscillator.c/.h` definitions/declarations.

The FM-1 preparation removes only these unreferenced scalar APIs and their prototypes. It leaves the block render functions, six voice call sites, and the dedicated `CRASH` block-render routines unchanged. This is the evidence for removing the APSR-dependent scalar noise code without changing the active six-voice render path.


### Oscillator header dependency narrowing

The FM-1 oscillator preparation now replaces the original broad
`MidiParser.h` include with `lxr_midi_detune_compat.h`, because the
oscillator calls only `midiParser_calcDetune()`. It replaces
`sequencer.h` with `lxr_sequencer_compat.h`, which exposes only the pinned
`SEQ_DEFAULT_NOTE = 63` constant. This avoids importing MIDI transport,
sequencer state, global voice declarations or their hardware dependencies
into the oscillator compile. The host detune test also asserts the constant.


### Block-render oscillator compile gate

Added `build_oscillator.sh`. It prepares the pinned oscillator copy,
compiles it with the pi32v2 compiler, and inspects the object symbol table to
confirm that user-sample storage, scalar/APSR APIs and full sequencer runtime
are absent while `GetRngValue()` and `midiParser_calcDetune()` remain explicit
external contracts. This gate is committed but has not been run because the
pi32v2 toolchain is not installed in the current runtime.


### Production RNG interface separated from the provider

Added `random_fm1.c`, which preserves the original LXR
`initRng()` / `GetRngValue()` API and delegates to the narrow platform
contract `lxr_fm1_rng_init()` / `lxr_fm1_rng32()`. The adapter has no
STM32 or FM-1 register access. `build_helpers.sh` compiles this adapter;
the provider symbols remain unresolved until a production source is chosen.

The host-only deterministic provider now implements that same platform
contract, so the RNG and original dither tests exercise the adapter path
rather than bypassing it. The host provider is never included in production
builds. The production provider is still open: `fm1_ble_rng32()` remains an
unverified candidate, and no software PRNG has been approved for production.


## DSP integration dependency closure — LFO, modulation and trigger boundary (2026-12-10)

Inspected the pinned upstream source directly at `SonicPotions/LXR@dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.

### LFO timing and voice ownership

- `lfo_calcPhaseInc()` uses `seq_getBpm()` only when an LFO's sync mode is nonzero. Its original synchronized base frequency is `BPM / 60 / 4`, multiplied by the exact 12-way sync scaler in the original switch. The FM-1 host must supply a tempo provider through a narrow interface; do not pull the sequencer runtime into the DSP host just to read BPM.
- Free-running LFOs do not need the sequencer tempo provider. Their existing frequency curve, phase accumulator, noise refresh timing and modulation dispatch remain original.
- `lfo_recalcSync()` and `lfo_retrigger()` explicitly address the three DrumVoice instances plus Snare, Cymbal and HiHat globals. A generic six-element replacement is not source-equivalent unless it preserves these exact six voice objects and their retrigger semantics.
- `lfo_init()` initializes its modulation target through `modNode_init()`; LFO and modulation modules are therefore not independently linkable without the original parameter/modulation runtime.

### Modulation dependency

- `modulationNode.c` includes all six voice declarations and the sequencer header. The inspected implementation uses the sequencer include for shared parameter/runtime declarations; its modulation logic directly references `parameterArray`, `paramArray_setParameter()`, `velocityModulators[6]`, and each of the six voice LFO modulation targets.
- The render-order calls `modNode_resetTargets()`, `modNode_reassignVeloMod()`, and each `lfo_dispatchNextValue()` are behaviorally coupled. Preserve their ordering and the original typed parameter read/write behavior.
- The DSP host therefore needs the original parameter-array storage and setter semantics, plus the six original voice globals. Do not substitute a simplified parameter table or bypass modulation when building the audio host.

### Trigger and physical-I/O boundary

- `mixer_calcNextSampleBlock()` calls `trigger_tickPhaseCounter()` once per 16-frame DSP block. The original trigger implementation also advances sequencer phase and accesses STM32 GPIO/timer state; those are not audio synthesis operations and must not be imported into the FM-1 DSP host.
- `mixer_checkOutJackAvailable()` reads four STM32 GPIO input pins to choose DAC routing. FM-1's first host has one stereo output, so the existing documented software routing policy must replace this hardware jack-detection read. Keep the two LXR software buses separate until the final FM-1 stereo sum.
- Voice trigger/gate calls are hardware side effects. Isolate them behind FM-1 trigger hooks while retaining the original voice calculations, envelopes and oscillator triggers. In the DSP-only milestone, physical trigger outputs are out of scope; do not compile STM32 TriggerOut.c.
- The first host may omit sequencer phase advancement and physical trigger output, but it must expose deterministic voice-trigger entry points for host tests. This is an explicit platform/application boundary, not a change to the six synthesis algorithms.

### Dependency status after this audit

Closed at source-inspection level:
- LFO BPM access can be represented by a narrow tempo provider without linking the sequencer.
- The six LFO voice associations and modulation target ownership are confirmed.
- STM32 jack detection and trigger GPIO/sequencer side effects are identified as host-boundary exclusions.

Still open:
- Exact minimal source/compile manifest and all remaining transitive includes/symbols.
- Complete original parameter runtime and initialization sequence needed for valid six-voice rendering.
- Production RNG provider and its physical-device validation.
- Verified FM-1 sample rate and DMA timing.
- JieLi target compilation, complete link, RAM/CPU measurements and device audio.

No upstream LXR source was modified. No DSP implementation was ported and no target build or device test is claimed.


## CPU0 audio-host scaffold and corrected output boundary — 2026-12-10

- Added `audio_host.c` and `lxr_fm1_audio_host.h`: a CPU0 ALNK0 double-buffer ISR host using the pinned BSP API. Each DMA half is 32 int32 words = 16 interleaved stereo frames, preserving the original LXR 16-frame mixer cadence. The host zeroes the DMA buffer before startup, renders only the BSP-reported free half, acknowledges auxiliary/half flags, and stops audio if the render callback reports a fault.
- Added `render_adapter.c`: calls the original `mixer_calcNextSampleBlock()` into two separate 16-frame stereo int16 scratch buses and converts/sums them only at the FM-1 boundary.
- Corrected the output adapter after re-reading the pinned `fm1_audio.h`: samples are signed 24-bit **left-justified** in int32 words, not right-justified Q23. The correct upper-24-bit range is `0x80000000..0x7FFFFF00`; the low eight bits are zero. `lxr_fm1_output.h` and its host test now cover this representation and saturation.
- Added `prepare_mixer.py/.sh` and `build_mixer.sh`: generated mixer copy passes selected routing destinations through instead of reading STM32 jack GPIO, and removes the STM32 trigger/sequencer phase side effect. The upstream LXR submodule remains unchanged. A separate pi32v2 compile gate exists.
- Added a BPM-only compatibility contract/provider for the original LFO sync code. Default 120 BPM matches original LXR startup; it is not a sequencer port.
- `REAL_FS` now retains the original LXR reference rate until the FM-1 ALNK0 clock is actually verified. The earlier 24 MHz / 544 figure remains an unverified estimate and is not used as the DSP rate.
- CI host checks pass for GCC and Clang, including source preparation, output-format arithmetic, and the oscillator host compile. Mixer/render-adapter host object compilation has been added to the Clang job and is pending its new run.
- Still not complete: the six-voice DSP object manifest/link, production RNG source validation, target pi32v2 compilation, final app linker/package, CPU/RAM/deadline measurements, and physical FM-1 playback. The audio host's renderer remains an explicit link dependency; no working firmware is claimed.


## Full DSP relocatable link result — 2026-12-10

The new `build_dsp_objects.sh` gate completed under Clang 21 with an
`x86_64-linux-gnu` host target. It compiled and relocatably linked:

- Original immutable tables, including built-in Crash data.
- Original envelope, filter, transient, oscillator, dither, LFO and modulation modules.
- Original mixer after only its physical jack/trigger boundary was adapted.
- Original parameter binding table plus FM-1 note-override storage.
- All six original voice engines: three DrumVoice instances, Snare, Cymbal and HiHat.
- Source-ordered `lxr_fm1_dsp_init()` and the LXR-to-FM-1 output adapter.

The aggregate object has only three unresolved symbols:
- `lxr_fm1_rng_init` and `lxr_fm1_rng32`: production hardware RNG provider, intentionally not selected yet.
- `memset`: standard C runtime dependency for the final application link.

No unresolved STM32 GPIO, physical trigger-gate, sequencer tick/BPM, or user-sample playback symbols remain in this DSP object set.

The pinned BSP contains `fm1_ble_rng32()` as a possible hardware RNG source, but its own header states the radio/BLE register path has not been run on a real FM-1. It reads fixed MMIO addresses. Do not wire it into production until it is verified on the actual device. The unresolved RNG boundary is deliberate.

This was a host-target relocatable link, not a pi32v2 target build. The pinned BSP audio host has only been exercised through a host-only API stub; actual ALNK0 clock, DMA timing, CPU budget, RAM map, final linker/package and physical audio playback remain open.
