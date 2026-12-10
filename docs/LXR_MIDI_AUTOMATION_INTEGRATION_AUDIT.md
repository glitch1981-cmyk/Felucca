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
