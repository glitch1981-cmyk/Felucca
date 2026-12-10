/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef LXR_FM1_TEMPO_H
#define LXR_FM1_TEMPO_H
#include <stdint.h>

/* The original LFO sync code asks the sequencer only for BPM.
 * Default matches original LXR boot setup; application may update it.
 */
void lxr_fm1_tempo_set_bpm(uint16_t bpm);
uint16_t lxr_fm1_tempo_get_bpm(void);

#endif
