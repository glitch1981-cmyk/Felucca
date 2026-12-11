/* SPDX-License-Identifier: GPL-3.0-only
 * FM-1 sequencer-to-original-LXR voice trigger adapter.
 *
 * The seven sequencer tracks map onto the six original DSP engines exactly
 * as in Sonic Potions LXR MidiVoiceControl.c: three drum voices, snare,
 * cymbal, and closed/open hi-hat sharing the original HiHat engine.
 */
#ifndef LXR_FM1_SEQ_DSP_ADAPTER_H
#define LXR_FM1_SEQ_DSP_ADAPTER_H

#include "lxr_fm1_sequencer_runtime.h"

/* Populate only the local-DSP callbacks. MIDI output and clock output remain
 * unset until the FM-1 MIDI transport adapter is connected.
 */
uint8_t lxr_fm1_seq_dsp_adapter_init(lxr_fm1_seq_runtime_ops_t *ops);

#endif
