/* Copyright 2013 Julian Schmidt. Assertions cover LXR menu selector behavior.
 * See LICENSES/LXR.txt for the applicable upstream terms. */
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "lxr_fm1_ui_parameter_dispatch.h"
#include "lxr_fm1_ui_mod_targets.h"

static uint16_t velocity_destination[6];
static uint16_t lfo_destination[6];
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
    last_standard_parameter = parameter;
    last_standard_value = value;
    standard_calls++;
    return 1u;
}

int main(void)
{
    lxr_fm1_ui_parameter_context_t context;
    uint8_t next;

    velocity_destination[0] = PAR_COARSE1;
    velocity_destination[1] = PAR_COARSE2;
    lfo_destination[0] = PAR_COARSE1;
    lfo_destination[1] = lxr_fm1_ui_mod_target_parameter(106u);
    lxr_fm1_ui_parameter_context_init(&context);

    assert(context.velocity_target_index[0] == 2u);
    assert(context.lfo_voice[0] == 1u);
    assert(context.lfo_target_index[0] == 2u);
    assert(context.lfo_target_gap[0] == 0u);

    /* Voice 4 has a target category absent on Voice 1. The original UI keeps
     * the gap category while the target is Off, so switching back restores it.
     */
    assert(context.lfo_voice[1] == 4u);
    assert(context.lfo_target_index[1] == 106u);
    assert(context.lfo_target_gap[1] == 2u);
    assert(lxr_fm1_ui_apply_parameter(&context, PAR_VOICE_LFO2, 1u, 1));
    assert(context.lfo_target_index[1] == 0u);
    assert(context.lfo_target_gap[1] == 2u);
    assert(lfo_destination[1] == PAR_NONE);
    assert(lxr_fm1_ui_apply_parameter(&context, PAR_VOICE_LFO2, 4u, 1));
    assert(context.lfo_target_index[1] == 106u);
    assert(lfo_destination[1] == lxr_fm1_ui_mod_target_parameter(106u));

    /* Voice 1 -> voice 2 keeps the same logical target (coarse oscillator). */
    assert(lxr_fm1_ui_apply_parameter(&context, PAR_VOICE_LFO1, 2u, 1));
    assert(context.lfo_voice[0] == 2u);
    assert(context.lfo_target_index[0] == 36u);
    assert(lfo_destination[0] == PAR_COARSE2);

    /* Select the second target in voice 2's original target range. */
    assert(lxr_fm1_ui_apply_parameter(&context, PAR_TARGET_LFO1, 37u, 1));
    assert(context.lfo_target_index[0] == 37u);
    assert(lfo_destination[0] == PAR_FINE2);

    assert(lxr_fm1_ui_apply_parameter(&context, PAR_TARGET_LFO1, 1u, 1));
    assert(context.lfo_target_index[0] == 36u);
    assert(lfo_destination[0] == PAR_COARSE2);
    assert(lxr_fm1_ui_apply_parameter(&context, PAR_TARGET_LFO1, 0u, -1));
    assert(context.lfo_target_index[0] == 0u);
    assert(lfo_destination[0] == PAR_NONE);
    assert(lxr_fm1_ui_apply_parameter(&context, PAR_VOICE_LFO1, 0u, -1));
    assert(context.lfo_voice[0] == 1u);
    assert(lxr_fm1_ui_apply_parameter(&context, PAR_VOICE_LFO1, 7u, 1));
    assert(context.lfo_voice[0] == 6u);

    /* Velocity target selectors clamp to their own voice ranges; turning
     * down below the range permits Off, while turning up clamps to the start. */
    assert(lxr_fm1_ui_apply_parameter(&context, PAR_VEL_DEST_1, 1u, 1));
    assert(context.velocity_target_index[0] == 2u);
    assert(velocity_destination[0] == PAR_COARSE1);
    assert(lxr_fm1_ui_apply_parameter(&context, PAR_VEL_DEST_1, 0u, -1));
    assert(context.velocity_target_index[0] == 0u);
    assert(velocity_destination[0] == PAR_NONE);

    assert(lxr_fm1_ui_apply_parameter(&context, PAR_VEL_DEST_2, 200u, 1));
    assert(context.velocity_target_index[1] == 69u);
    assert(velocity_destination[1] == PAR_MIDI_NOTE2);

    /* Standard sound parameters use the original DSP setter and baseline path. */
    assert(lxr_fm1_ui_apply_parameter(&context, PAR_COARSE1, 64u, 1));
    assert(last_standard_parameter == PAR_COARSE1);
    assert(last_standard_value == 64u);
    assert(standard_calls == 1u);

    /* The combined encoder path applies the exact original dtype clamp first. */
    assert(lxr_fm1_ui_adjust_and_apply_parameter(
        &context, PAR_COARSE1, 126u, 5, &next));
    assert(next == 127u);
    assert(last_standard_parameter == PAR_COARSE1);
    assert(last_standard_value == 127u);

    assert(lxr_fm1_ui_adjust_and_apply_parameter(
        &context, PAR_VEL_DEST_1, 2u, -1, &next));
    assert(next == 0u && velocity_destination[0] == PAR_NONE);

    context.lfo_voice[0] = 2u;
    assert(lxr_fm1_ui_adjust_and_apply_parameter(
        &context, PAR_TARGET_LFO1, 37u, 1, &next));
    assert(next == 37u);
    assert(context.lfo_target_index[0] == 37u);
    assert(lfo_destination[0] == lxr_fm1_ui_mod_target_parameter(37u));

    assert(!lxr_fm1_ui_apply_parameter(0, PAR_COARSE1, 64u, 1));
    assert(!lxr_fm1_ui_adjust_and_apply_parameter(
        &context, PAR_COARSE1, 64u, 1, 0));
    return 0;
}
