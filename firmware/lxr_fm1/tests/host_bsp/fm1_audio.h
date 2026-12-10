/* SPDX-License-Identifier: GPL-3.0-only
 * Host-only stand-in for the pinned BSP ALNK0 API. Never used by firmware.
 */
#ifndef LXR_FM1_HOST_AUDIO_STUB_H
#define LXR_FM1_HOST_AUDIO_STUB_H
#include <stdint.h>
#define FM1_AUDIO_HALF 0x80u
void fm1_audio_init(int32_t *buf, uint32_t half_words, void (*isr)(void), uint32_t prio);
uint8_t fm1_audio_pending(void);
void fm1_audio_ack_aux(uint8_t pending);
uint32_t fm1_audio_free_half(void);
void fm1_audio_ack_half(void);
void fm1_audio_stop(void);
#endif
