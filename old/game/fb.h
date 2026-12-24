#ifndef IMQL_FB_H
#define IMQL_FB_H

#include "types.h"

/*
 * QL MODE 8: 256 x 256 píxeles físicos, 8 colores y 32768 bytes.
 * La API usa coordenadas lógicas de 512 x 256 para conservar el diseño del
 * juego; la coordenada física X se obtiene dividiendo la lógica entre 2.
 * Cada palabra de memoria contiene cuatro píxeles con bits G F R B.
 */
#define FB_W      512
#define FB_H      256
#define FB_MODE8_W 256
#define FB_STRIDE 128
#define FB_SIZE   32768

#define COL_BLACK   0
#define COL_BLUE    1
#define COL_RED     2
#define COL_MAGENTA 3
#define COL_GREEN   4
#define COL_CYAN    5
#define COL_YELLOW  6
#define COL_WHITE   7
#define FB_SPRITE_W 8

void fb_clear(u8 *fb);
void fb_fill(u8 *fb, u8 col);
u32 fb_checksum(const u8 *fb);
void fb_pset(u8 *fb, i16 x, i16 y, u8 col);
void fb_hline(u8 *fb, i16 x, i16 y, i16 w, u8 col);
void fb_vline(u8 *fb, i16 x, i16 y, i16 h, u8 col);
void fb_rect(u8 *fb, i16 x, i16 y, i16 w, i16 h, u8 col);
void fb_frame(u8 *fb, i16 x, i16 y, i16 w, i16 h, u8 col);
u8 fb_getpixel(const u8 *fb, i16 x, i16 y);
void fb_sprite_save(const u8 *fb, i16 x, i16 y, i16 h, u8 *background);
void fb_sprite_restore(u8 *fb, i16 x, i16 y, i16 h, const u8 *background);
void fb_sprite_draw(u8 *fb, i16 x, i16 y, i16 h, const u8 *rows, const u8 *mask, u8 col);
void fb_blit8(u8 *fb, i16 x, i16 y, i16 h, const u8 *rows);

#endif
