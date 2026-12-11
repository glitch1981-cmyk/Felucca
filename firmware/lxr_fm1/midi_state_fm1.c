/* SPDX-License-Identifier: GPL-3.0-only
 * FM-1-owned parameter state; no MIDI transport/parser is included.
 */
#include <stdint.h>
#include "lxr_fm1_automation_bridge.h"

uint8_t midi_NoteOverride[7];
uint8_t midiParser_originalCcValues[LXR_FM1_AUTOMATION_VALUE_COUNT];
