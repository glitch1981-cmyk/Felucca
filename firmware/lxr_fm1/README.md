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
