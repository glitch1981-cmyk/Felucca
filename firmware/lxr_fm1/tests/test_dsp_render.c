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
#include "lxr_fm1_app.h"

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

    for (voice = 0; voice < 6u; ++voice) {
        int32_t peak = 0;
        if (!lxr_fm1_dsp_init()) {
            fputs("FAIL: LXR DSP initialization\n", stderr);
            return 1;
        }
        /* mixer_init restores the stock default route (DAC1 stereo -> bus B).
         * Reinitializing isolates the current voice from every previous tail. */
        trigger_voice(voice);

        for (block = 0; block < 128u; ++block) {
            mixer_calcNextSampleBlock(bus_a, bus_b);
            for (i = 0; i < OUTPUT_DMA_SIZE * 2u; ++i) {
                int32_t v = bus_b[i];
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

    {
        int32_t app_q15[32u * 2u];
        int32_t peak = 0;
        if (!lxr_fm1_dsp_init()) {
            fputs("FAIL: LXR DSP reinitialization for app bridge\\n", stderr);
            return 1;
        }
        Drum_trigger(0u, 127u, 63u);
        if (!lxr_fm1_render_q15(app_q15, 32u)) {
            fputs("FAIL: LXR 32-frame application bridge rejected block\\n", stderr);
            return 1;
        }
        for (i = 0; i < 32u * 2u; ++i) {
            int32_t v = app_q15[i];
            if (v < 0) v = -v;
            if (v > peak) peak = v;
        }
        if (peak == 0) {
            fputs("FAIL: LXR application Q15 bridge rendered silence\\n", stderr);
            return 1;
        }
        printf("PASS: LXR app Q15 bridge renders 32 frames (peak=%ld)\\n", (long)peak);
    }
    return 0;
}
