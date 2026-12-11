#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "lxr_fm1_dsp_command_queue.h"

static lxr_fm1_dsp_command_t make_command(uint8_t type, uint8_t n)
{
    lxr_fm1_dsp_command_t c;
    c.type = type;
    c.track = n;
    c.lane = (uint8_t)(n + 1u);
    c.destination = (uint8_t)(n + 2u);
    c.value = (uint8_t)(n + 3u);
    c.note = (uint8_t)(n + 4u);
    c.volume = (uint8_t)(n + 5u);
    c.parameter = (uint16_t)(0x1200u + n);
    return c;
}

static void assert_same(const lxr_fm1_dsp_command_t *a,
                        const lxr_fm1_dsp_command_t *b)
{
    assert(a->type == b->type);
    assert(a->track == b->track);
    assert(a->lane == b->lane);
    assert(a->destination == b->destination);
    assert(a->value == b->value);
    assert(a->note == b->note);
    assert(a->volume == b->volume);
    assert(a->parameter == b->parameter);
}

static void test_empty_full_and_fifo(void)
{
    lxr_fm1_dsp_command_queue_t q;
    lxr_fm1_dsp_command_t in, out;
    uint8_t i;
    lxr_fm1_dsp_command_queue_init(&q);

    assert(lxr_fm1_dsp_command_queue_pop(&q, &out) ==
           LXR_FM1_DSP_QUEUE_EMPTY);
    for (i = 0u; i < LXR_FM1_DSP_COMMAND_QUEUE_CAPACITY; ++i) {
        in = make_command((uint8_t)(1u + (i % 5u)), i);
        assert(lxr_fm1_dsp_command_queue_push(&q, &in) ==
               LXR_FM1_DSP_QUEUE_OK);
    }
    in = make_command(LXR_FM1_DSP_COMMAND_VOICE_TRIGGER, 99u);
    assert(lxr_fm1_dsp_command_queue_push(&q, &in) ==
           LXR_FM1_DSP_QUEUE_FULL);

    for (i = 0u; i < LXR_FM1_DSP_COMMAND_QUEUE_CAPACITY; ++i) {
        assert(lxr_fm1_dsp_command_queue_pop(&q, &out) ==
               LXR_FM1_DSP_QUEUE_OK);
        in = make_command((uint8_t)(1u + (i % 5u)), i);
        assert_same(&in, &out);
    }
    assert(lxr_fm1_dsp_command_queue_pop(&q, &out) ==
           LXR_FM1_DSP_QUEUE_EMPTY);
}

static void test_counter_wraparound(void)
{
    lxr_fm1_dsp_command_queue_t q;
    lxr_fm1_dsp_command_t in, out;
    uint32_t i;
    lxr_fm1_dsp_command_queue_init(&q);
    q.write_index = UINT32_MAX - 3u;
    q.read_index = UINT32_MAX - 3u;

    for (i = 0u; i < 40u; ++i) {
        in = make_command((uint8_t)(1u + (i % 5u)), (uint8_t)i);
        assert(lxr_fm1_dsp_command_queue_push(&q, &in) ==
               LXR_FM1_DSP_QUEUE_OK);
        assert(lxr_fm1_dsp_command_queue_pop(&q, &out) ==
               LXR_FM1_DSP_QUEUE_OK);
        assert_same(&in, &out);
    }
    assert(q.write_index == q.read_index);
}

static void test_invalid_arguments(void)
{
    lxr_fm1_dsp_command_queue_t q;
    lxr_fm1_dsp_command_t c = make_command(0u, 0u);
    lxr_fm1_dsp_command_queue_init(&q);
    assert(lxr_fm1_dsp_command_queue_push(&q, &c) ==
           LXR_FM1_DSP_QUEUE_INVALID);
    c.type = LXR_FM1_DSP_COMMAND_VOICE_TRIGGER;
    assert(lxr_fm1_dsp_command_queue_push(0, &c) ==
           LXR_FM1_DSP_QUEUE_INVALID);
    assert(lxr_fm1_dsp_command_queue_pop(&q, 0) ==
           LXR_FM1_DSP_QUEUE_INVALID);
}

int main(void)
{
    test_empty_full_and_fifo();
    test_counter_wraparound();
    test_invalid_arguments();
    puts("PASS: DSP command queue empty/full, FIFO, counter wraparound and invalid inputs");
    return 0;
}
