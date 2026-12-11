/*
 * FM-1 LXR sequencer automation-node adapter.
 *
 * Derived from Sonic Potions LXR v1 automationNode.c and sequencer.c,
 * SonicPotions/LXR commit dee49689f3f0cdf8f9b7b5e79628cfdca1b79394.
 * Copyright 2013 Julian Schmidt. See firmware/lxr/LICENSE.txt for the
 * complete upstream license terms and disclaimer.
 */
#ifndef LXR_FM1_SEQUENCER_AUTOMATION_H
#define LXR_FM1_SEQUENCER_AUTOMATION_H

#include "lxr_fm1_sequencer_playback.h"

/* Original LXR MIDI message statuses from MIDI/MidiMessages.h. */
#define LXR_SEQ_AUTOMATION_MIDI_CC  0xb0u
#define LXR_SEQ_AUTOMATION_MIDI_CC2 0xf4u

typedef struct {
    uint8_t status;
    uint8_t data1;
} lxr_fm1_seq_automation_message_t;

typedef struct {
    uint8_t destination;
} lxr_fm1_seq_automation_node_t;

typedef struct {
    lxr_fm1_seq_automation_node_t nodes[LXR_SEQ_NUM_TRACKS][2];
} lxr_fm1_seq_automation_state_t;

typedef void (*lxr_fm1_seq_automation_restore_fn)(void *context,
                                                   uint8_t track, uint8_t lane,
                                                   uint8_t destination);
typedef void (*lxr_fm1_seq_automation_apply_fn)(void *context,
                                                 uint8_t track, uint8_t lane,
                                                 uint8_t destination, uint8_t value);

/*
 * Translate the sequencer's stored destination exactly as upstream
 * autoNode_setDestination()/autoNode_updateValue() do.
 * Wire encoding: 1..127 use CC; 128..254 use CC2. The encoder additionally
 * enforces the exact non-Off whitelist from the pinned AVR modTargets[] table:
 * stored destinations 2..5, 7..97, 100..148, 155..160, 173..214, and
 * 221..226. The six velocity-target selectors 149..154 are rejected because
 * the original MIDI CC2 handler has no cases for them; they require the
 * dedicated front-panel target protocol.
 * 0 is Off/invalid; 0xff means no automation. Values outside the whitelist
 * are rejected even when they fit the generic CC/CC2 wire ranges.
 */
uint8_t lxr_fm1_seq_automation_destination_supported(uint8_t destination);
uint8_t lxr_fm1_seq_automation_next_destination(uint8_t current,
                                                 int8_t delta,
                                                 uint8_t *next);
uint8_t lxr_fm1_seq_automation_encode(uint8_t destination,
                                      lxr_fm1_seq_automation_message_t *message);

void lxr_fm1_seq_automation_init(lxr_fm1_seq_automation_state_t *state);
uint8_t lxr_fm1_seq_automation_process(lxr_fm1_seq_automation_state_t *state,
                                       const lxr_fm1_seq_trigger_event_t *event,
                                       lxr_fm1_seq_automation_restore_fn restore,
                                       lxr_fm1_seq_automation_apply_fn apply,
                                       void *context);
uint8_t lxr_fm1_seq_automation_reset_track(lxr_fm1_seq_automation_state_t *state,
                                           uint8_t track,
                                           lxr_fm1_seq_automation_restore_fn restore,
                                           void *context);

#endif
