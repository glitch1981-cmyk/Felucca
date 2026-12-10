/* SPDX-License-Identifier: GPL-3.0-only
 * FM-1 output adapter for the pinned LXR stereo mixer buses.
 *
 * The pinned FM-1 BSP defines ALNK0 samples as signed 24-bit
 * left-justified in int32_t words (valid sample bits 31..8).
 * Keep LXR's two int16 stereo buses separate until this final boundary.
 */
#ifndef LXR_FM1_OUTPUT_H
#define LXR_FM1_OUTPUT_H

#include <stdint.h>

#define LXR_FM1_S24LJ_MAX ((int32_t)0x7FFFFF00)
#define LXR_FM1_S24LJ_MIN INT32_MIN

/* Sum corresponding LXR bus samples in a wide intermediate, scale the
 * signed 16-bit domain into 24-bit left-justified PCM, then saturate at
 * the FM-1 output boundary. The resulting low eight bits are always zero.
 *
 * dst: interleaved stereo int32_t, 2 * frames samples
 * bus_a/b: interleaved stereo int16_t, 2 * frames samples each
 */
static inline int32_t lxr_fm1_s24lj_sum(int16_t a, int16_t b)
{
    int64_t sum = ((int64_t)a + (int64_t)b) * 65536;
    if (sum > (int64_t)LXR_FM1_S24LJ_MAX)
        sum = (int64_t)LXR_FM1_S24LJ_MAX;
    else if (sum < (int64_t)LXR_FM1_S24LJ_MIN)
        sum = (int64_t)LXR_FM1_S24LJ_MIN;
    return (int32_t)sum;
}

static inline void lxr_fm1_mix_stereo_s24lj(int32_t *dst,
                                             const int16_t *bus_a,
                                             const int16_t *bus_b,
                                             uint32_t frames)
{
    uint32_t i;
    for (i = 0; i < frames * 2u; ++i)
        dst[i] = lxr_fm1_s24lj_sum(bus_a[i], bus_b[i]);
}

#endif /* LXR_FM1_OUTPUT_H */
