/*
 * FM-1 LXR sequencer clock and sync core.
 *
 * Derived from Sonic Potions LXR v1 sequencer.c and clockSync.c,
 * SonicPotions/LXR commit dee49689f3f0cdf8f9b7b5e79628cfdca1b79394.
 * Copyright 2013 Julian Schmidt. See firmware/lxr/LICENSE.txt for the
 * complete upstream license terms and disclaimer.
 */
#ifndef LXR_FM1_SEQUENCER_CLOCK_H
#define LXR_FM1_SEQUENCER_CLOCK_H

#include "lxr_fm1_sequencer_playback.h"

typedef void (*lxr_fm1_seq_clock_step_fn)(void *context);
typedef void (*lxr_fm1_seq_clock_midi_fn)(void *context);

typedef struct {
    float delta_t;
    uint32_t last_tick;
    uint16_t tempo;
    float shuffle;
    float last_shuffle;
    uint8_t prescale_counter;
    uint8_t delayed_sync_step_flag;
    uint8_t external_sync;
    float sync_window[8];
    float sync_time_last;
    uint8_t sync_write_pos;
    uint8_t sync_clock_count;
} lxr_fm1_seq_clock_t;

uint8_t lxr_fm1_seq_clock_init(lxr_fm1_seq_clock_t *clock);
uint8_t lxr_fm1_seq_clock_set_tempo(lxr_fm1_seq_clock_t *clock, uint16_t bpm);
void lxr_fm1_seq_clock_set_shuffle(lxr_fm1_seq_clock_t *clock, float shuffle);
void lxr_fm1_seq_clock_set_external_sync(lxr_fm1_seq_clock_t *clock, uint8_t enabled);
void lxr_fm1_seq_clock_set_delta_t(lxr_fm1_seq_clock_t *clock, float delta);
void lxr_fm1_seq_clock_on_start(lxr_fm1_seq_clock_t *clock);
void lxr_fm1_seq_clock_on_stop(lxr_fm1_seq_clock_t *clock);
uint8_t lxr_fm1_seq_clock_tick(lxr_fm1_seq_clock_t *clock,
                               const lxr_fm1_seq_playback_t *playback,
                               uint32_t now_ticks,
                               lxr_fm1_seq_clock_step_fn advance_step,
                               lxr_fm1_seq_clock_midi_fn send_midi_clock,
                               void *context);
uint8_t lxr_fm1_seq_clock_reset_and_tick(lxr_fm1_seq_clock_t *clock,
                                         const lxr_fm1_seq_playback_t *playback,
                                         uint32_t now_ticks,
                                         lxr_fm1_seq_clock_step_fn advance_step,
                                         void *context);
void lxr_fm1_seq_clock_sync_start(lxr_fm1_seq_clock_t *clock, uint32_t now_ticks);
uint8_t lxr_fm1_seq_clock_midi_clock_received(lxr_fm1_seq_clock_t *clock,
                                               const lxr_fm1_seq_playback_t *playback,
                                               uint32_t now_ticks,
                                               lxr_fm1_seq_clock_step_fn advance_step,
                                               void *context,
                                               uint16_t *updated_bpm);
uint8_t lxr_fm1_seq_clock_trigger_next_master_step(lxr_fm1_seq_clock_t *clock,
                                                   lxr_fm1_seq_playback_t *playback,
                                                   const lxr_fm1_pattern_set_t *patterns,
                                                   uint8_t step_size);

#endif
