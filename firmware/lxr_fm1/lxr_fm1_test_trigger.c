/* SPDX-License-Identifier: GPL-3.0-only
 * Diagnostic-only trigger sequence for the LXR audio-path test image.
 * One call triggers the next original voice; no sequencer or UI dependency.
 */
#include <stdint.h>
#include "DrumVoice.h"
#include "Snare.h"
#include "CymbalVoice.h"
#include "HiHat.h"

void lxr_fm1_test_trigger_next(void)
{
    static uint8_t voice;
    switch (voice) {
    case 0u: Drum_trigger(0u, 127u, 63u); break;
    case 1u: Drum_trigger(1u, 110u, 63u); break;
    case 2u: Drum_trigger(2u, 100u, 63u); break;
    case 3u: Snare_trigger(120u, 63u); break;
    case 4u: Cymbal_trigger(110u, 63u); break;
    case 5u: HiHat_trigger(127u, 0u, 63u); break;
    default: voice = 0u; break;
    }
    voice = (uint8_t)((voice + 1u) % 6u);
}
