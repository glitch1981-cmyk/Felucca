# LXR on FM-1 — project journal

## Project rules

- This branch is the single primary development line: `lxr-clean-fm1`.
- Hardware/firmware foundation: clean Felucca 1.8.5 source.
- Sound engine and sequencer reference: original Sonic Potions LXR source. Reference commit recorded from the prior source audit: `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.
- Preserve original LXR sound-generation algorithms, six voices, envelopes, modulation, mixer, sequencer, automation and MIDI behavior. Adapt only hardware-specific interfaces and output integration where FM-1 requires it.
- Do not silently remove or simplify original functionality.
- No parallel development branches unless the user explicitly approves.
- Every meaningful change must be recorded here with purpose, files, checks, results, and the next step.
- Distinguish source inspection, host tests, target build/package tests, and physical FM-1 hardware tests. Never report one as another.

## Baseline

- Repository: https://github.com/glitch1981-cmyk/Felucca
- Primary branch: `lxr-clean-fm1`
- Base commit: `f5b8b5d84fa322ec662f8918d78701a7366345d9`
- Base commit message: Felucca 1.8.5 (upstream merge, 2026-12-11)
- Firmware version at baseline: `v1.8.5`
- Felucca BSP is a Git submodule; the exact gitlink at this baseline must be recorded during the initial submodule audit.
- Original LXR reference commit: `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`. It has not yet been integrated into this clean branch.

## Entry 000 — clean project line established

**Status:** branch created; no firmware or DSP source files changed.

**Action**
- Created `lxr-clean-fm1` from clean Felucca 1.8.5 commit `f5b8b5d84fa322ec662f8918d78701a7366345d9`.
- Confirmed `.gitmodules` declares only Felucca-Engines and felucca-bsp submodules. LXR is not yet declared as a submodule on this baseline.

**Checks**
- GitHub accepted branch creation.
- `.gitmodules` read from the new branch.
- No build has been run on this new branch yet.
- No physical FM-1 test has been run.

**Next**
1. Audit the clean Felucca tree, build instructions, target configuration, memory map, audio path, MIDI path, controls and submodule gitlinks.
2. Audit the exact original LXR source commit and its license, build assumptions, DSP/mixer/sequencer interfaces.
3. Write a source-to-target port map before making integration changes.
4. Establish and record clean-baseline host and FM-1 target build results.
5. Integrate in small, reviewable commits with checks recorded in this journal.
