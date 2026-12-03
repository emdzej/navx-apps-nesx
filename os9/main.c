/*
 * nesx's OS-9 test program: gasm's frame-hash test (quit_at) on the unit's
 * CPU. nesxt <rom> <quit_at> [every]: runs quit_at frames, prints the hash
 * of the picture every `every` frames and at the end, then exits 0.
 * The same input as host/main.c, so the hashes must match it.
 */
#include <navx/os9.h>
#include <stdlib.h>
#include <string.h>
#include "nesx.h"

static void say(const char *s) { os9_write(1, s, strlen(s)); }
static void hex(u_int32 v) {
  char b[9];
  for (int i = 7; i >= 0; i--, v >>= 4) b[i] = "0123456789abcdef"[v & 15];
  b[8] = 0, say(b);
}
static int num(const char *s) {
  int n = 0;
  while (*s >= '0' && *s <= '9') n = (n << 3) + (n << 1) + (*s++ - '0');
  return n;
}
static void dec(u_int32 v) {
  char b[12];
  int i = 11;
  b[i] = 0;
  do {
    u_int32 q = 0, r = v; /* v / 10 without a divide */
    for (u_int32 bit = 1u << 28, d = 10u << 28; bit; bit >>= 1, d >>= 1)
      if (r >= d) r -= d, q |= bit;
    b[--i] = (char)('0' + r), v = q;
  } while (v);
  say(b + i);
}
static u_int32 fnv(const unsigned char *b, int n, u_int32 h) {
  for (int i = 0; i < n; i++) h = (h ^ b[i]) * 0x01000193u;
  return h;
}

int main(int argc, char **argv) {
  if (argc < 3) return say("usage: nesxt rom quit_at [every]\n"), 2;
  int p = os9_open(argv[1], 1);
  if (p < 0) return say("nesxt: can't open the ROM\n"), 2;
  int cap = 1 << 18, n = 0;
  unsigned char *rom = malloc(cap);
  for (int k; rom && (k = os9_read(p, rom + n, cap - n)) > 0;) {
    n += k;
    if (n == cap) rom = realloc(rom, cap <<= 1);
  }
  os9_close(p);
  if (!rom) return say("nesxt: no memory\n"), 2;
  int quit = num(argv[2]), every = argc > 3 ? num(argv[3]) : 60;
  int r = nesx_load(rom, n);
  if (r) return say("load: error, mapper "), dec((u_int32)nesx_mapper()), say("\n"), 1;
  say("loaded\n");
  for (int i = 1, e = 0, t = 0, ph = 0; i <= quit; i++) {
    if (++t == 30) t = 0, ph = (ph + 1) & 3; /* (i / 30) % 4 as host/main.c */
    nesx_frame(1, ph == 1 ? 0x08 : 0, 0);
    if (++e == every || i == quit) {
      e = 0;
      u_int32 h = 0x811c9dc5u;
      for (int y = 0; y < NESX_H_; y++) h = fnv(NESX_ROW(y), NESX_W, h);
      say("frame "), dec((u_int32)i), say(" "), hex(h), say("\n");
    }
  }
  return 0;
}
