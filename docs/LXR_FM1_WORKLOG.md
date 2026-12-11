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
- Verified branch HEAD: `5253e9b3da5f4d456ef44a3d1299053b48012e7b` — `docs: make LXR FM-1 worklog the single project journal`.
- Previous commit: `36c0eb955e6995a588479f5326a49ab6d97d75bf` — recorded the FM-1 UI foundation audit; preceding commit `ebea8eb2d2b1a51f4fc34f43cebf0434db60035d` added the UI integration architecture document.
- Pinned original LXR source: `SonicPotions/LXR@dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.
- Latest completed milestone: FM-1 panel/UI foundation source audit and architecture documentation. No LXR UI pages or event adapter have been implemented yet.
- DSP automation: source-derived dispatcher and sequencer-runtime callback binding are present in the branch; fresh CI for the latest code has not been confirmed.
- Hardware: no physical FM-1 flash/playback/control test has been performed. Do not describe the port as hardware-verified or production-ready.
- Next active task: audit original LXR front-panel page/action flow and FM-1 input/key matrix, then implement the LXR page/control adapter with host tests. Keep DSP target build/CI validation as a gate.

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
