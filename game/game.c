#include "fb.h"
#include "platform.h"

#define SPRITE_H 8
#define SPRITE_BG_SIZE (FB_SPRITE_W * SPRITE_H)
#define DEMO_FRAMES 240
#define MOVE_X 4
#define GRAVITY 1
#define JUMP_VY (-24)
#define FIXED_SCALE 8
#define ROOM_LEFT 17
#define ROOM_RIGHT 494
#define ROOM_TOP 16
#define ROOM_BOTTOM 252
#define ROOM1_STATIC_SOLID_COUNT 16
#define ROOM2_SOLID_COUNT 5
#define ROOM1_ELEVADOR_COUNT 4
#define MAX_SOLIDS (ROOM1_STATIC_SOLID_COUNT + ROOM1_ELEVADOR_COUNT)
#define ELEVADOR_FLOOR_COUNT 6
#define ELEVADOR_FIXED_SCALE 64
#define ELEVADOR_TICKS_PER_FLOOR 75u

typedef struct {
    i16 x;
    i16 y;
    i16 w;
    i16 h;
} RoomRect;

static const RoomRect room1_solids[ROOM1_STATIC_SOLID_COUNT] = {
    {16, 64, 48, 8},
    {104, 64, 336, 8},
    {480, 64, 16, 8},
    {104, 124, 120, 8},
    {384, 124, 56, 8},
    {480, 124, 16, 8},
    {336, 156, 48, 8},
    {16, 188, 8, 8},
    {104, 188, 120, 8},
    {384, 188, 56, 8},
    {480, 188, 16, 8},
    {336, 220, 48, 8},
    {16, 244, 8, 8},
    {64, 244, 160, 8},
    {384, 244, 56, 8},
    {480, 244, 16, 8}
};

static const RoomRect room2_solids[ROOM2_SOLID_COUNT] = {
    {16, 224, 480, 8},
    {64, 128, 128, 4},
    {288, 96, 128, 4},
    {384, 176, 96, 4},
    {224, 128, 4, 64}
};

static const u8 sprite_rows[SPRITE_H] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

static const u8 sprite_mask[SPRITE_H] = {
    0x18, 0x3C, 0x7E, 0xFF, 0xFF, 0x7E, 0x3C, 0x18
};

static const i16 elevador_floor_y[ELEVADOR_FLOOR_COUNT] = {
    64, 124, 156, 188, 220, 244
};

static RoomRect elevadores[ROOM1_ELEVADOR_COUNT] = {
    {64, 64, 40, 8},
    {440, 64, 40, 8},
    {296, 156, 40, 8},
    {24, 188, 40, 8}
};

static const u8 elevador_initial_floor[ROOM1_ELEVADOR_COUNT] = {0, 0, 2, 3};
static u8 elevador_floor[ROOM1_ELEVADOR_COUNT];
static i16 elevador_y_fixed[ROOM1_ELEVADOR_COUNT];
static i16 elevador_start_y_fixed[ROOM1_ELEVADOR_COUNT];
static u16 elevador_elapsed_ticks[ROOM1_ELEVADOR_COUNT];
static u16 elevador_duration_ticks[ROOM1_ELEVADOR_COUNT];
static u8 elevador_target_floor[ROOM1_ELEVADOR_COUNT];
static u8 elevador_moving[ROOM1_ELEVADOR_COUNT];

static u8 current_room;
static RoomRect room_solids[MAX_SOLIDS];
static int room_solid_count;
static int room_static_count;
static i16 sprite_x;
static i16 sprite_y;
static i16 player_vx;
static i16 player_vy;
static i16 player_y_fixed;
static int player_on_ground;
static u8 sprite_background[SPRITE_BG_SIZE];
static u16 previous_vertical;

static void load_room(u8 room)
{
    int i;

    current_room = room;
    if (room == 0) {
        for (i = 0; i < ROOM1_STATIC_SOLID_COUNT; ++i) {
            room_solids[i] = room1_solids[i];
        }
        room_static_count = ROOM1_STATIC_SOLID_COUNT;
        room_solid_count = room_static_count;
        for (i = 0; i < ROOM1_ELEVADOR_COUNT; ++i) {
            room_solids[room_solid_count] = elevadores[i];
            ++room_solid_count;
        }
    } else {
        for (i = 0; i < ROOM2_SOLID_COUNT; ++i) {
            room_solids[i] = room2_solids[i];
        }
        room_static_count = ROOM2_SOLID_COUNT;
        room_solid_count = room_static_count;
    }
}

static void draw_wall(u8 *fb, i16 x, i16 y, i16 w, i16 h)
{
    i16 yy;

    fb_rect(fb, x, y, w, h, COL_YELLOW);
    for (yy = (i16)(y + 4); yy < y + h; yy = (i16)(yy + 16)) {
        fb_rect(fb, x, yy, w, 4, COL_BLACK);
    }
    fb_hline(fb, x, y, w, COL_WHITE);
}

static void draw_platform(u8 *fb, i16 x, i16 y, i16 w, i16 h)
{
    i16 xx;

    fb_rect(fb, x, y, w, h, COL_YELLOW);
    if (h > 2) {
        for (xx = (i16)(x + 4); xx < x + w - 4; xx = (i16)(xx + 16)) {
            fb_rect(fb, xx, (i16)(y + 1), 8, (i16)(h - 2), COL_BLACK);
        }
    }
    fb_hline(fb, x, y, w, COL_WHITE);
}

static void draw_elevador(u8 *fb, const RoomRect *r)
{
    i16 i;
    i16 j;

    fb_rect(fb, r->x, r->y, r->w, r->h, COL_YELLOW);
    for (j = 0; j < r->h; ++j) {
        for (i = 0; i < r->w; ++i) {
            if (((i + j) & 7) < 2) {
                fb_pset(fb, (i16)(r->x + i), (i16)(r->y + j), COL_BLACK);
            }
        }
    }
    fb_hline(fb, r->x, r->y, r->w, COL_WHITE);
}

static void draw_room(u8 *fb)
{
    int i;

    fb_fill(fb, COL_CYAN);
    fb_hline(fb, 0, 0, FB_W, COL_BLACK);
    fb_hline(fb, 0, FB_H - 1, FB_W, COL_BLACK);
    draw_wall(fb, 0, 16, 16, 236);
    draw_wall(fb, 496, 16, 16, 236);
    for (i = 0; i < room_static_count; ++i) {
        if (room_solids[i].w <= 8 && room_solids[i].h > 8) {
            draw_wall(fb, room_solids[i].x, room_solids[i].y,
                      room_solids[i].w, room_solids[i].h);
        } else {
            draw_platform(fb, room_solids[i].x, room_solids[i].y,
                          room_solids[i].w, room_solids[i].h);
        }
    }
    if (current_room == 0) {
        for (i = 0; i < ROOM1_ELEVADOR_COUNT; ++i) {
            draw_elevador(fb, &elevadores[i]);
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

static void redraw_room_and_sprite(u8 *fb)
{
    draw_room(fb);
    fb_sprite_save(fb, sprite_x, sprite_y, SPRITE_H, sprite_background);
    draw_sprite(fb);
}

static int sprite_overlaps(i16 x, i16 y, const RoomRect *r)
{
    return x < r->x + r->w && x + FB_SPRITE_W > r->x &&
           y < r->y + r->h && y + SPRITE_H > r->y;
}

static int sprite_supported_by(i16 x, i16 y, const RoomRect *r)
{
    return x < r->x + r->w && x + FB_SPRITE_W > r->x &&
           y + SPRITE_H == r->y;
}

static int sprite_collides(i16 x, i16 y)
{
    int i;

    for (i = 0; i < room_solid_count; ++i) {
        if (sprite_overlaps(x, y, &room_solids[i])) {
            return 1;
        }
    }
    return 0;
}

static int sprite_supported(i16 x, i16 y)
{
    int i;

    for (i = 0; i < room_solid_count; ++i) {
        if (sprite_supported_by(x, y, &room_solids[i])) {
            return 1;
        }
    }
    return 0;
}

static int elevador_blocked_at(int index, i16 y)
{
    int i;
    const RoomRect *e;

    e = &elevadores[index];
    for (i = 0; i < ROOM1_STATIC_SOLID_COUNT; ++i) {
        if (room1_solids[i].y < y + e->h &&
            room1_solids[i].y + room1_solids[i].h > y &&
            room1_solids[i].x < e->x + e->w &&
            room1_solids[i].x + room1_solids[i].w > e->x) {
            return 1;
        }
    }
    return 0;
}

static int elevador_has_contiguous_floor(int index, int level)
{
    int i;
    i16 y;
    const RoomRect *e;

    e = &elevadores[index];
    y = elevador_floor_y[level];
    for (i = 0; i < ROOM1_STATIC_SOLID_COUNT; ++i) {
        if (room1_solids[i].y == y &&
            (room1_solids[i].x + room1_solids[i].w == e->x ||
             room1_solids[i].x == e->x + e->w)) {
            return 1;
        }
    }
    return 0;
}

static int elevador_next_floor(int index, int direction)
{
    int level;

    level = (int)elevador_floor[index] + direction;
    while (level >= 0 && level < ELEVADOR_FLOOR_COUNT) {
        if (elevador_blocked_at(index, elevador_floor_y[level])) {
            return -1;
        }
        if (elevador_has_contiguous_floor(index, level)) {
            return level;
        }
        level += direction;
    }
    return -1;
}

static int elevador_path_blocked(int index, i16 old_y, i16 new_y)
{
    int i;
    i16 top;
    i16 bottom;
    const RoomRect *e;

    e = &elevadores[index];
    top = old_y < new_y ? old_y : new_y;
    bottom = old_y > new_y ? old_y : new_y;
    for (i = 0; i < ROOM1_STATIC_SOLID_COUNT; ++i) {
        if (room1_solids[i].x < e->x + e->w &&
            room1_solids[i].x + room1_solids[i].w > e->x &&
            room1_solids[i].y < bottom + e->h &&
            room1_solids[i].y + room1_solids[i].h > top) {
            return 1;
        }
    }
    return 0;
}

static void advance_elevador(int index)
{
    i16 start;
    i16 target;
    i32 current;
    u16 elapsed;
    u16 duration;

    start = elevador_start_y_fixed[index];
    target = (i16)(elevador_floor_y[elevador_target_floor[index]] *
                   ELEVADOR_FIXED_SCALE);
    elapsed = (u16)(elevador_elapsed_ticks[index] + 1u);
    duration = elevador_duration_ticks[index];
    elevador_elapsed_ticks[index] = elapsed;
    if (elapsed >= duration) {
        current = target;
        elevador_moving[index] = 0;
        elevador_floor[index] = elevador_target_floor[index];
    } else {
        current = (i32)start +
                  (((i32)target - (i32)start) * (i32)elapsed) /
                  (i32)duration;
    }
    elevador_y_fixed[index] = (i16)current;
    elevadores[index].y = (i16)(current / ELEVADOR_FIXED_SCALE);
}

static void update_elevadores(u8 *fb, u16 pressed)
{
    int i;
    int rider;
    int target_floor;
    int floor_count;
    int moved;
    i16 old_y;
    i16 dy;

    if (current_room != 0) {
        return;
    }
    rider = -1;
    if (player_on_ground) {
        for (i = 0; i < ROOM1_ELEVADOR_COUNT; ++i) {
            if (sprite_supported_by(sprite_x, sprite_y, &elevadores[i])) {
                rider = i;
                break;
            }
        }
    }
    if (pressed != 0 && pressed != (KEY_UP | KEY_DOWN) && rider >= 0 &&
        !elevador_moving[rider]) {
        target_floor = elevador_next_floor(rider, pressed == KEY_UP ? -1 : 1);
        if (target_floor >= 0 &&
            elevador_floor_y[target_floor] != elevadores[rider].y &&
            !elevador_path_blocked(rider, elevadores[rider].y,
                                   elevador_floor_y[target_floor])) {
            floor_count = target_floor - (int)elevador_floor[rider];
            if (floor_count < 0) {
                floor_count = -floor_count;
            }
            elevador_start_y_fixed[rider] = elevador_y_fixed[rider];
            elevador_elapsed_ticks[rider] = 0;
            elevador_duration_ticks[rider] =
                (u16)(floor_count * ELEVADOR_TICKS_PER_FLOOR);
            elevador_target_floor[rider] = (u8)target_floor;
            elevador_moving[rider] = 1;
        }
    }
    moved = 0;
    for (i = 0; i < ROOM1_ELEVADOR_COUNT; ++i) {
        if (!elevador_moving[i]) {
            continue;
        }
        old_y = elevadores[i].y;
        advance_elevador(i);
        dy = (i16)(elevadores[i].y - old_y);
        room_solids[ROOM1_STATIC_SOLID_COUNT + i] = elevadores[i];
        if (i == rider && player_on_ground) {
            sprite_y = (i16)(sprite_y + dy);
            player_y_fixed = (i16)(sprite_y * FIXED_SCALE);
        }
        if (dy != 0) {
            moved = 1;
        }
    }
    if (moved) {
        redraw_room_and_sprite(fb);
    }
}

static i16 fixed_to_pixels(i16 value)
{
    if (value < 0) {
        return (i16)(-((-value + FIXED_SCALE - 1) / FIXED_SCALE));
    }
    return (i16)(value / FIXED_SCALE);
}

static void set_room(u8 room, i16 x, i16 y, u8 *fb)
{
    load_room(room);
    draw_room(fb);
    sprite_x = x;
    sprite_y = y;
    player_vx = 0;
    player_vy = 0;
    player_y_fixed = (i16)(sprite_y * FIXED_SCALE);
    player_on_ground = 1;
    fb_sprite_save(fb, sprite_x, sprite_y, SPRITE_H, sprite_background);
    draw_sprite(fb);
}

void game_init(u8 *fb)
{
    int i;

    for (i = 0; i < ROOM1_ELEVADOR_COUNT; ++i) {
        elevador_floor[i] = elevador_initial_floor[i];
        elevadores[i].y = elevador_floor_y[elevador_initial_floor[i]];
        elevador_y_fixed[i] = (i16)(elevadores[i].y * ELEVADOR_FIXED_SCALE);
        elevador_start_y_fixed[i] = elevador_y_fixed[i];
        elevador_elapsed_ticks[i] = 0;
        elevador_duration_ticks[i] = 0;
        elevador_target_floor[i] = elevador_initial_floor[i];
        elevador_moving[i] = 0;
    }
    previous_vertical = 0;
    set_room(0, 136, 56, fb);
}

static void resolve_horizontal_collision(i16 *nx)
{
    if (sprite_collides(*nx, sprite_y)) {
        *nx = sprite_x;
        player_vx = 0;
    }
}

static void resolve_vertical_collisions(i16 *nx, i16 *ny, i16 old_y, i16 dy)
{
    int i;

    if (!player_on_ground) {
        if (dy != 0) {
            for (i = 0; i < room_solid_count; ++i) {
                if (sprite_overlaps(*nx, *ny, &room_solids[i])) {
                    if (dy > 0 && old_y + SPRITE_H <= room_solids[i].y) {
                        *ny = (i16)(room_solids[i].y - SPRITE_H);
                        player_vx = 0;
                        player_vy = 0;
                        player_on_ground = 1;
                    } else if (dy < 0 && old_y >= room_solids[i].y + room_solids[i].h) {
                        *ny = (i16)(room_solids[i].y + room_solids[i].h);
                        player_vy = 0;
                    } else {
                        *ny = old_y;
                        player_vy = 0;
                    }
                    player_y_fixed = (i16)(*ny * FIXED_SCALE);
                    break;
                }
            }
        }
        if (*ny < ROOM_TOP) {
            *ny = ROOM_TOP;
            player_y_fixed = (i16)(*ny * FIXED_SCALE);
        }
        if (*ny > ROOM_BOTTOM - SPRITE_H + 1) {
            *ny = (i16)(ROOM_BOTTOM - SPRITE_H + 1);
            player_y_fixed = (i16)(*ny * FIXED_SCALE);
        }
        if (player_on_ground) {
            player_y_fixed = (i16)(*ny * FIXED_SCALE);
        }
    }
}

void game_tick(u8 *fb, u16 keys)
{
    i16 nx;
    i16 ny;
    i16 old_y;
    i16 dy;
    u16 vertical;
    u16 pressed;

    vertical = keys & (KEY_UP | KEY_DOWN);
    pressed = (u16)(vertical & (u16)~previous_vertical);
    previous_vertical = vertical;

    if (player_on_ground) {
        if (current_room == 0 && (keys & KEY_RIGHT) &&
            sprite_x == ROOM_RIGHT - FB_SPRITE_W + 1) {
            set_room(1, 32, 216, fb);
            return;
        }
        if (current_room == 1 && (keys & KEY_LEFT) && sprite_x == ROOM_LEFT) {
            set_room(0, 104, 116, fb);
            return;
        }
    }

    update_elevadores(fb, pressed);
    nx = sprite_x;
    ny = sprite_y;
    old_y = sprite_y;
    dy = 0;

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
    resolve_horizontal_collision(&nx);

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
    }
    resolve_vertical_collisions(&nx, &ny, old_y, dy);

    move_sprite(fb, nx, ny);
}

u16 game_demo_keys(u16 tick)
{
    if (tick < 10) {
        return KEY_LEFT;
    }
    if (tick == 10) {
        return KEY_DOWN;
    }
    if (tick >= 170 && tick < 200) {
        return KEY_RIGHT;
    }
    if (tick < DEMO_FRAMES) {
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
        plat_cycle_begin();
        keys = plat_keys();
        if (keys & KEY_QUIT) {
            break;
        }
        game_tick(fb, keys);
        plat_present();
        plat_wait_cycle();
    }
    plat_shutdown();
}
