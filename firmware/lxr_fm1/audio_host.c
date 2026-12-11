/* SPDX-License-Identifier: GPL-3.0-only
 * CPU0 ALNK0 double-buffer host for the pinned FM-1 BSP.
 *
 * The original six-voice LXR DSP graph is linked through render_adapter.c.
 * Main-task DSP writes are not yet serialized through the command queue; that
 * concurrency boundary remains an explicit integration gate.
 */
#include <stdint.h>
#include "fm1_audio.h"
#include "lxr_fm1_audio_host.h"

static int32_t audio_dma[LXR_FM1_AUDIO_DMA_WORDS];
static volatile uint32_t audio_fault;

extern void isr_alnk0(void);

void fm1_alnk0_irq(void)
{
    uint8_t pending = fm1_audio_pending();
    fm1_audio_ack_aux(pending);

    if (pending & FM1_AUDIO_HALF) {
        uint32_t half = fm1_audio_free_half();
        int32_t *dst;
        uint32_t i;

        if (half > 1u) {
            audio_fault = 1u;
            fm1_audio_stop();
            fm1_audio_ack_half();
            return;
        }

        dst = &audio_dma[half * LXR_FM1_AUDIO_HALF_WORDS];
        if (!lxr_fm1_render_audio_half(dst, LXR_FM1_AUDIO_BLOCK_FRAMES)) {
            for (i = 0; i < LXR_FM1_AUDIO_HALF_WORDS; ++i)
                dst[i] = 0;
            audio_fault = 2u;
            fm1_audio_stop();
        }
        fm1_audio_ack_half();
    }
}

int lxr_fm1_audio_start(uint32_t irq_priority)
{
    uint32_t i;
    for (i = 0; i < LXR_FM1_AUDIO_DMA_WORDS; ++i)
        audio_dma[i] = 0;
    audio_fault = 0;
    fm1_audio_init(audio_dma, LXR_FM1_AUDIO_HALF_WORDS, isr_alnk0,
                   irq_priority);
    return 1;
}

void lxr_fm1_audio_stop(void)
{
    fm1_audio_stop();
}

uint32_t lxr_fm1_audio_fault(void)
{
    return audio_fault;
}
