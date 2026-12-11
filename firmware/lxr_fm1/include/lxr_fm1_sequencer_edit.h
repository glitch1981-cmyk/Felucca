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
#ifndef LXR_FM1_SEQUENCER_EDIT_H
#define LXR_FM1_SEQUENCER_EDIT_H

#include "lxr_fm1_sequencer_types.h"


uint8_t lxr_fm1_seq_step_is_active(const lxr_fm1_pattern_set_t *set,
                                   uint8_t pattern, uint8_t track, uint8_t substep);
uint8_t lxr_fm1_seq_toggle_step(lxr_fm1_pattern_set_t *set,
                                uint8_t pattern, uint8_t track, uint8_t substep);
uint8_t lxr_fm1_seq_main_step_is_active(const lxr_fm1_pattern_set_t *set,
                                       uint8_t pattern, uint8_t track, uint8_t main_step);
uint8_t lxr_fm1_seq_toggle_main_step(lxr_fm1_pattern_set_t *set,
                                     uint8_t pattern, uint8_t track, uint8_t main_step);
uint8_t lxr_fm1_seq_clear_track(lxr_fm1_pattern_set_t *set,
                                uint8_t pattern, uint8_t track);
uint8_t lxr_fm1_seq_clear_pattern(lxr_fm1_pattern_set_t *set, uint8_t pattern);
uint8_t lxr_fm1_seq_clear_automation(lxr_fm1_pattern_set_t *set,
                                     uint8_t pattern, uint8_t track, uint8_t lane);
uint8_t lxr_fm1_seq_clear_track_automation(lxr_fm1_pattern_set_t *set,
                                           uint8_t pattern, uint8_t track);
uint8_t lxr_fm1_seq_clear_pattern_automation(lxr_fm1_pattern_set_t *set,
                                             uint8_t pattern);
uint8_t lxr_fm1_seq_copy_track(lxr_fm1_pattern_set_t *set,
                               uint8_t pattern, uint8_t source_track, uint8_t destination_track);
uint8_t lxr_fm1_seq_copy_pattern(lxr_fm1_pattern_set_t *set,
                                 uint8_t source_pattern, uint8_t destination_pattern);

uint8_t lxr_fm1_seq_probability_passes(uint8_t random_value, uint8_t probability);
uint8_t lxr_fm1_seq_set_track_length(lxr_fm1_pattern_set_t *set,
                                     uint8_t pattern, uint8_t track, uint8_t length);
uint8_t lxr_fm1_seq_get_track_length(const lxr_fm1_pattern_set_t *set,
                                     uint8_t pattern, uint8_t track);
uint8_t lxr_fm1_seq_set_track_rotation(lxr_fm1_pattern_set_t *set,
                                       uint8_t pattern, uint8_t track,
                                       uint8_t new_rotation, uint8_t running,
                                       int8_t *step_index);
uint8_t lxr_fm1_seq_get_track_rotation(const lxr_fm1_pattern_set_t *set,
                                       uint8_t pattern, uint8_t track);

uint8_t lxr_fm1_seq_activate_tmp_pattern(lxr_fm1_pattern_set_t *set,
                                         uint8_t active_pattern,
                                         const lxr_fm1_temp_pattern_t *temp);

#endif
