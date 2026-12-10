#include <assert.h>
#include <stdint.h>
#include "../include/lxr_fm1_sequencer_types.h"

int main(void)
{
    lxr_fm1_step_t s = {0};
    lxr_fm1_pattern_set_t *patterns = 0;
    lxr_fm1_temp_pattern_t *temporary = 0;

    assert(sizeof(s) == 7u);
    assert(sizeof(*patterns) == 50528u);
    assert(sizeof(*temporary) == 6316u);
    assert(LXR_SEQ_NUM_TRACKS == 7u);
    assert(LXR_SEQ_NUM_PATTERNS == 8u);
    assert(LXR_SEQ_NUM_STEPS == 128u);
    assert(LXR_SEQ_MAIN_STEPS * LXR_SEQ_SUBSTEPS == LXR_SEQ_NUM_STEPS);

    {\n        lxr_fm1_length_rotate_t lr = {0};\n        assert(sizeof(lr) == 4u);\n        lr.fields.length = 3u;\n        lr.fields.rotate = 5u;\n        assert(lr.fields.length == 3u);\n        assert(lr.fields.rotate == 5u);\n    }\n\n    s.volume = 37u;
    assert(!lxr_fm1_step_is_active(&s));
    assert(lxr_fm1_step_volume(&s) == 37u);
    lxr_fm1_step_set_active(&s, 1u);
    assert(lxr_fm1_step_is_active(&s));
    assert(lxr_fm1_step_volume(&s) == 37u);
    lxr_fm1_step_set_active(&s, 0u);
    assert(!lxr_fm1_step_is_active(&s));
    assert(lxr_fm1_step_volume(&s) == 37u);
    return 0;
}
