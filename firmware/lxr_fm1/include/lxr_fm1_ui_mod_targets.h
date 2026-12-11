/* Copyright 2013 Julian Schmidt. Derived from Sonic Potions LXR Cc2Text.c.
 * See LICENSES/LXR.txt for the applicable upstream terms. */
#ifndef LXR_FM1_UI_MOD_TARGETS_H
#define LXR_FM1_UI_MOD_TARGETS_H

#include <stdint.h>
#include "Parameters.h"

#define LXR_FM1_UI_MOD_TARGET_COUNT 205u
#define LXR_FM1_UI_MOD_TARGET_VOICE_COUNT 6u
#define LXR_FM1_UI_MOD_TARGET_GAP_COUNT 43u
#define LXR_FM1_UI_MOD_TARGET_INVALID 0xffu

typedef struct {
    uint16_t parameter;
    const char *label_key;
} lxr_fm1_ui_mod_target_t;

extern const lxr_fm1_ui_mod_target_t
    lxr_fm1_ui_mod_targets[LXR_FM1_UI_MOD_TARGET_COUNT];

uint8_t lxr_fm1_ui_mod_target_count(void);
const lxr_fm1_ui_mod_target_t *lxr_fm1_ui_mod_target(uint8_t index);
uint16_t lxr_fm1_ui_mod_target_parameter(uint8_t index);
uint8_t lxr_fm1_ui_mod_target_index_for_parameter(uint16_t parameter);
uint8_t lxr_fm1_ui_mod_target_voice(uint8_t index);
uint8_t lxr_fm1_ui_mod_target_gap_index(uint8_t index);
uint8_t lxr_fm1_ui_mod_target_index_from_gap(uint8_t voice, uint8_t gap_index);
uint8_t lxr_fm1_ui_mod_target_clamp_index(uint8_t voice, uint8_t index, int8_t direction);

#endif
