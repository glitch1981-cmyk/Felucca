#include "lxr_fm1_panel_actions.h"

uint8_t lxr_fm1_panel_apply_clear(const lxr_fm1_panel_output_t *output,
                                  lxr_fm1_pattern_set_t *patterns,
                                  uint8_t pattern)
{
    if (output == 0 || patterns == 0 || pattern >= LXR_SEQ_NUM_PATTERNS)
        return 0u;

    if ((output->events & LXR_FM1_PANEL_EVENT_CLEAR_TRACK) != 0u) {
        if (output->scope != LXR_FM1_PANEL_SCOPE_TRACK ||
            output->track >= LXR_SEQ_NUM_TRACKS)
            return 0u;
        return lxr_fm1_seq_clear_track(patterns, pattern, output->track);
    }
    if ((output->events & LXR_FM1_PANEL_EVENT_CLEAR_PATTERN) != 0u) {
        if (output->scope != LXR_FM1_PANEL_SCOPE_PATTERN)
            return 0u;
        return lxr_fm1_seq_clear_pattern(patterns, pattern);
    }
    if ((output->events & LXR_FM1_PANEL_EVENT_CLEAR_AUTO_TRACK) != 0u) {
        if (output->scope != LXR_FM1_PANEL_SCOPE_TRACK ||
            output->track >= LXR_SEQ_NUM_TRACKS)
            return 0u;
        return lxr_fm1_seq_clear_track_automation(patterns, pattern, output->track);
    }
    if ((output->events & LXR_FM1_PANEL_EVENT_CLEAR_AUTO_PATTERN) != 0u) {
        if (output->scope != LXR_FM1_PANEL_SCOPE_PATTERN)
            return 0u;
        return lxr_fm1_seq_clear_pattern_automation(patterns, pattern);
    }
    return 0u;
}
