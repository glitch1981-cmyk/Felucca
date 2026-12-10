#include <assert.h>
#include <string.h>
#include "../include/lxr_fm1_sequencer_dispatch.h"

typedef struct {
    uint16_t trigger_off_mask;
    uint16_t voice_off_mask;
    uint8_t voice_on_count;
    uint8_t voice_track;
    uint8_t voice_note;
    uint8_t voice_volume;
    uint8_t midi_on_count;
    uint8_t midi_off_count;
    uint8_t midi_channel;
    uint8_t midi_note;
    uint8_t midi_velocity;
    uint8_t automation_apply_count;
    uint8_t automation_restore_count;
} mock_t;

static void trigger_off(void *context, uint8_t voice)
{
    mock_t *mock = (mock_t *)context;
    mock->trigger_off_mask |= (uint16_t)1u << voice;
}

static void voice_note_off(void *context, uint8_t track)
{
    mock_t *mock = (mock_t *)context;
    mock->voice_off_mask |= (uint16_t)1u << track;
}

static void voice_note_on(void *context, uint8_t track, uint8_t note, uint8_t volume)
{
    mock_t *mock = (mock_t *)context;
    mock->voice_on_count++;
    mock->voice_track = track;
    mock->voice_note = note;
    mock->voice_volume = volume;
}

static void midi_note_on(void *context, uint8_t channel, uint8_t note, uint8_t velocity)
{
    mock_t *mock = (mock_t *)context;
    mock->midi_on_count++;
    mock->midi_channel = channel;
    mock->midi_note = note;
    mock->midi_velocity = velocity;
}

static void midi_note_off(void *context, uint8_t channel, uint8_t note)
{
    mock_t *mock = (mock_t *)context;
    mock->midi_off_count++;
    mock->midi_channel = channel;
    mock->midi_note = note;
}

static void automation_restore(void *context, uint8_t track, uint8_t lane, uint8_t destination)
{
    mock_t *mock = (mock_t *)context;
    (void)track; (void)lane; (void)destination;
    mock->automation_restore_count++;
}

static void automation_apply(void *context, uint8_t track, uint8_t lane,
                             uint8_t destination, uint8_t value)
{
    mock_t *mock = (mock_t *)context;
    (void)track; (void)lane; (void)destination; (void)value;
    mock->automation_apply_count++;
}

int main(void)
{
    lxr_fm1_seq_dispatch_state_t state;
    lxr_fm1_seq_automation_state_t automation;
    lxr_fm1_seq_trigger_event_t event;
    lxr_fm1_seq_dispatch_ops_t ops;
    mock_t mock;

    memset(&mock, 0, sizeof(mock));
    memset(&event, 0, sizeof(event));
    memset(&ops, 0, sizeof(ops));
    ops.context = &mock;
    ops.trigger_off = trigger_off;
    ops.voice_note_off = voice_note_off;
    ops.voice_note_on = voice_note_on;
    ops.midi_note_on = midi_note_on;
    ops.midi_note_off = midi_note_off;
    ops.automation_restore = automation_restore;
    ops.automation_apply = automation_apply;

    lxr_fm1_seq_dispatch_init(&state);
    lxr_fm1_seq_automation_init(&automation);
    assert(lxr_fm1_seq_dispatch_set_track_midi(&state, 2u, 5u, 0u));
    assert(lxr_fm1_seq_dispatch_set_track_midi(&state, 5u, 6u, 72u));
    assert(lxr_fm1_seq_dispatch_set_track_midi(&state, 6u, 7u, 0u));
    assert(!lxr_fm1_seq_dispatch_set_track_midi(&state, 7u, 0u, 0u));
    assert(!lxr_fm1_seq_dispatch_set_track_midi(&state, 2u, 16u, 0u));
    lxr_fm1_seq_dispatch_set_tx_filter(&state, LXR_SEQ_MIDI_TX_NOTE_FILTER);

    event.track = 2u;
    event.note = 60u;
    event.volume = 100u;
    event.midi_velocity = 70u;
    event.param1_number = 12u;
    event.param1_value = 33u;
    event.param2_number = LXR_SEQ_NO_AUTOMATION;
    assert(lxr_fm1_seq_dispatch_event(&state, &automation, &event, &ops));
    assert((mock.trigger_off_mask & (1u << 2)) != 0u);
    assert((mock.voice_off_mask & (1u << 2)) != 0u);
    assert(mock.voice_on_count == 1u && mock.voice_track == 2u);
    assert(mock.voice_note == 60u && mock.voice_volume == 100u);
    assert(mock.midi_on_count == 1u);
    assert(mock.midi_channel == 5u && mock.midi_note == 60u && mock.midi_velocity == 70u);
    assert((state.midi_notes_on & (1u << 5)) != 0u);
    assert(mock.automation_apply_count == 1u);

    /* Hi-hat tracks choke both physical voices before triggering either one. */
    event.track = 5u;
    event.note = 61u;
    event.volume = 80u;
    event.midi_velocity = 55u;
    event.param1_number = LXR_SEQ_NO_AUTOMATION;
    assert(lxr_fm1_seq_dispatch_event(&state, &automation, &event, &ops));
    assert((mock.trigger_off_mask & (1u << 5)) != 0u);
    assert((mock.trigger_off_mask & (1u << 6)) != 0u);
    assert(mock.voice_track == 5u && mock.voice_note == 61u && mock.voice_volume == 80u);
    assert(mock.midi_channel == 6u && mock.midi_note == 72u && mock.midi_velocity == 55u);

    event.track = 6u;
    event.note = 62u;
    event.midi_velocity = 44u;
    assert(lxr_fm1_seq_dispatch_event(&state, &automation, &event, &ops));
    assert(mock.voice_track == 6u && mock.voice_note == 62u);
    assert(mock.midi_channel == 7u && mock.midi_note == 62u && mock.midi_velocity == 44u);

    /* MIDI TX filter suppresses note-on only; internal voices still trigger. */
    lxr_fm1_seq_dispatch_set_tx_filter(&state, 0u);
    event.track = 2u;
    event.note = 63u;
    assert(lxr_fm1_seq_dispatch_event(&state, &automation, &event, &ops));
    assert(mock.voice_note == 63u);
    assert(mock.midi_on_count == 3u);
    /* Retriggering the active track sends MIDI note-off before the new note. */
    assert(mock.midi_off_count == 1u);
    assert(mock.midi_channel == 5u && mock.midi_note == 60u);
    assert((state.active_voices & (1u << 2)) != 0u);

    assert(lxr_fm1_seq_dispatch_midi_note_off(&state, 6u, &ops));
    assert(mock.midi_off_count == 2u);
    assert(mock.midi_channel == 6u && mock.midi_note == 72u);
    assert((state.midi_notes_on & (1u << 6)) == 0u);

    assert(lxr_fm1_seq_dispatch_all_notes_off(&state, &ops));
    assert(mock.midi_off_count == 3u);
    assert(mock.midi_channel == 7u && mock.midi_note == 62u);
    assert(state.midi_notes_on == 0u);
    assert(state.active_voices == 0u);
    assert((mock.voice_off_mask & (1u << 2)) != 0u);
    assert((mock.voice_off_mask & (1u << 5)) != 0u);
    assert((mock.voice_off_mask & (1u << 6)) != 0u);
    assert((mock.trigger_off_mask & (1u << 5)) != 0u);
    assert((mock.trigger_off_mask & (1u << 6)) != 0u);

    assert(!lxr_fm1_seq_dispatch_midi_note_off(&state, 16u, &ops));
    event.track = 7u;
    assert(!lxr_fm1_seq_dispatch_event(&state, &automation, &event, &ops));
    return 0;
}
