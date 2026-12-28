#include "tower_scroller.h"
#include "plataforma.h"
#include "fb.h"

#define SIDE_W 80
#define SIDE_H 192
#define PATTERN_H 32
#define SIDE_STRIDE ((SIDE_W / 4) * 2)
#define LEFT_X 8
#define RIGHT_X 168
#define VIEW_Y 0
#define CABIN_X 104
#define CABIN_W 48

static u8 pattern[PATTERN_H * SIDE_STRIDE];
static int scroll_offset;
static int scroll_direction = 1;
static int last_offset = -1;

static u8 tile_color_bits(u8 col)
{
    return (u8)(((col & 4) ? 0x08 : 0) | (col & 3));
}

static void tile_pset(int x, int y, u8 col)
{
    u8 *p;
    u8 shift;
    u8 mask;
    u8 bits;
    u8 high;
    u8 low;

    if (x < 0 || x >= SIDE_W || y < 0 || y >= PATTERN_H) {
        return;
    }
    p = pattern + y * SIDE_STRIDE + (x >> 2) * 2;
    shift = (u8)(6 - (x & 3) * 2);
    mask = (u8)(3 << shift);
    bits = tile_color_bits(col);
    high = (u8)((bits >> 2) & 3);
    low = (u8)(bits & 3);
    p[0] = (u8)((p[0] & (u8)~mask) | (u8)(high << shift));
    p[1] = (u8)((p[1] & (u8)~mask) | (u8)(low << shift));
}

static void tile_hline(int x, int y, int w, u8 col)
{
    int xx;

    for (xx = 0; xx < w; ++xx) {
        tile_pset(x + xx, y, col);
    }
}

static void pattern_init(void)
{
    int x;
    int y;
    int value;

    for (y = 0; y < PATTERN_H; ++y) {
        for (x = 0; x < SIDE_W; ++x) {
            if (y < 8 || y >= 28) {
                value = (x * 7 + y * 13 + (x * y) % 17) % 19;
                if (value < 5) {
                    tile_pset(x, y, COL_YELLOW);
                } else if (value < 8) {
                    tile_pset(x, y, COL_RED);
                } else {
                    tile_pset(x, y, COL_MAGENTA);
                }
            } else if (y < 12 || y >= 24) {
                tile_pset(x, y, ((x / 4 + y) & 1) ? COL_YELLOW : COL_RED);
            } else if (x % 16 == 0 || x % 16 == 15) {
                tile_pset(x, y, COL_BLACK);
            } else {
                tile_pset(x, y, COL_GREEN);
            }
        }
    }
    tile_hline(0, 12, SIDE_W, COL_WHITE);
    tile_hline(0, 23, SIDE_W, COL_WHITE);
}

static void draw_central(void)
{
    u8 *fb;

    fb = plat_fb();
    fb_rect(fb, CABIN_X - 4, 0, CABIN_W + 8, SIDE_H, COL_BLACK);
    fb_rect(fb, CABIN_X, 32, CABIN_W, 96, COL_YELLOW);
    fb_frame(fb, CABIN_X, 32, CABIN_W, 96, COL_RED);
    fb_vline(fb, CABIN_X + 12, 0, 32, COL_WHITE);
    fb_vline(fb, CABIN_X + CABIN_W - 12, 0, 32, COL_WHITE);
}

static void copy_row(u8 *dst, const u8 *src)
{
    u16 *d;
    const u16 *s;
    int i;

    d = (u16 *)dst;
    s = (const u16 *)src;
    for (i = 0; i < SIDE_STRIDE / 2; ++i) {
        d[i] = s[i];
    }
}

void tower_scroller_init(void)
{
    pattern_init();
    fb_clear(plat_fb());
    draw_central();
    scroll_offset = 0;
    scroll_direction = 1;
    last_offset = -1;
    tower_scroller_draw();
    plat_present();
}

void tower_scroller_advance(int direction)
{
    if (direction < 0) {
        scroll_direction = -1;
    } else if (direction > 0) {
        scroll_direction = 1;
    }
    scroll_offset += scroll_direction;
    if (scroll_offset >= PATTERN_H) {
        scroll_offset = PATTERN_H - 1;
        scroll_direction = -1;
    } else if (scroll_offset < 0) {
        scroll_offset = 0;
        scroll_direction = 1;
    }
}

void tower_scroller_draw(void)
{
    u8 *fb;
    int side;
    int row;
    int src_row;
    int x;

    if (last_offset == scroll_offset) {
        return;
    }
    fb = plat_fb();
    for (side = 0; side < 2; ++side) {
        x = side == 0 ? LEFT_X : RIGHT_X;
        src_row = scroll_offset;
        for (row = 0; row < SIDE_H; ++row) {
            copy_row(fb + (VIEW_Y + row) * FB_STRIDE + (x >> 2) * 2,
                     pattern + src_row * SIDE_STRIDE);
            ++src_row;
            if (src_row >= PATTERN_H) {
                src_row = 0;
            }
        }
    }
    last_offset = scroll_offset;
}
