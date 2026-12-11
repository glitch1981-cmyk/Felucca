#include <assert.h>
#include <string.h>
#include "lxr_fm1_seq_dsp_adapter.h"

static uint8_t calls;
static uint8_t last_engine, last_voice, last_volume, last_note;

enum { ENGINE_DRUM = 1u, ENGINE_SNARE, ENGINE_CYMBAL, ENGINE_HIHAT };

void Drum_trigger(const uint8_t voice, const uint8_t volume, const uint8_t note)
{
    ++calls; last_engine = ENGINE_DRUM; last_voice = voice;
    last_volume = volume; last_note = note;
}
void Snare_trigger(const uint8_t volume, const uint8_t note)
{
    ++calls; last_engine = ENGINE_SNARE; last_voice = 3u;
    last_volume = volume; last_note = note;
}
void Cymbal_trigger(const uint8_t volume, const uint8_t note)
{
    ++calls; last_engine = ENGINE_CYMBAL; last_voice = 4u;
    last_volume = volume; last_note = note;
}
void HiHat_trigger(uint8_t volume, uint8_t is_open, const uint8_t note)
{
    ++calls; last_engine = ENGINE_HIHAT; last_voice = (uint8_t)(5u + is_open);
    last_volume = volume; last_note = note;
}

int main(void)
{
    lxr_fm1_seq_runtime_ops_t ops;
    static const uint8_t expected_engine[7] = {
        ENGINE_DRUM, ENGINE_DRUM, ENGINE_DRUM, ENGINE_SNARE,
        ENGINE_CYMBAL, ENGINE_HIHAT, ENGINE_HIHAT
    };
    memset(&ops, 0, sizeof(ops));
    assert(lxr_fm1_seq_dsp_adapter_init(&ops));
    assert(ops.dispatch.voice_note_on != 0);
    assert(ops.dispatch.voice_note_off == 0);
    assert(ops.dispatch.trigger_off == 0);

    for (uint8_t track = 0u; track < 7u; ++track) {
        ops.dispatch.voice_note_on(ops.dispatch.context, track, 48u + track, 90u + track);
        assert(calls == (uint8_t)(track + 1u));
        assert(last_engine == expected_engine[track]);
        assert(last_voice == track);
        assert(last_volume == (uint8_t)(90u + track));
        assert(last_note == (uint8_t)(48u + track));
    }

    /* Invalid track indices must not reach any DSP trigger. */
    ops.dispatch.voice_note_on(ops.dispatch.context, 7u, 60u, 100u);
    assert(calls == 7u);
    return 0;
}
