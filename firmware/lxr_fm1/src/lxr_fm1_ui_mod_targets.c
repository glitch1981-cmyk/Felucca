/* Copyright 2013 Julian Schmidt. Derived from Sonic Potions LXR Cc2Text.c.
 * See LICENSES/LXR.txt for the applicable upstream terms.
 * Upstream revision: dee49689f3f0cdf8f9b7b5e79628cfdca1b79394. */
#include "lxr_fm1_ui_mod_targets.h"

typedef struct {
    uint8_t start;
    uint8_t end;
} lxr_fm1_ui_mod_target_voice_range_t;

const lxr_fm1_ui_mod_target_t
lxr_fm1_ui_mod_targets[LXR_FM1_UI_MOD_TARGET_COUNT] = {
    { PAR_NONE, "TEXT_EMPTY" },
    { PAR_VOICE_DECIMATION_ALL, "TEXT_SAMPLE_RATE" },
    { PAR_COARSE1, "TEXT_COARSE" },
    { PAR_FINE1, "TEXT_FINE" },
    { PAR_OSC_WAVE_DRUM1, "TEXT_WAVEFORM" },
    { PAR_VELOA1, "TEXT_ATTACK" },
    { PAR_VELOD1, "TEXT_DECAY" },
    { PAR_VOL_SLOPE1, "TEXT_EG_SLOPE" },
    { PAR_MOD_EG1, "TEXT_PITCH_DECAY" },
    { PAR_PITCH_SLOPE1, "TEXT_EG_SLOPE" },
    { PAR_MODAMNT1, "TEXT_MOD_AMOUNT" },
    { PAR_VEL_DEST_1, "TEXT_VEL_DEST" },
    { PAR_VELO_MOD_AMT_1, "TEXT_VEL_AMT" },
    { PAR_VOLUME_MOD_ON_OFF1, "TEXT_VEL_MOD_VOL" },
    { PAR_FMAMNT1, "TEXT_FM_AMOUNT" },
    { PAR_FM_FREQ1, "TEXT_FM_FREQ" },
    { PAR_MOD_WAVE_DRUM1, "TEXT_WAVEFORM" },
    { PAR_MIX_MOD_1, "TEXT_MODE" },
    { PAR_TRANS1_WAVE, "TEXT_TRANSIENT_WAVE" },
    { PAR_TRANS1_VOL, "TEXT_TRANSIENT_VOLUME" },
    { PAR_TRANS1_FREQ, "TEXT_TRANSIENT_FREQ" },
    { PAR_FILTER_FREQ_1, "TEXT_FILTER_F" },
    { PAR_RESO_1, "TEXT_FILTER_RESO" },
    { PAR_FILTER_TYPE_1, "TEXT_FILTER_TYPE" },
    { PAR_FILTER_DRIVE_1, "TEXT_FILTER_DRIVE" },
    { PAR_FREQ_LFO1, "TEXT_FREQ_LFO" },
    { PAR_SYNC_LFO1, "TEXT_SYNC_LFO" },
    { PAR_AMOUNT_LFO1, "TEXT_MOD_LFO" },
    { PAR_WAVE_LFO1, "TEXT_WAVE_LFO" },
    { PAR_RETRIGGER_LFO1, "TEXT_RETRIGGER_LFO" },
    { PAR_OFFSET_LFO1, "TEXT_OFFSET_LFO" },
    { PAR_VOL1, "TEXT_VOLUME" },
    { PAR_PAN1, "TEXT_PAN" },
    { PAR_VOICE_DECIMATION1, "TEXT_SAMPLE_RATE" },
    { PAR_DRIVE1, "TEXT_DRIVE" },
    { PAR_MIDI_NOTE1, "TEXT_NOTE" },
    { PAR_COARSE2, "TEXT_COARSE" },
    { PAR_FINE2, "TEXT_FINE" },
    { PAR_OSC_WAVE_DRUM2, "TEXT_WAVEFORM" },
    { PAR_VELOA2, "TEXT_ATTACK" },
    { PAR_VELOD2, "TEXT_DECAY" },
    { PAR_VOL_SLOPE2, "TEXT_EG_SLOPE" },
    { PAR_MOD_EG2, "TEXT_PITCH_DECAY" },
    { PAR_PITCH_SLOPE2, "TEXT_EG_SLOPE" },
    { PAR_MODAMNT2, "TEXT_MOD_AMOUNT" },
    { PAR_VEL_DEST_2, "TEXT_VEL_DEST" },
    { PAR_VELO_MOD_AMT_2, "TEXT_VEL_AMT" },
    { PAR_VOLUME_MOD_ON_OFF2, "TEXT_VEL_MOD_VOL" },
    { PAR_FMAMNT2, "TEXT_FM_AMOUNT" },
    { PAR_FM_FREQ2, "TEXT_FM_FREQ" },
    { PAR_MOD_WAVE_DRUM2, "TEXT_WAVEFORM" },
    { PAR_MIX_MOD_2, "TEXT_MODE" },
    { PAR_TRANS2_WAVE, "TEXT_TRANSIENT_WAVE" },
    { PAR_TRANS2_VOL, "TEXT_TRANSIENT_VOLUME" },
    { PAR_TRANS2_FREQ, "TEXT_TRANSIENT_FREQ" },
    { PAR_FILTER_FREQ_2, "TEXT_FILTER_F" },
    { PAR_RESO_2, "TEXT_FILTER_RESO" },
    { PAR_FILTER_TYPE_2, "TEXT_FILTER_TYPE" },
    { PAR_FILTER_DRIVE_2, "TEXT_FILTER_DRIVE" },
    { PAR_FREQ_LFO2, "TEXT_FREQ_LFO" },
    { PAR_SYNC_LFO2, "TEXT_SYNC_LFO" },
    { PAR_AMOUNT_LFO2, "TEXT_MOD_LFO" },
    { PAR_WAVE_LFO2, "TEXT_WAVE_LFO" },
    { PAR_RETRIGGER_LFO2, "TEXT_RETRIGGER_LFO" },
    { PAR_OFFSET_LFO2, "TEXT_OFFSET_LFO" },
    { PAR_VOL2, "TEXT_VOLUME" },
    { PAR_PAN2, "TEXT_PAN" },
    { PAR_VOICE_DECIMATION2, "TEXT_SAMPLE_RATE" },
    { PAR_DRIVE2, "TEXT_DRIVE" },
    { PAR_MIDI_NOTE2, "TEXT_NOTE" },
    { PAR_COARSE3, "TEXT_COARSE" },
    { PAR_FINE3, "TEXT_FINE" },
    { PAR_OSC_WAVE_DRUM3, "TEXT_WAVEFORM" },
    { PAR_VELOA3, "TEXT_ATTACK" },
    { PAR_VELOD3, "TEXT_DECAY" },
    { PAR_VOL_SLOPE3, "TEXT_EG_SLOPE" },
    { PAR_MOD_EG3, "TEXT_PITCH_DECAY" },
    { PAR_PITCH_SLOPE3, "TEXT_EG_SLOPE" },
    { PAR_MODAMNT3, "TEXT_MOD_AMOUNT" },
    { PAR_VEL_DEST_3, "TEXT_VEL_DEST" },
    { PAR_VELO_MOD_AMT_3, "TEXT_VEL_AMT" },
    { PAR_VOLUME_MOD_ON_OFF3, "TEXT_VEL_MOD_VOL" },
    { PAR_FMAMNT3, "TEXT_FM_AMOUNT" },
    { PAR_FM_FREQ3, "TEXT_FM_FREQ" },
    { PAR_MOD_WAVE_DRUM3, "TEXT_WAVEFORM" },
    { PAR_MIX_MOD_3, "TEXT_MODE" },
    { PAR_TRANS3_WAVE, "TEXT_TRANSIENT_WAVE" },
    { PAR_TRANS3_VOL, "TEXT_TRANSIENT_VOLUME" },
    { PAR_TRANS3_FREQ, "TEXT_TRANSIENT_FREQ" },
    { PAR_FILTER_FREQ_3, "TEXT_FILTER_F" },
    { PAR_RESO_3, "TEXT_FILTER_RESO" },
    { PAR_FILTER_TYPE_3, "TEXT_FILTER_TYPE" },
    { PAR_FILTER_DRIVE_3, "TEXT_FILTER_DRIVE" },
    { PAR_FREQ_LFO3, "TEXT_FREQ_LFO" },
    { PAR_SYNC_LFO3, "TEXT_SYNC_LFO" },
    { PAR_AMOUNT_LFO3, "TEXT_MOD_LFO" },
    { PAR_WAVE_LFO3, "TEXT_WAVE_LFO" },
    { PAR_RETRIGGER_LFO3, "TEXT_RETRIGGER_LFO" },
    { PAR_OFFSET_LFO3, "TEXT_OFFSET_LFO" },
    { PAR_VOL3, "TEXT_VOLUME" },
    { PAR_PAN3, "TEXT_PAN" },
    { PAR_VOICE_DECIMATION3, "TEXT_SAMPLE_RATE" },
    { PAR_DRIVE3, "TEXT_DRIVE" },
    { PAR_MIDI_NOTE3, "TEXT_NOTE" },
    { PAR_COARSE4, "TEXT_COARSE" },
    { PAR_FINE4, "TEXT_FINE" },
    { PAR_NOISE_FREQ1, "TEXT_NOISE" },
    { PAR_MIX1, "TEXT_MIX" },
    { PAR_OSC_WAVE_SNARE, "TEXT_WAVEFORM" },
    { PAR_VELOA4, "TEXT_ATTACK" },
    { PAR_VELOD4, "TEXT_DECAY" },
    { PAR_REPEAT4, "TEXT_REPEAT" },
    { PAR_VOL_SLOPE4, "TEXT_EG_SLOPE" },
    { PAR_MOD_EG4, "TEXT_PITCH_DECAY" },
    { PAR_PITCH_SLOPE4, "TEXT_EG_SLOPE" },
    { PAR_MODAMNT4, "TEXT_MOD_AMOUNT" },
    { PAR_VEL_DEST_4, "TEXT_VEL_DEST" },
    { PAR_VELO_MOD_AMT_4, "TEXT_VEL_AMT" },
    { PAR_VOLUME_MOD_ON_OFF4, "TEXT_VEL_MOD_VOL" },
    { PAR_TRANS4_WAVE, "TEXT_TRANSIENT_WAVE" },
    { PAR_TRANS4_VOL, "TEXT_TRANSIENT_VOLUME" },
    { PAR_TRANS4_FREQ, "TEXT_TRANSIENT_FREQ" },
    { PAR_FILTER_FREQ_4, "TEXT_FILTER_F" },
    { PAR_RESO_4, "TEXT_FILTER_RESO" },
    { PAR_FILTER_TYPE_4, "TEXT_FILTER_TYPE" },
    { PAR_FILTER_DRIVE_4, "TEXT_FILTER_DRIVE" },
    { PAR_FREQ_LFO4, "TEXT_FREQ_LFO" },
    { PAR_SYNC_LFO4, "TEXT_SYNC_LFO" },
    { PAR_AMOUNT_LFO4, "TEXT_MOD_LFO" },
    { PAR_WAVE_LFO4, "TEXT_WAVE_LFO" },
    { PAR_RETRIGGER_LFO4, "TEXT_RETRIGGER_LFO" },
    { PAR_OFFSET_LFO4, "TEXT_OFFSET_LFO" },
    { PAR_VOL4, "TEXT_VOLUME" },
    { PAR_PAN4, "TEXT_PAN" },
    { PAR_VOICE_DECIMATION4, "TEXT_SAMPLE_RATE" },
    { PAR_SNARE_DISTORTION, "TEXT_DRIVE" },
    { PAR_MIDI_NOTE4, "TEXT_NOTE" },
    { PAR_COARSE5, "TEXT_COARSE" },
    { PAR_FINE5, "TEXT_FINE" },
    { PAR_WAVE1_CYM, "TEXT_WAVEFORM" },
    { PAR_VELOA5, "TEXT_ATTACK" },
    { PAR_VELOD5, "TEXT_DECAY" },
    { PAR_REPEAT5, "TEXT_REPEAT" },
    { PAR_VOL_SLOPE5, "TEXT_EG_SLOPE" },
    { PAR_VEL_DEST_5, "TEXT_VEL_DEST" },
    { PAR_VELO_MOD_AMT_5, "TEXT_VEL_AMT" },
    { PAR_VOLUME_MOD_ON_OFF5, "TEXT_VEL_MOD_VOL" },
    { PAR_MOD_OSC_F1_CYM, "TEXT_MOD_OSC1_FREQ" },
    { PAR_MOD_OSC_F2_CYM, "TEXT_MOD_OSC2_FREQ" },
    { PAR_MOD_OSC_GAIN1_CYM, "TEXT_MOD_OSC1_GAIN" },
    { PAR_MOD_OSC_GAIN2_CYM, "TEXT_MOD_OSC2_GAIN" },
    { PAR_WAVE2_CYM, "TEXT_WAVEFORM" },
    { PAR_WAVE3_CYM, "TEXT_WAVEFORM" },
    { PAR_TRANS5_WAVE, "TEXT_TRANSIENT_WAVE" },
    { PAR_TRANS5_VOL, "TEXT_TRANSIENT_VOLUME" },
    { PAR_TRANS5_FREQ, "TEXT_TRANSIENT_FREQ" },
    { PAR_FILTER_FREQ_5, "TEXT_FILTER_F" },
    { PAR_RESO_5, "TEXT_FILTER_RESO" },
    { PAR_FILTER_TYPE_5, "TEXT_FILTER_TYPE" },
    { PAR_FILTER_DRIVE_5, "TEXT_FILTER_DRIVE" },
    { PAR_FREQ_LFO5, "TEXT_FREQ_LFO" },
    { PAR_SYNC_LFO5, "TEXT_SYNC_LFO" },
    { PAR_AMOUNT_LFO5, "TEXT_MOD_LFO" },
    { PAR_WAVE_LFO5, "TEXT_WAVE_LFO" },
    { PAR_RETRIGGER_LFO5, "TEXT_RETRIGGER_LFO" },
    { PAR_OFFSET_LFO5, "TEXT_OFFSET_LFO" },
    { PAR_VOL5, "TEXT_VOLUME" },
    { PAR_PAN5, "TEXT_PAN" },
    { PAR_VOICE_DECIMATION5, "TEXT_SAMPLE_RATE" },
    { PAR_CYMBAL_DISTORTION, "TEXT_DRIVE" },
    { PAR_MIDI_NOTE5, "TEXT_NOTE" },
    { PAR_COARSE6, "TEXT_COARSE" },
    { PAR_FINE6, "TEXT_FINE" },
    { PAR_WAVE1_HH, "TEXT_WAVEFORM" },
    { PAR_VELOA6, "TEXT_ATTACK" },
    { PAR_VELOD6_CLOSED, "TEXT_DECAY_CLOSED" },
    { PAR_VELOD6_OPEN, "TEXT_DECAY_OPEN" },
    { PAR_VOL_SLOPE6, "TEXT_EG_SLOPE" },
    { PAR_VEL_DEST_6, "TEXT_VEL_DEST" },
    { PAR_VELO_MOD_AMT_6, "TEXT_VEL_AMT" },
    { PAR_VOLUME_MOD_ON_OFF6, "TEXT_VEL_MOD_VOL" },
    { PAR_MOD_OSC_F1, "TEXT_MOD_OSC1_FREQ" },
    { PAR_MOD_OSC_F2, "TEXT_MOD_OSC2_FREQ" },
    { PAR_MOD_OSC_GAIN1, "TEXT_MOD_OSC1_GAIN" },
    { PAR_MOD_OSC_GAIN2, "TEXT_MOD_OSC2_GAIN" },
    { PAR_WAVE2_HH, "TEXT_WAVEFORM" },
    { PAR_WAVE3_HH, "TEXT_WAVEFORM" },
    { PAR_TRANS6_WAVE, "TEXT_TRANSIENT_WAVE" },
    { PAR_TRANS6_VOL, "TEXT_TRANSIENT_VOLUME" },
    { PAR_TRANS6_FREQ, "TEXT_TRANSIENT_FREQ" },
    { PAR_FILTER_FREQ_6, "TEXT_FILTER_F" },
    { PAR_RESO_6, "TEXT_FILTER_RESO" },
    { PAR_FILTER_TYPE_6, "TEXT_FILTER_TYPE" },
    { PAR_FILTER_DRIVE_6, "TEXT_FILTER_DRIVE" },
    { PAR_FREQ_LFO6, "TEXT_FREQ_LFO" },
    { PAR_SYNC_LFO6, "TEXT_SYNC_LFO" },
    { PAR_AMOUNT_LFO6, "TEXT_MOD_LFO" },
    { PAR_WAVE_LFO6, "TEXT_WAVE_LFO" },
    { PAR_RETRIGGER_LFO6, "TEXT_RETRIGGER_LFO" },
    { PAR_OFFSET_LFO6, "TEXT_OFFSET_LFO" },
    { PAR_VOL6, "TEXT_VOLUME" },
    { PAR_PAN6, "TEXT_PAN" },
    { PAR_VOICE_DECIMATION6, "TEXT_SAMPLE_RATE" },
    { PAR_HAT_DISTORTION, "TEXT_DRIVE" },
    { PAR_MIDI_NOTE6, "TEXT_NOTE" }
};

static const lxr_fm1_ui_mod_target_voice_range_t voice_ranges[LXR_FM1_UI_MOD_TARGET_VOICE_COUNT] = {
    { 2u, 35u }, { 36u, 69u }, { 70u, 103u },
    { 104u, 136u }, { 137u, 170u }, { 171u, 204u }
};

static const uint8_t target_gap_map[LXR_FM1_UI_MOD_TARGET_GAP_COUNT] = {
    0x3fu, 0x3fu, 0x04u, 0x04u, 0x3fu, 0x3fu, 0x3fu, 0x01u, 0x06u, 0x3fu, 0x3cu, 0x3cu, 0x3cu, 0x3fu, 0x3fu, 0x3fu, 0x03u, 0x03u, 0x03u, 0x03u, 0x38u, 0x38u, 0x3bu, 0x03u, 0x38u, 0x3fu, 0x3fu, 0x3fu, 0x3fu, 0x3fu, 0x3fu, 0x3fu, 0x3fu, 0x3fu, 0x3fu, 0x3fu, 0x3fu, 0x3fu, 0x3fu, 0x3fu, 0x3fu, 0x3fu, 0x3fu
};

uint8_t lxr_fm1_ui_mod_target_count(void)
{
    return LXR_FM1_UI_MOD_TARGET_COUNT;
}

const lxr_fm1_ui_mod_target_t *lxr_fm1_ui_mod_target(uint8_t index)
{
    if (index >= LXR_FM1_UI_MOD_TARGET_COUNT)
        return 0;
    return &lxr_fm1_ui_mod_targets[index];
}

uint16_t lxr_fm1_ui_mod_target_parameter(uint8_t index)
{
    const lxr_fm1_ui_mod_target_t *target = lxr_fm1_ui_mod_target(index);
    return target ? target->parameter : PAR_NONE;
}

uint8_t lxr_fm1_ui_mod_target_index_for_parameter(uint16_t parameter)
{
    uint16_t i;
    for (i = 0; i < LXR_FM1_UI_MOD_TARGET_COUNT; i++)
        if (lxr_fm1_ui_mod_targets[i].parameter == parameter)
            return (uint8_t)i;
    return LXR_FM1_UI_MOD_TARGET_INVALID;
}

uint8_t lxr_fm1_ui_mod_target_voice(uint8_t index)
{
    uint8_t voice;
    if (index >= LXR_FM1_UI_MOD_TARGET_COUNT)
        return 0u;
    for (voice = 0; voice < LXR_FM1_UI_MOD_TARGET_VOICE_COUNT; voice++)
        if (index >= voice_ranges[voice].start && index <= voice_ranges[voice].end)
            return (uint8_t)(voice + 1u);
    return 0u;
}

/* Port of getModTargetGapIndex(): preserve the logical target category when
 * the selected LFO voice changes. Return 0xff for Off/global/invalid targets.
 */
uint8_t lxr_fm1_ui_mod_target_gap_index(uint8_t index)
{
    uint8_t voice = lxr_fm1_ui_mod_target_voice(index);
    uint8_t rebased, bit_offset, i, count = 0u;
    if (voice == 0u)
        return LXR_FM1_UI_MOD_TARGET_INVALID;
    rebased = (uint8_t)(index - voice_ranges[voice - 1u].start);
    bit_offset = (uint8_t)(6u - voice);
    for (i = 0; i < LXR_FM1_UI_MOD_TARGET_GAP_COUNT; i++) {
        if ((target_gap_map[i] >> bit_offset) & 1u) {
            if (count == rebased)
                return i;
            count++;
        }
    }
    return LXR_FM1_UI_MOD_TARGET_INVALID;
}

uint8_t lxr_fm1_ui_mod_target_clamp_index(uint8_t voice, uint8_t index,
                                             int8_t direction)
{
    if (voice >= LXR_FM1_UI_MOD_TARGET_VOICE_COUNT)
        return 0u;
    if (index < voice_ranges[voice].start)
        return direction < 0 ? 0u : voice_ranges[voice].start;
    if (index > voice_ranges[voice].end)
        return voice_ranges[voice].end;
    return index;
}

/* Port of getModTargetIdxFromGapIdx(): zero means Off/unavailable. */
uint8_t lxr_fm1_ui_mod_target_index_from_gap(uint8_t voice, uint8_t gap_index)
{
    uint8_t bit_offset, i, count = 0u;
    if (voice >= LXR_FM1_UI_MOD_TARGET_VOICE_COUNT ||
        gap_index == LXR_FM1_UI_MOD_TARGET_INVALID ||
        gap_index >= LXR_FM1_UI_MOD_TARGET_GAP_COUNT)
        return 0u;
    bit_offset = (uint8_t)(5u - voice);
    if (!((target_gap_map[gap_index] >> bit_offset) & 1u))
        return 0u;
    for (i = 0; i < gap_index; i++)
        if ((target_gap_map[i] >> bit_offset) & 1u)
            count++;
    return (uint8_t)(voice_ranges[voice].start + count);
}
