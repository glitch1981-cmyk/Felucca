/*
 * Narrow bridge between sequencer automation nodes and the original LXR
 * CC/CC2 DSP dispatch. The FM-1 integration supplies the source-derived
 * parameter setter and modulation-baseline notification callbacks.
 */
#ifndef LXR_FM1_AUTOMATION_BRIDGE_H
#define LXR_FM1_AUTOMATION_BRIDGE_H

#include "lxr_fm1_sequencer_automation.h"

/* All original sound parameter IDs 0..227, including open-hat note override. */
#define LXR_FM1_AUTOMATION_VALUE_COUNT 228u

/* Return zero when the parameter is not implemented by the FM-1 DSP adapter. */
typedef uint8_t (*lxr_fm1_automation_dispatch_fn)(
    void *context, const lxr_fm1_seq_automation_message_t *message,
    uint8_t value);
typedef void (*lxr_fm1_automation_notify_fn)(void *context,
                                              uint16_t parameter_number);

typedef struct {
    uint8_t *original_cc_values;
    lxr_fm1_automation_dispatch_fn dispatch;
    lxr_fm1_automation_notify_fn notify;
    void *context;
} lxr_fm1_automation_bridge_t;

/*
 * Dispatch one stored LXR destination. Apply updates the original-value
 * baseline only after the DSP setter accepts the target; restore reuses the
 * saved baseline without overwriting it. Both paths notify modulation after
 * the DSP setter, matching midiParser_ccHandler() ->
 * modNode_originalValueChanged().
 */
uint8_t lxr_fm1_automation_bridge_apply(void *bridge_context,
                                        uint8_t track, uint8_t lane,
                                        uint8_t destination, uint8_t value);
void lxr_fm1_automation_bridge_restore(void *bridge_context,
                                       uint8_t track, uint8_t lane,
                                       uint8_t destination);

#endif
