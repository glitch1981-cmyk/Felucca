/* Copyright 2013 Julian Schmidt. FM-1 navigation adapts the original LXR
 * voice/page model to Felucca's normalized panel roles. See LICENSES/LXR.txt.
 */
#ifndef LXR_FM1_UI_STATE_H
#define LXR_FM1_UI_STATE_H

#include <stdint.h>
#include "lxr_fm1_ui_parameter_dispatch.h"

#define LXR_FM1_UI_CARD_TEXT_LENGTH 4u

typedef struct {
    uint16_t parameter;
    uint8_t raw_value;
    const char *label;
    char value[LXR_FM1_UI_CARD_TEXT_LENGTH];
} lxr_fm1_ui_card_t;

typedef enum {
    LXR_FM1_UI_MODE_LIVE = 0,
    LXR_FM1_UI_MODE_EDIT = 1
} lxr_fm1_ui_mode_t;

typedef struct {
    uint8_t mode;        /* LIVE performance controls or full EDIT pages */
    uint8_t track;       /* original LXR track/voice 0..6 */
    uint8_t page;        /* original voice subpage 0..7 */
    uint8_t bank;        /* four main knobs: slots 0..3 or 4..7 */
    uint8_t seq_workspace;
    uint8_t seq_pattern;
    uint8_t seq_step;
    uint8_t seq_bank;      /* 0: step core, 1: automation lanes */
    lxr_fm1_ui_parameter_context_t parameters;
} lxr_fm1_ui_state_t;

void lxr_fm1_ui_state_init(lxr_fm1_ui_state_t *state);
uint8_t lxr_fm1_ui_state_set_mode(lxr_fm1_ui_state_t *state,
                                  lxr_fm1_ui_mode_t mode);
uint8_t lxr_fm1_ui_state_turn_algorithm(lxr_fm1_ui_state_t *state, int32_t delta);
uint8_t lxr_fm1_ui_state_turn_select(lxr_fm1_ui_state_t *state, int32_t delta);
uint8_t lxr_fm1_ui_state_set_page(lxr_fm1_ui_state_t *state, uint8_t page);
uint8_t lxr_fm1_ui_state_set_bank(lxr_fm1_ui_state_t *state, uint8_t bank);
uint8_t lxr_fm1_ui_state_enter_seq(lxr_fm1_ui_state_t *state);
uint8_t lxr_fm1_ui_state_leave_seq(lxr_fm1_ui_state_t *state);
uint8_t lxr_fm1_ui_state_turn_seq_pattern(lxr_fm1_ui_state_t *state, int32_t delta);
uint8_t lxr_fm1_ui_state_toggle_seq_step(lxr_fm1_ui_state_t *state);
uint8_t lxr_fm1_ui_state_toggle_seq_bank(lxr_fm1_ui_state_t *state);
uint16_t lxr_fm1_ui_state_knob_parameter(const lxr_fm1_ui_state_t *state,
                                         uint8_t knob);
const char *lxr_fm1_ui_state_page_name(const lxr_fm1_ui_state_t *state);
uint8_t lxr_fm1_ui_state_card(const lxr_fm1_ui_state_t *state,
                              uint8_t knob,
                              lxr_fm1_ui_card_t *card);
uint8_t lxr_fm1_ui_state_turn_knob(lxr_fm1_ui_state_t *state,
                                   uint8_t knob,
                                   int8_t delta);

#endif
