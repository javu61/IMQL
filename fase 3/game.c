#include "game.h"
#include "fb.h"
#include "platform.h"

#define SPRITE_H 8
#define SPRITE_BG_SIZE (FB_SPRITE_W * SPRITE_H)
#define DEMO_FRAMES 120
#define MOVE_X 3
#define MOVE_Y 2

static const u8 sprite_rows[SPRITE_H] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

static const u8 sprite_mask[SPRITE_H] = {
    0x18, 0x3C, 0x7E, 0xFF, 0xFF, 0x7E, 0x3C, 0x18
};

static i16 sprite_x;
static i16 sprite_y;
static u8 sprite_background[SPRITE_BG_SIZE];

static void draw_background(u8 *fb)
{
    i16 x;
    i16 y;

    fb_clear(fb);
    fb_frame(fb, 0, 0, FB_W, FB_H, COL_WHITE);
    for (y = 32; y < 224; y += 16) {
        for (x = 32; x < 480; x += 16) {
            if (((((x - 32) / 16) + ((y - 32) / 16)) & 1) != 0) {
                fb_rect(fb, x, y, 8, 8, COL_WHITE);
            }
        }
    }
}

static void draw_sprite(u8 *fb)
{
    fb_sprite_draw(fb, sprite_x, sprite_y, SPRITE_H,
                   sprite_rows, sprite_mask, COL_WHITE);
}

static void move_sprite(u8 *fb, i16 nx, i16 ny)
{
    if (nx == sprite_x && ny == sprite_y) {
        return;
    }
    fb_sprite_restore(fb, sprite_x, sprite_y, SPRITE_H, sprite_background);
    sprite_x = nx;
    sprite_y = ny;
    fb_sprite_save(fb, sprite_x, sprite_y, SPRITE_H, sprite_background);
    draw_sprite(fb);
}

void game_init(u8 *fb)
{
    draw_background(fb);
    sprite_x = 64;
    sprite_y = 64;
    fb_sprite_save(fb, sprite_x, sprite_y, SPRITE_H, sprite_background);
    draw_sprite(fb);
}

void game_frame(u8 *fb, u16 keys)
{
    i16 nx;
    i16 ny;

    nx = sprite_x;
    ny = sprite_y;
    if (keys & KEY_LEFT) {
        nx = (i16)(nx - MOVE_X);
    }
    if (keys & KEY_RIGHT) {
        nx = (i16)(nx + MOVE_X);
    }
    if (keys & KEY_UP) {
        ny = (i16)(ny - MOVE_Y);
    }
    if (keys & KEY_DOWN) {
        ny = (i16)(ny + MOVE_Y);
    }
    if (nx < 0) {
        nx = 0;
    }
    if (nx > FB_W - FB_SPRITE_W) {
        nx = FB_W - FB_SPRITE_W;
    }
    if (ny < 0) {
        ny = 0;
    }
    if (ny > FB_H - SPRITE_H) {
        ny = FB_H - SPRITE_H;
    }
    move_sprite(fb, nx, ny);
}

u16 game_demo_keys(u16 frame)
{
    if (frame < 30) {
        return KEY_RIGHT;
    }
    if (frame < 60) {
        return KEY_DOWN;
    }
    if (frame < 90) {
        return KEY_LEFT;
    }
    if (frame < DEMO_FRAMES) {
        return KEY_UP;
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
