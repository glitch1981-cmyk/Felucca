/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <math.h>
#include "lxr_midi_detune_compat.h"
#include "lxr_sequencer_compat.h"

int main(void)
{
    assert(SEQ_DEFAULT_NOTE == 63);

    assert(fabsf(midiParser_calcDetune(0) - 0.9702684283256531f) < 1e-7f);
    assert(fabsf(midiParser_calcDetune(63) - 0.9997658729553223f) < 1e-7f);
    assert(fabsf(midiParser_calcDetune(64) - 1.0002341270446777f) < 1e-7f);
    assert(fabsf(midiParser_calcDetune(127) - 1.0297315120697021f) < 1e-7f);
    assert(midiParser_calcDetune(0) < midiParser_calcDetune(63));
    assert(midiParser_calcDetune(63) < midiParser_calcDetune(64));
    assert(midiParser_calcDetune(64) < midiParser_calcDetune(127));
    return 0;
}
