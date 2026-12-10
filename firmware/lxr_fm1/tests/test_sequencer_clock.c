#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../include/lxr_fm1_sequencer_clock.h"

static lxr_fm1_pattern_set_t patterns;

typedef struct {
    lxr_fm1_seq_playback_t *playback;
    const lxr_fm1_pattern_set_t *patterns;
    uint32_t steps;
    uint32_t midi_clocks;
} mock_t;

static void advance_step(void *context)
{
    mock_t *mock = (mock_t *)context;
    for (unsigned i = 0u; i < LXR_SEQ_NUM_TRACKS; ++i) {
        uint8_t index = (uint8_t)(mock->playback->step_index[i] + 1u);
        uint8_t length = (uint8_t)mock->patterns->length_rotate[mock->playback->active_pattern][i].fields.length;
        if (length == 0u)
            length = LXR_SEQ_MAIN_STEPS;
        if ((index / LXR_SEQ_SUBSTEPS) == length || (index & 0x7fu) == 0u)
            index = 0u;
        mock->playback->step_index[i] = index;
    }
    mock->playback->master_step_count++;
    mock->steps++;
}

static void send_midi_clock(void *context)
{
    mock_t *mock = (mock_t *)context;
    mock->midi_clocks++;
}

int main(void)
{
    lxr_fm1_seq_clock_t clock;
    lxr_fm1_seq_playback_t playback;
    mock_t mock;
    uint32_t now;

    memset(&patterns, 0, sizeof(patterns));
    memset(&playback, 0, sizeof(playback));
    memset(&mock, 0, sizeof(mock));
    mock.playback = &playback;
    mock.patterns = &patterns;
    playback.running = 1u;
    for (unsigned i = 0u; i < LXR_SEQ_NUM_TRACKS; ++i)
        playback.step_index[i] = 0xffu;

    fprintf(stderr, "clock-test: internal\n");
    assert(lxr_fm1_seq_clock_init(&clock));
    assert(clock.tempo == 120u && clock.delta_t == 0.0f);
    assert(!lxr_fm1_seq_clock_set_tempo(&clock, 0u));
    assert(lxr_fm1_seq_clock_set_tempo(&clock, 120u));

    /* Internal clock: 96-PPQ timer, /3 sequencer steps, /4 outgoing MIDI clock. */
    assert(lxr_fm1_seq_clock_tick(&clock, &playback, 0u,
                                  advance_step, send_midi_clock, &mock));
    assert(mock.steps == 1u && mock.midi_clocks == 1u);
    now = 0u;
    for (unsigned i = 0u; i < 12u; ++i) {
        now += 21u; /* SysTick is 0.25 ms; 21 ticks ~= 5.25 ms. */
        assert(lxr_fm1_seq_clock_tick(&clock, &playback, now,
                                      advance_step, send_midi_clock, &mock));
    }
    assert(mock.steps == 5u);       /* initial step plus 4 per 12 timer ticks */
    assert(mock.midi_clocks == 4u); /* initial MIDI clock plus 3 per 12 ticks */

    fprintf(stderr, "clock-test: external\n");
    /* External MIDI sync aligns to the next 4-step boundary, then advances 4. */
    assert(lxr_fm1_seq_clock_init(&clock));
    memset(&playback, 0, sizeof(playback));
    memset(&mock, 0, sizeof(mock));
    mock.playback = &playback;
    mock.patterns = &patterns;
    playback.running = 1u;
    playback.step_index[0] = 0u;
    assert(lxr_fm1_seq_clock_reset_and_tick(&clock, &playback, 100u,
                                            advance_step, &mock));
    assert(mock.steps == 4u);
    assert(playback.step_index[0] == 4u);
    assert(clock.prescale_counter == 0u);
    assert(clock.last_tick == 100u);

    fprintf(stderr, "clock-test: shuffle\n");
    /* Shuffle delays the sync step, then the internal clock releases it. */
    assert(lxr_fm1_seq_clock_init(&clock));
    memset(&playback, 0, sizeof(playback));
    memset(&mock, 0, sizeof(mock));
    mock.playback = &playback;
    mock.patterns = &patterns;
    playback.running = 1u;
    playback.step_index[0] = 3u;
    playback.master_step_count = 4u;
    lxr_fm1_seq_clock_set_shuffle(&clock, 0.5f);
    lxr_fm1_seq_clock_set_external_sync(&clock, 1u);
    assert(lxr_fm1_seq_clock_reset_and_tick(&clock, &playback, 100u,
                                            advance_step, &mock));
    assert(mock.steps == 0u);
    assert(clock.delayed_sync_step_flag == 1u);
    assert(clock.delta_t > 41.0f && clock.delta_t < 42.0f);
    assert(lxr_fm1_seq_clock_tick(&clock, &playback, 142u,
                                  advance_step, send_midi_clock, &mock));
    assert(mock.steps == 1u);
    assert(playback.step_index[0] == 4u);
    assert(clock.delayed_sync_step_flag == 0u);
    assert(mock.midi_clocks == 0u);

    fprintf(stderr, "clock-test: trigger\n");
    /* Trigger-expansion master steps position every track independently. */
    assert(lxr_fm1_seq_clock_init(&clock));
    memset(&playback, 0, sizeof(playback));
    memset(&mock, 0, sizeof(mock));
    mock.playback = &playback;
    mock.patterns = &patterns;
    playback.running = 1u;
    playback.active_pattern = 0u;
    playback.last_master_step[0] = 0u; /* 16-step track */
    patterns.length_rotate[0][1].fields.length = 4u; /* 4-step track */
    playback.last_master_step[1] = 28u;
    assert(lxr_fm1_seq_clock_trigger_next_master_step(&clock, &playback, &patterns, 4u));
    assert(playback.step_index[0] == 127u && playback.last_master_step[0] == 4u);
    assert(playback.step_index[1] == 27u && playback.last_master_step[1] == 0u);
    assert(clock.delta_t == -1.0f);
    assert(lxr_fm1_seq_clock_tick(&clock, &playback, 0u,
                                  advance_step, send_midi_clock, &mock));
    assert(mock.steps == 1u);
    assert(playback.step_index[0] == 0u);
    assert(clock.delta_t == 32000.0f);

    /* MIDI 24-PPQ sync: average eight pulses, then advance four substeps per 3 clocks. */
    assert(lxr_fm1_seq_clock_init(&clock));
    memset(&playback, 0, sizeof(playback));
    memset(&mock, 0, sizeof(mock));
    mock.playback = &playback;
    mock.patterns = &patterns;
    playback.running = 1u;
    playback.step_index[0] = 0xffu;
    lxr_fm1_seq_clock_set_external_sync(&clock, 1u);
    lxr_fm1_seq_clock_sync_start(&clock, 0u);
    {
        uint16_t measured_bpm = 0u;
        for (unsigned pulse = 1u; pulse <= 8u; ++pulse) {
            assert(lxr_fm1_seq_clock_midi_clock_received(&clock, &playback,
                                                         pulse * 83u, advance_step,
                                                         &mock, &measured_bpm));
            if (pulse == 1u)
                assert(mock.steps == 1u);
            if (pulse == 2u || pulse == 3u)
                assert(mock.steps == 1u);
            if (pulse == 4u)
                assert(mock.steps == 5u);
            if (pulse == 7u)
                assert(mock.steps == 9u);
        }
        assert(measured_bpm == 120u);
        assert(clock.tempo == 120u);
        assert(clock.sync_clock_count == 2u);
        assert(mock.steps == 9u);
    }

    lxr_fm1_seq_clock_on_stop(&clock);
    assert(clock.delta_t == 0.0f && clock.last_shuffle == 0.0f);
    lxr_fm1_seq_clock_on_start(&clock);
    assert(clock.prescale_counter == 0u);
    return 0;
}
