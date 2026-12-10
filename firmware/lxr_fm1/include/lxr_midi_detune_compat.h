/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef LXR_MIDI_DETUNE_COMPAT_H
#define LXR_MIDI_DETUNE_COMPAT_H
#include <stdint.h>
/* Exact source-compatible subset used by the pinned LXR Oscillator.c. */
float midiParser_calcDetune(uint8_t value);
#endif
