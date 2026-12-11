/* Copyright 2013 Julian Schmidt. Derived from Sonic Potions LXR menuPages.h.
 * This source-derived page table is under the upstream LXR licence; see LICENSES/LXR.txt.
 * Upstream revision: dee49689f3f0cdf8f9b7b5e79628cfdca1b79394. */
#include "lxr_fm1_ui_pages.h"

#define PAGE(n, a, b, c, d, e, f, g, h) { (n), { (a), (b), (c), (d), (e), (f), (g), (h) } }
#define NONE PAR_NONE

#define CAT2_I(a, b) a##b
#define CAT2(a, b) CAT2_I(a, b)
#define CAT3_I(a, b, c) a##b##c
#define CAT3(a, b, c) CAT3_I(a, b, c)
#define VPAR(n, stem) CAT2(stem, n)
#define VPAR_U(n, stem) CAT3(stem, _, n)
#define TPAR(n, field) CAT3(PAR_TRANS, n, CAT2(_, field))

#define DRUM_VOICE(n) { \
    PAGE("OSC", VPAR(n, PAR_COARSE), VPAR(n, PAR_FINE), VPAR(n, PAR_OSC_WAVE_DRUM), NONE, NONE, NONE, NONE, NONE), \
    PAGE("AMP EG", VPAR(n, PAR_VELOA), VPAR(n, PAR_VELOD), VPAR(n, PAR_VOL_SLOPE), NONE, NONE, NONE, NONE, NONE), \
    PAGE("MOD", VPAR(n, PAR_MOD_EG), VPAR(n, PAR_PITCH_SLOPE), VPAR(n, PAR_MODAMNT), NONE, VPAR_U(n, PAR_VEL_DEST), VPAR_U(n, PAR_VELO_MOD_AMT), VPAR(n, PAR_VOLUME_MOD_ON_OFF), NONE), \
    PAGE("FM", VPAR(n, PAR_FMAMNT), VPAR(n, PAR_FM_FREQ), VPAR(n, PAR_MOD_WAVE_DRUM), VPAR_U(n, PAR_MIX_MOD), NONE, NONE, NONE, NONE), \
    PAGE("TRANSIENT", TPAR(n, WAVE), TPAR(n, VOL), TPAR(n, FREQ), NONE, NONE, NONE, NONE, NONE), \
    PAGE("FILTER", VPAR_U(n, PAR_FILTER_FREQ), VPAR_U(n, PAR_RESO), VPAR_U(n, PAR_FILTER_TYPE), VPAR_U(n, PAR_FILTER_DRIVE), NONE, NONE, NONE, NONE), \
    PAGE("LFO", VPAR(n, PAR_FREQ_LFO), VPAR(n, PAR_SYNC_LFO), VPAR(n, PAR_AMOUNT_LFO), VPAR(n, PAR_WAVE_LFO), VPAR(n, PAR_RETRIGGER_LFO), VPAR(n, PAR_OFFSET_LFO), VPAR(n, PAR_VOICE_LFO), VPAR(n, PAR_TARGET_LFO)), \
    PAGE("MIX", VPAR(n, PAR_VOL), VPAR(n, PAR_PAN), VPAR(n, PAR_VOICE_DECIMATION), VPAR(n, PAR_DRIVE), VPAR(n, PAR_AUDIO_OUT), PAR_TRACK_LENGTH, VPAR_U(n, PAR_MIDI_CHAN), VPAR(n, PAR_MIDI_NOTE)) \
}

#define SNARE_VOICE { \
    PAGE("OSC", PAR_COARSE4, PAR_FINE4, PAR_NOISE_FREQ1, PAR_MIX1, PAR_OSC_WAVE_SNARE, NONE, NONE, NONE), \
    PAGE("AMP EG", PAR_VELOA4, PAR_VELOD4, PAR_REPEAT4, PAR_VOL_SLOPE4, NONE, NONE, NONE, NONE), \
    PAGE("MOD", PAR_MOD_EG4, PAR_PITCH_SLOPE4, PAR_MODAMNT4, NONE, PAR_VEL_DEST_4, PAR_VELO_MOD_AMT_4, PAR_VOLUME_MOD_ON_OFF4, NONE), \
    PAGE("FM", NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE), \
    PAGE("TRANSIENT", PAR_TRANS4_WAVE, PAR_TRANS4_VOL, PAR_TRANS4_FREQ, NONE, NONE, NONE, NONE, NONE), \
    PAGE("FILTER", PAR_FILTER_FREQ_4, PAR_RESO_4, PAR_FILTER_TYPE_4, PAR_FILTER_DRIVE_4, NONE, NONE, NONE, NONE), \
    PAGE("LFO", PAR_FREQ_LFO4, PAR_SYNC_LFO4, PAR_AMOUNT_LFO4, PAR_WAVE_LFO4, PAR_RETRIGGER_LFO4, PAR_OFFSET_LFO4, PAR_VOICE_LFO4, PAR_TARGET_LFO4), \
    PAGE("MIX", PAR_VOL4, PAR_PAN4, PAR_VOICE_DECIMATION4, PAR_SNARE_DISTORTION, PAR_AUDIO_OUT4, PAR_TRACK_LENGTH, PAR_MIDI_CHAN_4, PAR_MIDI_NOTE4) \
}

#define CYMBAL_VOICE { \
    PAGE("OSC", PAR_COARSE5, PAR_FINE5, PAR_WAVE1_CYM, NONE, NONE, NONE, NONE, NONE), \
    PAGE("AMP EG", PAR_VELOA5, PAR_VELOD5, PAR_REPEAT5, PAR_VOL_SLOPE5, NONE, NONE, NONE, NONE), \
    PAGE("MOD", PAR_VEL_DEST_5, PAR_VELO_MOD_AMT_5, PAR_VOLUME_MOD_ON_OFF5, NONE, NONE, NONE, NONE, NONE), \
    PAGE("FM", PAR_MOD_OSC_F1_CYM, PAR_MOD_OSC_F2_CYM, PAR_MOD_OSC_GAIN1_CYM, PAR_MOD_OSC_GAIN2_CYM, PAR_WAVE2_CYM, PAR_WAVE3_CYM, NONE, NONE), \
    PAGE("TRANSIENT", PAR_TRANS5_WAVE, PAR_TRANS5_VOL, PAR_TRANS5_FREQ, NONE, NONE, NONE, NONE, NONE), \
    PAGE("FILTER", PAR_FILTER_FREQ_5, PAR_RESO_5, PAR_FILTER_TYPE_5, PAR_FILTER_DRIVE_5, NONE, NONE, NONE, NONE), \
    PAGE("LFO", PAR_FREQ_LFO5, PAR_SYNC_LFO5, PAR_AMOUNT_LFO5, PAR_WAVE_LFO5, PAR_RETRIGGER_LFO5, PAR_OFFSET_LFO5, PAR_VOICE_LFO5, PAR_TARGET_LFO5), \
    PAGE("MIX", PAR_VOL5, PAR_PAN5, PAR_VOICE_DECIMATION5, PAR_CYMBAL_DISTORTION, PAR_AUDIO_OUT5, PAR_TRACK_LENGTH, PAR_MIDI_CHAN_5, PAR_MIDI_NOTE5) \
}

#define HH_VOICE(decay, channel, note) { \
    PAGE("OSC", PAR_COARSE6, PAR_FINE6, PAR_WAVE1_HH, NONE, NONE, NONE, NONE, NONE), \
    PAGE("AMP EG", PAR_VELOA6, (decay), PAR_VOL_SLOPE6, NONE, NONE, NONE, NONE, NONE), \
    PAGE("MOD", PAR_VEL_DEST_6, PAR_VELO_MOD_AMT_6, PAR_VOLUME_MOD_ON_OFF6, NONE, NONE, NONE, NONE, NONE), \
    PAGE("FM", PAR_MOD_OSC_F1, PAR_MOD_OSC_F2, PAR_MOD_OSC_GAIN1, PAR_MOD_OSC_GAIN2, PAR_WAVE2_HH, PAR_WAVE3_HH, NONE, NONE), \
    PAGE("TRANSIENT", PAR_TRANS6_WAVE, PAR_TRANS6_VOL, PAR_TRANS6_FREQ, NONE, NONE, NONE, NONE, NONE), \
    PAGE("FILTER", PAR_FILTER_FREQ_6, PAR_RESO_6, PAR_FILTER_TYPE_6, PAR_FILTER_DRIVE_6, NONE, NONE, NONE, NONE), \
    PAGE("LFO", PAR_FREQ_LFO6, PAR_SYNC_LFO6, PAR_AMOUNT_LFO6, PAR_WAVE_LFO6, PAR_RETRIGGER_LFO6, PAR_OFFSET_LFO6, PAR_VOICE_LFO6, PAR_TARGET_LFO6), \
    PAGE("MIX", PAR_VOL6, PAR_PAN6, PAR_VOICE_DECIMATION6, PAR_HAT_DISTORTION, PAR_AUDIO_OUT6, PAR_TRACK_LENGTH, (channel), (note)) \
}

const lxr_fm1_ui_page_desc_t
lxr_fm1_ui_voice_pages[LXR_FM1_UI_TRACK_COUNT][LXR_FM1_UI_VOICE_PAGE_COUNT] = {
    DRUM_VOICE(1),
    DRUM_VOICE(2),
    DRUM_VOICE(3),
    SNARE_VOICE,
    CYMBAL_VOICE,
    HH_VOICE(PAR_VELOD6_CLOSED, PAR_MIDI_CHAN_6, PAR_MIDI_NOTE6),
    HH_VOICE(PAR_VELOD6_OPEN, PAR_MIDI_CHAN_7, PAR_MIDI_NOTE7)
};

const lxr_fm1_ui_page_desc_t lxr_fm1_ui_global_pages[2] = {
    PAGE("GLOBAL", PAR_BPM, PAR_QUANTISATION, PAR_MIDI_CHAN_GLOBAL,
         PAR_MIDI_FILT_TX, PAR_MIDI_FILT_RX, PAR_MIDI_ROUTING, PAR_FETCH, PAR_FOLLOW),
    PAGE("CLOCK", PAR_SCREENSAVER_ON_OFF, PAR_BAR_RESET_MODE,
         PAR_PRESCALER_CLOCK_IN, PAR_PRESCALER_CLOCK_OUT1,
         PAR_PRESCALER_CLOCK_OUT2, PAR_TRIG_GATE_MODE, NONE, NONE)
};

const lxr_fm1_ui_page_desc_t lxr_fm1_ui_performance_page =
    PAGE("PERFORMANCE", PAR_SHUFFLE, PAR_ROLL, PAR_MORPH,
         PAR_VOICE_DECIMATION_ALL, NONE, NONE, NONE, NONE);

const lxr_fm1_ui_page_desc_t lxr_fm1_ui_step_page =
    PAGE("STEP", PAR_STEP_VOLUME, PAR_STEP_NOTE, PAR_STEP_PROB, NONE,
         PAR_P1_DEST, PAR_P1_VAL, PAR_P2_DEST, PAR_P2_VAL);

const lxr_fm1_ui_page_desc_t lxr_fm1_ui_euclid_page =
    PAGE("EUCLID", PAR_EUKLID_LENGTH, PAR_EUKLID_STEPS,
         PAR_EUKLID_ROTATION, PAR_MORPH, PAR_ROLL, NONE, NONE, NONE);

const lxr_fm1_ui_page_desc_t lxr_fm1_ui_pattern_page =
    PAGE("PATTERN", PAR_PATTERN_BEAT, PAR_PATTERN_NEXT,
         NONE, NONE, NONE, NONE, NONE, NONE);

const lxr_fm1_ui_page_desc_t lxr_fm1_ui_recording_page =
    PAGE("RECORDING", PAR_AUTOM_TRACK, PAR_QUANTISATION,
         NONE, NONE, NONE, NONE, NONE, NONE);

const lxr_fm1_ui_page_desc_t lxr_fm1_ui_som_page =
    PAGE("SOM", PAR_POS_X, PAR_POS_Y, PAR_SOM_FREQ, PAR_FLUX,
         NONE, NONE, NONE, NONE);

const lxr_fm1_ui_page_desc_t *
lxr_fm1_ui_voice_page(uint8_t track, uint8_t page)
{
    if (track >= LXR_FM1_UI_TRACK_COUNT || page >= LXR_FM1_UI_VOICE_PAGE_COUNT)
        return 0;
    return &lxr_fm1_ui_voice_pages[track][page];
}

uint16_t lxr_fm1_ui_page_parameter(const lxr_fm1_ui_page_desc_t *page,
                                   uint8_t slot)
{
    if (!page || slot >= LXR_FM1_UI_PAGE_PARAM_SLOTS)
        return PAR_NONE;
    return page->param[slot];
}

uint8_t lxr_fm1_ui_page_parameter_count(const lxr_fm1_ui_page_desc_t *page)
{
    uint8_t i, count = 0;
    if (!page)
        return 0;
    for (i = 0; i < LXR_FM1_UI_PAGE_PARAM_SLOTS; i++)
        if (page->param[i] != PAR_NONE)
            count++;
    return count;
}


uint16_t lxr_fm1_ui_page_knob_parameter(const lxr_fm1_ui_page_desc_t *page,
                                        uint8_t bank,
                                        uint8_t knob)
{
    if (page == 0 || bank > 1u || knob >= 4u)
        return PAR_NONE;
    return page->param[(uint8_t)(bank * 4u + knob)];
}

