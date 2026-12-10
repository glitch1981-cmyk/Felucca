/* SPDX-License-Identifier: GPL-3.0-only
 * Minimal type/header bridge for source files whose DSP declarations include
 * the STM32 device header. Hardware register access is NOT emulated here.
 * Any translation unit that actually uses STM32 peripherals must be adapted
 * at its platform boundary before it is admitted to the FM-1 build.
 */
#ifndef LXR_FM1_STM32F4XX_COMPAT_H
#define LXR_FM1_STM32F4XX_COMPAT_H

#include <stdint.h>
#include "lxr_arm_compat.h"

#ifndef __IO
#define __IO volatile
#endif

#endif
