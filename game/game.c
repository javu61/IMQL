#include "fb.h"
#include "platform.h"

#define SPRITE_H 8
#define SPRITE_BG_SIZE (FB_SPRITE_W * SPRITE_H)
#define DEMO_FRAMES 360
#define MOVE_X 4
#define GRAVITY 1
#define JUMP_VY (-24)
#define FIXED_SCALE 8
#define ROOM_LEFT 17
#define ROOM_RIGHT 494
#define ROOM_TOP 17
#define ROOM_BOTTOM 238
#define ROOM1_SOLID_COUNT 5
#define ROOM2_SOLID_COUNT 5
#define MAX_SOLIDS 6
#define ELEVATOR_MIN_Y 96
#define ELEVATOR_MAX_Y 160

typedef struct {
    i16 x;
    i16 y;
    i16 w;
    i16 h;
} RoomRect;

static const RoomRect room1_solids[ROOM1_SOLID_COUNT] = {
    {16, 224, 480, 8},
    {48, 96, 160, 4},
    {256, 160, 160, 4},
    {320, 80, 128, 4},
    {224, 96, 4, 64}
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

static RoomRect elevator = {24, 96, 24, 4};
static i16 elevator_direction;
static u8 current_room;
static RoomRect room_solids[MAX_SOLIDS];
static int room_solid_count;
static i16 sprite_x;
static i16 sprite_y;
static i16 player_vx;
static i16 player_vy;
static i16 player_y_fixed;
static int player_on_ground;
static u8 sprite_background[SPRITE_BG_SIZE];

static void load_room(u8 room)
{
    int i;

    current_room = room;
    if (room == 0) {
        for (i = 0; i < ROOM1_SOLID_COUNT; ++i) {
            room_solids[i] = room1_solids[i];
        }
        room_solid_count = ROOM1_SOLID_COUNT;
        room_solids[room_solid_count] = elevator;
        ++room_solid_count;
    } else {
        for (i = 0; i < ROOM2_SOLID_COUNT; ++i) {
            room_solids[i] = room2_solids[i];
        }
        room_solid_count = ROOM2_SOLID_COUNT;
    }
}

static void draw_room(u8 *fb)
{
    fb_clear(fb);
    fb_frame(fb, 16, 16, 480, 224, COL_WHITE);
    fb_rect(fb, 16, 224, 480, 8, COL_WHITE);
    if (current_room == 0) {
        fb_rect(fb, 48, 96, 160, 4, COL_WHITE);
        fb_rect(fb, 256, 160, 160, 4, COL_WHITE);
        fb_rect(fb, 320, 80, 128, 4, COL_WHITE);
        fb_rect(fb, 224, 96, 4, 64, COL_WHITE);
        fb_rect(fb, elevator.x, elevator.y, elevator.w, elevator.h, COL_WHITE);
    } else {
        fb_rect(fb, 64, 128, 128, 4, COL_WHITE);
        fb_rect(fb, 288, 96, 128, 4, COL_WHITE);
        fb_rect(fb, 384, 176, 96, 4, COL_WHITE);
        fb_rect(fb, 224, 128, 4, 64, COL_WHITE);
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

static void move_elevator(u8 *fb)
{
    i16 old_y;
    i16 dy;
    int carry;

    if (current_room != 0) {
        return;
    }
    carry = player_on_ground && sprite_supported_by(sprite_x, sprite_y, &elevator);
    if (elevator_direction == 0) {
        if (!carry) {
            return;
        }
        elevator_direction = 1;
    }

    old_y = elevator.y;
    elevator.y = (i16)(elevator.y + elevator_direction);
    if (elevator.y <= ELEVATOR_MIN_Y) {
        elevator.y = ELEVATOR_MIN_Y;
        elevator_direction = 1;
    } else if (elevator.y >= ELEVATOR_MAX_Y) {
        elevator.y = ELEVATOR_MAX_Y;
        elevator_direction = -1;
    }
    dy = (i16)(elevator.y - old_y);
    room_solids[ROOM1_SOLID_COUNT] = elevator;
    if (dy == 0) {
        return;
    }

    fb_rect(fb, elevator.x, old_y, elevator.w, elevator.h, COL_BLACK);
    fb_rect(fb, elevator.x, elevator.y, elevator.w, elevator.h, COL_WHITE);
    if (carry && player_on_ground) {
        move_sprite(fb, sprite_x, (i16)(sprite_y + dy));
        player_y_fixed = (i16)(sprite_y * FIXED_SCALE);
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
    elevator.y = ELEVATOR_MIN_Y;
    elevator_direction = 0;
    set_room(0, 64, 88, fb);
}

void game_frame(u8 *fb, u16 keys)
{
    i16 nx;
    i16 ny;
    i16 old_y;
    i16 dy;
    int i;

    if (player_on_ground) {
        if (current_room == 0 && (keys & KEY_RIGHT) &&
            sprite_x == ROOM_RIGHT - FB_SPRITE_W + 1) {
            set_room(1, 32, 216, fb);
            return;
        }
        if (current_room == 1 && (keys & KEY_LEFT) && sprite_x == ROOM_LEFT) {
            set_room(0, 456, 216, fb);
            return;
        }
    }

    move_elevator(fb);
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
            for (i = 0; i < room_solid_count; ++i) {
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
    if (frame < 8) {
        return KEY_LEFT;
    }
    if (frame < 60) {
        return 0;
    }
    if (frame < 240) {
        return KEY_RIGHT;
    }
    if (frame < 250) {
        return 0;
    }
    if (frame < 330) {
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
