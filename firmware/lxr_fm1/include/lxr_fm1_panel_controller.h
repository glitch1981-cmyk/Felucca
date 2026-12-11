/* LXR FM-1 panel event adapter.
 * Consumes normalized logical button edges and already-read encoder deltas.
 * It never scans hardware, writes DSP parameters, or mutates sequencer data.
 */
#ifndef LXR_FM1_PANEL_CONTROLLER_H
#define LXR_FM1_PANEL_CONTROLLER_H

#include <stdint.h>

#define LXR_FM1_PANEL_TRACK_COUNT 7u
#define LXR_FM1_PANEL_SAVE_HOLD_MS 700u

/* Logical button positions from firmware/src/panel.c. B_SCL is the physical
 * SEL key position on the FM-1 panel; in LXR mode it means confirm/enter.
 */
enum {
    LXR_FM1_PANEL_BUTTON_FX   = 0u,
    LXR_FM1_PANEL_BUTTON_SEL  = 1u,
    LXR_FM1_PANEL_BUTTON_ENV  = 2u,
    LXR_FM1_PANEL_BUTTON_LFO  = 3u,
    LXR_FM1_PANEL_BUTTON_EDIT = 4u,
    LXR_FM1_PANEL_BUTTON_GLO  = 5u,
    LXR_FM1_PANEL_BUTTON_HOME = 6u,
    LXR_FM1_PANEL_BUTTON_SAVE = 7u,
    LXR_FM1_PANEL_BUTTON_ARP  = 8u,
    LXR_FM1_PANEL_BUTTON_SEQ  = 9u,
    LXR_FM1_PANEL_BUTTON_PLAY = 10u,
    LXR_FM1_PANEL_BUTTON_REC  = 11u
};

#define LXR_FM1_PANEL_BUTTON_BIT(button) ((uint16_t)(1u << (button)))

typedef enum {
    LXR_FM1_PANEL_SCOPE_TRACK = 0u,
    LXR_FM1_PANEL_SCOPE_PATTERN = 1u
} lxr_fm1_panel_scope_t;

typedef enum {
    LXR_FM1_PANEL_SECTION_HOME = 0u,
    LXR_FM1_PANEL_SECTION_VOICE,
    LXR_FM1_PANEL_SECTION_LFO,
    LXR_FM1_PANEL_SECTION_SEQ,
    LXR_FM1_PANEL_SECTION_ENV,
    LXR_FM1_PANEL_SECTION_FX,
    LXR_FM1_PANEL_SECTION_MOD,
    LXR_FM1_PANEL_SECTION_GLOBAL,
    LXR_FM1_PANEL_SECTION_PRESET
} lxr_fm1_panel_section_t;

typedef enum {
    LXR_FM1_PANEL_SELECT_MENU = 0u,
    LXR_FM1_PANEL_SELECT_VOICE_PAGE,
    LXR_FM1_PANEL_SELECT_SEQ_CURSOR,
    LXR_FM1_PANEL_SELECT_SECTION_ITEM
} lxr_fm1_panel_select_target_t;

enum {
    LXR_FM1_PANEL_EVENT_NONE = 0u,
    LXR_FM1_PANEL_EVENT_CONFIRM = 1u << 0,
    LXR_FM1_PANEL_EVENT_CLEAR_TRACK = 1u << 1,
    LXR_FM1_PANEL_EVENT_CLEAR_PATTERN = 1u << 2,
    LXR_FM1_PANEL_EVENT_CLEAR_AUTO_TRACK = 1u << 3,
    LXR_FM1_PANEL_EVENT_CLEAR_AUTO_PATTERN = 1u << 4
};

typedef struct {
    uint16_t button_edges;       /* normalized logical edges, not raw matrix IDs */
    uint16_t buttons_down;       /* normalized logical held state */
    uint16_t save_held_ms;
    int32_t select_delta;
    int32_t presets_delta;
    int32_t algorithm_delta;
    uint8_t section;
    uint8_t scope;
    uint8_t selected_track;      /* 0..6 */
} lxr_fm1_panel_input_t;

typedef struct {
    uint16_t events;
    int32_t select_delta;
    int32_t presets_delta;
    int32_t track_delta;
    uint8_t select_target;
    uint8_t scope;
    uint8_t track;
} lxr_fm1_panel_output_t;

typedef struct {
    uint8_t save_hold_fired;
    uint8_t save_rec_fired;
} lxr_fm1_panel_controller_t;

void lxr_fm1_panel_controller_init(lxr_fm1_panel_controller_t *controller);
void lxr_fm1_panel_controller_update(lxr_fm1_panel_controller_t *controller,
                                     const lxr_fm1_panel_input_t *input,
                                     lxr_fm1_panel_output_t *output);

#endif
