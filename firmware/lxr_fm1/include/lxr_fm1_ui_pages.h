/* Copyright 2013 Julian Schmidt. LXR parameter/page identifiers follow the
 * pinned Sonic Potions LXR source. See LICENSES/LXR.txt for the applicable
 * upstream terms.
 * LXR-to-FM-1 UI page descriptors. Parameter IDs follow the pinned upstream
 * Sonic Potions LXR front/LxrAvr/Parameters.h and Menu/menuPages.h.
 */
#ifndef LXR_FM1_UI_PAGES_H
#define LXR_FM1_UI_PAGES_H

#include <stdint.h>
#include "Parameters.h"

#define LXR_FM1_UI_TRACK_COUNT 7u
#define LXR_FM1_UI_VOICE_PAGE_COUNT 8u
#define LXR_FM1_UI_PAGE_PARAM_SLOTS 8u

typedef enum {
    LXR_FM1_UI_OSC = 0,
    LXR_FM1_UI_AMP_ENV,
    LXR_FM1_UI_MOD,
    LXR_FM1_UI_FM,
    LXR_FM1_UI_TRANSIENT,
    LXR_FM1_UI_FILTER,
    LXR_FM1_UI_LFO,
    LXR_FM1_UI_MIX
} lxr_fm1_ui_voice_page_t;

typedef struct {
    const char *name;
    uint16_t param[LXR_FM1_UI_PAGE_PARAM_SLOTS];
} lxr_fm1_ui_page_desc_t;

/* Track order is the original LXR order: Drum 1, Drum 2, Drum 3,
 * Snare/Clap, Cymbal, Closed Hi-Hat, Open Hi-Hat. */
extern const lxr_fm1_ui_page_desc_t
    lxr_fm1_ui_voice_pages[LXR_FM1_UI_TRACK_COUNT][LXR_FM1_UI_VOICE_PAGE_COUNT];

extern const lxr_fm1_ui_page_desc_t lxr_fm1_ui_global_pages[2];
extern const lxr_fm1_ui_page_desc_t lxr_fm1_ui_performance_page;
extern const lxr_fm1_ui_page_desc_t lxr_fm1_ui_step_page;
extern const lxr_fm1_ui_page_desc_t lxr_fm1_ui_euclid_page;
extern const lxr_fm1_ui_page_desc_t lxr_fm1_ui_pattern_page;
extern const lxr_fm1_ui_page_desc_t lxr_fm1_ui_recording_page;
extern const lxr_fm1_ui_page_desc_t lxr_fm1_ui_som_page;

const lxr_fm1_ui_page_desc_t *
lxr_fm1_ui_voice_page(uint8_t track, uint8_t page);

uint16_t lxr_fm1_ui_page_parameter(const lxr_fm1_ui_page_desc_t *page,
                                   uint8_t slot);

uint8_t lxr_fm1_ui_page_parameter_count(const lxr_fm1_ui_page_desc_t *page);
/* Map one of the four FM-1 main knobs to the active 4-slot page bank.
 * bank is 0 or 1; knob is 0..3. Empty/invalid slots return PAR_NONE.
 */
uint16_t lxr_fm1_ui_page_knob_parameter(const lxr_fm1_ui_page_desc_t *page,
                                        uint8_t bank,
                                        uint8_t knob);

/* Original LXR front-panel names, resolved per voice/page/slot. Empty source
 * slots return an empty label; track names distinguish the two hi-hat parts. */
const char *lxr_fm1_ui_track_name(uint8_t track);
const char *lxr_fm1_ui_page_parameter_label(uint8_t track, uint8_t page,
                                            uint8_t slot);
const char *lxr_fm1_ui_live_parameter_label(uint8_t knob);

#endif
