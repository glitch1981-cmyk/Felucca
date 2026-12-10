/*
 * FM-1-owned sequencer storage types, ported from Sonic Potions LXR v1.
 *
 * Upstream source: SonicPotions/LXR
 * Commit: dee49689f3f0cdf8f9b7b5e79628cfdca1b79394
 * Original file: mainboard/LxrStm32/src/Sequencer/sequencer.h
 *
 * Copyright 2013 Julian Schmidt.
 * This file is part of the Sonic Potions LXR drumsynth firmware.
 *
 * Redistribution and use of the LXR code or derivative works are permitted
 * provided that:
 * - The code may not be sold or used in a commercial product or activity.
 * - Modified-source redistributions include the complete source for all
 *   components used by a binary built from the modified sources, subject to
 *   the upstream operating-system-component exception.
 * - Redistributions reproduce the copyright notice, conditions and disclaimer.
 *
 * THIS SOFTWARE IS PROVIDED "AS IS", WITHOUT EXPRESS OR IMPLIED WARRANTIES.
 * See the upstream LXR license text for the complete disclaimer.
 *
 * This is the original LXR sequencer's storage contract only. It deliberately
 * does not claim that playback, clock, MIDI, UI, or persistence are ported.
 */
#ifndef LXR_FM1_SEQUENCER_TYPES_H
#define LXR_FM1_SEQUENCER_TYPES_H

#include <stdint.h>

#define LXR_SEQ_NUM_TRACKS       7u
#define LXR_SEQ_NUM_PATTERNS     8u
#define LXR_SEQ_NUM_STEPS        128u
#define LXR_SEQ_MAIN_STEPS       16u
#define LXR_SEQ_SUBSTEPS         8u
#define LXR_SEQ_NO_AUTOMATION       0xffu
#define LXR_SEQ_DEFAULT_VOLUME      100u
#define LXR_SEQ_DEFAULT_PROBABILITY 127u
#define LXR_SEQ_DEFAULT_NOTE     63u
#define LXR_SEQ_STEP_ACTIVE_MASK 0x80u
#define LXR_SEQ_STEP_VOLUME_MASK 0x7fu

typedef struct {
    uint8_t volume;
    uint8_t probability;
    uint8_t note;
    uint8_t param1_number;
    uint8_t param1_value;
    uint8_t param2_number;
    uint8_t param2_value;
} lxr_fm1_step_t;

typedef struct {
    uint8_t change_bar;
    uint8_t next_pattern;
} lxr_fm1_pattern_setting_t;

typedef union {
    uint8_t value;
    struct {
        unsigned length : 4;
        unsigned rotate : 4;
    } fields;
} lxr_fm1_length_rotate_t;

typedef struct {
    lxr_fm1_step_t steps[LXR_SEQ_NUM_PATTERNS][LXR_SEQ_NUM_TRACKS][LXR_SEQ_NUM_STEPS];
    uint16_t main_steps[LXR_SEQ_NUM_PATTERNS][LXR_SEQ_NUM_TRACKS];
    lxr_fm1_pattern_setting_t settings[LXR_SEQ_NUM_PATTERNS];
    lxr_fm1_length_rotate_t length_rotate[LXR_SEQ_NUM_PATTERNS][LXR_SEQ_NUM_TRACKS];
} lxr_fm1_pattern_set_t;

typedef struct {
    lxr_fm1_step_t steps[LXR_SEQ_NUM_TRACKS][LXR_SEQ_NUM_STEPS];
    uint16_t main_steps[LXR_SEQ_NUM_TRACKS];
    lxr_fm1_pattern_setting_t settings;
    lxr_fm1_length_rotate_t length_rotate[LXR_SEQ_NUM_TRACKS];
} lxr_fm1_temp_pattern_t;

/* These are ABI guards for the pinned upstream byte layout. */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(lxr_fm1_step_t) == 7u, "LXR Step layout changed");
_Static_assert(sizeof(lxr_fm1_pattern_setting_t) == 2u, "LXR PatternSetting layout changed");
_Static_assert(sizeof(lxr_fm1_length_rotate_t) == 4u, "LXR LengthRotate layout changed");
_Static_assert(sizeof(lxr_fm1_pattern_set_t) == 50528u, "LXR PatternSet layout changed");
_Static_assert(sizeof(lxr_fm1_temp_pattern_t) == 6316u, "LXR TempPattern layout changed");
#endif

static inline uint8_t lxr_fm1_step_is_active(const lxr_fm1_step_t *step)
{
    return (uint8_t)((step->volume & LXR_SEQ_STEP_ACTIVE_MASK) != 0u);
}

static inline uint8_t lxr_fm1_step_volume(const lxr_fm1_step_t *step)
{
    return (uint8_t)(step->volume & LXR_SEQ_STEP_VOLUME_MASK);
}

static inline void lxr_fm1_step_set_active(lxr_fm1_step_t *step, uint8_t active)
{
    step->volume = (uint8_t)((step->volume & LXR_SEQ_STEP_VOLUME_MASK) |
                             (active ? LXR_SEQ_STEP_ACTIVE_MASK : 0u));
}

#endif
