/* SPDX-License-Identifier: GPL-3.0-only
 * Narrow ARM DSP compatibility primitives used by the original LXR sources.
 * Implements packed signed-halfword saturating arithmetic for BufferTools.
 */
#ifndef LXR_FM1_ARM_COMPAT_H
#define LXR_FM1_ARM_COMPAT_H
#include <stdint.h>

/* CMSIS __CLZ semantics: the ARM CLZ instruction returns 32 for zero. */
static inline uint8_t __CLZ(uint32_t value)
{
    uint8_t count = 0;
    if (value == 0u) return 32u;
    while ((value & 0x80000000u) == 0u) {
        value <<= 1;
        ++count;
    }
    return count;
}

static inline int32_t lxr_fm1_signed_lane(uint32_t value)
{
    value &= 0xffffu;
    return (value & 0x8000u) ? (int32_t)value - 0x10000 : (int32_t)value;
}

static inline uint32_t lxr_fm1_sat16_bits(int32_t value)
{
    if (value > 32767) value = 32767;
    if (value < -32768) value = -32768;
    return (uint32_t)value & 0xffffu;
}

static inline int32_t __QADD16(int32_t lhs, int32_t rhs)
{
    const uint32_t a = (uint32_t)lhs, b = (uint32_t)rhs;
    const uint32_t lo = lxr_fm1_sat16_bits(lxr_fm1_signed_lane(a) + lxr_fm1_signed_lane(b));
    const uint32_t hi = lxr_fm1_sat16_bits(lxr_fm1_signed_lane(a >> 16) + lxr_fm1_signed_lane(b >> 16));
    return (int32_t)((hi << 16) | lo);
}

static inline int32_t __QSUB16(int32_t lhs, int32_t rhs)
{
    const uint32_t a = (uint32_t)lhs, b = (uint32_t)rhs;
    const uint32_t lo = lxr_fm1_sat16_bits(lxr_fm1_signed_lane(a) - lxr_fm1_signed_lane(b));
    const uint32_t hi = lxr_fm1_sat16_bits(lxr_fm1_signed_lane(a >> 16) - lxr_fm1_signed_lane(b >> 16));
    return (int32_t)((hi << 16) | lo);
}

/* CMSIS __SSAT semantics: saturate a signed value to the requested width. */
static inline int32_t lxr_fm1_ssat(int32_t value, uint32_t sat)
{
    int64_t max_value, min_value;
    if (sat == 0u || sat > 32u)
        return value;
    max_value = ((int64_t)1 << (sat - 1u)) - 1;
    min_value = -((int64_t)1 << (sat - 1u));
    if ((int64_t)value > max_value)
        return (int32_t)max_value;
    if ((int64_t)value < min_value)
        return (int32_t)min_value;
    return value;
}

#define __SSAT(value, sat) lxr_fm1_ssat((int32_t)(value), (uint32_t)(sat))

#endif
