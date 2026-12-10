/* SPDX-License-Identifier: GPL-3.0-only
 * Exact isolated implementation of the only MidiParser function called by
 * the pinned LXR Oscillator.c. The full MIDI parser is not part of the DSP host.
 */
#include "lxr_midi_detune_compat.h"

#define SEMITONE_UP 1.0594630943592952645618252949463f

float midiParser_calcDetune(uint8_t value)
{
    /* Kept expression-for-expression with pinned SonicPotions/LXR source. */
    float frac = (value / 127.f - 0.5f);
    float cent = 1;
    if (cent >= 0)
    {
        cent += frac * (SEMITONE_UP - 1);
    }
    else
    {
        cent += frac * (SEMITONE_UP - 1);
    }
    return cent;
}
