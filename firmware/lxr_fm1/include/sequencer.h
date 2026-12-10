/* SPDX-License-Identifier: GPL-3.0-only
 * Narrow BPM-only contract required by the original LXR LFO module.
 * This is not a sequencer implementation.
 */
#ifndef LXR_FM1_SEQUENCER_BPM_COMPAT_H
#define LXR_FM1_SEQUENCER_BPM_COMPAT_H
#include <stdint.h>
uint16_t seq_getBpm(void);
#endif
