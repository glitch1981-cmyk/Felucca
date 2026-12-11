# LXR on FM-1: integration architecture contract

Status: implementation contract for branch `lxr-v1-fm1`.

Pinned upstream LXR source: `SonicPotions/LXR` commit
`dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.

## Core decision

Felucca/FM-1 is the platform and remains the owner of hardware, board support,
audio scheduling, memory layout, input scanning, display, LEDs, firmware
startup, and firmware build. LXR is integrated as a native application and
synthesis/sequencing subsystem on that platform.

The port must reproduce the pinned original LXR behavior wherever the FM-1
hardware can support it. Hardware differences are handled at explicit adapter
boundaries; they are not reasons to fork or simplify the LXR DSP or sequencer.

## Ownership boundaries

- **FM-1 platform (Felucca):** startup, clocks, audio ISR, codec/DAC, panel scan,
  encoder/button normalization, display primitives, LED scan, watchdog, linker
  regions, flash and firmware packaging.
- **LXR DSP:** original drum, snare, cymbal and hi-hat voice algorithms,
  parameter meanings/ranges, envelopes, modulation, filters and effects.
  FM-1-specific code may adapt initialization and parameter dispatch, but must
  not silently replace the synthesis algorithms.
- **LXR sequencer:** original pattern/step semantics, probability, timing,
  track lengths/rotation, rolls, pattern transitions and automation semantics.
  The runtime is serviced from the FM-1 main task, never from the audio ISR.
- **FM-1 control adapter:** translates physical controls into LXR navigation
  and actions. It uses the existing panel scan exactly once; it must not create
  a second scanner or bypass the panel abstraction.
- **FM-1 presentation adapter:** presents the current LXR page/workspace using
  the existing screen and LED system. The four right encoders edit only the
  four values currently shown. Screen state and LED state derive from the same
  UI state.
- **Persistence adapter:** maps LXR patterns, automation and presets to
  persistent FM-1 storage only after the original data contract and available
  flash layout have been verified. Runtime RAM structures are not persistence.

## Non-negotiable integration rules

1. Do not start or service Felucca's native sequencer in an LXR build. PLAY
   must control the LXR runtime once the LXR transport UI is complete.
2. Do not route sequencer step fields through the DSP sound-parameter
   dispatcher. Sequencer editing uses a dedicated adapter over the original
   LXR pattern structures and edit operations.
3. Preserve the upstream LXR pattern/step ABI where the port claims to use the
   original storage contract. Any intentional divergence requires an explicit
   documented compatibility decision and tests.
4. Do not call sequencer playback, DSP voice triggers, or UI code from the
   audio ISR. The main task owns sequencer service; the audio engine owns audio
   rendering.
5. Do not duplicate input scanning, LED scanning, audio scheduling, or memory
   ownership already provided by Felucca.
6. A physical control may be remapped for FM-1, but its behavior must be
   contextual, discoverable on screen, and consistent with the original LXR
   operation. No hidden gestures as the only way to reach core functions.
7. Do not expose a page as functional until its state, value access, editing,
   drawing, LEDs, and tests are connected end to end.
8. Keep the stock Felucca behavior unchanged when `FELUCCA_LXR=0`.

## Required vertical slices

A feature is complete only when all relevant layers are connected and tested:

1. **Voice editing:** upstream parameter descriptor -> FM-1 control mapping ->
   original DSP parameter write -> displayed value -> LED/page indication.
2. **Sequencer editing:** selected pattern/track/step -> dedicated step adapter
   -> upstream edit semantics -> screen and key-grid feedback.
3. **Transport:** PLAY/STOP -> LXR runtime -> original voice callbacks ->
   correct playback state and LED feedback. Native Felucca transport remains
   isolated from LXR mode.
4. **Automation:** recording source -> original automation lanes and
   destinations -> playback dispatch -> DSP parameter update, with clear/save
   operations scoped exactly as the original.
5. **Presets and persistence:** browser selection -> original sound/pattern
   data -> verified FM-1 storage mapping -> reload and round-trip tests.

## Verification gates

- Host tests cover the original data semantics and each adapter's boundary.
- Target build links the actual LXR application into the FM-1 firmware.
- Linker map confirms POOL/.bss/stack/heap use and no region overflow.
- CI results are checked for the exact branch head being reported.
- A successful target build is not a substitute for a physical FM-1 test.
  Firmware is called device-verified only after flashing and exercising audio,
  controls, display, LEDs, transport, pattern editing and persistence on device.

## Current integration status

The sequencer runtime and original voice-trigger adapter are present, and
sequencer storage is allocated in the linker-managed POOL. The first SEQ
workspace slice is now connected:

- SEQ enters a dedicated workspace state; HOME, EDIT, ENV, LFO and FX leave it.
- SELECT moves through the 128 LXR substeps; ALGORITHM selects one of the
  seven original LXR tracks; PRESETS selects one of eight patterns while stopped.
- The four right encoders edit the selected step's volume, note, probability
  and first automation value, each in the original 0..127 range.
- SEL toggles the selected trigger while preserving the step's volume value.
- PLAY starts/stops the LXR runtime only; it never starts Felucca's native
  sequencer. PLAY start is accepted only from the SEQ workspace.
- The header identifies track, pattern and selected step; the SEQ key LED
  follows workspace state and PLAY indication follows LXR runtime state.
- App-level host tests cover pattern selection, step read/write/toggle,
  parameter bounds, volume/active-bit preservation and transport state.

The SEQ workspace now also draws a native FM-1 16-column overview. Each
column represents one LXR main step and aggregates its eight substeps; active
columns show the highest active substep volume, and the selected main step is
accented. The renderer reads only the LXR app-owned pattern API and does not
use Felucca's native sequencer storage.

Still incomplete: per-key/per-substep grid editing, playback cursor feedback,
second automation lane editing, record/overdub workflow, Euclidean and
pattern-chain controls, preset browser, and persistent pattern storage.
The current SEQ slice is not yet device-verified, and no claim is made that
target compilation or physical FM-1 operation has passed for this revision.
