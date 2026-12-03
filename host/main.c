/* nesx's native reference: the frame hashes gasm's NES guest prints (quit_at). */
#include <stdio.h>
#include <stdlib.h>
#include "nesx.h"

static unsigned fnv(const unsigned char *b, int n, unsigned h) {
  for (int i = 0; i < n; i++) h = (h ^ b[i]) * 0x01000193u;
  return h;
}

int main(int argc, char **argv) {
  if (argc < 3) return fprintf(stderr, "usage: nesx-host rom.nes quit_at [every]\n"), 2;
  FILE *f = fopen(argv[1], "rb");
  if (!f) return perror(argv[1]), 2;
  static unsigned char rom[4 << 20];
  int n = (int)fread(rom, 1, sizeof rom, f);
  fclose(f);
  int quit = atoi(argv[2]), every = argc > 3 ? atoi(argv[3]) : 60;
  int r = nesx_load(rom, n);
  if (r) return printf("load: %d (mapper %d)\n", r, nesx_mapper()), 1;
  for (int i = 1; i <= quit; i++) {
    unsigned pad = (i / 30) % 4 == 1 ? 0x08 : 0; /* press Start now and then, so games leave their title */
    nesx_frame(1, pad, 0);
    if (i % every == 0 || i == quit) {
      unsigned h = 0x811c9dc5u;
      for (int y = 0; y < NESX_H_; y++) h = fnv(NESX_ROW(y), NESX_W, h);
      printf("frame %d %08x\n", i, h);
    }
  }
  const char *dump = getenv("NESX_DUMP"); /* the last frame as raw RGB, 256 x 240 */
  if (dump && (f = fopen(dump, "wb"))) {
    const unsigned char *pal = nesx_palette();
    for (int y = 0; y < NESX_H_; y++)
      for (int x = 0; x < NESX_W; x++) fwrite(pal + NESX_ROW(y)[x] * 3, 1, 3, f);
    fclose(f);
  }
  return 0;
}
