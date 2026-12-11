/* Copyright 2013 Julian Schmidt. FM-1 navigation adapts the original LXR
 * voice/page model to Felucca's normalized panel roles. See LICENSES/LXR.txt.
 */
#include "lxr_fm1_ui_state.h"
#include "lxr_fm1_ui_pages.h"
#include "lxr_fm1_dsp_automation.h"
#include "lxr_fm1_ui_value_format.h"
#include "lxr_fm1_seq_app.h"

static uint8_t step_clamped(uint8_t current, int32_t delta, uint8_t maximum)
{
    if (delta > (int32_t)(maximum - current))
        return maximum;
    if (delta < -(int32_t)current)
        return 0u;
    return (uint8_t)((int32_t)current + delta);
}

void lxr_fm1_ui_state_init(lxr_fm1_ui_state_t *state)
{
    if (state == 0)
        return;
    state->mode = LXR_FM1_UI_MODE_LIVE;
    state->track = 0u;
    state->page = 0u;
    state->bank = 0u;
    state->seq_workspace = 0u;
    state->seq_pattern = 0u;
    state->seq_step = 0u;
    state->seq_bank = 0u;
    lxr_fm1_ui_parameter_context_init(&state->parameters);
}

uint8_t lxr_fm1_ui_state_set_mode(lxr_fm1_ui_state_t *state,
                                  lxr_fm1_ui_mode_t mode)
{
    if (state == 0 || (mode != LXR_FM1_UI_MODE_LIVE &&
                       mode != LXR_FM1_UI_MODE_EDIT) ||
        state->mode == (uint8_t)mode)
        return 0u;
    state->mode = (uint8_t)mode;
    return 1u;
}

static uint16_t live_parameter(uint8_t track, uint8_t knob)
{
    static const uint16_t level[7] = {
        PAR_VOL1, PAR_VOL2, PAR_VOL3, PAR_VOL4, PAR_VOL5, PAR_VOL6, PAR_VOL6
    };
    static const uint16_t decay[7] = {
        PAR_VELOD1, PAR_VELOD2, PAR_VELOD3, PAR_VELOD4,
        PAR_VELOD5, PAR_VELOD6_CLOSED, PAR_VELOD6_OPEN
    };
    static const uint16_t cutoff[7] = {
        PAR_FILTER_FREQ_1, PAR_FILTER_FREQ_2, PAR_FILTER_FREQ_3,
        PAR_FILTER_FREQ_4, PAR_FILTER_FREQ_5, PAR_FILTER_FREQ_6,
        PAR_FILTER_FREQ_6
    };
    static const uint16_t resonance[7] = {
        PAR_RESO_1, PAR_RESO_2, PAR_RESO_3, PAR_RESO_4,
        PAR_RESO_5, PAR_RESO_6, PAR_RESO_6
    };
    if (track >= LXR_FM1_UI_TRACK_COUNT || knob >= 4u)
        return PAR_NONE;
    switch (knob) {
    case 0u: return level[track];
    case 1u: return decay[track];
    case 2u: return cutoff[track];
    default: return resonance[track];
    }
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
    if (state->seq_workspace) {
        next = step_clamped(state->seq_step, delta, LXR_SEQ_NUM_STEPS - 1u);
        if (next == state->seq_step)
            return 0u;
        state->seq_step = next;
        return 1u;
    }
    if (state->mode != LXR_FM1_UI_MODE_EDIT)
        return 0u;
    next = step_clamped(state->page, delta, LXR_FM1_UI_VOICE_PAGE_COUNT - 1u);
    if (next == state->page)
        return 0u;
    state->page = next;
    return 1u;
}

uint8_t lxr_fm1_ui_state_set_page(lxr_fm1_ui_state_t *state, uint8_t page)
{
    if (state == 0 || state->seq_workspace || state->mode != LXR_FM1_UI_MODE_EDIT ||
        page >= LXR_FM1_UI_VOICE_PAGE_COUNT || state->page == page)
        return 0u;
    state->page = page;
    state->bank = 0u;
    return 1u;
}

uint8_t lxr_fm1_ui_state_set_bank(lxr_fm1_ui_state_t *state, uint8_t bank)
{
    if (state == 0 || state->seq_workspace || state->mode != LXR_FM1_UI_MODE_EDIT ||
        bank > 1u || state->bank == bank)
        return 0u;
    state->bank = bank;
    return 1u;
}


uint8_t lxr_fm1_ui_state_enter_seq(lxr_fm1_ui_state_t *state)
{
    if (state == 0 || !lxr_fm1_seq_app_ready())
        return 0u;
    state->seq_pattern = lxr_fm1_seq_app_active_pattern();
    state->seq_step = 0u;
    state->seq_bank = 0u;
    state->seq_workspace = 1u;
    return 1u;
}

uint8_t lxr_fm1_ui_state_leave_seq(lxr_fm1_ui_state_t *state)
{
    if (state == 0 || !state->seq_workspace)
        return 0u;
    state->seq_workspace = 0u;
    return 1u;
}

uint8_t lxr_fm1_ui_state_turn_seq_pattern(lxr_fm1_ui_state_t *state, int32_t delta)
{
    uint8_t next;
    if (state == 0 || !state->seq_workspace || delta == 0)
        return 0u;
    next = step_clamped(state->seq_pattern, delta, LXR_SEQ_NUM_PATTERNS - 1u);
    if (next == state->seq_pattern || !lxr_fm1_seq_app_select_pattern(next))
        return 0u;
    state->seq_pattern = next;
    return 1u;
}

uint8_t lxr_fm1_ui_state_toggle_seq_step(lxr_fm1_ui_state_t *state)
{
    if (state == 0 || !state->seq_workspace)
        return 0u;
    return lxr_fm1_seq_app_step_toggle(state->seq_pattern, state->track,
                                       state->seq_step);
}

uint8_t lxr_fm1_ui_state_toggle_seq_bank(lxr_fm1_ui_state_t *state)
{
    if (state == 0 || !state->seq_workspace)
        return 0u;
    state->seq_bank ^= 1u;
    return 1u;
}

uint16_t lxr_fm1_ui_state_knob_parameter(const lxr_fm1_ui_state_t *state,
                                         uint8_t knob)
{
    const lxr_fm1_ui_page_desc_t *page;
    if (state == 0 || state->track >= LXR_FM1_UI_TRACK_COUNT)
        return PAR_NONE;
    if (state->mode == LXR_FM1_UI_MODE_LIVE)
        return live_parameter(state->track, knob);
    if (state->mode != LXR_FM1_UI_MODE_EDIT ||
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

const char *lxr_fm1_ui_state_page_name(const lxr_fm1_ui_state_t *state)
{
    const lxr_fm1_ui_page_desc_t *page;
    if (state == 0)
        return "";
    if (state->seq_workspace)
        return "SEQ";
    if (state->mode == LXR_FM1_UI_MODE_LIVE)
        return "LIVE";
    if (state->mode != LXR_FM1_UI_MODE_EDIT ||
        state->track >= LXR_FM1_UI_TRACK_COUNT ||
        state->page >= LXR_FM1_UI_VOICE_PAGE_COUNT)
        return "";
    page = lxr_fm1_ui_voice_page(state->track, state->page);
    return page ? page->name : "";
}

uint8_t lxr_fm1_ui_state_card(const lxr_fm1_ui_state_t *state,
                              uint8_t knob,
                              lxr_fm1_ui_card_t *card)
{
    uint8_t slot;
    uint16_t parameter;
    if (card == 0)
        return 0u;
    card->parameter = PAR_NONE;
    card->raw_value = 0u;
    card->label = "";
    card->value[0] = '-';
    card->value[1] = '-';
    card->value[2] = '-';
    card->value[3] = '\0';
    if (state == 0 || knob >= 4u || state->seq_bank > 1u ||
        state->track >= LXR_FM1_UI_TRACK_COUNT)
        return 0u;


    if (state->seq_workspace) {
        static const char *const labels[2][4] = {
            {"VOLUME", "NOTE", "PROB", "P1 DEST"},
            {"P1 VALUE", "P2 DEST", "P2 VALUE", "---"}
        };
        static const lxr_fm1_seq_field_t fields[2][4] = {
            {LXR_FM1_SEQ_FIELD_VOLUME, LXR_FM1_SEQ_FIELD_NOTE,
             LXR_FM1_SEQ_FIELD_PROBABILITY, LXR_FM1_SEQ_FIELD_P1_DEST},
            {LXR_FM1_SEQ_FIELD_P1_VALUE, LXR_FM1_SEQ_FIELD_P2_DEST,
             LXR_FM1_SEQ_FIELD_P2_VALUE, LXR_FM1_SEQ_FIELD_NONE}
        };
        static const uint16_t parameters[2][4] = {
            {PAR_STEP_VOLUME, PAR_STEP_NOTE, PAR_STEP_PROB, PAR_P1_DEST},
            {PAR_P1_VAL, PAR_P2_DEST, PAR_P2_VAL, PAR_NONE}
        };
        lxr_fm1_step_t step;
        lxr_fm1_seq_field_t field = fields[state->seq_bank][knob];
        uint8_t value;
        if (!lxr_fm1_seq_app_step_read(state->seq_pattern, state->track,
                                       state->seq_step, &step))
            return 0u;
        switch (field) {
        case LXR_FM1_SEQ_FIELD_VOLUME: value = lxr_fm1_step_volume(&step); break;
        case LXR_FM1_SEQ_FIELD_NOTE: value = step.note; break;
        case LXR_FM1_SEQ_FIELD_PROBABILITY: value = step.probability; break;
        case LXR_FM1_SEQ_FIELD_P1_DEST: value = step.param1_number; break;
        case LXR_FM1_SEQ_FIELD_P1_VALUE: value = step.param1_value; break;
        case LXR_FM1_SEQ_FIELD_P2_DEST: value = step.param2_number; break;
        case LXR_FM1_SEQ_FIELD_P2_VALUE: value = step.param2_value; break;
        default: return 0u;
        }
        card->parameter = parameters[state->seq_bank][knob];
        card->raw_value = value;
        card->label = labels[state->seq_bank][knob];
        if (field == LXR_FM1_SEQ_FIELD_P1_DEST ||
            field == LXR_FM1_SEQ_FIELD_P2_DEST) {
            if (value == LXR_SEQ_NO_AUTOMATION) {
                card->value[0] = 'o'; card->value[1] = 'f'; card->value[2] = 'f';
                card->value[3] = '\0';
            } else if (!lxr_fm1_ui_format_value(card->parameter, value, card->value)) {
                return 0u;
            }
        } else if (!lxr_fm1_ui_format_value(card->parameter, value, card->value)) {
            return 0u;
        }
        return 1u;
    }

    parameter = lxr_fm1_ui_state_knob_parameter(state, knob);
    if (parameter == PAR_NONE)
        return 0u;

    if (state->mode == LXR_FM1_UI_MODE_LIVE) {
        card->label = lxr_fm1_ui_live_parameter_label(knob);
    } else if (state->mode == LXR_FM1_UI_MODE_EDIT) {
        slot = (uint8_t)(state->bank * 4u + knob);
        card->label = lxr_fm1_ui_page_parameter_label(
            state->track, state->page, slot);
    } else {
        return 0u;
    }
    if (card->label == 0 || card->label[0] == '\0')
        return 0u;

    card->parameter = parameter;
    card->raw_value = current_value(state, parameter);
    if (!lxr_fm1_ui_format_value(parameter, card->raw_value, card->value)) {
        card->parameter = PAR_NONE;
        card->label = "";
        return 0u;
    }
    return 1u;
}

uint8_t lxr_fm1_ui_state_turn_knob(lxr_fm1_ui_state_t *state,
                                   uint8_t knob,
                                   int8_t delta)
{
    uint16_t parameter;
    uint8_t next;
    if (state == 0 || delta == 0 || knob >= 4u || state->seq_bank > 1u)
        return 0u;
    if (state->seq_workspace) {
        static const lxr_fm1_seq_field_t fields[2][4] = {
            {LXR_FM1_SEQ_FIELD_VOLUME, LXR_FM1_SEQ_FIELD_NOTE,
             LXR_FM1_SEQ_FIELD_PROBABILITY, LXR_FM1_SEQ_FIELD_P1_DEST},
            {LXR_FM1_SEQ_FIELD_P1_VALUE, LXR_FM1_SEQ_FIELD_P2_DEST,
             LXR_FM1_SEQ_FIELD_P2_VALUE, LXR_FM1_SEQ_FIELD_NONE}
        };
        lxr_fm1_step_t step;
        lxr_fm1_seq_field_t field = fields[state->seq_bank][knob];
        uint16_t parameter;
        uint8_t value;
        if (!lxr_fm1_seq_app_step_read(state->seq_pattern, state->track,
                                       state->seq_step, &step))
            return 0u;
        switch (field) {
        case LXR_FM1_SEQ_FIELD_VOLUME: value = lxr_fm1_step_volume(&step); parameter = PAR_STEP_VOLUME; break;
        case LXR_FM1_SEQ_FIELD_NOTE: value = step.note; parameter = PAR_STEP_NOTE; break;
        case LXR_FM1_SEQ_FIELD_PROBABILITY: value = step.probability; parameter = PAR_STEP_PROB; break;
        case LXR_FM1_SEQ_FIELD_P1_DEST: value = step.param1_number; parameter = PAR_P1_DEST; break;
        case LXR_FM1_SEQ_FIELD_P1_VALUE: value = step.param1_value; parameter = PAR_P1_VAL; break;
        case LXR_FM1_SEQ_FIELD_P2_DEST: value = step.param2_number; parameter = PAR_P2_DEST; break;
        case LXR_FM1_SEQ_FIELD_P2_VALUE: value = step.param2_value; parameter = PAR_P2_VAL; break;
        default: return 0u;
        }
        if (field == LXR_FM1_SEQ_FIELD_P1_DEST ||
            field == LXR_FM1_SEQ_FIELD_P2_DEST) {
            if (value == LXR_SEQ_NO_AUTOMATION)
                value = 0u; /* target index zero is the original Off entry */
            if (!lxr_fm1_ui_parameter_adjust(parameter, value, delta, 0u, &next))
                return 0u;
        } else {
            next = step_clamped(value, delta, 127u);
        }
        if (next == value)
            return 0u;
        return lxr_fm1_seq_app_step_write(state->seq_pattern, state->track,
                                           state->seq_step, field, next);
    }
    parameter = lxr_fm1_ui_state_knob_parameter(state, knob);
    if (parameter == PAR_NONE)
        return 0u;
    return lxr_fm1_ui_adjust_and_apply_parameter(
        &state->parameters, parameter, current_value(state, parameter),
        delta, &next);
}
