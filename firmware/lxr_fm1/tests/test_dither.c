/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include "dither.h"
#include "lxr_test_rng.h"

static void render(uint32_t seed, int16_t out[8])
{
    static const float input[8] = {0.0f, 0.01f, -0.01f, 0.5f, -0.5f, 0.999f, -0.999f, 0.25f};
    Dither d = {0};
    lxr_test_rng_seed(seed);
    for (unsigned i = 0; i < 8; ++i) out[i] = dither_process(&d, input[i]);
}

int main(void)
{
    int16_t a[8], b[8];
    render(0x12345678u, a);
    render(0x12345678u, b);
    for (unsigned i = 0; i < 8; ++i) {
        assert(a[i] == b[i]);
        assert(a[i] >= -32768 && a[i] <= 32767);
    }
    return 0;
}
