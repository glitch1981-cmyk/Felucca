/*
 * FM-1 LXR sequencer recording and erase data operations.
 *
 * Derived from Sonic Potions LXR v1 sequencer.c,
 * SonicPotions/LXR commit dee49689f3f0cdf8f9b7b5e79628cfdca1b79394.
 * Copyright 2013 Julian Schmidt. See firmware/lxr/LICENSE.txt for the
 * complete upstream license terms and disclaimer.
 */
#ifndef LXR_FM1_SEQUENCER_RECORD_H
#define LXR_FM1_SEQUENCER_RECORD_H

#include "lxr_fm1_sequencer_playback.h"

#define LXR_SEQ_QUANT_NONE  0u
#define LXR_SEQ_QUANT_8     1u
#define LXR_SEQ_QUANT_16    2u
#define LXR_SEQ_QUANT_32    3u
#define LXR_SEQ_QUANT_64    4u

uint8_t lxr_fm1_seq_quantize_step(uint8_t step, uint8_t quantisation);
uint8_t lxr_fm1_seq_record_note(lxr_fm1_pattern_set_t *patterns,
                                const lxr_fm1_seq_playback_t *playback,
                                uint8_t track, uint8_t step_index,
                                uint8_t velocity, uint8_t note,
                                uint8_t quantisation, uint8_t recording_enabled);
uint8_t lxr_fm1_seq_record_automation(lxr_fm1_pattern_set_t *patterns,
                                      const lxr_fm1_seq_playback_t *playback,
                                      uint8_t track, uint8_t step_index,
                                      uint8_t destination, uint8_t value,
                                      uint8_t quantisation, uint8_t recording_enabled,
                                      uint8_t active_lane, int8_t armed_track,
                                      int8_t armed_step);
uint8_t lxr_fm1_seq_erase_main_step(lxr_fm1_pattern_set_t *patterns,
                                    uint8_t pattern, uint8_t track,
                                    uint8_t main_step);

#endif
