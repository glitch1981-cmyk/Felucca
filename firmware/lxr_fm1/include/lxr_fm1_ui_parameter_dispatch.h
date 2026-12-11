/* Copyright 2013 Julian Schmidt. Adapted from Sonic Potions LXR Menu/menu.c.
 * See LICENSES/LXR.txt for the applicable upstream terms. */
#ifndef LXR_FM1_UI_PARAMETER_DISPATCH_H
#define LXR_FM1_UI_PARAMETER_DISPATCH_H

#include <stdint.h>
#include "Parameters.h"

typedef struct {
    uint8_t velocity_target_index[6];
    uint8_t lfo_voice[6];          /* original 1-based voice selector */
    uint8_t lfo_target_index[6];   /* index into original modTargets[] */
    uint8_t lfo_target_gap[6];     /* original logical target category */
} lxr_fm1_ui_parameter_context_t;

void lxr_fm1_ui_parameter_context_init(lxr_fm1_ui_parameter_context_t *context);

/* value is the already-adjusted original raw value (its range is defined by
 * the LXR datatype table), or an index into modTargets[] for VELO/LFO target
 * selectors. direction preserves the original below-range Off-vs-clamp rule.
 * Physical knobs should normally use adjust_and_apply_parameter() below.
 */
uint8_t lxr_fm1_ui_apply_parameter(lxr_fm1_ui_parameter_context_t *context,
                                   uint16_t parameter,
                                   uint8_t value,
                                   int8_t direction);

/* Convenience path for a physical encoder: apply the exact original LXR
 * datatype/range adjustment, then route the resulting value to the DSP.
 */
uint8_t lxr_fm1_ui_adjust_and_apply_parameter(
    lxr_fm1_ui_parameter_context_t *context,
    uint16_t parameter,
    uint8_t current_value,
    int8_t delta,
    uint8_t *next_value);


#endif
