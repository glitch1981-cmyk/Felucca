/* SPDX-License-Identifier: GPL-3.0-only
 * FM-1 LXR sequencer application lifecycle.
 */
#ifndef LXR_FM1_SEQ_APP_H
#define LXR_FM1_SEQ_APP_H

#include <stdint.h>

/* Call once after lxr_fm1_dsp_init() has completed. */
uint8_t lxr_fm1_seq_app_init(void);
/* Main-task service; timebase is fm1_ms (milliseconds), never the audio ISR. */
void lxr_fm1_seq_app_tick(uint32_t now_ms);
uint8_t lxr_fm1_seq_app_start(uint32_t now_ms);
uint8_t lxr_fm1_seq_app_stop(void);
uint8_t lxr_fm1_seq_app_ready(void);

#endif
