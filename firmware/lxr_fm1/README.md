# LXR v1 DSP port — FM-1 compatibility layer

This directory contains FM-1-owned platform shims and incremental build checks.
The upstream source remains pinned and unchanged at
`firmware/lxr` commit `dee49689f3f0cdf8f9b7b5e79628cfdca1b79394`.

## First compile stage: immutable data

Run:

```sh
JIELI_TOOLCHAIN=/path/to/jieli/toolchain sh firmware/lxr_fm1/build_tables.sh
```

The script checks the submodule pin, then compiles only the four original
immutable data translation units:

- `wavetable.c`
- `transientTables.c`
- `squareRootLut.c`
- `Samples.c` (the built-in Crash waveform)

The FM-1 `config.h` shim redirects the upstream STM32 `INCCM` section to
`.rodata.lxr`. The current FM-1 application linker script collects
`.rodata*` into XIP `.text`; therefore these constants are read in place
from Flash rather than copied into RAM. No sample-ROM, SD, or WAV loader is
included.

The `stm32f4xx.h` shim supplies standard fixed-width types only. It does not
fake STM32 registers or peripheral behavior. A module that touches hardware
must receive an explicit FM-1 adapter before it can enter the DSP build.

This stage is deliberately not a firmware build. It does not link the audio
host, prove the complete DSP dependency closure, produce an installable image,
or claim FM-1 device validation.


## Second compile stage: platform-independent helpers

After the immutable-data stage, run:

```sh
JIELI_TOOLCHAIN=/path/to/jieli/toolchain sh firmware/lxr_fm1/build_helpers.sh
```

This compiles the original `Decay.c`, `snapEg.c`, `SlopeEg2.c`, and
`distortion.c` translation units individually. They are selected because
their current source/header dependencies do not directly access STM32
peripherals. A successful compile is still not a link or a DSP behavior test.


## Native compatibility tests

Run the packed ARM saturating-arithmetic tests on a development host:

```sh
sh firmware/lxr_fm1/test_arm_compat.sh
```

This checks the FM-1 compatibility implementation with the host C compiler. It does not replace the required JieLi target compile or comparison against the original ARM intrinsic.


## Original inline semantics and BufferTools compile check

The pinned LXR sources use out-of-line definitions written as `inline` in
`BufferTools.c`, with matching `inline` declarations in `BufferTools.h`.
The RNG provider uses the same legacy pattern: `GetRngValue()` is declared
`__inline` in `random.h` and defined in `random.c`.

The FM-1 scripts explicitly compile as C11. Under C11 inline semantics,
Clang/GCC can omit the externally visible definitions needed by other
translation units. The compatibility build flags therefore include
`-fgnu89-inline`, which retains the legacy GNU inline emission behavior
without changing any DSP function body or call site.

A native compiler reproduction confirmed the failure mode: GCC 14 and
Clang 17 omit the external `bufferTool_clearBuffer` definition with the
default C11 inline rules, and emit it with `-fgnu89-inline`. This was a
compiler-semantics test, not a pi32v2 target compile.

Run the pinned original BufferTools source compile/symbol check with:

```sh
JIELI_TOOLCHAIN=/path/to/jieli/toolchain sh firmware/lxr_fm1/build_buffertools.sh
```

The script compiles `BufferTools.c` and verifies all 13 exported
`bufferTool_*` symbols. The current FM-1 application linker does not use
`--gc-sections`, so the dither helper bodies and their
`dither_process()` reference are retained even though the stock
`USE_AMP_FILTER` call site is disabled. A final link must either include
original `dither.c` plus a valid RNG provider, or use a separately reviewed
FM-1 compatibility copy that intentionally excludes only those optional
helpers. Neither route has been implemented or linked yet.


## Original dither compile check

The FM-1 app linker does not garbage-collect unused function sections. The
pinned `BufferTools.c` therefore keeps its dither helper references in the
final link even while `USE_AMP_FILTER` is disabled. The source-faithful
compile path includes the original `dither.c`; its `GetRngValue()` symbol
is deliberately left unresolved until the FM-1 RNG provider is selected.

Run the compile/symbol check with:

```sh
JIELI_TOOLCHAIN=/path/to/jieli/toolchain sh firmware/lxr_fm1/build_dither.sh
```

This verifies only that the original dither translation unit compiles and
exports `dither_process()` while retaining the explicit RNG dependency. It
does not link or select a production RNG source.


The host compatibility test now also covers CMSIS `__CLZ` behavior,
including the architectural zero-input result of 32. The implementation is
portable C and does not rely on an FM-1-specific instruction. Both GCC 14
and Clang 17 host builds passed the expanded assertions; the pi32v2 compile
is still pending.


## Oscillator MIDI detune subset

`midi_detune_compat.c` isolates the exact `midiParser_calcDetune()`
formula called by the pinned LXR oscillator. It avoids importing the full
MIDI parser and its hardware/transport dependencies. Do not compile the
original `MidiParser.c` in the same image, or this symbol will be duplicated.

Run host vectors with:

```sh
sh firmware/lxr_fm1/test_midi_detune.sh
```

GCC 14 and Clang 17 host tests passed. This is not yet a pi32v2 compile.


## Deterministic host RNG tests

The test-only provider in `tests/lxr_test_rng.c` supplies the original
`initRng()` / `GetRngValue()` interface using a seeded xorshift32 sequence.
It is for repeatable host tests only and must never be linked into
production FM-1 firmware.

Run it with:

```sh
sh firmware/lxr_fm1/test_rng_provider.sh
```

The host test compiles the production timer-seeded provider with a controlled
test tick source and checks repeatability, seed dependence and a non-zero
output sequence. This does not prove physical timer behavior or entropy quality
on the FM-1.


## Original dither host test

Run the pinned upstream `dither.c` against the deterministic test-only
RNG provider:

```sh
sh firmware/lxr_fm1/test_dither_host.sh
```

The host repeatability test passed under GCC 14 and Clang 17. It is not a
production RNG test or a pi32v2/device audio test.


## Oscillator source preparation without user samples

The pinned oscillator has user-sample playback functions that reference the
original SD/flash sample memory. The FM-1 build excludes those functions but
retains the built-in Crash sample path. Prepare a separate FM-1 copy with:

```sh
sh firmware/lxr_fm1/prepare_oscillator.sh
```

The script never edits the LXR submodule. It removes user-sample playback
and the unreferenced single-sample oscillator APIs; all six voices use the
block-render APIs, which remain. Unsupported sample waveform IDs produce
silence. The built-in SINE/SAW/TRI/REC/NOISE/CRASH block-render code remains,
including the active block-noise path. The APSR V-flag read was confined to
the removed scalar-noise API. This is source preparation only; the pi32v2
compile is still pending.


The prepared oscillator also replaces the broad legacy `MidiParser.h` and
`sequencer.h` includes with narrow FM-1 headers: the exact detune function
and the original `SEQ_DEFAULT_NOTE = 63` constant only. No MIDI transport or
sequencer runtime is linked into the DSP host.


## Block-render oscillator target compile gate

After the source-preparation step, compile the FM-1 oscillator copy with:

```sh
JIELI_TOOLCHAIN=/path/to/jieli/toolchain sh firmware/lxr_fm1/build_oscillator.sh
```

This checks the pinned LXR source revision, prepares the copy, compiles the
block-render oscillator with the local compatibility headers, and verifies
that user-sample, scalar/APSR and full sequencer dependencies are absent.
It expects the RNG and detune providers to remain external at this stage.
The script has not yet been run because the pi32v2 toolchain is not present
in this runtime.


## Run host checks together

```sh
sh firmware/lxr_fm1/test_host.sh
```

This runs the packed arithmetic/CLZ, detune, deterministic RNG and original
dither host checks, then prepares the block-render oscillator copy. It does
not run any pi32v2 target compile or firmware link.


## Production RNG adapter boundary

`random_fm1.c` keeps the original LXR `initRng()` and
`GetRngValue()` calls, delegating hardware access to
`lxr_fm1_rng_init()` and `lxr_fm1_rng32()`. The production build selects `lxr_fm1_rng_timer.c`, which seeds a
non-cryptographic xorshift32 generator from the FM-1 free-running TIMER4
timebase via `fm1_ticks()`. The timer is a per-boot seed source, not an
entropy peripheral. The deterministic test provider under `tests/` is
host-only and is never linked into production firmware. The full production
target link and physical-device behavior still require verification.


## FM-1 ALNK0 sample format and output boundary

The pinned BSP `boards/fm1/fm1_audio.h` documents each stereo DMA sample as a
signed `int32_t` with 24-bit **left-justified** PCM (valid sample bits 31..8).
The output adapter therefore expands the summed LXR int16 buses by 16 bits,
saturates to the signed 24-bit range in the upper 24 bits, and leaves the low
eight bits zero. It does not place Q23 in the low 24 bits.

Run the host test with:

```sh
sh firmware/lxr_fm1/test_output_24lj.sh
```

This verifies arithmetic, saturation and stereo channel ordering only. The
exact ALNK0 serial clock/rate and hardware playback still require verification
against the pinned board implementation and a physical FM-1.


## Original mixer: FM-1 boundary preparation and target compile gate

The original `mixer.c` is now prepared into a separate generated copy. The
preparation changes only two platform-facing operations:

- STM32 output-jack GPIO detection becomes a pass-through of the selected
  original LXR routing destination. The six voice routing values and the
  original two stereo buses remain intact.
- The STM32 trigger/sequencer phase side effect is removed from the DSP block
  callback. Physical trigger outputs and sequencer phase are application
  services and are not part of the initial DSP host.

The original LXR submodule is never edited. Run source preparation with:

```sh
sh firmware/lxr_fm1/prepare_mixer.sh
```

Compile the prepared original mixer for pi32v2 with:

```sh
JIELI_TOOLCHAIN=/path/to/jieli/toolchain sh firmware/lxr_fm1/build_mixer.sh
```

The compile gate checks the original mixer entry points and rejects remaining
GPIO, trigger-phase or sequencer-BPM references. It is an object compile only:
it does not link the six voice engines or claim real-time audio operation.

The host test aggregate now runs output-format arithmetic, BPM-provider checks, ALNK0 ISR simulation, oscillator/mixer/voice source preparation, and the existing compatibility tests.


## CPU0 ALNK0 host scaffold

The initial audio-host boundary is in place:

- `audio_host.c` owns a two-half ALNK0 DMA buffer. One half is 32 int32 words
  (16 stereo frames), matching the original LXR mixer's 16-frame update size.
- The ISR acknowledges auxiliary flags, renders only into the BSP-reported free
  half, then acknowledges the half. A render failure silences that half and
  stops audio.
- `render_adapter.c` calls the original `mixer_calcNextSampleBlock()` into
  two separate LXR stereo buses, then applies the tested 24-bit left-justified
  output conversion.
- `sequencer.h` and `tempo_fm1.c` expose only the BPM getter needed by
  synchronized LFOs. The default is 120 BPM, matching original LXR startup;
  this is not a sequencer implementation.

Compile the host object against the pinned BSP:

```sh
JIELI_TOOLCHAIN=/path/to/jieli/toolchain sh firmware/lxr_fm1/build_audio_host.sh
```

Compile the render adapter and prepared mixer:

```sh
JIELI_TOOLCHAIN=/path/to/jieli/toolchain sh firmware/lxr_fm1/build_mixer.sh
JIELI_TOOLCHAIN=/path/to/jieli/toolchain sh firmware/lxr_fm1/build_render_adapter.sh
```

The host and render-adapter compile gates deliberately leave the DSP renderer
and the BSP ISR assembly as explicit link dependencies. The six-voice DSP
manifest/initialization and final application link are still pending. These
scaffolds are not yet a flashable firmware.


## Voice engine compile and host ISR simulation

The Clang host matrix now compiles the original voice DSP translation units:
`1PoleLp`, `BufferTools`, `dither`, `ResonantFilter`,
`transientGenerator`, `lfo`, `modulationNode`, `DrumVoice`,
`Snare`, `CymbalVoice`, and `HiHat`. It also compiles the original
`ParameterArray.c` bindings and the source-ordered `lxr_fm1_dsp_init()`
entry point.

The four voice files are compiled from generated FM-1 copies that remove
only the STM32 trigger-gate side effects. Oscillator, envelope, filter,
transient, modulation and voice-render code remain from the pinned LXR
source. The original LXR submodule is not modified.

The host test suite simulates the ALNK0 ISR through a host-only BSP API
stub. It verifies that the ISR writes only the free DMA half, passes the
16-frame block size to the renderer, acknowledges flags, silences a failed
half, and stops audio on renderer failure or an invalid half index. This
tests host control flow only; it is not a hardware audio test.

The aggregate object-closure gate is:

```sh
JIELI_TOOLCHAIN=/path/to/jieli/toolchain sh firmware/lxr_fm1/build_dsp_objects.sh
```

It compiles the original immutable tables, DSP helpers, oscillator, mixer,
parameter map, six voice engines and DSP initialization, then performs a
relocatable object link. The production RNG hardware provider is expected
to remain unresolved until its FM-1 implementation is validated. A
relocatable link is not a final application link or installable image.


The host Clang 21 CI run completed this relocatable link successfully. Its
only unresolved symbols were `lxr_fm1_rng_init`, `lxr_fm1_rng32` and
standard C runtime `memset`. No STM32 GPIO, physical trigger, sequencer
tick/BPM or user-sample playback symbols remained unresolved. The pinned
BSP's `fm1_ble_rng32()` remains only a candidate: the BSP header itself
says its BLE/radio register path has not been tested on a physical FM-1, so
the production RNG provider is intentionally still open.


## pi32v2 target compile and combined object-link gate

The CI workflow now has a separate `target-pi32v2` job. It downloads the
JieLi Linux toolchain, initializes the exact pinned LXR and FM-1 BSP
submodules, compiles the complete DSP object set and CPU0 ALNK0 host with
the real `pi32v2` compiler, then relocatably links them together.

Run the same gate locally with:

```sh
JIELI_TOOLCHAIN=/path/to/jieli/toolchain sh firmware/lxr_fm1/build_target_objects.sh
```

This is the first target-architecture compile/link gate. It is still not a
final application link: the production RNG provider and the BSP's ALNK0
assembly ISR remain explicit external boundaries. It does not establish
RAM/Flash fit, DMA deadline, package validity or physical playback.

## RNG source decision

The pinned BSP documents TIMER4 as a free-running 24 MHz time base measured
on FM-1 hardware, but a timer count is not itself an entropy source. Its
initial value may be deterministic if the application starts it from zero.
The alternate BLE register RNG helper is explicitly marked untested on a
physical FM-1 and depends on radio/baseband hardware. Neither is silently
selected as the production provider. The LXR RNG boundary remains open until
a safe non-cryptographic seed/source is demonstrated on the device; the
test-only seeded xorshift provider remains host-only.


The first real target run passed in GitHub Actions:
`target-pi32v2` compiled the six-voice DSP and ALNK0 host and linked their
objects together with the JieLi pi32v2 linker. The job uses the AC79 newlib
headers at pinned SDK commit `e30b1ee375d1f2993fc23bf92c8b99006a6e5f9d`;
no SDK implementation or LXR sound code was modified.

The target relocatable object still reports external dependencies that are
intentionally not hidden by this gate: LXR production RNG (`lxr_fm1_rng_*`),
pi32v2 compiler-runtime arithmetic helpers (`__*sf*` / `__*df*`), C runtime
`memset`, and application/BSP fault-vector hooks (`fm1_fault`,
`fm1_fatal_stubs`, `isr_alnk0`). These must be resolved in the eventual
application link. The target pass proves target compilation and object
compatibility only; it does not prove final memory placement, audio timing,
firmware packaging or real-device playback.

## Verified six-voice render checkpoint

The host regression `test_dsp_render.sh` now builds the pinned original DSP
object set, links the deterministic RNG provider from `tests/` only, and
triggers each voice independently through the original `mixer_calcNextSampleBlock()`.
The current GCC and Clang CI runs both pass the host compatibility suite;
the Clang render regression reports non-zero output for Drum 1, Drum 2,
Drum 3, Snare, Cymbal and HiHat. The deterministic provider is never part of
the production target object manifest.

The pi32v2 target job compiles the six-voice DSP with the AC791N r3
single-precision FPU flags (`-mcpu=r3 -mfprev1`). The target gate rejects
software float/double helper references; the current DSP object set passes
without them. The original LXR filter/LFO float literals that promoted
calculations to software double are suffixed in generated FM-1 copies only;
the equations and DSP structure are unchanged.

The target job also compiles the CPU0 ALNK0 host and the pinned BSP's ALNK0
assembly wrapper. The relocatable link resolves `isr_alnk0`; the TIMER5
wrapper remains with the application's system-tick path. Remaining external
symbols are the production RNG provider, `memset`, and the application's
fault/vector hooks. The full app supplies the latter hooks and C runtime;
the production RNG source is still open.

An application bridge now renders 32-frame Q15 blocks by calling the original
16-frame LXR mixer twice. The existing Felucca `audio.c` path owns the single
DMA/ISR, USB tap and final 24-bit scaling; the standalone LXR audio-host
scaffold must not be linked beside it.

This is still not a completed application link or installable image. RAM/Flash
fit, worst-case audio deadline, final package validity and physical FM-1
playback remain unverified.

## Diagnostic audio image built

A full FM-1 application link and `.fwsc` package now pass in the
`lxr-fm1-diagnostic` Actions artifact (run 48569795063). The image is
153,872 bytes; `.data + .bss` is 9,820 / 73,728 bytes and the pool is
0 / 368,640 bytes. The packaged `felucca.fwsc` is 610,286 bytes with
identity `FM-1_900`.

This is an audio-only diagnostic boot, not the final instrument UI or
sequencer. It routes the original six LXR voices through Felucca's existing
single ALNK0 DMA/ISR and triggers Drum 1–3, Snare, Cymbal and HiHat in turn
every 250 ms. The diagnostic build omits the old UI and old synth path to
keep the image small; it does not change the original LXR voice algorithms.

The image explicitly opts into `lxr_fm1_rng_hw_probe.c`, which reads the
two candidate BLE/baseband RNG registers documented by the pinned BSP.
That hardware source is not yet validated on a physical FM-1, so this is a
probe-only build, not a production RNG decision. The host tests and target
build pass, but actual FM-1 playback, noise quality and audio deadline still
require a device test.


## Current FM-1 audio RNG provider

The diagnostic application no longer reads the experimental BLE/baseband RNG
registers. The build links `lxr_fm1_rng_timer.c`, which seeds a small
xorshift32 generator from the FM-1 free-running TIMER4 count. This keeps the
LXR random API available without powering up or touching the unverified BLE
radio/baseband path. The generator is for audio variation only; TIMER4 is a
time source, not a physical entropy source, so this is not cryptographic
randomness and the sequence may be repeatable across boots with similar
startup timing. The old `lxr_fm1_rng_hw_probe.c` remains an isolated
experiment and is not linked by the normal diagnostic build.

The host RNG test now injects a known timer sample and verifies nonzero,
changing output, repeatability for the same seed, and a different sequence
for a different seed. This checks the PRNG contract, not the entropy of the
physical timer or the audible noise quality. The physical FM-1 test must
still confirm stable playback, noise character and audio deadline.
