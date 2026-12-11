/* SPDX-License-Identifier: GPL-3.0-only
 * Narrow, source-derived LXR automation-to-DSP adapter for FM-1.
 */
#ifndef LXR_FM1_DSP_AUTOMATION_H
#define LXR_FM1_DSP_AUTOMATION_H

#include "lxr_fm1_automation_bridge.h"

/* Initialize the bridge with the FM-1-owned original-value table and
 * the real LXR DSP setter/modulation-notification callbacks.
 */
void lxr_fm1_dsp_automation_init(lxr_fm1_automation_bridge_t *bridge);

/* Direct UI selector path for LFO and velocity-modulation targets. This calls
 * the original modNode_setDestination() routine; it is not an automation CC/CC2
 * setter. destination is an original LXR parameter ID (0 = Off).
 */
struct ModulatorStruct;
uint8_t lxr_fm1_dsp_apply_sound_parameter(uint16_t parameter, uint8_t value);
uint8_t lxr_fm1_dsp_get_sound_parameter(uint16_t parameter);
uint16_t lxr_fm1_dsp_get_velocity_target(uint8_t modulator);
uint16_t lxr_fm1_dsp_get_lfo_target(uint8_t voice);
uint8_t lxr_fm1_dsp_set_modulation_destination(struct ModulatorStruct *node,
                                                uint16_t destination);
uint8_t lxr_fm1_dsp_set_velocity_target(uint8_t modulator, uint16_t destination);
uint8_t lxr_fm1_dsp_set_lfo_target(uint8_t voice, uint16_t destination);


/* Drop-in callbacks for lxr_fm1_seq_dispatch_ops_t. The shared dispatch
 * context is intentionally ignored; the DSP bridge owns its own state.
 */
void lxr_fm1_dsp_automation_apply_callback(void *context,
                                              uint8_t track, uint8_t lane,
                                              uint8_t destination, uint8_t value);
void lxr_fm1_dsp_automation_restore_callback(void *context,
                                              uint8_t track, uint8_t lane,
                                              uint8_t destination);

#endif
