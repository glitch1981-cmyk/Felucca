/* SPDX-License-Identifier: GPL-3.0-only
 * Non-cryptographic audio PRNG for the FM-1 LXR port.
 *
 * TIMER4 is a measured free-running time base, not an entropy peripheral.
 * Its value is used only as a per-boot seed; no BLE/radio registers are read.
 */
#include <stdint.h>
#include "lxr_fm1_rng.h"

#ifdef LXR_FM1_RNG_HOST_TEST
extern uint32_t lxr_fm1_rng_test_ticks(void);
#define LXR_FM1_RNG_TICKS() lxr_fm1_rng_test_ticks()
#else
#include "fm1_time.h"
#define LXR_FM1_RNG_TICKS() fm1_ticks()
#endif

#define LXR_RNG_FALLBACK_SEED 0x6D2B79F5u

static uint32_t rng_state;

static uint32_t lxr_rng_scramble(uint32_t x)
{
    x ^= x >> 16;
    x *= 0x7FEB352Du;
    x ^= x >> 15;
    x *= 0x846CA68Bu;
    x ^= x >> 16;
    return x;
}

void lxr_fm1_rng_init(void)
{
    uint32_t seed = lxr_rng_scramble(LXR_FM1_RNG_TICKS() ^ 0x9E3779B9u);
    rng_state = seed ? seed : LXR_RNG_FALLBACK_SEED;
}

uint32_t lxr_fm1_rng32(void)
{
    uint32_t x = rng_state;
    if (x == 0u)
        x = LXR_RNG_FALLBACK_SEED;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rng_state = x;
    return x;
}
