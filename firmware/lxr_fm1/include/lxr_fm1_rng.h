/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef LXR_FM1_RNG_H
#define LXR_FM1_RNG_H
#include <stdint.h>
/* Platform provider contract. Production implementation remains target-specific. */
void lxr_fm1_rng_init(void);
uint32_t lxr_fm1_rng32(void);
#endif
