#include <assert.h>
#include <string.h>
#include "../include/lxr_fm1_sequencer_automation.h"

typedef struct {
    uint8_t restore_count;
    uint8_t apply_count;
    uint8_t last_restore_track;
    uint8_t last_restore_lane;
    uint8_t last_restore_destination;
    uint8_t last_apply_track;
    uint8_t last_apply_lane;
    uint8_t last_apply_destination;
    uint8_t last_apply_value;
} mock_t;

static void restore(void *context, uint8_t track, uint8_t lane, uint8_t destination)
{
    mock_t *mock = (mock_t *)context;
    mock->restore_count++;
    mock->last_restore_track = track;
    mock->last_restore_lane = lane;
    mock->last_restore_destination = destination;
}

static void apply(void *context, uint8_t track, uint8_t lane,
                  uint8_t destination, uint8_t value)
{
    mock_t *mock = (mock_t *)context;
    mock->apply_count++;
    mock->last_apply_track = track;
    mock->last_apply_lane = lane;
    mock->last_apply_destination = destination;
    mock->last_apply_value = value;
}

static void test_original_destination_encoding(void)
{
    lxr_fm1_seq_automation_message_t message;

    assert(lxr_fm1_seq_automation_encode(1u, &message));
    assert(message.status == LXR_SEQ_AUTOMATION_MIDI_CC);
    assert(message.data1 == 1u); /* Upstream parser resolves parameter ID 0. */

    assert(lxr_fm1_seq_automation_encode(127u, &message));
    assert(message.status == LXR_SEQ_AUTOMATION_MIDI_CC);
    assert(message.data1 == 127u); /* Upstream parser resolves parameter ID 126. */

    assert(lxr_fm1_seq_automation_encode(128u, &message));
    assert(message.status == LXR_SEQ_AUTOMATION_MIDI_CC2);
    assert(message.data1 == 0u); /* Upstream parser resolves parameter ID 128. */

    assert(lxr_fm1_seq_automation_encode(254u, &message));
    assert(message.status == LXR_SEQ_AUTOMATION_MIDI_CC2);
    assert(message.data1 == 126u); /* Upstream parser resolves parameter ID 254. */

    assert(!lxr_fm1_seq_automation_encode(0u, &message));
    assert(!lxr_fm1_seq_automation_encode(LXR_SEQ_NO_AUTOMATION, &message));
    assert(!lxr_fm1_seq_automation_encode(1u, 0));
}

int main(void)
{
    lxr_fm1_seq_automation_state_t state;
    lxr_fm1_seq_trigger_event_t event;
    mock_t mock;

    test_original_destination_encoding();
    memset(&mock, 0, sizeof(mock));
    memset(&event, 0, sizeof(event));
    lxr_fm1_seq_automation_init(&state);
    for (uint8_t track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track) {
        assert(state.nodes[track][0].destination == LXR_SEQ_NO_AUTOMATION);
        assert(state.nodes[track][1].destination == LXR_SEQ_NO_AUTOMATION);
    }

    event.track = 2u;
    event.param1_number = 10u;
    event.param1_value = 50u;
    event.param2_number = LXR_SEQ_NO_AUTOMATION;
    assert(lxr_fm1_seq_automation_process(&state, &event, restore, apply, &mock));
    assert(mock.restore_count == 0u && mock.apply_count == 1u);
    assert(state.nodes[2][0].destination == 10u);
    assert(state.nodes[2][1].destination == LXR_SEQ_NO_AUTOMATION);
    assert(mock.last_apply_track == 2u && mock.last_apply_lane == 0u);
    assert(mock.last_apply_destination == 10u && mock.last_apply_value == 50u);

    /* Same destination updates value without restoring the previous target. */
    event.param1_value = 60u;
    event.param2_number = 20u;
    event.param2_value = 70u;
    assert(lxr_fm1_seq_automation_process(&state, &event, restore, apply, &mock));
    assert(mock.restore_count == 0u && mock.apply_count == 3u);
    assert(state.nodes[2][0].destination == 10u);
    assert(state.nodes[2][1].destination == 20u);

    /* Changing a destination restores the old target before applying the new one. */
    event.param1_number = 11u;
    event.param1_value = 80u;
    event.param2_number = LXR_SEQ_NO_AUTOMATION;
    assert(lxr_fm1_seq_automation_process(&state, &event, restore, apply, &mock));
    assert(mock.restore_count == 2u);
    assert(mock.last_restore_track == 2u && mock.last_restore_lane == 1u);
    assert(mock.last_restore_destination == 20u);
    assert(mock.apply_count == 4u);
    assert(state.nodes[2][0].destination == 11u);
    assert(state.nodes[2][1].destination == LXR_SEQ_NO_AUTOMATION);

    assert(lxr_fm1_seq_automation_reset_track(&state, 2u, restore, &mock));
    assert(mock.restore_count == 3u);
    assert(mock.last_restore_lane == 0u && mock.last_restore_destination == 11u);
    assert(state.nodes[2][0].destination == LXR_SEQ_NO_AUTOMATION);
    assert(!lxr_fm1_seq_automation_reset_track(&state, 7u, restore, &mock));

    event.track = 7u;
    assert(!lxr_fm1_seq_automation_process(&state, &event, restore, apply, &mock));
    return 0;
}
