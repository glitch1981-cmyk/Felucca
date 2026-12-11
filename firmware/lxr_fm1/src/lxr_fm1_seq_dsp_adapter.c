/* SPDX-License-Identifier: GPL-3.0-only
 * Source-faithful LXR sequencer track -> original voice trigger mapping.
 */
#include "lxr_fm1_seq_dsp_adapter.h"
#include "DrumVoice.h"
#include "Snare.h"
#include "CymbalVoice.h"
#include "HiHat.h"

static void trigger_voice(void *context, uint8_t track,
                          uint8_t note, uint8_t volume)
{
    (void)context;
    if (track < 3u) {
        Drum_trigger(track, volume, note);
    } else if (track == 3u) {
        Snare_trigger(volume, note);
    } else if (track == 4u) {
        Cymbal_trigger(volume, note);
    } else if (track < LXR_SEQ_NUM_TRACKS) {
        /* Original LXR uses isOpen=0 for closed hat and 1 for open hat. */
        HiHat_trigger(volume, (uint8_t)(track - 5u), note);
    }
}

uint8_t lxr_fm1_seq_dsp_adapter_init(lxr_fm1_seq_runtime_ops_t *ops)
{
    if (ops == 0)
        return 0u;

    /* Do not overwrite the caller's MIDI clock or MIDI transport callbacks. */
    ops->dispatch.voice_note_on = trigger_voice;

    /* Original voiceControl_noteOff() only manages MIDI note-off state;
       the sequencer dispatcher already owns that MIDI lifecycle. One-shot
       DSP envelopes must be allowed to decay naturally. */
    ops->dispatch.voice_note_off = 0;
    ops->dispatch.trigger_off = 0;
    return 1u;
}
