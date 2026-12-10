#include <assert.h>
#include <string.h>
#include "../include/lxr_fm1_sequencer_edit.h"

static lxr_fm1_pattern_set_t patterns;

int main(void)
{
    lxr_fm1_step_t *step;

    memset(&patterns, 0, sizeof(patterns));

    assert(lxr_fm1_seq_toggle_step(&patterns, 0u, 0u, 127u));
    assert(lxr_fm1_seq_step_is_active(&patterns, 0u, 0u, 127u));
    assert(patterns.steps[0][0][127].volume == 0x80u);
    assert(lxr_fm1_seq_toggle_step(&patterns, 0u, 0u, 127u));
    assert(!lxr_fm1_seq_step_is_active(&patterns, 0u, 0u, 127u));
    assert(!lxr_fm1_seq_toggle_step(&patterns, 8u, 0u, 0u));
    assert(!lxr_fm1_seq_toggle_step(&patterns, 0u, 7u, 0u));
    assert(!lxr_fm1_seq_toggle_step(&patterns, 0u, 0u, 128u));

    assert(lxr_fm1_seq_toggle_main_step(&patterns, 0u, 6u, 15u));
    assert(lxr_fm1_seq_main_step_is_active(&patterns, 0u, 6u, 15u));
    assert(patterns.main_steps[0][6] == 0x8000u);
    assert(lxr_fm1_seq_toggle_main_step(&patterns, 0u, 6u, 15u));
    assert(!lxr_fm1_seq_main_step_is_active(&patterns, 0u, 6u, 15u));
    assert(!lxr_fm1_seq_toggle_main_step(&patterns, 0u, 6u, 16u));

    /* Original clear-track defaults: every first substep is active, main mask is off. */
    patterns.main_steps[2][3] = 0xffffu;
    patterns.length_rotate[2][3].value = 0xffu;
    assert(lxr_fm1_seq_clear_track(&patterns, 2u, 3u));
    assert(patterns.main_steps[2][3] == 0u);
    assert(patterns.length_rotate[2][3].value == 0u);
    for (unsigned i = 0u; i < LXR_SEQ_NUM_STEPS; ++i) {
        step = &patterns.steps[2][3][i];
        assert(step->note == LXR_SEQ_DEFAULT_NOTE);
        assert(step->probability == LXR_SEQ_DEFAULT_PROBABILITY);
        assert(step->param1_number == LXR_SEQ_NO_AUTOMATION);
        assert(step->param1_value == 0u);
        assert(step->param2_number == LXR_SEQ_NO_AUTOMATION);
        assert(step->param2_value == 0u);
        assert(lxr_fm1_step_volume(step) == LXR_SEQ_DEFAULT_VOLUME);
        assert(lxr_fm1_step_is_active(step) == ((i % 8u) == 0u));
    }
    assert(!lxr_fm1_seq_clear_track(&patterns, 0u, 7u));

    /* Clearing one automation lane must not touch the other lane or note data. */
    step = &patterns.steps[1][4][37];
    step->param1_number = 12u; step->param1_value = 91u;
    step->param2_number = 13u; step->param2_value = 92u;
    step->note = 44u; step->probability = 55u;
    assert(lxr_fm1_seq_clear_automation(&patterns, 1u, 4u, 0u));
    assert(step->param1_number == LXR_SEQ_NO_AUTOMATION && step->param1_value == 0u);
    assert(step->param2_number == 13u && step->param2_value == 92u);
    assert(step->note == 44u && step->probability == 55u);
    assert(lxr_fm1_seq_clear_automation(&patterns, 1u, 4u, 1u));
    assert(step->param2_number == LXR_SEQ_NO_AUTOMATION && step->param2_value == 0u);
    assert(!lxr_fm1_seq_clear_automation(&patterns, 1u, 4u, 2u));

    /* Track copy includes all 128 substeps, main mask and length/rotation byte. */
    step = &patterns.steps[3][1][111];
    step->volume = 0xd2u; step->probability = 17u; step->note = 88u;
    step->param1_number = 1u; step->param1_value = 2u;
    step->param2_number = 3u; step->param2_value = 4u;
    patterns.main_steps[3][1] = 0xa55au;
    patterns.length_rotate[3][1].value = 0x73u;
    assert(lxr_fm1_seq_copy_track(&patterns, 3u, 1u, 5u));
    assert(memcmp(&patterns.steps[3][1][111], &patterns.steps[3][5][111],
                  sizeof(lxr_fm1_step_t)) == 0);
    assert(patterns.main_steps[3][5] == 0xa55au);
    assert(patterns.length_rotate[3][5].value == 0x73u);
    assert(!lxr_fm1_seq_copy_track(&patterns, 3u, 7u, 0u));

    /* Pattern copy transfers track data but preserves destination PatternSetting. */
    patterns.settings[0].change_bar = 2u;
    patterns.settings[0].next_pattern = 7u;
    patterns.settings[6].change_bar = 4u;
    patterns.settings[6].next_pattern = 3u;
    assert(lxr_fm1_seq_copy_pattern(&patterns, 0u, 6u));
    assert(memcmp(&patterns.steps[0][1][111], &patterns.steps[6][1][111],
                  sizeof(lxr_fm1_step_t)) == 0);
    assert(patterns.main_steps[6][1] == patterns.main_steps[0][1]);
    assert(patterns.length_rotate[6][1].value == patterns.length_rotate[0][1].value);
    assert(patterns.settings[6].change_bar == 4u);
    assert(patterns.settings[6].next_pattern == 3u);
    assert(!lxr_fm1_seq_copy_pattern(&patterns, 8u, 0u));

    /* Clear pattern clears all seven tracks, but does not alter its pattern settings. */
    patterns.settings[7].change_bar = 5u;
    patterns.settings[7].next_pattern = 2u;
    assert(lxr_fm1_seq_clear_pattern(&patterns, 7u));
    for (unsigned track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track) {
        assert(patterns.main_steps[7][track] == 0u);
        assert(patterns.length_rotate[7][track].value == 0u);
        assert(lxr_fm1_step_is_active(&patterns.steps[7][track][0]));
        assert(!lxr_fm1_step_is_active(&patterns.steps[7][track][1]));
    }
    assert(patterns.settings[7].change_bar == 5u);
    assert(patterns.settings[7].next_pattern == 2u);
    assert(!lxr_fm1_seq_clear_pattern(&patterns, 8u));

    return 0;
}
