/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include "lxr_fm1_output.h"

int main(void)
{
    /* -32768 maps exactly to Q23 minimum; +32767 retains its 16-bit scale. */
    assert(lxr_fm1_q23_sum(-32768, 0) == LXR_FM1_Q23_MIN);
    assert(lxr_fm1_q23_sum(32767, 0) == 32767 * 256);

    /* Two buses are summed with a wide intermediate and saturated only at Q23. */
    assert(lxr_fm1_q23_sum(20000, 20000) == LXR_FM1_Q23_MAX);
    assert(lxr_fm1_q23_sum(-20000, -20000) == LXR_FM1_Q23_MIN);
    assert(lxr_fm1_q23_sum(12000, -12000) == 0);

    /* Interleaved left/right channels stay independent across both buses. */
    {
        const int16_t a[6] = {100, -100, 200, -200, 32767, -32768};
        const int16_t b[6] = {10, -10, -50, 50, 1, -1};
        int32_t out[6] = {0};
        const int32_t expected[6] = {
            110 * 256, -110 * 256,
            150 * 256, -150 * 256,
            LXR_FM1_Q23_MAX, LXR_FM1_Q23_MIN
        };
        lxr_fm1_mix_stereo_q23(out, a, b, 3);
        for (unsigned i = 0; i < 6; ++i)
            assert(out[i] == expected[i]);
    }

    return 0;
}
