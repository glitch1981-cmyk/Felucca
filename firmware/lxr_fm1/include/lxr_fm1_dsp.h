/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef LXR_FM1_DSP_H
#define LXR_FM1_DSP_H

/* Initialize original LXR DSP globals in the source-verified startup order.
 * Call before enabling the ALNK0 audio IRQ.
 */
int lxr_fm1_dsp_init(void);

#endif
