/* SPDX-License-Identifier: GPL-3.0-only
 * FM-1 compatibility configuration for the pinned LXR v1 DSP.
 *
 * This header is found before the upstream STM32 config.h. Keep it limited
 * to compile-time platform choices; do not alter DSP algorithms here.
 */
#ifndef LXR_FM1_CONFIG_H
#define LXR_FM1_CONFIG_H

#include <stdint.h>

/* The original AudioCodecManager selects DMA_MODE_ACTIVE, making the
 * effective LXR DSP block 16 frames. Preserve that update cadence. */
#define OUTPUT_DMA_SIZE 16
#define DMA_MASK ((OUTPUT_DMA_SIZE * 2) - 1)

/* FM-1 ALNK0 runs from the stock 24 MHz reference with a 544-tick frame period:
 * 24,000,000 / 544 = 44,117.6470588 Hz. The pinned BSP's register setup
 * selects this same clock path; use the physical rate for oscillator phase
 * increments and LFO timing, not LXR's STM32-specific 44,002.757 Hz value.
 * This preserves intended pitch/time on the FM-1 without changing DSP code. */
#define REAL_FS ((float)(24000000.0f / 544.0f))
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
