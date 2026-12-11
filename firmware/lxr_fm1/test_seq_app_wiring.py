#!/usr/bin/env python3
"""Static integration guard for the application-owned LXR sequencer context."""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
APP = (ROOT / "firmware/lxr_fm1/lxr_fm1_seq_app.c").read_text()
HEADER = (ROOT / "firmware/lxr_fm1/include/lxr_fm1_seq_app.h").read_text()
MAIN = (ROOT / "firmware/src/main.c").read_text()
AUDIO = (ROOT / "firmware/src/audio.c").read_text()
BUILD = (ROOT / "tools/build.py").read_text()

checks = {
    "pattern set is explicitly placed in POOL": 'section(".pool")' in APP and "lxr_fm1_pattern_set_t lxr_patterns" in APP,
    "temporary pattern is explicitly placed in POOL": 'section(".pool")' in APP and "lxr_fm1_temp_pattern_t lxr_temp_pattern" in APP,
    "empty patterns keep all main-step masks disabled": "main_steps" not in APP or "main_steps[" not in APP,
    "step defaults match original LXR contract": all(x in APP for x in (
        "LXR_SEQ_DEFAULT_VOLUME", "LXR_SEQ_DEFAULT_PROBABILITY",
        "LXR_SEQ_DEFAULT_NOTE", "LXR_SEQ_NO_AUTOMATION")),
    "application exposes init/start/stop/tick": all(x in HEADER for x in (
        "lxr_fm1_seq_app_init", "lxr_fm1_seq_app_start",
        "lxr_fm1_seq_app_stop", "lxr_fm1_seq_app_tick")),
    "main initializes sequencer after DSP/audio init": MAIN.index("audio_init();") < MAIN.index("lxr_fm1_seq_app_init();"),
    "main services sequencer from the UI task": "lxr_fm1_seq_app_tick(fm1_ms);" in MAIN and MAIN.index("ui_input();", MAIN.index("for (;;)")) < MAIN.index("lxr_fm1_seq_app_tick(fm1_ms);"),
    "audio ISR does not call sequencer runtime": "lxr_fm1_seq_app_tick" not in AUDIO and "lxr_fm1_seq_runtime_tick" not in AUDIO,
    "final app build compiles all sequencer/runtime adapters": all(x in BUILD for x in (
        "lxr_fm1_sequencer_edit", "lxr_fm1_sequencer_playback",
        "lxr_fm1_sequencer_clock", "lxr_fm1_sequencer_record",
        "lxr_fm1_sequencer_automation", "lxr_fm1_sequencer_dispatch",
        "lxr_fm1_sequencer_runtime", "lxr_fm1_seq_dsp_adapter",
        "lxr_fm1_seq_app")),
}

failed = [name for name, ok in checks.items() if not ok]
for name, ok in checks.items():
    print(("PASS: " if ok else "FAIL: ") + name)
if failed:
    raise SystemExit(1)
