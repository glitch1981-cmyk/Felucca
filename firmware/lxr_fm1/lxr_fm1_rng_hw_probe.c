/* SPDX-License-Identifier: GPL-3.0-only
 * Experimental FM-1 RNG probe provider.
 *
 * Mirrors the two reads used by felucca-bsp/chip/fm1_ble.h: fm1_ble_rng32()
 * (HW §1, 0x13B00/0x13B04). The BSP explicitly says this BLE/baseband path
 * has not been run on a real FM-1. This file is therefore only linked when
 * FELUCCA_LXR_RNG_HW_PROBE=1 is explicitly requested for a diagnostic image.
 * It is not the production RNG provider.
 */
#include <stdint.h>
#include "lxr_fm1_rng.h"

#define FM1_RNG_LO (*(volatile uint32_t *)0x13B00u)
#define FM1_RNG_HI (*(volatile uint32_t *)0x13B04u)

void lxr_fm1_rng_init(void)
{
    /* No BLE/radio bring-up is attempted. Discard one read to prime the path. */
    (void)(FM1_RNG_LO ^ (FM1_RNG_HI * 0x9E3779B9u));
}

uint32_t lxr_fm1_rng32(void)
{
    return FM1_RNG_LO ^ (FM1_RNG_HI * 0x9E3779B9u);
}
