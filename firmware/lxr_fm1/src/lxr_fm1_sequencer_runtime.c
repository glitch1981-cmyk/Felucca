/*
 * FM-1 LXR sequencer runtime coordinator.
 *
 * FM-1-owned glue for the source-derived LXR clock, playback, automation and
 * voice/MIDI dispatch modules. DSP callbacks execute from the sequencer task,
 * never from the audio ISR.
 */
#include "lxr_fm1_sequencer_runtime.h"
#include "lxr_fm1_dsp_automation.h"

static void runtime_advance_step(void *context)
{
    lxr_fm1_seq_runtime_t *runtime = (lxr_fm1_seq_runtime_t *)context;
    uint8_t i;

    if (runtime == 0 || runtime->last_error != 0u)
        return;

    if (!lxr_fm1_seq_playback_advance(&runtime->playback,
                                      runtime->patterns,
                                      runtime->temp_pattern,
                                      runtime->next_random,
                                      runtime->random_context,
                                      runtime->events,
                                      &runtime->event_count,
                                      &runtime->master_bar_boundary,
                                      &runtime->pattern_changed)) {
        runtime->last_error = 1u;
        return;
    }

    for (i = 0u; i < runtime->event_count; ++i) {
        if (!lxr_fm1_seq_dispatch_event(&runtime->dispatch,
                                        &runtime->automation,
                                        &runtime->events[i],
                                        &runtime->ops.dispatch)) {
            runtime->last_error = 2u;
            return;
        }
    }
}

static void runtime_send_midi_clock(void *context)
{
    lxr_fm1_seq_runtime_t *runtime = (lxr_fm1_seq_runtime_t *)context;
    if (runtime != 0 && runtime->ops.send_midi_clock != 0)
        runtime->ops.send_midi_clock(runtime->ops.dispatch.context);
}

uint8_t lxr_fm1_seq_runtime_init(lxr_fm1_seq_runtime_t *runtime,
                                 lxr_fm1_pattern_set_t *patterns,
                                 const lxr_fm1_temp_pattern_t *temp_pattern,
                                 lxr_fm1_seq_random_fn next_random,
                                 void *random_context,
                                 const lxr_fm1_seq_runtime_ops_t *ops,
                                 uint8_t active_pattern)
{
    if (runtime == 0 || patterns == 0 || next_random == 0 || ops == 0)
        return 0u;

    runtime->patterns = patterns;
    runtime->temp_pattern = temp_pattern;
    runtime->next_random = next_random;
    runtime->random_context = random_context;
    runtime->ops = *ops;

    /* Use the real original-LXR DSP automation bridge by default. An
       application may still inject explicit callbacks for isolated tests
       or an alternate host, but production runtime must not silently leave
       automation lanes disconnected. */
    if (runtime->ops.dispatch.automation_apply == 0)
        runtime->ops.dispatch.automation_apply =
            lxr_fm1_dsp_automation_apply_callback;
    if (runtime->ops.dispatch.automation_restore == 0)
        runtime->ops.dispatch.automation_restore =
            lxr_fm1_dsp_automation_restore_callback;

    runtime->event_count = 0u;
    runtime->master_bar_boundary = 0u;
    runtime->pattern_changed = 0u;
    runtime->last_error = 0u;

    if (!lxr_fm1_seq_playback_init(&runtime->playback, patterns, active_pattern) ||
        !lxr_fm1_seq_clock_init(&runtime->clock))
        return 0u;

    lxr_fm1_seq_dispatch_init(&runtime->dispatch);
    lxr_fm1_seq_automation_init(&runtime->automation);
    return 1u;
}

void lxr_fm1_seq_runtime_set_temp_pattern(lxr_fm1_seq_runtime_t *runtime,
                                          const lxr_fm1_temp_pattern_t *temp_pattern,
                                          uint8_t available)
{
    if (runtime == 0)
        return;
    runtime->temp_pattern = temp_pattern;
    lxr_fm1_seq_playback_set_new_pattern_available(&runtime->playback, available);
}

uint8_t lxr_fm1_seq_runtime_start(lxr_fm1_seq_runtime_t *runtime,
                                  uint32_t now_ticks)
{
    if (runtime == 0 || runtime->patterns == 0)
        return 0u;
    if (!lxr_fm1_seq_playback_set_running(&runtime->playback,
                                          runtime->patterns, 1u))
        return 0u;

    lxr_fm1_seq_clock_on_start(&runtime->clock);
    /* Anchor the first interval to the actual transport start timestamp. */
    runtime->clock.last_tick = now_ticks;
    runtime->clock.delta_t = 0.0f;
    runtime->last_error = 0u;
    return 1u;
}

uint8_t lxr_fm1_seq_runtime_stop(lxr_fm1_seq_runtime_t *runtime)
{
    if (runtime == 0 || runtime->patterns == 0)
        return 0u;
    if (!lxr_fm1_seq_playback_set_running(&runtime->playback,
                                          runtime->patterns, 0u))
        return 0u;

    lxr_fm1_seq_clock_on_stop(&runtime->clock);
    runtime->event_count = 0u;
    runtime->last_error = 0u;
    return lxr_fm1_seq_dispatch_all_notes_off(&runtime->dispatch,
                                               &runtime->ops.dispatch);
}

uint8_t lxr_fm1_seq_runtime_tick(lxr_fm1_seq_runtime_t *runtime,
                                 uint32_t now_ticks)
{
    uint8_t result;
    if (runtime == 0)
        return 0u;
    runtime->last_error = 0u;
    result = lxr_fm1_seq_clock_tick(&runtime->clock,
                                    &runtime->playback,
                                    now_ticks,
                                    runtime_advance_step,
                                    runtime_send_midi_clock,
                                    runtime);
    return (uint8_t)(result && runtime->last_error == 0u);
}

uint8_t lxr_fm1_seq_runtime_midi_clock_received(lxr_fm1_seq_runtime_t *runtime,
                                                 uint32_t now_ticks,
                                                 uint16_t *updated_bpm)
{
    if (runtime == 0)
        return 0u;
    runtime->last_error = 0u;
    if (!lxr_fm1_seq_clock_midi_clock_received(&runtime->clock,
                                               &runtime->playback,
                                               now_ticks,
                                               runtime_advance_step,
                                               runtime,
                                               updated_bpm))
        return 0u;
    return (uint8_t)(runtime->last_error == 0u);
}
