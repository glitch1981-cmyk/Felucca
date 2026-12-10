/*
 * FM-1 LXR sequencer recording and erase data operations.
 *
 * Derived from Sonic Potions LXR v1 sequencer.c,
 * SonicPotions/LXR commit dee49689f3f0cdf8f9b7b5e79628cfdca1b79394.
 * Copyright 2013 Julian Schmidt. See firmware/lxr/LICENSE.txt for the
 * complete upstream license terms and disclaimer.
 */
#include "lxr_fm1_sequencer_record.h"

uint8_t lxr_fm1_seq_quantize_step(uint8_t step, uint8_t quantisation)
{
    uint8_t multiplier;
    uint16_t rounded;

    if (step >= LXR_SEQ_NUM_STEPS)
        return 0xffu;

    switch (quantisation) {
    case LXR_SEQ_QUANT_8:  multiplier = 16u; break;
    case LXR_SEQ_QUANT_16: multiplier = 8u; break;
    case LXR_SEQ_QUANT_32: multiplier = 4u; break;
    case LXR_SEQ_QUANT_64: multiplier = 2u; break;
    case LXR_SEQ_QUANT_NONE:
    default:
        return step;
    }

    rounded = (uint16_t)(((uint16_t)step + (multiplier / 2u)) / multiplier) * multiplier;
    return (uint8_t)(rounded & 0x7fu);
}

static void reset_note(lxr_fm1_step_t *step)
{
    step->note = LXR_SEQ_DEFAULT_NOTE;
    step->param1_number = LXR_SEQ_NO_AUTOMATION;
    step->param1_value = 0u;
    step->param2_number = LXR_SEQ_NO_AUTOMATION;
    step->param2_value = 0u;
    step->probability = LXR_SEQ_DEFAULT_PROBABILITY;
    step->volume = LXR_SEQ_DEFAULT_VOLUME;
}

uint8_t lxr_fm1_seq_record_note(lxr_fm1_pattern_set_t *patterns,
                                const lxr_fm1_seq_playback_t *playback,
                                uint8_t track, uint8_t step_index,
                                uint8_t velocity, uint8_t note,
                                uint8_t quantisation, uint8_t recording_enabled)
{
    uint8_t quantized_step;
    uint8_t target_pattern;
    uint8_t main_step;
    lxr_fm1_step_t *step;

    if (patterns == 0 || playback == 0 || track >= LXR_SEQ_NUM_TRACKS ||
        playback->active_pattern >= LXR_SEQ_NUM_PATTERNS ||
        step_index >= LXR_SEQ_NUM_STEPS || velocity > LXR_SEQ_STEP_VOLUME_MASK)
        return 0u;
    if (!playback->running || !recording_enabled)
        return 0u;

    quantized_step = lxr_fm1_seq_quantize_step(step_index, quantisation);
    target_pattern = playback->active_pattern;

    /* Match upstream's wrap-to-next-pattern recording correction. */
    if (quantized_step == 0u && step_index > (LXR_SEQ_NUM_STEPS / 2u)) {
        const lxr_fm1_pattern_setting_t *setting =
            &patterns->settings[playback->active_pattern];
        if ((playback->bar_counter % ((uint16_t)setting->change_bar + 1u)) == 0u)
            target_pattern = setting->next_pattern;
    }
    /* Upstream's determineNextPattern can return random sentinels 8/9 here.
       Refuse those invalid destinations rather than indexing outside PatternSet. */
    if (target_pattern >= LXR_SEQ_NUM_PATTERNS)
        return 0u;

    main_step = (uint8_t)(quantized_step / LXR_SEQ_SUBSTEPS);
    if ((patterns->main_steps[target_pattern][track] & ((uint16_t)1u << main_step)) == 0u) {
        patterns->steps[target_pattern][track][main_step * LXR_SEQ_SUBSTEPS].volume &=
            LXR_SEQ_STEP_VOLUME_MASK;
    }

    step = &patterns->steps[target_pattern][track][quantized_step];
    step->note = note;
    step->volume = velocity;
    step->probability = LXR_SEQ_DEFAULT_PROBABILITY;
    step->volume |= LXR_SEQ_STEP_ACTIVE_MASK;
    patterns->main_steps[target_pattern][track] |= (uint16_t)((uint16_t)1u << main_step);
    return 1u;
}

uint8_t lxr_fm1_seq_record_automation(lxr_fm1_pattern_set_t *patterns,
                                      const lxr_fm1_seq_playback_t *playback,
                                      uint8_t track, uint8_t step_index,
                                      uint8_t destination, uint8_t value,
                                      uint8_t quantisation, uint8_t recording_enabled,
                                      uint8_t active_lane, int8_t armed_track,
                                      int8_t armed_step)
{
    uint8_t changed = 0u;
    uint8_t quantized_step;
    lxr_fm1_step_t *step;

    if (patterns == 0 || playback == 0 || playback->active_pattern >= LXR_SEQ_NUM_PATTERNS ||
        active_lane > 1u)
        return 0u;

    if (recording_enabled) {
        if (track >= LXR_SEQ_NUM_TRACKS || step_index >= LXR_SEQ_NUM_STEPS)
            return 0u;
        quantized_step = lxr_fm1_seq_quantize_step(step_index, quantisation);
        if ((patterns->main_steps[playback->active_pattern][track] &
             ((uint16_t)1u << (quantized_step / LXR_SEQ_SUBSTEPS))) != 0u) {
            step = &patterns->steps[playback->active_pattern][track][quantized_step];
            if (lxr_fm1_step_is_active(step)) {
                if (active_lane == 0u) {
                    step->param1_number = destination;
                    step->param1_value = value;
                } else {
                    step->param2_number = destination;
                    step->param2_value = value;
                }
                changed = 1u;
            }
        }
    }

    /* The armed-step path is independent of record mode in the original. */
    if (armed_track >= 0 && armed_step >= 0 &&
        armed_track < (int8_t)LXR_SEQ_NUM_TRACKS &&
        armed_step < (int8_t)LXR_SEQ_NUM_STEPS) {
        step = &patterns->steps[playback->active_pattern][(uint8_t)armed_track][(uint8_t)armed_step];
        if (active_lane == 0u) {
            step->param1_number = destination;
            step->param1_value = value;
        } else {
            step->param2_number = destination;
            step->param2_value = value;
        }
        changed = 1u;
    }
    return changed;
}

uint8_t lxr_fm1_seq_erase_main_step(lxr_fm1_pattern_set_t *patterns,
                                    uint8_t pattern, uint8_t track,
                                    uint8_t main_step)
{
    uint8_t substep;
    if (patterns == 0 || pattern >= LXR_SEQ_NUM_PATTERNS ||
        track >= LXR_SEQ_NUM_TRACKS || main_step >= LXR_SEQ_MAIN_STEPS)
        return 0u;

    patterns->main_steps[pattern][track] &=
        (uint16_t)~((uint16_t)1u << main_step);
    for (substep = 0u; substep < LXR_SEQ_SUBSTEPS; ++substep)
        reset_note(&patterns->steps[pattern][track][main_step * LXR_SEQ_SUBSTEPS + substep]);

    patterns->steps[pattern][track][main_step * LXR_SEQ_SUBSTEPS].volume |=
        LXR_SEQ_STEP_ACTIVE_MASK;
    return 1u;
}
