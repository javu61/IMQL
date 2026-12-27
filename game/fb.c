#include "fb.h"

static u8 color_bits(u8 col)
{
    return (u8)(((col & 4) ? 0x08 : 0) | (col & 3));
}

static u8 expand_pairs(u8 pair)
{
    return (u8)(((pair & 1) ? 0x55 : 0) | ((pair & 2) ? 0xAA : 0));
}

static u8 *pixel_address(u8 *fb, i16 x, i16 y)
{
    return fb + ((u16)y * FB_STRIDE) + ((u16)(x >> 2) << 1);
}

static u8 pixel_shift(i16 x)
{
    return (u8)(6 - (x & 3) * 2);
}

static void put_pixel(u8 *fb, i16 x, i16 y, u8 col)
{
    u8 *p;
    u8 shift;
    u8 mask;
    u8 bits;
    u8 high;
    u8 low;

    p = pixel_address(fb, x, y);
    shift = pixel_shift(x);
    mask = (u8)(3 << shift);
    bits = color_bits(col);
    high = (u8)((bits >> 2) & 3);
    low = (u8)(bits & 3);
    p[0] = (u8)((p[0] & (u8)~mask) | (u8)(high << shift));
    p[1] = (u8)((p[1] & (u8)~mask) | (u8)(low << shift));
}

void fb_fill(u8 *fb, u8 col)
{
    u32 i;
    u8 bits;
    u8 first;
    u8 second;

    bits = color_bits(col);
    first = expand_pairs((u8)((bits >> 2) & 3));
    second = expand_pairs((u8)(bits & 3));
    for (i = 0; i < (u32)FB_SIZE; i += 2) {
        fb[i] = first;
        fb[i + 1] = second;
    }
}

void fb_clear(u8 *fb)
{
    fb_fill(fb, COL_BLACK);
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
    put_pixel(fb, x, y, col);
}

u8 fb_getpixel(const u8 *fb, i16 x, i16 y)
{
    const u8 *p;
    u8 shift;
    u8 high;
    u8 low;
    u8 bits;

    if (x < 0 || x >= FB_W || y < 0 || y >= FB_H) {
        return COL_BLACK;
    }
    p = pixel_address((u8 *)fb, x, y);
    shift = pixel_shift(x);
    high = (u8)((p[0] >> shift) & 3);
    low = (u8)((p[1] >> shift) & 3);
    bits = (u8)((high << 2) | low);
    return (u8)((bits & 3) | ((bits & 8) ? 4 : 0));
}

static i16 put_run(u8 *fb, i16 x, i16 y, i16 w, u8 col)
{
    u8 *p;
    u8 shift;
    u8 count;
    u8 mask;
    u8 color;
    u8 high;
    u8 low;
    u8 high_bits;
    u8 low_bits;
    int i;

    p = pixel_address(fb, x, y);
    shift = pixel_shift(x);
    count = (u8)(4 - (x & 3));
    if (count > w) {
        count = (u8)w;
    }
    mask = (u8)(((1u << (count * 2)) - 1u) <<
                (shift - (count - 1) * 2));
    color = color_bits(col);
    high = (u8)((color >> 2) & 3);
    low = (u8)(color & 3);
    high_bits = 0;
    low_bits = 0;
    for (i = 0; i < count; ++i) {
        high_bits = (u8)(high_bits | (u8)(high << (shift - i * 2)));
        low_bits = (u8)(low_bits | (u8)(low << (shift - i * 2)));
    }
    p[0] = (u8)((p[0] & (u8)~mask) | (high_bits & mask));
    p[1] = (u8)((p[1] & (u8)~mask) | (low_bits & mask));
    return (i16)count;
}

void fb_hline(u8 *fb, i16 x, i16 y, i16 w, u8 col)
{
    i16 count;

    if (y < 0 || y >= FB_H || w <= 0) {
        return;
    }
    if (x < 0) {
        w = (i16)(w + x);
        x = 0;
    }
    if (x >= FB_W || w <= 0) {
        return;
    }
    if (x + w > FB_W) {
        w = (i16)(FB_W - x);
    }
    while (w > 0) {
        count = put_run(fb, x, y, w, col);
        x = (i16)(x + count);
        w = (i16)(w - count);
    }
}

void fb_vline(u8 *fb, i16 x, i16 y, i16 h, u8 col)
{
    i16 i;

    for (i = 0; i < h; ++i) {
        fb_pset(fb, x, (i16)(y + i), col);
    }
}

void fb_rect(u8 *fb, i16 x, i16 y, i16 w, i16 h, u8 col)
{
    i16 i;

    for (i = 0; i < h; ++i) {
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

void fb_sprite_save(const u8 *fb, i16 x, i16 y, i16 h, u8 *background)
{
    i16 row;
    i16 col;

    for (row = 0; row < h; ++row) {
        for (col = 0; col < FB_SPRITE_W; ++col) {
            background[row * FB_SPRITE_W + col] =
                fb_getpixel(fb, (i16)(x + col), (i16)(y + row));
        }
    }
}

void fb_sprite_restore(u8 *fb, i16 x, i16 y, i16 h, const u8 *background)
{
    i16 row;
    i16 col;

    for (row = 0; row < h; ++row) {
        for (col = 0; col < FB_SPRITE_W; ++col) {
            fb_pset(fb, (i16)(x + col), (i16)(y + row),
                    background[row * FB_SPRITE_W + col]);
        }
    }
}

void fb_sprite_draw(u8 *fb, i16 x, i16 y, i16 h, const u16 *rows, const u16 *mask, u8 col)
{
    i16 row;
    i16 column;
    u16 bit;

    for (row = 0; row < h; ++row) {
        for (column = 0; column < FB_SPRITE_W; ++column) {
            bit = (u16)(0x800 >> column);
            if ((mask[row] & bit) != 0 && (rows[row] & bit) != 0) {
                fb_pset(fb, (i16)(x + column), (i16)(y + row), col);
            }
        }
    }
}
