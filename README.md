# navx-apps-nesx: nofrendo's NES core for NavX

The NES core of [nofrendo](https://github.com/nwagyu/nofrendo) (Matthew
Conte and contributors), cut down and fixed for the NavX unit: an
OS-9000 program on an R3000-class MIPS I CPU with no FPU, built with the
NavX SDK. The NESX app (navx #83) is built on it.

## What changed from nofrendo

- `core/`: nofrendo's `src/nofrendo` as of 7973653, without the APU (sound),
  the GUI, save states and file access. Every change is marked `nesx:`:
  - 16-bit reads byte by byte (MIPS I traps on unaligned halfword loads);
  - the CPU cycles per scanline as integers (114, 114, 113), not a float;
  - the palette precomputed (no float or sin/cos at run time);
  - power-on RAM zeroed, so runs repeat exactly;
  - the trainer offset fixed (512 bytes early before).
- `nesx/`: a small frontend API (`nesx.h`): load a ROM from memory, run a
  frame with the pads, read the picture (palette indices) and battery RAM.
  No files, clock or sound inside.
- `host/`: the native reference, which prints frame hashes.
- `os9/`: the same test as an OS-9 program (`nesxt`), for the emulator and the unit.

## Licence

nofrendo's core is under the GNU Library General Public License version 2
(LGPL v2): [COPYING.LIB](COPYING.LIB), and each file's header. Our changes to it and the `nesx/`
glue are under the same licence.

An app that links this core statically into an OS-9 module must let its
users relink it with a changed core. NESX does it this way:

- this repository, with the core and our glue, is public;
- NESX ships its build of this source, plus the object files of its own
  code if that code stays private, so anyone can rebuild the module with
  a changed `nesx` and the NavX SDK.

## Building

- Native reference: `cc -O2 -w -DAUDIO=0 -Icore -Icore/nes -Icore/cpu -Icore/libsnss -Icore/sndhrdw -Inesx -o nesx-host host/main.c $(cat srcs.txt)`,
  then `./nesx-host <rom> <frames> [every]`. It prints the frame hashes; `NESX_DUMP=<file>` writes the last frame as raw RGB.
- For the unit: the NavX SDK builds `os9/main.c` (the test program) or an app
  with `nesx/nesx.c` and `srcs.txt`'s files, `-DAUDIO=0`, large data.

## ROMs

No ROMs here, ever: not in the repository, its tests or its fixtures.
Tests take a ROM by path (`NESX_ROM`).
