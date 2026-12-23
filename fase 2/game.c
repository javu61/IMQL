#include "game.h"
#include "fb.h"
#include "platform.h"

static void draw_color_bars(u8 *fb)
{
    fb_rect(fb, 0, 0, 128, 32, COL_BLACK);
    fb_rect(fb, 128, 0, 128, 32, COL_RED);
    fb_rect(fb, 256, 0, 128, 32, COL_GREEN);
    fb_rect(fb, 384, 0, 128, 32, COL_WHITE);
}

static void draw_horizontal_masks(u8 *fb)
{
    i16 i;

    for (i = 0; i < 8; i++) {
        fb_hline(fb, (i16)(16 + i), (i16)(40 + i), 24, COL_WHITE);
    }
}

static void draw_vertical_and_rectangles(u8 *fb)
{
    i16 i;
    i16 x;

    for (i = 0; i < 8; i++) {
        x = (i16)(160 + i * 16);
        fb_vline(fb, x, 40, 24, COL_WHITE);
        fb_rect(fb, x, 80, (i16)(1 + (i & 1)), 8, COL_WHITE);
    }
}

static void draw_checkers(u8 *fb)
{
    i16 x;
    i16 y;

    for (y = 160; y < 224; y++) {
        for (x = 0; x < 128; x++) {
            if (((x + y) & 1) == 0) {
                fb_pset(fb, x, y, COL_WHITE);
            }
        }
    }
    for (y = 160; y < 224; y += 2) {
        for (x = 128; x < 256; x += 2) {
            if (((((x - 128) / 2) + ((y - 160) / 2)) & 1) == 0) {
                fb_rect(fb, x, y, 2, 2, COL_WHITE);
            }
        }
    }
}

static void draw_patterns(u8 *fb)
{
    fb_clear(fb);
    draw_color_bars(fb);
    draw_horizontal_masks(fb);
    draw_vertical_and_rectangles(fb);
    fb_rect(fb, 3, 112, 37, 9, COL_WHITE);
    draw_checkers(fb);
    fb_frame(fb, 0, 0, FB_W, FB_H, COL_WHITE);
    fb_pset(fb, 0, 0, COL_RED);
    fb_pset(fb, FB_W - 1, 0, COL_GREEN);
    fb_pset(fb, 0, FB_H - 1, COL_GREEN);
    fb_pset(fb, FB_W - 1, FB_H - 1, COL_RED);
    fb_pset(fb, FB_W / 2, FB_H / 2, COL_WHITE);
    fb_hline(fb, 64, FB_H - 1, 384, COL_RED);
    fb_vline(fb, 500, 240, 16, COL_GREEN);
}

void game_init(u8 *fb)
{
    draw_patterns(fb);
}

void game_frame(u8 *fb, u16 keys)
{
    (void)fb;
    (void)keys;
}

u16 game_demo_keys(u16 frame)
{
    if (frame < 2) {
        return 0;
    }
    return KEY_QUIT;
}

void game_run(void)
{
    u8 *fb;
    u16 keys;

    plat_init();
    fb = plat_fb();
    game_init(fb);
    plat_present();

    for (;;) {
        keys = plat_keys();
        if (keys & KEY_QUIT) {
            break;
        }
        game_frame(fb, keys);
        plat_present();
        plat_wait_frame();
    }
    plat_shutdown();
}
