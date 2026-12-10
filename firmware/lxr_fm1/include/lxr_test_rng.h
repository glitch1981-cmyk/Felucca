/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef LXR_TEST_RNG_H
#define LXR_TEST_RNG_H
#include <stdint.h>
void lxr_test_rng_seed(uint32_t seed);
uint32_t lxr_test_rng_next(void);
#endif
