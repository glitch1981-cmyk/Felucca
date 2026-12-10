/*
 * FM-1 LXR sequencer runtime coordinator.
 *
 * FM-1-owned glue for the source-derived LXR clock, playback, automation and
 * voice/MIDI dispatch modules. DSP callbacks execute from the sequencer task,
 * never from the audio ISR.
 */
#ifndef LXR_FM1_SEQUENCER_RUNTIME_H
#define LXR_FM1_SEQUENCER_RUNTIME_H

#include "lxr_fm1_sequencer_clock.h"
#include "lxr_fm1_sequencer_dispatch.h"

typedef struct {
    lxr_fm1_seq_dispatch_ops_t dispatch;
    void (*send_midi_clock)(void *context);
} lxr_fm1_seq_runtime_ops_t;

typedef struct {
    lxr_fm1_pattern_set_t *patterns;
    const lxr_fm1_temp_pattern_t *temp_pattern;
    lxr_fm1_seq_random_fn next_random;
    void *random_context;
    lxr_fm1_seq_runtime_ops_t ops;
    lxr_fm1_seq_clock_t clock;
    lxr_fm1_seq_playback_t playback;
    lxr_fm1_seq_dispatch_state_t dispatch;
    lxr_fm1_seq_automation_state_t automation;
    lxr_fm1_seq_trigger_event_t events[LXR_SEQ_MAX_STEP_EVENTS];
    uint8_t event_count;
    uint8_t master_bar_boundary;
    uint8_t pattern_changed;
    uint8_t last_error;
} lxr_fm1_seq_runtime_t;

uint8_t lxr_fm1_seq_runtime_init(lxr_fm1_seq_runtime_t *runtime,
                                 lxr_fm1_pattern_set_t *patterns,
                                 const lxr_fm1_temp_pattern_t *temp_pattern,
                                 lxr_fm1_seq_random_fn next_random,
                                 void *random_context,
                                 const lxr_fm1_seq_runtime_ops_t *ops,
                                 uint8_t active_pattern);
void lxr_fm1_seq_runtime_set_temp_pattern(lxr_fm1_seq_runtime_t *runtime,
                                          const lxr_fm1_temp_pattern_t *temp_pattern,
                                          uint8_t available);
uint8_t lxr_fm1_seq_runtime_start(lxr_fm1_seq_runtime_t *runtime,
                                  uint32_t now_ticks);
uint8_t lxr_fm1_seq_runtime_stop(lxr_fm1_seq_runtime_t *runtime);
uint8_t lxr_fm1_seq_runtime_tick(lxr_fm1_seq_runtime_t *runtime,
                                 uint32_t now_ticks);
uint8_t lxr_fm1_seq_runtime_midi_clock_received(lxr_fm1_seq_runtime_t *runtime,
                                                 uint32_t now_ticks,
                                                 uint16_t *updated_bpm);

#endif
