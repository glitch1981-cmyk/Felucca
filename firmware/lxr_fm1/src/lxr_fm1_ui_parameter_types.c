/* Copyright 2013 Julian Schmidt. Derived from Sonic Potions LXR Menu/menu.c
 * and MenuText.h. See LICENSES/LXR.txt for the applicable upstream terms.
 * Upstream revision: dee49689f3f0cdf8f9b7b5e79628cfdca1b79394. */
#include "lxr_fm1_ui_parameter_types.h"
#include "lxr_fm1_ui_mod_targets.h"

static const uint8_t parameter_type_codes[LXR_FM1_UI_PARAMETER_COUNT] = {
    1u /* PAR_NONE */, 35u /* PAR_OSC_WAVE_DRUM1 / MENU_WAVEFORM */, 35u /* PAR_OSC_WAVE_DRUM2 / MENU_WAVEFORM */, 35u /* PAR_OSC_WAVE_DRUM3 / MENU_WAVEFORM */, 35u /* PAR_OSC_WAVE_SNARE / MENU_WAVEFORM */, 1u /* NRPN_DATA_ENTRY_COARSE */, 35u /* PAR_WAVE1_CYM / MENU_WAVEFORM */, 35u /* PAR_WAVE1_HH / MENU_WAVEFORM */, 1u /* PAR_COARSE1 */, 4u /* PAR_FINE1 */, 1u /* PAR_COARSE2 */, 4u /* PAR_FINE2 */,
    1u /* PAR_COARSE3 */, 4u /* PAR_FINE3 */, 1u /* PAR_COARSE4 */, 4u /* PAR_FINE4 */, 1u /* PAR_COARSE5 */, 4u /* PAR_FINE5 */, 1u /* PAR_COARSE6 */, 4u /* PAR_FINE6 */, 35u /* PAR_MOD_WAVE_DRUM1 / MENU_WAVEFORM */, 35u /* PAR_MOD_WAVE_DRUM2 / MENU_WAVEFORM */, 35u /* PAR_MOD_WAVE_DRUM3 / MENU_WAVEFORM */, 35u /* PAR_WAVE2_CYM / MENU_WAVEFORM */,
    35u /* PAR_WAVE3_CYM / MENU_WAVEFORM */, 35u /* PAR_WAVE2_HH / MENU_WAVEFORM */, 35u /* PAR_WAVE3_HH / MENU_WAVEFORM */, 1u /* PAR_NOISE_FREQ1 */, 1u /* PAR_MIX1 */, 1u /* PAR_MOD_OSC_F1_CYM */, 1u /* PAR_MOD_OSC_F2_CYM */, 1u /* PAR_MOD_OSC_GAIN1_CYM */, 1u /* PAR_MOD_OSC_GAIN2_CYM */, 1u /* PAR_MOD_OSC_F1 */, 1u /* PAR_MOD_OSC_F2 */, 1u /* PAR_MOD_OSC_GAIN1 */,
    1u /* PAR_MOD_OSC_GAIN2 */, 1u /* PAR_FILTER_FREQ_1 */, 1u /* PAR_FILTER_FREQ_2 */, 1u /* PAR_FILTER_FREQ_3 */, 1u /* PAR_FILTER_FREQ_4 */, 1u /* PAR_FILTER_FREQ_5 */, 1u /* PAR_FILTER_FREQ_6 */, 1u /* PAR_RESO_1 */, 1u /* PAR_RESO_2 */, 1u /* PAR_RESO_3 */, 1u /* PAR_RESO_4 */, 1u /* PAR_RESO_5 */,
    1u /* PAR_RESO_6 */, 1u /* PAR_VELOA1 */, 1u /* PAR_VELOD1 */, 1u /* PAR_VELOA2 */, 1u /* PAR_VELOD2 */, 1u /* PAR_VELOA3 */, 1u /* PAR_VELOD3 */, 1u /* PAR_VELOA4 */, 1u /* PAR_VELOD4 */, 1u /* PAR_VELOA5 */, 1u /* PAR_VELOD5 */, 1u /* PAR_VELOA6 */,
    1u /* PAR_VELOD6_CLOSED */, 1u /* PAR_VELOD6_OPEN */, 1u /* PAR_VOL_SLOPE1 */, 1u /* PAR_VOL_SLOPE2 */, 1u /* PAR_VOL_SLOPE3 */, 1u /* PAR_VOL_SLOPE4 */, 1u /* PAR_VOL_SLOPE5 */, 1u /* PAR_VOL_SLOPE6 */, 1u /* PAR_REPEAT4 */, 1u /* PAR_REPEAT5 */, 1u /* PAR_MOD_EG1 */, 1u /* PAR_MOD_EG2 */,
    1u /* PAR_MOD_EG3 */, 1u /* PAR_MOD_EG4 */, 1u /* PAR_MODAMNT1 */, 1u /* PAR_MODAMNT2 */, 1u /* PAR_MODAMNT3 */, 1u /* PAR_MODAMNT4 */, 1u /* PAR_PITCH_SLOPE1 */, 1u /* PAR_PITCH_SLOPE2 */, 1u /* PAR_PITCH_SLOPE3 */, 1u /* PAR_PITCH_SLOPE4 */, 1u /* PAR_FMAMNT1 */, 1u /* PAR_FM_FREQ1 */,
    1u /* PAR_FMAMNT2 */, 1u /* PAR_FM_FREQ2 */, 1u /* PAR_FMAMNT3 */, 1u /* PAR_FM_FREQ3 */, 1u /* PAR_VOL1 */, 1u /* PAR_VOL2 */, 1u /* PAR_VOL3 */, 1u /* PAR_VOL4 */, 1u /* PAR_VOL5 */, 1u /* PAR_VOL6 */, 4u /* PAR_PAN1 */, 4u /* PAR_PAN2 */,
    4u /* PAR_PAN3 */, 1u /* NRPN_FINE */, 1u /* NRPN_COARSE */, 4u /* PAR_PAN4 */, 4u /* PAR_PAN5 */, 4u /* PAR_PAN6 */, 1u /* PAR_DRIVE1 */, 1u /* PAR_DRIVE2 */, 1u /* PAR_DRIVE3 */, 1u /* PAR_SNARE_DISTORTION */, 1u /* PAR_CYMBAL_DISTORTION */, 1u /* PAR_HAT_DISTORTION */,
    1u /* PAR_VOICE_DECIMATION1 */, 1u /* PAR_VOICE_DECIMATION2 */, 1u /* PAR_VOICE_DECIMATION3 */, 1u /* PAR_VOICE_DECIMATION4 */, 1u /* PAR_VOICE_DECIMATION5 */, 1u /* PAR_VOICE_DECIMATION6 */, 1u /* PAR_VOICE_DECIMATION_ALL */, 1u /* PAR_FREQ_LFO1 */, 1u /* PAR_FREQ_LFO2 */, 1u /* PAR_FREQ_LFO3 */, 1u /* PAR_FREQ_LFO4 */, 1u /* PAR_FREQ_LFO5 */,
    1u /* PAR_FREQ_LFO6 */, 1u /* PAR_AMOUNT_LFO1 */, 1u /* PAR_AMOUNT_LFO2 */, 1u /* PAR_AMOUNT_LFO3 */, 1u /* PAR_AMOUNT_LFO4 */, 1u /* PAR_AMOUNT_LFO5 */, 1u /* PAR_AMOUNT_LFO6 */, 1u /* PAR_RESERVED4 */, 1u /* PAR_FILTER_DRIVE_1 */, 1u /* PAR_FILTER_DRIVE_2 */, 1u /* PAR_FILTER_DRIVE_3 */, 1u /* PAR_FILTER_DRIVE_4 */,
    1u /* PAR_FILTER_DRIVE_5 */, 1u /* PAR_FILTER_DRIVE_6 */, 7u /* PAR_MIX_MOD_1 */, 7u /* PAR_MIX_MOD_2 */, 7u /* PAR_MIX_MOD_3 */, 6u /* PAR_VOLUME_MOD_ON_OFF1 */, 6u /* PAR_VOLUME_MOD_ON_OFF2 */, 6u /* PAR_VOLUME_MOD_ON_OFF3 */, 6u /* PAR_VOLUME_MOD_ON_OFF4 */, 6u /* PAR_VOLUME_MOD_ON_OFF5 */, 6u /* PAR_VOLUME_MOD_ON_OFF6 */, 1u /* PAR_VELO_MOD_AMT_1 */,
    1u /* PAR_VELO_MOD_AMT_2 */, 1u /* PAR_VELO_MOD_AMT_3 */, 1u /* PAR_VELO_MOD_AMT_4 */, 1u /* PAR_VELO_MOD_AMT_5 */, 1u /* PAR_VELO_MOD_AMT_6 */, 9u /* PAR_VEL_DEST_1 */, 9u /* PAR_VEL_DEST_2 */, 9u /* PAR_VEL_DEST_3 */, 9u /* PAR_VEL_DEST_4 */, 9u /* PAR_VEL_DEST_5 */, 9u /* PAR_VEL_DEST_6 */, 99u /* PAR_WAVE_LFO1 / MENU_LFO_WAVES */,
    99u /* PAR_WAVE_LFO2 / MENU_LFO_WAVES */, 99u /* PAR_WAVE_LFO3 / MENU_LFO_WAVES */, 99u /* PAR_WAVE_LFO4 / MENU_LFO_WAVES */, 99u /* PAR_WAVE_LFO5 / MENU_LFO_WAVES */, 99u /* PAR_WAVE_LFO6 / MENU_LFO_WAVES */, 10u /* PAR_VOICE_LFO1 */, 10u /* PAR_VOICE_LFO2 */, 10u /* PAR_VOICE_LFO3 */, 10u /* PAR_VOICE_LFO4 */, 10u /* PAR_VOICE_LFO5 */, 10u /* PAR_VOICE_LFO6 */, 8u /* PAR_TARGET_LFO1 */,
    8u /* PAR_TARGET_LFO2 */, 8u /* PAR_TARGET_LFO3 */, 8u /* PAR_TARGET_LFO4 */, 8u /* PAR_TARGET_LFO5 */, 8u /* PAR_TARGET_LFO6 */, 115u /* PAR_RETRIGGER_LFO1 / MENU_RETRIGGER */, 115u /* PAR_RETRIGGER_LFO2 / MENU_RETRIGGER */, 115u /* PAR_RETRIGGER_LFO3 / MENU_RETRIGGER */, 115u /* PAR_RETRIGGER_LFO4 / MENU_RETRIGGER */, 115u /* PAR_RETRIGGER_LFO5 / MENU_RETRIGGER */, 115u /* PAR_RETRIGGER_LFO6 / MENU_RETRIGGER */, 83u /* PAR_SYNC_LFO1 / MENU_SYNC_RATES */,
    83u /* PAR_SYNC_LFO2 / MENU_SYNC_RATES */, 83u /* PAR_SYNC_LFO3 / MENU_SYNC_RATES */, 83u /* PAR_SYNC_LFO4 / MENU_SYNC_RATES */, 83u /* PAR_SYNC_LFO5 / MENU_SYNC_RATES */, 83u /* PAR_SYNC_LFO6 / MENU_SYNC_RATES */, 1u /* PAR_OFFSET_LFO1 */, 1u /* PAR_OFFSET_LFO2 */, 1u /* PAR_OFFSET_LFO3 */, 1u /* PAR_OFFSET_LFO4 */, 1u /* PAR_OFFSET_LFO5 */, 1u /* PAR_OFFSET_LFO6 */, 19u /* PAR_FILTER_TYPE_1 / MENU_FILTER */,
    19u /* PAR_FILTER_TYPE_2 / MENU_FILTER */, 19u /* PAR_FILTER_TYPE_3 / MENU_FILTER */, 19u /* PAR_FILTER_TYPE_4 / MENU_FILTER */, 19u /* PAR_FILTER_TYPE_5 / MENU_FILTER */, 19u /* PAR_FILTER_TYPE_6 / MENU_FILTER */, 1u /* PAR_TRANS1_VOL */, 1u /* PAR_TRANS2_VOL */, 1u /* PAR_TRANS3_VOL */, 1u /* PAR_TRANS4_VOL */, 1u /* PAR_TRANS5_VOL */, 1u /* PAR_TRANS6_VOL */, 163u /* PAR_TRANS1_WAVE / MENU_TRANS */,
    163u /* PAR_TRANS2_WAVE / MENU_TRANS */, 163u /* PAR_TRANS3_WAVE / MENU_TRANS */, 163u /* PAR_TRANS4_WAVE / MENU_TRANS */, 163u /* PAR_TRANS5_WAVE / MENU_TRANS */, 163u /* PAR_TRANS6_WAVE / MENU_TRANS */, 1u /* PAR_TRANS1_FREQ */, 1u /* PAR_TRANS2_FREQ */, 1u /* PAR_TRANS3_FREQ */, 1u /* PAR_TRANS4_FREQ */, 1u /* PAR_TRANS5_FREQ */, 1u /* PAR_TRANS6_FREQ */, 51u /* PAR_AUDIO_OUT1 / MENU_AUDIO_OUT */,
    51u /* PAR_AUDIO_OUT2 / MENU_AUDIO_OUT */, 51u /* PAR_AUDIO_OUT3 / MENU_AUDIO_OUT */, 51u /* PAR_AUDIO_OUT4 / MENU_AUDIO_OUT */, 51u /* PAR_AUDIO_OUT5 / MENU_AUDIO_OUT */, 51u /* PAR_AUDIO_OUT6 / MENU_AUDIO_OUT */, 13u /* PAR_MIDI_NOTE1 */, 13u /* PAR_MIDI_NOTE2 */, 13u /* PAR_MIDI_NOTE3 */, 13u /* PAR_MIDI_NOTE4 */, 13u /* PAR_MIDI_NOTE5 */, 13u /* PAR_MIDI_NOTE6 */, 13u /* PAR_MIDI_NOTE7 */,
    67u /* PAR_ROLL / MENU_ROLL_RATES */, 0u /* PAR_MORPH */, 1u /* PAR_ACTIVE_STEP */, 1u /* PAR_STEP_VOLUME */, 1u /* PAR_STEP_PROB */, 13u /* PAR_STEP_NOTE */, 5u /* PAR_EUKLID_LENGTH */, 5u /* PAR_EUKLID_STEPS */, 14u /* PAR_EUKLID_ROTATION */, 12u /* PAR_AUTOM_TRACK */, 11u /* PAR_P1_DEST */, 11u /* PAR_P2_DEST */,
    1u /* PAR_P1_VAL */, 1u /* PAR_P2_VAL */, 1u /* PAR_SHUFFLE */, 1u /* PAR_PATTERN_BEAT */, 131u /* PAR_PATTERN_NEXT / MENU_NEXT_PATTERN */, 5u /* PAR_TRACK_LENGTH */, 1u /* PAR_POS_X */, 1u /* PAR_POS_Y */, 1u /* PAR_FLUX */, 1u /* PAR_SOM_FREQ */, 5u /* PAR_TRACK_ROTATION */, 0u /* PAR_BPM */,
    5u /* PAR_MIDI_CHAN_1 */, 5u /* PAR_MIDI_CHAN_2 */, 5u /* PAR_MIDI_CHAN_3 */, 5u /* PAR_MIDI_CHAN_4 */, 5u /* PAR_MIDI_CHAN_5 */, 5u /* PAR_MIDI_CHAN_6 */, 6u /* PAR_FETCH */, 6u /* PAR_FOLLOW */, 147u /* PAR_QUANTISATION / MENU_SEQ_QUANT */, 6u /* PAR_SCREENSAVER_ON_OFF */, 179u /* PAR_MIDI_MODE / MENU_MIDI */, 5u /* PAR_MIDI_CHAN_7 */,
    195u /* PAR_MIDI_ROUTING / MENU_MIDI_ROUTING */, 211u /* PAR_MIDI_FILT_TX / MENU_MIDI_FILTERING */, 211u /* PAR_MIDI_FILT_RX / MENU_MIDI_FILTERING */, 227u /* PAR_PRESCALER_CLOCK_IN / MENU_PPQ */, 227u /* PAR_PRESCALER_CLOCK_OUT1 / MENU_PPQ */, 227u /* PAR_PRESCALER_CLOCK_OUT2 / MENU_PPQ */, 6u /* PAR_TRIGGER_GATE_MODE */, 6u /* PAR_BAR_RESET_MODE */, 5u /* PAR_MIDI_CHAN_GLOBAL */
};

/* First element at each original MenuText array is its entry count. */
static const uint8_t menu_entry_counts[15] = {
    0u, 8u, 6u, 6u, 14u, 12u, 8u, 7u, 15u, 5u, 14u, 2u, 6u, 16u, 5u
};

uint8_t lxr_fm1_ui_parameter_dtype(uint16_t parameter)
{
    if (parameter >= LXR_FM1_UI_PARAMETER_COUNT)
        return 0xffu;
    return parameter_type_codes[parameter];
}

uint8_t lxr_fm1_ui_parameter_adjust(uint16_t parameter,
                                    uint8_t current_value,
                                    int8_t delta,
                                    uint8_t target_voice,
                                    uint8_t *next_value)
{
    uint8_t code, type, menu_id, value;
    if (next_value == 0 || parameter >= LXR_FM1_UI_PARAMETER_COUNT)
        return 0u;

    code = parameter_type_codes[parameter];
    type = (uint8_t)(code & 0x0fu);
    menu_id = (uint8_t)(code >> 4);
    value = (uint8_t)(current_value + delta);

    switch (type) {
    case LXR_FM1_UI_DTYPE_0B127:
        if (value > 127u)
            value = 127u;
        break;
    case LXR_FM1_UI_DTYPE_MENU:
        if (menu_id >= 15u || menu_entry_counts[menu_id] == 0u)
            return 0u;
        /* MenuText stores an entry count, while the selector indexes from 0.
         * Clamp to count-1 to prevent the original AVR off-by-one from
         * indexing one past the final menu label on FM-1.
         */
        if (value >= menu_entry_counts[menu_id])
            value = (uint8_t)(menu_entry_counts[menu_id] - 1u);
        break;
    case LXR_FM1_UI_DTYPE_1B16:
        if (value > 16u)
            value = 16u;
        if (value < 1u)
            value = 1u;
        break;
    case LXR_FM1_UI_DTYPE_ON_OFF:
    case LXR_FM1_UI_DTYPE_MIX_FM:
    case LXR_FM1_UI_DTYPE_0B1:
        if (value > 1u)
            value = 1u;
        break;
    case LXR_FM1_UI_DTYPE_TARGET_SELECTION_LFO:
    case LXR_FM1_UI_DTYPE_TARGET_SELECTION_VELO:
        if (target_voice >= LXR_FM1_UI_MOD_TARGET_VOICE_COUNT)
            return 0u;
        value = lxr_fm1_ui_mod_target_clamp_index(target_voice, value, delta);
        break;
    case LXR_FM1_UI_DTYPE_VOICE_LFO:
        if (value > 6u)
            value = 6u;
        if (value < 1u)
            value = 1u;
        break;
    case LXR_FM1_UI_DTYPE_AUTOM_TARGET:
        if (value > 204u)
            value = 204u;
        break;
    case LXR_FM1_UI_DTYPE_0B15:
        if (value > 15u)
            value = 15u;
        break;
    default:
        /* Original LXR leaves 0B255, PM100, PM63 and NOTE_NAME unbounded
         * beyond the native uint8_t wrap. Preserve that behavior exactly.
         */
        break;
    }

    *next_value = value;
    return 1u;
}
