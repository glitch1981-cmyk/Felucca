/*
 * FM-1 LXR sequencer automation-node adapter.
 *
 * Derived from Sonic Potions LXR v1 automationNode.c and sequencer.c,
 * SonicPotions/LXR commit dee49689f3f0cdf8f9b7b5e79628cfdca1b79394.
 * Copyright 2013 Julian Schmidt. See firmware/lxr/LICENSE.txt for the
 * complete upstream license terms and disclaimer.
 */
#include "lxr_fm1_sequencer_automation.h"

/*
 * Exact non-Off target whitelist from the pinned AVR modTargets[] table.
 * Convert parameter IDs to stored step destinations exactly as
 * frontPanelParser.c does: IDs 1..126 become ID+1; IDs >=128 stay unchanged.
 * MIDI-dispatchable destinations: 2-5, 7-97, 100-148, 155-160,
 * 173-214, 221-226. IDs 149-154 are front-panel velocity-target
 * selectors, not functional CC2 cases in the original MIDI parser.
 */
static uint8_t destination_is_supported(uint8_t destination)
{
    static const uint8_t target_bits[32] = {
        0xbc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0xf3, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0x01, 0xe0, 0xff, 0xff,
        0xff, 0xff, 0x7f, 0xe0, 0x07, 0x00, 0x00, 0x00
    };
    /* PAR_VEL_DEST_1..6 require the dedicated front-panel target protocol. */
    if (destination >= 149u && destination <= 154u)
        return 0u;
    return (uint8_t)((target_bits[destination >> 3] &
                      (uint8_t)(1u << (destination & 7u))) != 0u);
}

uint8_t lxr_fm1_seq_automation_encode(uint8_t destination,
                                      lxr_fm1_seq_automation_message_t *message)
{
    if (message == 0 || !destination_is_supported(destination))
        return 0u;

    if (destination > 127u) {
        message->status = LXR_SEQ_AUTOMATION_MIDI_CC2;
        message->data1 = (uint8_t)(destination - 128u);
    } else {
        message->status = LXR_SEQ_AUTOMATION_MIDI_CC;
        message->data1 = destination;
    }
    return 1u;
}

void lxr_fm1_seq_automation_init(lxr_fm1_seq_automation_state_t *state)
{
    if (state == 0)
        return;
    for (uint8_t track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track) {
        state->nodes[track][0].destination = LXR_SEQ_NO_AUTOMATION;
        state->nodes[track][1].destination = LXR_SEQ_NO_AUTOMATION;
    }
}

static void set_destination(lxr_fm1_seq_automation_state_t *state,
                            uint8_t track, uint8_t lane, uint8_t destination,
                            lxr_fm1_seq_automation_restore_fn restore,
                            void *context)
{
    uint8_t previous = state->nodes[track][lane].destination;
    if (previous != destination) {
        if (previous != LXR_SEQ_NO_AUTOMATION && restore != 0)
            restore(context, track, lane, previous);
        state->nodes[track][lane].destination = destination;
    }
}

uint8_t lxr_fm1_seq_automation_process(lxr_fm1_seq_automation_state_t *state,
                                       const lxr_fm1_seq_trigger_event_t *event,
                                       lxr_fm1_seq_automation_restore_fn restore,
                                       lxr_fm1_seq_automation_apply_fn apply,
                                       void *context)
{
    const uint8_t destinations[2] = { event != 0 ? event->param1_number : LXR_SEQ_NO_AUTOMATION,
                                       event != 0 ? event->param2_number : LXR_SEQ_NO_AUTOMATION };
    const uint8_t values[2] = { event != 0 ? event->param1_value : 0u,
                                event != 0 ? event->param2_value : 0u };

    if (state == 0 || event == 0 || event->track >= LXR_SEQ_NUM_TRACKS)
        return 0u;

    /*
     * Validate both lanes before changing state or applying either value.
     * 0xff is the original no-automation sentinel; every other destination
     * must belong to the exact source-derived modTargets[] whitelist.
     */
    for (uint8_t lane = 0u; lane < 2u; ++lane) {
        if (destinations[lane] != LXR_SEQ_NO_AUTOMATION &&
            !destination_is_supported(destinations[lane]))
            return 0u;
    }

    for (uint8_t lane = 0u; lane < 2u; ++lane) {
        set_destination(state, event->track, lane, destinations[lane], restore, context);
        if (destinations[lane] != LXR_SEQ_NO_AUTOMATION && apply != 0)
            apply(context, event->track, lane, destinations[lane], values[lane]);
    }
    return 1u;
}

uint8_t lxr_fm1_seq_automation_reset_track(lxr_fm1_seq_automation_state_t *state,
                                           uint8_t track,
                                           lxr_fm1_seq_automation_restore_fn restore,
                                           void *context)
{
    if (state == 0 || track >= LXR_SEQ_NUM_TRACKS)
        return 0u;
    for (uint8_t lane = 0u; lane < 2u; ++lane)
        set_destination(state, track, lane, LXR_SEQ_NO_AUTOMATION, restore, context);
    return 1u;
}
