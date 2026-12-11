#include <assert.h>
#include <string.h>
#include "../include/lxr_fm1_sequencer_runtime.h"
#include "../include/lxr_fm1_dsp_automation.h"

static uint8_t dsp_apply_calls;
static uint8_t dsp_restore_calls;

void lxr_fm1_dsp_automation_apply_callback(void *context, uint8_t track,
                                            uint8_t lane, uint8_t destination,
                                            uint8_t value)
{
    (void)context; (void)track; (void)lane; (void)destination; (void)value;
    ++dsp_apply_calls;
}

void lxr_fm1_dsp_automation_restore_callback(void *context, uint8_t track,
                                              uint8_t lane, uint8_t destination)
{
    (void)context; (void)track; (void)lane; (void)destination;
    ++dsp_restore_calls;
}

typedef struct {
    uint32_t random_calls;
    uint8_t voice_off_count;
    uint8_t voice_on_count;
    uint8_t midi_on_count;
    uint8_t midi_off_count;
    uint8_t midi_clock_count;
    uint8_t voice_track;
    uint8_t voice_note;
    uint8_t midi_channel;
    uint8_t midi_note;
    uint8_t midi_velocity;
} mock_t;

static uint32_t random_next(void *context)
{
    mock_t *mock = (mock_t *)context;
    mock->random_calls++;
    return 0u;
}

static void voice_off(void *context, uint8_t track)
{
    mock_t *mock = (mock_t *)context;
    (void)track;
    mock->voice_off_count++;
}

static void voice_on(void *context, uint8_t track, uint8_t note, uint8_t volume)
{
    mock_t *mock = (mock_t *)context;
    mock->voice_on_count++;
    mock->voice_track = track;
    mock->voice_note = note;
    (void)volume;
}

static void midi_on(void *context, uint8_t channel, uint8_t note, uint8_t velocity)
{
    mock_t *mock = (mock_t *)context;
    mock->midi_on_count++;
    mock->midi_channel = channel;
    mock->midi_note = note;
    mock->midi_velocity = velocity;
}

static void midi_off(void *context, uint8_t channel, uint8_t note)
{
    mock_t *mock = (mock_t *)context;
    mock->midi_off_count++;
    mock->midi_channel = channel;
    mock->midi_note = note;
}

static void midi_clock(void *context)
{
    mock_t *mock = (mock_t *)context;
    mock->midi_clock_count++;
}

int main(void)
{
    lxr_fm1_pattern_set_t patterns;
    lxr_fm1_seq_runtime_t runtime;
    lxr_fm1_seq_runtime_ops_t ops;
    mock_t mock;

    memset(&patterns, 0, sizeof(patterns));
    memset(&runtime, 0, sizeof(runtime));
    memset(&ops, 0, sizeof(ops));
    memset(&mock, 0, sizeof(mock));

    patterns.main_steps[0][0] = 1u;
    patterns.steps[0][0][0].volume = (uint8_t)(LXR_SEQ_STEP_ACTIVE_MASK | 96u);
    patterns.steps[0][0][0].probability = 127u;
    patterns.steps[0][0][0].note = 57u;
    /* A zero-filled test pattern is not a valid LXR automation default:
       the original sequencer uses 0xff (NO_AUTOMATION) for both lanes. */
    patterns.steps[0][0][0].param1_number = 10u;
    patterns.steps[0][0][0].param1_value = 55u;
    patterns.steps[0][0][0].param2_number = LXR_SEQ_NO_AUTOMATION;

    ops.dispatch.context = &mock;
    ops.dispatch.voice_note_off = voice_off;
    ops.dispatch.voice_note_on = voice_on;
    ops.dispatch.midi_note_on = midi_on;
    ops.dispatch.midi_note_off = midi_off;
    ops.send_midi_clock = midi_clock;

    assert(lxr_fm1_seq_runtime_init(&runtime, &patterns, 0,
                                    random_next, &mock, &ops, 0u));
    assert(lxr_fm1_seq_dispatch_set_track_midi(&runtime.dispatch, 0u, 3u, 0u));
    lxr_fm1_seq_dispatch_set_tx_filter(&runtime.dispatch, LXR_SEQ_MIDI_TX_NOTE_FILTER);
    assert(lxr_fm1_seq_runtime_start(&runtime, 1000u));
    assert(runtime.playback.running == 1u);
    assert(runtime.ops.dispatch.automation_apply == lxr_fm1_dsp_automation_apply_callback);
    assert(runtime.ops.dispatch.automation_restore == lxr_fm1_dsp_automation_restore_callback);

    /* The first scheduler tick emits the first active LXR substep. */
    assert(lxr_fm1_seq_runtime_tick(&runtime, 1000u));
    assert(runtime.event_count == 1u);
    assert(mock.voice_off_count == 1u && mock.voice_on_count == 1u);
    assert(mock.voice_track == 0u && mock.voice_note == 57u);
    assert(mock.midi_on_count == 1u);
    assert(mock.midi_channel == 3u && mock.midi_note == 57u && mock.midi_velocity == 96u);
    assert(mock.midi_clock_count == 1u);
    assert(mock.random_calls == 1u);
    assert(dsp_apply_calls == 1u);

    /* The LXR internal clock advances one sequencer step every third 96-PPQ tick. */
    assert(lxr_fm1_seq_runtime_tick(&runtime, 1025u));
    assert(runtime.playback.step_index[0] == 0u);
    assert(lxr_fm1_seq_runtime_tick(&runtime, 1050u));
    assert(runtime.playback.step_index[0] == 0u);
    assert(lxr_fm1_seq_runtime_tick(&runtime, 1075u));
    assert(runtime.playback.step_index[0] == 1u);
    assert(runtime.event_count == 0u);

    assert(lxr_fm1_seq_runtime_stop(&runtime));
    assert(runtime.playback.running == 0u);
    assert(mock.midi_off_count == 1u);
    assert(lxr_fm1_seq_automation_reset_track(&runtime.automation, 0u,
        runtime.ops.dispatch.automation_restore, runtime.ops.dispatch.context));
    assert(dsp_restore_calls == 1u);
    assert(mock.midi_channel == 3u && mock.midi_note == 57u);
    assert(runtime.last_error == 0u);

    assert(!lxr_fm1_seq_runtime_tick(0, 1200u));
    assert(!lxr_fm1_seq_runtime_start(0, 1200u));
    return 0;
}
