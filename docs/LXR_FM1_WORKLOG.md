# LXR → FM-1 project worklog

This file is the durable handoff point for continuing work without relying on chat history.

## Project identity and working rules

- Repository: `glitch1981-cmyk/Felucca`.
- Active branch: `lxr-v1-fm1` only. Do not create parallel branches for routine work.
- Upstream source of truth: original Sonic Potions LXR source, pinned in this project at `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.
- Port original behavior; do not replace it with a lookalike implementation.
- Preserve the six original LXR voices, built-in Crash, original DSP algorithms, and original mixer behavior.
- No WAV/sample import, SD/FAT/sample subsystem, or unrelated XOX/AMI/CLAY/Drone code in this port.
- FM-1-specific code belongs in adapters/bridges around the original implementation. Any deviation from upstream behavior must be documented and justified.
- Record meaningful implementation decisions, source references, tests, CI runs, memory results, and known limitations here and in the relevant technical documents.

## Current project snapshot — 2026-12-11

- Active repository/branch: `glitch1981-cmyk/Felucca` / `lxr-v1-fm1` only.
- Latest recorded implementation milestone before this update: `61e71eb0b33155c260f0e98aab0e89c84ccbd533` — completed the initial LIVE/EDIT control-state split, four-knob LIVE mapping, and corrected navigation boundary assertions.
- Journal synchronization commit after that milestone: `6abd194024073a16b50f3d12526df532de30a373`. The live branch head is checked when resuming; this snapshot tracks the last substantive milestone rather than trying to record its own future commit.
- Pinned original LXR source: `SonicPotions/LXR@dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.
- Current UI milestone: source-derived voice pages, parameter datatype/range adjustment, four-knob page banks, normalized navigation state, and an initial LIVE performance-control mapping exist as host-testable modules. None is yet connected to the visible FM-1 renderer or live panel event loop.
- DSP automation: source-derived dispatcher and sequencer-runtime callback binding are present in the branch; fresh CI for the latest code has not been confirmed.
- Hardware: no physical FM-1 flash/playback/control test has been performed. Do not describe the port as hardware-verified or production-ready.
- Next active task: build the LIVE display/page adapter on the existing Felucca renderer, add the compact four-control/voice status presentation and contextual button navigation, then connect normalized panel events. Keep fresh host CI and target build as gates; physical FM-1 testing remains mandatory.

### Single-journal rule and “гит” shortcut

This worklog is the single current-status and handoff journal for the project. Every meaningful milestone must update this file with what changed, what is verified, tests/CI, known limitations, and the next exact task. Do not create parallel status logs or repeat completed work because of missing chat context. Existing technical documents remain detailed references; this journal records their relevance and links them.

When the user writes **“гит”**, interpret it as a request to open this journal, check the active branch head against it, and continue from the first incomplete task. Do not restart the project or ask the user to repeat already recorded decisions.

## Existing technical records

- `docs/LXR_DSP_PORT_MAP.md` — DSP source inventory, audio bridge, mixer and hardware constraints.
- `docs/LXR_PARAMETER_MAP.md` — original parameter IDs and binding inventory.
- `docs/LXR_SEQUENCER_FM1_PORT.md` — sequencer architecture and FM-1 port status.
- `docs/LXR_PORT.md` — broader port notes.

Keep these documents synchronized when the corresponding implementation changes.

## Confirmed implementation and validation status

- The six original LXR voices and original mixer have host-side render coverage.
- The FM-1 audio bridge and ALNK0 DMA path have been prepared; the adapter converts the original stereo int16 mixer output to the FM-1 signed 32-bit, 24-bit-left-justified format.
- Sequencer modules have been ported in stages and host-tested, but runtime callback seams still need connection to actual DSP, UI and MIDI handlers.
- Timer4-seeded RNG provider is selected for the diagnostic build; host tests cover deterministic output for injected seeds.
- CI run previously recorded: [run 48619480631](https://github.com/glitch1981-cmyk/Felucca/actions/runs/48619480631). GCC and Clang host checks and target-pi32v2 build passed; six-voice mixer render test passed. Diagnostic package was produced.
- That CI result predates this worklog and must not be treated as proof that later changes pass.

## Hardware validation: not yet done

The user has not yet flashed the diagnostic image to a physical FM-1. Therefore the following remain unverified on hardware:
- actual audible playback and sound quality;
- ALNK0 sample clock/rate and DMA stability;
- real-time deadlines, underruns and long-run stability;
- physical control and MIDI integration.

Never describe the port as hardware-verified or production-ready until these tests are actually performed and recorded.

## Immediate next task: original LXR automation → FM-1 DSP

Work from the pinned upstream source, especially:
- `ParameterArray.h/.c`;
- `MidiParser.c`;
- `automationNode.c`;
- `modulationNode.c`;
- the original parameter destination/source mappings and their side effects.

Required investigation and implementation sequence:

1. Re-read the original source at the pinned revision and record exact file paths, functions, numeric conventions and relevant source line ranges.
2. Verify the complete sound-parameter ID space: `END_OF_SOUND_PARAMETERS = 228`, IDs 0–227. The existing parameter map identifies 211 ordinary pointer/type bindings and 17 IDs requiring special handling; do not assume a pointer write is equivalent to the original setter.
3. Trace the original MIDI CC and CC2 handlers, including conversions, baseline/original-value updates, modulation notifications and any parameter-specific side effects.
4. Automation destination encoding has now been verified against upstream `automationNode.c` and `MidiParser.c`: stored destinations 1–127 use CC with `data1 = destination`; 128–254 use CC2 with `data1 = destination - 128`; 0xff is `NO_AUTOMATION`; destination 0 is invalid because the ordinary parser subtracts one. This corrects the earlier port note that incorrectly added one to ordinary CC destinations. The exact target whitelist still must be taken from the original UI target list and parser switch cases.
5. Connect both automation lanes through the original semantics or a demonstrably equivalent minimal adapter. Do not create an incomplete setter table.
6. Test destination boundaries, all special IDs, CC/CC2 conversions, value range handling, baseline/restore behavior, and both lanes. Add regression tests.
7. Run host checks and target build; record exact CI run, artifact and memory figures. Keep hardware-only claims separate.

## Sequencer constraints to preserve

- Original LXR sequencer has seven tracks, eight patterns, and 128 substeps per track; 16 visible main steps each contain eight subdivisions.
- Step data includes active/volume, probability, MIDI note, and two automation destination/value pairs.
- Preserve original pattern change, track length/rotation, roll, record/erase, live note entry and MIDI sync behavior.
- Track 7 reuses the original HiHat DSP voice with longer decay and closed-hat choking behavior.
- Do not simplify this to a basic 16-step sequencer.

## Update protocol

At every meaningful milestone:
- commit source and tests to `lxr-v1-fm1`;
- update this worklog with commit SHA, changed files, upstream source references, test commands/results, CI run URL, memory measurements and remaining risks;
- update the relevant technical map;
- distinguish verified facts from assumptions and pending hardware tests.

When resuming, first inspect the current branch head and this worklog, then continue from the first incomplete task.

## 2026-12-10 automation protocol checkpoint

- Re-read the pinned upstream files directly: `DSPAudio/automationNode.c`, `DSPAudio/automationNode.h`, `DSPAudio/modulationNode.c`, `MIDI/MidiParser.c`, `MIDI/MidiMessages.h`, `MIDI/ParameterArray.c/.h`, and `Sequencer/sequencer.c/.h`.
- Verified `NO_AUTOMATION = 0xff`; sequencer step destinations are 8-bit, while the automation node itself stores a 16-bit destination.
- Verified exact CC/CC2 destination arithmetic and the baseline restore index; see `docs/LXR_SEQUENCER_FM1_PORT.md` section “Original automation destination wire protocol — verified”.
- Corrected the previously inaccurate ordinary-CC offset in the project notes.
- Added `lxr_fm1_seq_automation_encode()` to the FM-1 adapter. It reproduces upstream status/data1 encoding and rejects destination 0, `NO_AUTOMATION`, and null output.
- Added host regression checks for boundaries 1, 127, 128 and 254 plus invalid values.
- Changes committed sequentially on `lxr-v1-fm1`; see commit history. This is a message-encoding slice only, not the completed DSP automation bridge.
- Still required: source-derived supported-target whitelist, baseline-value store/restore wiring, real `midiParser_ccHandler` semantics or exact equivalent, modulation side effects, and integration of both lanes into actual DSP parameter handlers.
- Hardware validation remains pending; the user has not flashed the diagnostic firmware.

### Automation target-list trace

- Verified original UI target selection in `front/LxrAvr/Menu/Cc2Text.c`: `modTargets[]` has indices 0–204; index 0 is Off, index 1 is the global sample-rate target, and voice-specific ranges are 2–35, 36–69, 70–103, 104–136, 137–170 and 171–204.
- Verified `front/LxrAvr/Menu/menu.h` documents that the UI stores a `modTargets[]` index and sends the resolved real parameter number to the Cortex.
- Verified `frontPanelParser.c` `FRONT_SET_P1_DEST` / `FRONT_SET_P2_DEST`: real parameter IDs in 1–126 are incremented before being stored; IDs 128+ are stored unchanged. Off/ID 0 remains zero; ID 127 is not a valid entry in the target table.
- The UI-to-step conversion and sequencer-node-to-MIDI conversion are distinct stages; both are now documented in `docs/LXR_SEQUENCER_FM1_PORT.md`.


## 2026-12-10 original MIDI automation dependency audit

- Rechecked branch HEAD before continuing: `14643069288b06cafcc2b08eb25312fe572aff9c`.
- Read the target-pi32v2 job log from CI run [48624787024](https://github.com/glitch1981-cmyk/Felucca/actions/runs/48624787024).
- The original `MidiParser.c` compiles and the CC/CC2 function-section slice is extracted successfully, but the slice has 45 unresolved references spanning voice DSP setters/state, LFO/filter/transient services, mixer state, sequencer/front-panel paths, MIDI output, and `modNode_originalValueChanged()`.
- This proves the original handler cannot yet be linked as a narrow, self-contained automation service. A direct `paramArray_setParameter()` call is not equivalent: the original CC/CC2 handler includes special conversions and side effects, then notifies modulation nodes.
- Added `docs/LXR_MIDI_AUTOMATION_INTEGRATION_AUDIT.md` with the exact unresolved symbol list, source-derived restore behavior, verification boundary, and next implementation gate.
- No DSP or upstream source was changed. No incomplete callback was wired into the runtime.
- Next: derive the exact whitelist from pinned AVR `modTargets[]`, map supported entries to the original CC/CC2 switch semantics, then implement and test the narrow FM-1 bridge before live runtime wiring.
- CI still passes for compile/extraction only; no full handler link, production automation bridge, or physical FM-1 test is claimed.


## 2026-12-10 exact automation target whitelist implemented

- Parsed the active (non-commented) entries of pinned upstream `front/LxrAvr/Menu/Cc2Text.c:modTargets[]` and resolved each symbol against pinned `ParameterArray.h:ParamEnums`.
- Result: 205 active UI entries including Off; 204 unique non-Off parameter IDs.
- Applied the original front-panel conversion to produce the exact stored-destination whitelist: `2–5, 7–97, 100–160, 173–214, 221–226`.
- Updated `lxr_fm1_seq_automation_encode()` to reject any destination outside that whitelist before CC/CC2 encoding.
- Expanded `test_sequencer_automation.c` to exhaustively check all 256 possible 8-bit destination values and verify CC/CC2 encoding for every accepted value. Explicit gap/boundary assertions are included.
- Updated `lxr_fm1_sequencer_automation.h`, `docs/LXR_SEQUENCER_FM1_PORT.md`, and `docs/LXR_MIDI_AUTOMATION_INTEGRATION_AUDIT.md`.
- The original MIDI parser dependency audit reports **45** unresolved references in the isolated handler slice; this remains a separate integration blocker. The whitelist gate does not claim to implement parameter-specific DSP setters or baseline restore.
- Next: test the whitelist change in CI, then design the narrow CC/CC2 sound-parameter bridge that preserves original setter conversions and `modNode_originalValueChanged()` behavior without importing unrelated sequencer/front-panel/MIDI transport dependencies.


### CI result — automation whitelist

- Tested commit: `0e2736519b120410c61cbb77b3e2c1f5f3696664`.
- GitHub Actions run [48626313594](https://github.com/glitch1981-cmyk/Felucca/actions/runs/48626313594): GCC host checks passed; Clang host checks passed; `target-pi32v2` passed.
- The automation-node test passed under both host compilers. Clang's six-voice mixer render test also passed.
- Diagnostic artifact `lxr-fm1-diagnostic` was uploaded (764,269 bytes; archive size). This remains a diagnostic package, not proof of physical FM-1 playback.
- No hardware test has been performed.


### Source audit — CC/CC2 handler coverage

- Rechecked the pinned AVR modTargets[], STM32 ParamEnums, MidiMessages.h, MidiParser.c, ParameterArray.c, and frontPanelParser.c together.
- All 204 non-Off targets resolve to original parameter-array entries. 198 have direct CC/CC2 switch cases.
- Found six original PAR_VEL_DEST_1..6 targets (IDs 149..154) whose CC2 enum exists but whose midiParser_ccHandler() switch has no matching cases. The native front-panel path instead calls modNode_setDestination() through FRONT_CC_VELO_TARGET.
- FM-1 bridge must use that same destination-change routine/semantics, not a raw byte write, so old-target restore and original-value capture are retained.
- CI run [48628230887](https://github.com/glitch1981-cmyk/Felucca/actions/runs/48628230887), commit 0f10b2c: GCC host checks, Clang host checks, and target-pi32v2 all passed.
- Still not claimed: live automation-to-DSP bridge, physical FM-1 audio/control verification.


## 2026-12-10 supported-target automation dispatch audit

- Re-read the pinned upstream `MidiParser.c`, `ParameterArray.c`, `modulationNode.c`, and `automationNode.c` implementations directly.
- Documented the exact stored-destination to CC/CC2 parameter-index and `midiParser_originalCcValues[]` baseline mapping in `docs/LXR_MIDI_AUTOMATION_INTEGRATION_AUDIT.md`.
- Confirmed the original handler calls `modNode_originalValueChanged(paramNr)` after both CC and CC2 switch paths, including automation calls with `updateOriginalValue=0`; this updates the saved original values for all currently matching velocity and LFO modulation nodes.
- Classified the sound/DSP dependencies separately from sequencer transport, front-panel UART, MIDI/USB routing, clock/MTC and note-trigger dependencies pulled into the monolithic parser function.
- Confirmed `PAR_VEL_DEST_1..6` (stored destinations 149..154) have no CC2 handler cases. Their original front-panel route uses `modNode_setDestination()` and its target reset/restore/baseline-capture semantics. These six destinations must not be treated as functional until that dedicated protocol is implemented.
- Explicitly recorded that the current automation adapter is orchestration only: its injected callbacks are not yet connected to the original-value store or real DSP setter paths.
- No incomplete setter table or no-op dependency stubs were added. Next implementation gate: build the narrow source-derived DSP parameter dispatcher and regression-test conversions, old-target restoration, and modulation baseline notifications before live runtime wiring.


### Automation dispatch safety gate

- Updated `lxr_fm1_seq_automation_encode()` and event validation to reject stored destinations 149–154. Although these six IDs appear in the original `modTargets[]` UI list, the original CC2 handler has no matching cases; they require the dedicated `modNode_setDestination()` protocol.
- Expanded host tests to reject each of the six unsupported velocity-target selectors and to verify that a lane containing one is rejected atomically.
- Remaining: implement and connect the actual supported CC/CC2 DSP dispatch, original-value storage/restore, and modulation baseline notification. No claim of a completed DSP bridge or hardware validation.


### CC/CC2 automation bridge contract — 2026-12-11

- Added `firmware/lxr_fm1/src/lxr_fm1_automation_bridge.c` and public header.
- The bridge maps stored CC/CC2 destinations to the original LXR wire fields and parser parameter indexes; both paths use the stored destination as the original-value table slot.
- Apply saves the original-value baseline, dispatches the parameter update, then invokes modulation baseline notification. Restore replays the saved value through the same dispatch path without replacing the saved baseline.
- Unsupported targets are rejected before DSP/notification callbacks.
- Added host tests and wired them into both GCC and Clang CI.
- Remaining gate: connect the injected DSP and modulation callbacks to the actual FM-1 LXR voice/filter/envelope/LFO objects. This commit does not claim that the sound setter backend is complete or that FM-1 hardware has been tested.


## 2026-12-11 — first real DSP automation setter subset

Added a source-derived FM-1 dispatcher and bound it during original six-voice DSP initialization. Its current whitelist covers oscillator/modulator waveforms, voice levels/FM depths, snare mix, mix-osc and volume-mod flags, velocity modulation amounts, coarse/fine oscillator-frequency controls supported by the original parser, voice pan, filter type/cutoff/resonance/drive, distortion, snare noise frequency, envelope and pitch-mod controls, decimation, transient controls, LFO controls, and MIDI note overrides.

The bridge checks the DSP callback result before updating the saved CC baseline or notifying modulation. Unsupported targets fail closed. The original MIDI parser is still not linked; the dispatcher is intentionally separate from its transport/clock/UI branches.

Not complete: 198 UI automation destinations are not all implemented. The LFO enable/target selector CC2 cases are no-ops in the original parser; mute selectors remain in the sequencer layer rather than this DSP adapter. Other unsupported entries remain rejected. Runtime callbacks are exposed for the sequencer dispatch ops, but the diagnostic application still does not instantiate the sequencer runtime. Latest code has been committed to `lxr-v1-fm1`; target CI and host CI for this new commit have not yet been observed. Physical FM-1 testing remains outstanding.


## 2026-12-11 — automatic sequencer-to-DSP automation binding

The sequencer runtime now binds the real DSP automation callbacks by default when an application has not provided overrides. Host runtime tests verify callback installation, step-triggered apply, and track-reset restore using test doubles. This confirms the runtime path is wired at the callback boundary; it does not substitute for a target build of the latest commit or hardware audio test.

The DSP adapter object is included in the target DSP relocatable link, and the runtime object is included in the target sequencer relocatable link. A fresh CI run for the latest commits is still pending/unavailable.


## 2026-12-11 — FM-1 foundation and LXR UI integration audit

- User confirmed the governing approach: use all capabilities of the existing FM-1/Felucca foundation and adapt only where required, using original LXR behavior as the reference.
- Audited the actual application composition and main loop: `firmware/src/felucca.c` includes the existing panel, UI, drawing, input and layer modules; `firmware/src/main.c` initializes the existing input/panel stack and services `ui_input()`, `ui_leds()` and `ui_draw()` from the normal UI loop.
- Audited `firmware/src/panel.c`: the base already exposes 12 labeled buttons plus OCT−/OCT+, and seven encoder roles (SELECT, ALGORITHM, PRESETS, KNOB 1–4), with calibration and direction correction. LXR must consume these normalized roles rather than create another hardware scanner or assume unverified physical matrix positions.
- Audited `firmware/src/ui_input.c` and `ui_draw.c`: button gestures/layers, encoder detents, contextual OCT actions, key-grid handling, LED composition and display primitives already exist. The LXR UI should be an adapter/page model within this foundation.
- Rechecked original LXR front-panel references `front/LxrAvr/Menu/menu.h` and `front/LxrAvr/Menu/Cc2Text.c`, alongside the pinned parameter/sequencer source. Original per-voice parameter grouping and IDs are the semantic reference; FM-1 labels/layout may adapt, but parameter meaning, bounds, conversions and sequencer resolution must not be approximated.
- Added `docs/LXR_FM1_UI_INTEGRATION.md` (commit `ebea8eb2d2b1a51f4fc34f43cebf0434db60035d`) documenting the existing foundation, control responsibilities, proposed voice/mixer/sequencer/global page model, event/DSP separation, and implementation/validation sequence.
- No LXR UI code is claimed implemented yet. This milestone is a source audit and architecture checkpoint only. Next: audit original LXR page/action flow against the full FM-1 key matrix, then implement the parameter/page adapter and host tests. Target build and physical control/display validation remain outstanding.


## 2026-12-11 — original LXR front-panel and FM-1 control audit

Audited the pinned upstream files `front/LxrAvr/Menu/menuPages.h`, `menu.h`, `menu.c`, `buttonHandler.h`, `buttonHandler.c`, and `frontPanelParser.c`; checked the FM-1 foundation in `firmware/src/panel.c`, `ui_input.c`, and `ui.c`.

### Original LXR page model — verified

- Six sound engines/voices are presented as seven selectable sequencer tracks: Voice 1–6 plus Voice 7, which is the open-hi-hat view sharing the Voice 6 hi-hat DSP parameters but selecting the open decay and MIDI channel/note slot 7.
- Voice pages have up to eight subpages. The common families are oscillator, amp envelope, modulation/velocity, FM, transient, filter, LFO, and mix/track setup. The actual parameter lists differ by voice type: snare/clap, cymbal and hi-hat have their own layouts; do not force a generic identical page table across all voices.
- Global settings page has two populated subpages. Performance has shuffle, roll speed, crossfade/morph and global sample-rate controls. Step page dynamically displays step velocity, note, probability, and two automation destination/value pairs. Euclid page has length, pulse count, rotation, morph and roll speed. Pattern settings has beat and next-pattern. Recording page has automation track and quantisation. SOM generator is a separate mode/page.
- Original page metadata has eight parameter slots per page, but the original UI encoder selects/edit modes; FM-1's four main knobs require a four-control visible page/card adaptation, not truncating or dropping the other parameters.

### Original LXR button/gesture semantics — verified

- Original front panel has 16 sequencer buttons, 8 substep/select buttons, 7 voice/track buttons, COPY, START/STOP, REC, SHIFT and four mode buttons.
- Four mode buttons select VOICE, PERFORMANCE, STEP, and LOAD/SAVE. Holding SHIFT while choosing a mode selects the alternate mode: PATTERN GENERATOR, SOM GENERATOR, or MENU for the latter three; the shifted first mode value is reserved/unused in this source.
- In VOICE mode, the 16 sequencer buttons add/remove main steps at multiples of eight; holding a main-step button invokes the automation-record timer path. SHIFT+main-step selects the main-step cursor. The 8 select buttons choose one of its eight subdivisions.
- In STEP mode, main-step buttons select the step cursor; SHIFT+main-step adds/removes a main step. The 8 select buttons select subdivisions, with SHIFT changing the selected substep in the active step.
- In PERFORMANCE mode, the first eight sequencer buttons momentarily trigger rolls; SHIFT+sequencer buttons set track rotation. The 8 select buttons choose one of eight patterns. Voice buttons mute/unmute according to the mode/SHIFT combination; normal voice selection selects one of seven tracks.
- COPY enters track/pattern copy; SHIFT+COPY enters clear mode, with a distinct realtime erase path while recording and playing. START/STOP controls transport. REC toggles recording; SHIFT+REC opens the recording settings page. SHIFT held in VOICE opens the step-parameter page; in PERFORMANCE it opens pattern settings; release returns to the corresponding mode page. LED feedback is integral to selected track, step, substep, pattern, mute, roll and mode state.
- The original AVR button IDs and LCD/LED driver must not be transplanted; only these behaviors and parameter semantics are the reference.

### FM-1 foundation controls — verified

- `panel.c` exposes 12 labeled buttons: FX, SCL, ENV, LFO, EDIT, GLO, HOME, SAVE, ARP, SEQ, PLAY and REC, plus OCT−/OCT+. The panel's physical matrix mapping is calibrated and stored; use the named roles and calibration, never hard-code assumed matrix positions.
- It exposes seven encoder roles: SELECT, ALGORITHM, PRESETS, and KNOB 1–4. Encoder direction is normalized by calibration.
- The current FM-1 UI uses these roles already: ALGORITHM changes selected track, PRESETS browses sounds, KNOB 1–4 edit the four visible columns, SELECT can control tempo or page navigation depending on settings/context. HOME, ENV, LFO, FX, SCL, EDIT, GLO, SAVE, ARP and SEQ are contextual page/family or quick-layer buttons. PLAY and REC are transport/record controls. OCT−/OCT+ are context-sensitive back/value actions in menus/dialogs and octave controls otherwise.
- The keyboard/grid input reaches the UI as a 27-bit key set. Existing Felucca code already uses the same keys for note entry, a drum step/lane grid, and a 16-step piano roll with page navigation. The LXR adapter must consume normalized key edges only in its own active context and leave normal keyboard operation intact elsewhere.
- FM-1 does not expose the LXR's separate 16+8+7 physical button banks. The exact LXR gesture model therefore needs a contextual keyboard/button-layer adaptation. Do not claim a one-to-one hardware mapping or finalize the step/substep layout until the full FM-1 key map and display constraints are verified against the board support package and tested on device.
- UI input is currently a monolithic `ui_input()` path, with private normalized helpers (`panel_enc()`, `panel_btn_of()`) and the normal `ui_input()` → `ui_leds()` → `ui_draw()` loop. LXR integration should branch/dispatch inside this existing path or through an explicit normalized-event seam; it must not add another scanner, poll the matrix independently, consume encoder detents twice, or create a second display/LED driver.

### Current implementation status and next exact task

- This milestone is a source audit only. No LXR UI state machine, parameter page descriptor table, event adapter, rendering pages, or physical key mapping has been implemented.
- Next: locate and verify the exact board-support key map and input edge semantics, then design a contextual FM-1 mapping for seven tracks, voice-page navigation, 16 main steps, eight subdivisions, patterns, mute, copy/clear, record and transport. Record each unavoidable adaptation and preserve every original action. Only after the map is grounded should the UI state/event adapter and host tests be implemented.
- DSP latest-commit CI and physical FM-1 validation remain separate outstanding gates.


## 2026-12-11 — FM-1 board key map and normalized input semantics verified

Inspected the actual board-support submodule, not an assumed key layout:
- Repository: `hugelton/felucca-bsp`.
- Exact submodule commit pinned by this Felucca branch: `9670b5d34082700d0a7413eb6264abe1756c0ece`.
- Source: `boards/fm1/fm1_input.h`, especially the `FM1_KEYMAP`, `fm1_in` input state and edge-taking functions.

Verified physical/input facts:
- FM-1 input matrix is 11 columns × 6 packed rows; 41 IDs total: 14 button IDs (0–13) and 27 note-key IDs (14–40).
- Note-key IDs 0–26 in the note bitset run chromatically from F3 to G5. This is 27 keys, not 25.
- `fm1_in.notes` is the debounced held-key bitset; `fm1_input_note_edges()` consumes note press edges. Button edges are separately consumed by `fm1_input_edges()`. Encoder deltas are consumed with `fm1_enc_take()`; all are IRQ-safe.
- Matrix scanning is already serviced by TIMER5. The BSP documents asymmetric debounce: press after two closed frames (~1.1–2.2 ms), release after about nine open frames (~9 ms). The matrix has diodes and no ghosting.
- The 12 labeled panel controls plus OCT−/OCT+ are exactly the 14 button IDs; their logical labels are resolved by the calibrated `panel.btn[]` table. Encoder roles are likewise resolved by calibrated `panel.enc[]` and normalized direction.

### FM-1 adaptation direction — proposed, not yet implemented

- Use the 27-key input only in LXR's active sequencer context; preserve normal musical note input in all other contexts.
- A contextual key view can represent the original 16 main-step positions, then reuse a smaller key bank for the selected step's eight subdivisions and another context for eight patterns. This reuses the actual 27-key surface without pretending that the FM-1 has the LXR's separate 16-step and 8-select button banks. Exact visual/LED behavior still needs the display/event adapter and hardware validation.
- Use ALGORITHM as the seven-track selector while LXR is active (including the distinct Voice 7/open-hi-hat track view). Do not rely on Felucca's base `NTRK=4` selection state for LXR's seven-track sequencer.
- Use KNOB 1–4 for four visible parameter cards. Every original LXR parameter must remain reachable through voice-specific page groups; parameters beyond the four visible cards need additional pages/contexts, not deletion.
- Use SELECT for page/subpage navigation under the existing SELECT PAGE behavior; GLO+SELECT retains the tempo role. Use existing named buttons for contextual page-family jumps and transport/record actions, with the original LXR semantics retained behind those actions.
- Reuse the BSP input edge/encoder APIs and Felucca panel calibration/LED/display path. Do not read matrix registers, scan a second time, or consume the same encoder steps in both base UI and LXR adapter.

### Next exact implementation gate

Build the LXR UI adapter/state model around normalized panel/key events. Before writing event code, finish a source-grounded descriptor for all seven LXR track views and page groups, including Voice 7's open-hat-specific decay/channel/note behavior. Then add host tests for track/page selection, main-step/substep/pattern context, key-edge routing, parameter bounds and preservation of normal non-LXR key input. Only after those pass should the adapter be hooked into the existing `ui_input()` path and renderer. This remains an implementation plan, not completed UI code; no physical FM-1 control test is claimed.


## 2026-12-11 — source-derived LXR voice/page descriptor table added

Added the first LXR UI data layer, without changing the audio/DSP path or the Felucca base UI:
- `firmware/lxr_fm1/include/lxr_fm1_ui_pages.h`
- `firmware/lxr_fm1/src/lxr_fm1_ui_pages.c`
- `firmware/lxr_fm1/tests/test_ui_pages.c`
- `firmware/lxr_fm1/test_ui_pages.sh`
- Updated `.github/workflows/lxr-fm1-host-checks.yml` to run the descriptor test under GCC and Clang.

The descriptor table is derived from the pinned original `front/LxrAvr/Menu/menuPages.h` and uses the original parameter enum from `front/LxrAvr/Parameters.h`. It preserves all eight parameter slots per voice page so the FM-1 can expose the original first and second four-control banks without dropping fields.

Covered profiles:
- Drum voices 1–3: oscillator, amp EG, modulation/velocity, FM, transient, filter, LFO and mix.
- Snare/clap: its unique noise/mix/wave oscillator page, repeat envelope, intentionally empty FM page, transient, filter, LFO and mix.
- Cymbal: cymbal oscillator/envelope, velocity page, two-oscillator FM page, transient, filter, LFO and mix.
- Closed and open hi-hat: shared engine parameters but distinct closed/open decay; the open-hat view uses MIDI channel/note slot 7 as in the original page table.
- Global's two populated pages, performance, step, Euclid, pattern settings, recording and SOM pages.

Validation performed during authoring:
- Verified every literal parameter enum symbol and each generated Drum 1–3 parameter symbol against the pinned original `Parameters.h`; no missing enum names.
- An isolated host compiler smoke test passed for the token-pasting macros used to generate the repeated voice-specific parameter IDs.
- Added a full C host test for page availability, invalid indices, intentional blank slots, the separate closed/open hat fields, and representative global/sequencer page fields.
- The new CI step is present, but the GitHub API currently shows no check run/status for the new workflow commit. Therefore the full descriptor C test is **not yet reported as passing**. Do not infer success from the workflow edit.
- This descriptor module is not yet wired into the live `ui_input()` / `ui_draw()` path and is not part of the diagnostic target firmware build. No hardware UI test is claimed.

Next: implement and host-test the LXR UI state/event adapter using these descriptors: seven-track selection, voice page and four-parameter bank navigation, global/step/performance contexts, 16 main-step and eight-substep key contexts, eight patterns, and passthrough of normal keyboard notes outside LXR sequencer context. Then connect it through the existing FM-1 normalized input and render path without a second scanner or duplicate encoder consumption.


## 2026-12-11 — DSP automation coverage and upstream UI licence audit

### Exact automation target coverage

Recompared the FM-1 DSP automation dispatcher with the pinned original:
- `front/LxrAvr/Menu/Cc2Text.c` active `modTargets[]` list;
- `mainboard/LxrStm32/src/MIDI/MidiParser.c` CC/CC2 handlers;
- `mainboard/LxrStm32/src/MIDI/frontPanelParser.c` dedicated front-panel target handlers;
- FM-1 `lxr_fm1_dsp_automation.c` and its compatibility `config.h`.

Verified:
- Original UI target table has 204 unique active non-Off targets.
- The FM-1 DSP dispatcher implements 198 of those through the source-derived CC/CC2 setter paths.
- The only six intentionally unsupported automation CC/CC2 destinations are `PAR_VEL_DEST_1..6`. The original CC2 parser has no matching cases for these; they are not ordinary DSP parameter writes. The original front-panel protocol uses `FRONT_CC_VELO_TARGET` and `modNode_setDestination(&velocityModulators[...], value)` instead.
- Added `firmware/lxr_fm1/test_automation_target_coverage.py` and a GCC/Clang host-workflow step to guard the 204/198/six-special boundary. The test parses the pinned original target list, verifies the exact six exceptions, and verifies the original dedicated Cortex handler exists.
- The coverage result was checked directly against the fetched source: 204 targets, 198 supported, six special. The Python CI test itself has not yet run because the new commits currently have no GitHub check runs/status.

### Original conversion settings rechecked

The pinned upstream `config.h` confirms `UNIT_GAIN_DRIVE=0`, `USE_FILTER_DRIVE=0`, `AMP_EG_SYNC=0`, and `PITCH_AMOUNT_FACTOR=32`. These settings match the FM-1 compatibility config and the corresponding dispatcher paths: filter drive uses `SVF_setDrive`, voice distortion uses `setDistortionShape`, amp EG setters use the original sync setting, and pitch modulation uses the squared 0–127 value times factor 32. The original `calcPitchModAmount()` formula was checked and matches the dispatcher.

### Upstream licence preservation

The new UI page descriptor table is derived from the upstream LXR page map. Corrected its headers so it is not incorrectly labelled GPL-only, added the complete original terms as `LICENSES/LXR.txt`, and documented in `LICENSING.md` that LXR-derived material retains the original non-commercial LXR licence. This does not change DSP behavior.

### Current validation boundary

- New UI page descriptor test and automation coverage audit are wired into the host CI workflow.
- No current check run exists for the commits added through the GitHub connection; do not report these tests as passed.
- The new page descriptor module is not yet part of the live app or diagnostic target build.
- Physical FM-1 testing remains outstanding.

### Next sound-first task

Keep the sound/control backend ahead of full UI rendering. Implement and test the dedicated original velocity-modulation target setter path for the six `PAR_VEL_DEST` UI controls, preserving `modNode_setDestination()` reset/restore/original-value behavior. Also keep LFO target selection on its original dedicated `FRONT_CC_LFO_TARGET`/modNode path rather than treating `PAR_VOICE_LFO` or `PAR_TARGET_LFO` as ordinary CC2 setters. After those special paths are source-verified and host-tested, return to the full UI event adapter. Latest DSP target build and physical audio validation are still required before declaring sound complete.


## 2026-12-11 — original LXR modulation-target mapping and direct DSP target setters

Added the source-derived original target map and direct target-setting API needed by the LXR voice modulation pages:

- `firmware/lxr_fm1/include/lxr_fm1_ui_mod_targets.h`
- `firmware/lxr_fm1/src/lxr_fm1_ui_mod_targets.c`
- `firmware/lxr_fm1/tests/test_ui_mod_targets.c`
- `firmware/lxr_fm1/test_ui_mod_targets.sh`
- Added the GCC/Clang host-workflow step for the target-map test.
- Extended `lxr_fm1_dsp_automation.c/.h` with:
  - `lxr_fm1_dsp_set_modulation_destination(node, parameter_id)`;
  - `lxr_fm1_dsp_set_velocity_target(modulator_0_to_5, parameter_id)`;
  - `lxr_fm1_dsp_set_lfo_target(lfo_voice_0_to_5, parameter_id)`.
- Added `test_dsp_target_select.c` and `test_dsp_target_select.sh`, plus a GCC/Clang host-workflow step.

The target table and gap mapping are ported from the pinned `front/LxrAvr/Menu/Cc2Text.c`:
- 205 entries, including Off at index 0 and the global sample-rate target at index 1;
- 204 unique non-Off parameter identifiers;
- six voice ranges: 2–35, 36–69, 70–103, 104–136, 137–170 and 171–204;
- exact 43-byte `modTargetGapMap` and the original six voice offsets.

Direct source comparison confirmed all 205 `(parameter ID, TEXT label key)` pairs and all 43 gap-map bytes match the pinned upstream table exactly. The voice/gap conversion algorithm was checked against every target in all six voice ranges; all round trips returned the original target index.

The new direct DSP setter is intentionally separate from `apply_lxr_parameter()`: it bounds-checks the node and original parameter-array range, accepts parameter 0 as Off, then calls the original `modNode_setDestination()` so its reset/restore/original-value capture behavior is retained. The velocity and LFO wrappers resolve the correct original modulation node. The six `PAR_VEL_DEST` automation destinations remain rejected by the CC/CC2 automation dispatcher; this new path is for direct UI selection only.

Validation boundary:
- Added host tests for target-list contents, voice ranges, all gap-map round trips, node routing, Off, invalid indices and destination bounds.
- Static source comparison confirms the ported arrays are exact. The new C host tests are in the workflow but have not yet been observed running; current GitHub check-runs are still absent for the API-created commits.
- The direct setter is not yet called by a live FM-1 UI; it is an implemented/testable backend seam.
- No new target firmware build or physical FM-1 test is claimed.

Next: add a small UI parameter-dispatch adapter that resolves the original target-list index to its real parameter ID and routes `PAR_VEL_DEST_1..6`, `PAR_VOICE_LFO_1..6`, and `PAR_TARGET_LFO_1..6` through these dedicated helpers. Preserve the original LFO voice/gap selection behavior; standard sound parameters continue through the source-derived DSP setter. Then host-test the complete direct-parameter route before integrating screen/input events.


## 2026-12-11 — LXR direct UI parameter dispatch backend added

Added a backend adapter that mirrors the original LXR front-panel parameter path without importing the AVR menu or UART implementation:

- `firmware/lxr_fm1/include/lxr_fm1_ui_parameter_dispatch.h`
- `firmware/lxr_fm1/src/lxr_fm1_ui_parameter_dispatch.c`
- `firmware/lxr_fm1/tests/test_ui_parameter_dispatch.c`
- `firmware/lxr_fm1/test_ui_parameter_dispatch.sh`
- Added the GCC/Clang workflow test step.

The adapter handles the three original special selector families before falling through to the DSP setter:
- `PAR_VEL_DEST_1..6`: clamp the selected `modTargets[]` index to that velocity modulator's own voice range, preserving the original encoder-direction rule for Off, translate the index to the real parameter ID, and call the dedicated velocity-modulator setter.
- `PAR_VOICE_LFO1..6`: clamp the selected target voice to 1–6, use the saved logical gap index to select the equivalent target on the new voice, then call the dedicated LFO setter.
- `PAR_TARGET_LFO1..6`: clamp the target-list index to the currently selected voice's range, translate to the real parameter ID, update the logical gap, and call the dedicated LFO setter.
- All other sound parameters go through `lxr_fm1_dsp_apply_sound_parameter()`, which applies the source-derived setter and then calls `modNode_originalValueChanged()` to preserve modulation baseline updates.

The adapter now reads the current actual destinations from the DSP during context initialization and maps them back to the original `modTargets[]` indices. It stores the per-LFO voice, target index and logical gap in the FM-1 UI context.

A subtle original behavior was preserved: when changing an LFO's target voice to one that lacks the current logical target category, the destination becomes Off, but the previous gap index is retained. Switching back to a voice that supports that category restores the matching target. A host regression test covers this round trip.

The front-panel and DSP parameter enums were parsed and compared at the pinned revision: key IDs such as `PAR_VEL_DEST_1..6`, `PAR_VOICE_LFO1..6`, `PAR_TARGET_LFO1..6`, `PAR_MIDI_NOTE1..7`, and `END_OF_SOUND_PARAMETERS` match numerically between the AVR `Parameters.h` and Cortex `ParameterArray.h`. This confirms that the target-list parameter IDs can be passed unchanged to the original Cortex modulation nodes.

Validation boundary:
- Source behavior was checked against original `front/LxrAvr/Menu/menu.c`, `Cc2Text.c`, and Cortex `frontPanelParser.c`.
- Host tests now cover target range boundaries, encoder direction, Off, LFO voice switching, gap retention/restoration, target-list translation, and standard sound-parameter dispatch.
- The test is added to CI, but the new commits still have no observed GitHub check run. Do not mark the host test as passed yet.
- The adapter is not yet called from the live FM-1 input loop. The UI page descriptors and parameter-dispatch backend are data/logic modules, not a completed screen or controls integration.
- No new target firmware build or physical FM-1 test is claimed.

Next: bind the four FM-1 main knobs to the active page's four descriptor slots (bank 0/1 for all eight original slots), route encoder deltas through this parameter-dispatch adapter, and add host tests for knob-to-parameter selection and 0–127 value bounds. Then integrate the normalized panel/key events into the existing `ui_input()` path. Keep the original DSP build and physical audio validation gates separate.


## 2026-12-11 — original LXR parameter datatypes, ranges and knob adjustment

Added the source-derived parameter type table and exact encoder adjustment logic:

- firmware/lxr_fm1/include/lxr_fm1_ui_parameter_types.h
- firmware/lxr_fm1/src/lxr_fm1_ui_parameter_types.c
- firmware/lxr_fm1/tests/test_ui_parameter_types.c
- firmware/lxr_fm1/test_ui_parameter_types.sh
- firmware/lxr_fm1/test_parameter_types_source.py
- Added the corresponding GCC/Clang host test and upstream source-audit workflow steps.

Ported all 273 entries from original parameter_dtypes[NUM_PARAMS], preserving the encoded datatype and menu ID for each parameter. The source table was compared entry-by-entry with the pinned menu.c: all 273 type/menu codes match. All 14 menu option counts also match MenuText.h. WAV/sample menu extensions are intentionally excluded; the FM-1 LXR port has no sample playback.

The adjustment routine follows the original menu's raw uint8 increment and per-type behavior:
- 0–127, 0–255, 1–16, 0–15 and binary values;
- menu selections with their original menu-specific option counts;
- voice-specific LFO/velocity target ranges;
- 1–6 LFO voice selection;
- 0–204 automation target selection;
- original PM63/PM100/note-name raw-value behavior.

One safety correction is deliberate: MenuText stores a count, but the AVR menu parser can allow the count itself as a selection index, while the renderer reads array[index + 1]. FM-1 clamps to count - 1 to avoid reading one item beyond the final menu label. This is documented in the source and covered by tests.

Added lxr_fm1_ui_adjust_and_apply_parameter(): it derives the correct voice range for target selectors, applies the original datatype adjustment, then routes the resulting value through the direct DSP parameter setter. This is the intended four-knob edit path; the lower-level apply function remains available when a caller already has an adjusted value.

### Original-value table boundary fix

A source enum comparison found that PAR_MIDI_NOTE7 is parameter ID 227 and END_OF_SOUND_PARAMETERS is 228. The previous FM-1 original-CC value table had only 227 slots (0–226), which would omit the open-hat note override baseline. Fixed:
- LXR_FM1_AUTOMATION_VALUE_COUNT is now 228;
- midiParser_originalCcValues uses that shared count;
- dsp_init.c has a compile-time assertion that the value table matches END_OF_SOUND_PARAMETERS;
- direct UI sound edits update the original raw CC value and then call modNode_originalValueChanged().

The automation step-target whitelist still intentionally excludes parameter 227 if it is not in the original modTargets[] list; expanding storage does not make a previously unsupported automation destination valid.

Validation boundary:
- Static source comparison confirms all 273 parameter type codes and all menu counts.
- Host tests cover representative value types, wrap/clamp behavior, special selector ranges, LFO gap switching, and direct DSP routing.
- New tests are wired into CI, but the GitHub connection has not produced check runs for these API-created commits. No new test pass is claimed.
- The direct parameter path is not yet wired to the physical FM-1 encoders; no target build or hardware test is claimed.

Next: bind the four main encoder roles to page slots 0–3 or 4–7, using the page's active bank (contextual OCT−/OCT+), and route encoder deltas through lxr_fm1_ui_adjust_and_apply_parameter(). Add tests for all four knob slots, both banks and empty slots. Then connect normalized FM-1 panel events to this tested adapter.


## 2026-12-11 — four FM-1 knob roles mapped to LXR page banks

Added `lxr_fm1_ui_page_knob_parameter(page, bank, knob)` to the source-derived page descriptor module.

- Four main knob roles map to slots 0–3 in bank 0 or slots 4–7 in bank 1.
- Invalid page/bank/knob combinations and intentionally empty slots return PAR_NONE.
- The mapping does not assume physical matrix IDs or encoder positions; it consumes the existing FM-1 normalized KNOB_1..KNOB_4 roles.
- Extended `test_ui_pages.c` to cover both banks, empty slots, invalid indexes, a voice parameter page and the sequencer automation page.
- Fixed a missing `assert.h` include in that host test, which otherwise would fail a strict C build.

This is the tested page-slot mapping only. The active bank state, OCT−/OCT+ event handling and connection to the existing FM-1 input event loop are not implemented yet.

Next: inspect the current normalized panel event interface and add an LXR UI state/event adapter that selects the active page, track and bank, routes KNOB_1..KNOB_4 deltas through `lxr_fm1_ui_adjust_and_apply_parameter()`, and maps OCT−/OCT+ contextually without creating a second panel scanner or input loop. Add host tests for event-to-bank/page selection before touching the main app loop.


## 2026-12-11 — original LXR navigation audit and normalized FM-1 UI state

Audited the pinned original front-panel behavior in:
- front/LxrAvr/buttonHandler.c
- front/LxrAvr/Menu/menu.c
- front/LxrAvr/Menu/menuPages.h
- front/LxrAvr/frontPanelParser.c

Confirmed the original organization: seven voice/track selections, eight voice subpages, separate performance/step/global/Euclid/pattern/recording/SOM/load-save modes, and contextual button/shift behavior. The original panel has dedicated voice/part/select button groups and one encoder with select/edit behavior; these hardware events cannot be copied literally to FM-1.

Rechecked the FM-1 foundation:
- panel.c supplies normalized SELECT, ALGORITHM, PRESETS and KNOB_1..KNOB_4 encoder roles, plus the 12 labeled buttons and OCT−/OCT+.
- ui_input.c is the existing gesture/event loop; panel_enc() consumes normalized detents and panel_btn_of() maps button matrix IDs to semantic roles.
- The LXR integration must consume these existing roles and the existing UI loop. No second scanner, matrix reader or independent hardware event loop is to be added.

Added a host-testable normalized LXR UI state adapter:
- firmware/lxr_fm1/include/lxr_fm1_ui_state.h
- firmware/lxr_fm1/src/lxr_fm1_ui_state.c
- firmware/lxr_fm1/tests/test_ui_state.c
- firmware/lxr_fm1/test_ui_state.sh
- Added the GCC/Clang workflow step.

The state adapter currently implements:
- ALGORITHM detents select original track/voice 0–6, saturating at either end and preserving the full detent delta.
- SELECT detents select original voice subpage 0–7, also saturating and preserving the full detent delta.
- OCT− selects parameter bank 0 (slots 0–3); OCT+ selects bank 1 (slots 4–7).
- KNOB_1..KNOB_4 resolve the active page slot, read the current base value or special modulation target state, and route edits through the original datatype/range adjustment plus the direct DSP setter.
- Empty slots and unsupported non-DSP parameters fail closed.

The adapter is not yet connected to ui_input.c or ui_draw.c. It is a tested state/parameter-routing seam only; button shortcuts, display pages, LED feedback, global/sequencer parameter services, target build integration and hardware tests remain pending. The FM-1 button labels do not correspond one-to-one with original LXR voice/part/shift buttons; the final mapping will use the existing XOX/Felucca labels contextually rather than transplanting the AVR button matrix.

Next: audit the base renderer's page/card contract and existing button-family behavior, then connect the LXR state to the existing page/draw/input system without creating a parallel UI. Preserve the eight original LXR voice pages and their two four-knob banks. After that, map the 12 buttons contextually (HOME/ENV/MOD/FILTER/LFO/GLOBAL/SEQ/PLAY/REC/etc.) and test button actions.


## 2026-12-11 — existing renderer/input integration contract audited

Inspected the existing base page/render/input contract before adding LXR display code:

- firmware/src/params.c owns the page_t table and page_desc(). A page describes four parameter cards, each resolved to a param_desc_t plus an int16_t value pointer.
- firmware/src/ui_draw.c draws those four cards through page_desc() and param_format(); the existing renderer already supports names, units, numeric formatting and enum-name lists.
- firmware/src/ui_input.c uses page_tap()/open_family() for button-to-page-family navigation, page_turn() for SELECT navigation, and page_desc()/param_turn() for the four knob edit path.
- firmware/src/ui.c owns page-family navigation and UI state. Its existing ui.bank is already used by sequencer/grid behavior; do not repurpose it for LXR parameter banks.
- firmware/src/panel.c remains the only physical scanner and provides normalized encoder/button roles.

Integration decision: do not build a second LXR renderer or panel loop. Add an LXR page scope/descriptor adapter to the existing page_t/page_desc contract, supply four active LXR parameter descriptors based on the LXR bank state, and special-case only the LXR parameter edit path so it calls the source-derived LXR adjustment/DSP setter. Reuse ui_draw's existing four-card renderer and the base button/page-family navigation.

Remaining work before UI integration:
1. Derive the LXR card labels, units and enum display strings from the pinned original front-panel text tables; use the 273-entry datatype table for raw ranges.
2. Add the LXR page scope and page-family entries without changing non-LXR pages.
3. Add an LXR shadow value cache compatible with the base renderer's int16_t value pointers, synchronized with the original uint8_t parameter baseline table.
4. Route the existing ALGORITHM, SELECT, OCT−/OCT+ and KNOB_1..4 normalized events to the LXR state adapter only in LXR mode.
5. Add host tests for page descriptor resolution, displayed value formatting, knob commits and page-family/button navigation.
6. Only then integrate the new modules into felucca.c/ui_input.c/ui_draw.c and run a fresh target build/CI. Physical FM-1 display/control/audio tests remain pending.

No renderer or app-loop code was changed in this audit. The LXR state adapter remains host-tested logic only; no live UI integration is claimed.

## 2026-12-11 — initial LIVE performance-control mapping

Added a distinct LXR UI mode state:
- LIVE is the default state after initialization; EDIT retains the original eight voice pages and two four-knob parameter banks.
- ALGORITHM voice/track selection remains active in both modes.
- SELECT page navigation and OCT−/OCT+ bank selection are accepted only in EDIT, so accidental page/bank changes cannot disrupt LIVE performance.

The first LIVE four-knob set is source-derived from the original LXR parameter model:
1. Voice level: PAR_VOL1..PAR_VOL6.
2. Decay: the selected track's original decay parameter. Track 7 (open hi-hat) uses PAR_VELOD6_OPEN; track 6 uses PAR_VELOD6_CLOSED.
3. Filter cutoff: PAR_FILTER_FREQ_1..PAR_FILTER_FREQ_6.
4. Filter resonance: PAR_RESO_1..PAR_RESO_6.

Track 7 shares the original voice-6 level, filter cutoff and resonance DSP parameters, while retaining its separate open-hat decay value. This follows the upstream front/LxrAvr/Parameters.h enum and front/LxrAvr/Menu/menuPages.h track/page structure; it does not introduce a new sound engine or remap DSP algorithms. Edits still pass through the existing source-derived parameter range adjustment and DSP setter path.

Changed:
- firmware/lxr_fm1/include/lxr_fm1_ui_state.h
- firmware/lxr_fm1/src/lxr_fm1_ui_state.c
- firmware/lxr_fm1/tests/test_ui_state.c

Host test coverage now checks all four LIVE knob destinations, open-hat decay selection, mode switching, EDIT-only page/bank navigation, and continued access to the existing detailed voice pages.

Validation boundary:
- Source-level implementation and test assertions are committed.
- The repository's test_ui_state.sh is wired into GCC/Clang CI, but no Actions run for the newest commit has yet been returned; do not claim the test has passed.
- This is a state/parameter-routing milestone, not a visible LIVE screen or hardware integration. The current renderer, button handling and panel event loop are unchanged.
- No fresh target-pi32v2 build or physical FM-1 test is claimed.

Next exact task: add a LIVE page descriptor/presentation adapter that uses the existing Felucca four-card renderer, supplies readable LXR labels/values and selected voice status, and then route the existing normalized panel events and contextual FM-1 buttons into LIVE/EDIT without adding a second input or render loop.

Test-maintenance note: the EDIT navigation test was corrected after review so it asserts the actual page boundary state without expecting a second state change from an already-selected first page. The test remains unexecuted in this environment; the latest branch commit has no associated GitHub Actions run available through the connected repository API.


## 2026-12-11 — original per-voice page structure rechecked against LIVE mapping

Re-read the pinned upstream files directly:
- `front/LxrAvr/Parameters.h`
- `front/LxrAvr/Menu/menu.h`
- `front/LxrAvr/Menu/menuPages.h`

Confirmed before visible UI integration:
- The seven original selectable tracks are not seven independent DSP engines: track 7 is the open-hi-hat articulation of voice 6. It shares voice-6 oscillator/FM/filter/mix DSP parameters and has its own open-decay and MIDI channel/note slot.
- Voice pages are genuinely voice-specific. The first three drum voices have oscillator, amp EG, modulation, FM, transient, filter, LFO and mix pages; snare/clap, cymbal and hi-hat pages have different parameter layouts and different FM/transient controls. Empty slots in the original page table are meaningful and must remain empty.
- The two banks on FM-1 are a hardware adaptation of the original eight-slot page: bank 0 exposes original slots 0–3; bank 1 exposes slots 4–7. This must preserve original slot order and per-voice labels/types.
- The current four-control LIVE set (level, decay, filter cutoff, resonance) is an FM-1 performance convenience, not a claim that the original LXR had this exact LIVE page. It uses original LXR parameter IDs and original DSP setters. EDIT remains the faithful route to the original voice-specific page structure.
- Track 7 correctly shares voice-6 level/cutoff/resonance but selects `PAR_VELOD6_OPEN`; track 6 selects `PAR_VELOD6_CLOSED`.

Implementation consequence:
- Do not flatten the six original voice engines into one generic page template.
- Do not replace the original EDIT pages with the four LIVE controls.
- The next display adapter must resolve original page labels and parameter IDs per selected track, including the different snare/cymbal/hi-hat page layouts and empty slots. Keep the existing four-card renderer and two-bank presentation.

Validation boundary:
- This is a source audit against the pinned upstream revision, not a new build or hardware test.
- The latest branch head checked before this journal update was `6e12f5681d4851c0c3b6d063ddcfaf93ea5096e1`. No Actions run is associated with that exact head in the repository API; the most recent visible successful host workflow is older and does not validate the LIVE adapter.
- No claim is made yet that the LIVE/EDIT adapter is connected to the screen or panel.


## 2026-12-11 — original LXR card-label metadata added

Added source-derived display metadata to the existing voice-page descriptor module:

- `lxr_fm1_ui_track_name()` provides distinct labels for Voice 1–3, Snare, Cymbal, Closed HH and Open HH.
- `lxr_fm1_ui_page_parameter_label()` resolves each visible parameter label by track, original page and original slot. It preserves the original differences: Snare OSC noise/mix/waveform slots, repeat controls on Snare/Cymbal amp envelopes, the blank Snare FM page, the different Cymbal/HH FM oscillator layout, and empty slots.
- `lxr_fm1_ui_live_parameter_label()` provides the four LIVE card labels: Level, Decay, Filter and Resonance.
- Extended `test_ui_pages.c` to cover voice names, LIVE labels, representative original slot labels, voice-specific differences and empty/invalid slots. The existing GCC/Clang workflow already runs `test_ui_pages.sh`, so no parallel test workflow was added.

Upstream source checked at the pinned revision:
- `front/LxrAvr/Menu/menuPages.h` — exact per-track/per-page eight-slot label and parameter order.
- `front/LxrAvr/Menu/menu.h` — TEXT_* label identifiers.
- `front/LxrAvr/Menu/MenuText.h` — original short/long text names and menu option strings.

Important boundary:
- This is the metadata layer needed by the FM-1 card renderer. It does not yet draw the LIVE/EDIT screen or connect panel events.
- The generic Felucca renderer still describes Felucca-native parameter IDs and values; LXR parameters require a dedicated adapter/cache and original-format value rendering. Do not pass LXR parameter IDs into the native `track_desc()` table.
- No host test pass is claimed until the current workflow run is observed. No full target image or physical FM-1 test is claimed.

Next exact task: add the LXR display-value adapter (raw DSP values plus special selector values, original enum/menu names and parameter ranges) and a small host test for card formatting. Then integrate the adapter into the existing `ui_draw.c` card path and normalized `ui_input.c` event loop behind `FELUCCA_LXR`, without altering non-LXR behavior.


## 2026-12-11 — original LXR value-display semantics audited

Re-read the pinned upstream implementation at `SonicPotions/LXR@dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`, specifically `front/LxrAvr/Menu/menu.c`, `MenuText.h`, `menu.h`, and `Parameters.h`.

Confirmed the original generic edit-screen value rules:
- `DTYPE_MENU`: menu ID is the upper nibble of the datatype byte; the low nibble selects the datatype. The menu item is rendered as a three-character label.
- `DTYPE_MIX_FM`: value 1 displays `mix`; all other values display `fm`.
- `DTYPE_ON_OFF`: value 1 displays `on`; all other values display `off`.
- `DTYPE_PM63`: display the signed value `value - 63`, in the original three-character signed format.
- `DTYPE_NOTE_NAME`: MIDI note values use the original chromatic spelling and octave calculation; values 0 on the seven track MIDI-note parameters display `any`. Step-note value 0 is not the same special case.
- `DTYPE_0b1`: the automation-track selector is displayed one-based (`value + 1`).
- `DTYPE_0B127`, `DTYPE_0B255`, `DTYPE_1B16`, `DTYPE_0B15`, and `DTYPE_VOICE_LFO` display the raw stored value in the original menu's unsigned three-character format.
- LFO/velocity destination selectors are indices into `modTargets[]`, not parameter IDs. The original short display uses the selected voice number plus the two-character parameter short-name suffix; edit mode instead resolves the target's full category/name. Automation destination selectors also use `modTargets[]` and display Off for the Off entry.

Verified original menu option arrays and zero-based stored-value indexing:
- Filter: `LP HP BP UBP Nch Pek LP2 off` (menu ID 1).
- Oscillator waveform: `Sin Tri Saw Rec Noi Cym` (ID 2); values above the six built-in waveforms are rendered dynamically as `sN` for sample slots, so the adapter must preserve that fallback rather than indexing past the table.
- Audio output: `St1 St2 L1 R1 L2 R2` (ID 3).
- Roll rates: `One 1/1 1/2 1/3 1/4 1/6 1/8 12 16 24 32 48 64 128` (ID 4).
- Sync rates: `off 4/1 2/1 1/1 1/2 1/3 1/4 1/6 1/8 12 16 32` (ID 5).
- LFO waveforms: `sin tri sup sdn sqr rnd xup xdn` (ID 6).
- Retrigger: `off v1 v2 v3 v4 v5 v6` (ID 7).
- Next pattern: `p1 p2 p3 p4 p5 p6 p7 p8 r2 r3 r4 r5 r6 r7 r8` (ID 8).
- Sequencer quantisation: `off 8 16 32 64` (ID 9).
- Transient type: `Snp Ofs Clk Ck2 Tik Kik Rim Drp Hat Clp Kk2 Snr Tom Sp2` (ID 10).
- MIDI mode: `trg nte` (ID 11).
- MIDI routing: `off U2M M2M A2M M2U M2A` (ID 12).
- MIDI filter: `off N R RN C CN CR CRN P PN PR PRN PC PCN PCR all` (ID 13).
- PPQ: `1 4 8 16 32` (ID 14).

The original AVR renderer reads these arrays from PROGMEM and does not consistently bounds-check corrupt/out-of-range stored values. The FM-1 adapter should retain the valid source mapping but fail safely with a neutral placeholder for invalid menu indices; it must not reproduce AVR out-of-bounds reads. Dynamic waveform sample labels depend on the original sample count and must be treated as a separate runtime input, not guessed from a fixed table.

Validation boundary:
- This is a source audit only. No formatter source or test was added in this checkpoint.
- Branch HEAD checked: `1442cb027c5cb578bf68401fb165b6007fe5a2c8`.
- GitHub Actions returned no workflow run for that exact HEAD (`event=push`); no fresh host-test, target-build, or hardware-test pass is claimed.

Next exact task: implement the pure three-character value formatter from these verified rules, with an explicit dynamic sample-count input and source-derived compact target-name handling; add host tests for every datatype/menu family and invalid values. Then connect the adapter to the existing renderer.


## 2026-12-11 — original compact value formatter added

Added a pure FM-1 adapter for the original LXR three-character value field:

- `firmware/lxr_fm1/include/lxr_fm1_ui_value_format.h`
- `firmware/lxr_fm1/src/lxr_fm1_ui_value_format.c`
- `firmware/lxr_fm1/tests/test_ui_value_format.c`
- `firmware/lxr_fm1/test_ui_value_format.sh`

The formatter uses the existing 273-entry source-derived datatype table and original 205-entry modulation-target table. It handles:
- all 14 original menu groups and their exact short labels;
- waveform sample-slot labels (`sN`) beyond the six built-in waveform names;
- MIX/FM and ON/OFF values;
- signed PM63 values using the original AVR `int8_t(value - 63)` behavior;
- MIDI note spelling/octave and the special `any` value for voice MIDI-note parameters only;
- one-based automation-track display;
- LFO/velocity modulation target short names, plus the original voice digit prefix for automation destinations;
- safe `---` output for invalid menu/target indices rather than out-of-range AVR PROGMEM reads.

The menu labels and conversion rules were checked against the pinned upstream `front/LxrAvr/Menu/menu.c`, `front/LxrAvr/Menu/MenuText.h`, `front/LxrAvr/Menu/menu.h`, and `front/LxrAvr/Menu/Cc2Text.c`. The test covers all menu groups, note and signed-value edge cases, Off/global/voice target labels, dynamic sample labels, and invalid IDs/indices.

CI update:
- Added `test_ui_value_format.sh` to the existing GCC/Clang host-check workflow.
- The workflow file now includes a dedicated “Verify original LXR compact value formatting” step.
- The latest code/workflow commits have been pushed to the existing `lxr-v1-fm1` branch; no additional branch was created.

Validation boundary:
- The new host test is wired into CI but has not yet been observed passing for this commit. Do not claim it passed until a fresh Actions run completes.
- This formatter supplies the original compact value text only. It is not yet connected to the visible Felucca renderer or panel input path; edit-mode full category/long-name presentation is also not yet implemented.
- No full target firmware build or physical FM-1 test is claimed.

Next exact task: obtain and inspect the fresh GCC/Clang CI result, fix any test/compiler failures, then build the LXR page descriptor/cache adapter for the existing Felucca renderer and route the existing normalized input events through the existing UI loop. No parallel renderer/scanner.


## 2026-12-11 — LIVE/EDIT four-card presentation adapter added

Extended the existing LXR UI state module with a renderer-facing card contract, without adding any Felucca UI loop or second renderer:

- `lxr_fm1_ui_state_page_name()` resolves LIVE or the selected original voice-page title.
- `lxr_fm1_ui_state_card()` resolves one of the four FM-1 knob cards to its original LXR parameter ID, source-derived label, raw current value and compact original three-character formatted value.
- The adapter respects LIVE vs EDIT, selected track, the two 4-slot banks, per-voice page layouts and empty slots. Special modulation target values are read from the UI parameter context rather than incorrectly treated as DSP sound bytes.
- Added tests for LIVE card values, Open HH's separate decay parameter, EDIT page titles, original OSC labels, empty slots and a modulation-target value rendered from the original target index.
- Updated `test_ui_state.sh` to compile the value formatter into the same host test, so the existing GCC/Clang workflow covers this adapter through its existing UI-state step.

Changed:
- `firmware/lxr_fm1/include/lxr_fm1_ui_state.h`
- `firmware/lxr_fm1/src/lxr_fm1_ui_state.c`
- `firmware/lxr_fm1/tests/test_ui_state.c`
- `firmware/lxr_fm1/test_ui_state.sh`

Validation boundary:
- The adapter and assertions are committed; no fresh Actions run is available for the latest commits yet, so no test pass is claimed.
- This is a data/presentation adapter only. It is not yet wired into `ui_draw.c`, `ui_input.c`, `felucca.c` or the target build's UI source list.
- No visible FM-1 screen, full target firmware build, or physical-device test is claimed.

Next exact task: integrate this card adapter into the existing four-card draw path under `FELUCCA_LXR`, with an LXR-specific header/page title while preserving the standard Felucca UI when the option is off. Then intercept normalized ALGORITHM/SELECT/KNOB/OCT± events once in the existing input loop, and only after that add contextual button mappings.


## 2026-12-11 — base renderer/input integration seam audited

Inspected the current Felucca amalgamated application and the LXR audio/UI initialization order before touching the live screen or panel loop:

- `firmware/src/felucca.c` includes `panel.c`, `ui.c`, `ui_draw.c` and `ui_input.c` into one application translation unit. The LXR UI adapters can be included conditionally under `FELUCCA_LXR`; no second application loop or scanner is needed.
- `panel.c` is the only normalized physical input layer. `panel_enc(EN_ALGO)`, `panel_enc(EN_SELECT)` and `panel_enc(EN_K1..EN_K4)` consume the calibrated logical roles and apply the stored direction correction. Do not read raw matrix IDs or consume a role twice.
- `ui_draw.c` already draws the four cards through `draw_column()`. The LXR presentation adapter can feed that existing card primitive; an LXR-specific `draw_head()` branch can show the selected LXR track, page and LIVE/EDIT mode. The normal Felucca renderer remains behind the non-LXR compile path.
- `audio_init()` in `firmware/src/audio.c` calls `lxr_fm1_dsp_init()`. The UI parameter context must be initialized only after this DSP initialization, not during static startup.
- In the main loop, `ui_input()` is called before `ui_draw()`, so a lazy LXR UI-state initialization in the existing input path can safely precede the first LXR draw.

Input safety finding:
- `ui_input()` takes normalized button edges and note edges once at its entry. An early LXR-only return would swallow key/note events unless the LXR note-input path handles them first.
- The current `lxr_fm1_seq_runtime` dispatches sequencer step events through injected `voice_note_on/off` callbacks, but no production front-panel held-note adapter is yet connected to those callbacks. Therefore the input loop must not be short-circuited or key edges discarded until the direct note path is source-audited and implemented.
- The next safe sequence is: add the LXR draw branch and page context behind `FELUCCA_LXR`; add a tested normalized panel-event seam that consumes ALGORITHM/SELECT/KNOB/OCT± once; then implement the direct key/note route and contextual buttons before enabling an early-return LXR input path.

Validation boundary:
- This is a source/initialization-order audit, not a renderer or input code change.
- The latest branch HEAD checked before this journal update was `d4b6170df0d8169ce2e0cd6b896127eec1a248cc`. No GitHub Actions run or combined status was returned for that commit; the new formatter/card tests remain unverified by CI.
- No target build or physical FM-1 display/control/audio test is claimed.

Next exact task: implement the LXR-specific header and four-card drawing branch using the existing renderer primitives, keeping the standard path unchanged when `FELUCCA_LXR=0`. Then build the normalized panel-event seam and direct note-input callback route as separately testable adapters before enabling it in the live input loop.


## 2026-12-11 — FM-1 controls, screen and LED integration requirements confirmed

The user confirmed that the port must preserve original LXR behavior while fully using FM-1's additional controls and visual feedback. This is a core integration requirement, not an optional polish task.

Required UI behavior:
- Preserve original LXR sound-engine behavior, parameter meanings, voice/page structure, sequencer semantics and mode-dependent actions wherever the FM-1 hardware permits.
- Use the FM-1 display for contextual LXR status and editing: selected voice/track, LIVE or EDIT mode, original page/category, parameter labels and values, sequencer/step context, and relevant operation feedback. The current four-card adapter is only the first layer; it is not the complete UI.
- Use all four encoder knobs and OCT−/OCT+ for the two-bank presentation of original eight-slot pages; do not truncate original page parameters.
- Map all 12 labeled FM-1 buttons contextually to LXR actions. The mapping must be derived from original LXR mode behavior and FM-1 control capabilities, documented, and tested for conflicts. Do not assume a one-to-one physical mapping to the original LXR panel.
- Use the FM-1 LED system as active state feedback, not merely static button illumination. Audit the actual LED APIs and available LED count/colors/brightness/update timing before assigning semantics. Where feasible, represent selected voice/track, current/selected sequencer step, active mode, play/stop, record, mute/solo, edit focus and contextual button actions. Avoid contradictory simultaneous states and define priority/blink behavior where hardware constraints require multiplexing.
- Reuse the existing Felucca renderer, normalized panel scanner, LED update path and main loop. Do not create a second renderer, input scanner or LED service.
- Preserve the normal non-LXR Felucca UI when `FELUCCA_LXR=0`.

Implementation order:
1. Finish the LXR header/card drawing branch in the existing renderer.
2. Audit the physical FM-1 LED API and current Felucca LED update path; document exact hardware capabilities and timing constraints.
3. Design and test a complete original-LXR-action → FM-1 button/encoder/key-grid mapping, including mode/context transitions.
4. Add an LXR LED-state adapter that consumes the same UI/sequencer state as the screen and drives the existing LED service.
5. Connect direct key/note input and contextual buttons without swallowing normalized note edges or consuming panel events twice.
6. Run GCC/Clang host tests, fresh target-pi32v2 build and then physical FM-1 tests for display readability, LED correctness, input conflicts, audio stability and timing.

Validation boundary:
- This checkpoint records confirmed requirements and implementation order only.
- No LED source audit, visible screen integration, button mapping, target build or physical-device test is claimed complete by this entry.
- Branch HEAD before this journal update: `2e98b0a6839bb585e98dcb60c1b7f99ecd43ef2b`.


## 2026-12-11 — contextual section-first navigation confirmed

The user clarified the usability requirement: controls must be organized by clear functional sections, not exposed as an undifferentiated collection of parameters. Pressing a labeled FM-1 button should take the user directly to the corresponding function and show its relevant controls on screen.

Navigation principles:
- Section buttons are direct entry points. Examples: LFO opens LFO parameters; SEQ opens the sequencer; ENV opens envelope parameters; FX opens effects; SCL opens scale/note settings; GLO opens global settings; HOME returns to the main performance view; EDIT opens the deeper original LXR parameter-page navigation.
- The active section must be explicit on screen at all times. Show the selected voice/track, section/page name, visible parameter labels and values, and the current control-bank/page context.
- The four encoder knobs always control only the four parameters visibly assigned to them on the current screen. OCT−/OCT+ switch parameter banks/pages with visible feedback; they must never silently change unrelated modes or instruments.
- SEQ must be a dedicated, legible sequencer workspace with step/key-grid context and access to original step data such as note, velocity, probability and automation, rather than a generic parameter page.
- LFO/ENV/FX and other section pages must resolve parameters for the currently selected LXR voice and preserve original parameter IDs, ranges, scaling and DSP setter behavior.
- The LED state must agree with the screen: active section, selected voice, play/record state and relevant step/selection feedback should not contradict one another.
- Use the FM-1's labeled controls as straightforward shortcuts, but preserve original LXR functions through contextual actions and explicit on-screen guidance. Avoid requiring memorized hidden button combinations for common operations.
- This is a section-first FM-1 navigation layer over the original LXR model, not a replacement sound engine or a redesign of original parameter semantics.

Implementation note:
- Before coding button handlers, build a source-grounded action map for every FM-1 button and every original LXR mode/action, identify conflicts, and define back/home behavior and section-specific OCT± behavior.
- Then implement and test section routing as a small UI state/controller adapter; feed the existing renderer and LED service from the same state.
- Do not assume that the illustrative button-to-section examples above are final mappings until checked against the actual FM-1 button labels, existing Felucca actions, and the original LXR mode semantics.

Validation boundary:
- This entry records the confirmed interaction model and acceptance criteria only. It does not claim that section navigation, screen pages, LEDs or button handlers have been implemented or tested.
- Branch HEAD before this journal update: `e817143d5467f2fe53452eee7fe65ef3e2878e71`.


## 2026-12-11 — FM-1 LED and renderer integration source audit

Inspected the current Felucca UI implementation before adding any LXR-specific rendering or LED behavior:

- `ui_leds()` is the existing LED composition/update point, called by the main loop between `ui_input()` and `ui_draw()`. It composes complete per-column buffers and publishes them through the existing `fm1_led`, `fm1_led_dim`, `fm1_led_breath` and `fm1_led_mid` arrays. LXR must feed this path rather than create another LED service.
- The existing LED model supports full, dim, breathing and mid-level indications. Brightness policy is already controlled by the user's LED setting and `fm1_led_dim_level()`; an LXR adapter must not overwrite those global preferences.
- The current key map has 41 logical LED IDs, with the 27-key grid occupying IDs 14–40. PLAY also has a separate green LED at column 8 / row PA9, handled directly in the same LED composition. This gives enough existing primitives for contextual section/transport/step feedback, but the final allocation and priority policy still need a conflict-tested design.
- The normal section-button indicator currently follows Felucca's `cur_fam()` / `FAM_BTN[]` state; REC, ARP and OCT indicators have independent semantics. LXR section indication must override or adapt these states only while LXR mode is active, leaving the stock mapping intact otherwise.
- `ui_input()` obtains button and note edges once at entry, then handles normalized panel roles and contextual button behavior. LXR routing must reuse those already-read edges; it must not call the scanner again or discard note events.
- `ui_draw_page()` owns the shared screen flow: after dialogs/layers it calls the existing `draw_head()`, `draw_columns()` and `draw_graph()`. The LXR view can be inserted as a conditional page branch and reuse `draw_column()`; the standard page flow must remain unchanged when `FELUCCA_LXR=0`.
- `felucca.c` amalgamates `panel.c`, `ui.c`, `ui_draw.c` and `ui_input.c` in one translation unit. The LXR UI module must be included in that same build path under the feature guard; no separate UI loop is required.
- `main.c` calls `ui_input()`, then `ui_leds()`, then `ui_draw()`; `audio_init()` runs before the main loop and calls `lxr_fm1_dsp_init()` when LXR is enabled. This confirms the existing initialization boundary for any UI state that reads DSP parameters.

Validation boundary:
- This is a source audit and integration design checkpoint only. No LED mapping, LXR draw branch, panel handler, direct note route or live screen behavior has been implemented by this entry.
- No fresh GCC/Clang CI result, complete target build or physical FM-1 test is claimed.

Next exact task: implement the conditional LXR header and four-card draw branch in the existing renderer, reusing the current card primitive and preserving the non-LXR path. Then add the LXR LED adapter against the audited arrays and the same shared UI state.


## 2026-12-11 — First LXR FM-1 screen integration committed

Implemented the first visible LXR-specific screen layer behind `FELUCCA_LXR`:

- Added lazy LXR UI-state initialization in the existing `ui.c` translation unit. It runs on first LXR UI access; the main-loop ordering places this after `audio_init()` and the LXR DSP initialization.
- Added an LXR header using the existing screen drawing primitives. It displays the LXR identity, selected LXR track number and current source-derived LIVE/EDIT page title.
- Added a four-card drawing branch using the existing `draw_column()` renderer and the existing `lxr_fm1_ui_state_card()` adapter. Parameter labels and compact values therefore come from the existing source-derived LXR page/value tables, not a second UI formatter.
- Added target build integration for the six existing LXR UI model source files (mod-target table, parameter types, parameter dispatcher, page descriptors, UI state, value formatter). They are compiled only when `FELUCCA_LXR=1` and linked into the normal application; no new renderer, input scanner or audio path was introduced.
- The non-LXR Felucca page flow remains behind the original path when `FELUCCA_LXR=0`.

Files changed:
- `firmware/src/ui.c`
- `firmware/src/ui_draw.c`
- `tools/build.py`

Commits:
- `16b5534fb4553682dde874e2aee66e05c8e84e58` — initialize LXR FM-1 view state
- `ac8796ad8c2b38fc2a95f166d3d47e6ce05ed577` — render source-derived LXR parameter cards
- `a3224dd4317b56024316855687adfb753aa28cdb` — compile/link LXR UI model in target build

Validation boundary:
- GitHub confirms the three commits are on the working branch. No push-triggered workflow run or commit status was returned for the latest head when checked.
- The target compiler build has not been run in this session. The new C target compilation/link path is committed but not yet compiler-verified.
- No physical FM-1 screen test has been performed.
- This is the initial four-card screen foundation only. Section-button routing, track selection, knob edits, OCT bank navigation, sequencer workspace, LED integration and direct held-note routing are still pending. The current screen intentionally does not claim those controls are operational yet.

Next exact task: add a host-tested LXR panel controller that maps the FM-1's normalized panel events into LXR state changes without consuming note edges or scanning hardware twice; then connect it to the existing `ui_input()` path. Only after that should contextual section buttons and LED state be enabled.


## 2026-12-11 — Panel-event routing audit after first screen integration

Inspected the exact FM-1 panel and input flow to prepare the first controller adapter:

- The physical panel is represented by normalized logical roles in `panel.c`: 14 labelled buttons (12 feature buttons plus OCT−/OCT+) and seven encoder roles (SELECT, ALGORITHM, PRESETS, KNOB 1–4). Calibration may remap the physical matrix, so LXR must use these logical roles, not raw matrix IDs.
- `ui_input()` takes `pressed = fm1_input_edges(0)` and `notes = fm1_input_note_edges()` once at entry. Encoder deltas are consumed through `panel_enc(role)`; each role must be taken exactly once per frame.
- Existing layer processing can intentionally suppress key edges while a layer button is held. LXR must not reuse that path blindly; the direct note route must be explicit before any LXR input early-return is introduced.
- The current LXR UI state supports track selection through ALGORITHM, EDIT page selection through SELECT, and four parameter knobs, but has no explicit section enum or contextual button router yet. The source-derived page table contains per-voice OSC, AMP EG, MOD, FM, TRANSIENT, FILTER, LFO and MIX pages (voice layouts differ); the LFO page is the seventh voice subpage for the standard drum voice descriptor. Section routing must resolve pages by their names/descriptors per track rather than assume one universal page index.
- The production LXR sequencer runtime currently dispatches sequencer step events through its injected note callbacks. This is distinct from a front-panel held-note route. No direct FM-1 key-grid-to-LXR-voice adapter is connected in the inspected production UI path.

Validation boundary:
- This entry is an input/voice-route audit only. It does not claim that any LXR panel controls or held-note playback are connected.
- The next controller must accept the already-decoded button-edge mask and normalized encoder deltas, and return explicit consumption results; it must not call `fm1_input_edges()`, `fm1_input_note_edges()` or `panel_enc()` internally.
- Direct key/note routing remains a prerequisite for safely consuming the LXR key grid.


## 2026-12-11 — compact, function-first interface requirement

The user confirmed that the LXR FM-1 interface must stay visually uncluttered. Functional completeness and ease of use take priority over displaying every control or status element at once.

Design acceptance criteria:
- Keep the active screen focused on the current task; avoid decorative panels, redundant status, and unnecessary menu layers.
- Show only the context needed to operate safely: selected voice/track, active section/page, and the four parameter labels/values assigned to the four knobs.
- Each knob must control exactly the parameter visibly assigned to it.
- Keep section entry direct and predictable; preserve access to the full original LXR feature set without crowding the default performance view.
- Put sequencer-specific detail on the sequencer workspace, not on every screen.
- Use concise contextual feedback for bank/page changes and mode/transport state; do not duplicate information already obvious from the active screen.
- Screen and LEDs must communicate the same state, with clear priorities and no conflicting indicators.

This is a design constraint for the pending panel controller, section routing, sequencer workspace and LED adapter. It does not claim these features are implemented or tested.

Next: continue source-grounded normalized panel-controller design, keeping the default view compact and exposing detail only in the relevant section.

## 2026-12-11 — user-confirmed FM-1 control and clear-operation requirements

The user added the following requirements to the LXR FM-1 interaction model. Treat these as design requirements for the LXR-specific controller; do not silently change the stock Felucca behavior when `FELUCCA_LXR=0`.

### Encoder roles

- MASTER is a dedicated hardware master-volume control. It must remain untouched and must never be repurposed by LXR.
- SELECT rotation is for menu/list navigation.
- SEL is a separate physical button in the 12-button group and confirms/enters the highlighted item (ENTER/OK). Do not interpret this as pressing the SELECT encoder.
- PRESETS and ALGORITHM are context-sensitive navigation/edit controls. Their exact per-section behavior must be made explicit on screen and source-audited before wiring.
- The four right-side KNOB 1–4 controls edit only the four parameters visibly assigned to them on the current screen.
- The active section determines what the navigation controls do; keep section access function-first (e.g. LFO opens LFO controls, SEQ opens the sequencer workspace).

### Non-destructive clear gestures

- Long-hold SAVE clears sequencer content only:
  - when a track is selected, clear that track's sequence data;
  - when a whole Pattern is the active selection, clear the pattern's sequence data.
- Clearing a track or pattern must not reset or alter instrument sound parameters, voice/engine selection, or the user's configured timbre. The user must not need to rebuild the sound after clearing a rhythm.
- SAVE + REC is intended to clear recorded parameter automation/movement only, leaving notes/triggers and sound settings intact. Its scope follows the current track/pattern context.
- The screen/LED feedback must make destructive actions and their scope clear before execution; prevent accidental activation.
- The short-tap SAVE behavior has not been confirmed in this conversation; do not assume it is a save action until the original LXR action and the intended FM-1 gesture are checked.

### Source reconciliation and implementation constraints

- The current Felucca panel source defines 12 function buttons as FX, SCL, ENV, LFO, EDIT, GLO, HOME, SAVE, ARP, SEQ, PLAY and REC, plus OCT−/OCT+. It does not currently expose a button named SEL. This conflicts with the user's identification of a separate SEL button among the 12-button group. Resolve this against the actual FM-1 panel labeling / hardware calibration before assigning a button ID; do not alias SEL to SELECT or steal another labeled action by assumption.
- The current stock Felucca SAVE hold is documented in `ui_input.c` as UNDO. The LXR-specific long-hold clear gesture therefore needs an explicit feature-gated route and must not alter stock mode behavior.
- `ui_input()` reads button edges and note edges once at entry. The LXR controller must consume already-decoded edges and encoder deltas; it must not rescan hardware or swallow direct key/note events.
- The LXR UI controller is not yet implemented. Existing UI state currently supports LIVE/EDIT, track, voice page and four-knob bank only. Section routing, SEL confirmation, PRESETS behavior, automation clear and track/pattern clear are not claimed implemented.

Next exact task: reconcile the SEL physical control against the actual FM-1 button map, then implement a host-tested LXR panel-event controller for SELECT/PRESETS/ALGORITHM and the confirmed button gestures. Add tests proving that track/pattern clear and automation clear are independent and never mutate sound parameters. Only then connect it to the single existing `ui_input()` event stream and the shared screen/LED state.

### Correction — SEL physical button identity resolved

The preceding source-reconciliation note is resolved by comparing the FM-1 panel layout with the Felucca logical map:

- The FM-1 has a dedicated physical **SEL** button in the top row, between FX and ENV. The hardware layout is documented in the FM-1 manual and independently shown in the FM-1 quickstart panel drawing.
- In this Felucca source, the corresponding second top-row logical button is named `B_SCL` and is assigned the stock Scale function. This is a firmware role/name, not evidence that the hardware button is physically labeled SCL.
- For the LXR build, reuse this exact normalized button edge as **SEL = confirm/enter**. Do not add a second physical button, do not bind confirmation to pressing the SELECT encoder, and do not consume a different button.
- The stock Scale function remains unchanged when `FELUCCA_LXR=0`. Its availability within LXR, if required, must be exposed contextually without stealing SEL's confirmed primary role.
- Implementation must use the already-read normalized edge bit and keep note-edge handling intact.

This corrects the earlier statement that SEL was absent from the physical button group. The remaining next task is the host-tested controller and non-destructive clear-operation tests.

## 2026-12-11 — first host-tested FM-1 panel event controller

Added an LXR-only panel event adapter:

- Consumes normalized logical button edges, held-state bits, and encoder deltas already read by the single panel scan. It does not scan hardware, touch the master-volume control, or alter stock Felucca behavior.
- Routes SELECT movement contextually to menu items, voice pages, sequencer cursor, or section items. PRESETS movement is passed through as its own independent event. ALGORITHM movement produces a clamped LXR track change (0..6).
- The physical SEL key is represented by the existing second top-row logical button slot (`B_SCL` / normalized button index 1) and emits a dedicated confirm event.
- SAVE held for 700 ms emits one clear request for the active track or whole pattern. SAVE+REC emits one automation-clear request for the active scope. Releasing the gesture rearms it.
- This is an event adapter only. It does not yet invoke the sequencer clear functions, and it does not modify sound parameters. The UI must show the pending clear scope and the integration layer must call the existing sequencer data-edit APIs.
- Added a strict C11 host test for context routing, SEL, one-shot gestures, track bounds and clear scope. The test is added to both GCC and Clang CI jobs.

Next: connect this adapter inside the LXR-gated panel input path, after the existing one-time button/note scan and encoder reads. Then wire clear requests to the original LXR pattern storage edit APIs and the shared screen/LED state. Do not merge this into the stock Felucca input path.

## 2026-12-11 — non-destructive SAVE clear operations

Added sequencer-store helpers for the two clear gestures:

- Track automation clear removes both recorded automation lanes from all 128 substeps of one selected track.
- Pattern automation clear applies that operation to all seven LXR tracks in the selected pattern.
- These functions receive only the LXR pattern-set storage object. They do not receive, reference, or write DSP/sound parameter state.
- Added a panel action adapter that applies the controller's clear event to the selected pattern/track using the original sequencer edit functions.
- Added tests for track-only clear, pattern clear, both automation lanes, preservation of notes/probability/trigger volume during automation clear, and preservation of PatternSetting. A sound-parameter sentinel is checked unchanged.
- Both the sequencer-edit test and the new panel-action test are included in CI.

The controller and clear-action modules are host-testable, but they are not yet wired into the live `ui_input()` event stream or LXR screen/LED renderer. The next integration step must preserve the single hardware scan and direct note routing; no flashable UI build is claimed yet.

## 2026-12-11 — LXR voice controls connected to the FM-1 UI

The LXR-only UI path now consumes the existing panel scan without adding a second hardware read:

- Right KNOB 1–4 call the LXR parameter dispatcher for the four values currently displayed. The stock Felucca parameter-edit path is bypassed in LXR mode.
- ALGORITHM changes the selected LXR voice/track (clamped to the seven original LXR tracks).
- SELECT changes the voice subpage while EDIT is active.
- HOME returns to LIVE. EDIT opens the voice editor. ENV, LFO and FX open the original AMP EG, LFO and FILTER pages. The dedicated physical SEL key (B_SCL in the stock source) toggles the second four-parameter bank while editing.
- LXR mode bypasses Felucca's quick-layer gestures so a held section key cannot accidentally edit a stock Felucca control. The existing direct key-edge scan is left in place.
- LEDs now indicate LIVE/EDIT, the active ENV/LFO/FILTER section, and bank 2.
- SAVE and REC are deliberately prevented from invoking Felucca's stock undo/record actions in LXR mode. They remain unassigned until the LXR pattern store and safe clear-confirmation UI are connected.
- PRESETS is consumed without invoking Felucca preset loading; the LXR preset browser is still pending. SEQ workspace and global/performance pages are also pending.
- Added a source-level CI audit for the LXR input, page and LED routing.
- Fixed the target app compile flags to include the pinned upstream LXR Parameters.h path when FELUCCA_LXR=1.

This is an incremental UI integration, not a test-ready full firmware claim. The current screen still renders the four source-derived parameter cards; the sequencer workspace, preset navigation, global pages, automation recording, and connection of the non-destructive clear adapter to the live LXR pattern store remain unfinished. No new GitHub Actions result or physical FM-1 test has been verified for these latest commits.


## 2026-12-11 — application integration boundary audit

A source audit of the current branch confirms the sequencer is not yet part of the running FM-1 application:

- `lxr_fm1_panel_controller.c` and `lxr_fm1_panel_actions.c` exist and have standalone host tests, but `firmware/src/ui_input.c` does not include or call the panel controller. The current LXR input path still handles the existing voice UI directly; PRESETS is consumed, and SEQ only shows a placeholder message.
- `tools/build.py` links the LXR DSP relocatable object and six LXR UI-model objects into the application. It does not compile/link the panel controller or the sequencer modules into the final application.
- `build_target_objects.sh` compiles the sequencer edit/playback/clock/record/automation/dispatch/runtime modules and relocatably links them into `lxr_fm1_target.reloc.o` as a target-toolchain dependency-closure check. That object is not added to the final app link by `tools/build.py`.
- The sequencer storage ABI is source-guarded at 50,528 bytes for eight patterns, plus 6,316 bytes for a temporary pattern. The linker script provides a separate 360 KiB POOL region for large runtime buffers, so storage placement must be explicit rather than left in the 72 KiB .bss budget.
- No application-owned live pattern store or sequencer runtime instance is currently referenced from `main.c`, `audio.c`, or `ui_input.c`.

This is an integration boundary, not a failed test. Do not route SAVE/REC clear events into a temporary or disconnected pattern object. Next implementation order:
1. Add an application-owned LXR sequencer context and place the pattern/temp storage in the POOL section.
2. Add source-verified FM-1 DSP trigger/note-off callbacks and initialize the runtime only after LXR DSP initialization.
3. Tick the sequencer from the main/UI task (never the audio ISR); route PLAY/transport and external clock through the same runtime.
4. Only then connect panel events, clear confirmations, step-grid editing, and the SEQ workspace to that live context.
5. Add the new app objects to the final link and enforce memory/link checks in CI before claiming a working sequencer.


## 2026-12-11 — original LXR voice trigger adapter added

Added the first concrete sequencer-to-DSP callback adapter, using the pinned upstream voice dispatch mapping:

- Tracks 0–2 call the three original `Drum_trigger(track, volume, note)` voices.
- Track 3 calls original `Snare_trigger(volume, note)`.
- Track 4 calls original `Cymbal_trigger(volume, note)`.
- Tracks 5 and 6 call the same original `HiHat_trigger` engine with closed/open selectors 0 and 1, preserving the original shared-hat architecture.
- This mapping is source-grounded in pinned upstream `MIDI/MidiVoiceControl.c:voiceControl_noteOn()` and the declarations in the four original DSP voice headers.
- The adapter intentionally leaves MIDI transport/clock callbacks unset. It does not invent FM-1 MIDI routing or external trigger outputs. One-shot DSP envelopes are allowed to decay naturally; the sequencer dispatcher's MIDI note-off state remains separate.
- Added the adapter to `build_target_objects.sh` so the target-toolchain dependency-closure link now compiles and includes this concrete voice callback object.

Commits on the single active branch:
- `b76ba15` — add sequencer DSP adapter interface.
- `f886dd8` — map all seven LXR sequencer tracks to the original voice trigger functions.
- `e492c04` — include the adapter in the target dependency-closure build.

Validation boundary:
- Source mapping and target build-script integration have been inspected.
- The JieLi/pi32v2 target build has not been run in this session; no compile pass is claimed.
- The adapter is in the relocatable target dependency-closure build, not yet in the final `tools/build.py` application link.
- The application-owned pattern store, runtime initialization/tick, MIDI transport callbacks, live panel routing and SEQ renderer remain pending. No physical FM-1 test is claimed.

Next exact task: add a host test for all seven track-to-voice mappings using stubbed upstream trigger symbols, then complete the application context and explicit POOL storage placement before connecting transport and UI.


### Follow-up — seven-track DSP adapter regression coverage

- Added a host test with stubbed original voice entry points. It exercises every sequencer track 0–6 and verifies engine selection, voice index, note and velocity forwarding; track 7 is verified to produce no trigger.
- Added the test to both GCC and Clang host-check jobs.
- Rechecked the pinned upstream declarations directly: `Drum_trigger`, `Snare_trigger`, `Cymbal_trigger`, and `HiHat_trigger` signatures match the adapter calls. Upstream `MidiVoiceControl.c` confirms the exact 0–2 / 3 / 4 / 5–6 mapping.
- The test is committed but has not yet been executed by a confirmed GitHub Actions run in this session. Do not report it as passed until CI reports the result.


## 2026-12-11 — sequencer application context and main-task service wired

Added the first application-owned sequencer lifecycle on the single active branch:

- Added `firmware/lxr_fm1/lxr_fm1_seq_app.c` and `include/lxr_fm1_seq_app.h`.
- The eight-pattern store (50,528 bytes) and temporary pattern (6,316 bytes) are explicitly allocated in linker section `.pool`, not the 72 KiB `.bss` RAM region.
- Initialization seeds every step with original-LXR defaults (volume 100, probability 127, note 63, both automation destinations `0xff`) while leaving all triggers and main-step masks inactive. It deliberately does not call the upstream clear-pattern helper because that helper activates each track's first substep.
- The app initializes the seven-track DSP trigger adapter and sequencer runtime after `audio_init()` has initialized the original LXR DSP and RNG.
- `main.c` services the runtime from the existing main/UI task using `fm1_ms` milliseconds. No sequencer callback is placed in the ALNK0 audio ISR.
- `tools/build.py` now compiles and links the sequencer edit, playback, clock, record, automation, dispatch, runtime, DSP adapter and app-context objects into the actual FM-1 application link. This closes the prior gap where sequencer code was only in a separate relocatable audit object.

Commits:
- `f8eec9c` — add sequencer app lifecycle header.
- `0be832a` — add POOL-backed app context and safe empty-pattern initialization.
- `9307c31` — initialize/service runtime from the main task.
- `569b5f8` — link sequencer runtime objects into the final application build.

Validation boundary:
- Source-level integration points and the linker `.pool` mapping were inspected.
- GitHub Actions has not yet reported a run for commit `569b5f8`; the commit status currently has no completed checks. Do not claim host CI, target pi32v2 build, final image, or memory headroom as passed.
- No PLAY button/UI action calls `lxr_fm1_seq_app_start()` yet. MIDI transport, external MIDI clock routing, pattern persistence, step-grid editing, SAVE/REC panel actions and the SEQ workspace are still pending.
- Physical FM-1 flash/playback remains untested.

Next exact task: add an isolated host test for app-context initialization/default-empty patterns, then use the target CI result to fix any compile/link or memory issues before routing PLAY/STOP and the panel controller into this live runtime.


### Follow-up — sequencer app wiring guard

- Added `firmware/lxr_fm1/test_seq_app_wiring.py` and a GCC/Clang host-workflow step.
- The guard checks explicit POOL placement, safe inactive pattern defaults, initialization after DSP startup, main-task millisecond servicing, absence of sequencer calls in the audio ISR, and inclusion of all runtime objects in the final app build.
- CI has not yet produced a run for the sequencer-app integration commits. This is a source-wiring guard, not a substitute for target compilation, final link/memory checks, or physical testing.
- Commits: `669b4c1` (wiring audit), `7de0850` (CI step).


### Follow-up — host lifecycle test for the app-owned runtime

- Added `tests/test_seq_app.c` plus `test_seq_app.sh`.
- The test links the real application context and sequencer runtime against narrow host stubs for the FM-1 RNG, DSP voice adapter, and DSP automation callbacks.
- It verifies: app is not ready before init; start is rejected before init; init succeeds; the default pattern can be started and ticked; no DSP voice is triggered by the empty power-on pattern; stop succeeds.
- Tightened the source wiring guard so it checks the exact normal-path placement after `audio_init()` and immediately after `ui_input()`, rather than relying on broad string ordering.
- Added the lifecycle test to the GCC/Clang host workflow.
- This is a host test definition committed to Git; no CI result has yet been returned for these new commits, so it is not yet reported as passed.


- Follow-up correction: fixed the wiring guard's escaped-newline literals so its exact normal-path source checks match actual C line breaks.


## 2026-12-11 — live keyboard / recording integration audit

Rechecked the FM-1 input path against the pinned original LXR recording implementation before wiring REC or live note entry.

Confirmed FM-1 input ownership:
- `firmware/src/seq.c`: `keyboard_block()` reads the 27-key state from `fm1_in.notes` in the ALNK0 audio ISR. It maps pitch with `kb_map()`, preserves the originating track per key, and calls `key_on()` / `key_off()`.
- `key_on()` expands chords with `chord_build()`, then calls `input_on()` for each note using `kb_vel` (default 100, user-selectable). `input_on()` records only Felucca's native `song.rec` path through `rec_note()`; it does not call the LXR record adapter.
- `key_off()` similarly reaches Felucca's native `input_off()` / `rec_release()`; it does not notify LXR.
- `firmware/src/main.c` calls `lxr_fm1_seq_app_tick(fm1_ms)` from the main/UI loop after `ui_input()`. The LXR runtime is therefore not currently receiving keyboard events.
- `firmware/src/ui_input.c`: REC tap is deliberately skipped while `lxr_fm1_ui_enabled()` is true. There is no LXR REC-arm state or visible REC feedback wired yet.

Upstream recording behavior checked at `SonicPotions/LXR@dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`:
- `sequencer.c:1111–1151`: automation writes to active main+substeps, while the held/armed-step automation path is independent of record mode.
- `sequencer.c:1153–1205`: live note recording requires running+recording, quantizes the current per-track step, redirects wrap-to-zero to the next pattern only when a pattern change is due, clears the default first substep when opening a main-step group, and activates the recorded substep and parent main-step.
- The current FM-1 `lxr_fm1_sequencer_record.c` reproduces the core step write and wrap correction, but it does not yet reproduce the original live keyboard's full chord/hold/TIE/overdub/count-in lifecycle. Its record helpers are not yet called by the application input path.

Important real-time boundary:
- The sequencer runtime and `lxr_fm1_seq_dsp_adapter.c` currently dispatch voice triggers from the main task.
- Audio rendering runs in the ALNK0 ISR via `audio_block()` / `lxr_fm1_render_q15()`.
- Therefore the next implementation must explicitly establish safe ownership/atomicity for DSP trigger state and timestamped keyboard events. A naïve direct call from `keyboard_block()` into the LXR DSP or pattern store would violate the current task/ISR separation; a coarse main-loop queue alone also needs timing analysis so notes are not recorded against a stale playhead.

No source behavior was changed in this audit. No tests or target build were run here. No physical FM-1 verification is claimed.

Next exact task: design and test the ISR-to-main event handoff with preserved event order, track, note, velocity and timestamp; define a sample-accurate LXR playhead/record position for those events; then implement upstream-compatible chord/hold/TIE/overdub/count-in semantics and LXR REC status without calling DSP or mutating pattern storage unsafely from the keyboard ISR.


### 2026-12-11 — audio/DSP ownership and clock audit

Followed the keyboard and LXR trigger paths into the actual render ISR and checked the current LXR clock implementation.

Confirmed execution ownership:
- firmware/src/audio.c: fm1_alnk0_irq() renders each CTL block through audio_block(); with FELUCCA_LXR enabled, that calls lxr_fm1_render_q15() in the ALNK0 ISR.
- firmware/src/seq.c explicitly runs keyboard_block() in that same ALNK0 audio path. The key path already has the source track, mapped note, chord expansion and velocity at the point of the event.
- firmware/src/main.c calls lxr_fm1_seq_app_tick(fm1_ms) from the main/UI loop, not the audio ISR.
- lxr_fm1_seq_dsp_adapter.c maps sequencer events to Drum_trigger(), Snare_trigger(), Cymbal_trigger() and HiHat_trigger(). Since runtime dispatch is serviced by the main-task tick while the same DSP is rendered in ALNK0, this is a real concurrent DSP-state access boundary; the callback must not remain a direct main-task voice mutation.
- firmware/src/timer5.c documents TIMER5 as a higher-priority nested interrupt used for input scanning and timestamped MIDI ring production. Its comment explicitly keeps UART parsing from changing sequencer/synth state; ALNK0 consumes the ring.

Clock/position finding:
- lxr_fm1_seq_app_tick() currently receives fm1_ms. lxr_fm1_sequencer_clock.c derives a floating-point millisecond step interval from 60000 / tempo and advances the playback state when that elapsed-time threshold is crossed.
- The runtime exposes per-track step indices and a master-step counter, but the current app integration does not expose a continuously advancing sample-position/playhead timestamp for a keyboard event between main-loop ticks.
- The existing optional FM1_INPUT_LAT diagnostic timestamps the expected output start of a rendered keyboard block (kb_out_tick) for latency statistics; it is not yet a general LXR recording timestamp/clock contract.

Implementation consequence:
1. Serialize every LXR voice-state mutation with the audio renderer. The preferred boundary is a bounded main-to-audio event queue drained by ALNK0 at a defined CTL-block boundary; sequencer dispatch must enqueue trigger/automation effects rather than call voice DSP directly from the main task.
2. Preserve keyboard event order and metadata from the audio ISR. Keyboard-originated note-on/off can be delivered to the LXR voice path at the audio-owned boundary, while recording mutations are handed to the main-task owner of the POOL-backed pattern store.
3. Define one monotonic audio sample clock and a deterministic mapping from each keyboard event timestamp to LXR track/substep position, including swing, wrap, pattern changes and external sync. A queue without that mapping is not sufficient for source-faithful quantization.
4. Add bounded-queue overflow behavior and host tests for ordering, full/empty transitions, simultaneous press/release, timestamp wrap, block-boundary delivery and playhead-to-step mapping before enabling live REC.

No source behavior was changed in this audit. No tests, target build, linker map or physical FM-1 verification were run.


### Follow-up — complete DSP mutation surface audit — 2026-12-11

A further call-path check shows that serializing only sequencer voice triggers would be incomplete.

Confirmed main-task DSP mutation paths:
- lxr_fm1_seq_dsp_adapter.c::trigger_voice() directly invokes the original Drum/Snare/Cymbal/HiHat trigger functions from sequencer dispatch.
- lxr_fm1_dsp_automation.c::automation_dispatch() calls apply_lxr_parameter(), which writes directly into live voice, envelope, LFO, transient-generator, mixer and MIDI-override state. The sequencer runtime's default automation apply/restore callbacks reach this bridge from the main-task tick.
- lxr_fm1_ui_parameter_dispatch.c routes panel parameter changes to lxr_fm1_dsp_apply_sound_parameter() and the velocity/LFO destination setters. These setters also mutate original DSP modulation nodes and parameter state from the UI task.
- audio.c::audio_block() calls lxr_fm1_render_q15() from ALNK0. The same original DSP objects are therefore read/rendered while main-task automation and UI code can write them.

Implementation consequence:
- The audio ownership boundary must cover the full DSP mutation surface, not only note triggers: sequencer triggers, sequencer automation apply/restore, UI sound-parameter changes, and velocity/LFO modulation destination changes.
- Do not queue only voice events and then claim the DSP race is solved. Either route all live DSP mutations through a typed, ordered audio-command queue consumed by ALNK0, or establish and verify a target-specific critical-section protocol that makes each complete mutation atomic relative to ALNK0. The latter must be proven against interrupt priorities and bounded audio deadlines.
- Preserve UI acknowledgement semantics: queue-full must be reported/retried or otherwise handled explicitly; UI must not silently claim a parameter change succeeded when its command was dropped.
- Preserve automation ordering relative to note triggers within each sequencer tick. A single ordered command stream is preferable to independent queues if the original dispatcher relies on automation-before-trigger order.
- The pattern store remains main-task-owned; audio command consumption must not read or write POOL-backed patterns.

This expands the next gate: audit every DSP mutation entrypoint, select one safe serialization mechanism, define queue capacity/overflow policy and command ordering, then add host tests for all command types before connecting live keyboard recording.


### Follow-up — DSP command transaction contract — 2026-12-11

The complete setter/automation path was traced one layer deeper through `lxr_fm1_automation_bridge.c`.

A DSP automation apply is a transaction, not a single setter:
1. Decode the stored LXR destination into the original CC/CC2 parameter.
2. Apply the original DSP parameter setter; reject unsupported destinations without side effects.
3. For apply only, update `midiParser_originalCcValues[destination]`.
4. Call `modNode_originalValueChanged(parameter_number)` after the setter and baseline update.
5. Restore performs the setter and modulation notification using the saved baseline, but does not overwrite that baseline.

The command boundary must preserve this transaction. Splitting the parameter write, baseline update and modulation notification into separately enqueued commands would permit intervening trigger/automation commands to observe inconsistent state.

Required command classes for the first implementation:
- `VOICE_TRIGGER(track,note,volume)`: original six-track trigger mapping.
- `AUTOMATION_APPLY(track,lane,destination,value)`: execute the complete apply transaction above in the audio owner.
- `AUTOMATION_RESTORE(track,lane,destination)`: resolve the baseline and execute setter + notify without changing the baseline.
- `UI_SOUND_PARAMETER(parameter,value)`: original setter, original-CC baseline update when in range, and modulation notification, matching the current `lxr_fm1_dsp_apply_sound_parameter()` contract.
- `UI_MOD_DESTINATION(kind,index,destination)`: original `modNode_setDestination()` for one velocity or LFO node.

Ownership and acknowledgement rules:
- Main/UI is the sole producer for sequencer and panel commands; ALNK0 is the sole consumer. Keyboard events already originate in ALNK0 and must not be routed through a reverse queue to trigger their own audio.
- Each command is a complete, ordered operation. The consumer drains only at a documented CTL-block boundary, before rendering that block.
- Producer publishes payload before publishing the write index; consumer publishes the read index only after applying the command. Use target-appropriate compiler/memory barriers and verify the MCU's atomic-width assumptions before relying on 8/16/32-bit index operations.
- Queue-full returns failure synchronously. UI parameter value/context must not be committed as accepted until enqueue succeeds. Automation callbacks currently have void signatures, so their caller contract must be examined before changing them; do not silently drop automation or report it applied.
- The consumer must not access POOL pattern storage. Restore commands resolve the baseline in the audio-owned DSP bridge at consume time, preserving the ordering of earlier automation writes.
- Do not coalesce commands initially: parameter changes, automation restores and triggers can be order-sensitive. Add coalescing only after tests prove which adjacent UI updates are safely replaceable.

Validation required before integration:
- Host tests for FIFO ordering across all command classes, wraparound, empty/full, rejection without UI-state commit, automation apply/restore baseline behavior, and notification order.
- Target review of interrupt nesting, atomic publication and worst-case number/cost of commands drained per CTL block. Bound the drain work so a command burst cannot overrun the audio deadline.
- Then run host CI, target build/link and memory-map checks. Physical FM-1 timing/audio tests remain a separate gate.

No source code or runtime behavior changed in this follow-up. No tests, target build, linker map or device verification were run.


### 2026-12-11 — target interrupt/queue ownership audit

Inspected the active FM-1 application sources and the exact pinned BSP submodule revision `hugelton/felucca-bsp@9670b5d34082700d0a7413eb6264abe1756c0ece`.

Confirmed:
- `main.c::timer5_start()` attaches TIMER5 at priority 4; its comment and `timer5.c` confirm it outranks ALNK0 (priority 3).
- BSP `chip/fm1_irq.h` defines `fm1_irq_off()` as `cli` with a compiler `memory` clobber and `fm1_irq_on()` as `csync; sti` with a compiler `memory` clobber.
- BSP `chip/fm1_isr.S` wraps each C ISR and executes `csync` immediately before `rti`.
- `timer5.c` documents that TIMER5 is the sole producer of the existing MIDI input ring and ALNK0 its sole consumer. TIMER5 performs input scanning/timestamped ring publication while nested; it does not call LXR DSP or sequencer state.
- `audio.c::fm1_alnk0_irq()` renders each half in CTL-sized blocks through `audio_block()`; the LXR render currently runs inside that ALNK0 ISR. The safe command-consumption point remains immediately before `lxr_fm1_render_q15(out,n)` for each CTL block, not once per UI frame or after rendering.
- `main.c` calls `lxr_fm1_seq_app_tick()` and `ui_input()` in the main task. The sequencer runtime dispatch currently invokes DSP callbacks directly from that task, while the same DSP state is read by ALNK0. UI sound-parameter and modulation-target dispatch also call DSP setters directly.
- The BSP is a pinned submodule, not source files inside the Felucca tree; its exact source was read at the gitlink SHA above.

Concurrency conclusion:
- The current execution topology supports a single-producer (main/UI task), single-consumer (ALNK0) queue. TIMER5's higher-priority nesting does not make it a second producer, provided no command producer is added to TIMER5 or another ISR.
- BSP provides compiler barriers around global IRQ disable/enable and a target `csync` instruction. This is useful target-specific evidence, but it does not by itself prove that a chosen queue index width/alignment is atomic or that compiler publication ordering is sufficient. The exact pi32v2 byte/word access atomicity and generated assembly for the queue primitive must still be checked before enabling runtime use.
- Keep the producer payload write before the published write-index store, and consumer read-index publication after the command is fully applied. Do not use a multi-writer design or let the consumer access POOL pattern storage.
- No queue source or runtime wiring was added in this audit. No tests, target build, linker map or physical-device test were run.

Next exact task: implement the typed queue as an isolated host-tested module with explicit target publication barriers and a deliberately chosen index representation; inspect its pi32v2 disassembly in target CI; then route every main-task DSP mutation through it and drain a bounded number of commands at each CTL boundary before rendering.

## 2026-12-11 — isolated typed DSP command queue

Added `lxr_fm1_dsp_command_queue` as a standalone SPSC module. The main task
is the only producer and ALNK0 is the only consumer; TIMER5 and other ISRs are
not queue producers. The fixed capacity is eight commands. The typed command
set covers voice trigger, automation apply/restore, UI sound parameter and UI
modulation destination changes. A full queue reports an explicit failure.

The queue uses aligned 32-bit monotonic counters and compiler barriers around
slot publication/consumption. Unsigned counter subtraction is tested across
32-bit wraparound. The module is intentionally not wired into live DSP or UI
dispatch yet: target-generated pi32v2 assembly must be inspected before runtime
integration, and the producer return paths must be adapted so UI state is not
committed after a failed enqueue.

Host test coverage added for FIFO ordering across all five command types,
empty/full behavior, wraparound and invalid arguments. The test was compiled
with `-Wall -Wextra -Werror` and passed locally with both GCC and Clang.
The host-check workflow now includes this test. The pi32v2 target-object build
script compiles and relocatably links the isolated queue object and emits its
disassembly for review.

This is not yet evidence of a target build: no workflow run has surfaced for
the new branch head, and the pi32v2 object/disassembly has not yet been
reviewed. The queue remains disconnected from the audio ISR and the original
LXR DSP setters. No audio algorithm or sequencer behavior was changed.

## 2026-12-11 — source-to-source DSP and audio-path audit

Audited branch head after the DSP queue layout commit against the exact
upstream submodule gitlink:
`SonicPotions/LXR@dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.
The Felucca tree records that exact SHA for `firmware/lxr`; the pinned
upstream revision contains the original `mainboard/LxrStm32/src/DSPAudio`
sources, including the six voice engines, mixer, modulation nodes and LFO.

Confirmed from upstream `mixer_calcNextSampleBlock()` and the FM-1 render
adapter:
- The render adapter calls the original `mixer_calcNextSampleBlock()` once
  for each 16-frame LXR block, then converts the two original mixer buses to
  the FM-1 signed 24-bit left-justified stereo output.
- The original pre-render order is preserved in the upstream mixer:
  reset modulation targets; reassign velocity modulation; dispatch the six
  LFOs in voice order; recalculate all six filters; calculate asynchronous
  Drum 1/2/3, Snare, Cymbal and HiHat voice state; then render and route the
  voice blocks. Only physical trigger-phase I/O is removed at the adapter
  boundary.
- The FM-1 DSP initialization follows the original mixer/parameter binding,
  velocity-modulator initialization and six-voice initialization sequence.
- The automation bridge performs the original DSP setter first, updates the
  saved baseline only for accepted apply commands, and then calls
  `modNode_originalValueChanged()`. Restore uses the saved baseline without
  replacing it.

Confirmed current runtime limitation:
- The typed SPSC queue has 128 slots (10-byte command payload; 1,288-byte
  queue object including two 32-bit counters). The earlier eight-slot
  worklog entry is historical and superseded by the later queue-capacity
  commit.
- The queue is compiled and tested in isolation, but the producer and consumer
  are deliberately not connected. Main-task sequencer callbacks, UI sound
  setters and modulation-target setters can still mutate DSP state outside
  the audio owner while ALNK0 renders it. This is the next correctness blocker;
  do not describe the live DSP path as concurrency-safe until all such writes
  are serialized and the consumer drains bounded work before each CTL render
  block.
- Automation callbacks currently have void signatures. Queue integration must
  preserve apply/restore order and must not silently drop an automation event
  on queue-full. The producer/runtime contract needs an explicit back-pressure
  or fault policy before the queue is wired.

Verification evidence at the audited branch head before this documentation
commit:
- GitHub Actions run for commit `893ede40892c246df1728cd8242d22e4e7611d4c`
  completed successfully.
- Both GCC and Clang host-check jobs passed. The Clang job rendered all six
  original voices through the original mixer and passed the 32-frame Q15
  application bridge check.
- The pi32v2 target job passed the relocatable DSP/ALNK0 build and the complete
  production and diagnostic firmware packaging steps; the workflow uploaded
  the corresponding firmware artifacts.
- These CI results prove reproducible host checks and target package creation,
  not real-time deadline margin, physical FM-1 playback, or sound equivalence
  against a hardware LXR unit.

A stale comment in `audio_host.c` claiming the render callback was still
external after DSP graph linkage was corrected. No DSP algorithm, voice
parameter, mixer operation or runtime queue behavior was changed by this
audit.
