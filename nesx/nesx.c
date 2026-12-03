/*
 * nesx: the frontend glue for nofrendo's core (see nesx.h). Everything
 * nofrendo expects from its OS layer (osd_*), its GUI (gui_*) and its
 * video driver (vid_*) is here as no more than the core needs.
 */
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include "noftypes.h"
#include "nes.h"
#include "nes_rom.h"
#include "nes_pal.h"
#include "nesinput.h"
#include "osd.h"
#include "gui.h"
#include "nesx.h"

unsigned char nesx_screen[NESX_H_][NESX_STRIDE] __attribute__((aligned(4)));
static unsigned char scratch[NESX_STRIDE] __attribute__((aligned(4))); /* the lines not drawn */

static nes_t *machine;
static const unsigned char *rom_bytes;
static int last_mapper = -1, drawing;
static nesinput_t pads[2] = { { INP_JOYPAD0, 0 }, { INP_JOYPAD1, 0 } };

/* the OS layer */
char *osd_getromdata(const char *name) { (void)name; return (char *)rom_bytes; }
void osd_unloadromdata(void) {}
void osd_fullname(char *fullname, const char *shortname) { strncpy(fullname, shortname, PATH_MAX); }
char *osd_newextension(char *string, char *ext) { (void)ext; return string; }
int osd_installtimer(int f, void *func, int fs, void *c, int cs) { (void)f, (void)func, (void)fs, (void)c, (void)cs; return 0; }
int osd_nofrendo_ticks(void) { return 0; }
void osd_getinput(void) {}
void osd_setsound(void (*play)(void *b, int l)) { (void)play; }
void osd_getsoundinfo(sndinfo_t *info) { info->sample_rate = 22050, info->bps = 8; }

/* the GUI: none */
void gui_tick(int ticks) { (void)ticks; }
void gui_setrefresh(int f) { (void)f; }
void gui_sendmsg(int color, char *format, ...) { (void)color, (void)format; }
int gui_init(void) { return 0; }
void gui_shutdown(void) {}
void gui_frame(bool draw) { (void)draw; }
void gui_togglefps(void) {}
void gui_togglegui(void) {}
void gui_togglewave(void) {}
void gui_togglepattern(void) {}
void gui_toggleoam(void) {}
void gui_decpatterncol(void) {}
void gui_incpatterncol(void) {}
void gui_savesnap(void) {}
void gui_togglesprites(void) {}
void gui_togglefs(void) {}
void gui_displayinfo(void) {}
void gui_toggle_chan(int chan) { (void)chan; }
void gui_setfilter(int f) { (void)f; }
void vid_flush(void) {}
rgb_t gui_pal[GUI_TOTALCOLORS]; /* no GUI: black */
static unsigned char pal_rgb[256 * 3];
void vid_setpalette(rgb_t *pal) { /* the PPU's 256 entries (64 colours, three times, and the GUI's) */
  for (int i = 0, k = 0; i < 256; i++, k += 3) pal_rgb[k] = (unsigned char)pal[i].r, pal_rgb[k + 1] = (unsigned char)pal[i].g, pal_rgb[k + 2] = (unsigned char)pal[i].b;
}

/* Where the core draws a line: its row of the picture, or scratch (8 bytes of overdraw on each side). */
uint8 *nesx_line(int scanline, bool draw_flag) {
  return draw_flag && scanline >= 0 && scanline < NESX_H_ ? NESX_ROW(scanline) : scratch + 8;
}


int nesx_load(const unsigned char *rom, int len) {
  nesx_unload();
  if (len < 16 || memcmp(rom, "NES\x1a", 4)) return NESX_BAD_ROM;
  last_mapper = (rom[6] >> 4) | (rom[7] & 0xf0);
  machine = nes_create();
  if (!machine) return NESX_MEMORY;
  rom_bytes = rom;
  if (nes_insertcart("rom", machine)) { /* nes_insertcart destroyed it */
    machine = NULL;
    return mmc_peek(last_mapper) ? NESX_BAD_ROM : NESX_MAPPER;
  }
  input_register(&pads[0]);
  input_register(&pads[1]);
  return NESX_OK;
}

void nesx_unload(void) {
  if (machine) nes_destroy(&machine);
  machine = NULL;
}

int nesx_mapper(void) { return last_mapper; }

void nesx_frame(int draw, unsigned pad1, unsigned pad2) {
  if (!machine) return;
  pads[0].data = (int)(pad1 & 0xff), pads[1].data = (int)(pad2 & 0xff);
  drawing = draw;
  nes_renderframe(draw ? true : false);
}

const unsigned char *nesx_palette(void) { return pal_rgb; }

unsigned char *nesx_sram(int *len) {
  if (!machine || !machine->rominfo || !(machine->rominfo->flags & ROM_FLAG_BATTERY) || !machine->rominfo->sram) return *len = 0, NULL;
  *len = 0x2000;
  return machine->rominfo->sram;
}
