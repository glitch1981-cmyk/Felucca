#include <assert.h>
#include <string.h>
#include "lxr_fm1_ui_mod_targets.h"

int main(void)
{
    static const uint8_t starts[6] = {2u, 36u, 70u, 104u, 137u, 171u};
    static const uint8_t ends[6] = {35u, 69u, 103u, 136u, 170u, 204u};
    uint8_t voice, index, gap;

    assert(lxr_fm1_ui_mod_target_count() == 205u);
    assert(lxr_fm1_ui_mod_target(0u)->parameter == PAR_NONE);
    assert(strcmp(lxr_fm1_ui_mod_target(0u)->label_key, "TEXT_EMPTY") == 0);
    assert(lxr_fm1_ui_mod_target(1u)->parameter == PAR_VOICE_DECIMATION_ALL);
    assert(lxr_fm1_ui_mod_target(2u)->parameter == PAR_COARSE1);
    assert(lxr_fm1_ui_mod_target(3u)->parameter == PAR_FINE1);
    assert(lxr_fm1_ui_mod_target(204u)->parameter == PAR_MIDI_NOTE6);
    assert(lxr_fm1_ui_mod_target(205u) == 0);
    assert(lxr_fm1_ui_mod_target_parameter(205u) == PAR_NONE);
    assert(lxr_fm1_ui_mod_target_voice(0u) == 0u);
    assert(lxr_fm1_ui_mod_target_voice(1u) == 0u);
    assert(lxr_fm1_ui_mod_target_voice(205u) == 0u);

    for (index = 0; index < LXR_FM1_UI_MOD_TARGET_COUNT; index++) {
        const lxr_fm1_ui_mod_target_t *target = lxr_fm1_ui_mod_target(index);
        assert(target != 0);
        assert(target->label_key != 0);
        assert(target->parameter < END_OF_SOUND_PARAMETERS);
        assert(lxr_fm1_ui_mod_target_index_for_parameter(target->parameter) == index);
    }
    assert(lxr_fm1_ui_mod_target_index_for_parameter(0xffffu) ==
           LXR_FM1_UI_MOD_TARGET_INVALID);

    for (voice = 0; voice < 6u; voice++) {
        assert(lxr_fm1_ui_mod_target_voice(starts[voice]) == (uint8_t)(voice + 1u));
        assert(lxr_fm1_ui_mod_target_voice(ends[voice]) == (uint8_t)(voice + 1u));
        for (index = starts[voice]; index <= ends[voice]; index++) {
            gap = lxr_fm1_ui_mod_target_gap_index(index);
            assert(gap != LXR_FM1_UI_MOD_TARGET_INVALID);
            assert(lxr_fm1_ui_mod_target_index_from_gap(voice, gap) == index);
        }
    }

    assert(lxr_fm1_ui_mod_target_gap_index(0u) == LXR_FM1_UI_MOD_TARGET_INVALID);
    assert(lxr_fm1_ui_mod_target_gap_index(1u) == LXR_FM1_UI_MOD_TARGET_INVALID);
    assert(lxr_fm1_ui_mod_target_index_from_gap(0u, LXR_FM1_UI_MOD_TARGET_INVALID) == 0u);
    assert(lxr_fm1_ui_mod_target_index_from_gap(6u, 0u) == 0u);
    assert(lxr_fm1_ui_mod_target_index_from_gap(0u, LXR_FM1_UI_MOD_TARGET_GAP_COUNT) == 0u);

    assert(lxr_fm1_ui_mod_target_clamp_index(0u, 1u, -1) == 0u);
    assert(lxr_fm1_ui_mod_target_clamp_index(0u, 1u, 1) == 2u);
    assert(lxr_fm1_ui_mod_target_clamp_index(0u, 20u, 1) == 20u);
    assert(lxr_fm1_ui_mod_target_clamp_index(0u, 36u, 1) == 35u);
    assert(lxr_fm1_ui_mod_target_clamp_index(5u, 170u, -1) == 0u);
    assert(lxr_fm1_ui_mod_target_clamp_index(5u, 170u, 1) == 171u);
    assert(lxr_fm1_ui_mod_target_clamp_index(6u, 100u, 1) == 0u);

    return 0;
}
