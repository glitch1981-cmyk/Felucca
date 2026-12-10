/* SPDX-License-Identifier: GPL-3.0-only
 * CPU0 ALNK0 host boundary for the pinned FM-1 BSP.
 */
#ifndef LXR_FM1_AUDIO_HOST_H
#define LXR_FM1_AUDIO_HOST_H

#include <stdint.h>

#define LXR_FM1_AUDIO_BLOCK_FRAMES 16u
#define LXR_FM1_AUDIO_HALF_WORDS (LXR_FM1_AUDIO_BLOCK_FRAMES * 2u)
#define LXR_FM1_AUDIO_DMA_WORDS (LXR_FM1_AUDIO_HALF_WORDS * 2u)
#define LXR_FM1_AUDIO_IRQ_PRIORITY 4u

/* Call after BSP IRQ initialization and before global IRQ enable. */
int lxr_fm1_audio_start(uint32_t irq_priority);
void lxr_fm1_audio_stop(void);
uint32_t lxr_fm1_audio_fault(void);

/* Implemented by the source-faithful LXR render adapter once the six-voice
 * DSP graph is linked. Returns nonzero only after writing one complete
 * 16-frame, interleaved stereo, signed 24-bit left-justified half-buffer.
 */
int lxr_fm1_render_audio_half(int32_t *dst, uint32_t frames);

#endif
