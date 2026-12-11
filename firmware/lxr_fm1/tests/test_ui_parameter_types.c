/* Copyright 2013 Julian Schmidt. Assertions cover LXR parameter type/range semantics.
 * See LICENSES/LXR.txt for the applicable upstream terms. */
#include <assert.h>
#include <stdint.h>
#include "lxr_fm1_ui_parameter_types.h"
#include "lxr_fm1_ui_mod_targets.h"

static uint8_t adjust(uint16_t parameter, uint8_t current, int8_t delta,
                      uint8_t voice)
{
    uint8_t next = 0u;
    assert(lxr_fm1_ui_parameter_adjust(parameter, current, delta, voice, &next));
    return next;
}

int main(void)
{
    uint8_t next;

    assert(lxr_fm1_ui_parameter_dtype(PAR_COARSE1) == LXR_FM1_UI_DTYPE_0B127);
    assert(lxr_fm1_ui_parameter_dtype(PAR_MORPH) == LXR_FM1_UI_DTYPE_0B255);
    assert(lxr_fm1_ui_parameter_dtype(PAR_WAVE_LFO1) ==
           (LXR_FM1_UI_DTYPE_MENU | (6u << 4)));
    assert(lxr_fm1_ui_parameter_dtype(PAR_VEL_DEST_1) ==
           LXR_FM1_UI_DTYPE_TARGET_SELECTION_VELO);
    assert(lxr_fm1_ui_parameter_dtype(PAR_VOICE_LFO1) ==
           LXR_FM1_UI_DTYPE_VOICE_LFO);
    assert(lxr_fm1_ui_parameter_dtype(PAR_TARGET_LFO1) ==
           LXR_FM1_UI_DTYPE_TARGET_SELECTION_LFO);
    assert(lxr_fm1_ui_parameter_dtype(PAR_MIDI_CHAN_1) ==
           LXR_FM1_UI_DTYPE_1B16);
    assert(lxr_fm1_ui_parameter_dtype(PAR_PATTERN_NEXT) ==
           (LXR_FM1_UI_DTYPE_MENU | (8u << 4)));
    assert(lxr_fm1_ui_parameter_dtype(PAR_TRIG_GATE_MODE) ==
           LXR_FM1_UI_DTYPE_ON_OFF);
    assert(lxr_fm1_ui_parameter_dtype(LXR_FM1_UI_PARAMETER_COUNT) == 0xffu);

    /* Preserve the original menu.c uint8 increment and clamp behavior. */
    assert(adjust(PAR_COARSE1, 126u, 5, 0u) == 127u);
    assert(adjust(PAR_COARSE1, 0u, -1, 0u) == 127u);
    assert(adjust(PAR_MORPH, 254u, 3, 0u) == 1u);
    assert(adjust(PAR_MIDI_CHAN_1, 1u, -1, 0u) == 1u);
    assert(adjust(PAR_MIDI_CHAN_1, 16u, 1, 0u) == 16u);
    assert(adjust(PAR_WAVE_LFO1, 7u, 1, 0u) == 7u);
    assert(adjust(PAR_WAVE_LFO1, 0u, -1, 0u) == 7u);
    assert(adjust(PAR_TRIG_GATE_MODE, 0u, -1, 0u) == 1u);
    assert(adjust(PAR_VOICE_LFO1, 1u, -1, 0u) == 1u);
    assert(adjust(PAR_VOICE_LFO1, 6u, 1, 0u) == 6u);
    assert(adjust(PAR_VEL_DEST_1, 2u, -1, 0u) == 0u);
    assert(adjust(PAR_VEL_DEST_1, 0u, 1, 0u) == 2u);
    assert(adjust(PAR_TARGET_LFO1, 200u, 1, 1u) == 69u);
    assert(adjust(PAR_P1_DEST, 203u, 1, 0u) == 204u);
    assert(adjust(PAR_AUTOM_TRACK, 0u, 1, 0u) == 1u);
    assert(adjust(PAR_EUKLID_ROTATION, 15u, 1, 0u) == 15u);
    assert(adjust(PAR_MIDI_NOTE1, 127u, 1, 0u) == 128u);

    assert(!lxr_fm1_ui_parameter_adjust(PAR_TARGET_LFO1, 20u, 1, 6u, &next));
    assert(!lxr_fm1_ui_parameter_adjust(PAR_COARSE1, 20u, 1, 0u, 0));
    return 0;
}
