/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include "fm1_audio.h"
#include "lxr_fm1_audio_host.h"

void fm1_alnk0_irq(void);

static int32_t *captured_dma;
static uint32_t captured_half_words;
static void (*captured_isr)(void);
static uint32_t captured_priority;
static uint8_t pending_flags;
static uint32_t free_half;
static uint32_t aux_acks, half_acks, stop_count;
static uint8_t render_ok = 1;
static uint32_t render_calls, render_frames;

void fm1_audio_init(int32_t *buf, uint32_t half_words, void (*isr)(void), uint32_t prio)
{
    captured_dma = buf;
    captured_half_words = half_words;
    captured_isr = isr;
    captured_priority = prio;
}
uint8_t fm1_audio_pending(void) { return pending_flags; }
void fm1_audio_ack_aux(uint8_t p) { aux_acks |= p; }
uint32_t fm1_audio_free_half(void) { return free_half; }
void fm1_audio_ack_half(void) { ++half_acks; }
void fm1_audio_stop(void) { ++stop_count; }
void isr_alnk0(void) {}

int lxr_fm1_render_audio_half(int32_t *dst, uint32_t frames)
{
    uint32_t i;
    ++render_calls;
    render_frames = frames;
    if (!render_ok)
        return 0;
    for (i = 0; i < frames * 2u; ++i)
        dst[i] = (int32_t)(0x12340000u + i);
    return 1;
}

int main(void)
{
    uint32_t i;

    assert(lxr_fm1_audio_start(3u) == 1);
    assert(captured_dma != 0);
    assert(captured_half_words == LXR_FM1_AUDIO_HALF_WORDS);
    assert(captured_priority == 3u);
    assert(captured_isr == isr_alnk0);
    assert(lxr_fm1_audio_fault() == 0u);
    for (i = 0; i < LXR_FM1_AUDIO_DMA_WORDS; ++i)
        assert(captured_dma[i] == 0);

    /* A normal IRQ renders only the half reported free by the BSP. */
    pending_flags = FM1_AUDIO_HALF | 0x10u | 0x20u;
    free_half = 1u;
    fm1_alnk0_irq();
    assert(aux_acks == pending_flags);
    assert(half_acks == 1u);
    assert(render_calls == 1u && render_frames == 16u);
    assert(stop_count == 0u && lxr_fm1_audio_fault() == 0u);
    for (i = 0; i < LXR_FM1_AUDIO_HALF_WORDS; ++i) {
        assert(captured_dma[i] == 0);
        assert(captured_dma[LXR_FM1_AUDIO_HALF_WORDS + i] == (int32_t)(0x12340000u + i));
    }

    /* Renderer failure silences the free half, records a fault and stops DMA. */
    render_ok = 0u;
    pending_flags = FM1_AUDIO_HALF;
    free_half = 0u;
    fm1_alnk0_irq();
    assert(lxr_fm1_audio_fault() == 2u);
    assert(stop_count == 1u && half_acks == 2u);
    for (i = 0; i < LXR_FM1_AUDIO_HALF_WORDS; ++i)
        assert(captured_dma[i] == 0);

    /* An impossible free-half index is trapped without touching the buffer. */
    pending_flags = FM1_AUDIO_HALF;
    free_half = 2u;
    fm1_alnk0_irq();
    assert(lxr_fm1_audio_fault() == 1u);
    assert(stop_count == 2u && half_acks == 3u);
    assert(render_calls == 2u);
    return 0;
}
