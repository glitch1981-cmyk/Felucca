/* SPDX-License-Identifier: GPL-3.0-only
 * Source-faithful initialization of the original six LXR voice engines.
 * Hardware, trigger outputs, MIDI transport and sequencer startup are omitted.
 */
#include <stdint.h>
#include "mixer.h"
#include "ParameterArray.h"
#include "modulationNode.h"
#include "random.h"
#include "DrumVoice.h"
#include "Snare.h"
#include "CymbalVoice.h"
#include "HiHat.h"
#include "lxr_fm1_dsp.h"
#include "lxr_fm1_dsp_automation.h"

_Static_assert(LXR_FM1_AUTOMATION_VALUE_COUNT == END_OF_SOUND_PARAMETERS,
               "FM-1 original-value table must cover every LXR sound parameter");

int lxr_fm1_dsp_init(void)
{
    uint8_t i;

    /* Matches original main.c order for mixer and parameter pointer binding. */
    mixer_init();
    parameterArray_init();

    /* The six velocity modulators are initialized before the voice LFO nodes. */
    for (i = 0; i < 6u; ++i)
        modNode_init(&velocityModulators[i]);

    /* Production provider must be linked; host-only deterministic RNG is forbidden. */
    initRng();

    initDrumVoice();
    Snare_init();
    HiHat_init();
    Cymbal_init();

    /* Bind only after all six voices, parameter pointers and modulation nodes exist. */
    {
        static lxr_fm1_automation_bridge_t automation_bridge;
        lxr_fm1_dsp_automation_init(&automation_bridge);
    }

    return 1;
}
