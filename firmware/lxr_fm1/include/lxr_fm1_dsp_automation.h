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

#endif
