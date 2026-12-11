/* Copyright 2013 Julian Schmidt. Derived from Sonic Potions LXR Menu/menu.c.
 * See LICENSES/LXR.txt for the applicable upstream terms. */
#ifndef LXR_FM1_UI_PARAMETER_TYPES_H
#define LXR_FM1_UI_PARAMETER_TYPES_H

#include <stdint.h>
#include "Parameters.h"

#define LXR_FM1_UI_PARAMETER_COUNT 273u

typedef enum {
    LXR_FM1_UI_DTYPE_0B255 = 0,
    LXR_FM1_UI_DTYPE_0B127 = 1,
    LXR_FM1_UI_DTYPE_PM100 = 2,
    LXR_FM1_UI_DTYPE_MENU = 3,
    LXR_FM1_UI_DTYPE_PM63 = 4,
    LXR_FM1_UI_DTYPE_1B16 = 5,
    LXR_FM1_UI_DTYPE_ON_OFF = 6,
    LXR_FM1_UI_DTYPE_MIX_FM = 7,
    LXR_FM1_UI_DTYPE_TARGET_SELECTION_LFO = 8,
    LXR_FM1_UI_DTYPE_TARGET_SELECTION_VELO = 9,
    LXR_FM1_UI_DTYPE_VOICE_LFO = 10,
    LXR_FM1_UI_DTYPE_AUTOM_TARGET = 11,
    LXR_FM1_UI_DTYPE_0B1 = 12,
    LXR_FM1_UI_DTYPE_NOTE_NAME = 13,
    LXR_FM1_UI_DTYPE_0B15 = 14
} lxr_fm1_ui_dtype_t;

uint8_t lxr_fm1_ui_parameter_dtype(uint16_t parameter);
uint8_t lxr_fm1_ui_parameter_adjust(uint16_t parameter,
                                    uint8_t current_value,
                                    int8_t delta,
                                    uint8_t target_voice,
                                    uint8_t *next_value);

#endif
