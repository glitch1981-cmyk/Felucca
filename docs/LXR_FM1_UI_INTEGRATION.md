# LXR control and UI integration plan — FM-1

## Principle

Use the existing Felucca/FM-1 application as the hardware and interaction foundation. Do not build a second panel driver, input scanner, LCD renderer, button debouncer, encoder reader, LED layer, or boot path for LXR.

Adapt LXR's original control model and parameter organization to the controls that the FM-1 actually exposes. Preserve original LXR parameter meaning, ranges, sequencing behavior, and operation wherever the FM-1 control surface permits it. When a direct one-to-one mapping is impossible, document the adaptation and keep the original operation reachable through a contextual page/layer.

The LXR upstream reference remains pinned at `SonicPotions/LXR@dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`. The original front-panel source is a behavioral/reference source, not code to transplant wholesale: its AVR LCD, encoder and button hardware differs from FM-1.

## Existing FM-1 foundation confirmed in Felucca

Source review on branch `lxr-v1-fm1`:

- `firmware/src/felucca.c` already includes the FM-1 HAL, `panel.c`, `ui.c`, `ui_draw.c`, `ui_input.c`, and `ui_layer.c` in one application build.
- `firmware/src/main.c` initializes `fm1_input_init()`, ADC, `panel_init()`, then runs the existing `ui_input()`, `ui_leds()`, and `ui_draw()` loop. The input scan is already serviced by the existing TIMER5 path.
- `firmware/src/panel.c` already defines the 12 labeled buttons plus OCT−/OCT+, and seven encoder roles: SELECT, ALGORITHM, PRESETS, and KNOB 1–4. It also has hardware calibration and direction correction.
- `firmware/src/ui_input.c` already handles encoder detents, button gestures/layers, OCT context actions, key-grid input, and LED feedback.
- `firmware/src/ui_draw.c` and `ui_graph.c` provide the existing display composition and graph/page rendering.
- `firmware/src/audio.c` already has the LXR render boundary behind the LXR build option. The UI integration must not create a second audio path or call DSP rendering from the UI loop.

These are source-level findings. They do not mean that the LXR UI is already connected.

## Original LXR behavior to preserve

Reference files include:

- `front/LxrAvr/Menu/menu.h`: original page families, parameter naming, and page data model.
- `front/LxrAvr/Menu/Cc2Text.c`: the ordered, per-voice parameter target catalog used by the original front panel and automation selection.
- `mainboard/LxrStm32/src/MIDI/ParameterArray.h/.c`: canonical parameter IDs, storage types and special parameter bindings.
- `mainboard/LxrStm32/src/MIDI/MidiParser.c`: original CC/CC2 parameter dispatch and parameter-specific side effects.
- `mainboard/LxrStm32/src/Sequencer/sequencer.h/.c`: seven sequencer tracks, eight patterns, 128 substeps per track, pattern/length/rotation and playback behavior.

The UI parameter catalog must be generated/checked against the pinned original parameter IDs. Display labels and units may be FM-1-friendly, but the underlying parameter identity and value conversion must remain source-derived. Do not infer that every entry in the original automation target list is a functional CC target; the existing automation audit records original parser exceptions.

## FM-1 control responsibilities

| Existing control role | LXR adaptation target |
|---|---|
| KNOB 1–4 | Edit the four visible parameter cards on the current LXR page; preserve original value conversion and bounds. |
| ALGORITHM encoder | Select the active LXR voice/track context, unless a contextual page explicitly owns it. |
| PRESETS encoder | Browse/load the selected LXR sound or kit resource only after its storage model is implemented; never silently invoke Felucca preset loading for an LXR page. |
| SELECT encoder | Global tempo in the transport context; otherwise contextual selection such as page, pattern or list cursor. |
| 12 labeled buttons | Reuse existing physical event/layer handling; assign LXR page, edit, sequence, transport, save and performance actions contextually without duplicating the scanner. |
| OCT− / OCT+ | Use the base firmware's contextual back/confirm/action semantics where appropriate; expose LXR-specific previous/next or octave actions only where the original behavior calls for them. |
| Note/step keys | Reuse the existing key matrix and key-edge events. A direct 16-step view and eight substeps per main step must remain accessible without reducing the underlying 128-substep sequence. |
| LEDs | Reuse the existing LED compositor and calibrated panel map for active voice, transport, selected step, mute/record and page/layer feedback. |
| LCD | Reuse the current renderer and text/graph primitives; add LXR page models rather than a second display driver. |

The seven encoder roles are software roles already declared by the base firmware; the physical calibration table is authoritative for which matrix encoder supplies each role. Do not assume an unverified left/right physical arrangement or hard-code matrix IDs into LXR code.

## Proposed page model

1. **Voice pages:** six original LXR voices, selected through the existing ALGORITHM/track-selection role. Four knobs show the most relevant parameters for the selected page. Additional parameter groups remain reachable through page navigation.
2. **Voice parameter groups:** oscillator, envelope, modulation/FM, transient, filter, LFO, and mix. Use the original per-voice parameter catalog and omit controls that do not apply to a given voice rather than displaying fake or inert controls.
3. **Mixer:** six voice levels, pan/routing and master balance using the original mixer controls where implemented. Keep mixer edits separate from the DSP audio render interrupt.
4. **Sequencer:** direct main-step access, selected-track editing, pattern selection, length/rotation, probability, note/velocity, rolls and both automation lanes. Substep editing exposes all eight subdivisions per main step.
5. **Global/performance:** tempo, shuffle/sync, pattern behavior, MIDI channel/routing and performance controls only where the corresponding FM-1 adapter exists.
6. **System/navigation:** preserve base firmware calibration, update/recovery, project safety and hardware settings; LXR mode must not strand the user outside these facilities.

This is a functional architecture, not a claim that these pages are implemented yet. Exact button gestures and key-grid allocation will be finalized after the original LXR page/action flow and the FM-1 key matrix are cross-checked together.

## Integration and safety rules

- Keep all panel scanning, edge detection, encoder acceleration/direction, calibration and LED timing in the existing FM-1 base.
- Add an LXR UI adapter that consumes normalized panel events and emits LXR parameter/sequence operations. Do not access raw hardware registers from the LXR UI adapter.
- Keep UI state separate from audio ISR state. Use bounded parameter/event handoff and the existing DSP/sequencer runtime boundaries.
- Use source-derived parameter descriptors: original ID, label, unit, min/max, enum names, scaling/conversion, and supported setter. Unsupported parameters must be visibly unavailable or omitted, never silently mapped to a different control.
- Do not overload existing Felucca engine parameter arrays with LXR parameter IDs. LXR owns its own parameter model.
- Save/load behavior must be explicitly separated from Felucca project/preset storage until an LXR-compatible persistence format is implemented.
- Keep base firmware recovery, calibration and update paths intact.
- Test every input action at the event/adapter level, then test the full UI on target hardware. Host tests cannot prove physical encoder/button labeling or display readability.

## Implementation sequence

1. Finish and validate the DSP automation setter/backend and latest target build.
2. Audit the original LXR front-panel page/action flow and the full FM-1 panel/key/LED map. Record a concrete, non-conflicting control map.
3. Add the LXR UI state model and source-derived parameter descriptor table, with host tests for page/parameter selection and bounds.
4. Connect normalized FM-1 input events to LXR actions; test every button, encoder role, OCT gesture and key-grid operation.
5. Add LXR page rendering through the existing LCD/UI primitives and LED compositor.
6. Integrate sequencer editing/playback controls, including all 128 substeps and both automation lanes.
7. Verify target memory/timing, build a complete package, then perform physical FM-1 control/audio tests.

No interface feature is considered complete until its input, displayed value/state, underlying LXR operation, and feedback behavior all agree.
