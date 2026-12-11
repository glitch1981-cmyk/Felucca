# Original LXR MIDI automation integration audit

**Audit date:** 2026-12-10  
**FM-1 branch:** `lxr-v1-fm1`  
**Pinned upstream:** `SonicPotions/LXR@dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`

## Result

The original `midiParser_ccHandler()` compiles for `pi32v2` and its function-section slice can be extracted, but it is **not a self-contained automation handler**. It must not yet be linked into the FM-1 image as-is, nor replaced with a generic parameter-array write.

The last target CI log (run [48624787024](https://github.com/glitch1981-cmyk/Felucca/actions/runs/48624787024), job `target-pi32v2`) reports these unresolved references from the isolated handler slice:

```
Cymbal_setPan
DecayEg_setDecay
DecayEg_setSlope
HiHat_setPan
SVF_directSetFilterValue
SVF_setDrive
SVF_setReso
Snare_setPan
cymbalVoice
frontParser_activeTrack
hatVoice
lfo_setFreq
lfo_setSync
mixer_audioRouting
mixer_decimation_rate
modNode_originalValueChanged
osc_recalcFreq
seq_addNote
seq_getExtSync
seq_isRunning
seq_isTrackMuted
seq_midiNoteOff
seq_recordAutomation
seq_sendMidiNoteOn
seq_setMute
seq_setNextPattern
seq_setRunning
seq_sync
setDistortionShape
setPan
slopeEg2_calcDecay
slopeEg2_setAttack
slopeEg2_setDecay
slopeEg2_setSlope
snareVoice
sync_midiStartStop
systick_ticks
transient_setWaveform
uart_sendFrontpanelByte
uart_sendMidi
usb_sendMidi
velocityModulators
voiceArray
voiceControl_noteOn
```

These are real link dependencies, not compile errors. They include both sound-engine state/setters and unrelated front-panel, sequencer, clock and MIDI-output services pulled in by other branches of the same parser function.

## Why a direct parameter-array setter is not equivalent

Upstream `ParameterArray.c:paramArray_setParameter()` performs a typed pointer write for ordinary entries (uint8, uint32, float and special-float). It does not reproduce all operations in `MidiParser.c:midiParser_ccHandler()`.

The original CC/CC2 handler also performs parameter-specific transformations and side effects, including:
- transient waveform selection and transient pitch/volume scaling;
- filter type and filter-drive handling through the filter API;
- LFO frequency/sync setters and modulation state;
- pan and envelope setter calls;
- mixer routing and voice-decimation state;
- MIDI note override and sequencer mute/record/transport paths;
- `modNode_originalValueChanged(paramNr)` after both CC and CC2 paths, including when `updateOriginalValue == 0`.

The modulation notification is required for velocity and six LFO target nodes to refresh their stored original values. The upstream implementation is in `modulationNode.c:modNode_originalValueChanged()`.

Therefore, a pointer-only bridge would silently skip behavior and is not acceptable as the production automation path.

## Exact restore behavior to preserve

From upstream `automationNode.c:autoNode_setDestination()`:
- If the destination changes and the previous destination is not `NO_AUTOMATION`, read `midiParser_originalCcValues[oldDestination]`.
- Re-encode the old destination as CC or CC2 and call `midiParser_ccHandler(msg, 0)` to restore the old value.
- Then store the new destination.
- Each lane has independent destination state; both lanes are processed in original order.

The stored destination conversion remains:
- 1–127: CC, `data1 = destination`, parser parameter index `data1 - 1`.
- 128–254: CC2, `data1 = destination - 128`, parser parameter index `data1 + 128`.
- 255: no automation.
- 0: invalid.

## Next implementation gate

1. Generate and test the exact automation-target whitelist from the pinned AVR `modTargets[]` table, including the resolved parameter IDs and the special CC2 targets.
2. Split the handler dependency audit by supported target group. Keep original sound setter semantics; do not pull in unrelated sequencer/front-panel/MIDI transport paths merely to automate a sound parameter.
3. Choose and implement a narrow FM-1 bridge that reproduces the original supported CC/CC2 behavior, including original-value storage and `modNode_originalValueChanged()`. Any omitted target must be rejected explicitly, not silently accepted.
4. Add tests for every whitelist entry, both lanes, old-target restore, value conversion, and special side effects.
5. Only then wire the callbacks into the live sequencer runtime and DSP state; run host GCC/Clang and pi32v2 CI.

## Verification boundary

- Verified: source compilation and extraction of the original parser function section for pi32v2.
- Verified: CI reports the unresolved dependency list above.
- Not verified: original parser slice linked into the FM-1 image.
- Not implemented: actual automation-to-DSP bridge and live sequencer callback connection.
- Hardware audio/control behavior remains untested; no physical FM-1 validation is claimed.

## Whitelisted target gate completed

The pinned AVR `modTargets[]` table was parsed with comments excluded and resolved against the pinned STM32 `ParamEnums`:
- 205 active UI entries including Off;
- 204 unique non-Off parameter IDs;
- stored destination whitelist: `2–5, 7–97, 100–160, 173–214, 221–226`.

The FM-1 encoder now enforces this whitelist before CC/CC2 encoding. The host test exhaustively checks all 256 possible stored values, including all accepted mappings and all rejected gaps. This closes the target-validation gate only; the parameter setter and restore bridge remain outstanding.


## Parameter-to-handler coverage audit — 2026-12-10

A second source-level pass compared every active modTargets[] parameter ID against both the pinned MidiMessages.h CC/CC2 enums and the actual midiParser_ccHandler() switch cases. The parameter IDs were evaluated from the pinned ParameterArray.h:ParamEnums; the front-panel destination conversion was applied before matching the MIDI message.

Findings:
- All 204 non-Off UI target IDs resolve to concrete original ParameterArray entries.
- 198 of those targets have an explicit corresponding CC/CC2 case in midiParser_ccHandler().
- Six PAR_VEL_DEST_1..6 targets (parameter IDs and stored destinations 149..154) are present in modTargets[], have TYPE_UINT8 pointers to velocityModulators[0..5].destination, and have CC2 enum values — but the original midiParser_ccHandler() has no CC2_VEL_DEST_1..6 cases. Its CC2 default branch does nothing for them. Therefore, the UI whitelist alone does not prove these six automation targets actually update the DSP state.
- The original front-panel configuration path for these six destinations is explicit: frontPanelParser.c, FRONT_CC_VELO_TARGET decodes the destination and calls modNode_setDestination(&velocityModulators[velModNr], value). This function resets modulation targets, restores the prior destination's original value, changes the destination, and captures the new original value.

FM-1 implementation decision:
- Do not emulate these six targets with a raw pointer write or a generic paramArray_setParameter() call. That would skip the original modNode_setDestination() state/restore behavior.
- The narrow FM-1 automation bridge should route PAR_VEL_DEST_1..6 through the same modNode_setDestination() semantics used by the original front-panel path, with tests for prior-target restoration and baseline capture.
- This is a source-identified gap in the original MIDI CC2 handler, not a newly introduced FM-1 regression. Preserve the original user-visible semantics rather than copying the handler's no-op behavior into the port.

Coverage count is source-derived and does not claim that the FM-1 automation-to-DSP bridge is implemented yet. The live bridge, original-value store, and physical-device behavior remain open verification items.


## 2026-12-10 supported-target dispatch decomposition

Re-read the pinned upstream implementations directly:
- `mainboard/LxrStm32/src/MIDI/MidiParser.c`, `midiParser_ccHandler()`;
- `mainboard/LxrStm32/src/MIDI/ParameterArray.c`, `paramArray_setParameter()` and `parameterArray_init()`;
- `mainboard/LxrStm32/src/DSPAudio/modulationNode.c`, `modNode_originalValueChanged()`, `modNode_resetTargets()`, and `modNode_setDestination()`;
- `mainboard/LxrStm32/src/DSPAudio/automationNode.c`, `autoNode_setDestination()` and `autoNode_updateValue()`.

### Wire and baseline invariants

- Stored automation destination 2..127 is an ordinary CC: `data1 = destination`, parser parameter index is `data1 - 1`. The original-value byte is stored/read at index `destination`.
- Stored destination 128..226 is CC2: `data1 = destination - 128`, parser parameter index is `data1 + 128`, which equals the stored destination. The original-value byte is stored/read at that same index.
- The original automation node reads `midiParser_originalCcValues[destination]` when restoring an old destination and calls the same `midiParser_ccHandler(msg, 0)` used for applying automation. Both CC and CC2 handler paths call `modNode_originalValueChanged(paramNr)` after their switch, even when `updateOriginalValue == 0`.
- `modNode_originalValueChanged()` refreshes the baseline of every velocity and LFO modulator currently targeting the changed parameter. This notification is not optional.
- `paramArray_setParameter()` is only a typed pointer restore primitive. It does not reproduce the CC handler's DSP conversions/setters and does not support `TYPE_SPECIAL_P` writes.

### Supported destination classes and original side effects

| Stored destination / original parameter class | Original behavior that must be retained |
|---|---|
| 2..5, 7 and 20..26 (waveform selectors) | Byte/enum writes to the corresponding oscillator waveform fields. |
| Coarse/fine oscillator and FM frequency targets | Update the correct 16-bit `midiFreq` half and call `osc_recalcFreq()`; never write `modNodeValue` as a substitute. |
| Filter cutoff/resonance, pan, drive | Preserve `valueShaperF2F`, `SVF_directSetFilterValue`, `SVF_setReso`, voice-specific pan functions, distortion shape and `SVF_setDrive` paths. |
| Envelope attack/decay/slope, pitch envelope and pitch-mod amount | Preserve `slopeEg2_setAttack/Decay/Slope`, `slopeEg2_calcDecay`, `DecayEg_setDecay/Slope`, and `calcPitchModAmount()`. |
| Voice volume, FM amounts, mix, volume-mod enable and velocity-mod amount | Preserve the source's normalized `value / 127.f` conversions and byte/boolean writes. |
| Decimation | Preserve `valueShaperI2F(value, -0.7f)` and the per-voice/all-voice destination indexing. |
| LFO frequency, amount, waveform, retrigger, sync and phase offset | Preserve `lfo_setFreq()`, `lfo_setSync()`, the correct LFO instance, and the 32-bit phase scaling. |
| Transient waveform, volume and pitch | Preserve `transient_setWaveform()`, normalized volume and the original pitch formula `1.f + ((value / 33.9f) - 0.75f)`. |
| MIDI note override 221..227 | Direct byte assignment to the selected voice's note-override slot. |

### Six velocity destination selectors are a separate protocol

- Stored destinations 149..154 correspond to `PAR_VEL_DEST_1..6`. The ordinary original CC2 switch has no cases for `CC2_VEL_DEST_1..6`; the switch default is a no-op.
- Their actual original front-panel path is the dedicated velocity-target message and `modNode_setDestination(&velocityModulators[index], target)`, not a raw parameter-array write.
- `modNode_setDestination()` first calls `modNode_resetTargets()`, restores the previous destination, changes the selected modulator's destination, and captures the new target's original value. This behavior must be retained if these six automation destinations are supported. Until the dedicated target-value decoding is source-verified and implemented, these six IDs must be rejected by the live bridge rather than silently accepted as working automation.

### Dependency boundary

The 45 undefined symbols from the isolated full parser function fall into two groups:
- **Needed by sound-target dispatch:** original voice state and sound setters, filter/envelope/LFO/oscillator/transient functions, mixer decimation state, velocity modulator state, and `modNode_originalValueChanged()`.
- **Pulled in by unrelated branches of the monolithic parser function:** sequencer transport/record/mute/pattern operations, front-panel UART, MIDI/USB routing, clock/MTC state, and note-trigger dispatch.

Do not satisfy the second group with empty stubs and then claim the full handler is integrated. The next implementation should extract a small, explicitly whitelisted sound-parameter dispatcher from the original CC/CC2 switch semantics, retain the real DSP calls and modulation notification, and exclude unrelated parser transport branches by construction.

### Current implementation boundary

The current `lxr_fm1_sequencer_automation_process()` remains an orchestration layer with injected `restore` and `apply` callbacks. It validates the whitelist and calls both lanes in order, but it does not itself read `midiParser_originalCcValues`, dispatch original DSP setters, or update modulation baselines. This must not be described as a completed automation-to-DSP bridge.


## Runtime target gate tightened — 2026-12-10

The source audit found that stored destinations 149–154 (`PAR_VEL_DEST_1..6`) are present in the AVR `modTargets[]` UI list but are not implemented by any case in the original `midiParser_ccHandler()` CC2 switch. Their functional path is the dedicated front-panel velocity-target message, which calls `modNode_setDestination()` and performs target reset, previous-target restore, and baseline capture.

The FM-1 sequencer automation encoder and event validator now reject 149–154 rather than accepting a target whose ordinary CC2 dispatch is a no-op. All other values continue to be checked against the source-derived target bitset. Tests explicitly cover rejection of all six IDs and atomic rejection when one automation lane contains such an ID.

This is a correctness guard, not completion of the DSP bridge: the automation callbacks are still externally supplied, and original DSP setters, original-value storage, and `modNode_originalValueChanged()` have not yet been connected to the live FM-1 runtime.


## FM-1 automation bridge contract added — 2026-12-11

Added `lxr_fm1_automation_bridge.c` as a narrow adapter between the existing two-lane automation-node state machine and a source-derived DSP dispatch callback. The bridge now owns the exact wire/index mechanics:

- CC destination `D`: wire `status=0xB0, data1=D`; original parser parameter number `D-1`; original-value slot `D`.
- CC2 destination `D`: wire `status=0xF4, data1=D-128`; original parser parameter number `D`; original-value slot `D`.
- Apply stores the incoming value in the original-value table, invokes the injected parameter-specific DSP dispatch, then notifies modulation with the original parser parameter number.
- Restore reads the saved value and follows the same dispatch + modulation-notification path without overwriting the saved baseline.
- Unsupported targets, including velocity selectors 149–154, are rejected before any callback.

The new host contract test covers CC and CC2 encoding/indexes, saved-value restore, baseline preservation, notification ordering/count, and unsupported-target rejection. The test is added to the GCC and Clang CI matrix.

**Boundary:** this is the tested bridge contract and callback plumbing, not yet the final DSP implementation. The injected dispatch callback still needs to be bound to the actual FM-1 LXR sound setters, and its modulation callback to the ported modulation node. The original monolithic `midiParser_ccHandler()` is deliberately not linked because it also pulls unrelated sequencer, front-panel, MIDI routing, and clock dependencies. No hardware test is claimed.


## FM-1 source-derived DSP automation subset — 2026-12-11

Added `lxr_fm1_dsp_automation.c` as a deliberately narrow dispatcher over the pinned original LXR voice state. It is compiled into the DSP relocatable-object closure and initialized from `lxr_fm1_dsp_init()`. The bridge now uses a status-returning DSP callback: an unsupported target is rejected before the original-value baseline is changed or modulation is notified.

The implemented source-derived subset currently covers:
- oscillator/modulator waveform assignments for the six LXR voices;
- voice volume, FM depths, snare mix, snare noise frequency, and the three drum voices' mix-osc switch;
- all six volume-modulation enables and velocity-modulation amounts;
- coarse/fine oscillator frequencies and recalculation for source-supported oscillator targets, voice pan, filter type/cutoff/resonance/drive, and distortion-shape controls;
- volume-envelope attack/decay/slope, pitch-envelope decay/slope, and pitch-modulation amount;
- all six voice-decimation values and the all-voices decimation slot;
- all six transient waveform, volume, and pitch parameters, including the original pitch formula;
- all six LFO frequency, amount, waveform, retrigger, sync, and phase-offset parameters;
- all seven MIDI note-override slots, and all six mixer audio-routing selectors.

The adapter calls original LXR setters where the source does (filter, envelope, distortion, transient, and LFO paths), preserves normalized 0..127 conversions and the original decimation/pitch mappings, and calls `modNode_originalValueChanged()` after a successful dispatch. Velocity target selectors 149–154 remain rejected. The monolithic MIDI parser remains excluded.

**Important limits:** this is a supported-target subset, not full coverage of the 198 UI automation targets. The original CC handler intentionally leaves the six voice-LFO enable/target selector CC2 cases as no-ops; sequencer mute selectors remain outside the DSP automation adapter. Other unsupported targets are rejected even if the generic destination encoder recognizes them. The sequencer runtime exposes callback injection; an application still needs to assign `lxr_fm1_dsp_automation_apply_callback` and `lxr_fm1_dsp_automation_restore_callback` in its dispatch ops. The current diagnostic app does not yet instantiate the sequencer runtime. CI has not yet run against this newest commit, and no physical FM-1 test is claimed.


## Sequencer runtime callback binding — 2026-12-11

The sequencer runtime now installs the DSP automation apply/restore callbacks automatically when the application does not supply overrides. This closes the previous gap where the DSP adapter existed but the runtime could silently receive null automation callbacks. Explicit callbacks remain injectable for host tests and alternate application integrations.

The runtime host test now verifies that default binding occurs, a triggered step invokes the apply callback, and resetting the track invokes the restore callback. This test uses test doubles for the DSP callbacks; it verifies runtime wiring, not actual DSP parameter mutation. The target DSP object is part of the pi32v2 relocatable link closure. This latest change has not yet been observed in a fresh CI run.


### Parameter-enum coverage cross-check

A source-level comparison against the pinned `ParameterArray.h` enum and `midiParser_ccHandler()` was repeated after adding `PAR_COARSE6`, `PAR_AUDIO_OUT1..6`, and `PAR_MIDI_NOTE7`. All sound/DSP-mutating parameter IDs in the original CC/CC2 handler now have an adapter path, including the indexed LFO ranges. The remaining enum entries are intentionally not treated as DSP setters:
- `PAR_VOICE_LFO1..6` and `PAR_TARGET_LFO1..6`: explicit no-op cases in the original CC2 parser.
- `PAR_VEL_DEST_1..6`: no CC2 parser cases; original front-panel target-selection protocol is separate and remains rejected.
- NRPN metadata, reserved entries, mod-wheel, and sequencer mute actions: not ordinary DSP sound setters; mute belongs to the sequencer control path.

This is source-enum coverage, not a successful compile or audio equivalence claim. The latest source changes still require a fresh pi32v2 build and device verification.


## Source re-check: parameter IDs vs MIDI baseline storage — 2026-12-11

Rechecked the exact pinned upstream commit `SonicPotions/LXR@dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`:

- `ParameterArray.h` resolves `PAR_MIDI_NOTE1 = 221`, `PAR_MIDI_NOTE7 = 227`, and `END_OF_SOUND_PARAMETERS = 228`. The sound-parameter ID range is therefore 0..227, requiring 228 entries in a parameter-indexed FM-1 adapter.
- `MidiParser.h` separately declares `midiParser_originalCcValues[0xff]`; the parser's saved-CC table is 255 bytes (indices 0..254), not 228 bytes.
- The original CC path saves at `paramNr + 1`; the original CC2 path saves at `paramNr`. Automation destinations use those same destination indexes when restoring values.
- The FM-1 port had conflated these two capacities: its bridge needs 228 parameter IDs, while its original-CC baseline storage must retain the upstream 255-byte capacity. The compatibility header and FM-1 storage definition are now aligned to the original 255-byte table; the bridge's 228-entry parameter count remains separate.
- The seventh MIDI note override (parameter 227) is a real original CC2 DSP target. It is not part of the current `modTargets[]` automation whitelist, whose highest supported stored destination is 226; it remains a valid DSP parameter but not an automation destination.

This corrects the earlier shorthand that described the saved-CC table as if it had the same size as the sound-parameter enum. Host and target CI must still confirm the implementation; no physical FM-1 test is claimed.
