/* SPDX-License-Identifier: GPL-3.0-only
 * Connect the original LXR two-bus mixer to the FM-1 ALNK0 PCM contract.
 * No voice processing or gain law is changed here.
 */
#include <stdint.h>
#include "config.h"
#include "mixer.h"
#include "lxr_fm1_output.h"
#include "lxr_fm1_audio_host.h"

#if OUTPUT_DMA_SIZE != LXR_FM1_AUDIO_BLOCK_FRAMES
#error "FM-1 render adapter must preserve the original 16-frame LXR block"
#endif

static int16_t lxr_bus_a[OUTPUT_DMA_SIZE * 2u];
static int16_t lxr_bus_b[OUTPUT_DMA_SIZE * 2u];

int lxr_fm1_render_audio_half(int32_t *dst, uint32_t frames)
{
    if (dst == 0 || frames != OUTPUT_DMA_SIZE)
        return 0;

    mixer_calcNextSampleBlock(lxr_bus_a, lxr_bus_b);
    lxr_fm1_mix_stereo_s24lj(dst, lxr_bus_a, lxr_bus_b, frames);
    return 1;
}
