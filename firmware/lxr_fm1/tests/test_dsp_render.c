/* SPDX-License-Identifier: GPL-3.0-only
 * Host regression: exercise the original six LXR voices through its real mixer.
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

int main(void)
{
    int16_t bus_a[OUTPUT_DMA_SIZE * 2u];
    int16_t bus_b[OUTPUT_DMA_SIZE * 2u];
    int32_t peak_a = 0, peak_b = 0;
    uint32_t block, i;

    if (!lxr_fm1_dsp_init()) {
        fputs("FAIL: LXR DSP initialization\n", stderr);
        return 1;
    }

    /* Trigger every original voice through its public DSP entry point. */
    Drum_trigger(0u, 127u, 63u);
    Drum_trigger(1u, 110u, 63u);
    Drum_trigger(2u, 100u, 63u);
    Snare_trigger(120u, 63u);
    Cymbal_trigger(110u, 63u);
    HiHat_trigger(127u, 0u, 63u);
    for (block = 0; block < 128u; ++block) {
        mixer_calcNextSampleBlock(bus_a, bus_b);
        for (i = 0; i < OUTPUT_DMA_SIZE * 2u; ++i) {
            int32_t a = bus_a[i];
            int32_t b = bus_b[i];
            if (a < 0) a = -a;
            if (b < 0) b = -b;
            if (a > peak_a) peak_a = a;
            if (b > peak_b) peak_b = b;
        }
    }

    if (peak_a == 0 && peak_b == 0) {
        fputs("FAIL: six LXR voices produced silence\n", stderr);
        return 1;
    }
    printf("PASS: six original LXR voices render through mixer (bus A peak=%ld, bus B peak=%ld)\n",
           (long)peak_a, (long)peak_b);
    return 0;
}
