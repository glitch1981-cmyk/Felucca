/* SPDX-License-Identifier: GPL-3.0-only
 * Minimal MIDI state contract used by original ParameterArray.c and the
 * FM-1 source-derived automation adapter. MIDI transport is not included.
 */
#ifndef LXR_FM1_MIDI_PARSER_COMPAT_H
#define LXR_FM1_MIDI_PARSER_COMPAT_H
#include <stdint.h>
extern uint8_t midi_NoteOverride[7];
#define LXR_FM1_MIDI_CC_VALUE_COUNT 0xffu
extern uint8_t midiParser_originalCcValues[LXR_FM1_MIDI_CC_VALUE_COUNT];
#endif
