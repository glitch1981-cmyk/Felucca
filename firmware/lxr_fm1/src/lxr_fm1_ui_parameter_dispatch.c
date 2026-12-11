/* Copyright 2013 Julian Schmidt. Adapted from Sonic Potions LXR Menu/menu.c.
 * See LICENSES/LXR.txt for the applicable upstream terms. */
#include "lxr_fm1_ui_parameter_dispatch.h"
#include "lxr_fm1_ui_mod_targets.h"
#include "lxr_fm1_dsp_automation.h"
#include "lxr_fm1_ui_parameter_types.h"

static uint8_t target_index_for_destination(uint16_t destination)
{
    uint8_t index = lxr_fm1_ui_mod_target_index_for_parameter(destination);
    return index == LXR_FM1_UI_MOD_TARGET_INVALID ? 0u : index;
}

void lxr_fm1_ui_parameter_context_init(lxr_fm1_ui_parameter_context_t *context)
{
    uint8_t i;
    if (context == 0)
        return;

    for (i = 0; i < 6u; i++) {
        context->velocity_target_index[i] =
            target_index_for_destination(lxr_fm1_dsp_get_velocity_target(i));

        context->lfo_target_index[i] =
            target_index_for_destination(lxr_fm1_dsp_get_lfo_target(i));
        context->lfo_target_gap[i] =
            lxr_fm1_ui_mod_target_gap_index(context->lfo_target_index[i]);
        context->lfo_voice[i] =
            lxr_fm1_ui_mod_target_voice(context->lfo_target_index[i]);
        if (context->lfo_voice[i] == 0u)
            context->lfo_voice[i] = 1u;
    }
}

static uint8_t apply_velocity_target(lxr_fm1_ui_parameter_context_t *context,
                                     uint8_t modulator,
                                     uint8_t target_index,
                                     int8_t direction)
{
    uint8_t clamped = lxr_fm1_ui_mod_target_clamp_index(
        modulator, target_index, direction);
    uint16_t destination = lxr_fm1_ui_mod_target_parameter(clamped);
    if (!lxr_fm1_dsp_set_velocity_target(modulator, destination))
        return 0u;
    context->velocity_target_index[modulator] = clamped;
    return 1u;
}

static uint8_t apply_lfo_target(lxr_fm1_ui_parameter_context_t *context,
                                uint8_t lfo,
                                uint8_t target_index,
                                int8_t direction)
{
    uint8_t voice = context->lfo_voice[lfo];
    uint8_t clamped, gap;
    uint16_t destination;

    if (voice < 1u || voice > 6u)
        voice = 1u;
    clamped = lxr_fm1_ui_mod_target_clamp_index(
        (uint8_t)(voice - 1u), target_index, direction);
    destination = lxr_fm1_ui_mod_target_parameter(clamped);
    if (!lxr_fm1_dsp_set_lfo_target(lfo, destination))
        return 0u;

    gap = lxr_fm1_ui_mod_target_gap_index(clamped);
    context->lfo_target_index[lfo] = clamped;
    context->lfo_target_gap[lfo] = gap;
    return 1u;
}

uint8_t lxr_fm1_ui_apply_parameter(lxr_fm1_ui_parameter_context_t *context,
                                   uint16_t parameter,
                                   uint8_t value,
                                   int8_t direction)
{
    uint8_t index, lfo, voice, target_index;
    uint16_t destination;

    if (context == 0)
        return 0u;

    if (parameter >= PAR_VEL_DEST_1 && parameter <= PAR_VEL_DEST_6) {
        index = (uint8_t)(parameter - PAR_VEL_DEST_1);
        return apply_velocity_target(context, index, value, direction);
    }

    if (parameter >= PAR_VOICE_LFO1 && parameter <= PAR_VOICE_LFO6) {
        lfo = (uint8_t)(parameter - PAR_VOICE_LFO1);
        voice = value;
        if (voice < 1u)
            voice = 1u;
        else if (voice > 6u)
            voice = 6u;
        target_index = lxr_fm1_ui_mod_target_index_from_gap(
            (uint8_t)(voice - 1u), context->lfo_target_gap[lfo]);
        destination = lxr_fm1_ui_mod_target_parameter(target_index);
        if (!lxr_fm1_dsp_set_lfo_target(lfo, destination))
            return 0u;
        context->lfo_voice[lfo] = voice;
        context->lfo_target_index[lfo] = target_index;
        /* Keep the previous logical gap even if this voice has no matching
         * target. The original AVR menu preserves it so switching back can
         * restore the same modulation category.
         */
        return 1u;
    }

    if (parameter >= PAR_TARGET_LFO1 && parameter <= PAR_TARGET_LFO6) {
        lfo = (uint8_t)(parameter - PAR_TARGET_LFO1);
        return apply_lfo_target(context, lfo, value, direction);
    }

    return lxr_fm1_dsp_apply_sound_parameter(parameter, value);
}


uint8_t lxr_fm1_ui_adjust_and_apply_parameter(
    lxr_fm1_ui_parameter_context_t *context,
    uint16_t parameter,
    uint8_t current_value,
    int8_t delta,
    uint8_t *next_value)
{
    uint8_t target_voice = 0u;
    uint8_t adjusted;

    if (context == 0 || next_value == 0)
        return 0u;

    if (parameter >= PAR_VEL_DEST_1 && parameter <= PAR_VEL_DEST_6) {
        target_voice = (uint8_t)(parameter - PAR_VEL_DEST_1);
    } else if (parameter >= PAR_TARGET_LFO1 && parameter <= PAR_TARGET_LFO6) {
        uint8_t lfo = (uint8_t)(parameter - PAR_TARGET_LFO1);
        uint8_t voice = context->lfo_voice[lfo];
        if (voice < 1u || voice > 6u)
            voice = 1u;
        target_voice = (uint8_t)(voice - 1u);
    }

    if (!lxr_fm1_ui_parameter_adjust(parameter, current_value, delta,
                                     target_voice, &adjusted))
        return 0u;
    if (!lxr_fm1_ui_apply_parameter(context, parameter, adjusted, delta))
        return 0u;

    *next_value = adjusted;
    return 1u;
}
