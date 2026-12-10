/* SPDX-License-Identifier: GPL-3.0-only
 * Keep the original LXR random API while delegating hardware access to a
 * platform provider. This file contains no MCU register assumptions.
 */
#include "random.h"
#include "lxr_fm1_rng.h"

void initRng(void)
{
    lxr_fm1_rng_init();
}

__inline uint32_t GetRngValue(void)
{
    return lxr_fm1_rng32();
}
