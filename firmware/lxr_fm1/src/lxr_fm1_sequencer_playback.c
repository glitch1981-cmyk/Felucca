/*
 * FM-1 LXR sequencer playback step core.
 *
 * Derived from Sonic Potions LXR v1 sequencer.c,
 * SonicPotions/LXR commit dee49689f3f0cdf8f9b7b5e79628cfdca1b79394.
 * Copyright 2013 Julian Schmidt. See firmware/lxr/LICENSE.txt for the
 * complete upstream license terms and disclaimer.
 */
#include "lxr_fm1_sequencer_playback.h"
#include "lxr_fm1_sequencer_edit.h"

static uint8_t effective_length(const lxr_fm1_pattern_set_t *patterns,
                                uint8_t pattern, uint8_t track)
{
    const uint8_t length = (uint8_t)patterns->length_rotate[pattern][track].fields.length;
    return (length == 0u) ? LXR_SEQ_MAIN_STEPS : length;
}

static void set_step_indices_to_pattern_start(lxr_fm1_seq_playback_t *state,
                                              const lxr_fm1_pattern_set_t *patterns)
{
    uint8_t track;
    for (track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track) {
        uint8_t rotation = (uint8_t)patterns->length_rotate[state->active_pattern][track].fields.rotate;
        const uint8_t length = (uint8_t)patterns->length_rotate[state->active_pattern][track].fields.length;
        if (length != 0u && rotation > length)
            rotation = (uint8_t)(rotation % length);
        state->last_master_step[track] = (uint8_t)(LXR_SEQ_SUBSTEPS * rotation);
        state->step_index[track] = (uint8_t)((LXR_SEQ_SUBSTEPS * rotation) - 1u);
    }
}

uint8_t lxr_fm1_seq_playback_init(lxr_fm1_seq_playback_t *state,
                                  const lxr_fm1_pattern_set_t *patterns,
                                  uint8_t active_pattern)
{
    uint8_t track;
    if (state == 0 || patterns == 0 || active_pattern >= LXR_SEQ_NUM_PATTERNS)
        return 0u;

    for (track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track) {
        state->step_index[track] = 0xffu;
        state->random_value[track] = 0u;
        state->last_master_step[track] = 0u;
    }
    state->active_pattern = active_pattern;
    state->pending_pattern = active_pattern;
    state->load_pending_flag = 0u;
    state->new_pattern_available = 0u;
    state->reset_bar_on_pattern_change = 0u;
    state->muted_tracks = 0u;
    state->running = 0u;
    state->roll_state = 0u;
    state->roll_rate = 8u;
    state->master_step_count = 0u;
    state->bar_counter = 0u;
    set_step_indices_to_pattern_start(state, patterns);
    return 1u;
}

uint8_t lxr_fm1_seq_playback_set_roll_rate(lxr_fm1_seq_playback_t *state, uint8_t rate_index)
{
    static const uint8_t rates[14] = {
        0xffu, 128u, 64u, 43u, 32u, 50u, 16u,
        11u, 8u, 6u, 4u, 3u, 2u, 1u
    };
    if (state == 0 || rate_index >= 14u)
        return 0u;
    state->roll_rate = rates[rate_index];
    return 1u;
}

uint8_t lxr_fm1_seq_playback_set_roll(lxr_fm1_seq_playback_t *state,
                                      const lxr_fm1_pattern_set_t *patterns,
                                      uint8_t track, uint8_t enabled,
                                      lxr_fm1_seq_trigger_event_t *immediate_event)
{
    uint8_t index;
    const lxr_fm1_step_t *step;
    if (state == 0 || patterns == 0 || track >= LXR_SEQ_NUM_TRACKS ||
        state->active_pattern >= LXR_SEQ_NUM_PATTERNS)
        return 0u;

    if (!enabled) {
        state->roll_state &= (uint8_t)~(uint8_t)(1u << track);
        return 1u;
    }

    if (state->roll_rate == 0xffu && immediate_event == 0)
        return 0u;
    state->roll_state |= (uint8_t)(1u << track);
    if (state->roll_rate == 0xffu) {
        index = state->step_index[track];
        if (index >= LXR_SEQ_NUM_STEPS)
            index = 0u;
        step = &patterns->steps[state->active_pattern][track][index];
        immediate_event->track = track;
        immediate_event->substep = index;
        immediate_event->volume = LXR_SEQ_ROLL_VOLUME;
        immediate_event->midi_velocity = lxr_fm1_step_volume(step);
        immediate_event->note = LXR_SEQ_DEFAULT_NOTE;
        immediate_event->param1_number = step->param1_number;
        immediate_event->param1_value = step->param1_value;
        immediate_event->param2_number = step->param2_number;
        immediate_event->param2_value = step->param2_value;
        immediate_event->is_roll = 1u;
    }
    return 1u;
}

void lxr_fm1_seq_playback_set_new_pattern_available(lxr_fm1_seq_playback_t *state, uint8_t available)
{
    if (state != 0)
        state->new_pattern_available = (uint8_t)(available != 0u);
}

uint8_t lxr_fm1_seq_playback_set_next_pattern(lxr_fm1_seq_playback_t *state, uint8_t pattern)
{
    if (state == 0 || pattern >= LXR_SEQ_NUM_PATTERNS)
        return 0u;
    state->pending_pattern = pattern;
    state->load_pending_flag = 1u;
    return 1u;
}

void lxr_fm1_seq_playback_set_reset_bar_on_pattern_change(lxr_fm1_seq_playback_t *state, uint8_t enabled)
{
    if (state != 0)
        state->reset_bar_on_pattern_change = (uint8_t)(enabled != 0u);
}

uint8_t lxr_fm1_seq_playback_set_running(lxr_fm1_seq_playback_t *state,
                                         lxr_fm1_pattern_set_t *patterns,
                                         uint8_t running)
{
    uint8_t track;
    if (state == 0 || patterns == 0 || state->active_pattern >= LXR_SEQ_NUM_PATTERNS)
        return 0u;

    state->running = (uint8_t)(running != 0u);
    if (!state->running) {
        /* Original seq_setRunning(0): performance rotation is not saved. */
        for (track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track)
            patterns->length_rotate[state->active_pattern][track].fields.rotate = 0u;
        state->bar_counter = 0u;
        state->master_step_count = 0u;
    }
    set_step_indices_to_pattern_start(state, patterns);
    return 1u;
}

uint8_t lxr_fm1_seq_playback_advance(lxr_fm1_seq_playback_t *state,
                                     lxr_fm1_pattern_set_t *patterns,
                                     const lxr_fm1_temp_pattern_t *temp_pattern,
                                     lxr_fm1_seq_random_fn next_random,
                                     void *random_context,
                                     lxr_fm1_seq_trigger_event_t events[LXR_SEQ_MAX_STEP_EVENTS],
                                     uint8_t *event_count,
                                     uint8_t *master_bar_boundary,
                                     uint8_t *pattern_changed)
{
    uint8_t track;
    uint8_t count = 0u;
    uint8_t boundary = 0u;

    if (state == 0 || patterns == 0 || events == 0 || event_count == 0 ||
        state->active_pattern >= LXR_SEQ_NUM_PATTERNS || state->pending_pattern >= LXR_SEQ_NUM_PATTERNS || next_random == 0)
        return 0u;

    *event_count = 0u;
    if (master_bar_boundary != 0)
        *master_bar_boundary = 0u;
    if (pattern_changed != 0)
        *pattern_changed = 0u;
    if (!state->running)
        return 1u;

    /* Track 0 defines the master bar boundary, before any track advances. */
    {
        const uint8_t next_master = (uint8_t)(state->step_index[0] + 1u);
        const uint8_t length = effective_length(patterns, state->active_pattern, 0u);
        if (((next_master & 0x7fu) == 0u) || ((next_master / LXR_SEQ_SUBSTEPS) == length)) {
            boundary = 1u;
            state->bar_counter++;
        }
    }

    if (boundary) {
        if (state->active_pattern == state->pending_pattern) {
            const lxr_fm1_pattern_setting_t *setting =
                &patterns->settings[state->active_pattern];
            if (setting->next_pattern > 9u)
                return 0u;
            if ((state->bar_counter % ((uint16_t)setting->change_bar + 1u)) == 0u)
                state->pending_pattern = setting->next_pattern;
            else
                state->pending_pattern = state->active_pattern;

            if (state->pending_pattern >= 8u) {
                const uint8_t limit = (uint8_t)(state->pending_pattern - 8u + 2u);
                state->pending_pattern = (uint8_t)(next_random(random_context) % limit);
            }
        }

        if ((state->active_pattern != state->pending_pattern) || state->load_pending_flag) {
            if (state->reset_bar_on_pattern_change)
                state->bar_counter = 0u;
            state->load_pending_flag = 0u;
            if (state->new_pattern_available) {
                if (temp_pattern == 0 ||
                    !lxr_fm1_seq_activate_tmp_pattern(patterns, state->active_pattern, temp_pattern))
                    return 0u;
                state->new_pattern_available = 0u;
            }
            state->active_pattern = state->pending_pattern;
            set_step_indices_to_pattern_start(state, patterns);
            if (pattern_changed != 0)
                *pattern_changed = 1u;
        }
    }

    state->master_step_count++;

    for (track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track) {
        uint8_t index = (uint8_t)(state->step_index[track] + 1u);
        const uint8_t length = effective_length(patterns, state->active_pattern, track);
        const lxr_fm1_step_t *step;

        if (((index / LXR_SEQ_SUBSTEPS) == length) || ((index & 0x7fu) == 0u))
            index = 0u;
        state->step_index[track] = index;

        step = &patterns->steps[state->active_pattern][track][index];

        if ((state->muted_tracks & (uint8_t)(1u << track)) == 0u &&
            (patterns->main_steps[state->active_pattern][track] &
             ((uint16_t)1u << (index / LXR_SEQ_SUBSTEPS))) != 0u &&
            lxr_fm1_step_is_active(step)) {
            /* Upstream refreshes one random value per 8-substep group, only
             * when that group's first substep is active and main-step enabled. */
            if ((index & (LXR_SEQ_SUBSTEPS - 1u)) == 0u)
                state->random_value[track] = (uint8_t)(next_random(random_context) & 0x7fu);

            if (state->random_value[track] <= step->probability) {
                lxr_fm1_seq_trigger_event_t *event = &events[count++];
                event->track = track;
                event->substep = index;
                event->volume = lxr_fm1_step_volume(step);
                event->midi_velocity = lxr_fm1_step_volume(step);
                event->note = step->note;
                event->param1_number = step->param1_number;
                event->param1_value = step->param1_value;
                event->param2_number = step->param2_number;
                event->param2_value = step->param2_value;
                event->is_roll = 0u;
            }
        }

        /* Original roll triggers are outside the mute/main-step checks. */
        if (state->roll_rate != 0xffu &&
            (state->roll_state & (uint8_t)(1u << track)) != 0u &&
            (index % state->roll_rate) == 0u) {
            lxr_fm1_seq_trigger_event_t *event = &events[count++];
            event->track = track;
            event->substep = index;
            event->volume = LXR_SEQ_ROLL_VOLUME;
            event->midi_velocity = lxr_fm1_step_volume(step);
            event->note = step->note;
            event->param1_number = step->param1_number;
            event->param1_value = step->param1_value;
            event->param2_number = step->param2_number;
            event->param2_value = step->param2_value;
            event->is_roll = 1u;
        }
    }

    *event_count = count;
    if (master_bar_boundary != 0)
        *master_bar_boundary = boundary;
    return 1u;
}
