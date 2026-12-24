#include "fb.h"

/* Escribe los bits de 'mask' con el color 'col' en el par de bytes p[0], p[1]. */
static void put_mask(u8 *p, u8 mask, u8 col)
{
    u8 even = (u8)((col & 2) ? mask : 0);
    u8 odd  = (u8)((col & 1) ? mask : 0);

    p[0] = (u8)((p[0] & (u8)~mask) | even);
    p[1] = (u8)((p[1] & (u8)~mask) | odd);
}

void fb_clear(u8 *fb)
{
    u32 i;

    for (i = 0; i < (u32)FB_SIZE; i++) {
        fb[i] = 0;
    }
}

u32 fb_checksum(const u8 *fb)
{
    u32 sum;
    u32 i;

    sum = 0;
    for (i = 0; i < (u32)FB_SIZE; i++) {
        sum += (u32)fb[i];
    }
    return sum;
}

void fb_pset(u8 *fb, i16 x, i16 y, u8 col)
{
    if (x < 0 || x >= FB_W || y < 0 || y >= FB_H) {
        return;
    }
    put_mask(fb + ((u16)y << 7) + ((u16)(x >> 3) << 1),
             (u8)(0x80 >> (x & 7)), col);
}

void fb_hline(u8 *fb, i16 x, i16 y, i16 w, u8 col)
{
    i16 x1, xb, xb0, xb1;
    u8 m0, m1;
    u8 *row;

    if (y < 0 || y >= FB_H) {
        return;
    }
    if (x < 0) {
        w = (i16)(w + x);
        x = 0;
    }
    if (x + w > FB_W) {
        w = (i16)(FB_W - x);
    }
    if (w <= 0) {
        return;
    }

    x1  = (i16)(x + w - 1);
    xb0 = (i16)(x >> 3);
    xb1 = (i16)(x1 >> 3);
    m0  = (u8)(0xFF >> (x & 7));
    m1  = (u8)(0xFF << (7 - (x1 & 7)));
    row = fb + ((u16)y << 7);

    if (xb0 == xb1) {
        put_mask(row + ((u16)xb0 << 1), (u8)(m0 & m1), col);
        return;
    }
    put_mask(row + ((u16)xb0 << 1), m0, col);
    for (xb = (i16)(xb0 + 1); xb < xb1; xb++) {
        put_mask(row + ((u16)xb << 1), 0xFF, col);
    }
    put_mask(row + ((u16)xb1 << 1), m1, col);
}

void fb_vline(u8 *fb, i16 x, i16 y, i16 h, u8 col)
{
    i16 i;

    for (i = 0; i < h; i++) {
        fb_pset(fb, x, (i16)(y + i), col);
    }
}

void fb_rect(u8 *fb, i16 x, i16 y, i16 w, i16 h, u8 col)
{
    i16 i;

    for (i = 0; i < h; i++) {
        fb_hline(fb, x, (i16)(y + i), w, col);
    }
}

void fb_frame(u8 *fb, i16 x, i16 y, i16 w, i16 h, u8 col)
{
    fb_hline(fb, x, y, w, col);
    fb_hline(fb, x, (i16)(y + h - 1), w, col);
    fb_vline(fb, x, y, h, col);
    fb_vline(fb, (i16)(x + w - 1), y, h, col);
}

u8 fb_getpixel(const u8 *fb, i16 x, i16 y)
{
    const u8 *p;
    u8 mask;

    if (x < 0 || x >= FB_W || y < 0 || y >= FB_H) {
        return COL_BLACK;
    }
    p = fb + ((u16)y << 7) + ((u16)(x >> 3) << 1);
    mask = (u8)(0x80 >> (x & 7));
    return (u8)((((p[0] & mask) != 0) ? 2 : 0) |
                (((p[1] & mask) != 0) ? 1 : 0));
}

void fb_sprite_save(const u8 *fb, i16 x, i16 y, i16 h, u8 *background)
{
    i16 row;
    i16 col;

    for (row = 0; row < h; row++) {
        for (col = 0; col < FB_SPRITE_W; col++) {
            background[row * FB_SPRITE_W + col] =
                fb_getpixel(fb, (i16)(x + col), (i16)(y + row));
        }
    }
}

void fb_sprite_restore(u8 *fb, i16 x, i16 y, i16 h, const u8 *background)
{
    i16 row;
    i16 col;

    for (row = 0; row < h; row++) {
        for (col = 0; col < FB_SPRITE_W; col++) {
            fb_pset(fb, (i16)(x + col), (i16)(y + row),
                    background[row * FB_SPRITE_W + col]);
        }
    }
}

void fb_sprite_draw(u8 *fb, i16 x, i16 y, i16 h, const u8 *rows, const u8 *mask, u8 col)
{
    i16 row;
    i16 column;
    u8 bit;

    for (row = 0; row < h; row++) {
        for (column = 0; column < FB_SPRITE_W; column++) {
            bit = (u8)(0x80 >> column);
            if ((mask[row] & bit) != 0 && (rows[row] & bit) != 0) {
                fb_pset(fb, (i16)(x + column), (i16)(y + row), col);
            }
        }
    }
}

void fb_blit8(u8 *fb, i16 x, i16 y, i16 h, const u8 *rows)
{
    i16 i, yy;
    u8 *p;

    if (x < 0 || x >= FB_W) {
        return;
    }
    for (i = 0; i < h; i++) {
        yy = (i16)(y + i);
        if (yy < 0 || yy >= FB_H) {
            continue;
        }
        p = fb + ((u16)yy << 7) + ((u16)(x >> 3) << 1);
        p[0] = (u8)(p[0] | rows[i]);
        p[1] = (u8)(p[1] | rows[i]);
    }
}
