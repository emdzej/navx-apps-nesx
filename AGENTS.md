# Agent guidelines for navx-apps-nesx

nofrendo's NES core for NavX, LGPL v2: public (emdzej/navx-apps-nesx). The NESX app itself (drawing, pads, the
games disc) is private in navx-apps and builds this tree as a sibling (`NESX_DIR`, default ../navx-apps-nesx).

- Never put ROMs here, in tests or fixtures (the ROMs stay on /Volumes/dropbox/roms/nes); host tests take a ROM path.
- Mark every change to nofrendo's code `nesx:`; keep the LGPL notices and the README's list of changes current.
- The unit's CPU: MIPS I, no FPU, no unaligned loads; integers only at run time.
- `host/`: the native reference that prints frame hashes: the unit build must match it frame for frame.
- Build and test through navx-apps (`node tools/build.mjs nesx`, its tests); one concern per commit, push each tested
  increment.
