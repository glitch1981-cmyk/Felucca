/*
 * FM-1 LXR sequencer data-edit operations.
 *
 * Derived from Sonic Potions LXR v1 sequencer.c,
 * SonicPotions/LXR commit dee49689f3f0cdf8f9b7b5e79628cfdca1b79394.
 *
 * Copyright 2013 Julian Schmidt.
 * This file is part of the Sonic Potions LXR drumsynth firmware.
 *
 * Redistribution and use of the LXR code or any derivative works are permitted
 * provided that the following conditions are met:
 *
 * - The code may not be sold, nor may it be used in a commercial product or activity.
 * - Redistributions of modified source must include the complete source code,
 *   including source for all components used by a binary built from modified
 *   sources, subject to the upstream operating-system-component exception.
 * - Redistributions must reproduce this copyright notice, conditions and
 *   disclaimer in documentation and/or other materials.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */
#include "lxr_fm1_sequencer_edit.h"
#include <string.h>

static uint8_t valid_track_pattern(const lxr_fm1_pattern_set_t *set,
                                   uint8_t pattern, uint8_t track)
{
    return (uint8_t)(set != 0 &&
                     pattern < LXR_SEQ_NUM_PATTERNS &&
                     track < LXR_SEQ_NUM_TRACKS);
}

uint8_t lxr_fm1_seq_step_is_active(const lxr_fm1_pattern_set_t *set,
                                   uint8_t pattern, uint8_t track, uint8_t substep)
{
    if (!valid_track_pattern(set, pattern, track) || substep >= LXR_SEQ_NUM_STEPS)
        return 0u;
    return lxr_fm1_step_is_active(&set->steps[pattern][track][substep]);
}

uint8_t lxr_fm1_seq_toggle_step(lxr_fm1_pattern_set_t *set,
                                uint8_t pattern, uint8_t track, uint8_t substep)
{
    lxr_fm1_step_t *step;
    if (!valid_track_pattern(set, pattern, track) || substep >= LXR_SEQ_NUM_STEPS)
        return 0u;
    step = &set->steps[pattern][track][substep];
    lxr_fm1_step_set_active(step, (uint8_t)!lxr_fm1_step_is_active(step));
    return 1u;
}

uint8_t lxr_fm1_seq_main_step_is_active(const lxr_fm1_pattern_set_t *set,
                                       uint8_t pattern, uint8_t track, uint8_t main_step)
{
    if (!valid_track_pattern(set, pattern, track) || main_step >= LXR_SEQ_MAIN_STEPS)
        return 0u;
    return (uint8_t)((set->main_steps[pattern][track] & ((uint16_t)1u << main_step)) != 0u);
}

uint8_t lxr_fm1_seq_toggle_main_step(lxr_fm1_pattern_set_t *set,
                                     uint8_t pattern, uint8_t track, uint8_t main_step)
{
    if (!valid_track_pattern(set, pattern, track) || main_step >= LXR_SEQ_MAIN_STEPS)
        return 0u;
    set->main_steps[pattern][track] ^= (uint16_t)((uint16_t)1u << main_step);
    return 1u;
}

uint8_t lxr_fm1_seq_clear_track(lxr_fm1_pattern_set_t *set,
                                uint8_t pattern, uint8_t track)
{
    uint16_t step_index;
    if (!valid_track_pattern(set, pattern, track))
        return 0u;

    for (step_index = 0u; step_index < LXR_SEQ_NUM_STEPS; ++step_index) {
        lxr_fm1_step_t *step = &set->steps[pattern][track][step_index];
        step->note = LXR_SEQ_DEFAULT_NOTE;
        step->param1_number = LXR_SEQ_NO_AUTOMATION;
        step->param1_value = 0u;
        step->param2_number = LXR_SEQ_NO_AUTOMATION;
        step->param2_value = 0u;
        step->probability = LXR_SEQ_DEFAULT_PROBABILITY;
        step->volume = LXR_SEQ_DEFAULT_VOLUME;
        if ((step_index % LXR_SEQ_SUBSTEPS) == 0u)
            step->volume |= LXR_SEQ_STEP_ACTIVE_MASK;
    }

    set->main_steps[pattern][track] = 0u;
    set->length_rotate[pattern][track].value = 0u;
    return 1u;
}

uint8_t lxr_fm1_seq_clear_pattern(lxr_fm1_pattern_set_t *set, uint8_t pattern)
{
    uint8_t track;
    if (set == 0 || pattern >= LXR_SEQ_NUM_PATTERNS)
        return 0u;
    for (track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track)
        (void)lxr_fm1_seq_clear_track(set, pattern, track);
    return 1u;
}

uint8_t lxr_fm1_seq_clear_automation(lxr_fm1_pattern_set_t *set,
                                     uint8_t pattern, uint8_t track, uint8_t lane)
{
    uint16_t step_index;
    if (!valid_track_pattern(set, pattern, track) || lane > 1u)
        return 0u;
    for (step_index = 0u; step_index < LXR_SEQ_NUM_STEPS; ++step_index) {
        lxr_fm1_step_t *step = &set->steps[pattern][track][step_index];
        if (lane == 0u) {
            step->param1_number = LXR_SEQ_NO_AUTOMATION;
            step->param1_value = 0u;
        } else {
            step->param2_number = LXR_SEQ_NO_AUTOMATION;
            step->param2_value = 0u;
        }
    }
    return 1u;
}

uint8_t lxr_fm1_seq_clear_track_automation(lxr_fm1_pattern_set_t *set,
                                           uint8_t pattern, uint8_t track)
{
    if (!valid_track_pattern(set, pattern, track))
        return 0u;
    (void)lxr_fm1_seq_clear_automation(set, pattern, track, 0u);
    (void)lxr_fm1_seq_clear_automation(set, pattern, track, 1u);
    return 1u;
}

uint8_t lxr_fm1_seq_clear_pattern_automation(lxr_fm1_pattern_set_t *set,
                                             uint8_t pattern)
{
    uint8_t track;
    if (set == 0 || pattern >= LXR_SEQ_NUM_PATTERNS)
        return 0u;
    for (track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track)
        (void)lxr_fm1_seq_clear_track_automation(set, pattern, track);
    return 1u;
}

uint8_t lxr_fm1_seq_copy_track(lxr_fm1_pattern_set_t *set,
                               uint8_t pattern, uint8_t source_track, uint8_t destination_track)
{
    uint16_t step_index;
    if (!valid_track_pattern(set, pattern, source_track) ||
        !valid_track_pattern(set, pattern, destination_track))
        return 0u;

    for (step_index = 0u; step_index < LXR_SEQ_NUM_STEPS; ++step_index) {
        const lxr_fm1_step_t *source = &set->steps[pattern][source_track][step_index];
        lxr_fm1_step_t *destination = &set->steps[pattern][destination_track][step_index];
        destination->note = source->note;
        destination->param1_number = source->param1_number;
        destination->param1_value = source->param1_value;
        destination->param2_number = source->param2_number;
        destination->param2_value = source->param2_value;
        destination->probability = source->probability;
        destination->volume = source->volume;
    }
    set->main_steps[pattern][destination_track] = set->main_steps[pattern][source_track];
    set->length_rotate[pattern][destination_track].value =
        set->length_rotate[pattern][source_track].value;
    return 1u;
}

uint8_t lxr_fm1_seq_probability_passes(uint8_t random_value, uint8_t probability)
{
    /* Upstream: (GetRngValue() & 0x7f) <= step.prob */
    return (uint8_t)((random_value & 0x7fu) <= probability);
}

uint8_t lxr_fm1_seq_set_track_length(lxr_fm1_pattern_set_t *set,
                                     uint8_t pattern, uint8_t track, uint8_t length)
{
    if (!valid_track_pattern(set, pattern, track) || length > LXR_SEQ_MAIN_STEPS)
        return 0u;
    set->length_rotate[pattern][track].fields.length =
        (length == LXR_SEQ_MAIN_STEPS) ? 0u : length;
    return 1u;
}

uint8_t lxr_fm1_seq_get_track_length(const lxr_fm1_pattern_set_t *set,
                                     uint8_t pattern, uint8_t track)
{
    uint8_t length;
    if (!valid_track_pattern(set, pattern, track))
        return 0u;
    length = (uint8_t)set->length_rotate[pattern][track].fields.length;
    return (length == 0u) ? LXR_SEQ_MAIN_STEPS : length;
}

uint8_t lxr_fm1_seq_set_track_rotation(lxr_fm1_pattern_set_t *set,
                                       uint8_t pattern, uint8_t track,
                                       uint8_t new_rotation, uint8_t running,
                                       int8_t *step_index)
{
    lxr_fm1_length_rotate_t *lr;
    uint8_t old_rotation;
    int8_t length;
    if (!valid_track_pattern(set, pattern, track) || new_rotation > 15u)
        return 0u;

    lr = &set->length_rotate[pattern][track];
    old_rotation = (uint8_t)lr->fields.rotate;
    if (new_rotation == old_rotation)
        return 1u;

    if (running) {
        int8_t offset;
        int16_t position;
        if (step_index == 0)
            return 0u;

        length = (int8_t)lr->fields.length;
        if (length == 0)
            length = (int8_t)LXR_SEQ_MAIN_STEPS;

        /* Preserve the original live-position compensation, in substeps. */
        offset = (int8_t)(((int8_t)new_rotation % length) -
                          ((int8_t)old_rotation % length));
        position = (int16_t)*step_index + ((int16_t)offset * (int16_t)LXR_SEQ_SUBSTEPS);
        if (position < 0)
            position += (int16_t)length * (int16_t)LXR_SEQ_SUBSTEPS;
        else if (position >= ((int16_t)length * (int16_t)LXR_SEQ_SUBSTEPS))
            position -= (int16_t)length * (int16_t)LXR_SEQ_SUBSTEPS;
        *step_index = (int8_t)position;
    }

    lr->fields.rotate = new_rotation;
    return 1u;
}

uint8_t lxr_fm1_seq_get_track_rotation(const lxr_fm1_pattern_set_t *set,
                                       uint8_t pattern, uint8_t track)
{
    if (!valid_track_pattern(set, pattern, track))
        return 0u;
    return (uint8_t)set->length_rotate[pattern][track].fields.rotate;
}

uint8_t lxr_fm1_seq_copy_pattern(lxr_fm1_pattern_set_t *set,
                                 uint8_t source_pattern, uint8_t destination_pattern)
{
    uint8_t track;
    if (set == 0 || source_pattern >= LXR_SEQ_NUM_PATTERNS ||
        destination_pattern >= LXR_SEQ_NUM_PATTERNS)
        return 0u;

    for (track = 0u; track < LXR_SEQ_NUM_TRACKS; ++track) {
        uint16_t step_index;
        for (step_index = 0u; step_index < LXR_SEQ_NUM_STEPS; ++step_index) {
            const lxr_fm1_step_t *source = &set->steps[source_pattern][track][step_index];
            lxr_fm1_step_t *destination = &set->steps[destination_pattern][track][step_index];
            destination->note = source->note;
            destination->param1_number = source->param1_number;
            destination->param1_value = source->param1_value;
            destination->param2_number = source->param2_number;
            destination->param2_value = source->param2_value;
            destination->probability = source->probability;
            destination->volume = source->volume;
        }
        set->main_steps[destination_pattern][track] = set->main_steps[source_pattern][track];
        set->length_rotate[destination_pattern][track].value =
            set->length_rotate[source_pattern][track].value;
    }
    /* Upstream seq_copyPattern deliberately leaves PatternSetting unchanged. */
    return 1u;
}

uint8_t lxr_fm1_seq_activate_tmp_pattern(lxr_fm1_pattern_set_t *set,
                                         uint8_t active_pattern,
                                         const lxr_fm1_temp_pattern_t *temp)
{
    if (set == 0 || temp == 0 || active_pattern >= LXR_SEQ_NUM_PATTERNS)
        return 0u;
    memcpy(set->steps[active_pattern], temp->steps, sizeof(temp->steps));
    memcpy(set->main_steps[active_pattern], temp->main_steps, sizeof(temp->main_steps));
    set->settings[active_pattern] = temp->settings;
    memcpy(set->length_rotate[active_pattern], temp->length_rotate,
           sizeof(temp->length_rotate));
    return 1u;
}
