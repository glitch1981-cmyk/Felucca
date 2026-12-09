# LXR v1 parameter ID map — source-derived

**Source snapshot:** `SonicPotions/LXR` `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`  
**Files:** `mainboard/LxrStm32/src/MIDI/ParameterArray.h`, `mainboard/LxrStm32/src/MIDI/ParameterArray.c`, `front/LxrAvr/Parameters.h`.

## Findings

- `END_OF_SOUND_PARAMETERS = 228` on both STM32 and AVR. Sound IDs are **0–227**.
- The enum contains aliases. In particular, ID 1 is both `PAR_MOD_WHEEL` and `PAR_OSC_WAVE_DRUM1`; the actual DSP pointer is assigned through the latter alias to Drum 1's oscillator waveform. Counting only the first name would incorrectly mark ID 1 as unmapped.
- There are **211 ordinary DSP pointer/type bindings** and **17 IDs without an ordinary pointer**: 0, 5, 97, 98, 127, and 161–172.
- AVR and STM32 numeric IDs align across the full sound-parameter range. Four naming differences are intentional/structural: ID 5 (`NRPN_DATA_ENTRY_COARSE` vs `PAR_NRPN_DATA_ENTRY_COARSE`), ID 97 (`NRPN_FINE` vs `PAR_NRPN_FINE`), ID 98 (`NRPN_COARSE` vs `PAR_NRPN_COARSE`), and ID 127 (`PAR_BANK_CHANGE` vs `PAR_RESERVED4`).
- `TYPE_SPECIAL_F` is not a generic float parameter: it points to an oscillator/modulation frequency node value (`modNodeValue`) and must retain the special conversion/handling semantics.
- This table is the pointer/type layer only. UI ranges, scaling curves, special value conversions, MIDI/NRPN behavior, and modulation eligibility must be mapped separately before the port's parameter API is finalized.

## Complete sound ID table

| ID | STM32 enum name(s) | AVR enum name(s) | DSP pointer and type / handling |
|---:|---|---|---|
| 0 | PAR_NONE | PAR_NONE | — (PAR_NONE placeholder; no DSP pointer) |
| 1 | PAR_MOD_WHEEL / PAR_OSC_WAVE_DRUM1 | PAR_MOD_WHEEL / PAR_OSC_WAVE_DRUM1 | `&voiceArray[0].osc.waveform` (TYPE_UINT8, via PAR_OSC_WAVE_DRUM1) |
| 2 | PAR_OSC_WAVE_DRUM2 | PAR_OSC_WAVE_DRUM2 | `&voiceArray[1].osc.waveform` (TYPE_UINT8, via PAR_OSC_WAVE_DRUM2) |
| 3 | PAR_OSC_WAVE_DRUM3 | PAR_OSC_WAVE_DRUM3 | `&voiceArray[2].osc.waveform` (TYPE_UINT8, via PAR_OSC_WAVE_DRUM3) |
| 4 | PAR_OSC_WAVE_SNARE | PAR_OSC_WAVE_SNARE | `&snareVoice.osc.waveform` (TYPE_UINT8, via PAR_OSC_WAVE_SNARE) |
| 5 | PAR_NRPN_DATA_ENTRY_COARSE | NRPN_DATA_ENTRY_COARSE | — (NRPN coarse data-entry slot; no DSP pointer) |
| 6 | PAR_WAVE1_CYM | PAR_WAVE1_CYM | `&cymbalVoice.osc.waveform` (TYPE_UINT8, via PAR_WAVE1_CYM) |
| 7 | PAR_WAVE1_HH | PAR_WAVE1_HH | `&hatVoice.osc.waveform` (TYPE_UINT8, via PAR_WAVE1_HH) |
| 8 | PAR_COARSE1 | PAR_COARSE1 | `&voiceArray[0].osc.modNodeValue` (TYPE_SPECIAL_F, via PAR_COARSE1) |
| 9 | PAR_FINE1 | PAR_FINE1 | `&voiceArray[0].osc.modNodeValue` (TYPE_SPECIAL_F, via PAR_FINE1) |
| 10 | PAR_COARSE2 | PAR_COARSE2 | `&voiceArray[1].osc.modNodeValue` (TYPE_SPECIAL_F, via PAR_COARSE2) |
| 11 | PAR_FINE2 | PAR_FINE2 | `&voiceArray[1].osc.modNodeValue` (TYPE_SPECIAL_F, via PAR_FINE2) |
| 12 | PAR_COARSE3 | PAR_COARSE3 | `&voiceArray[2].osc.modNodeValue` (TYPE_SPECIAL_F, via PAR_COARSE3) |
| 13 | PAR_FINE3 | PAR_FINE3 | `&voiceArray[2].osc.modNodeValue` (TYPE_SPECIAL_F, via PAR_FINE3) |
| 14 | PAR_COARSE4 | PAR_COARSE4 | `&snareVoice.osc.modNodeValue` (TYPE_SPECIAL_F, via PAR_COARSE4) |
| 15 | PAR_FINE4 | PAR_FINE4 | `&snareVoice.osc.modNodeValue` (TYPE_SPECIAL_F, via PAR_FINE4) |
| 16 | PAR_COARSE5 | PAR_COARSE5 | `&cymbalVoice.osc.modNodeValue` (TYPE_SPECIAL_F, via PAR_COARSE5) |
| 17 | PAR_FINE5 | PAR_FINE5 | `&cymbalVoice.osc.modNodeValue` (TYPE_SPECIAL_F, via PAR_FINE5) |
| 18 | PAR_COARSE6 | PAR_COARSE6 | `&hatVoice.osc.modNodeValue` (TYPE_SPECIAL_F, via PAR_COARSE6) |
| 19 | PAR_FINE6 | PAR_FINE6 | `&hatVoice.osc.modNodeValue` (TYPE_SPECIAL_F, via PAR_FINE6) |
| 20 | PAR_MOD_WAVE_DRUM1 | PAR_MOD_WAVE_DRUM1 | `&voiceArray[0].modOsc.waveform` (TYPE_UINT8, via PAR_MOD_WAVE_DRUM1) |
| 21 | PAR_MOD_WAVE_DRUM2 | PAR_MOD_WAVE_DRUM2 | `&voiceArray[1].modOsc.waveform` (TYPE_UINT8, via PAR_MOD_WAVE_DRUM2) |
| 22 | PAR_MOD_WAVE_DRUM3 | PAR_MOD_WAVE_DRUM3 | `&voiceArray[2].modOsc.waveform` (TYPE_UINT8, via PAR_MOD_WAVE_DRUM3) |
| 23 | PAR_WAVE2_CYM | PAR_WAVE2_CYM | `&cymbalVoice.modOsc.waveform` (TYPE_UINT8, via PAR_WAVE2_CYM) |
| 24 | PAR_WAVE3_CYM | PAR_WAVE3_CYM | `&cymbalVoice.modOsc2.waveform` (TYPE_UINT8, via PAR_WAVE3_CYM) |
| 25 | PAR_WAVE2_HH | PAR_WAVE2_HH | `&hatVoice.modOsc.waveform` (TYPE_UINT8, via PAR_WAVE2_HH) |
| 26 | PAR_WAVE3_HH | PAR_WAVE3_HH | `&hatVoice.modOsc2.waveform` (TYPE_UINT8, via PAR_WAVE3_HH) |
| 27 | PAR_NOISE_FREQ1 | PAR_NOISE_FREQ1 | `&snareVoice.noiseOsc.modNodeValue` (TYPE_SPECIAL_F, via PAR_NOISE_FREQ1) |
| 28 | PAR_MIX1 | PAR_MIX1 | `&snareVoice.mix` (TYPE_FLT, via PAR_MIX1) |
| 29 | PAR_MOD_OSC_F1_CYM | PAR_MOD_OSC_F1_CYM | `&cymbalVoice.modOsc.modNodeValue` (TYPE_SPECIAL_F, via PAR_MOD_OSC_F1_CYM) |
| 30 | PAR_MOD_OSC_F2_CYM | PAR_MOD_OSC_F2_CYM | `&cymbalVoice.modOsc2.modNodeValue` (TYPE_SPECIAL_F, via PAR_MOD_OSC_F2_CYM) |
| 31 | PAR_MOD_OSC_GAIN1_CYM | PAR_MOD_OSC_GAIN1_CYM | `&cymbalVoice.fmModAmount1` (TYPE_FLT, via PAR_MOD_OSC_GAIN1_CYM) |
| 32 | PAR_MOD_OSC_GAIN2_CYM | PAR_MOD_OSC_GAIN2_CYM | `&cymbalVoice.fmModAmount2` (TYPE_FLT, via PAR_MOD_OSC_GAIN2_CYM) |
| 33 | PAR_MOD_OSC_F1 | PAR_MOD_OSC_F1 | `&hatVoice.modOsc.modNodeValue` (TYPE_SPECIAL_F, via PAR_MOD_OSC_F1) |
| 34 | PAR_MOD_OSC_F2 | PAR_MOD_OSC_F2 | `&hatVoice.modOsc2.modNodeValue` (TYPE_SPECIAL_F, via PAR_MOD_OSC_F2) |
| 35 | PAR_MOD_OSC_GAIN1 | PAR_MOD_OSC_GAIN1 | `&hatVoice.fmModAmount1` (TYPE_FLT, via PAR_MOD_OSC_GAIN1) |
| 36 | PAR_MOD_OSC_GAIN2 | PAR_MOD_OSC_GAIN2 | `&hatVoice.fmModAmount2` (TYPE_FLT, via PAR_MOD_OSC_GAIN2) |
| 37 | PAR_FILTER_FREQ_1 | PAR_FILTER_FREQ_1 | `&voiceArray[0].filter.f` (TYPE_FLT, via PAR_FILTER_FREQ_1) |
| 38 | PAR_FILTER_FREQ_2 | PAR_FILTER_FREQ_2 | `&voiceArray[1].filter.f` (TYPE_FLT, via PAR_FILTER_FREQ_2) |
| 39 | PAR_FILTER_FREQ_3 | PAR_FILTER_FREQ_3 | `&voiceArray[2].filter.f` (TYPE_FLT, via PAR_FILTER_FREQ_3) |
| 40 | PAR_FILTER_FREQ_4 | PAR_FILTER_FREQ_4 | `&snareVoice.filter.f` (TYPE_FLT, via PAR_FILTER_FREQ_4) |
| 41 | PAR_FILTER_FREQ_5 | PAR_FILTER_FREQ_5 | `&cymbalVoice.filter.f` (TYPE_FLT, via PAR_FILTER_FREQ_5) |
| 42 | PAR_FILTER_FREQ_6 | PAR_FILTER_FREQ_6 | `&hatVoice.filter.f` (TYPE_FLT, via PAR_FILTER_FREQ_6) |
| 43 | PAR_RESO_1 | PAR_RESO_1 | `&voiceArray[0].filter.q` (TYPE_FLT, via PAR_RESO_1) |
| 44 | PAR_RESO_2 | PAR_RESO_2 | `&voiceArray[1].filter.q` (TYPE_FLT, via PAR_RESO_2) |
| 45 | PAR_RESO_3 | PAR_RESO_3 | `&voiceArray[2].filter.q` (TYPE_FLT, via PAR_RESO_3) |
| 46 | PAR_RESO_4 | PAR_RESO_4 | `&snareVoice.filter.q` (TYPE_FLT, via PAR_RESO_4) |
| 47 | PAR_RESO_5 | PAR_RESO_5 | `&cymbalVoice.filter.q` (TYPE_FLT, via PAR_RESO_5) |
| 48 | PAR_RESO_6 | PAR_RESO_6 | `&hatVoice.filter.q` (TYPE_FLT, via PAR_RESO_6) |
| 49 | PAR_VELOA1 | PAR_VELOA1 | `&voiceArray[0].oscVolEg.attack` (TYPE_FLT, via PAR_VELOA1) |
| 50 | PAR_VELOD1 | PAR_VELOD1 | `&voiceArray[0].oscVolEg.decay` (TYPE_FLT, via PAR_VELOD1) |
| 51 | PAR_VELOA2 | PAR_VELOA2 | `&voiceArray[1].oscVolEg.attack` (TYPE_FLT, via PAR_VELOA2) |
| 52 | PAR_VELOD2 | PAR_VELOD2 | `&voiceArray[1].oscVolEg.decay` (TYPE_FLT, via PAR_VELOD2) |
| 53 | PAR_VELOA3 | PAR_VELOA3 | `&voiceArray[2].oscVolEg.attack` (TYPE_FLT, via PAR_VELOA3) |
| 54 | PAR_VELOD3 | PAR_VELOD3 | `&voiceArray[2].oscVolEg.decay` (TYPE_FLT, via PAR_VELOD3) |
| 55 | PAR_VELOA4 | PAR_VELOA4 | `&snareVoice.oscVolEg.attack` (TYPE_FLT, via PAR_VELOA4) |
| 56 | PAR_VELOD4 | PAR_VELOD4 | `&snareVoice.oscVolEg.decay` (TYPE_FLT, via PAR_VELOD4) |
| 57 | PAR_VELOA5 | PAR_VELOA5 | `&cymbalVoice.oscVolEg.attack` (TYPE_FLT, via PAR_VELOA5) |
| 58 | PAR_VELOD5 | PAR_VELOD5 | `&cymbalVoice.oscVolEg.decay` (TYPE_FLT, via PAR_VELOD5) |
| 59 | PAR_VELOA6 | PAR_VELOA6 | `&hatVoice.oscVolEg.attack` (TYPE_FLT, via PAR_VELOA6) |
| 60 | PAR_VELOD6_CLOSED | PAR_VELOD6_CLOSED | `&hatVoice.decayClosed` (TYPE_FLT, via PAR_VELOD6_CLOSED) |
| 61 | PAR_VELOD6_OPEN | PAR_VELOD6_OPEN | `&hatVoice.decayOpen` (TYPE_FLT, via PAR_VELOD6_OPEN) |
| 62 | PAR_VOL_SLOPE1 | PAR_VOL_SLOPE1 | `&voiceArray[0].oscVolEg.slope` (TYPE_FLT, via PAR_VOL_SLOPE1) |
| 63 | PAR_VOL_SLOPE2 | PAR_VOL_SLOPE2 | `&voiceArray[1].oscVolEg.slope` (TYPE_FLT, via PAR_VOL_SLOPE2) |
| 64 | PAR_VOL_SLOPE3 | PAR_VOL_SLOPE3 | `&voiceArray[2].oscVolEg.slope` (TYPE_FLT, via PAR_VOL_SLOPE3) |
| 65 | PAR_VOL_SLOPE4 | PAR_VOL_SLOPE4 | `&snareVoice.oscVolEg.slope` (TYPE_FLT, via PAR_VOL_SLOPE4) |
| 66 | PAR_VOL_SLOPE5 | PAR_VOL_SLOPE5 | `&cymbalVoice.oscVolEg.slope` (TYPE_FLT, via PAR_VOL_SLOPE5) |
| 67 | PAR_VOL_SLOPE6 | PAR_VOL_SLOPE6 | `&hatVoice.oscVolEg.slope` (TYPE_FLT, via PAR_VOL_SLOPE6) |
| 68 | PAR_REPEAT4 | PAR_REPEAT4 | `&snareVoice.oscVolEg.repeat` (TYPE_UINT8, via PAR_REPEAT4) |
| 69 | PAR_REPEAT5 | PAR_REPEAT5 | `&cymbalVoice.oscVolEg.repeat` (TYPE_UINT8, via PAR_REPEAT5) |
| 70 | PAR_MOD_EG1 | PAR_MOD_EG1 | `&voiceArray[0].oscPitchEg.decay` (TYPE_FLT, via PAR_MOD_EG1) |
| 71 | PAR_MOD_EG2 | PAR_MOD_EG2 | `&voiceArray[1].oscPitchEg.decay` (TYPE_FLT, via PAR_MOD_EG2) |
| 72 | PAR_MOD_EG3 | PAR_MOD_EG3 | `&voiceArray[2].oscPitchEg.decay` (TYPE_FLT, via PAR_MOD_EG3) |
| 73 | PAR_MOD_EG4 | PAR_MOD_EG4 | `&snareVoice.oscPitchEg.decay` (TYPE_FLT, via PAR_MOD_EG4) |
| 74 | PAR_MODAMNT1 | PAR_MODAMNT1 | `&voiceArray[0].egPitchModAmount` (TYPE_FLT, via PAR_MODAMNT1) |
| 75 | PAR_MODAMNT2 | PAR_MODAMNT2 | `&voiceArray[1].egPitchModAmount` (TYPE_FLT, via PAR_MODAMNT2) |
| 76 | PAR_MODAMNT3 | PAR_MODAMNT3 | `&voiceArray[2].egPitchModAmount` (TYPE_FLT, via PAR_MODAMNT3) |
| 77 | PAR_MODAMNT4 | PAR_MODAMNT4 | `&snareVoice.egPitchModAmount` (TYPE_FLT, via PAR_MODAMNT4) |
| 78 | PAR_PITCH_SLOPE1 | PAR_PITCH_SLOPE1 | `&voiceArray[0].oscPitchEg.slope` (TYPE_FLT, via PAR_PITCH_SLOPE1) |
| 79 | PAR_PITCH_SLOPE2 | PAR_PITCH_SLOPE2 | `&voiceArray[1].oscPitchEg.slope` (TYPE_FLT, via PAR_PITCH_SLOPE2) |
| 80 | PAR_PITCH_SLOPE3 | PAR_PITCH_SLOPE3 | `&voiceArray[2].oscPitchEg.slope` (TYPE_FLT, via PAR_PITCH_SLOPE3) |
| 81 | PAR_PITCH_SLOPE4 | PAR_PITCH_SLOPE4 | `&snareVoice.oscPitchEg.slope` (TYPE_FLT, via PAR_PITCH_SLOPE4) |
| 82 | PAR_FMAMNT1 | PAR_FMAMNT1 | `&voiceArray[0].fmModAmount` (TYPE_FLT, via PAR_FMAMNT1) |
| 83 | PAR_FM_FREQ1 | PAR_FM_FREQ1 | `&voiceArray[0].modOsc.modNodeValue` (TYPE_SPECIAL_F, via PAR_FM_FREQ1) |
| 84 | PAR_FMAMNT2 | PAR_FMAMNT2 | `&voiceArray[1].fmModAmount` (TYPE_FLT, via PAR_FMAMNT2) |
| 85 | PAR_FM_FREQ2 | PAR_FM_FREQ2 | `&voiceArray[1].modOsc.modNodeValue` (TYPE_SPECIAL_F, via PAR_FM_FREQ2) |
| 86 | PAR_FMAMNT3 | PAR_FMAMNT3 | `&voiceArray[2].fmModAmount` (TYPE_FLT, via PAR_FMAMNT3) |
| 87 | PAR_FM_FREQ3 | PAR_FM_FREQ3 | `&voiceArray[2].modOsc.modNodeValue` (TYPE_SPECIAL_F, via PAR_FM_FREQ3) |
| 88 | PAR_VOL1 | PAR_VOL1 | `&voiceArray[0].vol` (TYPE_FLT, via PAR_VOL1) |
| 89 | PAR_VOL2 | PAR_VOL2 | `&voiceArray[1].vol` (TYPE_FLT, via PAR_VOL2) |
| 90 | PAR_VOL3 | PAR_VOL3 | `&voiceArray[2].vol` (TYPE_FLT, via PAR_VOL3) |
| 91 | PAR_VOL4 | PAR_VOL4 | `&snareVoice.vol` (TYPE_FLT, via PAR_VOL4) |
| 92 | PAR_VOL5 | PAR_VOL5 | `&cymbalVoice.vol` (TYPE_FLT, via PAR_VOL5) |
| 93 | PAR_VOL6 | PAR_VOL6 | `&hatVoice.vol` (TYPE_FLT, via PAR_VOL6) |
| 94 | PAR_PAN1 | PAR_PAN1 | `&voiceArray[0].pan` (TYPE_UINT8, via PAR_PAN1) |
| 95 | PAR_PAN2 | PAR_PAN2 | `&voiceArray[1].pan` (TYPE_UINT8, via PAR_PAN2) |
| 96 | PAR_PAN3 | PAR_PAN3 | `&voiceArray[2].pan` (TYPE_UINT8, via PAR_PAN3) |
| 97 | PAR_NRPN_FINE | NRPN_FINE | — (NRPN fine data-entry slot; no DSP pointer) |
| 98 | PAR_NRPN_COARSE | NRPN_COARSE | — (NRPN coarse data-entry slot; no DSP pointer) |
| 99 | PAR_PAN4 | PAR_PAN4 | `&snareVoice.pan` (TYPE_UINT8, via PAR_PAN4) |
| 100 | PAR_PAN5 | PAR_PAN5 | `&cymbalVoice.pan` (TYPE_UINT8, via PAR_PAN5) |
| 101 | PAR_PAN6 | PAR_PAN6 | `&hatVoice.pan` (TYPE_UINT8, via PAR_PAN6) |
| 102 | PAR_DRIVE1 | PAR_DRIVE1 | `&voiceArray[0].distortion.shape` (TYPE_FLT, via PAR_DRIVE1) |
| 103 | PAR_DRIVE2 | PAR_DRIVE2 | `&voiceArray[1].distortion.shape` (TYPE_FLT, via PAR_DRIVE2) |
| 104 | PAR_DRIVE3 | PAR_DRIVE3 | `&voiceArray[2].distortion.shape` (TYPE_FLT, via PAR_DRIVE3) |
| 105 | PAR_SNARE_DISTORTION | PAR_SNARE_DISTORTION | `&snareVoice.distortion.shape` (TYPE_FLT, via PAR_SNARE_DISTORTION) |
| 106 | PAR_CYMBAL_DISTORTION | PAR_CYMBAL_DISTORTION | `&cymbalVoice.distortion.shape` (TYPE_FLT, via PAR_CYMBAL_DISTORTION) |
| 107 | PAR_HAT_DISTORTION | PAR_HAT_DISTORTION | `&hatVoice.distortion.shape` (TYPE_FLT, via PAR_HAT_DISTORTION) |
| 108 | PAR_VOICE_DECIMATION1 | PAR_VOICE_DECIMATION1 | `&mixer_decimation_rate[0]` (TYPE_FLT, via PAR_VOICE_DECIMATION1) |
| 109 | PAR_VOICE_DECIMATION2 | PAR_VOICE_DECIMATION2 | `&mixer_decimation_rate[1]` (TYPE_FLT, via PAR_VOICE_DECIMATION2) |
| 110 | PAR_VOICE_DECIMATION3 | PAR_VOICE_DECIMATION3 | `&mixer_decimation_rate[2]` (TYPE_FLT, via PAR_VOICE_DECIMATION3) |
| 111 | PAR_VOICE_DECIMATION4 | PAR_VOICE_DECIMATION4 | `&mixer_decimation_rate[3]` (TYPE_FLT, via PAR_VOICE_DECIMATION4) |
| 112 | PAR_VOICE_DECIMATION5 | PAR_VOICE_DECIMATION5 | `&mixer_decimation_rate[4]` (TYPE_FLT, via PAR_VOICE_DECIMATION5) |
| 113 | PAR_VOICE_DECIMATION6 | PAR_VOICE_DECIMATION6 | `&mixer_decimation_rate[5]` (TYPE_FLT, via PAR_VOICE_DECIMATION6) |
| 114 | PAR_VOICE_DECIMATION_ALL | PAR_VOICE_DECIMATION_ALL | `&mixer_decimation_rate[6]` (TYPE_FLT, via PAR_VOICE_DECIMATION_ALL) |
| 115 | PAR_FREQ_LFO1 | PAR_FREQ_LFO1 | `&voiceArray[0].lfo.modNodeValue` (TYPE_SPECIAL_F, via PAR_FREQ_LFO1) |
| 116 | PAR_FREQ_LFO2 | PAR_FREQ_LFO2 | `&voiceArray[1].lfo.modNodeValue` (TYPE_SPECIAL_F, via PAR_FREQ_LFO2) |
| 117 | PAR_FREQ_LFO3 | PAR_FREQ_LFO3 | `&voiceArray[2].lfo.modNodeValue` (TYPE_SPECIAL_F, via PAR_FREQ_LFO3) |
| 118 | PAR_FREQ_LFO4 | PAR_FREQ_LFO4 | `&snareVoice.lfo.modNodeValue` (TYPE_SPECIAL_F, via PAR_FREQ_LFO4) |
| 119 | PAR_FREQ_LFO5 | PAR_FREQ_LFO5 | `&cymbalVoice.lfo.modNodeValue` (TYPE_SPECIAL_F, via PAR_FREQ_LFO5) |
| 120 | PAR_FREQ_LFO6 | PAR_FREQ_LFO6 | `&hatVoice.lfo.modNodeValue` (TYPE_SPECIAL_F, via PAR_FREQ_LFO6) |
| 121 | PAR_AMOUNT_LFO1 | PAR_AMOUNT_LFO1 | `&voiceArray[0].lfo.modTarget.amount` (TYPE_FLT, via PAR_AMOUNT_LFO1) |
| 122 | PAR_AMOUNT_LFO2 | PAR_AMOUNT_LFO2 | `&voiceArray[1].lfo.modTarget.amount` (TYPE_FLT, via PAR_AMOUNT_LFO2) |
| 123 | PAR_AMOUNT_LFO3 | PAR_AMOUNT_LFO3 | `&voiceArray[2].lfo.modTarget.amount` (TYPE_FLT, via PAR_AMOUNT_LFO3) |
| 124 | PAR_AMOUNT_LFO4 | PAR_AMOUNT_LFO4 | `&snareVoice.lfo.modTarget.amount` (TYPE_FLT, via PAR_AMOUNT_LFO4) |
| 125 | PAR_AMOUNT_LFO5 | PAR_AMOUNT_LFO5 | `&cymbalVoice.lfo.modTarget.amount` (TYPE_FLT, via PAR_AMOUNT_LFO5) |
| 126 | PAR_AMOUNT_LFO6 | PAR_AMOUNT_LFO6 | `&hatVoice.lfo.modTarget.amount` (TYPE_FLT, via PAR_AMOUNT_LFO6) |
| 127 | PAR_RESERVED4 | PAR_BANK_CHANGE | — (AVR bank-change / STM32 reserved slot; no DSP pointer) |
| 128 | PAR_FILTER_DRIVE_1 | PAR_FILTER_DRIVE_1 | `&voiceArray[0].filter.drive` (TYPE_FLT, via PAR_FILTER_DRIVE_1) |
| 129 | PAR_FILTER_DRIVE_2 | PAR_FILTER_DRIVE_2 | `&voiceArray[1].filter.drive` (TYPE_FLT, via PAR_FILTER_DRIVE_2) |
| 130 | PAR_FILTER_DRIVE_3 | PAR_FILTER_DRIVE_3 | `&voiceArray[2].filter.drive` (TYPE_FLT, via PAR_FILTER_DRIVE_3) |
| 131 | PAR_FILTER_DRIVE_4 | PAR_FILTER_DRIVE_4 | `&snareVoice.filter.drive` (TYPE_FLT, via PAR_FILTER_DRIVE_4) |
| 132 | PAR_FILTER_DRIVE_5 | PAR_FILTER_DRIVE_5 | `&cymbalVoice.filter.drive` (TYPE_FLT, via PAR_FILTER_DRIVE_5) |
| 133 | PAR_FILTER_DRIVE_6 | PAR_FILTER_DRIVE_6 | `&hatVoice.filter.drive` (TYPE_FLT, via PAR_FILTER_DRIVE_6) |
| 134 | PAR_MIX_MOD_1 | PAR_MIX_MOD_1 | `&voiceArray[0].mixOscs` (TYPE_UINT8, via PAR_MIX_MOD_1) |
| 135 | PAR_MIX_MOD_2 | PAR_MIX_MOD_2 | `&voiceArray[1].mixOscs` (TYPE_UINT8, via PAR_MIX_MOD_2) |
| 136 | PAR_MIX_MOD_3 | PAR_MIX_MOD_3 | `&voiceArray[2].mixOscs` (TYPE_UINT8, via PAR_MIX_MOD_3) |
| 137 | PAR_VOLUME_MOD_ON_OFF1 | PAR_VOLUME_MOD_ON_OFF1 | `&voiceArray[0].volumeMod` (TYPE_UINT8, via PAR_VOLUME_MOD_ON_OFF1) |
| 138 | PAR_VOLUME_MOD_ON_OFF2 | PAR_VOLUME_MOD_ON_OFF2 | `&voiceArray[1].volumeMod` (TYPE_UINT8, via PAR_VOLUME_MOD_ON_OFF2) |
| 139 | PAR_VOLUME_MOD_ON_OFF3 | PAR_VOLUME_MOD_ON_OFF3 | `&voiceArray[2].volumeMod` (TYPE_UINT8, via PAR_VOLUME_MOD_ON_OFF3) |
| 140 | PAR_VOLUME_MOD_ON_OFF4 | PAR_VOLUME_MOD_ON_OFF4 | `&snareVoice.volumeMod` (TYPE_UINT8, via PAR_VOLUME_MOD_ON_OFF4) |
| 141 | PAR_VOLUME_MOD_ON_OFF5 | PAR_VOLUME_MOD_ON_OFF5 | `&cymbalVoice.volumeMod` (TYPE_UINT8, via PAR_VOLUME_MOD_ON_OFF5) |
| 142 | PAR_VOLUME_MOD_ON_OFF6 | PAR_VOLUME_MOD_ON_OFF6 | `&hatVoice.volumeMod` (TYPE_UINT8, via PAR_VOLUME_MOD_ON_OFF6) |
| 143 | PAR_VELO_MOD_AMT_1 | PAR_VELO_MOD_AMT_1 | `&velocityModulators[0].amount` (TYPE_FLT, via PAR_VELO_MOD_AMT_1) |
| 144 | PAR_VELO_MOD_AMT_2 | PAR_VELO_MOD_AMT_2 | `&velocityModulators[1].amount` (TYPE_FLT, via PAR_VELO_MOD_AMT_2) |
| 145 | PAR_VELO_MOD_AMT_3 | PAR_VELO_MOD_AMT_3 | `&velocityModulators[2].amount` (TYPE_FLT, via PAR_VELO_MOD_AMT_3) |
| 146 | PAR_VELO_MOD_AMT_4 | PAR_VELO_MOD_AMT_4 | `&velocityModulators[3].amount` (TYPE_FLT, via PAR_VELO_MOD_AMT_4) |
| 147 | PAR_VELO_MOD_AMT_5 | PAR_VELO_MOD_AMT_5 | `&velocityModulators[4].amount` (TYPE_FLT, via PAR_VELO_MOD_AMT_5) |
| 148 | PAR_VELO_MOD_AMT_6 | PAR_VELO_MOD_AMT_6 | `&velocityModulators[5].amount` (TYPE_FLT, via PAR_VELO_MOD_AMT_6) |
| 149 | PAR_VEL_DEST_1 | PAR_VEL_DEST_1 | `&velocityModulators[0].destination` (TYPE_UINT8, via PAR_VEL_DEST_1) |
| 150 | PAR_VEL_DEST_2 | PAR_VEL_DEST_2 | `&velocityModulators[1].destination` (TYPE_UINT8, via PAR_VEL_DEST_2) |
| 151 | PAR_VEL_DEST_3 | PAR_VEL_DEST_3 | `&velocityModulators[2].destination` (TYPE_UINT8, via PAR_VEL_DEST_3) |
| 152 | PAR_VEL_DEST_4 | PAR_VEL_DEST_4 | `&velocityModulators[3].destination` (TYPE_UINT8, via PAR_VEL_DEST_4) |
| 153 | PAR_VEL_DEST_5 | PAR_VEL_DEST_5 | `&velocityModulators[4].destination` (TYPE_UINT8, via PAR_VEL_DEST_5) |
| 154 | PAR_VEL_DEST_6 | PAR_VEL_DEST_6 | `&velocityModulators[5].destination` (TYPE_UINT8, via PAR_VEL_DEST_6) |
| 155 | PAR_WAVE_LFO1 | PAR_WAVE_LFO1 | `&voiceArray[0].lfo.waveform` (TYPE_UINT8, via PAR_WAVE_LFO1) |
| 156 | PAR_WAVE_LFO2 | PAR_WAVE_LFO2 | `&voiceArray[1].lfo.waveform` (TYPE_UINT8, via PAR_WAVE_LFO2) |
| 157 | PAR_WAVE_LFO3 | PAR_WAVE_LFO3 | `&voiceArray[2].lfo.waveform` (TYPE_UINT8, via PAR_WAVE_LFO3) |
| 158 | PAR_WAVE_LFO4 | PAR_WAVE_LFO4 | `&snareVoice.lfo.waveform` (TYPE_UINT8, via PAR_WAVE_LFO4) |
| 159 | PAR_WAVE_LFO5 | PAR_WAVE_LFO5 | `&cymbalVoice.lfo.waveform` (TYPE_UINT8, via PAR_WAVE_LFO5) |
| 160 | PAR_WAVE_LFO6 | PAR_WAVE_LFO6 | `&hatVoice.lfo.waveform` (TYPE_UINT8, via PAR_WAVE_LFO6) |
| 161 | PAR_VOICE_LFO1 | PAR_VOICE_LFO1 | — (LFO voice/target selector; transported through the dedicated modulation-target protocol, not an ordinary ParameterArray pointer) |
| 162 | PAR_VOICE_LFO2 | PAR_VOICE_LFO2 | — (LFO voice/target selector; transported through the dedicated modulation-target protocol, not an ordinary ParameterArray pointer) |
| 163 | PAR_VOICE_LFO3 | PAR_VOICE_LFO3 | — (LFO voice/target selector; transported through the dedicated modulation-target protocol, not an ordinary ParameterArray pointer) |
| 164 | PAR_VOICE_LFO4 | PAR_VOICE_LFO4 | — (LFO voice/target selector; transported through the dedicated modulation-target protocol, not an ordinary ParameterArray pointer) |
| 165 | PAR_VOICE_LFO5 | PAR_VOICE_LFO5 | — (LFO voice/target selector; transported through the dedicated modulation-target protocol, not an ordinary ParameterArray pointer) |
| 166 | PAR_VOICE_LFO6 | PAR_VOICE_LFO6 | — (LFO voice/target selector; transported through the dedicated modulation-target protocol, not an ordinary ParameterArray pointer) |
| 167 | PAR_TARGET_LFO1 | PAR_TARGET_LFO1 | — (LFO voice/target selector; transported through the dedicated modulation-target protocol, not an ordinary ParameterArray pointer) |
| 168 | PAR_TARGET_LFO2 | PAR_TARGET_LFO2 | — (LFO voice/target selector; transported through the dedicated modulation-target protocol, not an ordinary ParameterArray pointer) |
| 169 | PAR_TARGET_LFO3 | PAR_TARGET_LFO3 | — (LFO voice/target selector; transported through the dedicated modulation-target protocol, not an ordinary ParameterArray pointer) |
| 170 | PAR_TARGET_LFO4 | PAR_TARGET_LFO4 | — (LFO voice/target selector; transported through the dedicated modulation-target protocol, not an ordinary ParameterArray pointer) |
| 171 | PAR_TARGET_LFO5 | PAR_TARGET_LFO5 | — (LFO voice/target selector; transported through the dedicated modulation-target protocol, not an ordinary ParameterArray pointer) |
| 172 | PAR_TARGET_LFO6 | PAR_TARGET_LFO6 | — (LFO voice/target selector; transported through the dedicated modulation-target protocol, not an ordinary ParameterArray pointer) |
| 173 | PAR_RETRIGGER_LFO1 | PAR_RETRIGGER_LFO1 | `&voiceArray[0].lfo.retrigger` (TYPE_UINT8, via PAR_RETRIGGER_LFO1) |
| 174 | PAR_RETRIGGER_LFO2 | PAR_RETRIGGER_LFO2 | `&voiceArray[1].lfo.retrigger` (TYPE_UINT8, via PAR_RETRIGGER_LFO2) |
| 175 | PAR_RETRIGGER_LFO3 | PAR_RETRIGGER_LFO3 | `&voiceArray[2].lfo.retrigger` (TYPE_UINT8, via PAR_RETRIGGER_LFO3) |
| 176 | PAR_RETRIGGER_LFO4 | PAR_RETRIGGER_LFO4 | `&snareVoice.lfo.retrigger` (TYPE_UINT8, via PAR_RETRIGGER_LFO4) |
| 177 | PAR_RETRIGGER_LFO5 | PAR_RETRIGGER_LFO5 | `&cymbalVoice.lfo.retrigger` (TYPE_UINT8, via PAR_RETRIGGER_LFO5) |
| 178 | PAR_RETRIGGER_LFO6 | PAR_RETRIGGER_LFO6 | `&hatVoice.lfo.retrigger` (TYPE_UINT8, via PAR_RETRIGGER_LFO6) |
| 179 | PAR_SYNC_LFO1 | PAR_SYNC_LFO1 | `&voiceArray[0].lfo.sync` (TYPE_UINT8, via PAR_SYNC_LFO1) |
| 180 | PAR_SYNC_LFO2 | PAR_SYNC_LFO2 | `&voiceArray[1].lfo.sync` (TYPE_UINT8, via PAR_SYNC_LFO2) |
| 181 | PAR_SYNC_LFO3 | PAR_SYNC_LFO3 | `&voiceArray[2].lfo.sync` (TYPE_UINT8, via PAR_SYNC_LFO3) |
| 182 | PAR_SYNC_LFO4 | PAR_SYNC_LFO4 | `&snareVoice.lfo.sync` (TYPE_UINT8, via PAR_SYNC_LFO4) |
| 183 | PAR_SYNC_LFO5 | PAR_SYNC_LFO5 | `&cymbalVoice.lfo.sync` (TYPE_UINT8, via PAR_SYNC_LFO5) |
| 184 | PAR_SYNC_LFO6 | PAR_SYNC_LFO6 | `&hatVoice.lfo.sync` (TYPE_UINT8, via PAR_SYNC_LFO6) |
| 185 | PAR_OFFSET_LFO1 | PAR_OFFSET_LFO1 | `&voiceArray[0].lfo.phaseOffset` (TYPE_UINT32, via PAR_OFFSET_LFO1) |
| 186 | PAR_OFFSET_LFO2 | PAR_OFFSET_LFO2 | `&voiceArray[1].lfo.phaseOffset` (TYPE_UINT32, via PAR_OFFSET_LFO2) |
| 187 | PAR_OFFSET_LFO3 | PAR_OFFSET_LFO3 | `&voiceArray[2].lfo.phaseOffset` (TYPE_UINT32, via PAR_OFFSET_LFO3) |
| 188 | PAR_OFFSET_LFO4 | PAR_OFFSET_LFO4 | `&snareVoice.lfo.phaseOffset` (TYPE_UINT32, via PAR_OFFSET_LFO4) |
| 189 | PAR_OFFSET_LFO5 | PAR_OFFSET_LFO5 | `&cymbalVoice.lfo.phaseOffset` (TYPE_UINT32, via PAR_OFFSET_LFO5) |
| 190 | PAR_OFFSET_LFO6 | PAR_OFFSET_LFO6 | `&hatVoice.lfo.phaseOffset` (TYPE_UINT32, via PAR_OFFSET_LFO6) |
| 191 | PAR_FILTER_TYPE_1 | PAR_FILTER_TYPE_1 | `&voiceArray[0].filterType` (TYPE_UINT8, via PAR_FILTER_TYPE_1) |
| 192 | PAR_FILTER_TYPE_2 | PAR_FILTER_TYPE_2 | `&voiceArray[1].filterType` (TYPE_UINT8, via PAR_FILTER_TYPE_2) |
| 193 | PAR_FILTER_TYPE_3 | PAR_FILTER_TYPE_3 | `&voiceArray[2].filterType` (TYPE_UINT8, via PAR_FILTER_TYPE_3) |
| 194 | PAR_FILTER_TYPE_4 | PAR_FILTER_TYPE_4 | `&snareVoice.filterType` (TYPE_UINT8, via PAR_FILTER_TYPE_4) |
| 195 | PAR_FILTER_TYPE_5 | PAR_FILTER_TYPE_5 | `&cymbalVoice.filterType` (TYPE_UINT8, via PAR_FILTER_TYPE_5) |
| 196 | PAR_FILTER_TYPE_6 | PAR_FILTER_TYPE_6 | `&hatVoice.filterType` (TYPE_UINT8, via PAR_FILTER_TYPE_6) |
| 197 | PAR_TRANS1_VOL | PAR_TRANS1_VOL | `&voiceArray[0].transGen.volume` (TYPE_FLT, via PAR_TRANS1_VOL) |
| 198 | PAR_TRANS2_VOL | PAR_TRANS2_VOL | `&voiceArray[1].transGen.volume` (TYPE_FLT, via PAR_TRANS2_VOL) |
| 199 | PAR_TRANS3_VOL | PAR_TRANS3_VOL | `&voiceArray[2].transGen.volume` (TYPE_FLT, via PAR_TRANS3_VOL) |
| 200 | PAR_TRANS4_VOL | PAR_TRANS4_VOL | `&snareVoice.transGen.volume` (TYPE_FLT, via PAR_TRANS4_VOL) |
| 201 | PAR_TRANS5_VOL | PAR_TRANS5_VOL | `&cymbalVoice.transGen.volume` (TYPE_FLT, via PAR_TRANS5_VOL) |
| 202 | PAR_TRANS6_VOL | PAR_TRANS6_VOL | `&hatVoice.transGen.volume` (TYPE_FLT, via PAR_TRANS6_VOL) |
| 203 | PAR_TRANS1_WAVE | PAR_TRANS1_WAVE | `&voiceArray[0].transGen.waveform` (TYPE_UINT8, via PAR_TRANS1_WAVE) |
| 204 | PAR_TRANS2_WAVE | PAR_TRANS2_WAVE | `&voiceArray[1].transGen.waveform` (TYPE_UINT8, via PAR_TRANS2_WAVE) |
| 205 | PAR_TRANS3_WAVE | PAR_TRANS3_WAVE | `&voiceArray[2].transGen.waveform` (TYPE_UINT8, via PAR_TRANS3_WAVE) |
| 206 | PAR_TRANS4_WAVE | PAR_TRANS4_WAVE | `&snareVoice.transGen.waveform` (TYPE_UINT8, via PAR_TRANS4_WAVE) |
| 207 | PAR_TRANS5_WAVE | PAR_TRANS5_WAVE | `&cymbalVoice.transGen.waveform` (TYPE_UINT8, via PAR_TRANS5_WAVE) |
| 208 | PAR_TRANS6_WAVE | PAR_TRANS6_WAVE | `&hatVoice.transGen.waveform` (TYPE_UINT8, via PAR_TRANS6_WAVE) |
| 209 | PAR_TRANS1_FREQ | PAR_TRANS1_FREQ | `&voiceArray[0].transGen.pitch` (TYPE_FLT, via PAR_TRANS1_FREQ) |
| 210 | PAR_TRANS2_FREQ | PAR_TRANS2_FREQ | `&voiceArray[1].transGen.pitch` (TYPE_FLT, via PAR_TRANS2_FREQ) |
| 211 | PAR_TRANS3_FREQ | PAR_TRANS3_FREQ | `&voiceArray[2].transGen.pitch` (TYPE_FLT, via PAR_TRANS3_FREQ) |
| 212 | PAR_TRANS4_FREQ | PAR_TRANS4_FREQ | `&snareVoice.transGen.pitch` (TYPE_FLT, via PAR_TRANS4_FREQ) |
| 213 | PAR_TRANS5_FREQ | PAR_TRANS5_FREQ | `&cymbalVoice.transGen.pitch` (TYPE_FLT, via PAR_TRANS5_FREQ) |
| 214 | PAR_TRANS6_FREQ | PAR_TRANS6_FREQ | `&hatVoice.transGen.pitch` (TYPE_FLT, via PAR_TRANS6_FREQ) |
| 215 | PAR_AUDIO_OUT1 | PAR_AUDIO_OUT1 | `&mixer_audioRouting[0]` (TYPE_UINT8, via PAR_AUDIO_OUT1) |
| 216 | PAR_AUDIO_OUT2 | PAR_AUDIO_OUT2 | `&mixer_audioRouting[1]` (TYPE_UINT8, via PAR_AUDIO_OUT2) |
| 217 | PAR_AUDIO_OUT3 | PAR_AUDIO_OUT3 | `&mixer_audioRouting[2]` (TYPE_UINT8, via PAR_AUDIO_OUT3) |
| 218 | PAR_AUDIO_OUT4 | PAR_AUDIO_OUT4 | `&mixer_audioRouting[3]` (TYPE_UINT8, via PAR_AUDIO_OUT4) |
| 219 | PAR_AUDIO_OUT5 | PAR_AUDIO_OUT5 | `&mixer_audioRouting[4]` (TYPE_UINT8, via PAR_AUDIO_OUT5) |
| 220 | PAR_AUDIO_OUT6 | PAR_AUDIO_OUT6 | `&mixer_audioRouting[5]` (TYPE_UINT8, via PAR_AUDIO_OUT6) |
| 221 | PAR_MIDI_NOTE1 | PAR_MIDI_NOTE1 | `&midi_NoteOverride[0]` (TYPE_UINT8, via PAR_MIDI_NOTE1) |
| 222 | PAR_MIDI_NOTE2 | PAR_MIDI_NOTE2 | `&midi_NoteOverride[1]` (TYPE_UINT8, via PAR_MIDI_NOTE2) |
| 223 | PAR_MIDI_NOTE3 | PAR_MIDI_NOTE3 | `&midi_NoteOverride[2]` (TYPE_UINT8, via PAR_MIDI_NOTE3) |
| 224 | PAR_MIDI_NOTE4 | PAR_MIDI_NOTE4 | `&midi_NoteOverride[3]` (TYPE_UINT8, via PAR_MIDI_NOTE4) |
| 225 | PAR_MIDI_NOTE5 | PAR_MIDI_NOTE5 | `&midi_NoteOverride[4]` (TYPE_UINT8, via PAR_MIDI_NOTE5) |
| 226 | PAR_MIDI_NOTE6 | PAR_MIDI_NOTE6 | `&midi_NoteOverride[5]` (TYPE_UINT8, via PAR_MIDI_NOTE6) |
| 227 | PAR_MIDI_NOTE7 | PAR_MIDI_NOTE7 | `&midi_NoteOverride[6]` (TYPE_UINT8, via PAR_MIDI_NOTE7) |

## Type semantics from `ParameterArray.h`

| Type | Source meaning | Porting requirement |
|---|---|---|
| `TYPE_UINT8` | byte | Preserve enum/boolean/byte meaning; do not assume every byte is a linear 0–127 control. |
| `TYPE_FLT` | float | Preserve the actual conversion performed before the value reaches the pointer. |
| `TYPE_SPECIAL_F` | float targeting `modNodeValue`, not an ordinary parameter | Keep the oscillator frequency-node conversion and its baseline semantics. |
| `TYPE_UINT32` | 32-bit integer | Preserve phase-offset width and exact integer representation. |
| `TYPE_SPECIAL_P` | pan; setter currently has an empty case | Investigate the actual pan path before implementing a generic setter. |
| `TYPE_SPECIAL_FILTER_F` | marked “not used apparently” in source | Do not invent behavior; verify whether any source path uses it. |

## Next source checks

1. Build the exact AVR parameter display/range table and every conversion path (including CC, CC2, NRPN, and special wave/filter/transient controls).
2. Cross-check each mapped pointer against the owning voice's render path and the modulation target whitelist.
3. Test all six voices against source-generated golden renders before and after adapting the sample clock.
4. Keep the audio host on BSP CPU0 first; no CPU1, no UI, no sequencer in the first DSP milestone.
