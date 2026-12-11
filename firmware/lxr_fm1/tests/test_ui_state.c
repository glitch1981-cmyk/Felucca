/* Copyright 2013 Julian Schmidt. Assertions cover the adapted LXR UI state.
 * See LICENSES/LXR.txt for the applicable upstream terms. */
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "lxr_fm1_automation_bridge.h"
#include "lxr_fm1_ui_state.h"
#include "lxr_fm1_ui_pages.h"
#include "lxr_fm1_ui_mod_targets.h"

static uint16_t velocity_destination[6];
static uint16_t lfo_destination[6];
static uint8_t sound_values[LXR_FM1_AUTOMATION_VALUE_COUNT];
static uint16_t last_standard_parameter;
static uint8_t last_standard_value;
static unsigned velocity_calls, lfo_calls, standard_calls;

uint16_t lxr_fm1_dsp_get_velocity_target(uint8_t modulator)
{
    return modulator < 6u ? velocity_destination[modulator] : PAR_NONE;
}

uint16_t lxr_fm1_dsp_get_lfo_target(uint8_t voice)
{
    return voice < 6u ? lfo_destination[voice] : PAR_NONE;
}

uint8_t lxr_fm1_dsp_get_sound_parameter(uint16_t parameter)
{
    return parameter < LXR_FM1_AUTOMATION_VALUE_COUNT ? sound_values[parameter] : 0u;
}

uint8_t lxr_fm1_dsp_set_velocity_target(uint8_t modulator, uint16_t destination)
{
    if (modulator >= 6u)
        return 0u;
    velocity_destination[modulator] = destination;
    velocity_calls++;
    return 1u;
}

uint8_t lxr_fm1_dsp_set_lfo_target(uint8_t voice, uint16_t destination)
{
    if (voice >= 6u)
        return 0u;
    lfo_destination[voice] = destination;
    lfo_calls++;
    return 1u;
}

uint8_t lxr_fm1_dsp_apply_sound_parameter(uint16_t parameter, uint8_t value)
{
    if (parameter >= LXR_FM1_AUTOMATION_VALUE_COUNT)
        return 0u;
    sound_values[parameter] = value;
    last_standard_parameter = parameter;
    last_standard_value = value;
    standard_calls++;
    return 1u;
}

int main(void)
{
    lxr_fm1_ui_state_t state;

    velocity_destination[0] = PAR_COARSE1;
    lfo_destination[0] = PAR_COARSE1;
    sound_values[PAR_COARSE1] = 126u;
    sound_values[PAR_COARSE2] = 10u;
    lxr_fm1_ui_state_init(&state);

    assert(state.mode == LXR_FM1_UI_MODE_LIVE);
    assert(state.track == 0u && state.page == 0u && state.bank == 0u);
    {
        lxr_fm1_ui_state_t card_state;
        lxr_fm1_ui_card_t card;
        lxr_fm1_ui_state_init(&card_state);
        assert(strcmp(lxr_fm1_ui_state_page_name(&card_state), "LIVE") == 0);
        assert(lxr_fm1_ui_state_card(&card_state, 0u, &card));
        assert(card.parameter == PAR_VOL1);
        assert(strcmp(card.label, "LEVEL") == 0);
        assert(strcmp(card.value, "  0") == 0);
        sound_values[PAR_VELOD6_OPEN] = 77u;
        assert(lxr_fm1_ui_state_turn_algorithm(&card_state, 6));
        assert(lxr_fm1_ui_state_card(&card_state, 1u, &card));
        assert(card.parameter == PAR_VELOD6_OPEN);
        assert(strcmp(card.label, "DECAY") == 0);
        assert(strcmp(card.value, " 77") == 0);
        assert(lxr_fm1_ui_state_set_mode(&card_state, LXR_FM1_UI_MODE_EDIT));
        assert(strcmp(lxr_fm1_ui_state_page_name(&card_state), "OSC") == 0);
        assert(lxr_fm1_ui_state_set_page(&card_state, LXR_FM1_UI_LFO));
        assert(card_state.page == LXR_FM1_UI_LFO && card_state.bank == 0u);
        assert(!lxr_fm1_ui_state_set_page(&card_state, LXR_FM1_UI_LFO));
        assert(lxr_fm1_ui_state_set_page(&card_state, LXR_FM1_UI_OSC));
        assert(lxr_fm1_ui_state_card(&card_state, 0u, &card));
        assert(card.parameter == PAR_COARSE6);
        assert(strcmp(card.label, "Coarse") == 0);
        assert(!lxr_fm1_ui_state_card(&card_state, 3u, &card));
        assert(card.parameter == PAR_NONE);
        assert(strcmp(card.value, "---") == 0);
        assert(lxr_fm1_ui_state_turn_algorithm(&card_state, -6));
        assert(lxr_fm1_ui_state_turn_select(&card_state, 2));
        assert(lxr_fm1_ui_state_set_bank(&card_state, 1u));
        assert(lxr_fm1_ui_state_card(&card_state, 0u, &card));
        assert(card.parameter == PAR_VEL_DEST_1);
        assert(strcmp(card.label, "Velocity Dest") == 0);
        assert(strcmp(card.value, "coa") == 0);
    }
    /* LIVE is a four-control performance surface: level, decay, cutoff,
     * resonance. Track 7 uses the original open-hat decay parameter. */
    assert(lxr_fm1_ui_state_knob_parameter(&state, 0u) == PAR_VOL1);
    assert(lxr_fm1_ui_state_knob_parameter(&state, 1u) == PAR_VELOD1);
    assert(lxr_fm1_ui_state_knob_parameter(&state, 2u) == PAR_FILTER_FREQ_1);
    assert(lxr_fm1_ui_state_knob_parameter(&state, 3u) == PAR_RESO_1);
    assert(lxr_fm1_ui_state_turn_knob(&state, 0u, 5));
    assert(last_standard_parameter == PAR_VOL1 && last_standard_value == 5u);
    assert(lxr_fm1_ui_state_turn_knob(&state, 1u, 1));
    assert(last_standard_parameter == PAR_VELOD1 && last_standard_value == 1u);
    assert(lxr_fm1_ui_state_turn_knob(&state, 2u, 2));
    assert(last_standard_parameter == PAR_FILTER_FREQ_1 && last_standard_value == 2u);
    assert(lxr_fm1_ui_state_turn_knob(&state, 3u, 3));
    assert(last_standard_parameter == PAR_RESO_1 && last_standard_value == 3u);
    assert(lxr_fm1_ui_state_turn_algorithm(&state, 6));
    assert(state.track == 6u);
    assert(lxr_fm1_ui_state_knob_parameter(&state, 1u) == PAR_VELOD6_OPEN);
    assert(lxr_fm1_ui_state_knob_parameter(&state, 0u) == PAR_VOL6);
    assert(!lxr_fm1_ui_state_turn_select(&state, 1));
    assert(!lxr_fm1_ui_state_set_bank(&state, 1u));

    assert(lxr_fm1_ui_state_set_mode(&state, LXR_FM1_UI_MODE_EDIT));
    assert(lxr_fm1_ui_state_knob_parameter(&state, 0u) == PAR_COARSE6);
    assert(lxr_fm1_ui_state_turn_select(&state, 1));
    assert(state.page == LXR_FM1_UI_AMP_ENV);
    assert(lxr_fm1_ui_state_set_bank(&state, 1u));
    assert(lxr_fm1_ui_state_knob_parameter(&state, 0u) == PAR_NONE);
    assert(!lxr_fm1_ui_state_turn_knob(&state, 0u, 1));
    assert(!lxr_fm1_ui_state_set_bank(&state, 2u));
    assert(lxr_fm1_ui_state_set_bank(&state, 0u));
    assert(lxr_fm1_ui_state_turn_algorithm(&state, -6));
    assert(state.track == 0u);
    assert(lxr_fm1_ui_state_turn_knob(&state, 0u, 5));
    assert(last_standard_parameter == PAR_VELOA1 && last_standard_value == 5u);
    assert(lxr_fm1_ui_state_turn_select(&state, -1));
    assert(state.page == LXR_FM1_UI_OSC);

    assert(lxr_fm1_ui_state_turn_algorithm(&state, 1));
    assert(state.track == 1u);
    assert(lxr_fm1_ui_state_knob_parameter(&state, 0u) == PAR_COARSE2);
    assert(lxr_fm1_ui_state_turn_knob(&state, 0u, -2));
    assert(sound_values[PAR_COARSE2] == 8u);
    assert(lxr_fm1_ui_state_turn_algorithm(&state, 1));
    assert(state.track == 2u);

    assert(!lxr_fm1_ui_state_turn_select(&state, -1));
    assert(state.page == 0u);
    assert(lxr_fm1_ui_state_turn_algorithm(&state, -10));
    assert(state.track == 0u);
    assert(!lxr_fm1_ui_state_turn_algorithm(&state, -1));

    /* The MOD page's bank 1 knob 1 edits the velocity target via the original
     * modNode_setDestination path (mocked here at the DSP boundary).
     */
    assert(lxr_fm1_ui_state_turn_select(&state, 1));
    assert(lxr_fm1_ui_state_turn_select(&state, 1));
    assert(state.page == LXR_FM1_UI_MOD);
    assert(lxr_fm1_ui_state_set_bank(&state, 1u));
    assert(lxr_fm1_ui_state_knob_parameter(&state, 0u) == PAR_VEL_DEST_1);
    assert(lxr_fm1_ui_state_turn_knob(&state, 0u, -1));
    assert(velocity_destination[0] == PAR_NONE);
    assert(velocity_calls == 1u);

    assert(standard_calls == 6u);
    assert(lfo_calls == 0u);
    return 0;
}
