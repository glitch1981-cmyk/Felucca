/* SPDX-License-Identifier: GPL-3.0-only
 * Newlib math declarations for the LXR FM-1 port.
 *
 * LXR's ResonantFilter uses M_PI only in float expressions. AC79 newlib
 * exposes M_PI as a double constant; the FM-1 r3 FPU is single precision.
 * Keep the system math declarations, then make this one DSP constant float
 * so the target does not pull software-double arithmetic into the audio path.
 */
#ifndef LXR_FM1_MATH_H
#define LXR_FM1_MATH_H

#include_next <math.h>

#ifdef M_PI
#undef M_PI
#endif
#define M_PI 3.14159265358979323846f

#endif
