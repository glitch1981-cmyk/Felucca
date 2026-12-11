/* SPDX-License-Identifier: GPL-3.0-only
 * Supported CC/CC2 sound-target subset, copied semantically from the pinned
 * LXR midiParser_ccHandler() without importing its transport/UI branches.
 */
#include <stdint.h>
#include "ParameterArray.h"
#include "DrumVoice.h"
#include "Snare.h"
#include "CymbalVoice.h"
#include "HiHat.h"
#include "transientGenerator.h"
#include "modulationNode.h"
#include "lfo.h"
#include "MidiParser.h"
#include "lxr_fm1_dsp_automation.h"

extern uint8_t midiParser_originalCcValues[LXR_FM1_AUTOMATION_VALUE_COUNT];

static Lfo *lfo_for_voice(uint8_t voice)
{
    switch (voice) {
    case 0u: return &voiceArray[0].lfo;
    case 1u: return &voiceArray[1].lfo;
    case 2u: return &voiceArray[2].lfo;
    case 3u: return &snareVoice.lfo;
    case 4u: return &cymbalVoice.lfo;
    case 5u: return &hatVoice.lfo;
    default: return 0;
    }
}

static TransientGenerator *transient_for_voice(uint8_t voice)
{
    switch (voice) {
    case 0u: return &voiceArray[0].transGen;
    case 1u: return &voiceArray[1].transGen;
    case 2u: return &voiceArray[2].transGen;
    case 3u: return &snareVoice.transGen;
    case 4u: return &cymbalVoice.transGen;
    case 5u: return &hatVoice.transGen;
    default: return 0;
    }
}

static lxr_fm1_automation_bridge_t dsp_automation_bridge;

static uint8_t apply_lxr_parameter(uint16_t parameter, uint8_t value)
{
    switch (parameter) {
    /* Original direct waveform assignments. */
    case PAR_OSC_WAVE_DRUM1: voiceArray[0].osc.waveform = value; return 1u;
    case PAR_OSC_WAVE_DRUM2: voiceArray[1].osc.waveform = value; return 1u;
    case PAR_OSC_WAVE_DRUM3: voiceArray[2].osc.waveform = value; return 1u;
    case PAR_OSC_WAVE_SNARE: snareVoice.osc.waveform = value; return 1u;
    case PAR_WAVE1_CYM: cymbalVoice.osc.waveform = value; return 1u;
    case PAR_WAVE1_HH: hatVoice.osc.waveform = value; return 1u;
    case PAR_MOD_WAVE_DRUM1: voiceArray[0].modOsc.waveform = value; return 1u;
    case PAR_MOD_WAVE_DRUM2: voiceArray[1].modOsc.waveform = value; return 1u;
    case PAR_MOD_WAVE_DRUM3: voiceArray[2].modOsc.waveform = value; return 1u;
    case PAR_WAVE2_CYM: cymbalVoice.modOsc.waveform = value; return 1u;
    case PAR_WAVE3_CYM: cymbalVoice.modOsc2.waveform = value; return 1u;
    case PAR_WAVE2_HH: hatVoice.modOsc.waveform = value; return 1u;
    case PAR_WAVE3_HH: hatVoice.modOsc2.waveform = value; return 1u;

    /* Original direct normalized voice-level and FM-depth assignments. */
    case PAR_VOL1: voiceArray[0].vol = value / 127.0f; return 1u;
    case PAR_VOL2: voiceArray[1].vol = value / 127.0f; return 1u;
    case PAR_VOL3: voiceArray[2].vol = value / 127.0f; return 1u;
    case PAR_VOL4: snareVoice.vol = value / 127.0f; return 1u;
    case PAR_VOL5: cymbalVoice.vol = value / 127.0f; return 1u;
    case PAR_VOL6: hatVoice.vol = value / 127.0f; return 1u;
    case PAR_FMAMNT1: voiceArray[0].fmModAmount = value / 127.0f; return 1u;
    case PAR_FMAMNT2: voiceArray[1].fmModAmount = value / 127.0f; return 1u;
    case PAR_FMAMNT3: voiceArray[2].fmModAmount = value / 127.0f; return 1u;
    case PAR_MOD_OSC_GAIN1_CYM: cymbalVoice.fmModAmount1 = value / 127.0f; return 1u;
    case PAR_MOD_OSC_GAIN2_CYM: cymbalVoice.fmModAmount2 = value / 127.0f; return 1u;
    case PAR_MOD_OSC_GAIN1: hatVoice.fmModAmount1 = value / 127.0f; return 1u;
    case PAR_MOD_OSC_GAIN2: hatVoice.fmModAmount2 = value / 127.0f; return 1u;
    case PAR_MIX1: snareVoice.mix = value / 127.0f; return 1u;

    /* Original CC2 voice-mix and velocity-modulation assignments. */
    case PAR_MIX_MOD_1: voiceArray[0].mixOscs = value; return 1u;
    case PAR_MIX_MOD_2: voiceArray[1].mixOscs = value; return 1u;
    case PAR_MIX_MOD_3: voiceArray[2].mixOscs = value; return 1u;
    case PAR_VOLUME_MOD_ON_OFF1: voiceArray[0].volumeMod = value; return 1u;
    case PAR_VOLUME_MOD_ON_OFF2: voiceArray[1].volumeMod = value; return 1u;
    case PAR_VOLUME_MOD_ON_OFF3: voiceArray[2].volumeMod = value; return 1u;
    case PAR_VOLUME_MOD_ON_OFF4: snareVoice.volumeMod = value; return 1u;
    case PAR_VOLUME_MOD_ON_OFF5: cymbalVoice.volumeMod = value; return 1u;
    case PAR_VOLUME_MOD_ON_OFF6: hatVoice.volumeMod = value; return 1u;
    case PAR_VELO_MOD_AMT_1: velocityModulators[0].amount = value / 127.0f; return 1u;
    case PAR_VELO_MOD_AMT_2: velocityModulators[1].amount = value / 127.0f; return 1u;
    case PAR_VELO_MOD_AMT_3: velocityModulators[2].amount = value / 127.0f; return 1u;
    case PAR_VELO_MOD_AMT_4: velocityModulators[3].amount = value / 127.0f; return 1u;
    case PAR_VELO_MOD_AMT_5: velocityModulators[4].amount = value / 127.0f; return 1u;
    case PAR_VELO_MOD_AMT_6: velocityModulators[5].amount = value / 127.0f; return 1u;

    /* Original transient CC2 conversions and waveform setter. */
    case PAR_TRANS1_VOL: voiceArray[0].transGen.volume = value / 127.0f; return 1u;
    case PAR_TRANS2_VOL: voiceArray[1].transGen.volume = value / 127.0f; return 1u;
    case PAR_TRANS3_VOL: voiceArray[2].transGen.volume = value / 127.0f; return 1u;
    case PAR_TRANS4_VOL: snareVoice.transGen.volume = value / 127.0f; return 1u;
    case PAR_TRANS5_VOL: cymbalVoice.transGen.volume = value / 127.0f; return 1u;
    case PAR_TRANS6_VOL: hatVoice.transGen.volume = value / 127.0f; return 1u;

    case PAR_TRANS1_FREQ: voiceArray[0].transGen.pitch = 1.0f + ((value / 33.9f) - 0.75f); return 1u;
    case PAR_TRANS2_FREQ: voiceArray[1].transGen.pitch = 1.0f + ((value / 33.9f) - 0.75f); return 1u;
    case PAR_TRANS3_FREQ: voiceArray[2].transGen.pitch = 1.0f + ((value / 33.9f) - 0.75f); return 1u;
    case PAR_TRANS4_FREQ: snareVoice.transGen.pitch = 1.0f + ((value / 33.9f) - 0.75f); return 1u;
    case PAR_TRANS5_FREQ: cymbalVoice.transGen.pitch = 1.0f + ((value / 33.9f) - 0.75f); return 1u;
    case PAR_TRANS6_FREQ: hatVoice.transGen.pitch = 1.0f + ((value / 33.9f) - 0.75f); return 1u;

    case PAR_TRANS1_WAVE: transient_setWaveform(&voiceArray[0].transGen, value); return 1u;
    case PAR_TRANS2_WAVE: transient_setWaveform(&voiceArray[1].transGen, value); return 1u;
    case PAR_TRANS3_WAVE: transient_setWaveform(&voiceArray[2].transGen, value); return 1u;
    case PAR_TRANS4_WAVE: transient_setWaveform(&snareVoice.transGen, value); return 1u;
    case PAR_TRANS5_WAVE: transient_setWaveform(&cymbalVoice.transGen, value); return 1u;
    case PAR_TRANS6_WAVE: transient_setWaveform(&hatVoice.transGen, value); return 1u;

    /* Original LFO parameter paths. */
    case PAR_FREQ_LFO1: lfo_setFreq(&voiceArray[0].lfo, value); return 1u;
    case PAR_FREQ_LFO2: lfo_setFreq(&voiceArray[1].lfo, value); return 1u;
    case PAR_FREQ_LFO3: lfo_setFreq(&voiceArray[2].lfo, value); return 1u;
    case PAR_FREQ_LFO4: lfo_setFreq(&snareVoice.lfo, value); return 1u;
    case PAR_FREQ_LFO5: lfo_setFreq(&cymbalVoice.lfo, value); return 1u;
    case PAR_FREQ_LFO6: lfo_setFreq(&hatVoice.lfo, value); return 1u;
    case PAR_AMOUNT_LFO1: voiceArray[0].lfo.modTarget.amount = value / 127.0f; return 1u;
    case PAR_AMOUNT_LFO2: voiceArray[1].lfo.modTarget.amount = value / 127.0f; return 1u;
    case PAR_AMOUNT_LFO3: voiceArray[2].lfo.modTarget.amount = value / 127.0f; return 1u;
    case PAR_AMOUNT_LFO4: snareVoice.lfo.modTarget.amount = value / 127.0f; return 1u;
    case PAR_AMOUNT_LFO5: cymbalVoice.lfo.modTarget.amount = value / 127.0f; return 1u;
    case PAR_AMOUNT_LFO6: hatVoice.lfo.modTarget.amount = value / 127.0f; return 1u;

    /* The original CC2 handler writes note overrides directly. */
    case PAR_MIDI_NOTE1: midi_NoteOverride[0] = value; return 1u;
    case PAR_MIDI_NOTE2: midi_NoteOverride[1] = value; return 1u;
    case PAR_MIDI_NOTE3: midi_NoteOverride[2] = value; return 1u;
    case PAR_MIDI_NOTE4: midi_NoteOverride[3] = value; return 1u;
    case PAR_MIDI_NOTE5: midi_NoteOverride[4] = value; return 1u;
    case PAR_MIDI_NOTE6: midi_NoteOverride[5] = value; return 1u;

    default:
        break;
    }

    /* These indexed LFO targets share the same original struct fields. */
    if (parameter >= PAR_WAVE_LFO1 && parameter <= PAR_WAVE_LFO6) {
        Lfo *lfo = lfo_for_voice((uint8_t)(parameter - PAR_WAVE_LFO1));
        if (lfo != 0) { lfo->waveform = value; return 1u; }
    }
    if (parameter >= PAR_RETRIGGER_LFO1 && parameter <= PAR_RETRIGGER_LFO6) {
        Lfo *lfo = lfo_for_voice((uint8_t)(parameter - PAR_RETRIGGER_LFO1));
        if (lfo != 0) { lfo->retrigger = value; return 1u; }
    }
    if (parameter >= PAR_SYNC_LFO1 && parameter <= PAR_SYNC_LFO6) {
        Lfo *lfo = lfo_for_voice((uint8_t)(parameter - PAR_SYNC_LFO1));
        if (lfo != 0) { lfo_setSync(lfo, value); return 1u; }
    }
    if (parameter >= PAR_OFFSET_LFO1 && parameter <= PAR_OFFSET_LFO6) {
        Lfo *lfo = lfo_for_voice((uint8_t)(parameter - PAR_OFFSET_LFO1));
        if (lfo != 0) {
            /* Preserve the original 0..127 phase-span mapping while avoiding
               an out-of-range float-to-uint conversion at the 127 endpoint. */
            lfo->phaseOffset = value == 127u ? UINT32_MAX :
                (uint32_t)(((float)value / 127.0f) * 4294967295.0f);
            return 1u;
        }
    }
    if (parameter >= PAR_TRANS1_WAVE && parameter <= PAR_TRANS6_WAVE) {
        TransientGenerator *transient =
            transient_for_voice((uint8_t)(parameter - PAR_TRANS1_WAVE));
        if (transient != 0) { transient_setWaveform(transient, value); return 1u; }
    }
    return 0u;
}

static uint8_t automation_dispatch(void *context,
                                   const lxr_fm1_seq_automation_message_t *message,
                                   uint8_t value)
{
    uint16_t parameter;
    (void)context;
    if (message == 0)
        return 0u;
    if (message->status == LXR_SEQ_AUTOMATION_MIDI_CC)
        parameter = (uint16_t)message->data1 - 1u;
    else if (message->status == LXR_SEQ_AUTOMATION_MIDI_CC2)
        parameter = (uint16_t)message->data1 + 128u;
    else
        return 0u;
    return apply_lxr_parameter(parameter, value);
}

static void automation_notify(void *context, uint16_t parameter_number)
{
    (void)context;
    modNode_originalValueChanged(parameter_number);
}

void lxr_fm1_dsp_automation_init(lxr_fm1_automation_bridge_t *bridge)
{
    if (bridge == 0)
        return;
    bridge->original_cc_values = midiParser_originalCcValues;
    bridge->dispatch = automation_dispatch;
    bridge->notify = automation_notify;
    bridge->context = 0;
    dsp_automation_bridge = *bridge;
}

static lxr_fm1_automation_bridge_t *get_bridge(void)
{
    return &dsp_automation_bridge;
}

uint8_t lxr_fm1_dsp_automation_apply_callback(void *context,
                                              uint8_t track, uint8_t lane,
                                              uint8_t destination, uint8_t value)
{
    (void)context;
    return lxr_fm1_automation_bridge_apply(get_bridge(), track, lane,
                                            destination, value);
}

void lxr_fm1_dsp_automation_restore_callback(void *context,
                                              uint8_t track, uint8_t lane,
                                              uint8_t destination)
{
    (void)context;
    lxr_fm1_automation_bridge_restore(get_bridge(), track, lane, destination);
}
