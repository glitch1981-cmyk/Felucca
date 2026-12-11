#include <assert.h>
#include <stdint.h>
#include "lxr_fm1_panel_controller.h"

static lxr_fm1_panel_input_t input_default(void)
{
    lxr_fm1_panel_input_t input = {0};
    input.scope = LXR_FM1_PANEL_SCOPE_TRACK;
    input.selected_track = 2u;
    input.section = LXR_FM1_PANEL_SECTION_HOME;
    return input;
}

int main(void)
{
    lxr_fm1_panel_controller_t controller;
    lxr_fm1_panel_input_t input;
    lxr_fm1_panel_output_t output;

    lxr_fm1_panel_controller_init(&controller);

    /* SELECT/PRESETS/ALGORITHM remain separate, contextual controls. */
    input = input_default();
    input.section = LXR_FM1_PANEL_SECTION_SEQ;
    input.select_delta = -3;
    input.presets_delta = 2;
    input.algorithm_delta = 1;
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    assert(output.select_delta == -3);
    assert(output.select_target == LXR_FM1_PANEL_SELECT_SEQ_CURSOR);
    assert(output.presets_delta == 2);
    assert(output.track_delta == 1 && output.track == 3u);

    input = input_default();
    input.section = LXR_FM1_PANEL_SECTION_LFO;
    input.select_delta = 1;
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    assert(output.select_target == LXR_FM1_PANEL_SELECT_VOICE_PAGE);

    input.section = LXR_FM1_PANEL_SECTION_GLOBAL;
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    assert(output.select_target == LXR_FM1_PANEL_SELECT_SECTION_ITEM);

    /* SEL is a dedicated button edge, not an encoder press. */
    input = input_default();
    input.button_edges = LXR_FM1_PANEL_BUTTON_BIT(LXR_FM1_PANEL_BUTTON_SEL);
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    assert(output.events == LXR_FM1_PANEL_EVENT_CONFIRM);

    /* SAVE short press does nothing; long hold clears only selected track. */
    input = input_default();
    input.buttons_down = LXR_FM1_PANEL_BUTTON_BIT(LXR_FM1_PANEL_BUTTON_SAVE);
    input.save_held_ms = 699u;
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    assert(output.events == LXR_FM1_PANEL_EVENT_NONE);
    input.save_held_ms = LXR_FM1_PANEL_SAVE_HOLD_MS;
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    assert(output.events == LXR_FM1_PANEL_EVENT_CLEAR_TRACK);
    assert(output.track == 2u);
    input.save_held_ms++;
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    assert(output.events == LXR_FM1_PANEL_EVENT_NONE);

    /* Releasing SAVE rearms it. Pattern clear carries pattern scope only. */
    input = input_default();
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    input.scope = LXR_FM1_PANEL_SCOPE_PATTERN;
    input.buttons_down = LXR_FM1_PANEL_BUTTON_BIT(LXR_FM1_PANEL_BUTTON_SAVE);
    input.save_held_ms = LXR_FM1_PANEL_SAVE_HOLD_MS;
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    assert(output.events == LXR_FM1_PANEL_EVENT_CLEAR_PATTERN);
    assert(output.scope == LXR_FM1_PANEL_SCOPE_PATTERN);

    /* SAVE+REC clears automation once per chord, not notes or sound parameters. */
    input = input_default();
    input.scope = LXR_FM1_PANEL_SCOPE_TRACK;
    input.buttons_down = LXR_FM1_PANEL_BUTTON_BIT(LXR_FM1_PANEL_BUTTON_SAVE) |
                         LXR_FM1_PANEL_BUTTON_BIT(LXR_FM1_PANEL_BUTTON_REC);
    input.save_held_ms = 1u;
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    assert(output.events == LXR_FM1_PANEL_EVENT_CLEAR_AUTO_TRACK);
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    assert(output.events == LXR_FM1_PANEL_EVENT_NONE);

    input.buttons_down = 0u;
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    input.scope = LXR_FM1_PANEL_SCOPE_PATTERN;
    input.buttons_down = LXR_FM1_PANEL_BUTTON_BIT(LXR_FM1_PANEL_BUTTON_SAVE) |
                         LXR_FM1_PANEL_BUTTON_BIT(LXR_FM1_PANEL_BUTTON_REC);
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    assert(output.events == LXR_FM1_PANEL_EVENT_CLEAR_AUTO_PATTERN);

    /* Track selection is clamped to the original seven LXR tracks. */
    input = input_default();
    input.selected_track = 6u;
    input.algorithm_delta = 20;
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    assert(output.track == 6u && output.track_delta == 0);
    input.selected_track = 0u;
    input.algorithm_delta = -20;
    lxr_fm1_panel_controller_update(&controller, &input, &output);
    assert(output.track == 0u && output.track_delta == 0);

    return 0;
}
