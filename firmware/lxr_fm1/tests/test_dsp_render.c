/* SPDX-License-Identifier: GPL-3.0-only
 * Host regression: exercise each original LXR voice through its real mixer.
 * Uses only the deterministic test RNG; never linked into production firmware.
 */
#include <stdint.h>
#include <stdio.h>
#include "DrumVoice.h"
#include "Snare.h"
#include "CymbalVoice.h"
#include "HiHat.h"
#include "mixer.h"
#include "lxr_fm1_dsp.h"

static void trigger_voice(uint32_t voice)
{
    switch (voice) {
    case 0u: Drum_trigger(0u, 127u, 63u); break;
    case 1u: Drum_trigger(1u, 110u, 63u); break;
    case 2u: Drum_trigger(2u, 100u, 63u); break;
    case 3u: Snare_trigger(120u, 63u); break;
    case 4u: Cymbal_trigger(110u, 63u); break;
    case 5u: HiHat_trigger(127u, 0u, 63u); break;
    default: break;
    }
}

int main(void)
{
    static const char *names[6] = {
        "Drum 1", "Drum 2", "Drum 3", "Snare", "Cymbal", "HiHat"
    };
    int16_t bus_a[OUTPUT_DMA_SIZE * 2u];
    int16_t bus_b[OUTPUT_DMA_SIZE * 2u];
    uint32_t voice, block, i;

    if (!lxr_fm1_dsp_init()) {
        fputs("FAIL: LXR DSP initialization\n", stderr);
        return 1;
    }

    for (voice = 0; voice < 6u; ++voice) {
        int32_t peak = 0;
        for (i = 0; i < 6u; ++i)
            mixer_audioRouting[i] = 0u;  /* all other voices go to bus A */
        mixer_audioRouting[voice] = 1u;   /* isolate this voice on bus B */
        trigger_voice(voice);

        for (block = 0; block < 128u; ++block) {
            mixer_calcNextSampleBlock(bus_a, bus_b);
            for (i = 0; i < OUTPUT_DMA_SIZE * 2u; ++i) {
                int32_t v = bus_a[i];
                if (v < 0) v = -v;
                if (v > peak) peak = v;
            }
        }
        if (peak == 0) {
            fprintf(stderr, "FAIL: %s rendered silence\n", names[voice]);
            return 1;
        }
        printf("PASS: %s rendered (peak=%ld)\n", names[voice], (long)peak);
    }
    return 0;
}
