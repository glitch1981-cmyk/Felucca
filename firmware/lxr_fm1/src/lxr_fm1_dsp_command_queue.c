#include "lxr_fm1_dsp_command_queue.h"

#define QUEUE_MASK (LXR_FM1_DSP_COMMAND_QUEUE_CAPACITY - 1u)
#define QUEUE_COMPILER_BARRIER() __asm__ volatile("" ::: "memory")

typedef char queue_capacity_must_be_power_of_two[
    ((LXR_FM1_DSP_COMMAND_QUEUE_CAPACITY &
      (LXR_FM1_DSP_COMMAND_QUEUE_CAPACITY - 1u)) == 0u) ? 1 : -1];

static uint8_t command_type_valid(uint8_t type)
{
    return (uint8_t)(type >= LXR_FM1_DSP_COMMAND_VOICE_TRIGGER &&
                     type <= LXR_FM1_DSP_COMMAND_UI_MOD_DESTINATION);
}

static void command_copy(lxr_fm1_dsp_command_t *destination,
                          const lxr_fm1_dsp_command_t *source)
{
    destination->type = source->type;
    destination->track = source->track;
    destination->lane = source->lane;
    destination->destination = source->destination;
    destination->value = source->value;
    destination->note = source->note;
    destination->volume = source->volume;
    destination->parameter = source->parameter;
}

void lxr_fm1_dsp_command_queue_init(lxr_fm1_dsp_command_queue_t *queue)
{
    if (queue == 0)
        return;
    queue->write_index = 0u;
    queue->read_index = 0u;
}

lxr_fm1_dsp_queue_result_t lxr_fm1_dsp_command_queue_push(
    lxr_fm1_dsp_command_queue_t *queue,
    const lxr_fm1_dsp_command_t *command)
{
    uint32_t write_index;
    uint32_t read_index;

    if (queue == 0 || command == 0 || !command_type_valid(command->type))
        return LXR_FM1_DSP_QUEUE_INVALID;

    write_index = queue->write_index;
    read_index = queue->read_index;
    if ((uint32_t)(write_index - read_index) >=
        LXR_FM1_DSP_COMMAND_QUEUE_CAPACITY)
        return LXR_FM1_DSP_QUEUE_FULL;

    command_copy(&queue->slots[write_index & QUEUE_MASK], command);
    QUEUE_COMPILER_BARRIER();
    queue->write_index = write_index + 1u;
    return LXR_FM1_DSP_QUEUE_OK;
}

lxr_fm1_dsp_queue_result_t lxr_fm1_dsp_command_queue_pop(
    lxr_fm1_dsp_command_queue_t *queue,
    lxr_fm1_dsp_command_t *command)
{
    uint32_t read_index;
    uint32_t write_index;

    if (queue == 0 || command == 0)
        return LXR_FM1_DSP_QUEUE_INVALID;

    read_index = queue->read_index;
    write_index = queue->write_index;
    if (read_index == write_index)
        return LXR_FM1_DSP_QUEUE_EMPTY;

    QUEUE_COMPILER_BARRIER();
    command_copy(command, &queue->slots[read_index & QUEUE_MASK]);
    QUEUE_COMPILER_BARRIER();
    queue->read_index = read_index + 1u;
    return LXR_FM1_DSP_QUEUE_OK;
}
