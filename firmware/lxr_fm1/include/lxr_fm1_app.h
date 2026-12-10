/* SPDX-License-Identifier: GPL-3.0-only
 * Application bridge for the original LXR DSP inside Felucca's existing
 * FM-1 audio DMA/ISR path. This does not create a second audio host.
 */
#ifndef LXR_FM1_APP_H
#define LXR_FM1_APP_H

#include <stdint.h>
#include "lxr_fm1_dsp.h"

/* Render an arbitrary positive multiple of the original 16-frame LXR block
 * into the application's int32 Q15 working buffer. The application's
 * existing audio.c owns final effects, USB tap, click and 24-bit DMA scaling.
 */
int lxr_fm1_render_q15(int32_t *dst, uint32_t frames);

#endif
