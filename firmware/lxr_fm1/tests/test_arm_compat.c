/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include "lxr_arm_compat.h"

static uint32_t pack16(uint16_t hi, uint16_t lo)
{
    return ((uint32_t)hi << 16) | lo;
}

int main(void)
{
    /* CMSIS CLZ returns 32 for zero and counts leading zero bits exactly. */
    assert(__CLZ(0u) == 32u);
    assert(__CLZ(1u) == 31u);
    assert(__CLZ(0x00010000u) == 15u);
    assert(__CLZ(0x7fffffffu) == 1u);
    assert(__CLZ(0x80000000u) == 0u);

    /* Independent positive and negative saturation in both packed lanes. */
    assert((uint32_t)__QADD16((int32_t)pack16(0x7fff, 0x7fff), 0x00010001) ==
           pack16(0x7fff, 0x7fff));
    assert((uint32_t)__QADD16((int32_t)pack16(0x8000, 0x8000), (int32_t)pack16(0xffff, 0xffff)) ==
           pack16(0x8000, 0x8000));

    /* Mixed lanes: high saturates positive, low saturates negative. */
    assert((uint32_t)__QADD16((int32_t)pack16(0x7fff, 0x8000),
                              (int32_t)pack16(0x0001, 0xffff)) ==
           pack16(0x7fff, 0x8000));

    /* Subtraction saturates in both directions and does not cross lanes. */
    assert((uint32_t)__QSUB16((int32_t)pack16(0x8000, 0x7fff),
                              (int32_t)pack16(0x0001, 0xffff)) ==
           pack16(0x8000, 0x7fff));
    assert((uint32_t)__QSUB16((int32_t)pack16(0x7fff, 0x8000),
                              (int32_t)pack16(0xffff, 0x0001)) ==
           pack16(0x7fff, 0x8000));

    /* CMSIS __SSAT clamps signed values to the requested bit width. */
    assert(__SSAT(40000, 16) == 32767);
    assert(__SSAT(-40000, 16) == -32768);
    assert(__SSAT(255, 8) == 127);
    assert(__SSAT(-129, 8) == -128);
    assert(__SSAT(123, 32) == 123);

    /* The original BufferTools passes scalar int16_t samples, promoted to int32_t. */
    assert((uint16_t)__QADD16(32767, 1) == 0x7fff);
    assert((uint16_t)__QADD16(-32768, -1) == 0x8000);
    assert((uint16_t)__QSUB16(-32768, 1) == 0x8000);
    assert((uint16_t)__QSUB16(32767, -1) == 0x7fff);

    return 0;
}
