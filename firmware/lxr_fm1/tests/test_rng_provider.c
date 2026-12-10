/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include "random.h"

static uint32_t timer_sample;

uint32_t lxr_fm1_rng_test_ticks(void)
{
    return timer_sample;
}

int main(void)
{
    uint32_t first[4];
    timer_sample = 0x12345678u;
    initRng();
    for (unsigned i = 0; i < 4; ++i) first[i] = GetRngValue();
    assert(first[0] != first[1]);
    assert(first[1] != first[2]);
    assert(first[2] != first[3]);

    timer_sample = 0x12345678u;
    initRng();
    for (unsigned i = 0; i < 4; ++i) assert(GetRngValue() == first[i]);

    timer_sample = 0x87654321u;
    initRng();
    assert(GetRngValue() != first[0]);

    timer_sample = 0u;
    initRng();
    assert(GetRngValue() != 0u);
    return 0;
}
