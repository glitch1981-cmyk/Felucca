/* Copyright 2013 Julian Schmidt. FM-1 navigation adapts the original LXR
 * voice/page model to Felucca's normalized panel roles. See LICENSES/LXR.txt.
 */
#include "lxr_fm1_ui_state.h"
#include "lxr_fm1_ui_pages.h"
#include "lxr_fm1_dsp_automation.h"

static uint8_t step_clamped(uint8_t current, int32_t delta, uint8_t maximum)
{
    if (delta > 0 && current < maximum)
        return (uint8_t)(current + 1u);
    if (delta < 0 && current > 0u)
        return (uint8_t)(current - 1u);
    return current;
}

void lxr_fm1_ui_state_init(lxr_fm1_ui_state_t *state)
{
    if (state == 0)
        return;
    state->track = 0u;
    state->page = 0u;
    state->bank = 0u;
    lxr_fm1_ui_parameter_context_init(&state->parameters);
}

uint8_t lxr_fm1_ui_state_turn_algorithm(lxr_fm1_ui_state_t *state, int32_t delta)
{
    uint8_t next;
    if (state == 0 || delta == 0)
        return 0u;
    next = step_clamped(state->track, delta, LXR_FM1_UI_TRACK_COUNT - 1u);
    if (next == state->track)
        return 0u;
    state->track = next;
    return 1u;
}

uint8_t lxr_fm1_ui_state_turn_select(lxr_fm1_ui_state_t *state, int32_t delta)
{
    uint8_t next;
    if (state == 0 || delta == 0)
        return 0u;
    next = step_clamped(state->page, delta, LXR_FM1_UI_VOICE_PAGE_COUNT - 1u);
    if (next == state->page)
        return 0u;
    state->page = next;
    return 1u;
}

uint8_t lxr_fm1_ui_state_set_bank(lxr_fm1_ui_state_t *state, uint8_t bank)
{
    if (state == 0 || bank > 1u || state->bank == bank)
        return 0u;
    state->bank = bank;
    return 1u;
}

uint16_t lxr_fm1_ui_state_knob_parameter(const lxr_fm1_ui_state_t *state,
                                         uint8_t knob)
{
    const lxr_fm1_ui_page_desc_t *page;
    if (state == 0 || state->track >= LXR_FM1_UI_TRACK_COUNT ||
        state->page >= LXR_FM1_UI_VOICE_PAGE_COUNT)
        return PAR_NONE;
    page = lxr_fm1_ui_voice_page(state->track, state->page);
    return lxr_fm1_ui_page_knob_parameter(page, state->bank, knob);
}

static uint8_t current_value(const lxr_fm1_ui_state_t *state, uint16_t parameter)
{
    if (parameter >= PAR_VEL_DEST_1 && parameter <= PAR_VEL_DEST_6)
        return state->parameters.velocity_target_index[parameter - PAR_VEL_DEST_1];
    if (parameter >= PAR_VOICE_LFO1 && parameter <= PAR_VOICE_LFO6)
        return state->parameters.lfo_voice[parameter - PAR_VOICE_LFO1];
    if (parameter >= PAR_TARGET_LFO1 && parameter <= PAR_TARGET_LFO6)
        return state->parameters.lfo_target_index[parameter - PAR_TARGET_LFO1];
    return lxr_fm1_dsp_get_sound_parameter(parameter);
}

uint8_t lxr_fm1_ui_state_turn_knob(lxr_fm1_ui_state_t *state,
                                   uint8_t knob,
                                   int8_t delta)
{
    uint16_t parameter;
    uint8_t next;
    if (state == 0 || delta == 0)
        return 0u;
    parameter = lxr_fm1_ui_state_knob_parameter(state, knob);
    if (parameter == PAR_NONE)
        return 0u;
    return lxr_fm1_ui_adjust_and_apply_parameter(
        &state->parameters, parameter, current_value(state, parameter),
        delta, &next);
}
