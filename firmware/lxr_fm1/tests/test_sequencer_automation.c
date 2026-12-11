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

    /* Exhaustively compare all 256 stored values with the source-derived
       active modTargets[] whitelist (Off is not an automation destination). */
    for (uint16_t destination = 0u; destination <= 255u; ++destination) {
        const uint8_t d = (uint8_t)destination;
        const uint8_t expected =
            (uint8_t)((((d >= 2u && d <= 5u) ||
                       (d >= 7u && d <= 97u) ||
                       (d >= 100u && d <= 160u) ||
                       (d >= 173u && d <= 214u) ||
                       (d >= 221u && d <= 226u)) &&
                      !(d >= 149u && d <= 154u)) ? 1u : 0u);
        message.status = 0x55u;
        message.data1 = 0x55u;
        assert(lxr_fm1_seq_automation_encode(d, &message) == expected);
        if (expected) {
            assert(message.status == (d >= 128u ?
                   LXR_SEQ_AUTOMATION_MIDI_CC2 : LXR_SEQ_AUTOMATION_MIDI_CC));
            assert(message.data1 == (d >= 128u ? (uint8_t)(d - 128u) : d));
        } else {
            /* Rejected values must not leak a partially encoded message. */
            assert(message.status == 0x55u);
            assert(message.data1 == 0x55u);
        }
    }

    /* Explicit CC/CC2 boundaries and gaps in the original target table. */
    assert(lxr_fm1_seq_automation_encode(127u, &message));
    assert(message.status == LXR_SEQ_AUTOMATION_MIDI_CC);
    assert(message.data1 == 127u);

    assert(lxr_fm1_seq_automation_encode(128u, &message));
    assert(message.status == LXR_SEQ_AUTOMATION_MIDI_CC2);
    assert(message.data1 == 0u);

    /* Velocity destination selectors are listed in modTargets[] but have
       no original CC2 handler case; reject until dedicated protocol exists. */
    for (uint8_t d = 149u; d <= 154u; ++d)
        assert(!lxr_fm1_seq_automation_encode(d, &message));

    assert(lxr_fm1_seq_automation_encode(226u, &message));
    assert(message.status == LXR_SEQ_AUTOMATION_MIDI_CC2);
    assert(message.data1 == 98u);

    assert(!lxr_fm1_seq_automation_encode(0u, &message));
    assert(!lxr_fm1_seq_automation_encode(1u, &message));
    assert(!lxr_fm1_seq_automation_encode(6u, &message));
    assert(!lxr_fm1_seq_automation_encode(98u, &message));
    assert(!lxr_fm1_seq_automation_encode(99u, &message));
    assert(!lxr_fm1_seq_automation_encode(161u, &message));
    assert(!lxr_fm1_seq_automation_encode(172u, &message));
    assert(!lxr_fm1_seq_automation_encode(215u, &message));
    assert(!lxr_fm1_seq_automation_encode(220u, &message));
    assert(!lxr_fm1_seq_automation_encode(227u, &message));
    assert(!lxr_fm1_seq_automation_encode(254u, &message));
    assert(!lxr_fm1_seq_automation_encode(LXR_SEQ_NO_AUTOMATION, &message));
    assert(!lxr_fm1_seq_automation_encode(2u, 0));
    assert(lxr_fm1_seq_automation_destination_supported(2u));
    assert(!lxr_fm1_seq_automation_destination_supported(0u));
    assert(!lxr_fm1_seq_automation_destination_supported(149u));
    {
        uint8_t next = 0u;
        assert(lxr_fm1_seq_automation_next_destination(
            LXR_SEQ_NO_AUTOMATION, 1, &next) && next == 2u);
        assert(lxr_fm1_seq_automation_next_destination(2u, -1, &next) &&
               next == LXR_SEQ_NO_AUTOMATION);
        assert(lxr_fm1_seq_automation_next_destination(148u, 1, &next) &&
               next == 155u);
        assert(lxr_fm1_seq_automation_next_destination(155u, -1, &next) &&
               next == 148u);
        assert(!lxr_fm1_seq_automation_next_destination(204u, 1, &next));
        assert(!lxr_fm1_seq_automation_next_destination(
            LXR_SEQ_NO_AUTOMATION, -1, &next));
    }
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

    /*
     * Invalid destinations are rejected atomically: neither lane applies,
     * no prior destination is restored, and lane state remains unchanged.
     */
    event.track = 2u;
    event.param1_number = 12u;
    event.param1_value = 90u;
    event.param2_number = 150u; /* CC2 velocity target has no original CC handler */
    event.param2_value = 91u;
    {
        const uint8_t old_restore_count = mock.restore_count;
        const uint8_t old_apply_count = mock.apply_count;
        assert(!lxr_fm1_seq_automation_process(&state, &event, restore, apply, &mock));
        assert(mock.restore_count == old_restore_count);
        assert(mock.apply_count == old_apply_count);
        assert(state.nodes[2][0].destination == LXR_SEQ_NO_AUTOMATION);
        assert(state.nodes[2][1].destination == LXR_SEQ_NO_AUTOMATION);
    }

    event.track = 7u;
    assert(!lxr_fm1_seq_automation_process(&state, &event, restore, apply, &mock));
    return 0;
}
