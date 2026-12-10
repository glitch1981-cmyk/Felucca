/*
 * FM-1 LXR sequencer voice and MIDI dispatch adapter.
 *
 * Derived from Sonic Potions LXR v1 sequencer.c,
 * SonicPotions/LXR commit dee49689f3f0cdf8f9b7b5e79628cfdca1b79394.
 * Copyright 2013 Julian Schmidt. See firmware/lxr/LICENSE.txt for the
 * complete upstream license terms and disclaimer.
 */
#ifndef LXR_FM1_SEQUENCER_DISPATCH_H
#define LXR_FM1_SEQUENCER_DISPATCH_H

#include "lxr_fm1_sequencer_automation.h"

#define LXR_SEQ_MIDI_TX_NOTE_FILTER 0x10u
#define LXR_SEQ_MIDI_ALL_CHANNELS  0xffu
#define LXR_SEQ_MIDI_CHANNELS      16u

typedef struct {
    uint8_t midi_channel[LXR_SEQ_NUM_TRACKS];
    uint8_t note_override[LXR_SEQ_NUM_TRACKS];
    uint8_t midi_channel_note[LXR_SEQ_MIDI_CHANNELS];
    uint16_t midi_notes_on;
    uint8_t active_voices;
    uint8_t midi_tx_filter;
} lxr_fm1_seq_dispatch_state_t;

typedef struct {
    void *context;
    void (*trigger_off)(void *context, uint8_t voice);
    void (*voice_note_off)(void *context, uint8_t track);
    void (*voice_note_on)(void *context, uint8_t track, uint8_t note, uint8_t volume);
    void (*midi_note_on)(void *context, uint8_t channel, uint8_t note, uint8_t velocity);
    void (*midi_note_off)(void *context, uint8_t channel, uint8_t note);
    lxr_fm1_seq_automation_restore_fn automation_restore;
    lxr_fm1_seq_automation_apply_fn automation_apply;
} lxr_fm1_seq_dispatch_ops_t;

void lxr_fm1_seq_dispatch_init(lxr_fm1_seq_dispatch_state_t *state);
uint8_t lxr_fm1_seq_dispatch_set_track_midi(lxr_fm1_seq_dispatch_state_t *state,
                                            uint8_t track, uint8_t channel,
                                            uint8_t note_override);
void lxr_fm1_seq_dispatch_set_tx_filter(lxr_fm1_seq_dispatch_state_t *state,
                                        uint8_t tx_filter);
uint8_t lxr_fm1_seq_dispatch_event(lxr_fm1_seq_dispatch_state_t *state,
                                   lxr_fm1_seq_automation_state_t *automation,
                                   const lxr_fm1_seq_trigger_event_t *event,
                                   const lxr_fm1_seq_dispatch_ops_t *ops);
uint8_t lxr_fm1_seq_dispatch_midi_note_off(lxr_fm1_seq_dispatch_state_t *state,
                                           uint8_t channel,
                                           const lxr_fm1_seq_dispatch_ops_t *ops);
uint8_t lxr_fm1_seq_dispatch_all_notes_off(lxr_fm1_seq_dispatch_state_t *state,
                                           const lxr_fm1_seq_dispatch_ops_t *ops);

#endif
