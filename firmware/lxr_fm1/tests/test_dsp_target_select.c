#include <assert.h>
#include <stdint.h>
#include "modulationNode.h"
#include "lxr_fm1_dsp_automation.h"

static ModulationNode *last_node;
static uint16_t last_destination;
static unsigned calls;

void modNode_setDestination(ModulationNode *node, uint16_t destination)
{
    last_node = node;
    last_destination = destination;
    calls++;
}

int main(void)
{
    ModulationNode node;
    unsigned before;

    assert(lxr_fm1_dsp_set_modulation_destination(&node, PAR_NONE));
    assert(last_node == &node && last_destination == PAR_NONE && calls == 1u);

    assert(lxr_fm1_dsp_set_modulation_destination(
        &node, (uint16_t)(END_OF_SOUND_PARAMETERS - 1u)));
    assert(last_node == &node);
    assert(last_destination == END_OF_SOUND_PARAMETERS - 1u);
    assert(calls == 2u);

    before = calls;
    assert(!lxr_fm1_dsp_set_modulation_destination(
        &node, END_OF_SOUND_PARAMETERS));
    assert(!lxr_fm1_dsp_set_modulation_destination(0, PAR_NONE));
    assert(calls == before);

    return 0;
}
