/* Copyright 2013 Julian Schmidt. Derived from Sonic Potions LXR Menu/menu.c
 * and MenuText.h. See LICENSES/LXR.txt for applicable upstream terms. */
#ifndef LXR_FM1_UI_VALUE_FORMAT_H
#define LXR_FM1_UI_VALUE_FORMAT_H

#include <stdint.h>
#include "Parameters.h"

/* Formats the original LXR compact three-character value field.
 * out must provide at least four bytes; a trailing NUL is always written.
 * Returns 1 for a recognized parameter and 0 for an invalid parameter ID.
 * Invalid enum/target values are rendered as "---" rather than indexing
 * outside the original AVR PROGMEM tables.
 */
uint8_t lxr_fm1_ui_format_value(uint16_t parameter, uint8_t value,
                                char out[4]);

#endif
