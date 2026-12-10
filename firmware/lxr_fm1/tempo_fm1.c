/* SPDX-License-Identifier: GPL-3.0-only
 * BPM-only provider for original LXR synchronized LFO calculations.
 * This deliberately does not implement or replace the LXR sequencer.
 */
#include <stdint.h>
#include "sequencer.h"
#include "lxr_fm1_tempo.h"

static volatile uint16_t current_bpm = 120u;

uint16_t seq_getBpm(void)
{
    return current_bpm;
}

void lxr_fm1_tempo_set_bpm(uint16_t bpm)
{
    if (bpm != 0u)
        current_bpm = bpm;
}

uint16_t lxr_fm1_tempo_get_bpm(void)
{
    return current_bpm;
}
