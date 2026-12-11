# LXR sequencer port to FM-1 — source-verified checkpoint

Source pin: `SonicPotions/LXR@dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`
Target branch: `lxr-v1-fm1`

## Original sequencer contract

The upstream `mainboard/LxrStm32/src/Sequencer/sequencer.h` defines:

- 7 tracks: Drum 1–3, Snare/Clap, Cymbal, closed HiHat, and an open-HiHat track. Track 7 reuses the HiHat voice with a longer decay and chokes the closed HiHat.
- 8 patterns.
- 128 substeps per track. The 16 visible main steps each contain 8 substeps.
- A step stores volume/active bit, probability, MIDI note, and two parameter-automation destination/value pairs.
- Each pattern also stores 16-bit main-step masks, pattern-change settings, and per-track length/rotation.
- The sequencer API includes transport, internal/external clock sync, shuffle, track mute/length/rotation, pattern changes/copy/clear, recording/erase, rolls, live note entry, MIDI note output, and automation recording.

The original sequencer is not a 16-step-only sequencer. The 16 main steps are a front-panel grouping; the playback data is 128 substeps per track.

## Memory estimate before implementation

With the upstream field layout (7-byte `Step` and the original `unsigned` 4+4-bit `LengthRotate` union), the raw pattern payload is:

- 8 × 7 × 128 × 7 = 50,176 bytes for substep data.
- 8 × 7 × 2 = 112 bytes for main-step masks.
- 16 bytes for pattern settings.
- 8 × 7 × 4 = 224 bytes for length/rotation (`unsigned` bitfields make the union 4 bytes on the host and FM-1 toolchains).
- Total `PatternSet`: 50,528 bytes.

The editable temporary pattern is 6,316 bytes. The combined raw minimum is therefore 56,844 bytes (about 55.5 KiB), before automation nodes, clock state, UI state, stack, audio buffers, and the existing FM-1 application. This must be checked against the final linker map; do not silently shrink pattern count, track count, or substep resolution to make the build pass.

## FM-1 integration boundary

- Keep the upstream LXR DSP and the new LXR sequencer as one instrument subsystem, but keep the original LXR submodule pinned and unchanged.
- Do not reuse Felucca's existing `firmware/src/seq.c` as the LXR sequencer. That engine is a different four-track/64-step sequencer with different storage and playback semantics.
- Port the original LXR sequencing data model and timing/step logic behind FM-1 platform adapters. Replace only STM32-specific services (system tick, MIDI transport/output, trigger outputs, front-panel UART, storage/pattern persistence, and automation parameter dispatch) with explicit FM-1 services.
- Keep the 16-frame LXR DSP mixer cadence. Sequencer events must be scheduled outside the audio ISR and handed to the DSP through bounded event/parameter updates.
- Track 7 must preserve open-HH behavior and closed-HH choke semantics, rather than becoming a seventh independent DSP voice.

## Control/UI work after the sequencer core

The final surface remains the XOX-style FM-1 host UI, not the original LXR panel UI. The mapping pass must inventory every physical control before assigning functions: all panel buttons (including PLAY/REC, SEQ, ARP, octave controls), all rotary controls on both sides, the upper key row, the 20 note keys, and LEDs/display feedback. Do not assume the existing four-knob page mapping alone is sufficient.

The 16 main steps should remain directly accessible as a 16-step page/grid concept; substep editing must expose the eight subdivisions per main step without losing the original 128-step playback model. Pattern selection, track selection, mute, length/rotation, probability, note, and both automation lanes need reachable operations. The UI must not invent a reduced feature set simply to match the panel.

## Required validation gates

1. Host tests for step activation/probability, main-step masks, all track lengths, rotation, rolls, pattern changes/copy/clear, record/erase, and both automation lanes.
2. Golden-vector comparison against the pinned original sequencer for identical seeds, tempo, clock events, and step data.
3. Timing tests for internal clock and MIDI clock sync, including the original 24-PPQ to sequencer 32-PPQ relationship.
4. Memory-map check with the complete UI + DSP + sequencer enabled. The raw sequencer state estimate alone is already about 55.5 KiB.
5. Target pi32v2 build and complete firmware package.
6. Physical FM-1 checks: controls, LEDs/display, transport, MIDI sync, all seven tracks, pattern persistence, and simultaneous six-voice audio under worst-case sequencing/automation load.

## Implemented data-edit slice

The FM-1-owned `lxr_fm1_sequencer_edit` module now ports the source-verified data-edit operations: substep activation toggles, 16-bit main-step toggles, track/pattern clear, per-lane automation clear, track/pattern copy, track length, and live rotation compensation. It also exposes the exact probability comparison (`(random & 0x7f) <= probability`), which the playback core applies with the original once-per-eight-substep random refresh. These preserve the upstream details: clear-track initializes every eighth substep as active while clearing the main-step mask; clear leaves pattern-change settings alone; copy-pattern transfers all seven tracks' 128 substeps and per-track length/rotation but deliberately does not copy `PatternSetting`; length 16 is stored as zero; live rotation adjusts the current substep index by the rotation delta.

The separate `lxr_fm1_sequencer_playback` core now advances the seven independent track indices, starts tracks at their stored rotations, applies per-track length wrapping, checks the main-step mask and substep active bit, refreshes each track's random value at the original eight-substep boundary, applies the original inclusive probability comparison, and emits up to fourteen events (normal plus roll) with both automation lanes attached. It also reports the master-track bar boundary, performs queued manual and automatic pattern changes only at that boundary, handles the original random-next/random-previous settings, supports the original roll-rate map, immediate one-shot triggers and repeating roll events (including their independent mute/main-step behavior), and preserves the original stop behavior that clears performance rotations. The random callback is full-width `uint32_t`: probability masks to seven bits, while pattern selection uses the original full-width modulo.

The separate `lxr_fm1_sequencer_clock` core now ports the original 0.25 ms SysTick timing, integer-before-float tempo interval calculation, shuffle table and delayed shuffle behavior, 96-PPQ internal phase with `/3` sequencer and `/4` outgoing MIDI-clock prescalers, external MIDI-clock BPM averaging over eight pulses, and the original 4-substeps-per-3-MIDI-clocks alignment. It also ports trigger-expansion master-step positioning for tracks with different lengths. Clock advancement and outgoing MIDI clock are callbacks, so the FM-1 host can route playback events without putting sequencer work in the audio ISR.

The separate `lxr_fm1_sequencer_record` data module now ports nearest-step quantization, live note recording (including the source's cross-pattern wrap correction), active/armed automation writes, and eight-substep main-step erase/reset. These data operations are host-tested but are not yet wired to the live playback/UI input path.

The separate `lxr_fm1_sequencer_automation` adapter ports the original two-node-per-track behavior: changing a lane's destination restores the previous destination through a host callback, then applies the new step value through a second callback. The FM-1 parameter-ID map and actual DSP parameter restore/apply callbacks still need to be connected.

The separate `lxr_fm1_sequencer_dispatch` adapter now follows the original trigger order: automation update, trigger-off, voice note-off/on, then filtered MIDI note-on using the stored step velocity and optional per-track note override. Tracks 5 and 6 choke both hi-hat trigger lines before either voice is fired. Per-channel and all-channel MIDI note-off are also tracked. The voice-control callback receives the original unconditional note-off call before each trigger; MIDI note-off is sent only for channels with a tracked active MIDI note. All-notes-off sends MIDI note-offs without forcibly cutting the DSP tails. The host callback must still map track 6 onto the shared LXR hi-hat DSP voice with its open-hat decay behavior.

The FM-1-owned `lxr_fm1_sequencer_runtime` now connects the clock tick to playback advancement, dispatches every generated event through automation and voice/MIDI callbacks, and routes outgoing MIDI clock through a host callback. Transport start anchors the first scheduler interval to the supplied FM-1 tick timestamp; stop resets the playback state and sends MIDI all-notes-off. The runtime is deliberately scheduler-driven and must be called from the application task, not from the audio ISR. Its host test exercises a complete start → first step → next clock tick → stop path.

The sequencer is still not complete. Production RNG integration, FM-1 automation destination-to-parameter mapping, MIDI program-change output, background pattern activation, persistence, and FM-1 UI/input integration remain. The runtime callbacks are currently testable seams, not yet wired to the real FM-1 UI, DSP parameter map, or MIDI transport. Host tests cover storage, editing, recording/erase, playback, rolls, and clock/sync behavior with GCC and Clang; the target build compiles and relocatably links the sequencer objects with the pi32v2 toolchain.


## Original automation destination wire protocol — verified

Source checked directly at the pinned upstream commit `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`:

- `mainboard/LxrStm32/src/DSPAudio/automationNode.c`, `autoNode_setDestination()` lines 44–64 and `autoNode_updateValue()` lines 66–80.
- `mainboard/LxrStm32/src/MIDI/MidiParser.c`, `midiParser_ccHandler()` lines 159–166 and 803–809.
- `mainboard/LxrStm32/src/MIDI/MidiMessages.h`, `MIDI_CC`, `MIDI_CC2`, and `NO_AUTOMATION` definitions.
- `mainboard/LxrStm32/src/Sequencer/sequencer.h`, `Step::param1Nr` and `Step::param2Nr` are 8-bit fields.

The sequencer stores an automation destination as the original LXR CC address, not as a uniform zero-based sound-parameter ID:

| Stored destination | Original message | Parser parameter index |
| --- | --- | --- |
| 1–127 | `status=MIDI_CC (0xB0)`, `data1=destination` | `data1 - 1` → 0–126 |
| 128–254 | `status=MIDI_CC2 (0xF4)`, `data1=destination - 128` | `data1 + 128` → 128–254 |
| 255 (`NO_AUTOMATION`) | no message | none |

Destination 0 is not a valid target: the ordinary parser computes `data1 - 1`, which underflows. Sound parameter ID 127 is not addressable by this automation encoding; it is one of the reserved/no-ordinary-pointer entries in the source parameter map. The arithmetic above reproduces the original wire protocol; it does not mean every value through 254 is a selectable or implemented sound target. The original UI target list and CC2 switch cases remain the authority for the supported target whitelist.

On destination change, upstream restores the previous destination by reading `midiParser_originalCcValues[oldDestination]`, then sends that value through `midiParser_ccHandler(msg, 0)`. The array index is the stored destination for both ranges: ordinary CC updates its baseline at `paramNr + 1`, while CC2 updates at `paramNr`. The handler calls `modNode_originalValueChanged(paramNr)` after both CC and CC2 processing even when `updateOriginalValue == 0`; preserve this original side effect when connecting the bridge.

The previous port note claiming ordinary destinations use `data1 = destination + 1` was incorrect for sequencer automation. That offset describes neither `autoNode_setDestination()` nor `autoNode_updateValue()`; the source code above is authoritative.

The FM-1 adapter now has a pure `lxr_fm1_seq_automation_encode()` helper for this exact wire conversion. Host tests cover destinations 1, 127, 128, 254 and reject 0, `NO_AUTOMATION`, and null output. This only validates message encoding. Actual source-derived target whitelist, original baseline lookup, CC/CC2 dispatch into the real LXR handler, modulation side effects, and both lane callbacks remain to be integrated and tested.


### Where the stored destination comes from in the original UI

The source also explains why the stored destination is offset only for the lower range:

- `front/LxrAvr/Menu/Cc2Text.c` defines the authoritative `modTargets[]` table: index 0 is `PAR_NONE` (Off), index 1 is the global voice-decimation/sample-rate target, and indices 2–204 are voice-specific targets. `modTargetVoiceOffsets[]` partitions the voice ranges as 2–35, 36–69, 70–103, 104–136, 137–170, and 171–204.
- `front/LxrAvr/Menu/menu.h` documents that the automation destination UI stores an index into `modTargets[]`, and translates that entry to its real parameter number when sending it to the Cortex.
- `mainboard/LxrStm32/src/MIDI/frontPanelParser.c`, `FRONT_SET_P1_DEST` and `FRONT_SET_P2_DEST` (lines 453–475), receives the real parameter number. If it is nonzero and below 128, it increments it before storing it in the sequencer step; values 128 and above are stored unchanged.

Therefore the original UI-to-step conversion is exactly: `destination = parameter_id + 1` for parameter IDs 1–126, and `destination = parameter_id` for IDs 128 and above. Parameter ID 0 is the Off entry and ID 127 is not present as a valid target in the source table. The later sequencer automation-node-to-MIDI conversion sends the stored destination unchanged as the CC number for the lower range, or subtracts 128 for CC2. Do not collapse these two different conversion boundaries into one generic parameter-ID offset.


## Exact original automation target whitelist — verified and enforced

The pinned AVR source `front/LxrAvr/Menu/Cc2Text.c` contains 205 active `modTargets[]` entries including Off. Resolving each active entry through the pinned STM32 `ParameterArray.h` enum yields 204 unique non-Off parameter IDs. The original `frontPanelParser.c` conversion then produces these stored step destinations:

`2–5, 7–97, 100–160, 173–214, 221–226`.

This excludes Off/ID 0, reserved IDs 5/97/98/127 where applicable, the unexposed LFO voice/target selectors, and all other values not present in the active UI target list. The generic CC/CC2 wire ranges are not themselves a valid-target whitelist.

The FM-1 automation encoder now checks this exact whitelist before emitting a message. It rejects all other 8-bit destinations, including destination 1, 6, 98, 99, 161–172, 215–220, 227–254, and 255. Host regression tests exhaustively check all 256 possible stored values and verify the corresponding CC/CC2 status/data1 encoding for every accepted value.

Sources:
- `front/LxrAvr/Menu/Cc2Text.c`: active `modTargets[]` entries and `modTargetVoiceOffsets[]` ranges 2–35, 36–69, 70–103, 104–136, 137–170, 171–204.
- `mainboard/LxrStm32/src/MIDI/ParameterArray.h`: numeric `ParamEnums` values.
- `mainboard/LxrStm32/src/MIDI/frontPanelParser.c`: `FRONT_SET_P1_DEST` / `FRONT_SET_P2_DEST` lower-range +1 conversion.
- Pinned upstream revision: `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.

This whitelist gate prevents unsupported targets from reaching the later DSP bridge. It does not yet implement the original CC/CC2 parameter-specific DSP setters or baseline restore.


## Live keyboard recording — integration boundary audited

At the pinned Felucca branch source, the 27-key keyboard is sampled by `keyboard_block()` from the ALNK0 audio ISR (`firmware/src/seq.c`). The path is:

`fm1_in.notes` → `kb_map()` → `key_on()` → `chord_build()` → `input_on()`.

The key's originating Felucca track is retained in `kb_trk[k]`; note velocity is `kb_vel` (default 100, user-selectable). Key release follows `key_off()` → `input_off()`. These functions currently feed Felucca's native `song.rec` / `rec_note()` / `rec_release()` implementation, not the LXR pattern store or LXR recording helpers.

The LXR application is serviced by `lxr_fm1_seq_app_tick(fm1_ms)` from the main/UI loop. REC taps are currently suppressed in LXR UI mode. Consequently live keyboard-to-LXR note triggering, LXR note recording, note release/hold semantics, and REC indication are not yet integrated.

Upstream reference: `SonicPotions/LXR@dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`, `mainboard/LxrStm32/src/Sequencer/sequencer.c`:
- `seq_recordAutomation()`: writes only to active main/substeps; the armed-step write is independent of record mode.
- `seq_addNote()`: requires running+recording, uses the current per-track substep and original quantizer, handles pattern-wrap correction, removes the default first-substep trigger when recording elsewhere in an inactive main-step group, then activates the target substep and parent main step.

The current FM-1 record helper covers that basic step mutation and pattern-wrap case. It does not yet model the full upstream live input lifecycle (chords, held notes/TIE, overdub behavior and count-in capture), and it is not yet called from the application input path.

**Concurrency/timing gate:** sequencer voice callbacks currently run in the main task, while `audio_block()` / `lxr_fm1_render_q15()` render from the ALNK0 ISR. Keyboard events originate in that ISR. Before wiring them, the adapter must define safe DSP-trigger ownership and an ordered event handoff with timestamps/playhead reconstruction. Do not call LXR DSP callbacks or mutate the POOL-backed pattern set directly from `keyboard_block()`; do not accept a main-loop queue unless its latency and step-position accuracy are explicitly covered by tests.

This audit is source inspection only. It does not claim that live recording is implemented, that tests/build pass, or that hardware has been verified.


### Audio ownership and recording-clock gate — 2026-12-11

The render ownership check confirms that lxr_fm1_render_q15() executes from audio.c's ALNK0 ISR, while lxr_fm1_seq_app_tick(fm1_ms) and its sequencer dispatch execute in the main/UI task. The current DSP adapter directly calls the original voice trigger functions from that main-task dispatch. This must be changed before playback is considered race-safe: LXR voice-state mutations need to be serialized with the renderer, preferably by enqueueing bounded trigger events for consumption at a defined audio CTL-block boundary.

The FM-1 keyboard_block() is already in the ALNK0 audio path and has the resolved track, note, chord and velocity. It can hand voice events to the audio-owned DSP path without crossing tasks, but it must not mutate the POOL-backed LXR pattern set from the ISR. Recording events need an ordered handoff to the main-task pattern owner.

The present LXR clock is advanced from fm1_ms using a floating-point millisecond interval. Although playback exposes per-track step indices and a master-step counter, there is no continuously advancing sample-position contract for reconstructing the exact LXR step/substep at an arbitrary keyboard event timestamp. The optional FM1_INPUT_LAT diagnostic's kb_out_tick is only a latency measurement, not a general recording clock.

Therefore the next implementation gate is: establish a monotonic audio sample clock; map timestamped keyboard events to the LXR per-track playhead with swing, wrap, pattern-change and external-sync behavior; serialize all DSP triggers through the audio ISR; and test bounded queue ordering/overflow plus timestamp-to-step mapping. Only after those tests should live recording, chord/hold/TIE, overdub, count-in and REC indication be connected.

No source code changed in this audit. No test, target-build, linker-map or physical FM-1 pass is claimed.
