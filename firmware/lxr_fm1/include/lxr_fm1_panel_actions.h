#ifndef LXR_FM1_PANEL_ACTIONS_H
#define LXR_FM1_PANEL_ACTIONS_H

#include <stdint.h>
#include "lxr_fm1_panel_controller.h"
#include "lxr_fm1_sequencer_edit.h"

/* Applies only sequence-store clear requests. No sound/DSP state is accepted. */
uint8_t lxr_fm1_panel_apply_clear(const lxr_fm1_panel_output_t *output,
                                  lxr_fm1_pattern_set_t *patterns,
                                  uint8_t pattern);

#endif
