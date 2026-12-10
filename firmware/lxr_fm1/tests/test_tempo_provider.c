/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include "lxr_fm1_tempo.h"
#include "sequencer.h"

int main(void)
{
    assert(seq_getBpm() == 120u);
    assert(lxr_fm1_tempo_get_bpm() == 120u);
    lxr_fm1_tempo_set_bpm(97u);
    assert(seq_getBpm() == 97u);
    assert(lxr_fm1_tempo_get_bpm() == 97u);
    lxr_fm1_tempo_set_bpm(0u);
    assert(seq_getBpm() == 97u);
    return 0;
}
