#ifndef IMQL_FB_H
#define IMQL_FB_H

#include "types.h"

/*
 * Framebuffer en el formato nativo del QL, modo 4 (512 x 256, 4 colores):
 *   - 128 bytes por linea, 256 lineas, 32768 bytes en total.
 *   - Cada palabra de 16 bits contiene 8 pixeles: el byte par aporta un bit
 *     de color y el byte impar el otro. El pixel de mas a la izquierda es el
 *     bit 7 de cada byte.
 *   - Codigos de color: 0 negro, 1 rojo, 2 verde, 3 blanco.
 *
 * El juego es monocromo: solo se usan COL_BLACK (0) y COL_WHITE (3), con lo
 * que no importa que byte lleva cada plano de color. (Ver docs/NOTAS_QL.md:
 * el reparto exacto de planos esta pendiente de verificar en el emulador.)
 */
#define FB_W      512
#define FB_H      256
#define FB_STRIDE 128
#define FB_SIZE   32768

#define COL_BLACK 0
#define COL_RED   1
#define COL_GREEN 2
#define COL_WHITE 3
#define FB_SPRITE_W 8

void fb_clear(u8 *fb);
u32 fb_checksum(const u8 *fb);
void fb_pset(u8 *fb, i16 x, i16 y, u8 col);
void fb_hline(u8 *fb, i16 x, i16 y, i16 w, u8 col);
void fb_vline(u8 *fb, i16 x, i16 y, i16 h, u8 col);
void fb_rect(u8 *fb, i16 x, i16 y, i16 w, i16 h, u8 col);       /* relleno */
void fb_frame(u8 *fb, i16 x, i16 y, i16 w, i16 h, u8 col);      /* contorno */
u8 fb_getpixel(const u8 *fb, i16 x, i16 y);
void fb_sprite_save(const u8 *fb, i16 x, i16 y, i16 h, u8 *background);
void fb_sprite_restore(u8 *fb, i16 x, i16 y, i16 h, const u8 *background);
void fb_sprite_draw(u8 *fb, i16 x, i16 y, i16 h, const u8 *rows, const u8 *mask, u8 col);

/*
 * Sprite monocromo de 8 pixeles de ancho, alineado a 8 en X (x se trunca a
 * multiplo de 8). rows[] tiene h bytes, un bit por pixel. Los bits a 1 se
 * pintan en blanco (OR); los 0 no tocan el fondo.
 */
void fb_blit8(u8 *fb, i16 x, i16 y, i16 h, const u8 *rows);

#endif
