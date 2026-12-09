# LXR v1 parameter ID map — source-derived

**Source snapshot:** `SonicPotions/LXR` `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`  
**Files:** `mainboard/LxrStm32/src/MIDI/ParameterArray.h`, `mainboard/LxrStm32/src/MIDI/ParameterArray.c`, `front/LxrAvr/Parameters.h`, `front/LxrAvr/Menu/menu.c`, `mainboard/LxrStm32/src/MIDI/MidiParser.c`.

## Verified ID alignment

- `END_OF_SOUND_PARAMETERS = 228` on both STM32 and AVR. Sound IDs are **0–227**.
- The enum contains aliases. ID 1 is both `PAR_MOD_WHEEL` and `PAR_OSC_WAVE_DRUM1`; the actual DSP pointer is assigned through `PAR_OSC_WAVE_DRUM1` to `voiceArray[0].osc.waveform`.
- AVR and STM32 numeric IDs align across the entire 0–227 range. Four names differ but their numeric positions match: ID 5 (`NRPN_DATA_ENTRY_COARSE` / `PAR_NRPN_DATA_ENTRY_COARSE`), ID 97 (`NRPN_FINE` / `PAR_NRPN_FINE`), ID 98 (`NRPN_COARSE` / `PAR_NRPN_COARSE`), ID 127 (`PAR_BANK_CHANGE` / `PAR_RESERVED4`).
- There are **211 ordinary DSP pointer/type bindings** and **17 IDs without an ordinary pointer**: 0, 5, 97, 98, 127, and 161–172.
- The AVR `parameter_dtypes[]` array has 273 entries in this snapshot; this table records its first 228 sound entries, aligned by array index.
- The DSP pointer/type column describes the STM32 `ParameterArray` target storage (especially modulation targets). It is **not** the complete parameter write path. Actual sound updates are implemented by explicit cases in `MidiParser.c`; those conversions are summarized below.

## Complete sound ID table

| ID | STM32 enum name(s) | AVR enum name(s) | AVR UI data type | DSP pointer and type / handling |
|---:|---|---|---|---|
| 0 | PAR_NONE | PAR_NONE | DTYPE_0B127 | — (PAR_NONE placeholder) |
| 1 | PAR_MOD_WHEEL / PAR_OSC_WAVE_DRUM1 | PAR_MOD_WHEEL / PAR_OSC_WAVE_DRUM1 | DTYPE_MENU | (MENU_WAVEFORM<<4) | `&voiceArray[0].osc.waveform` (TYPE_UINT8) |
| 2 | PAR_OSC_WAVE_DRUM2 | PAR_OSC_WAVE_DRUM2 | DTYPE_MENU | (MENU_WAVEFORM<<4) | `&voiceArray[1].osc.waveform` (TYPE_UINT8) |
| 3 | PAR_OSC_WAVE_DRUM3 | PAR_OSC_WAVE_DRUM3 | DTYPE_MENU | (MENU_WAVEFORM<<4) | `&voiceArray[2].osc.waveform` (TYPE_UINT8) |
| 4 | PAR_OSC_WAVE_SNARE | PAR_OSC_WAVE_SNARE | DTYPE_MENU | (MENU_WAVEFORM<<4) | `&snareVoice.osc.waveform` (TYPE_UINT8) |
| 5 | PAR_NRPN_DATA_ENTRY_COARSE | NRPN_DATA_ENTRY_COARSE | DTYPE_0B127 | — (NRPN coarse data-entry slot) |
| 6 | PAR_WAVE1_CYM | PAR_WAVE1_CYM | DTYPE_MENU | (MENU_WAVEFORM<<4) | `&cymbalVoice.osc.waveform` (TYPE_UINT8) |
| 7 | PAR_WAVE1_HH | PAR_WAVE1_HH | DTYPE_MENU | (MENU_WAVEFORM<<4) | `&hatVoice.osc.waveform` (TYPE_UINT8) |
| 8 | PAR_COARSE1 | PAR_COARSE1 | DTYPE_0B127 | `&voiceArray[0].osc.modNodeValue` (TYPE_SPECIAL_F) |
| 9 | PAR_FINE1 | PAR_FINE1 | DTYPE_PM63 | `&voiceArray[0].osc.modNodeValue` (TYPE_SPECIAL_F) |
| 10 | PAR_COARSE2 | PAR_COARSE2 | DTYPE_0B127 | `&voiceArray[1].osc.modNodeValue` (TYPE_SPECIAL_F) |
| 11 | PAR_FINE2 | PAR_FINE2 | DTYPE_PM63 | `&voiceArray[1].osc.modNodeValue` (TYPE_SPECIAL_F) |
| 12 | PAR_COARSE3 | PAR_COARSE3 | DTYPE_0B127 | `&voiceArray[2].osc.modNodeValue` (TYPE_SPECIAL_F) |
| 13 | PAR_FINE3 | PAR_FINE3 | DTYPE_PM63 | `&voiceArray[2].osc.modNodeValue` (TYPE_SPECIAL_F) |
| 14 | PAR_COARSE4 | PAR_COARSE4 | DTYPE_0B127 | `&snareVoice.osc.modNodeValue` (TYPE_SPECIAL_F) |
| 15 | PAR_FINE4 | PAR_FINE4 | DTYPE_PM63 | `&snareVoice.osc.modNodeValue` (TYPE_SPECIAL_F) |
| 16 | PAR_COARSE5 | PAR_COARSE5 | DTYPE_0B127 | `&cymbalVoice.osc.modNodeValue` (TYPE_SPECIAL_F) |
| 17 | PAR_FINE5 | PAR_FINE5 | DTYPE_PM63 | `&cymbalVoice.osc.modNodeValue` (TYPE_SPECIAL_F) |
| 18 | PAR_COARSE6 | PAR_COARSE6 | DTYPE_0B127 | `&hatVoice.osc.modNodeValue` (TYPE_SPECIAL_F) |
| 19 | PAR_FINE6 | PAR_FINE6 | DTYPE_PM63 | `&hatVoice.osc.modNodeValue` (TYPE_SPECIAL_F) |
| 20 | PAR_MOD_WAVE_DRUM1 | PAR_MOD_WAVE_DRUM1 | DTYPE_MENU | (MENU_WAVEFORM<<4) | `&voiceArray[0].modOsc.waveform` (TYPE_UINT8) |
| 21 | PAR_MOD_WAVE_DRUM2 | PAR_MOD_WAVE_DRUM2 | DTYPE_MENU | (MENU_WAVEFORM<<4) | `&voiceArray[1].modOsc.waveform` (TYPE_UINT8) |
| 22 | PAR_MOD_WAVE_DRUM3 | PAR_MOD_WAVE_DRUM3 | DTYPE_MENU | (MENU_WAVEFORM<<4) | `&voiceArray[2].modOsc.waveform` (TYPE_UINT8) |
| 23 | PAR_WAVE2_CYM | PAR_WAVE2_CYM | DTYPE_MENU | (MENU_WAVEFORM<<4) | `&cymbalVoice.modOsc.waveform` (TYPE_UINT8) |
| 24 | PAR_WAVE3_CYM | PAR_WAVE3_CYM | DTYPE_MENU | (MENU_WAVEFORM<<4) | `&cymbalVoice.modOsc2.waveform` (TYPE_UINT8) |
| 25 | PAR_WAVE2_HH | PAR_WAVE2_HH | DTYPE_MENU | (MENU_WAVEFORM<<4) | `&hatVoice.modOsc.waveform` (TYPE_UINT8) |
| 26 | PAR_WAVE3_HH | PAR_WAVE3_HH | DTYPE_MENU | (MENU_WAVEFORM<<4) | `&hatVoice.modOsc2.waveform` (TYPE_UINT8) |
| 27 | PAR_NOISE_FREQ1 | PAR_NOISE_FREQ1 | DTYPE_0B127 | `&snareVoice.noiseOsc.modNodeValue` (TYPE_SPECIAL_F) |
| 28 | PAR_MIX1 | PAR_MIX1 | DTYPE_0B127 | `&snareVoice.mix` (TYPE_FLT) |
| 29 | PAR_MOD_OSC_F1_CYM | PAR_MOD_OSC_F1_CYM | DTYPE_0B127 | `&cymbalVoice.modOsc.modNodeValue` (TYPE_SPECIAL_F) |
| 30 | PAR_MOD_OSC_F2_CYM | PAR_MOD_OSC_F2_CYM | DTYPE_0B127 | `&cymbalVoice.modOsc2.modNodeValue` (TYPE_SPECIAL_F) |
| 31 | PAR_MOD_OSC_GAIN1_CYM | PAR_MOD_OSC_GAIN1_CYM | DTYPE_0B127 | `&cymbalVoice.fmModAmount1` (TYPE_FLT) |
| 32 | PAR_MOD_OSC_GAIN2_CYM | PAR_MOD_OSC_GAIN2_CYM | DTYPE_0B127 | `&cymbalVoice.fmModAmount2` (TYPE_FLT) |
| 33 | PAR_MOD_OSC_F1 | PAR_MOD_OSC_F1 | DTYPE_0B127 | `&hatVoice.modOsc.modNodeValue` (TYPE_SPECIAL_F) |
| 34 | PAR_MOD_OSC_F2 | PAR_MOD_OSC_F2 | DTYPE_0B127 | `&hatVoice.modOsc2.modNodeValue` (TYPE_SPECIAL_F) |
| 35 | PAR_MOD_OSC_GAIN1 | PAR_MOD_OSC_GAIN1 | DTYPE_0B127 | `&hatVoice.fmModAmount1` (TYPE_FLT) |
| 36 | PAR_MOD_OSC_GAIN2 | PAR_MOD_OSC_GAIN2 | DTYPE_0B127 | `&hatVoice.fmModAmount2` (TYPE_FLT) |
| 37 | PAR_FILTER_FREQ_1 | PAR_FILTER_FREQ_1 | DTYPE_0B127 | `&voiceArray[0].filter.f` (TYPE_FLT) |
| 38 | PAR_FILTER_FREQ_2 | PAR_FILTER_FREQ_2 | DTYPE_0B127 | `&voiceArray[1].filter.f` (TYPE_FLT) |
| 39 | PAR_FILTER_FREQ_3 | PAR_FILTER_FREQ_3 | DTYPE_0B127 | `&voiceArray[2].filter.f` (TYPE_FLT) |
| 40 | PAR_FILTER_FREQ_4 | PAR_FILTER_FREQ_4 | DTYPE_0B127 | `&snareVoice.filter.f` (TYPE_FLT) |
| 41 | PAR_FILTER_FREQ_5 | PAR_FILTER_FREQ_5 | DTYPE_0B127 | `&cymbalVoice.filter.f` (TYPE_FLT) |
| 42 | PAR_FILTER_FREQ_6 | PAR_FILTER_FREQ_6 | DTYPE_0B127 | `&hatVoice.filter.f` (TYPE_FLT) |
| 43 | PAR_RESO_1 | PAR_RESO_1 | DTYPE_0B127 | `&voiceArray[0].filter.q` (TYPE_FLT) |
| 44 | PAR_RESO_2 | PAR_RESO_2 | DTYPE_0B127 | `&voiceArray[1].filter.q` (TYPE_FLT) |
| 45 | PAR_RESO_3 | PAR_RESO_3 | DTYPE_0B127 | `&voiceArray[2].filter.q` (TYPE_FLT) |
| 46 | PAR_RESO_4 | PAR_RESO_4 | DTYPE_0B127 | `&snareVoice.filter.q` (TYPE_FLT) |
| 47 | PAR_RESO_5 | PAR_RESO_5 | DTYPE_0B127 | `&cymbalVoice.filter.q` (TYPE_FLT) |
| 48 | PAR_RESO_6 | PAR_RESO_6 | DTYPE_0B127 | `&hatVoice.filter.q` (TYPE_FLT) |
| 49 | PAR_VELOA1 | PAR_VELOA1 | DTYPE_0B127 | `&voiceArray[0].oscVolEg.attack` (TYPE_FLT) |
| 50 | PAR_VELOD1 | PAR_VELOD1 | DTYPE_0B127 | `&voiceArray[0].oscVolEg.decay` (TYPE_FLT) |
| 51 | PAR_VELOA2 | PAR_VELOA2 | DTYPE_0B127 | `&voiceArray[1].oscVolEg.attack` (TYPE_FLT) |
| 52 | PAR_VELOD2 | PAR_VELOD2 | DTYPE_0B127 | `&voiceArray[1].oscVolEg.decay` (TYPE_FLT) |
| 53 | PAR_VELOA3 | PAR_VELOA3 | DTYPE_0B127 | `&voiceArray[2].oscVolEg.attack` (TYPE_FLT) |
| 54 | PAR_VELOD3 | PAR_VELOD3 | DTYPE_0B127 | `&voiceArray[2].oscVolEg.decay` (TYPE_FLT) |
| 55 | PAR_VELOA4 | PAR_VELOA4 | DTYPE_0B127 | `&snareVoice.oscVolEg.attack` (TYPE_FLT) |
| 56 | PAR_VELOD4 | PAR_VELOD4 | DTYPE_0B127 | `&snareVoice.oscVolEg.decay` (TYPE_FLT) |
| 57 | PAR_VELOA5 | PAR_VELOA5 | DTYPE_0B127 | `&cymbalVoice.oscVolEg.attack` (TYPE_FLT) |
| 58 | PAR_VELOD5 | PAR_VELOD5 | DTYPE_0B127 | `&cymbalVoice.oscVolEg.decay` (TYPE_FLT) |
| 59 | PAR_VELOA6 | PAR_VELOA6 | DTYPE_0B127 | `&hatVoice.oscVolEg.attack` (TYPE_FLT) |
| 60 | PAR_VELOD6_CLOSED | PAR_VELOD6_CLOSED | DTYPE_0B127 | `&hatVoice.decayClosed` (TYPE_FLT) |
| 61 | PAR_VELOD6_OPEN | PAR_VELOD6_OPEN | DTYPE_0B127 | `&hatVoice.decayOpen` (TYPE_FLT) |
| 62 | PAR_VOL_SLOPE1 | PAR_VOL_SLOPE1 | DTYPE_0B127 | `&voiceArray[0].oscVolEg.slope` (TYPE_FLT) |
| 63 | PAR_VOL_SLOPE2 | PAR_VOL_SLOPE2 | DTYPE_0B127 | `&voiceArray[1].oscVolEg.slope` (TYPE_FLT) |
| 64 | PAR_VOL_SLOPE3 | PAR_VOL_SLOPE3 | DTYPE_0B127 | `&voiceArray[2].oscVolEg.slope` (TYPE_FLT) |
| 65 | PAR_VOL_SLOPE4 | PAR_VOL_SLOPE4 | DTYPE_0B127 | `&snareVoice.oscVolEg.slope` (TYPE_FLT) |
| 66 | PAR_VOL_SLOPE5 | PAR_VOL_SLOPE5 | DTYPE_0B127 | `&cymbalVoice.oscVolEg.slope` (TYPE_FLT) |
| 67 | PAR_VOL_SLOPE6 | PAR_VOL_SLOPE6 | DTYPE_0B127 | `&hatVoice.oscVolEg.slope` (TYPE_FLT) |
| 68 | PAR_REPEAT4 | PAR_REPEAT4 | DTYPE_0B127 | `&snareVoice.oscVolEg.repeat` (TYPE_UINT8) |
| 69 | PAR_REPEAT5 | PAR_REPEAT5 | DTYPE_0B127 | `&cymbalVoice.oscVolEg.repeat` (TYPE_UINT8) |
| 70 | PAR_MOD_EG1 | PAR_MOD_EG1 | DTYPE_0B127 | `&voiceArray[0].oscPitchEg.decay` (TYPE_FLT) |
| 71 | PAR_MOD_EG2 | PAR_MOD_EG2 | DTYPE_0B127 | `&voiceArray[1].oscPitchEg.decay` (TYPE_FLT) |
| 72 | PAR_MOD_EG3 | PAR_MOD_EG3 | DTYPE_0B127 | `&voiceArray[2].oscPitchEg.decay` (TYPE_FLT) |
| 73 | PAR_MOD_EG4 | PAR_MOD_EG4 | DTYPE_0B127 | `&snareVoice.oscPitchEg.decay` (TYPE_FLT) |
| 74 | PAR_MODAMNT1 | PAR_MODAMNT1 | DTYPE_0B127 | `&voiceArray[0].egPitchModAmount` (TYPE_FLT) |
| 75 | PAR_MODAMNT2 | PAR_MODAMNT2 | DTYPE_0B127 | `&voiceArray[1].egPitchModAmount` (TYPE_FLT) |
| 76 | PAR_MODAMNT3 | PAR_MODAMNT3 | DTYPE_0B127 | `&voiceArray[2].egPitchModAmount` (TYPE_FLT) |
| 77 | PAR_MODAMNT4 | PAR_MODAMNT4 | DTYPE_0B127 | `&snareVoice.egPitchModAmount` (TYPE_FLT) |
| 78 | PAR_PITCH_SLOPE1 | PAR_PITCH_SLOPE1 | DTYPE_0B127 | `&voiceArray[0].oscPitchEg.slope` (TYPE_FLT) |
| 79 | PAR_PITCH_SLOPE2 | PAR_PITCH_SLOPE2 | DTYPE_0B127 | `&voiceArray[1].oscPitchEg.slope` (TYPE_FLT) |
| 80 | PAR_PITCH_SLOPE3 | PAR_PITCH_SLOPE3 | DTYPE_0B127 | `&voiceArray[2].oscPitchEg.slope` (TYPE_FLT) |
| 81 | PAR_PITCH_SLOPE4 | PAR_PITCH_SLOPE4 | DTYPE_0B127 | `&snareVoice.oscPitchEg.slope` (TYPE_FLT) |
| 82 | PAR_FMAMNT1 | PAR_FMAMNT1 | DTYPE_0B127 | `&voiceArray[0].fmModAmount` (TYPE_FLT) |
| 83 | PAR_FM_FREQ1 | PAR_FM_FREQ1 | DTYPE_0B127 | `&voiceArray[0].modOsc.modNodeValue` (TYPE_SPECIAL_F) |
| 84 | PAR_FMAMNT2 | PAR_FMAMNT2 | DTYPE_0B127 | `&voiceArray[1].fmModAmount` (TYPE_FLT) |
| 85 | PAR_FM_FREQ2 | PAR_FM_FREQ2 | DTYPE_0B127 | `&voiceArray[1].modOsc.modNodeValue` (TYPE_SPECIAL_F) |
| 86 | PAR_FMAMNT3 | PAR_FMAMNT3 | DTYPE_0B127 | `&voiceArray[2].fmModAmount` (TYPE_FLT) |
| 87 | PAR_FM_FREQ3 | PAR_FM_FREQ3 | DTYPE_0B127 | `&voiceArray[2].modOsc.modNodeValue` (TYPE_SPECIAL_F) |
| 88 | PAR_VOL1 | PAR_VOL1 | DTYPE_0B127 | `&voiceArray[0].vol` (TYPE_FLT) |
| 89 | PAR_VOL2 | PAR_VOL2 | DTYPE_0B127 | `&voiceArray[1].vol` (TYPE_FLT) |
| 90 | PAR_VOL3 | PAR_VOL3 | DTYPE_0B127 | `&voiceArray[2].vol` (TYPE_FLT) |
| 91 | PAR_VOL4 | PAR_VOL4 | DTYPE_0B127 | `&snareVoice.vol` (TYPE_FLT) |
| 92 | PAR_VOL5 | PAR_VOL5 | DTYPE_0B127 | `&cymbalVoice.vol` (TYPE_FLT) |
| 93 | PAR_VOL6 | PAR_VOL6 | DTYPE_0B127 | `&hatVoice.vol` (TYPE_FLT) |
| 94 | PAR_PAN1 | PAR_PAN1 | DTYPE_PM63 | `&voiceArray[0].pan` (TYPE_UINT8) |
| 95 | PAR_PAN2 | PAR_PAN2 | DTYPE_PM63 | `&voiceArray[1].pan` (TYPE_UINT8) |
| 96 | PAR_PAN3 | PAR_PAN3 | DTYPE_PM63 | `&voiceArray[2].pan` (TYPE_UINT8) |
| 97 | PAR_NRPN_FINE | NRPN_FINE | DTYPE_0B127 | — (NRPN fine data-entry slot) |
| 98 | PAR_NRPN_COARSE | NRPN_COARSE | DTYPE_0B127 | — (NRPN coarse data-entry slot) |
| 99 | PAR_PAN4 | PAR_PAN4 | DTYPE_PM63 | `&snareVoice.pan` (TYPE_UINT8) |
| 100 | PAR_PAN5 | PAR_PAN5 | DTYPE_PM63 | `&cymbalVoice.pan` (TYPE_UINT8) |
| 101 | PAR_PAN6 | PAR_PAN6 | DTYPE_PM63 | `&hatVoice.pan` (TYPE_UINT8) |
| 102 | PAR_DRIVE1 | PAR_DRIVE1 | DTYPE_0B127 | `&voiceArray[0].distortion.shape` (TYPE_FLT) |
| 103 | PAR_DRIVE2 | PAR_DRIVE2 | DTYPE_0B127 | `&voiceArray[1].distortion.shape` (TYPE_FLT) |
| 104 | PAR_DRIVE3 | PAR_DRIVE3 | DTYPE_0B127 | `&voiceArray[2].distortion.shape` (TYPE_FLT) |
| 105 | PAR_SNARE_DISTORTION | PAR_SNARE_DISTORTION | DTYPE_0B127 | `&snareVoice.distortion.shape` (TYPE_FLT) |
| 106 | PAR_CYMBAL_DISTORTION | PAR_CYMBAL_DISTORTION | DTYPE_0B127 | `&cymbalVoice.distortion.shape` (TYPE_FLT) |
| 107 | PAR_HAT_DISTORTION | PAR_HAT_DISTORTION | DTYPE_0B127 | `&hatVoice.distortion.shape` (TYPE_FLT) |
| 108 | PAR_VOICE_DECIMATION1 | PAR_VOICE_DECIMATION1 | DTYPE_0B127 | `&mixer_decimation_rate[0]` (TYPE_FLT) |
| 109 | PAR_VOICE_DECIMATION2 | PAR_VOICE_DECIMATION2 | DTYPE_0B127 | `&mixer_decimation_rate[1]` (TYPE_FLT) |
| 110 | PAR_VOICE_DECIMATION3 | PAR_VOICE_DECIMATION3 | DTYPE_0B127 | `&mixer_decimation_rate[2]` (TYPE_FLT) |
| 111 | PAR_VOICE_DECIMATION4 | PAR_VOICE_DECIMATION4 | DTYPE_0B127 | `&mixer_decimation_rate[3]` (TYPE_FLT) |
| 112 | PAR_VOICE_DECIMATION5 | PAR_VOICE_DECIMATION5 | DTYPE_0B127 | `&mixer_decimation_rate[4]` (TYPE_FLT) |
| 113 | PAR_VOICE_DECIMATION6 | PAR_VOICE_DECIMATION6 | DTYPE_0B127 | `&mixer_decimation_rate[5]` (TYPE_FLT) |
| 114 | PAR_VOICE_DECIMATION_ALL | PAR_VOICE_DECIMATION_ALL | DTYPE_0B127 | `&mixer_decimation_rate[6]` (TYPE_FLT) |
| 115 | PAR_FREQ_LFO1 | PAR_FREQ_LFO1 | DTYPE_0B127 | `&voiceArray[0].lfo.modNodeValue` (TYPE_SPECIAL_F) |
| 116 | PAR_FREQ_LFO2 | PAR_FREQ_LFO2 | DTYPE_0B127 | `&voiceArray[1].lfo.modNodeValue` (TYPE_SPECIAL_F) |
| 117 | PAR_FREQ_LFO3 | PAR_FREQ_LFO3 | DTYPE_0B127 | `&voiceArray[2].lfo.modNodeValue` (TYPE_SPECIAL_F) |
| 118 | PAR_FREQ_LFO4 | PAR_FREQ_LFO4 | DTYPE_0B127 | `&snareVoice.lfo.modNodeValue` (TYPE_SPECIAL_F) |
| 119 | PAR_FREQ_LFO5 | PAR_FREQ_LFO5 | DTYPE_0B127 | `&cymbalVoice.lfo.modNodeValue` (TYPE_SPECIAL_F) |
| 120 | PAR_FREQ_LFO6 | PAR_FREQ_LFO6 | DTYPE_0B127 | `&hatVoice.lfo.modNodeValue` (TYPE_SPECIAL_F) |
| 121 | PAR_AMOUNT_LFO1 | PAR_AMOUNT_LFO1 | DTYPE_0B127 | `&voiceArray[0].lfo.modTarget.amount` (TYPE_FLT) |
| 122 | PAR_AMOUNT_LFO2 | PAR_AMOUNT_LFO2 | DTYPE_0B127 | `&voiceArray[1].lfo.modTarget.amount` (TYPE_FLT) |
| 123 | PAR_AMOUNT_LFO3 | PAR_AMOUNT_LFO3 | DTYPE_0B127 | `&voiceArray[2].lfo.modTarget.amount` (TYPE_FLT) |
| 124 | PAR_AMOUNT_LFO4 | PAR_AMOUNT_LFO4 | DTYPE_0B127 | `&snareVoice.lfo.modTarget.amount` (TYPE_FLT) |
| 125 | PAR_AMOUNT_LFO5 | PAR_AMOUNT_LFO5 | DTYPE_0B127 | `&cymbalVoice.lfo.modTarget.amount` (TYPE_FLT) |
| 126 | PAR_AMOUNT_LFO6 | PAR_AMOUNT_LFO6 | DTYPE_0B127 | `&hatVoice.lfo.modTarget.amount` (TYPE_FLT) |
| 127 | PAR_RESERVED4 | PAR_BANK_CHANGE | DTYPE_0B127 | — (AVR bank-change / STM32 reserved slot) |
| 128 | PAR_FILTER_DRIVE_1 | PAR_FILTER_DRIVE_1 | DTYPE_0B127 | `&voiceArray[0].filter.drive` (TYPE_FLT) |
| 129 | PAR_FILTER_DRIVE_2 | PAR_FILTER_DRIVE_2 | DTYPE_0B127 | `&voiceArray[1].filter.drive` (TYPE_FLT) |
| 130 | PAR_FILTER_DRIVE_3 | PAR_FILTER_DRIVE_3 | DTYPE_0B127 | `&voiceArray[2].filter.drive` (TYPE_FLT) |
| 131 | PAR_FILTER_DRIVE_4 | PAR_FILTER_DRIVE_4 | DTYPE_0B127 | `&snareVoice.filter.drive` (TYPE_FLT) |
| 132 | PAR_FILTER_DRIVE_5 | PAR_FILTER_DRIVE_5 | DTYPE_0B127 | `&cymbalVoice.filter.drive` (TYPE_FLT) |
| 133 | PAR_FILTER_DRIVE_6 | PAR_FILTER_DRIVE_6 | DTYPE_0B127 | `&hatVoice.filter.drive` (TYPE_FLT) |
| 134 | PAR_MIX_MOD_1 | PAR_MIX_MOD_1 | DTYPE_MIX_FM | `&voiceArray[0].mixOscs` (TYPE_UINT8) |
| 135 | PAR_MIX_MOD_2 | PAR_MIX_MOD_2 | DTYPE_MIX_FM | `&voiceArray[1].mixOscs` (TYPE_UINT8) |
| 136 | PAR_MIX_MOD_3 | PAR_MIX_MOD_3 | DTYPE_MIX_FM | `&voiceArray[2].mixOscs` (TYPE_UINT8) |
| 137 | PAR_VOLUME_MOD_ON_OFF1 | PAR_VOLUME_MOD_ON_OFF1 | DTYPE_ON_OFF | `&voiceArray[0].volumeMod` (TYPE_UINT8) |
| 138 | PAR_VOLUME_MOD_ON_OFF2 | PAR_VOLUME_MOD_ON_OFF2 | DTYPE_ON_OFF | `&voiceArray[1].volumeMod` (TYPE_UINT8) |
| 139 | PAR_VOLUME_MOD_ON_OFF3 | PAR_VOLUME_MOD_ON_OFF3 | DTYPE_ON_OFF | `&voiceArray[2].volumeMod` (TYPE_UINT8) |
| 140 | PAR_VOLUME_MOD_ON_OFF4 | PAR_VOLUME_MOD_ON_OFF4 | DTYPE_ON_OFF | `&snareVoice.volumeMod` (TYPE_UINT8) |
| 141 | PAR_VOLUME_MOD_ON_OFF5 | PAR_VOLUME_MOD_ON_OFF5 | DTYPE_ON_OFF | `&cymbalVoice.volumeMod` (TYPE_UINT8) |
| 142 | PAR_VOLUME_MOD_ON_OFF6 | PAR_VOLUME_MOD_ON_OFF6 | DTYPE_ON_OFF | `&hatVoice.volumeMod` (TYPE_UINT8) |
| 143 | PAR_VELO_MOD_AMT_1 | PAR_VELO_MOD_AMT_1 | DTYPE_0B127 | `&velocityModulators[0].amount` (TYPE_FLT) |
| 144 | PAR_VELO_MOD_AMT_2 | PAR_VELO_MOD_AMT_2 | DTYPE_0B127 | `&velocityModulators[1].amount` (TYPE_FLT) |
| 145 | PAR_VELO_MOD_AMT_3 | PAR_VELO_MOD_AMT_3 | DTYPE_0B127 | `&velocityModulators[2].amount` (TYPE_FLT) |
| 146 | PAR_VELO_MOD_AMT_4 | PAR_VELO_MOD_AMT_4 | DTYPE_0B127 | `&velocityModulators[3].amount` (TYPE_FLT) |
| 147 | PAR_VELO_MOD_AMT_5 | PAR_VELO_MOD_AMT_5 | DTYPE_0B127 | `&velocityModulators[4].amount` (TYPE_FLT) |
| 148 | PAR_VELO_MOD_AMT_6 | PAR_VELO_MOD_AMT_6 | DTYPE_0B127 | `&velocityModulators[5].amount` (TYPE_FLT) |
| 149 | PAR_VEL_DEST_1 | PAR_VEL_DEST_1 | DTYPE_TARGET_SELECTION_VELO | `&velocityModulators[0].destination` (TYPE_UINT8) |
| 150 | PAR_VEL_DEST_2 | PAR_VEL_DEST_2 | DTYPE_TARGET_SELECTION_VELO | `&velocityModulators[1].destination` (TYPE_UINT8) |
| 151 | PAR_VEL_DEST_3 | PAR_VEL_DEST_3 | DTYPE_TARGET_SELECTION_VELO | `&velocityModulators[2].destination` (TYPE_UINT8) |
| 152 | PAR_VEL_DEST_4 | PAR_VEL_DEST_4 | DTYPE_TARGET_SELECTION_VELO | `&velocityModulators[3].destination` (TYPE_UINT8) |
| 153 | PAR_VEL_DEST_5 | PAR_VEL_DEST_5 | DTYPE_TARGET_SELECTION_VELO | `&velocityModulators[4].destination` (TYPE_UINT8) |
| 154 | PAR_VEL_DEST_6 | PAR_VEL_DEST_6 | DTYPE_TARGET_SELECTION_VELO | `&velocityModulators[5].destination` (TYPE_UINT8) |
| 155 | PAR_WAVE_LFO1 | PAR_WAVE_LFO1 | DTYPE_MENU | (MENU_LFO_WAVES<<4) | `&voiceArray[0].lfo.waveform` (TYPE_UINT8) |
| 156 | PAR_WAVE_LFO2 | PAR_WAVE_LFO2 | DTYPE_MENU | (MENU_LFO_WAVES<<4) | `&voiceArray[1].lfo.waveform` (TYPE_UINT8) |
| 157 | PAR_WAVE_LFO3 | PAR_WAVE_LFO3 | DTYPE_MENU | (MENU_LFO_WAVES<<4) | `&voiceArray[2].lfo.waveform` (TYPE_UINT8) |
| 158 | PAR_WAVE_LFO4 | PAR_WAVE_LFO4 | DTYPE_MENU | (MENU_LFO_WAVES<<4) | `&snareVoice.lfo.waveform` (TYPE_UINT8) |
| 159 | PAR_WAVE_LFO5 | PAR_WAVE_LFO5 | DTYPE_MENU | (MENU_LFO_WAVES<<4) | `&cymbalVoice.lfo.waveform` (TYPE_UINT8) |
| 160 | PAR_WAVE_LFO6 | PAR_WAVE_LFO6 | DTYPE_MENU | (MENU_LFO_WAVES<<4) | `&hatVoice.lfo.waveform` (TYPE_UINT8) |
| 161 | PAR_VOICE_LFO1 | PAR_VOICE_LFO1 | DTYPE_VOICE_LFO | — (LFO voice/target selector; handled by dedicated modulation-target protocol) |
| 162 | PAR_VOICE_LFO2 | PAR_VOICE_LFO2 | DTYPE_VOICE_LFO | — (LFO voice/target selector; handled by dedicated modulation-target protocol) |
| 163 | PAR_VOICE_LFO3 | PAR_VOICE_LFO3 | DTYPE_VOICE_LFO | — (LFO voice/target selector; handled by dedicated modulation-target protocol) |
| 164 | PAR_VOICE_LFO4 | PAR_VOICE_LFO4 | DTYPE_VOICE_LFO | — (LFO voice/target selector; handled by dedicated modulation-target protocol) |
| 165 | PAR_VOICE_LFO5 | PAR_VOICE_LFO5 | DTYPE_VOICE_LFO | — (LFO voice/target selector; handled by dedicated modulation-target protocol) |
| 166 | PAR_VOICE_LFO6 | PAR_VOICE_LFO6 | DTYPE_VOICE_LFO | — (LFO voice/target selector; handled by dedicated modulation-target protocol) |
| 167 | PAR_TARGET_LFO1 | PAR_TARGET_LFO1 | DTYPE_TARGET_SELECTION_LFO | — (LFO voice/target selector; handled by dedicated modulation-target protocol) |
| 168 | PAR_TARGET_LFO2 | PAR_TARGET_LFO2 | DTYPE_TARGET_SELECTION_LFO | — (LFO voice/target selector; handled by dedicated modulation-target protocol) |
| 169 | PAR_TARGET_LFO3 | PAR_TARGET_LFO3 | DTYPE_TARGET_SELECTION_LFO | — (LFO voice/target selector; handled by dedicated modulation-target protocol) |
| 170 | PAR_TARGET_LFO4 | PAR_TARGET_LFO4 | DTYPE_TARGET_SELECTION_LFO | — (LFO voice/target selector; handled by dedicated modulation-target protocol) |
| 171 | PAR_TARGET_LFO5 | PAR_TARGET_LFO5 | DTYPE_TARGET_SELECTION_LFO | — (LFO voice/target selector; handled by dedicated modulation-target protocol) |
| 172 | PAR_TARGET_LFO6 | PAR_TARGET_LFO6 | DTYPE_TARGET_SELECTION_LFO | — (LFO voice/target selector; handled by dedicated modulation-target protocol) |
| 173 | PAR_RETRIGGER_LFO1 | PAR_RETRIGGER_LFO1 | DTYPE_MENU | (MENU_RETRIGGER<<4) | `&voiceArray[0].lfo.retrigger` (TYPE_UINT8) |
| 174 | PAR_RETRIGGER_LFO2 | PAR_RETRIGGER_LFO2 | DTYPE_MENU | (MENU_RETRIGGER<<4) | `&voiceArray[1].lfo.retrigger` (TYPE_UINT8) |
| 175 | PAR_RETRIGGER_LFO3 | PAR_RETRIGGER_LFO3 | DTYPE_MENU | (MENU_RETRIGGER<<4) | `&voiceArray[2].lfo.retrigger` (TYPE_UINT8) |
| 176 | PAR_RETRIGGER_LFO4 | PAR_RETRIGGER_LFO4 | DTYPE_MENU | (MENU_RETRIGGER<<4) | `&snareVoice.lfo.retrigger` (TYPE_UINT8) |
| 177 | PAR_RETRIGGER_LFO5 | PAR_RETRIGGER_LFO5 | DTYPE_MENU | (MENU_RETRIGGER<<4) | `&cymbalVoice.lfo.retrigger` (TYPE_UINT8) |
| 178 | PAR_RETRIGGER_LFO6 | PAR_RETRIGGER_LFO6 | DTYPE_MENU | (MENU_RETRIGGER<<4) | `&hatVoice.lfo.retrigger` (TYPE_UINT8) |
| 179 | PAR_SYNC_LFO1 | PAR_SYNC_LFO1 | DTYPE_MENU | (MENU_SYNC_RATES<<4) | `&voiceArray[0].lfo.sync` (TYPE_UINT8) |
| 180 | PAR_SYNC_LFO2 | PAR_SYNC_LFO2 | DTYPE_MENU | (MENU_SYNC_RATES<<4) | `&voiceArray[1].lfo.sync` (TYPE_UINT8) |
| 181 | PAR_SYNC_LFO3 | PAR_SYNC_LFO3 | DTYPE_MENU | (MENU_SYNC_RATES<<4) | `&voiceArray[2].lfo.sync` (TYPE_UINT8) |
| 182 | PAR_SYNC_LFO4 | PAR_SYNC_LFO4 | DTYPE_MENU | (MENU_SYNC_RATES<<4) | `&snareVoice.lfo.sync` (TYPE_UINT8) |
| 183 | PAR_SYNC_LFO5 | PAR_SYNC_LFO5 | DTYPE_MENU | (MENU_SYNC_RATES<<4) | `&cymbalVoice.lfo.sync` (TYPE_UINT8) |
| 184 | PAR_SYNC_LFO6 | PAR_SYNC_LFO6 | DTYPE_MENU | (MENU_SYNC_RATES<<4) | `&hatVoice.lfo.sync` (TYPE_UINT8) |
| 185 | PAR_OFFSET_LFO1 | PAR_OFFSET_LFO1 | DTYPE_0B127 | `&voiceArray[0].lfo.phaseOffset` (TYPE_UINT32) |
| 186 | PAR_OFFSET_LFO2 | PAR_OFFSET_LFO2 | DTYPE_0B127 | `&voiceArray[1].lfo.phaseOffset` (TYPE_UINT32) |
| 187 | PAR_OFFSET_LFO3 | PAR_OFFSET_LFO3 | DTYPE_0B127 | `&voiceArray[2].lfo.phaseOffset` (TYPE_UINT32) |
| 188 | PAR_OFFSET_LFO4 | PAR_OFFSET_LFO4 | DTYPE_0B127 | `&snareVoice.lfo.phaseOffset` (TYPE_UINT32) |
| 189 | PAR_OFFSET_LFO5 | PAR_OFFSET_LFO5 | DTYPE_0B127 | `&cymbalVoice.lfo.phaseOffset` (TYPE_UINT32) |
| 190 | PAR_OFFSET_LFO6 | PAR_OFFSET_LFO6 | DTYPE_0B127 | `&hatVoice.lfo.phaseOffset` (TYPE_UINT32) |
| 191 | PAR_FILTER_TYPE_1 | PAR_FILTER_TYPE_1 | DTYPE_MENU | (MENU_FILTER<<4) | `&voiceArray[0].filterType` (TYPE_UINT8) |
| 192 | PAR_FILTER_TYPE_2 | PAR_FILTER_TYPE_2 | DTYPE_MENU | (MENU_FILTER<<4) | `&voiceArray[1].filterType` (TYPE_UINT8) |
| 193 | PAR_FILTER_TYPE_3 | PAR_FILTER_TYPE_3 | DTYPE_MENU | (MENU_FILTER<<4) | `&voiceArray[2].filterType` (TYPE_UINT8) |
| 194 | PAR_FILTER_TYPE_4 | PAR_FILTER_TYPE_4 | DTYPE_MENU | (MENU_FILTER<<4) | `&snareVoice.filterType` (TYPE_UINT8) |
| 195 | PAR_FILTER_TYPE_5 | PAR_FILTER_TYPE_5 | DTYPE_MENU | (MENU_FILTER<<4) | `&cymbalVoice.filterType` (TYPE_UINT8) |
| 196 | PAR_FILTER_TYPE_6 | PAR_FILTER_TYPE_6 | DTYPE_MENU | (MENU_FILTER<<4) | `&hatVoice.filterType` (TYPE_UINT8) |
| 197 | PAR_TRANS1_VOL | PAR_TRANS1_VOL | DTYPE_0B127 | `&voiceArray[0].transGen.volume` (TYPE_FLT) |
| 198 | PAR_TRANS2_VOL | PAR_TRANS2_VOL | DTYPE_0B127 | `&voiceArray[1].transGen.volume` (TYPE_FLT) |
| 199 | PAR_TRANS3_VOL | PAR_TRANS3_VOL | DTYPE_0B127 | `&voiceArray[2].transGen.volume` (TYPE_FLT) |
| 200 | PAR_TRANS4_VOL | PAR_TRANS4_VOL | DTYPE_0B127 | `&snareVoice.transGen.volume` (TYPE_FLT) |
| 201 | PAR_TRANS5_VOL | PAR_TRANS5_VOL | DTYPE_0B127 | `&cymbalVoice.transGen.volume` (TYPE_FLT) |
| 202 | PAR_TRANS6_VOL | PAR_TRANS6_VOL | DTYPE_0B127 | `&hatVoice.transGen.volume` (TYPE_FLT) |
| 203 | PAR_TRANS1_WAVE | PAR_TRANS1_WAVE | DTYPE_MENU | (MENU_TRANS<<4) | `&voiceArray[0].transGen.waveform` (TYPE_UINT8) |
| 204 | PAR_TRANS2_WAVE | PAR_TRANS2_WAVE | DTYPE_MENU | (MENU_TRANS<<4) | `&voiceArray[1].transGen.waveform` (TYPE_UINT8) |
| 205 | PAR_TRANS3_WAVE | PAR_TRANS3_WAVE | DTYPE_MENU | (MENU_TRANS<<4) | `&voiceArray[2].transGen.waveform` (TYPE_UINT8) |
| 206 | PAR_TRANS4_WAVE | PAR_TRANS4_WAVE | DTYPE_MENU | (MENU_TRANS<<4) | `&snareVoice.transGen.waveform` (TYPE_UINT8) |
| 207 | PAR_TRANS5_WAVE | PAR_TRANS5_WAVE | DTYPE_MENU | (MENU_TRANS<<4) | `&cymbalVoice.transGen.waveform` (TYPE_UINT8) |
| 208 | PAR_TRANS6_WAVE | PAR_TRANS6_WAVE | DTYPE_MENU | (MENU_TRANS<<4) | `&hatVoice.transGen.waveform` (TYPE_UINT8) |
| 209 | PAR_TRANS1_FREQ | PAR_TRANS1_FREQ | DTYPE_0B127 | `&voiceArray[0].transGen.pitch` (TYPE_FLT) |
| 210 | PAR_TRANS2_FREQ | PAR_TRANS2_FREQ | DTYPE_0B127 | `&voiceArray[1].transGen.pitch` (TYPE_FLT) |
| 211 | PAR_TRANS3_FREQ | PAR_TRANS3_FREQ | DTYPE_0B127 | `&voiceArray[2].transGen.pitch` (TYPE_FLT) |
| 212 | PAR_TRANS4_FREQ | PAR_TRANS4_FREQ | DTYPE_0B127 | `&snareVoice.transGen.pitch` (TYPE_FLT) |
| 213 | PAR_TRANS5_FREQ | PAR_TRANS5_FREQ | DTYPE_0B127 | `&cymbalVoice.transGen.pitch` (TYPE_FLT) |
| 214 | PAR_TRANS6_FREQ | PAR_TRANS6_FREQ | DTYPE_0B127 | `&hatVoice.transGen.pitch` (TYPE_FLT) |
| 215 | PAR_AUDIO_OUT1 | PAR_AUDIO_OUT1 | DTYPE_MENU | (MENU_AUDIO_OUT<<4) | `&mixer_audioRouting[0]` (TYPE_UINT8) |
| 216 | PAR_AUDIO_OUT2 | PAR_AUDIO_OUT2 | DTYPE_MENU | (MENU_AUDIO_OUT<<4) | `&mixer_audioRouting[1]` (TYPE_UINT8) |
| 217 | PAR_AUDIO_OUT3 | PAR_AUDIO_OUT3 | DTYPE_MENU | (MENU_AUDIO_OUT<<4) | `&mixer_audioRouting[2]` (TYPE_UINT8) |
| 218 | PAR_AUDIO_OUT4 | PAR_AUDIO_OUT4 | DTYPE_MENU | (MENU_AUDIO_OUT<<4) | `&mixer_audioRouting[3]` (TYPE_UINT8) |
| 219 | PAR_AUDIO_OUT5 | PAR_AUDIO_OUT5 | DTYPE_MENU | (MENU_AUDIO_OUT<<4) | `&mixer_audioRouting[4]` (TYPE_UINT8) |
| 220 | PAR_AUDIO_OUT6 | PAR_AUDIO_OUT6 | DTYPE_MENU | (MENU_AUDIO_OUT<<4) | `&mixer_audioRouting[5]` (TYPE_UINT8) |
| 221 | PAR_MIDI_NOTE1 | PAR_MIDI_NOTE1 | DTYPE_NOTE_NAME | `&midi_NoteOverride[0]` (TYPE_UINT8) |
| 222 | PAR_MIDI_NOTE2 | PAR_MIDI_NOTE2 | DTYPE_NOTE_NAME | `&midi_NoteOverride[1]` (TYPE_UINT8) |
| 223 | PAR_MIDI_NOTE3 | PAR_MIDI_NOTE3 | DTYPE_NOTE_NAME | `&midi_NoteOverride[2]` (TYPE_UINT8) |
| 224 | PAR_MIDI_NOTE4 | PAR_MIDI_NOTE4 | DTYPE_NOTE_NAME | `&midi_NoteOverride[3]` (TYPE_UINT8) |
| 225 | PAR_MIDI_NOTE5 | PAR_MIDI_NOTE5 | DTYPE_NOTE_NAME | `&midi_NoteOverride[4]` (TYPE_UINT8) |
| 226 | PAR_MIDI_NOTE6 | PAR_MIDI_NOTE6 | DTYPE_NOTE_NAME | `&midi_NoteOverride[5]` (TYPE_UINT8) |
| 227 | PAR_MIDI_NOTE7 | PAR_MIDI_NOTE7 | DTYPE_NOTE_NAME | `&midi_NoteOverride[6]` (TYPE_UINT8) |

## Pointer type semantics

| Type | Source meaning | Porting requirement |
|---|---|---|
| `TYPE_UINT8` | byte | Preserve enum/boolean/byte meaning; not every byte is a linear 0–127 control. |
| `TYPE_FLT` | float | Preserve the conversion performed in the MIDI handler before writing the DSP field. |
| `TYPE_SPECIAL_F` | float targeting `modNodeValue`, not an ordinary parameter | Preserve oscillator/modulation frequency-node semantics and baseline behavior. |
| `TYPE_UINT32` | 32-bit integer | Preserve phase-offset width and exact representation. |
| `TYPE_SPECIAL_P` | pan; generic setter case is empty | Pan is handled by voice-specific pan functions; do not replace with a generic setter. |
| `TYPE_SPECIAL_FILTER_F` | source comment says “not used apparently” | Verify all use sites before implementing. |

## Source-observed conversion families in `MidiParser.c`

- **Oscillator coarse/fine pitch:** the two CC values are assembled into the oscillator's 16-bit `midiFreq` (high and low byte paths), then `osc_recalcFreq()` runs. The `ParameterArray` `TYPE_SPECIAL_F` pointer is the modulation node value, not a substitute for this MIDI pitch encoding.
- **Waveforms and mode flags:** written as byte/enumeration values. Preserve each oscillator's waveform selector and each voice's distinct oscillator topology.
- **Filter cutoff:** normalized `value / 127`, then passed through `valueShaperF2F(..., FILTER_SHAPER)` and `SVF_directSetFilterValue()` (with the source's optional peak-filter branches retained where compiled).
- **Resonance:** normalized `value / 127` and passed to `SVF_setReso()`.
- **Amplitude attack/decay and pitch decay:** routed through `slopeEg2_setAttack()`, `slopeEg2_setDecay()`, `slopeEg2_calcDecay()`, or `DecayEg_setDecay()`; do not treat these as direct float writes.
- **Envelope slope:** dedicated `slopeEg2_setSlope()` / `DecayEg_setSlope()` calls.
- **Pitch modulation amount:** `calcPitchModAmount(value)`.
- **FM amount, voice volume, snare mix, LFO amount, velocity modulation amount, transient volume:** normalized by `value / 127.f`.
- **Snare noise frequency:** `value / 127.f * 22000`.
- **LFO frequency, sync and waveform:** dedicated `lfo_setFreq()`, `lfo_setSync()`, and waveform assignment paths.
- **Decimation:** `valueShaperI2F(value, -0.7f)`.
- **Distortion:** dedicated `setDistortionShape()`; filter drive uses `SVF_setDrive()` unless the source's `UNIT_GAIN_DRIVE` build option selects normalized linear gain.
- **Transient pitch (CC2):** `1.f + ((value / 33.9f) - 0.75f)`, approximately 0.25–4.0. Waveform uses `transient_setWaveform()`.
- **Filter type (CC2):** stored as `value + 1`; zero is reserved for filter-off.
- **LFO phase offset (CC2):** `value / 127.f * 0xffffffff`.
- **Pan:** handled by voice-specific pan functions (`setPan`, `Snare_setPan`, `Cymbal_setPan`, `HiHat_setPan`).
- **Audio routing and MIDI note overrides:** direct byte assignments, but these are control/routing data rather than synthesis DSP controls.

## Modulation target rules

- AVR `modTargets[]` stores real parameter IDs; `modTargetVoiceOffsets[6]` partitions valid target indices by voice. The UI stores an index into `modTargets[]`, then translates it to the real parameter ID for the STM32 message.
- `PAR_VOICE_LFO1..6` and `PAR_TARGET_LFO1..6` do not have ordinary `ParameterArray` pointers; the voice/target assignment travels through the dedicated LFO-target protocol.
- Velocity target assignment also travels through the dedicated protocol. Preserve the per-voice allowed target ranges and the target-gap remapping behavior.
- `modNode_originalValueChanged(paramNr)` is called after both ordinary CC and CC2 handling in the inspected source snapshot. The earlier suspected missing CC2 baseline update is **not** a confirmed bug.

## Remaining mapping work

1. Trace every special menu data type through encoder input, CC/CC2/NRPN output and the STM32 handler; verify exact displayed ranges and menu enumeration order.
2. Build a per-ID conversion table (input byte → DSP engineering value) with exact source formulas and defaults.
3. Cross-check modulation eligibility and pointer baselines against the six voice render paths.
4. Add deterministic tests for conversions, special protocol values and modulation target reassignment.

## Verified UI-to-DSP value encoding and transport

**Source basis:** original LXR v1 snapshot `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`, especially `front/LxrAvr/Menu/menu.h`, `front/LxrAvr/Menu/menu.c`, `front/LxrAvr/frontPanelParser.c`, and `mainboard/LxrStm32/src/MIDI/MidiParser.c`.

### Datatype codes and knob conversion

The low four bits of each `parameter_dtypes[]` entry select the datatype. For a physical knob sample `potValue` (0–255), the UI first computes `frac = potValue / 255.0`, then converts as follows:

| Datatype | Enum value | UI conversion from `frac` | Meaning / caution |
|---|---:|---|---|
| `DTYPE_0B255` | 0 | original 0–255 byte | Not used as a generic 7-bit sound control. |
| `DTYPE_0B127` | 1 | `(uint8_t)(127 * frac)` | 0–127. |
| `DTYPE_PM100` | 2 | No dedicated branch in this converter; falls through only if not handled elsewhere | Do not assume the comment alone defines a sound parameter's wire encoding. |
| `DTYPE_MENU` | 3 | `(uint8_t)(frac * (menuEntryCount - 1))` | Menu index; upper nibble of datatype selects menu. |
| `DTYPE_PM63` | 4 | `(uint8_t)(127 * frac)` | Wire byte remains 0–127; signed -63…+63 is a display interpretation, not a signed MIDI byte. |
| `DTYPE_1B16` | 5 | `1 + (uint8_t)(15 * frac)` | 1–16. |
| `DTYPE_ON_OFF` | 6 | `frac > 0.5` | Boolean 0/1. |
| `DTYPE_MIX_FM` | 7 | `frac > 0.5` | Boolean mode selector 0/1. |
| `DTYPE_TARGET_SELECTION_LFO` | 8 | Scaled into the selected voice's allowed `modTargets` range, with 0 reserved for off | Depends on current LFO target voice. |
| `DTYPE_TARGET_SELECTION_VELO` | 9 | Scaled into that voice's `modTargets` range, with 0 reserved for off | Per-voice velocity target list. |
| `DTYPE_VOICE_LFO` | 10 | `1 + (uint8_t)(5 * frac)` | 1-based voice selector, values 1–6. |
| `DTYPE_AUTOM_TARGET` | 11 | `(getNumModTargets() - 1) * frac` | Index into the complete automation target list. |
| `DTYPE_0b1` | 12 | `frac > 0.5` | Boolean. |
| `DTYPE_NOTE_NAME` | 13 | `(uint8_t)(127 * frac)` | 0–127 note byte; display converts it to a note name. |
| `DTYPE_0B15` | 14 | `(uint8_t)(15 * frac)` | 0–15. |

The `DTYPE_PM63` conversion deliberately does **not** subtract 63 before transmission. The UI uses a 0–127 byte and applies signed interpretation for display. Keep that byte representation intact in the port.

### Sound parameter transport

- The front panel sends sound parameters below ID 128 through its ordinary CC path and IDs 128–227 through CC2. The Cortex-side parser resolves the ordinary CC parameter as `msg.data1 - 1` and CC2 as `msg.data1 + 128`; preserve the existing front-panel framing/offset layer rather than assuming raw parameter IDs are literal MIDI CC numbers.
- CC coarse/fine pitch is not a float write. The two 7-bit data bytes are assembled into the oscillator's 16-bit `midiFreq`, then `osc_recalcFreq()` is called. This applies to the six main oscillators and the FM/modulator oscillators where their dedicated handlers exist.
- NRPN coarse and fine messages assemble a 14-bit parameter number. Data Entry invokes the NRPN handler, which routes the selected parameter through the CC2 handling path. The front-panel parser likewise resolves its NRPN parameter as `128 + nrpnNumber`. Keep this behavior separate from ordinary CC1 parameters.
- The ordinary `ParameterArray` is a storage/pointer map for modulation and generic parameter access; it is not the complete setter. Dedicated MIDI handler branches must remain authoritative for filters, envelopes, pitch, LFO, pan, distortion, transient generators and routing.

### Special modulation-target protocol

- The AVR stores selected targets as indices into `modTargets[]`, not as raw sound parameter IDs. It converts the selected entry to the real parameter ID before sending it to the DSP.
- Velocity target changes use the dedicated `CC_VELO_TARGET` message; LFO target/voice changes use `CC_LFO_TARGET`. These are not ordinary CC/CC2 writes.
- For these target messages, the AVR packs the modulator index into the upper byte's bits above bit 0 and places the target parameter's high bit in upper-byte bit 0; the lower seven bits of the target parameter ID are sent as the lower byte. Preserve this packing exactly.
- Changing an LFO target voice attempts to preserve the same logical target category using `getModTargetGapIndex()` and `getModTargetIdxFromGapIdx()`. If the new voice does not support that target at the corresponding gap, the selection becomes off. Do not replace this with a simple index copy.
- The source's per-voice target ranges are 2–35, 36–69, 70–103, 104–136, 137–170 and 171–204. Index 0 is the off/none entry; index 1 is the global sample-rate/decimation target.

### CC2-specific engineering conversions reconfirmed

- Transient volume: `value / 127.f`; transient pitch: `1.f + ((value / 33.9f) - 0.75f)`; waveform via `transient_setWaveform()`.
- Filter type: stored as `value + 1`; zero is reserved for filter-off.
- Filter drive: `SVF_setDrive(filter, value)`, unless `UNIT_GAIN_DRIVE` selects `value / 127.f`.
- LFO retrigger is a byte assignment; LFO sync uses `lfo_setSync()`; phase offset maps 0–127 to the full 32-bit phase range.
- Audio output routing and MIDI note override are byte fields, not audio DSP parameter scalars.

### Verified limits of this pass

This pass establishes the UI's input-byte conversion and transport rules. It does **not** yet establish every parameter's factory default, every menu's complete entry labels, or all engineering-unit min/max values. Those must be read from the original preset/default initialization, menu tables and individual DSP setter implementations before being marked complete.

## Parameter defaults: three distinct layers (source-verified)

The original source does not define one universal per-ID default table in `parameter_dtypes[]`. There are three different initialization layers:

1. **Front-panel RAM defaults:** `menu_init()` clears the entire `parameter_values[NUM_PARAMS]` array to zero. It then sets sequencer/global UI defaults only: Euclid length 16, Euclid steps 16, Euclid rotation 0, roll 8, BPM 120.
2. **Loaded kit values:** `preset_loadDrumset()` reads up to `END_OF_SOUND_PARAMETERS = 228` bytes from the selected kit file into the parameter array. If a kit file is shorter, the unread tail is explicitly zero-filled. The LFO/velocity target indices are then normalized and translated to their dedicated target messages.
3. **DSP C initializer values:** each voice initializer assigns internal starting values (for example, volume 0.8 and FM amounts 0.5). These are not necessarily the active values after the front panel loads a kit, because the loaded 228 parameter bytes are subsequently sent to the DSP.

If kit 0 cannot be loaded, the AVR code calls `preset_sendDrumsetParameters()` and sends the initial all-zero sound parameter array. Therefore do not label the voice C initializer values as the factory-kit defaults.

The inspected source snapshot contains a `firmware image/FIRMWARE.BIN` artifact but no checked-in kit `.snd` preset bank. Exact factory-kit byte values cannot be completed from the source files inspected so far. Keep per-ID defaults marked as **kit-dependent / not verified** until the original factory preset data is available.
