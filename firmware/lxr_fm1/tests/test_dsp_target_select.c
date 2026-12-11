#include <assert.h>
#include <stdint.h>
#include "modulationNode.h"
#include "DrumVoice.h"
#include "Snare.h"
#include "CymbalVoice.h"
#include "HiHat.h"
#include "lxr_fm1_dsp_automation.h"

DrumVoice voiceArray[NUM_VOICES];
SnareVoice snareVoice;
CymbalVoice cymbalVoice;
HiHatVoice hatVoice;
ModulationNode velocityModulators[6];

static ModulationNode *last_node;
static uint16_t last_destination;
static unsigned calls;

void modNode_setDestination(ModulationNode *node, uint16_t destination)
{
    last_node = node;
    last_destination = destination;
    calls++;
}

#define CHECK_TARGET(node_, expression_, destination_) do { \
    unsigned before_ = calls; \
    assert(expression_); \
    assert(calls == before_ + 1u); \
    assert(last_node == (node_)); \
    assert(last_destination == (destination_)); \
} while (0)

int main(void)
{
    ModulationNode standalone;
    unsigned before;

    CHECK_TARGET(&standalone,
        lxr_fm1_dsp_set_modulation_destination(&standalone, PAR_NONE), PAR_NONE);
    CHECK_TARGET(&standalone,
        lxr_fm1_dsp_set_modulation_destination(
            &standalone, (uint16_t)(END_OF_SOUND_PARAMETERS - 1u)),
        (uint16_t)(END_OF_SOUND_PARAMETERS - 1u));

    CHECK_TARGET(&velocityModulators[5],
        lxr_fm1_dsp_set_velocity_target(5u, PAR_NONE), PAR_NONE);
    assert(!lxr_fm1_dsp_set_velocity_target(6u, PAR_NONE));

    CHECK_TARGET(&voiceArray[0].lfo.modTarget,
        lxr_fm1_dsp_set_lfo_target(0u, PAR_NONE), PAR_NONE);
    CHECK_TARGET(&snareVoice.lfo.modTarget,
        lxr_fm1_dsp_set_lfo_target(3u, PAR_NONE), PAR_NONE);
    CHECK_TARGET(&cymbalVoice.lfo.modTarget,
        lxr_fm1_dsp_set_lfo_target(4u, PAR_NONE), PAR_NONE);
    CHECK_TARGET(&hatVoice.lfo.modTarget,
        lxr_fm1_dsp_set_lfo_target(5u, PAR_NONE), PAR_NONE);
    assert(!lxr_fm1_dsp_set_lfo_target(6u, PAR_NONE));

    before = calls;
    assert(!lxr_fm1_dsp_set_modulation_destination(
        &standalone, END_OF_SOUND_PARAMETERS));
    assert(!lxr_fm1_dsp_set_modulation_destination(0, PAR_NONE));
    assert(!lxr_fm1_dsp_set_velocity_target(0u, END_OF_SOUND_PARAMETERS));
    assert(!lxr_fm1_dsp_set_lfo_target(0u, END_OF_SOUND_PARAMETERS));
    assert(calls == before);

    return 0;
}
