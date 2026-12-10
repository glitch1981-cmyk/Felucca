/* SPDX-License-Identifier: GPL-3.0-only
 * Minimal MIDI note-override storage contract used by original ParameterArray.c.
 * MIDI transport/parser implementation is intentionally outside this DSP host.
 */
#ifndef LXR_FM1_MIDI_PARSER_COMPAT_H
#define LXR_FM1_MIDI_PARSER_COMPAT_H
#include <stdint.h>
extern uint8_t midi_NoteOverride[7];
#endif
