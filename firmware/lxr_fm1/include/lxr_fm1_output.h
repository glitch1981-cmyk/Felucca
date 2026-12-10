/* SPDX-License-Identifier: GPL-3.0-only
 * FM-1 output adapter for the pinned LXR stereo mixer buses.
 *
 * LXR produces two interleaved stereo int16 buses. FM-1 ALNK0 accepts
 * signed Q23 in the low 24 bits of each sign-extended int32 sample.
 * Preserve the two LXR buses and combine them only at the final output.
 */
#ifndef LXR_FM1_OUTPUT_H
#define LXR_FM1_OUTPUT_H

#include <stdint.h>

#define LXR_FM1_Q23_MAX  8388607
#define LXR_FM1_Q23_MIN (-8388608)

/* Convert and sum two interleaved LXR stereo buses into FM-1 Q23.
 * Each int16 sample maps to Q23 by multiplying by 256 (8 fractional
 * bits are added). The 64-bit intermediate prevents overflow when the
 * two buses are combined; only the final Q23 output is saturated.
 *
 * dst: interleaved stereo int32 Q23 output, 2 * frames samples
 * bus_a/b: interleaved stereo int16 LXR buses, 2 * frames samples each
 */
static inline int32_t lxr_fm1_q23_sum(int16_t a, int16_t b)
{
    int64_t sum = ((int64_t)a + (int64_t)b) * 256;
    if (sum > LXR_FM1_Q23_MAX)
        sum = LXR_FM1_Q23_MAX;
    else if (sum < LXR_FM1_Q23_MIN)
        sum = LXR_FM1_Q23_MIN;
    return (int32_t)sum;
}

static inline void lxr_fm1_mix_stereo_q23(int32_t *dst,
                                          const int16_t *bus_a,
                                          const int16_t *bus_b,
                                          uint32_t frames)
{
    uint32_t i;
    for (i = 0; i < frames * 2u; ++i)
        dst[i] = lxr_fm1_q23_sum(bus_a[i], bus_b[i]);
}

#endif /* LXR_FM1_OUTPUT_H */
