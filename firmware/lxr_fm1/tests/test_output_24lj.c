/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include "lxr_fm1_output.h"

int main(void)
{
    /* A single LXR int16 sample is expanded into the upper 16 bits. */
    assert(lxr_fm1_s24lj_sum(-32768, 0) == INT32_MIN);
    assert(lxr_fm1_s24lj_sum(32767, 0) == 32767 * 65536);

    /* The two stereo buses are summed wide, then clipped to signed 24-bit. */
    assert(lxr_fm1_s24lj_sum(20000, 20000) == LXR_FM1_S24LJ_MAX);
    assert(lxr_fm1_s24lj_sum(-20000, -20000) == LXR_FM1_S24LJ_MIN);
    assert(lxr_fm1_s24lj_sum(12000, -12000) == 0);
    assert(lxr_fm1_s24lj_sum(32767, 1) == LXR_FM1_S24LJ_MAX);
    assert(lxr_fm1_s24lj_sum(-32768, -1) == LXR_FM1_S24LJ_MIN);

    /* The low eight bits are zero and L/R channels remain independent. */
    {
        const int16_t a[6] = {100, -100, 200, -200, 32767, -32768};
        const int16_t b[6] = {10, -10, -50, 50, 1, -1};
        int32_t out[6] = {0};
        const int32_t expected[6] = {
            110 * 65536, -110 * 65536,
            150 * 65536, -150 * 65536,
            LXR_FM1_S24LJ_MAX, LXR_FM1_S24LJ_MIN
        };
        lxr_fm1_mix_stereo_s24lj(out, a, b, 3);
        for (unsigned i = 0; i < 6; ++i) {
            assert(out[i] == expected[i]);
            assert((out[i] & 0xFF) == 0);
        }
    }
    return 0;
}
