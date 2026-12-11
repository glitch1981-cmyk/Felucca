#include <assert.h>
#include <string.h>
#include "lxr_fm1_panel_actions.h"

static lxr_fm1_pattern_set_t patterns;

int main(void)
{
    lxr_fm1_panel_output_t output;
    uint8_t sound_parameter_sentinel = 93u;

    memset(&patterns, 0, sizeof(patterns));
    memset(&output, 0, sizeof(output));

    /* Track clear changes only the selected track's sequence store. */
    patterns.steps[2][3][17].note = 48u;
    patterns.steps[2][3][17].param1_number = 9u;
    patterns.steps[2][3][17].param1_value = 81u;
    patterns.steps[2][3][17].param2_number = 10u;
    patterns.steps[2][3][17].param2_value = 82u;
    patterns.steps[2][4][17].note = 51u;
    output.events = LXR_FM1_PANEL_EVENT_CLEAR_TRACK;
    output.scope = LXR_FM1_PANEL_SCOPE_TRACK;
    output.track = 3u;
    assert(lxr_fm1_panel_apply_clear(&output, &patterns, 2u));
    assert(patterns.steps[2][3][17].note == LXR_SEQ_DEFAULT_NOTE);
    assert(patterns.steps[2][3][17].param1_number == LXR_SEQ_NO_AUTOMATION);
    assert(patterns.steps[2][4][17].note == 51u);
    assert(sound_parameter_sentinel == 93u);

    /* Pattern clear affects sequence rows, not the PatternSetting or sound. */
    patterns.settings[6].change_bar = 5u;
    patterns.settings[6].next_pattern = 2u;
    patterns.steps[6][1][10].note = 42u;
    output.events = LXR_FM1_PANEL_EVENT_CLEAR_PATTERN;
    output.scope = LXR_FM1_PANEL_SCOPE_PATTERN;
    assert(lxr_fm1_panel_apply_clear(&output, &patterns, 6u));
    assert(patterns.steps[6][1][10].note == LXR_SEQ_DEFAULT_NOTE);
    assert(patterns.settings[6].change_bar == 5u);
    assert(patterns.settings[6].next_pattern == 2u);
    assert(sound_parameter_sentinel == 93u);

    /* Automation clear leaves notes, trigger state, volume and sound intact. */
    patterns.steps[1][4][77].param1_number = 13u;
    patterns.steps[1][4][77].param1_value = 88u;
    patterns.steps[1][4][77].param2_number = 14u;
    patterns.steps[1][4][77].param2_value = 89u;
    patterns.steps[1][4][77].note = 55u;
    patterns.steps[1][4][77].probability = 61u;
    patterns.steps[1][4][77].volume = 0xd5u;
    output.events = LXR_FM1_PANEL_EVENT_CLEAR_AUTO_TRACK;
    output.scope = LXR_FM1_PANEL_SCOPE_TRACK;
    output.track = 4u;
    assert(lxr_fm1_panel_apply_clear(&output, &patterns, 1u));
    assert(patterns.steps[1][4][77].param1_number == LXR_SEQ_NO_AUTOMATION);
    assert(patterns.steps[1][4][77].param2_number == LXR_SEQ_NO_AUTOMATION);
    assert(patterns.steps[1][4][77].note == 55u);
    assert(patterns.steps[1][4][77].probability == 61u);
    assert(patterns.steps[1][4][77].volume == 0xd5u);
    assert(sound_parameter_sentinel == 93u);

    output.events = LXR_FM1_PANEL_EVENT_CLEAR_AUTO_PATTERN;
    output.scope = LXR_FM1_PANEL_SCOPE_PATTERN;
    assert(lxr_fm1_panel_apply_clear(&output, &patterns, 1u));
    assert(sound_parameter_sentinel == 93u);

    output.events = LXR_FM1_PANEL_EVENT_CLEAR_TRACK;
    output.scope = LXR_FM1_PANEL_SCOPE_PATTERN;
    assert(!lxr_fm1_panel_apply_clear(&output, &patterns, 1u));
    assert(!lxr_fm1_panel_apply_clear(&output, &patterns, 8u));
    return 0;
}
