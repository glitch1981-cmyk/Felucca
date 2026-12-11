/* SPDX-License-Identifier: GPL-3.0-only
 * Single-producer (main task) / single-consumer (ALNK0) DSP command queue.
 *
 * The 128 slots cover the worst-case 14 sequencer events per tick, each with
 * up to two automation restores, two applies and one voice trigger, plus UI
 * parameter commands. Runtime producers/consumer are not connected until
 * pi32v2 publication code has been reviewed in disassembly.
 */
#ifndef LXR_FM1_DSP_COMMAND_QUEUE_H
#define LXR_FM1_DSP_COMMAND_QUEUE_H

#include <stdint.h>

#define LXR_FM1_DSP_COMMAND_QUEUE_CAPACITY 128u

typedef enum {
    LXR_FM1_DSP_COMMAND_VOICE_TRIGGER = 1u,
    LXR_FM1_DSP_COMMAND_AUTOMATION_APPLY,
    LXR_FM1_DSP_COMMAND_AUTOMATION_RESTORE,
    LXR_FM1_DSP_COMMAND_UI_SOUND_PARAMETER,
    LXR_FM1_DSP_COMMAND_UI_MOD_DESTINATION
} lxr_fm1_dsp_command_type_t;

typedef enum {
    LXR_FM1_DSP_QUEUE_OK = 0,
    LXR_FM1_DSP_QUEUE_EMPTY,
    LXR_FM1_DSP_QUEUE_FULL,
    LXR_FM1_DSP_QUEUE_INVALID
} lxr_fm1_dsp_queue_result_t;

typedef struct {
    uint8_t type;
    uint8_t track;
    uint8_t lane;
    uint8_t destination;
    uint8_t value;
    uint8_t note;
    uint8_t volume;
    uint16_t parameter;
} lxr_fm1_dsp_command_t;

/*
 * The aligned 32-bit counters are native word-sized on pi32v2. Each counter
 * has exactly one writer. The queue is SPSC only; do not enqueue from TIMER5
 * or any other ISR. Unsigned counter subtraction makes wraparound defined.
 *
 * Compiler barriers order slot publication/consumption around the volatile
 * counters. This is not a claim of C11 thread safety or a lock-free multi-core
 * queue. Keep this queue on CPU0 and review target disassembly before wiring
 * it into the live audio path.
 */
typedef struct {
    volatile uint32_t write_index;
    volatile uint32_t read_index;
    lxr_fm1_dsp_command_t slots[LXR_FM1_DSP_COMMAND_QUEUE_CAPACITY];
} lxr_fm1_dsp_command_queue_t;

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(lxr_fm1_dsp_command_t) == 10u,
               "pi32v2 DSP command layout changed");
_Static_assert(sizeof(lxr_fm1_dsp_command_queue_t) == 1288u,
               "DSP command queue RAM budget changed");
#endif

/* Initialize only while producer and consumer are both stopped. */
void lxr_fm1_dsp_command_queue_init(lxr_fm1_dsp_command_queue_t *queue);

/* Main-task producer. FULL means the command was not accepted. */
lxr_fm1_dsp_queue_result_t lxr_fm1_dsp_command_queue_push(
    lxr_fm1_dsp_command_queue_t *queue,
    const lxr_fm1_dsp_command_t *command);

/* ALNK0 consumer. EMPTY means there is no command to apply. */
lxr_fm1_dsp_queue_result_t lxr_fm1_dsp_command_queue_pop(
    lxr_fm1_dsp_command_queue_t *queue,
    lxr_fm1_dsp_command_t *command);

#endif
