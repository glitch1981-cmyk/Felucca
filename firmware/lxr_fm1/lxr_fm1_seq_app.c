/* SPDX-License-Identifier: GPL-3.0-only
 * FM-1 application-owned LXR sequencer state.
 *
 * Pattern storage lives in the linker-managed POOL, not the 72 KiB RAM
 * region touched by the audio and input interrupt paths. The sequencer is
 * serviced by main.c and never called from audio.c's ALNK0 ISR.
 */
#include <stdint.h>
#include <string.h>

#include "lxr_fm1_seq_app.h"
#include "lxr_fm1_rng.h"
#include "lxr_fm1_sequencer_runtime.h"
#include "lxr_fm1_seq_dsp_adapter.h"
#include "lxr_fm1_sequencer_edit.h"

static lxr_fm1_pattern_set_t lxr_patterns
    __attribute__((section(".pool"), aligned(4)));
static lxr_fm1_temp_pattern_t lxr_temp_pattern
    __attribute__((section(".pool"), aligned(4)));
static lxr_fm1_seq_runtime_t lxr_runtime;
static uint8_t lxr_ready;

static uint32_t app_random(void *context)
{
    (void)context;
    return lxr_fm1_rng32();
}

static void initialize_empty_patterns(void)
{
    uint8_t pattern;
    uint8_t track;
    uint16_t step_index;

    memset(&lxr_patterns, 0, sizeof(lxr_patterns));
    memset(&lxr_temp_pattern, 0, sizeof(lxr_temp_pattern));

    /* Empty means no active triggers and no enabled main steps. Still seed
       every step with valid original-LXR defaults for immediate editing. */
    for (pattern = 0u; pattern < LXR_SEQ_NUM_PATTERNS; ++pattern) {
        lxr_patterns.settings[pattern].change_bar = 0u;
        lxr_patterns.settings[pattern].next_pattern = pattern;
        for (track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track) {
            lxr_patterns.length_rotate[pattern][track].value = 0u;
            for (step_index = 0u; step_index < LXR_SEQ_NUM_STEPS; ++step_index) {
                lxr_fm1_step_t *step =
                    &lxr_patterns.steps[pattern][track][step_index];
                step->volume = LXR_SEQ_DEFAULT_VOLUME;
                step->probability = LXR_SEQ_DEFAULT_PROBABILITY;
                step->note = LXR_SEQ_DEFAULT_NOTE;
                step->param1_number = LXR_SEQ_NO_AUTOMATION;
                step->param1_value = 0u;
                step->param2_number = LXR_SEQ_NO_AUTOMATION;
                step->param2_value = 0u;
            }
        }
    }

    lxr_temp_pattern.settings.change_bar = 0u;
    lxr_temp_pattern.settings.next_pattern = 0u;
    for (track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track) {
        lxr_temp_pattern.length_rotate[track].value = 0u;
        for (step_index = 0u; step_index < LXR_SEQ_NUM_STEPS; ++step_index) {
            lxr_fm1_step_t *step = &lxr_temp_pattern.steps[track][step_index];
            step->volume = LXR_SEQ_DEFAULT_VOLUME;
            step->probability = LXR_SEQ_DEFAULT_PROBABILITY;
            step->note = LXR_SEQ_DEFAULT_NOTE;
            step->param1_number = LXR_SEQ_NO_AUTOMATION;
            step->param1_value = 0u;
            step->param2_number = LXR_SEQ_NO_AUTOMATION;
            step->param2_value = 0u;
        }
    }
}

uint8_t lxr_fm1_seq_app_init(void)
{
    lxr_fm1_seq_runtime_ops_t ops;

    lxr_ready = 0u;
    memset(&ops, 0, sizeof(ops));
    initialize_empty_patterns();

    if (!lxr_fm1_seq_dsp_adapter_init(&ops))
        return 0u;
    if (!lxr_fm1_seq_runtime_init(&lxr_runtime,
                                 &lxr_patterns,
                                 &lxr_temp_pattern,
                                 app_random,
                                 0,
                                 &ops,
                                 0u))
        return 0u;

    lxr_ready = 1u;
    return 1u;
}

void lxr_fm1_seq_app_tick(uint32_t now_ms)
{
    if (lxr_ready && lxr_runtime.playback.running)
        (void)lxr_fm1_seq_runtime_tick(&lxr_runtime, now_ms);
}

uint8_t lxr_fm1_seq_app_start(uint32_t now_ms)
{
    if (!lxr_ready)
        return 0u;
    return lxr_fm1_seq_runtime_start(&lxr_runtime, now_ms);
}

uint8_t lxr_fm1_seq_app_stop(void)
{
    if (!lxr_ready)
        return 0u;
    return lxr_fm1_seq_runtime_stop(&lxr_runtime);
}

uint8_t lxr_fm1_seq_app_ready(void)
{
    return lxr_ready;
}

uint8_t lxr_fm1_seq_app_active_pattern(void)
{
    return lxr_ready ? lxr_runtime.playback.active_pattern : 0u;
}

uint8_t lxr_fm1_seq_app_select_pattern(uint8_t pattern)
{
    uint8_t track;
    if (!lxr_ready || pattern >= LXR_SEQ_NUM_PATTERNS ||
        lxr_runtime.playback.running)
        return 0u;
    lxr_runtime.playback.active_pattern = pattern;
    lxr_runtime.playback.pending_pattern = pattern;
    lxr_runtime.playback.load_pending_flag = 0u;
    lxr_runtime.playback.new_pattern_available = 0u;
    for (track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track)
        lxr_runtime.playback.step_index[track] = 0xffu;
    return 1u;
}

uint8_t lxr_fm1_seq_app_step_read(uint8_t pattern, uint8_t track,
                                  uint8_t substep, lxr_fm1_step_t *step)
{
    if (!lxr_ready || step == 0 || pattern >= LXR_SEQ_NUM_PATTERNS ||
        track >= LXR_SEQ_NUM_TRACKS || substep >= LXR_SEQ_NUM_STEPS)
        return 0u;
    *step = lxr_patterns.steps[pattern][track][substep];
    return 1u;
}

uint8_t lxr_fm1_seq_app_step_write(uint8_t pattern, uint8_t track,
                                   uint8_t substep, lxr_fm1_seq_field_t field,
                                   uint8_t value)
{
    lxr_fm1_step_t *step;
    if (!lxr_ready || pattern >= LXR_SEQ_NUM_PATTERNS ||
        track >= LXR_SEQ_NUM_TRACKS || substep >= LXR_SEQ_NUM_STEPS)
        return 0u;
    step = &lxr_patterns.steps[pattern][track][substep];
    switch (field) {
    case LXR_FM1_SEQ_FIELD_VOLUME:
        if (value > 127u) return 0u;
        step->volume = (uint8_t)((step->volume & LXR_SEQ_STEP_ACTIVE_MASK) | value);
        break;
    case LXR_FM1_SEQ_FIELD_NOTE:
        if (value > 127u) return 0u;
        step->note = value;
        break;
    case LXR_FM1_SEQ_FIELD_PROBABILITY:
        if (value > 127u) return 0u;
        step->probability = value;
        break;
    case LXR_FM1_SEQ_FIELD_P1_DEST:
        if (value > 204u && value != LXR_SEQ_NO_AUTOMATION) return 0u;
        step->param1_number = value;
        break;
    case LXR_FM1_SEQ_FIELD_P1_VALUE:
        if (value > 127u) return 0u;
        step->param1_value = value;
        break;
    case LXR_FM1_SEQ_FIELD_P2_DEST:
        if (value > 204u && value != LXR_SEQ_NO_AUTOMATION) return 0u;
        step->param2_number = value;
        break;
    case LXR_FM1_SEQ_FIELD_P2_VALUE:
        if (value > 127u) return 0u;
        step->param2_value = value;
        break;
    default: return 0u;
    }
    return 1u;
}

uint8_t lxr_fm1_seq_app_step_toggle(uint8_t pattern, uint8_t track,
                                    uint8_t substep)
{
    uint8_t group;
    uint8_t offset;
    uint8_t active = 0u;
    uint16_t group_mask;
    if (!lxr_ready || pattern >= LXR_SEQ_NUM_PATTERNS ||
        track >= LXR_SEQ_NUM_TRACKS || substep >= LXR_SEQ_NUM_STEPS)
        return 0u;
    if (!lxr_fm1_seq_toggle_step(&lxr_patterns, pattern, track, substep))
        return 0u;

    /* Playback gates each group of eight substeps through main_steps.
       Keep that original LXR gate synchronized with direct panel editing. */
    group = (uint8_t)(substep / LXR_SEQ_SUBSTEPS);
    group_mask = (uint16_t)1u << group;
    for (offset = 0u; offset < LXR_SEQ_SUBSTEPS; ++offset) {
        uint8_t index = (uint8_t)(group * LXR_SEQ_SUBSTEPS + offset);
        if (lxr_fm1_step_is_active(&lxr_patterns.steps[pattern][track][index])) {
            active = 1u;
            break;
        }
    }
    if (active)
        lxr_patterns.main_steps[pattern][track] |= group_mask;
    else
        lxr_patterns.main_steps[pattern][track] &= (uint16_t)~group_mask;
    return 1u;
}

uint8_t lxr_fm1_seq_app_main_step_active(uint8_t pattern, uint8_t track,
                                         uint8_t main_step)
{
    if (!lxr_ready || pattern >= LXR_SEQ_NUM_PATTERNS ||
        track >= LXR_SEQ_NUM_TRACKS || main_step >= LXR_SEQ_MAIN_STEPS)
        return 0u;
    return (uint8_t)((lxr_patterns.main_steps[pattern][track] &
                      ((uint16_t)1u << main_step)) != 0u);
}

uint8_t lxr_fm1_seq_app_running(void)
{
    return (uint8_t)(lxr_ready && lxr_runtime.playback.running);
}
