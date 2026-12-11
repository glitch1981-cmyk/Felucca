/* Copyright 2013 Julian Schmidt. Derived from Sonic Potions LXR Menu/menu.c,
 * MenuText.h and Cc2Text.c. See LICENSES/LXR.txt for applicable upstream terms.
 * Upstream revision: dee49689f3f0cdf8f9b7b5e79628cfdca1b79394. */
#include "lxr_fm1_ui_value_format.h"
#include "lxr_fm1_ui_parameter_types.h"
#include "lxr_fm1_ui_mod_targets.h"

#include <string.h>

static void text3(char out[4], const char *text)
{
    out[0] = text[0];
    out[1] = text[1];
    out[2] = text[2];
    out[3] = '\0';
}

static void number_unsigned(char out[4], uint8_t value)
{
    if (value > 99u) {
        out[0] = (char)('0' + value / 100u);
        value = (uint8_t)(value % 100u);
    } else {
        out[0] = ' ';
    }
    if (value > 9u) {
        out[1] = (char)('0' + value / 10u);
        value = (uint8_t)(value % 10u);
    } else if (out[0] == ' ') {
        out[1] = ' ';
    } else {
        out[1] = '0';
    }
    out[2] = (char)('0' + value);
    out[3] = '\0';
}

static void number_signed(char out[4], int8_t value)
{
    if (value > 99) {
        out[0] = (char)('0' + value / 100);
        value = (int8_t)(value % 100);
    } else if (value < 0) {
        out[0] = '-';
        value = (int8_t)(-value);
    } else {
        out[0] = ' ';
    }
    if (value > 9) {
        out[1] = (char)('0' + value / 10);
        value = (int8_t)(value % 10);
    } else if (out[0] < '0') {
        out[1] = ' ';
    } else {
        out[1] = '0';
    }
    out[2] = (char)('0' + value);
    out[3] = '\0';
}

static void number_compact(char out[4], uint8_t value)
{
    uint8_t n = 0u;
    if (value > 99u) {
        out[n++] = (char)('0' + value / 100u);
        value = (uint8_t)(value % 100u);
        if (value < 10u)
            out[n++] = '0';
    }
    if (value > 9u) {
        out[n++] = (char)('0' + value / 10u);
        value = (uint8_t)(value % 10u);
    }
    out[n++] = (char)('0' + value);
    out[n] = '\0';
}

static const char *menu_value(uint8_t menu_id, uint8_t value)
{
    static const char *const filter[] = {
        "LP ", "HP ", "BP ", "UBP", "Nch", "Pek", "LP2", "off"
    };
    static const char *const waveform[] = {
        "Sin", "Tri", "Saw", "Rec", "Noi", "Cym"
    };
    static const char *const audio_out[] = {
        "St1", "St2", "L1 ", "R1 ", "L2 ", "R2 "
    };
    static const char *const roll[] = {
        "One", "1/1", "1/2", "1/3", "1/4", "1/6", "1/8",
        "12 ", "16 ", "24 ", "32 ", "48 ", "64 ", "128"
    };
    static const char *const sync[] = {
        "off", "4/1", "2/1", "1/1", "1/2", "1/3",
        "1/4", "1/6", "1/8", "12 ", "16 ", "32 "
    };
    static const char *const lfo_wave[] = {
        "sin", "tri", "sup", "sdn", "sqr", "rnd", "xup", "xdn"
    };
    static const char *const retrigger[] = {
        "off", "v1 ", "v2 ", "v3 ", "v4 ", "v5 ", "v6 "
    };
    static const char *const next_pattern[] = {
        "p1 ", "p2 ", "p3 ", "p4 ", "p5 ", "p6 ", "p7 ", "p8 ",
        "r2 ", "r3 ", "r4 ", "r5 ", "r6 ", "r7 ", "r8 "
    };
    static const char *const quant[] = {
        "off", "8  ", "16 ", "32 ", "64 "
    };
    static const char *const transient[] = {
        "Snp", "Ofs", "Clk", "Ck2", "Tik", "Kik", "Rim",
        "Drp", "Hat", "Clp", "Kk2", "Snr", "Tom", "Sp2"
    };
    static const char *const midi[] = { "trg", "nte" };
    static const char *const midi_routing[] = {
        "off", "U2M", "M2M", "A2M", "M2U", "M2A"
    };
    static const char *const midi_filter[] = {
        "off", "N  ", "R  ", "RN ", "C  ", "CN ", "CR ", "CRN",
        "P  ", "PN ", "PR ", "PRN", "PC ", "PCN", "PCR", "all"
    };
    static const char *const ppq[] = { "1  ", "4  ", "8  ", "16 ", "32 " };

#define PICK(table, count) do { if (value < (count)) return (table)[value]; } while (0)
    switch (menu_id) {
    case 1u: PICK(filter, 8u); break;
    case 2u:
        if (value < 6u) return waveform[value];
        return 0; /* handled as a dynamic sample slot below */
    case 3u: PICK(audio_out, 6u); break;
    case 4u: PICK(roll, 14u); break;
    case 5u: PICK(sync, 12u); break;
    case 6u: PICK(lfo_wave, 8u); break;
    case 7u: PICK(retrigger, 7u); break;
    case 8u: PICK(next_pattern, 15u); break;
    case 9u: PICK(quant, 5u); break;
    case 10u: PICK(transient, 14u); break;
    case 11u: PICK(midi, 2u); break;
    case 12u: PICK(midi_routing, 6u); break;
    case 13u: PICK(midi_filter, 16u); break;
    case 14u: PICK(ppq, 5u); break;
    default: break;
    }
#undef PICK
    return 0;
}

static const char *target_short_name(const char *key)
{
#define TARGET(key_name, short_name) if (strcmp(key, #key_name) == 0) return short_name
    TARGET(TEXT_SAMPLE_RATE, "srt");
    TARGET(TEXT_COARSE, "coa");
    TARGET(TEXT_FINE, "fin");
    TARGET(TEXT_WAVEFORM, "wav");
    TARGET(TEXT_ATTACK, "atk");
    TARGET(TEXT_DECAY, "dec");
    TARGET(TEXT_EG_SLOPE, "slp");
    TARGET(TEXT_PITCH_DECAY, "eg2");
    TARGET(TEXT_MOD_AMOUNT, "mod");
    TARGET(TEXT_VEL_DEST, "dst");
    TARGET(TEXT_VEL_AMT, "amt");
    TARGET(TEXT_VEL_MOD_VOL, "vol");
    TARGET(TEXT_FM_AMOUNT, "amt");
    TARGET(TEXT_FM_FREQ, "frq");
    TARGET(TEXT_MODE, "mod");
    TARGET(TEXT_TRANSIENT_WAVE, "wav");
    TARGET(TEXT_TRANSIENT_VOLUME, "vol");
    TARGET(TEXT_TRANSIENT_FREQ, "frq");
    TARGET(TEXT_FILTER_F, "frq");
    TARGET(TEXT_FILTER_RESO, "res");
    TARGET(TEXT_FILTER_TYPE, "typ");
    TARGET(TEXT_FILTER_DRIVE, "drv");
    TARGET(TEXT_FREQ_LFO, "frq");
    TARGET(TEXT_SYNC_LFO, "snc");
    TARGET(TEXT_MOD_LFO, "mod");
    TARGET(TEXT_WAVE_LFO, "wav");
    TARGET(TEXT_RETRIGGER_LFO, "rtg");
    TARGET(TEXT_OFFSET_LFO, "ofs");
    TARGET(TEXT_TARGET_VOICE_LFO, "voi");
    TARGET(TEXT_TARGET_LFO, "dst");
    TARGET(TEXT_VOLUME, "vol");
    TARGET(TEXT_PAN, "pan");
    TARGET(TEXT_DRIVE, "drv");
    TARGET(TEXT_NOTE, "nte");
    TARGET(TEXT_NOISE, "noi");
    TARGET(TEXT_MIX, "mix");
    TARGET(TEXT_REPEAT, "rpt");
    TARGET(TEXT_MOD_OSC1_FREQ, "f1 ");
    TARGET(TEXT_MOD_OSC2_FREQ, "f2 ");
    TARGET(TEXT_MOD_OSC1_GAIN, "g1 ");
    TARGET(TEXT_MOD_OSC2_GAIN, "g2 ");
    TARGET(TEXT_DECAY_CLOSED, "d1 ");
    TARGET(TEXT_DECAY_OPEN, "d2 ");
#undef TARGET
    return "---";
}

static uint8_t format_target(uint8_t index, uint8_t include_voice, char out[4])
{
    const lxr_fm1_ui_mod_target_t *target = lxr_fm1_ui_mod_target(index);
    uint8_t voice;
    const char *short_name;
    if (target == 0)
        return 0u;
    if (target->parameter == PAR_NONE) {
        text3(out, "off");
        return 1u;
    }
    voice = lxr_fm1_ui_mod_target_voice(index);
    short_name = target_short_name(target->label_key);
    if (include_voice) {
        out[0] = (char)('0' + voice);
        out[1] = short_name[0];
        out[2] = short_name[1];
        out[3] = '\0';
    } else {
        text3(out, short_name);
    }
    return 1u;
}

static void format_note(uint8_t value, char out[4])
{
    uint8_t note = (uint8_t)(value % 12u);
    out[0] = (char)((note > 8u ? 60u : 67u) + ((note + (note > 4u)) / 2u));
    out[1] = ((note < 5u && (note & 1u)) ||
              (note > 5u && !(note & 1u))) ? '#' : ' ';
    out[2] = (char)('0' + (value / 12u));
    out[3] = '\0';
}

uint8_t lxr_fm1_ui_format_value(uint16_t parameter, uint8_t value,
                                char out[4])
{
    uint8_t code, type, menu_id;
    const char *label;
    if (out == 0)
        return 0u;
    text3(out, "---");
    if (parameter >= LXR_FM1_UI_PARAMETER_COUNT)
        return 0u;

    code = lxr_fm1_ui_parameter_dtype(parameter);
    type = (uint8_t)(code & 0x0fu);
    menu_id = (uint8_t)(code >> 4);

    switch (type) {
    case LXR_FM1_UI_DTYPE_MENU:
        label = menu_value(menu_id, value);
        if (label != 0) {
            text3(out, label);
        } else if (menu_id == 2u && value >= 6u) {
            out[0] = 's';
            {
                uint8_t sample = (uint8_t)(value - 6u);
                if (sample > 99u) {
                    out[1] = (char)('0' + sample / 100u);
                    sample = (uint8_t)(sample % 100u);
                    out[2] = (char)('0' + sample / 10u);
                } else if (sample > 9u) {
                    out[1] = (char)('0' + sample / 10u);
                    out[2] = (char)('0' + sample % 10u);
                } else {
                    out[1] = (char)('0' + sample);
                    out[2] = ' ';
                }
            }
            out[3] = '\0';
        }
        break;
    case LXR_FM1_UI_DTYPE_MIX_FM:
        text3(out, value == 1u ? "mix" : "fm ");
        break;
    case LXR_FM1_UI_DTYPE_ON_OFF:
        text3(out, value == 1u ? "on " : "off");
        break;
    case LXR_FM1_UI_DTYPE_PM63:
        /* Match the AVR cast to int8_t after subtracting 63. */
        number_signed(out, (int8_t)(value - 63u));
        break;
    case LXR_FM1_UI_DTYPE_NOTE_NAME:
        if (parameter >= PAR_MIDI_NOTE1 && parameter <= PAR_MIDI_NOTE7 &&
            value == 0u)
            text3(out, "any");
        else
            format_note(value, out);
        break;
    case LXR_FM1_UI_DTYPE_0B1:
        number_unsigned(out, (uint8_t)(value + 1u));
        break;
    case LXR_FM1_UI_DTYPE_TARGET_SELECTION_LFO:
    case LXR_FM1_UI_DTYPE_TARGET_SELECTION_VELO:
        (void)format_target(value, 0u, out);
        break;
    case LXR_FM1_UI_DTYPE_AUTOM_TARGET:
        (void)format_target(value, 1u, out);
        break;
    default:
        number_unsigned(out, value);
        break;
    }
    return 1u;
}
