#include <assert.h>
#include <string.h>
#include "../include/lxr_fm1_sequencer_playback.h"

static lxr_fm1_pattern_set_t patterns;
static uint32_t random_values[32];
static uint8_t random_count;

static uint32_t next_random(void *context)
{
    (void)context;
    return random_values[random_count++];
}

int main(void)
{
    lxr_fm1_seq_playback_t state;
    lxr_fm1_seq_trigger_event_t events[LXR_SEQ_MAX_STEP_EVENTS];
    uint8_t event_count;
    uint8_t boundary;
    uint8_t pattern_changed;
    lxr_fm1_step_t *step;

    memset(&patterns, 0, sizeof(patterns));
    memset(&state, 0, sizeof(state));
    memset(random_values, 0, sizeof(random_values));
    random_count = 0u;

    /* Main track and second track have independent active main-step masks. */
    patterns.main_steps[0][0] = 0x0003u;
    patterns.main_steps[0][1] = 0x0001u;
    step = &patterns.steps[0][0][0];
    step->volume = (uint8_t)(LXR_SEQ_STEP_ACTIVE_MASK | 91u);
    step->probability = 127u;
    step->note = 60u;
    step->param1_number = 11u; step->param1_value = 22u;
    step->param2_number = 33u; step->param2_value = 44u;

    step = &patterns.steps[0][1][0];
    step->volume = (uint8_t)(LXR_SEQ_STEP_ACTIVE_MASK | 72u);
    step->probability = 127u;
    step->note = 48u;

    assert(lxr_fm1_seq_playback_init(&state, &patterns, 0u));
    assert(state.step_index[0] == 0xffu);
    assert(lxr_fm1_seq_playback_set_running(&state, &patterns, 1u));
    assert(state.running == 1u);

    /* The first advance wraps the -1 sentinel to step 0 and matches LXR. */
    assert(lxr_fm1_seq_playback_advance(&state, &patterns, 0, next_random, 0,
                                        events, &event_count, &boundary, &pattern_changed));
    assert(boundary == 1u);
    assert(pattern_changed == 0u);
    assert(event_count == 2u);
    assert(random_count == 2u);
    assert(state.step_index[0] == 0u && state.step_index[1] == 0u);
    assert(events[0].track == 0u && events[0].substep == 0u);
    assert(events[0].volume == 91u && events[0].midi_velocity == 91u && events[0].note == 60u);
    assert(events[0].param1_number == 11u && events[0].param1_value == 22u);
    assert(events[0].param2_number == 33u && events[0].param2_value == 44u);
    assert(events[1].track == 1u && events[1].volume == 72u);

    /* No RNG refresh between substeps: the prior block value is reused. */
    step = &patterns.steps[0][0][1];
    step->volume = (uint8_t)(LXR_SEQ_STEP_ACTIVE_MASK | 80u);
    step->probability = 126u;
    step->note = 61u;
    state.random_value[0] = 127u;
    assert(lxr_fm1_seq_playback_advance(&state, &patterns, 0, next_random, 0,
                                        events, &event_count, &boundary, &pattern_changed));
    assert(state.step_index[0] == 1u);
    assert(event_count == 0u);
    assert(random_count == 2u);

    /* At substep 8 the next block's random value is refreshed once. */
    patterns.steps[0][0][8].volume = (uint8_t)(LXR_SEQ_STEP_ACTIVE_MASK | 66u);
    patterns.steps[0][0][8].probability = 0u;
    patterns.steps[0][0][8].note = 62u;
    random_values[2] = 0u;
    for (unsigned i = 0u; i < 7u; ++i) {
        assert(lxr_fm1_seq_playback_advance(&state, &patterns, 0, next_random, 0,
                                            events, &event_count, &boundary, &pattern_changed));
    }
    assert(state.step_index[0] == 8u);
    assert(random_count == 3u);
    assert(event_count == 1u);
    assert(events[0].track == 0u && events[0].substep == 8u);
    assert(events[0].volume == 66u && events[0].note == 62u);

    /* Muting suppresses ordinary step events while the track clock advances. */
    state.muted_tracks = 0x01u;
    patterns.steps[0][0][9].volume = (uint8_t)(LXR_SEQ_STEP_ACTIVE_MASK | 99u);
    patterns.steps[0][0][9].probability = 127u;
    assert(lxr_fm1_seq_playback_advance(&state, &patterns, 0, next_random, 0,
                                        events, &event_count, &boundary, &pattern_changed));
    assert(state.step_index[0] == 9u);
    assert(event_count == 0u);
    assert(random_count == 3u);

    /* Rotation sets each track's initial substep independently. */
    patterns.length_rotate[0][2].fields.length = 4u;
    patterns.length_rotate[0][2].fields.rotate = 3u;
    assert(lxr_fm1_seq_playback_init(&state, &patterns, 0u));
    assert(state.step_index[2] == 23u);
    assert(state.last_master_step[2] == 24u);

    /* Stop clears performance rotations on the active pattern, as upstream does. */
    assert(lxr_fm1_seq_playback_set_running(&state, &patterns, 0u));
    assert(patterns.length_rotate[0][2].fields.rotate == 0u);
    assert(state.step_index[2] == 0xffu);
    assert(lxr_fm1_seq_playback_advance(&state, &patterns, 0, next_random, 0,
                                        events, &event_count, &boundary, &pattern_changed));
    assert(event_count == 0u && boundary == 0u);

    assert(!lxr_fm1_seq_playback_init(&state, &patterns, 8u));
    assert(!lxr_fm1_seq_playback_set_next_pattern(&state, 8u));
    assert(!lxr_fm1_seq_playback_advance(0, &patterns, 0, next_random, 0,
                                         events, &event_count, &boundary, &pattern_changed));
    /* Auto pattern selection happens only at the master track's bar boundary. */
    memset(&patterns, 0, sizeof(patterns));
    memset(&state, 0, sizeof(state));
    memset(random_values, 0, sizeof(random_values));
    random_count = 0u;
    patterns.settings[0].change_bar = 0u;
    patterns.settings[0].next_pattern = 1u;
    patterns.main_steps[1][0] = 1u;
    patterns.steps[1][0][0].volume = (uint8_t)(LXR_SEQ_STEP_ACTIVE_MASK | 70u);
    patterns.steps[1][0][0].probability = 127u;
    patterns.steps[1][0][0].note = 70u;
    assert(lxr_fm1_seq_playback_init(&state, &patterns, 0u));
    assert(lxr_fm1_seq_playback_set_running(&state, &patterns, 1u));
    assert(lxr_fm1_seq_playback_advance(&state, &patterns, 0, next_random, 0,
                                        events, &event_count, &boundary, &pattern_changed));
    assert(boundary == 1u && pattern_changed == 1u);
    assert(state.active_pattern == 1u);
    assert(event_count == 1u && events[0].note == 70u);

    /* Manual selection is queued until the next bar and may reset the bar counter. */
    assert(lxr_fm1_seq_playback_set_next_pattern(&state, 2u));
    lxr_fm1_seq_playback_set_reset_bar_on_pattern_change(&state, 1u);
    for (unsigned i = 0u; i < 127u; ++i) {
        assert(lxr_fm1_seq_playback_advance(&state, &patterns, 0, next_random, 0,
                                            events, &event_count, &boundary, &pattern_changed));
        assert(pattern_changed == 0u);
    }
    assert(state.step_index[0] == 127u);
    assert(lxr_fm1_seq_playback_advance(&state, &patterns, 0, next_random, 0,
                                        events, &event_count, &boundary, &pattern_changed));
    assert(boundary == 1u && pattern_changed == 1u);
    assert(state.active_pattern == 2u);
    assert(state.bar_counter == 0u);

    /* Random-next uses the original modulo range: 8 -> random 0..1, 9 -> 0..2. */
    memset(&patterns, 0, sizeof(patterns));
    memset(&state, 0, sizeof(state));
    memset(random_values, 0, sizeof(random_values));
    random_count = 0u;
    patterns.settings[0].change_bar = 0u;
    patterns.settings[0].next_pattern = 8u;
    random_values[0] = 3u;
    assert(lxr_fm1_seq_playback_init(&state, &patterns, 0u));
    assert(lxr_fm1_seq_playback_set_running(&state, &patterns, 1u));
    assert(lxr_fm1_seq_playback_advance(&state, &patterns, 0, next_random, 0,
                                        events, &event_count, &boundary, &pattern_changed));
    assert(pattern_changed == 1u);
    assert(state.active_pattern == 1u);
    assert(random_count == 1u);

    /* Random-previous uses the full uint32_t RNG value, not its low byte. */
    memset(&patterns, 0, sizeof(patterns));
    memset(&state, 0, sizeof(state));
    memset(random_values, 0, sizeof(random_values));
    random_count = 0u;
    patterns.settings[0].change_bar = 0u;
    patterns.settings[0].next_pattern = 9u;
    random_values[0] = 256u;
    assert(lxr_fm1_seq_playback_init(&state, &patterns, 0u));
    assert(lxr_fm1_seq_playback_set_running(&state, &patterns, 1u));
    assert(lxr_fm1_seq_playback_advance(&state, &patterns, 0, next_random, 0,
                                        events, &event_count, &boundary, &pattern_changed));
    assert(pattern_changed == 1u);
    assert(state.active_pattern == 1u); /* 256 % 3 = 1; truncating to uint8_t would give 0. */
    assert(random_count == 1u);

    /* Original roll-rate UI mapping, including one-shot and 1/128. */
    {
        static const uint8_t expected_rates[14] = {
            255u, 128u, 64u, 43u, 32u, 50u, 16u,
            11u, 8u, 6u, 4u, 3u, 2u, 1u
        };
        for (uint8_t rate = 0u; rate < 14u; ++rate) {
            assert(lxr_fm1_seq_playback_set_roll_rate(&state, rate));
            assert(state.roll_rate == expected_rates[rate]);
        }
        assert(!lxr_fm1_seq_playback_set_roll_rate(&state, 14u));
    }

    /* One-shot is an immediate 100-velocity default-note trigger. */
    memset(&patterns, 0, sizeof(patterns));
    memset(&state, 0, sizeof(state));
    assert(lxr_fm1_seq_playback_init(&state, &patterns, 0u));
    assert(lxr_fm1_seq_playback_set_roll_rate(&state, 0u));
    patterns.steps[0][1][0].volume = 44u;
    patterns.steps[0][1][0].param1_number = 12u;
    patterns.steps[0][1][0].param1_value = 34u;
    assert(!lxr_fm1_seq_playback_set_roll(&state, &patterns, 1u, 1u, 0));
    assert((state.roll_state & 0x02u) == 0u);
    {
        lxr_fm1_seq_trigger_event_t immediate;
        assert(lxr_fm1_seq_playback_set_roll(&state, &patterns, 1u, 1u, &immediate));
        assert((state.roll_state & 0x02u) != 0u);
        assert(immediate.track == 1u && immediate.substep == 0u);
        assert(immediate.volume == LXR_SEQ_ROLL_VOLUME);
        assert(immediate.note == LXR_SEQ_DEFAULT_NOTE && immediate.is_roll == 1u);
        assert(immediate.midi_velocity == 44u);
        assert(immediate.param1_number == 12u && immediate.param1_value == 34u);
        assert(lxr_fm1_seq_playback_set_roll(&state, &patterns, 1u, 0u, 0));
        assert((state.roll_state & 0x02u) == 0u);
    }

    /* Repeating rolls trigger on their rate grid, even when the track is muted
       or its main-step mask is disabled. */
    memset(&patterns, 0, sizeof(patterns));
    memset(&state, 0, sizeof(state));
    memset(random_values, 0, sizeof(random_values));
    random_count = 0u;
    patterns.steps[0][0][0].volume = 35u;
    patterns.steps[0][0][0].note = 59u;
    patterns.steps[0][0][8].volume = 51u;
    patterns.steps[0][0][8].note = 67u;
    assert(lxr_fm1_seq_playback_init(&state, &patterns, 0u));
    assert(lxr_fm1_seq_playback_set_roll_rate(&state, 8u)); /* every 8 substeps */
    assert(lxr_fm1_seq_playback_set_roll(&state, &patterns, 0u, 1u, 0));
    assert(lxr_fm1_seq_playback_set_running(&state, &patterns, 1u));
    assert(lxr_fm1_seq_playback_advance(&state, &patterns, 0, next_random, 0,
                                        events, &event_count, &boundary, &pattern_changed));
    assert(event_count == 1u);
    assert(events[0].is_roll == 1u && events[0].volume == 100u);
    assert(events[0].note == 59u && events[0].substep == 0u && events[0].midi_velocity == 35u);
    state.muted_tracks = 0x01u;
    for (unsigned i = 0u; i < 8u; ++i) {
        assert(lxr_fm1_seq_playback_advance(&state, &patterns, 0, next_random, 0,
                                            events, &event_count, &boundary, &pattern_changed));
    }
    assert(state.step_index[0] == 8u);
    assert(event_count == 1u);
    assert(events[0].is_roll == 1u && events[0].volume == 100u);
    assert(events[0].note == 67u && events[0].substep == 8u && events[0].midi_velocity == 51u);
    assert(lxr_fm1_seq_playback_set_roll(&state, &patterns, 0u, 0u, 0));

    return 0;
}
