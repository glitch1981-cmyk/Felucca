#include <assert.h>
#include <stdint.h>
#include "lxr_fm1_seq_app.h"
#include "lxr_fm1_seq_dsp_adapter.h"
#include "lxr_fm1_dsp_automation.h"

static uint8_t voice_triggers;

static void voice_on(void *context, uint8_t track, uint8_t note, uint8_t volume)
{
    (void)context; (void)track; (void)note; (void)volume;
    ++voice_triggers;
}

void lxr_fm1_rng_init(void) {}
uint32_t lxr_fm1_rng32(void) { return 0x12345678u; }

uint8_t lxr_fm1_seq_dsp_adapter_init(lxr_fm1_seq_runtime_ops_t *ops)
{
    if (ops == 0)
        return 0u;
    ops->dispatch.voice_note_on = voice_on;
    return 1u;
}

void lxr_fm1_dsp_automation_apply_callback(void *context, uint8_t track,
                                            uint8_t lane, uint8_t destination,
                                            uint8_t value)
{
    (void)context; (void)track; (void)lane; (void)destination; (void)value;
}

void lxr_fm1_dsp_automation_restore_callback(void *context, uint8_t track,
                                              uint8_t lane, uint8_t destination)
{
    (void)context; (void)track; (void)lane; (void)destination;
}

int main(void)
{
    lxr_fm1_step_t step;
    assert(lxr_fm1_seq_app_ready() == 0u);
    assert(lxr_fm1_seq_app_start(1000u) == 0u);
    assert(lxr_fm1_seq_app_init() == 1u);
    assert(lxr_fm1_seq_app_ready() == 1u);
    assert(lxr_fm1_seq_app_running() == 0u);

    /* The UI adapter exposes real LXR step data without leaking storage pointers. */
    assert(lxr_fm1_seq_app_active_pattern() == 0u);
    assert(lxr_fm1_seq_app_step_read(0u, 0u, 0u, &step) == 1u);
    assert(!lxr_fm1_step_is_active(&step));
    assert(lxr_fm1_seq_app_main_step_active(0u, 0u, 0u) == 0u);
    assert(lxr_fm1_seq_app_step_toggle(0u, 0u, 0u) == 1u);
    assert(lxr_fm1_seq_app_main_step_active(0u, 0u, 0u) == 1u);
    assert(lxr_fm1_seq_app_step_toggle(0u, 0u, 1u) == 1u);
    assert(lxr_fm1_seq_app_step_toggle(0u, 0u, 0u) == 1u);
    assert(lxr_fm1_seq_app_main_step_active(0u, 0u, 0u) == 1u);
    assert(lxr_fm1_seq_app_step_toggle(0u, 0u, 1u) == 1u);
    assert(lxr_fm1_seq_app_main_step_active(0u, 0u, 0u) == 0u);
    assert(lxr_fm1_seq_app_step_toggle(0u, 0u, 0u) == 1u);
    assert(lxr_fm1_seq_app_step_read(0u, 0u, 0u, &step) == 1u);
    assert(lxr_fm1_step_is_active(&step));
    assert(lxr_fm1_seq_app_step_write(0u, 0u, 0u,
           LXR_FM1_SEQ_FIELD_VOLUME, 72u) == 1u);
    assert(lxr_fm1_seq_app_step_read(0u, 0u, 0u, &step) == 1u);
    assert(lxr_fm1_step_is_active(&step));
    assert(lxr_fm1_step_volume(&step) == 72u);
    assert(lxr_fm1_seq_app_step_write(0u, 0u, 0u,
           LXR_FM1_SEQ_FIELD_NOTE, 91u) == 1u);
    assert(lxr_fm1_seq_app_step_read(0u, 0u, 0u, &step) == 1u);
    assert(step.note == 91u);
    assert(lxr_fm1_seq_app_step_write(0u, 0u, 0u,
           LXR_FM1_SEQ_FIELD_P1_DEST, LXR_SEQ_NO_AUTOMATION) == 1u);
    assert(lxr_fm1_seq_app_step_write(0u, 0u, 0u,
           LXR_FM1_SEQ_FIELD_P1_VALUE, 127u) == 1u);
    assert(lxr_fm1_seq_app_step_write(0u, 0u, 0u,
           LXR_FM1_SEQ_FIELD_NOTE, 128u) == 0u);
    assert(lxr_fm1_seq_app_step_write(0u, 0u, 0u,
           LXR_FM1_SEQ_FIELD_PROBABILITY, 255u) == 0u);
    assert(lxr_fm1_seq_app_step_write(0u, 0u, 0u,
           LXR_FM1_SEQ_FIELD_P1_DEST, 204u) == 1u);
    assert(lxr_fm1_seq_app_step_write(0u, 0u, 0u,
           LXR_FM1_SEQ_FIELD_P2_DEST, 204u) == 1u);
    assert(lxr_fm1_seq_app_step_write(0u, 0u, 0u,
           LXR_FM1_SEQ_FIELD_P2_DEST, 205u) == 0u);
    assert(lxr_fm1_seq_app_step_write(0u, 0u, 0u,
           LXR_FM1_SEQ_FIELD_P2_DEST, 254u) == 0u);
    assert(lxr_fm1_seq_app_step_write(0u, 0u, 0u,
           (lxr_fm1_seq_field_t)99, 1u) == 0u);
    assert(lxr_fm1_seq_app_step_read(LXR_SEQ_NUM_PATTERNS, 0u, 0u, &step) == 0u);
    assert(lxr_fm1_seq_app_select_pattern(1u) == 1u);
    assert(lxr_fm1_seq_app_active_pattern() == 1u);

    /* An empty power-on pattern must never fire any of the seven DSP voices. */
    assert(lxr_fm1_seq_app_start(1000u) == 1u);
    assert(lxr_fm1_seq_app_running() == 1u);
    assert(lxr_fm1_seq_app_select_pattern(2u) == 0u); /* no live pattern switch mid-run */
    lxr_fm1_seq_app_tick(1000u);
    lxr_fm1_seq_app_tick(1025u);
    lxr_fm1_seq_app_tick(1050u);
    lxr_fm1_seq_app_tick(1075u);
    assert(voice_triggers == 0u);

    assert(lxr_fm1_seq_app_stop() == 1u);
    assert(lxr_fm1_seq_app_running() == 0u);

    /* A panel-created step must pass the original main-step gate and reach
       the DSP voice adapter on the first sequencer clock tick. */
    assert(lxr_fm1_seq_app_select_pattern(2u) == 1u);
    assert(lxr_fm1_seq_app_step_toggle(2u, 0u, 0u) == 1u);
    assert(lxr_fm1_seq_app_main_step_active(2u, 0u, 0u) == 1u);
    assert(lxr_fm1_seq_app_start(2000u) == 1u);
    lxr_fm1_seq_app_tick(2000u);
    assert(voice_triggers == 1u);
    assert(lxr_fm1_seq_app_stop() == 1u);
    assert(lxr_fm1_seq_app_running() == 0u);
    return 0;
}
