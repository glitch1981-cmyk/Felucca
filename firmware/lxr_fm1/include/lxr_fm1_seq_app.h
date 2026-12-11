/* SPDX-License-Identifier: GPL-3.0-only
 * FM-1 LXR sequencer application lifecycle.
 */
#ifndef LXR_FM1_SEQ_APP_H
#define LXR_FM1_SEQ_APP_H

#include <stdint.h>
#include "lxr_fm1_sequencer_types.h"

/* Call once after lxr_fm1_dsp_init() has completed. */
uint8_t lxr_fm1_seq_app_init(void);
/* Main-task service; timebase is fm1_ms (milliseconds), never the audio ISR. */
void lxr_fm1_seq_app_tick(uint32_t now_ms);
uint8_t lxr_fm1_seq_app_start(uint32_t now_ms);
uint8_t lxr_fm1_seq_app_stop(void);
uint8_t lxr_fm1_seq_app_ready(void);


/* UI-safe pattern editing API. Most step values are 0..127; automation
 * destinations retain the original 0..204 target-index range (0xff = Off). */
typedef enum {
    LXR_FM1_SEQ_FIELD_VOLUME = 0,
    LXR_FM1_SEQ_FIELD_NOTE,
    LXR_FM1_SEQ_FIELD_PROBABILITY,
    LXR_FM1_SEQ_FIELD_P1_DEST,
    LXR_FM1_SEQ_FIELD_P1_VALUE,
    LXR_FM1_SEQ_FIELD_P2_DEST,
    LXR_FM1_SEQ_FIELD_P2_VALUE,
    LXR_FM1_SEQ_FIELD_NONE = 0xff
} lxr_fm1_seq_field_t;

uint8_t lxr_fm1_seq_app_active_pattern(void);
uint8_t lxr_fm1_seq_app_running(void);
uint8_t lxr_fm1_seq_app_select_pattern(uint8_t pattern);
uint8_t lxr_fm1_seq_app_step_read(uint8_t pattern, uint8_t track,
                                  uint8_t substep, lxr_fm1_step_t *step);
uint8_t lxr_fm1_seq_app_step_write(uint8_t pattern, uint8_t track,
                                   uint8_t substep, lxr_fm1_seq_field_t field,
                                   uint8_t value);
uint8_t lxr_fm1_seq_app_step_toggle(uint8_t pattern, uint8_t track,
                                    uint8_t substep);

uint8_t lxr_fm1_seq_app_main_step_active(uint8_t pattern, uint8_t track,
                                         uint8_t main_step);

#endif
