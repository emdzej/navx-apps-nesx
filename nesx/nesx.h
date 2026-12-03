/*
 * nesx: nofrendo's NES core behind a small frontend API (navx #83).
 * The frontend owns everything outside the console: the ROM bytes, the
 * picture (an 8-bit index per pixel into nesx_palette), the pads and the
 * battery RAM. No files, no clock, no sound in here.
 */
#ifndef NESX_H
#define NESX_H

#define NESX_W 256
#define NESX_H_ 240

/* nesx_load's errors */
enum { NESX_OK, NESX_BAD_ROM = -1, NESX_MAPPER = -2, NESX_MEMORY = -3 };

/**
 * Power on with a ROM (an iNES file in memory, kept by the caller until
 * nesx_unload). Power-on RAM is zeroed, so runs repeat exactly.
 * @return NESX_OK, or an error (nesx_mapper() says which mapper).
 */
int nesx_load(const unsigned char *rom, int len);
void nesx_unload(void);
int nesx_mapper(void);

/**
 * One frame (one NTSC field, 262 lines). pad1/pad2: the buttons held, the
 * NES's own bits (A 0x01, B 0x02, Select 0x04, Start 0x08, up, down, left,
 * right 0x80: the low byte of navx's NXI_*). draw 0: emulate without
 * writing the picture (frame skip).
 */
void nesx_frame(int draw, unsigned pad1, unsigned pad2);

/**
 * The picture: NESX_H_ rows of NESX_W indices into nesx_palette, at
 * NESX_ROW(y). The PPU draws into the rows directly (no copy), with 8
 * bytes of overdraw on each side, so a row is NESX_STRIDE bytes.
 */
#define NESX_STRIDE (NESX_W + 16)
extern unsigned char nesx_screen[NESX_H_][NESX_STRIDE];
#define NESX_ROW(y) (nesx_screen[y] + 8)
/** The palette: 256 RGB triples (8 bits each), for every index nesx_screen holds. */
const unsigned char *nesx_palette(void);

/** Battery RAM: the bytes (8 kB) if the cart keeps it, else NULL. */
unsigned char *nesx_sram(int *len);

#endif
