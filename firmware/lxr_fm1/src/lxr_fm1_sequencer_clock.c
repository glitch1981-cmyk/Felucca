/*
 * FM-1 LXR sequencer clock and sync core.
 *
 * Derived from Sonic Potions LXR v1 sequencer.c and clockSync.c,
 * SonicPotions/LXR commit dee49689f3f0cdf8f9b7b5e79628cfdca1b79394.
 * Copyright 2013 Julian Schmidt. See firmware/lxr/LICENSE.txt for the
 * complete upstream license terms and disclaimer.
 */
#include "lxr_fm1_sequencer_clock.h"

#define LXR_SEQ_INTERNAL_PRESCALER 3u
#define LXR_SEQ_MIDI_PRESCALER 4u

static const float shuffle_table[16] = {
    0.0f, 0.015625f, 0.0625f, 0.140625f,
    0.25f, 0.390625f, 0.5625f, 0.765625f,
    1.0f, 0.984375f, 0.9375f, 0.859375f,
    0.75f, 0.609375f, 0.4375f, 0.234375f
};

static float calc_delta_t(const lxr_fm1_seq_clock_t *clock,
                          const lxr_fm1_seq_playback_t *playback,
                          float *last_shuffle)
{
    /* Preserve upstream integer division before conversion to float. */
    const uint32_t beat_ticks = 60000u / clock->tempo;
    float delta = (float)beat_ticks;
    delta /= 96.0f;
    delta *= 4.0f;

    if (clock->shuffle != 0.0f) {
        const uint8_t half_beat_step = (uint8_t)(playback->master_step_count & 0x0fu);
        const float factor = shuffle_table[half_beat_step] * clock->shuffle;
        const float original_delta = delta;
        delta += factor * original_delta * 16.0f;
        delta -= (*last_shuffle) * original_delta * 16.0f;
        *last_shuffle = factor;
    }
    return delta;
}

static uint8_t is_next_sync_step(lxr_fm1_seq_clock_t *clock,
                                 const lxr_fm1_seq_playback_t *playback)
{
    if (clock->delayed_sync_step_flag) {
        clock->delayed_sync_step_flag = 0u;
        clock->prescale_counter = 0u;
        return 0u;
    }
    return (uint8_t)((playback->step_index[0] & 0x03u) == 0x03u);
}

uint8_t lxr_fm1_seq_clock_init(lxr_fm1_seq_clock_t *clock)
{
    if (clock == 0)
        return 0u;
    clock->delta_t = 0.0f;
    clock->last_tick = 0u;
    clock->tempo = 120u;
    clock->shuffle = 0.0f;
    clock->last_shuffle = 0.0f;
    clock->prescale_counter = 0u;
    clock->delayed_sync_step_flag = 0u;
    clock->external_sync = 0u;
    for (uint8_t i = 0u; i < 8u; ++i)
        clock->sync_window[i] = 0.0f;
    clock->sync_time_last = 0.0f;
    clock->sync_write_pos = 0u;
    clock->sync_clock_count = 0u;
    return 1u;
}

uint8_t lxr_fm1_seq_clock_set_tempo(lxr_fm1_seq_clock_t *clock, uint16_t bpm)
{
    if (clock == 0 || bpm == 0u)
        return 0u;
    clock->tempo = bpm;
    return 1u;
}

void lxr_fm1_seq_clock_set_shuffle(lxr_fm1_seq_clock_t *clock, float shuffle)
{
    if (clock != 0)
        clock->shuffle = shuffle;
}

void lxr_fm1_seq_clock_set_external_sync(lxr_fm1_seq_clock_t *clock, uint8_t enabled)
{
    if (clock != 0)
        clock->external_sync = (uint8_t)(enabled != 0u);
}

void lxr_fm1_seq_clock_set_delta_t(lxr_fm1_seq_clock_t *clock, float delta)
{
    if (clock != 0)
        clock->delta_t = delta;
}

void lxr_fm1_seq_clock_on_start(lxr_fm1_seq_clock_t *clock)
{
    if (clock != 0)
        clock->prescale_counter = 0u;
}

void lxr_fm1_seq_clock_on_stop(lxr_fm1_seq_clock_t *clock)
{
    if (clock != 0) {
        clock->delta_t = 0.0f;
        clock->last_shuffle = 0.0f;
    }
}

uint8_t lxr_fm1_seq_clock_tick(lxr_fm1_seq_clock_t *clock,
                               const lxr_fm1_seq_playback_t *playback,
                               uint32_t now_ticks,
                               lxr_fm1_seq_clock_step_fn advance_step,
                               lxr_fm1_seq_clock_midi_fn send_midi_clock,
                               void *context)
{
    uint32_t elapsed;
    float rest;
    if (clock == 0 || playback == 0 || advance_step == 0 || clock->tempo == 0u)
        return 0u;

    if (clock->delta_t == -1.0f) {
        clock->delta_t = 32000.0f;
        advance_step(context);
        return 1u;
    }

    elapsed = now_ticks - clock->last_tick;
    if ((float)elapsed >= clock->delta_t) {
        rest = (float)elapsed - clock->delta_t;
        clock->last_tick = now_ticks;
        clock->delta_t = calc_delta_t(clock, playback, &clock->last_shuffle);
        clock->delta_t -= rest;

        if ((clock->prescale_counter % LXR_SEQ_INTERNAL_PRESCALER) == 0u) {
            if (clock->external_sync) {
                if (!is_next_sync_step(clock, playback)) {
                    clock->delayed_sync_step_flag = 0u;
                    advance_step(context);
                }
            } else {
                advance_step(context);
            }
        }

        if (!clock->external_sync &&
            (clock->prescale_counter % LXR_SEQ_MIDI_PRESCALER) == 0u &&
            send_midi_clock != 0)
            send_midi_clock(context);

        clock->prescale_counter++;
        if (clock->prescale_counter >= 12u)
            clock->prescale_counter = 0u;
    }
    return 1u;
}

uint8_t lxr_fm1_seq_clock_reset_and_tick(lxr_fm1_seq_clock_t *clock,
                                         const lxr_fm1_seq_playback_t *playback,
                                         uint32_t now_ticks,
                                         lxr_fm1_seq_clock_step_fn advance_step,
                                         void *context)
{
    uint8_t guard = 0u;
    if (clock == 0 || playback == 0 || advance_step == 0 || clock->tempo == 0u)
        return 0u;
    if (!playback->running)
        return 1u;

    while (!is_next_sync_step(clock, playback)) {
        if (guard++ >= 5u)
            return 0u;
        advance_step(context);
    }

    if (clock->shuffle != 0.0f) {
        const uint32_t beat_ticks = 60000u / clock->tempo;
        float original_delta = (float)beat_ticks;
        const uint8_t half_beat_step = (uint8_t)(playback->master_step_count & 0x0fu);
        const float factor = shuffle_table[half_beat_step] * clock->shuffle;
        original_delta /= 96.0f;
        original_delta *= 4.0f;

        clock->last_tick = now_ticks;
        clock->delta_t = factor * original_delta * 16.0f;
        clock->last_shuffle = factor;

        if (clock->delta_t <= 0.0f) {
            advance_step(context);
            clock->last_tick = now_ticks;
            clock->delta_t = calc_delta_t(clock, playback, &clock->last_shuffle);
        } else {
            clock->delayed_sync_step_flag = 1u;
        }
        clock->prescale_counter = 0u;
    } else {
        advance_step(context);
        clock->last_tick = now_ticks;
        clock->delta_t = calc_delta_t(clock, playback, &clock->last_shuffle);
        clock->prescale_counter = 0u;
    }
    return 1u;
}

void lxr_fm1_seq_clock_sync_start(lxr_fm1_seq_clock_t *clock, uint32_t now_ticks)
{
    if (clock != 0) {
        clock->sync_clock_count = 0u;
        clock->sync_time_last = (float)now_ticks;
    }
}

uint8_t lxr_fm1_seq_clock_midi_clock_received(lxr_fm1_seq_clock_t *clock,
                                               const lxr_fm1_seq_playback_t *playback,
                                               uint32_t now_ticks,
                                               lxr_fm1_seq_clock_step_fn advance_step,
                                               void *context,
                                               uint16_t *updated_bpm)
{
    float time_per_pulse;
    float average = 0.0f;
    float quarter_duration;
    float bpm_value;
    uint16_t bpm;
    uint8_t i;

    if (clock == 0 || playback == 0 || advance_step == 0)
        return 0u;

    time_per_pulse = (float)now_ticks - clock->sync_time_last;
    clock->sync_time_last = (float)now_ticks;
    clock->sync_window[clock->sync_write_pos++] = time_per_pulse;
    clock->sync_write_pos &= 0x07u;

    for (i = 0u; i < 8u; ++i)
        average += clock->sync_window[i];
    average /= 8.0f;

    quarter_duration = 24.0f * (average / 4.0f);
    if (quarter_duration > 0.0f) {
        bpm_value = 60000.0f / quarter_duration;
        if (bpm_value >= 65535.0f)
            bpm = 65535u;
        else if (bpm_value < 1.0f)
            bpm = 1u;
        else
            bpm = (uint16_t)bpm_value;
    } else {
        bpm = 1u;
    }
    clock->tempo = bpm;
    if (updated_bpm != 0)
        *updated_bpm = bpm;

    clock->sync_clock_count++;
    if (playback->running &&
        (clock->sync_clock_count == 1u || clock->sync_clock_count >= 4u)) {
        clock->sync_clock_count = 1u;
        if (!lxr_fm1_seq_clock_reset_and_tick(clock, playback, now_ticks,
                                              advance_step, context))
            return 0u;
    }
    return 1u;
}

uint8_t lxr_fm1_seq_clock_trigger_next_master_step(lxr_fm1_seq_clock_t *clock,
                                                   lxr_fm1_seq_playback_t *playback,
                                                   const lxr_fm1_pattern_set_t *patterns,
                                                   uint8_t step_size)
{
    uint8_t track;
    if (clock == 0 || playback == 0 || patterns == 0 ||
        playback->active_pattern >= LXR_SEQ_NUM_PATTERNS)
        return 0u;

    for (track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track) {
        uint16_t length = (uint8_t)patterns->length_rotate[playback->active_pattern][track].fields.length;
        uint16_t next_master;
        if (length == 0u)
            length = LXR_SEQ_MAIN_STEPS;
        length *= LXR_SEQ_SUBSTEPS;

        playback->step_index[track] = (playback->last_master_step[track] == 0u)
            ? (uint8_t)(length - 1u)
            : (uint8_t)(playback->last_master_step[track] - 1u);

        next_master = (uint16_t)playback->last_master_step[track] + step_size;
        if (next_master >= length)
            next_master -= length;
        playback->last_master_step[track] = (uint8_t)next_master;
    }
    clock->delta_t = -1.0f;
    return 1u;
}
