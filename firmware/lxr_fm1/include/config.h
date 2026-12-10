/* SPDX-License-Identifier: GPL-3.0-only
 * FM-1 compatibility configuration for the pinned LXR v1 DSP.
 *
 * This header is found before the upstream STM32 config.h. Keep it limited
 * to compile-time platform choices; do not alter DSP algorithms here.
 */
#ifndef LXR_FM1_CONFIG_H
#define LXR_FM1_CONFIG_H

#include <stdint.h>

#ifndef true
#define true 1
#endif
#ifndef false
#define false 0
#endif
#define UNUSED(x) ((void)(x))
#define NUM_VOICES 3

/* The original DSP uses M_PI only in float filter math. Override any
 * double-valued libc definition so pi32v2 can keep this path on its FPU. */
#ifdef M_PI
#undef M_PI
#endif
#define M_PI 3.14159265358979323846f

/* The original AudioCodecManager selects DMA_MODE_ACTIVE, making the
 * effective LXR DSP block 16 frames. Preserve that update cadence. */
#define OUTPUT_DMA_SIZE 16
#define DMA_MASK ((OUTPUT_DMA_SIZE * 2) - 1)

/* Until the FM-1 ALNK0 clock is verified on the pinned BSP and hardware,
 * retain the exact original LXR DSP reference rate. This is not a claim that
 * the physical FM-1 output runs at this rate. A measured host rate must be
 * handled explicitly at the audio boundary; do not substitute the unverified
 * 24 MHz / 544 estimate (44,117.647 Hz) here. */
#ifndef LXR_FM1_REAL_FS
#define LXR_FM1_REAL_FS 44002.7573529412f
#endif
#define REAL_FS ((float)LXR_FM1_REAL_FS)
#define REAL_FS2 (REAL_FS / 2.0f)

/* Original stock DSP feature switches. */
#define UNIT_GAIN_DRIVE 0
#define SET_PARAM_ARRAY_IN_PARSER 1
#define USE_FILTER_DRIVE 0
#define CALC_TONE_CONTROL 0
#define AMP_EG_SYNC 0
#define ENABLE_MIX_OSC 1
#define ENABLE_DRUM_SVF 1
#define EG_SPEED 1
#define PITCH_AMOUNT_FACTOR 32
#define USE_DAC2 1
#define USE_SD_CARD 0
#define INTERPOLATE_OSC 1
#define INTERPOLATE_FM_OSC 1
#define USE_BOOTLOADER 0

/* The original INCCM means "copy to STM32 CCM at startup". On FM-1,
 * immutable assets must remain execute/read-in-place from XIP Flash.
 * The linker script collects .rodata.* into its XIP .text output section. */
#define INCCM __attribute__((section(".rodata.lxr")))
#define INCCMZ __attribute__((section(".bss.lxr")))

#endif
