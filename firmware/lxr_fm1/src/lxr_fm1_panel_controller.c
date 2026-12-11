#include "lxr_fm1_panel_controller.h"

static uint8_t clamp_track(uint8_t track, int32_t delta)
{
    int32_t next = (int32_t)track + delta;
    if (next < 0)
        return 0u;
    if (next >= (int32_t)LXR_FM1_PANEL_TRACK_COUNT)
        return (uint8_t)(LXR_FM1_PANEL_TRACK_COUNT - 1u);
    return (uint8_t)next;
}

void lxr_fm1_panel_controller_init(lxr_fm1_panel_controller_t *controller)
{
    if (controller == 0)
        return;
    controller->save_hold_fired = 0u;
    controller->save_rec_fired = 0u;
}

void lxr_fm1_panel_controller_update(lxr_fm1_panel_controller_t *controller,
                                     const lxr_fm1_panel_input_t *input,
                                     lxr_fm1_panel_output_t *output)
{
    uint16_t save_bit = LXR_FM1_PANEL_BUTTON_BIT(LXR_FM1_PANEL_BUTTON_SAVE);
    uint16_t rec_bit = LXR_FM1_PANEL_BUTTON_BIT(LXR_FM1_PANEL_BUTTON_REC);
    uint16_t sel_bit = LXR_FM1_PANEL_BUTTON_BIT(LXR_FM1_PANEL_BUTTON_SEL);
    uint8_t save_down, rec_down, chord_down;

    if (output == 0)
        return;
    output->events = LXR_FM1_PANEL_EVENT_NONE;
    output->select_delta = 0;
    output->presets_delta = 0;
    output->track_delta = 0;
    output->select_target = LXR_FM1_PANEL_SELECT_MENU;
    output->scope = LXR_FM1_PANEL_SCOPE_TRACK;
    output->track = 0u;

    if (controller == 0 || input == 0)
        return;

    output->scope = input->scope == LXR_FM1_PANEL_SCOPE_PATTERN
        ? LXR_FM1_PANEL_SCOPE_PATTERN : LXR_FM1_PANEL_SCOPE_TRACK;
    output->track = input->selected_track < LXR_FM1_PANEL_TRACK_COUNT
        ? input->selected_track : 0u;

    /* MASTER is deliberately absent from this API: it remains hardware master volume. */
    output->select_delta = input->select_delta;
    output->presets_delta = input->presets_delta;
    if (input->section == LXR_FM1_PANEL_SECTION_SEQ)
        output->select_target = LXR_FM1_PANEL_SELECT_SEQ_CURSOR;
    else if (input->section == LXR_FM1_PANEL_SECTION_VOICE ||
             input->section == LXR_FM1_PANEL_SECTION_LFO ||
             input->section == LXR_FM1_PANEL_SECTION_ENV ||
             input->section == LXR_FM1_PANEL_SECTION_FX ||
             input->section == LXR_FM1_PANEL_SECTION_MOD)
        output->select_target = LXR_FM1_PANEL_SELECT_VOICE_PAGE;
    else if (input->section == LXR_FM1_PANEL_SECTION_GLOBAL ||
             input->section == LXR_FM1_PANEL_SECTION_PRESET)
        output->select_target = LXR_FM1_PANEL_SELECT_SECTION_ITEM;

    if (input->algorithm_delta != 0) {
        uint8_t next = clamp_track(output->track, input->algorithm_delta);
        output->track_delta = (int32_t)next - (int32_t)output->track;
        output->track = next;
    }

    if ((input->button_edges & sel_bit) != 0u)
        output->events |= LXR_FM1_PANEL_EVENT_CONFIRM;

    save_down = (uint8_t)((input->buttons_down & save_bit) != 0u);
    rec_down = (uint8_t)((input->buttons_down & rec_bit) != 0u);
    chord_down = (uint8_t)(save_down && rec_down);

    /* SAVE+REC is a one-shot automation-clear gesture for the active scope. */
    if (chord_down) {
        if (!controller->save_rec_fired) {
            output->events |= output->scope == LXR_FM1_PANEL_SCOPE_PATTERN
                ? LXR_FM1_PANEL_EVENT_CLEAR_AUTO_PATTERN
                : LXR_FM1_PANEL_EVENT_CLEAR_AUTO_TRACK;
            controller->save_rec_fired = 1u;
        }
        controller->save_hold_fired = 1u;
    } else {
        controller->save_rec_fired = 0u;
        if (!save_down)
            controller->save_hold_fired = 0u;
        else if (!controller->save_hold_fired &&
                 input->save_held_ms >= LXR_FM1_PANEL_SAVE_HOLD_MS) {
            output->events |= output->scope == LXR_FM1_PANEL_SCOPE_PATTERN
                ? LXR_FM1_PANEL_EVENT_CLEAR_PATTERN
                : LXR_FM1_PANEL_EVENT_CLEAR_TRACK;
            controller->save_hold_fired = 1u;
        }
    }
}
