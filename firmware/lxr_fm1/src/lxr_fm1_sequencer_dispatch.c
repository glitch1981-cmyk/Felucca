/*
 * FM-1 LXR sequencer voice and MIDI dispatch adapter.
 *
 * Derived from Sonic Potions LXR v1 sequencer.c,
 * SonicPotions/LXR commit dee49689f3f0cdf8f9b7b5e79628cfdca1b79394.
 * Copyright 2013 Julian Schmidt. See firmware/lxr/LICENSE.txt for the
 * complete upstream license terms and disclaimer.
 */
#include "lxr_fm1_sequencer_dispatch.h"

void lxr_fm1_seq_dispatch_init(lxr_fm1_seq_dispatch_state_t *state)
{
    if (state == 0)
        return;
    for (uint8_t track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track) {
        state->midi_channel[track] = 0u;
        state->note_override[track] = 0u;
    }
    for (uint8_t channel = 0u; channel < LXR_SEQ_MIDI_CHANNELS; ++channel)
        state->midi_channel_note[channel] = 0u;
    state->midi_notes_on = 0u;
    state->active_voices = 0u;
    state->midi_tx_filter = 0u;
}

uint8_t lxr_fm1_seq_dispatch_set_track_midi(lxr_fm1_seq_dispatch_state_t *state,
                                            uint8_t track, uint8_t channel,
                                            uint8_t note_override)
{
    if (state == 0 || track >= LXR_SEQ_NUM_TRACKS ||
        channel >= LXR_SEQ_MIDI_CHANNELS || note_override > 127u)
        return 0u;
    state->midi_channel[track] = channel;
    state->note_override[track] = note_override;
    return 1u;
}

void lxr_fm1_seq_dispatch_set_tx_filter(lxr_fm1_seq_dispatch_state_t *state,
                                        uint8_t tx_filter)
{
    if (state != 0)
        state->midi_tx_filter = tx_filter;
}

uint8_t lxr_fm1_seq_dispatch_event(lxr_fm1_seq_dispatch_state_t *state,
                                   lxr_fm1_seq_automation_state_t *automation,
                                   const lxr_fm1_seq_trigger_event_t *event,
                                   const lxr_fm1_seq_dispatch_ops_t *ops)
{
    uint8_t track;
    uint8_t channel;
    uint8_t note;
    if (state == 0 || event == 0 || ops == 0 || event->track >= LXR_SEQ_NUM_TRACKS)
        return 0u;
    track = event->track;

    /* LXR parses automation before turning the trigger off and firing the voice. */
    if (automation != 0 &&
        !lxr_fm1_seq_automation_process(automation, event,
                                        ops->automation_restore,
                                        ops->automation_apply,
                                        ops->context))
        return 0u;

    /* Closed and open hi-hat tracks choke each other before either is retriggered. */
    if (track >= 5u) {
        if (ops->trigger_off != 0) {
            ops->trigger_off(ops->context, 5u);
            ops->trigger_off(ops->context, 6u);
        }
    } else if (ops->trigger_off != 0) {
        ops->trigger_off(ops->context, track);
    }

    /* LXR calls note-off for the selected voice before every note-on;
       the voice-control layer itself decides whether a note was active. */
    if (ops->voice_note_off != 0)
        ops->voice_note_off(ops->context, track);
    (void)lxr_fm1_seq_dispatch_midi_note_off(state, state->midi_channel[track], ops);
    state->active_voices &= (uint8_t)~(uint8_t)(1u << track);
    if (ops->voice_note_on != 0)
        ops->voice_note_on(ops->context, track, event->note, event->volume);
    state->active_voices |= (uint8_t)(1u << track);

    if ((state->midi_tx_filter & LXR_SEQ_MIDI_TX_NOTE_FILTER) != 0u &&
        ops->midi_note_on != 0) {
        channel = state->midi_channel[track];
        note = (state->note_override[track] == 0u)
            ? event->note : state->note_override[track];
        ops->midi_note_on(ops->context, channel, note, event->midi_velocity);
        state->midi_channel_note[channel] = note;
        state->midi_notes_on |= (uint16_t)1u << channel;
    }
    return 1u;
}

uint8_t lxr_fm1_seq_dispatch_midi_note_off(lxr_fm1_seq_dispatch_state_t *state,
                                           uint8_t channel,
                                           const lxr_fm1_seq_dispatch_ops_t *ops)
{
    uint8_t ch;
    if (state == 0 || ops == 0 || ops->midi_note_off == 0)
        return 0u;

    if (channel == LXR_SEQ_MIDI_ALL_CHANNELS) {
        for (ch = 0u; ch < LXR_SEQ_MIDI_CHANNELS; ++ch) {
            const uint16_t bit = (uint16_t)1u << ch;
            if ((state->midi_notes_on & bit) != 0u) {
                ops->midi_note_off(ops->context, ch, state->midi_channel_note[ch]);
                state->midi_notes_on &= (uint16_t)~bit;
            }
        }
        return 1u;
    }

    if (channel >= LXR_SEQ_MIDI_CHANNELS)
        return 0u;
    if ((state->midi_notes_on & ((uint16_t)1u << channel)) != 0u) {
        ops->midi_note_off(ops->context, channel, state->midi_channel_note[channel]);
        state->midi_notes_on &= (uint16_t)~((uint16_t)1u << channel);
    }
    return 1u;
}

uint8_t lxr_fm1_seq_dispatch_all_notes_off(lxr_fm1_seq_dispatch_state_t *state,
                                           const lxr_fm1_seq_dispatch_ops_t *ops)
{
    uint8_t track;
    if (state == 0 || ops == 0)
        return 0u;

    (void)track;
    (void)lxr_fm1_seq_dispatch_midi_note_off(state, LXR_SEQ_MIDI_ALL_CHANNELS, ops);
    /* Original voiceControl_noteOff(0xff) clears its active mask and sends
       MIDI note-off; it does not retrigger or forcibly stop the DSP voices. */
    state->active_voices = 0u;
    return 1u;
}
