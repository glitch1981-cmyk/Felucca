/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include "random.h"
#include "lxr_test_rng.h"

int main(void)
{
    uint32_t first[4];
    lxr_test_rng_seed(0x12345678u);
    for (unsigned i = 0; i < 4; ++i) first[i] = GetRngValue();
    assert(first[0] != first[1]);
    assert(first[1] != first[2]);
    assert(first[2] != first[3]);

    lxr_test_rng_seed(0x12345678u);
    for (unsigned i = 0; i < 4; ++i) assert(GetRngValue() == first[i]);

    lxr_test_rng_seed(0u);
    assert(GetRngValue() != 0u);
    initRng();
    assert(GetRngValue() != 0u);
    return 0;
}
