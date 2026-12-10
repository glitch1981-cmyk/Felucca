/*
 * FM-1 LXR sequencer playback step core.
 *
 * Derived from Sonic Potions LXR v1 sequencer.c,
 * SonicPotions/LXR commit dee49689f3f0cdf8f9b7b5e79628cfdca1b79394.
 * Copyright 2013 Julian Schmidt. See firmware/lxr/LICENSE.txt for the
 * complete upstream license terms and disclaimer.
 */
#ifndef LXR_FM1_SEQUENCER_PLAYBACK_H
#define LXR_FM1_SEQUENCER_PLAYBACK_H

#include "lxr_fm1_sequencer_types.h"

#define LXR_SEQ_MAX_STEP_EVENTS (LXR_SEQ_NUM_TRACKS * 2u)
#define LXR_SEQ_ROLL_VOLUME 100u
#define LXR_SEQ_DEFAULT_NOTE 63u

typedef uint32_t (*lxr_fm1_seq_random_fn)(void *context);

typedef struct {
    uint8_t step_index[LXR_SEQ_NUM_TRACKS]; /* 0xff is the pre-step sentinel */
    uint8_t random_value[LXR_SEQ_NUM_TRACKS];
    uint8_t last_master_step[LXR_SEQ_NUM_TRACKS];
    uint8_t active_pattern;
    uint8_t pending_pattern;
    uint8_t load_pending_flag;
    uint8_t new_pattern_available;
    uint8_t reset_bar_on_pattern_change;
    uint8_t muted_tracks;
    uint8_t running;
    uint8_t roll_state;
    uint8_t roll_rate;
    uint8_t master_step_count;
    uint8_t bar_counter;
} lxr_fm1_seq_playback_t;

typedef struct {
    uint8_t track;
    uint8_t substep;
    uint8_t volume;
    uint8_t midi_velocity;
    uint8_t note;
    uint8_t param1_number;
    uint8_t param1_value;
    uint8_t param2_number;
    uint8_t param2_value;
    uint8_t is_roll;
} lxr_fm1_seq_trigger_event_t;

uint8_t lxr_fm1_seq_playback_init(lxr_fm1_seq_playback_t *state,
                                  const lxr_fm1_pattern_set_t *patterns,
                                  uint8_t active_pattern);
uint8_t lxr_fm1_seq_playback_set_roll_rate(lxr_fm1_seq_playback_t *state, uint8_t rate_index);
uint8_t lxr_fm1_seq_playback_set_roll(lxr_fm1_seq_playback_t *state,
                                      const lxr_fm1_pattern_set_t *patterns,
                                      uint8_t track, uint8_t enabled,
                                      lxr_fm1_seq_trigger_event_t *immediate_event);
void lxr_fm1_seq_playback_set_new_pattern_available(lxr_fm1_seq_playback_t *state, uint8_t available);
uint8_t lxr_fm1_seq_playback_set_next_pattern(lxr_fm1_seq_playback_t *state, uint8_t pattern);
void lxr_fm1_seq_playback_set_reset_bar_on_pattern_change(lxr_fm1_seq_playback_t *state, uint8_t enabled);
uint8_t lxr_fm1_seq_playback_set_running(lxr_fm1_seq_playback_t *state,
                                         lxr_fm1_pattern_set_t *patterns,
                                         uint8_t running);
uint8_t lxr_fm1_seq_playback_advance(lxr_fm1_seq_playback_t *state,
                                     lxr_fm1_pattern_set_t *patterns,
                                     const lxr_fm1_temp_pattern_t *temp_pattern,
                                     lxr_fm1_seq_random_fn next_random,
                                     void *random_context,
                                     lxr_fm1_seq_trigger_event_t events[LXR_SEQ_MAX_STEP_EVENTS],
                                     uint8_t *event_count,
                                     uint8_t *master_bar_boundary,
                                     uint8_t *pattern_changed);

#endif
