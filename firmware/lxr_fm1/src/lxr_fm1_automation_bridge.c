#include "lxr_fm1_automation_bridge.h"

static uint8_t dispatch_value(lxr_fm1_automation_bridge_t *bridge,
                              uint8_t destination, uint8_t value,
                              uint8_t update_original)
{
    lxr_fm1_seq_automation_message_t message;
    uint16_t parameter_number;

    if (bridge == 0 || bridge->original_cc_values == 0 ||
        bridge->dispatch == 0 || bridge->notify == 0 ||
        !lxr_fm1_seq_automation_encode(destination, &message))
        return 0u;

    /*
     * Original parser indices:
     * CC:  paramNr = data1 - 1; baseline index = paramNr + 1 = destination.
     * CC2: paramNr = data1 + 128; baseline index = paramNr = destination.
     */
    parameter_number = message.status == LXR_SEQ_AUTOMATION_MIDI_CC
        ? (uint16_t)message.data1 - 1u
        : (uint16_t)message.data1 + 128u;

    /* Do not mutate the saved baseline or notify modulation on an unsupported
       target: the actual DSP setter must accept it first. */
    if (!bridge->dispatch(bridge->context, &message, value))
        return 0u;

    if (update_original)
        bridge->original_cc_values[destination] = value;

    bridge->notify(bridge->context, parameter_number);
    return 1u;
}

uint8_t lxr_fm1_automation_bridge_apply(void *bridge_context,
                                        uint8_t track, uint8_t lane,
                                        uint8_t destination, uint8_t value)
{
    (void)track;
    (void)lane;
    return dispatch_value((lxr_fm1_automation_bridge_t *)bridge_context,
                          destination, value, 1u);
}

void lxr_fm1_automation_bridge_restore(void *bridge_context,
                                       uint8_t track, uint8_t lane,
                                       uint8_t destination)
{
    lxr_fm1_automation_bridge_t *bridge =
        (lxr_fm1_automation_bridge_t *)bridge_context;
    (void)track;
    (void)lane;
    if (bridge == 0 || bridge->original_cc_values == 0 ||
        !lxr_fm1_seq_automation_destination_supported(destination))
        return;
    (void)dispatch_value(bridge, destination,
                         bridge->original_cc_values[destination], 0u);
}
