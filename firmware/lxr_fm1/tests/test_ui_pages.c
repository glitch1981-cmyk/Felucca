/* Copyright 2013 Julian Schmidt. These assertions cover source-derived LXR
 * page mappings; see LICENSES/LXR.txt for the applicable upstream terms. */
#include <assert.h>
#include <stddef.h>
#include <string.h>
#include "lxr_fm1_ui_pages.h"

int main(void)
{
    uint8_t track, page;
    const lxr_fm1_ui_page_desc_t *p;

    for (track = 0; track < LXR_FM1_UI_TRACK_COUNT; track++) {
        for (page = 0; page < LXR_FM1_UI_VOICE_PAGE_COUNT; page++) {
            p = lxr_fm1_ui_voice_page(track, page);
            assert(p != NULL);
            assert(p->name != NULL);
        }
    }
    assert(lxr_fm1_ui_voice_page(7, 0) == NULL);
    assert(lxr_fm1_ui_voice_page(0, 8) == NULL);
    assert(lxr_fm1_ui_page_parameter(NULL, 0) == PAR_NONE);
    assert(lxr_fm1_ui_page_parameter(lxr_fm1_ui_voice_page(0, 0), 8) == PAR_NONE);

    /* The source has a blank FM page for the snare/clap voice. */
    p = lxr_fm1_ui_voice_page(3, LXR_FM1_UI_FM);
    assert(lxr_fm1_ui_page_parameter_count(p) == 0);

    /* Voice 6 and Voice 7 share the HH engine, but use distinct decay and
     * MIDI channel/note page entries in the original front-panel table. */
    assert(lxr_fm1_ui_voice_page(5, LXR_FM1_UI_AMP_ENV)->param[1] == PAR_VELOD6_CLOSED);
    assert(lxr_fm1_ui_voice_page(6, LXR_FM1_UI_AMP_ENV)->param[1] == PAR_VELOD6_OPEN);
    assert(lxr_fm1_ui_voice_page(5, LXR_FM1_UI_MIX)->param[6] == PAR_MIDI_CHAN_6);
    assert(lxr_fm1_ui_voice_page(6, LXR_FM1_UI_MIX)->param[6] == PAR_MIDI_CHAN_7);
    assert(lxr_fm1_ui_voice_page(6, LXR_FM1_UI_MIX)->param[7] == PAR_MIDI_NOTE7);

    /* Preserve the two four-control banks and intentional empty slots. */
    p = lxr_fm1_ui_voice_page(0, LXR_FM1_UI_MOD);
    assert(p->param[3] == PAR_NONE);
    assert(p->param[4] == PAR_VEL_DEST_1);
    assert(p->param[5] == PAR_VELO_MOD_AMT_1);
    assert(p->param[6] == PAR_VOLUME_MOD_ON_OFF1);

    /* Four main knobs address one four-slot bank at a time. */
    assert(lxr_fm1_ui_page_knob_parameter(p, 0u, 0u) == PAR_MOD_EG1);
    assert(lxr_fm1_ui_page_knob_parameter(p, 0u, 3u) == PAR_NONE);
    assert(lxr_fm1_ui_page_knob_parameter(p, 1u, 0u) == PAR_VEL_DEST_1);
    assert(lxr_fm1_ui_page_knob_parameter(p, 1u, 1u) == PAR_VELO_MOD_AMT_1);
    assert(lxr_fm1_ui_page_knob_parameter(p, 1u, 2u) == PAR_VOLUME_MOD_ON_OFF1);
    assert(lxr_fm1_ui_page_knob_parameter(p, 1u, 3u) == PAR_NONE);
    assert(lxr_fm1_ui_page_knob_parameter(p, 2u, 0u) == PAR_NONE);
    assert(lxr_fm1_ui_page_knob_parameter(p, 0u, 4u) == PAR_NONE);
    assert(lxr_fm1_ui_page_knob_parameter(NULL, 0u, 0u) == PAR_NONE);

    p = lxr_fm1_ui_voice_page(0, LXR_FM1_UI_OSC);
    assert(lxr_fm1_ui_page_knob_parameter(p, 0u, 0u) == PAR_COARSE1);
    assert(lxr_fm1_ui_page_knob_parameter(p, 0u, 1u) == PAR_FINE1);
    assert(lxr_fm1_ui_page_knob_parameter(p, 0u, 2u) == PAR_OSC_WAVE_DRUM1);

    assert(lxr_fm1_ui_page_knob_parameter(&lxr_fm1_ui_step_page, 1u, 0u) == PAR_P1_DEST);
    assert(lxr_fm1_ui_page_knob_parameter(&lxr_fm1_ui_step_page, 1u, 2u) == PAR_P2_DEST);

    assert(lxr_fm1_ui_global_pages[0].param[0] == PAR_BPM);
    assert(lxr_fm1_ui_global_pages[1].param[5] == PAR_TRIG_GATE_MODE);
    assert(lxr_fm1_ui_performance_page.param[0] == PAR_SHUFFLE);
    assert(lxr_fm1_ui_step_page.param[4] == PAR_P1_DEST);
    assert(lxr_fm1_ui_step_page.param[6] == PAR_P2_DEST);
    assert(lxr_fm1_ui_euclid_page.param[2] == PAR_EUKLID_ROTATION);
    assert(lxr_fm1_ui_pattern_page.param[1] == PAR_PATTERN_NEXT);
    assert(lxr_fm1_ui_recording_page.param[0] == PAR_AUTOM_TRACK);
    assert(lxr_fm1_ui_som_page.param[3] == PAR_FLUX);

    /* Display labels follow the original per-voice menuPages order, including
     * the snare-only OSC controls, cymbal/hat FM layout and blank slots. */
    assert(strcmp(lxr_fm1_ui_track_name(0u), "VOICE 1") == 0);
    assert(strcmp(lxr_fm1_ui_track_name(5u), "CLOSED HH") == 0);
    assert(strcmp(lxr_fm1_ui_track_name(6u), "OPEN HH") == 0);
    assert(strcmp(lxr_fm1_ui_track_name(7u), "") == 0);
    assert(strcmp(lxr_fm1_ui_live_parameter_label(0u), "LEVEL") == 0);
    assert(strcmp(lxr_fm1_ui_live_parameter_label(3u), "RESONANCE") == 0);
    assert(strcmp(lxr_fm1_ui_live_parameter_label(4u), "") == 0);
    assert(strcmp(lxr_fm1_ui_page_parameter_label(0u, LXR_FM1_UI_OSC, 0u), "Coarse") == 0);
    assert(strcmp(lxr_fm1_ui_page_parameter_label(3u, LXR_FM1_UI_OSC, 2u), "Noise") == 0);
    assert(strcmp(lxr_fm1_ui_page_parameter_label(3u, LXR_FM1_UI_OSC, 4u), "Waveform") == 0);
    assert(strcmp(lxr_fm1_ui_page_parameter_label(4u, LXR_FM1_UI_AMP_ENV, 2u), "Repeat") == 0);
    assert(strcmp(lxr_fm1_ui_page_parameter_label(4u, LXR_FM1_UI_FM, 0u), "Freq 1") == 0);
    assert(strcmp(lxr_fm1_ui_page_parameter_label(5u, LXR_FM1_UI_FM, 0u), "Freq 1") == 0);
    assert(strcmp(lxr_fm1_ui_page_parameter_label(3u, LXR_FM1_UI_FM, 0u), "") == 0);
    assert(strcmp(lxr_fm1_ui_page_parameter_label(0u, LXR_FM1_UI_MOD, 3u), "") == 0);
    assert(strcmp(lxr_fm1_ui_page_parameter_label(6u, LXR_FM1_UI_AMP_ENV, 1u), "Decay") == 0);
    assert(strcmp(lxr_fm1_ui_page_parameter_label(6u, LXR_FM1_UI_MIX, 6u), "MIDI Channel") == 0);
    assert(strcmp(lxr_fm1_ui_page_parameter_label(7u, 0u, 0u), "") == 0);

    return 0;
}
