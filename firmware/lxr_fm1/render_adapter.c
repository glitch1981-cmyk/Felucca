/* SPDX-License-Identifier: GPL-3.0-only
 * Connect the original LXR two-bus mixer to the FM-1 ALNK0 PCM contract.
 * No voice processing or gain law is changed here.
 */
#include <stdint.h>
#include "config.h"
#include "mixer.h"
#include "lxr_fm1_output.h"
#include "lxr_fm1_audio_host.h"
#include "lxr_fm1_app.h"

#if OUTPUT_DMA_SIZE != LXR_FM1_AUDIO_BLOCK_FRAMES
#error "FM-1 render adapter must preserve the original 16-frame LXR block"
#endif

static int16_t lxr_bus_a[OUTPUT_DMA_SIZE * 2u];
static int16_t lxr_bus_b[OUTPUT_DMA_SIZE * 2u];

static void lxr_fm1_render_bus_block(void)
{
    mixer_calcNextSampleBlock(lxr_bus_a, lxr_bus_b);
}

int lxr_fm1_render_audio_half(int32_t *dst, uint32_t frames)
{
    if (dst == 0 || frames != OUTPUT_DMA_SIZE)
        return 0;

    lxr_fm1_render_bus_block();
    lxr_fm1_mix_stereo_s24lj(dst, lxr_bus_a, lxr_bus_b, frames);
    return 1;
}

int lxr_fm1_render_q15(int32_t *dst, uint32_t frames)
{
    uint32_t base, i;
    if (dst == 0 || frames == 0u || (frames % OUTPUT_DMA_SIZE) != 0u)
        return 0;

    for (base = 0; base < frames; base += OUTPUT_DMA_SIZE) {
        lxr_fm1_render_bus_block();
        for (i = 0; i < OUTPUT_DMA_SIZE * 2u; ++i)
            dst[base * 2u + i] = (int32_t)lxr_bus_a[i] + (int32_t)lxr_bus_b[i];
    }
    return 1;
}
