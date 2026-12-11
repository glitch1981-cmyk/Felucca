#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "lxr_fm1_ui_value_format.h"
#include "lxr_fm1_ui_parameter_types.h"

static void expect(uint16_t parameter, uint8_t value, const char *expected)
{
    char out[4] = { 0, 0, 0, 0 };
    assert(lxr_fm1_ui_format_value(parameter, value, out));
    assert(memcmp(out, expected, 3u) == 0);
    assert(out[3] == '\0');
}

int main(void)
{
    char out[4];

    expect(PAR_FILTER_TYPE_1, 0u, "LP ");
    expect(PAR_FILTER_TYPE_1, 7u, "off");
    expect(PAR_FILTER_TYPE_1, 8u, "---");
    expect(PAR_OSC_WAVE_DRUM1, 0u, "Sin");
    expect(PAR_OSC_WAVE_DRUM1, 5u, "Cym");
    expect(PAR_OSC_WAVE_DRUM1, 6u, "s0 ");
    expect(PAR_OSC_WAVE_DRUM1, 17u, "s11");
    expect(PAR_AUDIO_OUT1, 2u, "L1 ");
    expect(PAR_ROLL, 13u, "128");
    expect(PAR_SYNC_LFO1, 1u, "4/1");
    expect(PAR_WAVE_LFO1, 7u, "xdn");
    expect(PAR_RETRIGGER_LFO1, 6u, "v6 ");
    expect(PAR_PATTERN_NEXT, 14u, "r8 ");
    expect(PAR_QUANTISATION, 4u, "64 ");
    expect(PAR_TRANS1_WAVE, 13u, "Sp2");
    expect(PAR_MIDI_MODE, 1u, "nte");
    expect(PAR_MIDI_ROUTING, 5u, "M2A");
    expect(PAR_MIDI_FILT_TX, 15u, "all");
    expect(PAR_PRESCALER_CLOCK_IN, 4u, "32 ");

    expect(PAR_MIX_MOD_1, 1u, "mix");
    expect(PAR_MIX_MOD_1, 0u, "fm ");
    expect(PAR_TRIG_GATE_MODE, 1u, "on ");
    expect(PAR_TRIG_GATE_MODE, 0u, "off");
    expect(PAR_FILTER_FREQ_1, 127u, "127");
    expect(PAR_FILTER_DRIVE_1, 0u, "  0");
    expect(PAR_FILTER_DRIVE_1, 9u, "  9");
    expect(PAR_FILTER_DRIVE_1, 100u, "100");
    expect(PAR_FILTER_FREQ_1, 255u, "255");
    expect(PAR_EUKLID_ROTATION, 15u, " 15");
    expect(PAR_AUTOM_TRACK, 0u, "  1");
    expect(PAR_AUTOM_TRACK, 1u, "  2");

    expect(PAR_PAN1, 0u, "-63");
    expect(PAR_PAN1, 63u, "  0");
    expect(PAR_PAN1, 126u, " 63");
    expect(PAR_PAN1, 255u, "-64");

    expect(PAR_MIDI_NOTE1, 0u, "any");
    expect(PAR_MIDI_NOTE7, 0u, "any");
    expect(PAR_STEP_NOTE, 0u, "C 0");
    expect(PAR_MIDI_NOTE1, 60u, "C 5");
    expect(PAR_MIDI_NOTE1, 61u, "C#5");
    expect(PAR_MIDI_NOTE1, 127u, "G :");

    expect(PAR_TARGET_LFO1, 0u, "off");
    expect(PAR_TARGET_LFO1, 2u, "coa");
    expect(PAR_P1_DEST, 0u, "off");
    expect(PAR_P1_DEST, 1u, "0sr");
    expect(PAR_P1_DEST, 2u, "1co");
    expect(PAR_P1_DEST, 35u, "1nt");
    expect(PAR_P1_DEST, 204u, "6nt");

    assert(!lxr_fm1_ui_format_value(LXR_FM1_UI_PARAMETER_COUNT, 0u, out));
    assert(memcmp(out, "---", 3u) == 0);
    assert(!lxr_fm1_ui_format_value(PAR_NONE, 0u, 0));
    return 0;
}
