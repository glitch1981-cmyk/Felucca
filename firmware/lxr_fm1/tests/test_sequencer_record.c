#include <assert.h>
#include <string.h>
#include "../include/lxr_fm1_sequencer_record.h"

static lxr_fm1_pattern_set_t patterns;

int main(void)
{
    lxr_fm1_seq_playback_t playback;
    lxr_fm1_step_t *step;

    memset(&patterns, 0, sizeof(patterns));
    memset(&playback, 0, sizeof(playback));
    playback.active_pattern = 0u;

    /* Exact nearest-step quantization, including half-up and wrap at 128. */
    assert(lxr_fm1_seq_quantize_step(127u, LXR_SEQ_QUANT_NONE) == 127u);
    assert(lxr_fm1_seq_quantize_step(7u, LXR_SEQ_QUANT_8) == 0u);
    assert(lxr_fm1_seq_quantize_step(8u, LXR_SEQ_QUANT_8) == 16u);
    assert(lxr_fm1_seq_quantize_step(9u, LXR_SEQ_QUANT_8) == 16u);
    assert(lxr_fm1_seq_quantize_step(4u, LXR_SEQ_QUANT_16) == 8u);
    assert(lxr_fm1_seq_quantize_step(2u, LXR_SEQ_QUANT_32) == 4u);
    assert(lxr_fm1_seq_quantize_step(1u, LXR_SEQ_QUANT_64) == 2u);
    assert(lxr_fm1_seq_quantize_step(127u, LXR_SEQ_QUANT_16) == 0u);
    assert(lxr_fm1_seq_quantize_step(128u, LXR_SEQ_QUANT_16) == 0xffu);

    /* Live note recording requires both transport and record mode. */
    assert(!lxr_fm1_seq_record_note(&patterns, &playback, 0u, 17u, 88u, 60u,
                                   LXR_SEQ_QUANT_NONE, 1u));
    playback.running = 1u;
    assert(!lxr_fm1_seq_record_note(&patterns, &playback, 0u, 17u, 88u, 60u,
                                   LXR_SEQ_QUANT_NONE, 0u));

    /* Recording into an inactive main step clears its default first substep. */
    patterns.steps[0][0][16].volume = (uint8_t)(LXR_SEQ_STEP_ACTIVE_MASK | 55u);
    assert(lxr_fm1_seq_record_note(&patterns, &playback, 0u, 17u, 88u, 60u,
                                   LXR_SEQ_QUANT_NONE, 1u));
    assert(!lxr_fm1_step_is_active(&patterns.steps[0][0][16]));
    step = &patterns.steps[0][0][17];
    assert(step->note == 60u && step->probability == 127u);
    assert(lxr_fm1_step_is_active(step) && lxr_fm1_step_volume(step) == 88u);
    assert((patterns.main_steps[0][0] & (1u << 2)) != 0u);

    /* If the main step is already active, its first substep is preserved. */
    patterns.steps[0][0][16].volume = (uint8_t)(LXR_SEQ_STEP_ACTIVE_MASK | 42u);
    assert(lxr_fm1_seq_record_note(&patterns, &playback, 0u, 18u, 70u, 61u,
                                   LXR_SEQ_QUANT_NONE, 1u));
    assert(lxr_fm1_step_is_active(&patterns.steps[0][0][16]));

    /* Quantization that wraps step 127 to zero follows the next-pattern setting. */
    patterns.settings[0].change_bar = 0u;
    patterns.settings[0].next_pattern = 1u;
    assert(lxr_fm1_seq_record_note(&patterns, &playback, 1u, 127u, 100u, 62u,
                                   LXR_SEQ_QUANT_16, 1u));
    assert(patterns.steps[1][1][0].note == 62u);
    assert(lxr_fm1_step_is_active(&patterns.steps[1][1][0]));
    assert(patterns.main_steps[1][1] == 1u);

    /* Random-next sentinels are rejected safely rather than indexing pattern 8/9. */
    patterns.settings[0].next_pattern = 8u;
    assert(!lxr_fm1_seq_record_note(&patterns, &playback, 2u, 127u, 100u, 63u,
                                   LXR_SEQ_QUANT_16, 1u));
    assert(patterns.main_steps[0][2] == 0u && patterns.main_steps[1][2] == 0u);

    /* Automation records only to active steps, unless a step is armed. */
    patterns.main_steps[0][3] = 1u;
    patterns.steps[0][3][0].volume = (uint8_t)(LXR_SEQ_STEP_ACTIVE_MASK | 50u);
    patterns.steps[0][3][0].param2_number = LXR_SEQ_NO_AUTOMATION;
    assert(lxr_fm1_seq_record_automation(&patterns, &playback, 3u, 0u, 12u, 77u,
                                         LXR_SEQ_QUANT_NONE, 1u, 0u, -1, -1));
    assert(patterns.steps[0][3][0].param1_number == 12u);
    assert(patterns.steps[0][3][0].param1_value == 77u);
    assert(patterns.steps[0][3][0].param2_number == LXR_SEQ_NO_AUTOMATION);
    assert(!lxr_fm1_seq_record_automation(&patterns, &playback, 3u, 1u, 13u, 78u,
                                          LXR_SEQ_QUANT_NONE, 1u, 0u, -1, -1));
    assert(lxr_fm1_seq_record_automation(&patterns, &playback, 0u, 0u, 9u, 88u,
                                         LXR_SEQ_QUANT_NONE, 0u, 1u, 2, 45));
    assert(patterns.steps[0][2][45].param2_number == 9u);
    assert(patterns.steps[0][2][45].param2_value == 88u);
    assert(!lxr_fm1_seq_record_automation(&patterns, &playback, 0u, 0u, 9u, 88u,
                                          LXR_SEQ_QUANT_NONE, 0u, 2u, -1, -1));

    /* Erasing a main step resets all eight substeps and restores only substep 0. */
    patterns.main_steps[4][5] = (uint16_t)(1u << 3);
    for (unsigned i = 24u; i < 32u; ++i) {
        patterns.steps[4][5][i].volume = (uint8_t)(LXR_SEQ_STEP_ACTIVE_MASK | 33u);
        patterns.steps[4][5][i].note = 99u;
        patterns.steps[4][5][i].param1_number = 1u;
        patterns.steps[4][5][i].param2_number = 2u;
    }
    assert(lxr_fm1_seq_erase_main_step(&patterns, 4u, 5u, 3u));
    assert((patterns.main_steps[4][5] & (1u << 3)) == 0u);
    for (unsigned i = 24u; i < 32u; ++i) {
        step = &patterns.steps[4][5][i];
        assert(step->note == LXR_SEQ_DEFAULT_NOTE);
        assert(step->probability == LXR_SEQ_DEFAULT_PROBABILITY);
        assert(step->param1_number == LXR_SEQ_NO_AUTOMATION && step->param1_value == 0u);
        assert(step->param2_number == LXR_SEQ_NO_AUTOMATION && step->param2_value == 0u);
        assert(lxr_fm1_step_volume(step) == LXR_SEQ_DEFAULT_VOLUME);
        assert(lxr_fm1_step_is_active(step) == (i == 24u));
    }
    assert(!lxr_fm1_seq_erase_main_step(&patterns, 4u, 5u, 16u));
    return 0;
}
