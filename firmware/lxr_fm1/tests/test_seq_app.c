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
    assert(lxr_fm1_seq_app_ready() == 0u);
    assert(lxr_fm1_seq_app_start(1000u) == 0u);
    assert(lxr_fm1_seq_app_init() == 1u);
    assert(lxr_fm1_seq_app_ready() == 1u);

    /* An empty power-on pattern must never fire any of the seven DSP voices. */
    assert(lxr_fm1_seq_app_start(1000u) == 1u);
    lxr_fm1_seq_app_tick(1000u);
    lxr_fm1_seq_app_tick(1025u);
    lxr_fm1_seq_app_tick(1050u);
    lxr_fm1_seq_app_tick(1075u);
    assert(voice_triggers == 0u);

    assert(lxr_fm1_seq_app_stop() == 1u);
    assert(lxr_fm1_seq_app_stop() == 1u);
    return 0;
}
