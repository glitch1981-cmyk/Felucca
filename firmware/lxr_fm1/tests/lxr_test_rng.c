/* SPDX-License-Identifier: GPL-3.0-only
 * Deterministic host-only provider for repeatable DSP tests.
 * Never link this file into production FM-1 firmware.
 */
#include "random.h"
#include "lxr_test_rng.h"

#define LXR_TEST_RNG_DEFAULT_SEED 0x6d2b79f5u
static uint32_t rng_state;

void lxr_test_rng_seed(uint32_t seed)
{
    rng_state = seed ? seed : LXR_TEST_RNG_DEFAULT_SEED;
}

uint32_t lxr_test_rng_next(void)
{
    if (rng_state == 0u) rng_state = LXR_TEST_RNG_DEFAULT_SEED;
    uint32_t x = rng_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rng_state = x;
    return x;
}

void initRng(void)
{
    if (rng_state == 0u) lxr_test_rng_seed(LXR_TEST_RNG_DEFAULT_SEED);
}

__inline uint32_t GetRngValue(void)
{
    return lxr_test_rng_next();
}
