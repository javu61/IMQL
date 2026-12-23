#include "game.h"
#include "fb.h"
#include "platform.h"

#define SPRITE_H 8
#define SPRITE_BG_SIZE (FB_SPRITE_W * SPRITE_H)
#define DEMO_FRAMES 120
#define MOVE_X 4
#define GRAVITY 1
#define JUMP_VY (-24)
#define FIXED_SCALE 8
#define ROOM_LEFT 17
#define ROOM_RIGHT 494
#define ROOM_TOP 17
#define ROOM_BOTTOM 238
#define ROOM_SOLID_COUNT 5

typedef struct {
    i16 x;
    i16 y;
    i16 w;
    i16 h;
} RoomRect;

static const RoomRect room_solids[ROOM_SOLID_COUNT] = {
    {16, 224, 480, 8},
    {48, 96, 160, 4},
    {256, 160, 160, 4},
    {320, 80, 128, 4},
    {224, 96, 4, 128}
};

static const u8 sprite_rows[SPRITE_H] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

static const u8 sprite_mask[SPRITE_H] = {
    0x18, 0x3C, 0x7E, 0xFF, 0xFF, 0x7E, 0x3C, 0x18
};

static i16 sprite_x;
static i16 sprite_y;
static i16 player_vx;
static i16 player_vy;
static i16 player_y_fixed;
static int player_on_ground;
static u8 sprite_background[SPRITE_BG_SIZE];

static void draw_room(u8 *fb)
{
    fb_clear(fb);
    fb_frame(fb, 16, 16, 480, 224, COL_WHITE);
    fb_rect(fb, 16, 224, 480, 8, COL_WHITE);
    fb_rect(fb, 48, 96, 160, 4, COL_WHITE);
    fb_rect(fb, 256, 160, 160, 4, COL_WHITE);
    fb_rect(fb, 320, 80, 128, 4, COL_WHITE);
    fb_rect(fb, 224, 96, 4, 128, COL_WHITE);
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

static int sprite_overlaps(i16 x, i16 y, const RoomRect *r)
{
    return x < r->x + r->w && x + FB_SPRITE_W > r->x &&
           y < r->y + r->h && y + SPRITE_H > r->y;
}

static int sprite_collides(i16 x, i16 y)
{
    int i;

    for (i = 0; i < ROOM_SOLID_COUNT; ++i) {
        if (sprite_overlaps(x, y, &room_solids[i])) {
            return 1;
        }
    }
    return 0;
}

static int sprite_supported(i16 x, i16 y)
{
    int i;

    for (i = 0; i < ROOM_SOLID_COUNT; ++i) {
        if (x < room_solids[i].x + room_solids[i].w &&
            x + FB_SPRITE_W > room_solids[i].x &&
            y + SPRITE_H == room_solids[i].y) {
            return 1;
        }
    }
    return 0;
}

static i16 fixed_to_pixels(i16 value)
{
    if (value < 0) {
        return (i16)(-((-value + FIXED_SCALE - 1) / FIXED_SCALE));
    }
    return (i16)(value / FIXED_SCALE);
}

void game_init(u8 *fb)
{
    draw_room(fb);
    sprite_x = 64;
    sprite_y = 88;
    player_vx = 0;
    player_vy = 0;
    player_y_fixed = (i16)(sprite_y * FIXED_SCALE);
    player_on_ground = 1;
    fb_sprite_save(fb, sprite_x, sprite_y, SPRITE_H, sprite_background);
    draw_sprite(fb);
}

void game_frame(u8 *fb, u16 keys)
{
    i16 nx;
    i16 ny;
    i16 old_y;
    i16 dy;
    int i;

    nx = sprite_x;
    ny = sprite_y;
    old_y = sprite_y;

    if (player_on_ground) {
        if (keys & KEY_LEFT) {
            player_vx = (keys & KEY_RIGHT) ? 0 : -MOVE_X;
        } else if (keys & KEY_RIGHT) {
            player_vx = MOVE_X;
        } else if (!(keys & KEY_FIRE)) {
            player_vx = 0;
        }
    }
    nx = (i16)(nx + player_vx);
    if (nx < ROOM_LEFT) {
        nx = ROOM_LEFT;
    }
    if (nx > ROOM_RIGHT - FB_SPRITE_W + 1) {
        nx = ROOM_RIGHT - FB_SPRITE_W + 1;
    }
    if (sprite_collides(nx, sprite_y)) {
        nx = sprite_x;
        player_vx = 0;
    }

    if (player_on_ground) {
        if (!sprite_supported(nx, sprite_y)) {
            player_on_ground = 0;
        } else if (keys & KEY_FIRE) {
            player_vy = JUMP_VY;
            player_on_ground = 0;
        }
    }

    if (!player_on_ground) {
        player_y_fixed = (i16)(player_y_fixed + player_vy);
        player_vy = (i16)(player_vy + GRAVITY);
        ny = fixed_to_pixels(player_y_fixed);
        dy = (i16)(ny - old_y);
        if (dy != 0) {
            for (i = 0; i < ROOM_SOLID_COUNT; ++i) {
                if (sprite_overlaps(nx, ny, &room_solids[i])) {
                    if (dy > 0 && old_y + SPRITE_H <= room_solids[i].y) {
                        ny = room_solids[i].y - SPRITE_H;
                        player_vx = 0;
                        player_vy = 0;
                        player_on_ground = 1;
                    } else if (dy < 0 && old_y >= room_solids[i].y + room_solids[i].h) {
                        ny = room_solids[i].y + room_solids[i].h;
                        player_vy = 0;
                    } else {
                        ny = old_y;
                        player_vy = 0;
                    }
                    player_y_fixed = (i16)(ny * FIXED_SCALE);
                    break;
                }
            }
        }
        if (ny < ROOM_TOP) {
            ny = ROOM_TOP;
            player_y_fixed = (i16)(ny * FIXED_SCALE);
        }
        if (ny > ROOM_BOTTOM - SPRITE_H + 1) {
            ny = ROOM_BOTTOM - SPRITE_H + 1;
            player_y_fixed = (i16)(ny * FIXED_SCALE);
        }
        if (player_on_ground) {
            player_y_fixed = (i16)(ny * FIXED_SCALE);
        }
    }

    move_sprite(fb, nx, ny);
}

u16 game_demo_keys(u16 frame)
{
    if (frame < 10) {
        return KEY_RIGHT;
    }
    if (frame < 20) {
        return 0;
    }
    if (frame == 20) {
        return KEY_FIRE;
    }
    if (frame < 40) {
        return 0;
    }
    if (frame < 50) {
        return KEY_LEFT;
    }
    if (frame < 60) {
        return KEY_RIGHT;
    }
    if (frame < 80) {
        return 0;
    }
    if (frame < 90) {
        return KEY_LEFT;
    }
    if (frame < DEMO_FRAMES) {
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
