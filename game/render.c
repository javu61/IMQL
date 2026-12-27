#include "plataforma.h"
#include "fb.h"

#define ROOM_X 8
#define ROOM_Y 0
#define ROOM_W (SALA_COLS * BLOQUE_PIXEL)
#define ROOM_H (SALA_FILAS * BLOQUE_PIXEL)
#define HUD_Y  ROOM_H
#define CACHE_W JUG_ANCHO
#define CACHE_H JUG_ALTO
#define CACHE_SIZE (CACHE_W * CACHE_H)

typedef struct {
    int valid;
    int x;
    int y;
    int w;
    int h;
    unsigned char background[CACHE_SIZE];
} RenderCache;

static RenderCache player_cache;
static RenderCache robot_caches[MAX_ROBOTS];
static const SalaDef *base_def;
static int base_valid;
static unsigned char base_room;
static int elevator_y[MAX_ASCENSORES];
static int elevator_active[MAX_ASCENSORES];
static int uncached_dynamic;

static const u16 player_rows[JUG_ALTO] = {
    0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF,
    0x0FFF, 0x0000, 0x0000, 0x0FFF,
    0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF,
    0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF,
    0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF,
    0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF
};

static const u16 player_mask[JUG_ALTO] = {
    0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF,
    0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF,
    0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF,
    0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF,
    0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF,
    0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF
};

static int room_point(int x, int y)
{
    return x >= 0 && x < ROOM_W && y >= 0 && y < ROOM_H;
}

static void room_pixel(int x, int y, u8 col)
{
    if (room_point(x, y)) {
        fb_pset(plat_fb(), (i16)(ROOM_X + x), (i16)(ROOM_Y + y), col);
    }
}

static u8 room_get(int x, int y)
{
    if (room_point(x, y)) {
        return fb_getpixel(plat_fb(), (i16)(ROOM_X + x), (i16)(ROOM_Y + y));
    }
    return COL_BLACK;
}

static void room_rect(int x, int y, int w, int h, u8 col)
{
    int left;
    int top;
    int right;
    int bottom;

    left = x;
    top = y;
    right = x + w;
    bottom = y + h;
    if (left < 0) {
        left = 0;
    }
    if (top < 0) {
        top = 0;
    }
    if (right > ROOM_W) {
        right = ROOM_W;
    }
    if (bottom > ROOM_H) {
        bottom = ROOM_H;
    }
    if (left < right && top < bottom) {
        fb_rect(plat_fb(), (i16)(ROOM_X + left), (i16)(ROOM_Y + top),
                (i16)(right - left), (i16)(bottom - top), col);
    }
}

static void room_hline(int x, int y, int w, u8 col)
{
    int right;

    if (y < 0 || y >= ROOM_H || w <= 0) {
        return;
    }
    right = x + w;
    if (x < 0) {
        x = 0;
    }
    if (right > ROOM_W) {
        right = ROOM_W;
    }
    if (x < right) {
        fb_hline(plat_fb(), (i16)(ROOM_X + x), (i16)(ROOM_Y + y),
                 (i16)(right - x), col);
    }
}

static void invalidate_caches(void)
{
    int i;

    player_cache.valid = 0;
    for (i = 0; i < MAX_ROBOTS; ++i) {
        robot_caches[i].valid = 0;
    }
}

static void cache_save(RenderCache *cache, int x, int y, int w, int h)
{
    int row;
    int col;

    cache->x = x;
    cache->y = y;
    cache->w = w;
    cache->h = h;
    for (row = 0; row < h; ++row) {
        for (col = 0; col < w; ++col) {
            cache->background[row * CACHE_W + col] = room_get(x + col, y + row);
        }
    }
    cache->valid = 1;
}

static void cache_restore(RenderCache *cache)
{
    int row;
    int col;

    if (!cache->valid) {
        return;
    }
    for (row = 0; row < cache->h; ++row) {
        for (col = 0; col < cache->w; ++col) {
            room_pixel(cache->x + col, cache->y + row,
                       cache->background[row * CACHE_W + col]);
        }
    }
    cache->valid = 0;
}

static int cache_matches(const RenderCache *cache, int x, int y, int w, int h)
{
    return cache->valid && cache->x == x && cache->y == y &&
           cache->w == w && cache->h == h;
}

static void draw_block(int x, int y, unsigned char type)
{
    if (type == BLOQUE_PARED) {
        room_rect(x * BLOQUE_PIXEL, y * BLOQUE_PIXEL,
                  BLOQUE_PIXEL, BLOQUE_PIXEL, COL_YELLOW);
        room_rect(x * BLOQUE_PIXEL, y * BLOQUE_PIXEL + 4,
                  BLOQUE_PIXEL, 4, COL_BLACK);
        room_hline(x * BLOQUE_PIXEL, y * BLOQUE_PIXEL, BLOQUE_PIXEL, COL_WHITE);
    } else if (type == BLOQUE_SUELO_NORMAL || type == BLOQUE_SUELO_CINTA) {
        room_rect(x * BLOQUE_PIXEL, y * BLOQUE_PIXEL,
                  BLOQUE_PIXEL, BLOQUE_PIXEL, COL_YELLOW);
        room_hline(x * BLOQUE_PIXEL, y * BLOQUE_PIXEL + 4,
                   BLOQUE_PIXEL, COL_BLACK);
        room_hline(x * BLOQUE_PIXEL, y * BLOQUE_PIXEL, BLOQUE_PIXEL, COL_WHITE);
    }
}

static void draw_hud(void)
{
    fb_rect(plat_fb(), 0, HUD_Y, FB_W, FB_H - HUD_Y, COL_BLACK);
    fb_hline(plat_fb(), 0, HUD_Y, FB_W, COL_WHITE);
    fb_rect(plat_fb(), 8, HUD_Y + 8, 32, 8, COL_GREEN);
    fb_rect(plat_fb(), 48, HUD_Y + 8, 32, 8, COL_YELLOW);
    fb_frame(plat_fb(), ROOM_X, ROOM_Y, ROOM_W, ROOM_H, COL_WHITE);
}

void render_init(void)
{
    int i;

    fb_clear(plat_fb());
    base_valid = 0;
    base_def = 0;
    uncached_dynamic = 0;
    invalidate_caches();
    for (i = 0; i < MAX_ASCENSORES; ++i) {
        elevator_y[i] = 0;
        elevator_active[i] = 0;
    }
}

void render_dibujar_sala_base(const SalaDef *def)
{
    int i;
    int k;

    invalidate_caches();
    uncached_dynamic = 0;
    base_def = def;
    base_valid = 1;
    base_room = sala.id_sala;
    for (i = 0; i < MAX_ASCENSORES; ++i) {
        elevator_y[i] = sala.ascensores[i].y;
        elevator_active[i] = sala.ascensores[i].activo;
    }

    fb_rect(plat_fb(), 0, 0, FB_W, ROOM_H, COL_BLACK);
    if (def == 0) {
        draw_hud();
        return;
    }
    room_rect(0, 0, ROOM_W, ROOM_H, def->color_fondo);
    for (i = 0; i < def->num_tramos; ++i) {
        const TramoDef *t;

        t = &def->tramos[i];
        if (t->tipo == BLOQUE_PARED) {
            for (k = 0; k < t->longitud; ++k) {
                draw_block(t->x, t->y + k, t->tipo);
            }
        } else {
            for (k = 0; k < t->longitud; ++k) {
                draw_block(t->x + k, t->y, t->tipo);
            }
        }
    }
    if (def->puerta_izq_y < SALA_FILAS) {
        room_rect(0, def->puerta_izq_y * BLOQUE_PIXEL, 4, BLOQUE_PIXEL, COL_BLACK);
    }
    if (def->puerta_der_y < SALA_FILAS) {
        room_rect(ROOM_W - 4, def->puerta_der_y * BLOQUE_PIXEL,
                  4, BLOQUE_PIXEL, COL_BLACK);
    }
    for (i = 0; i < MAX_ASCENSORES; ++i) {
        if (sala.ascensores[i].activo) {
            room_rect(sala.ascensores[i].x, sala.ascensores[i].y, 16, 4, COL_YELLOW);
            room_hline(sala.ascensores[i].x, sala.ascensores[i].y, 16, COL_WHITE);
        }
    }
    for (i = 0; i < MAX_MUEBLES; ++i) {
        if (sala.muebles[i].activo) {
            room_rect(sala.muebles[i].x, sala.muebles[i].y, 8, 8,
                      sala.muebles[i].estado == 2 ? COL_BLACK : COL_GREEN);
            fb_frame(plat_fb(), ROOM_X + sala.muebles[i].x,
                     ROOM_Y + sala.muebles[i].y, 8, 8, COL_WHITE);
        }
    }
    draw_hud();
}

static int base_needs_redraw(void)
{
    int i;

    if (!base_valid || base_def != sala.def || base_room != sala.id_sala) {
        return 1;
    }
    for (i = 0; i < MAX_ASCENSORES; ++i) {
        if (elevator_active[i] != sala.ascensores[i].activo ||
            (sala.ascensores[i].activo && elevator_y[i] != sala.ascensores[i].y)) {
            return 1;
        }
    }
    return 0;
}

static void draw_player(void)
{
    int row;
    int column;
    u16 bit;

    for (row = 0; row < JUG_ALTO; ++row) {
        for (column = 0; column < JUG_ANCHO; ++column) {
            bit = (u16)(0x800 >> column);
            if ((player_mask[row] & bit) != 0 &&
                (player_rows[row] & bit) != 0) {
                room_pixel(jug.x + column, jug.y + row, COL_WHITE);
            }
        }
    }
}

static void draw_robot(int i)
{
    Robot *r;

    r = &sala.robots[i];
    room_rect(r->x, r->y, ROBOT_ANCHO, ROBOT_ALTO, COL_RED);
    room_pixel(r->x + 2, r->y + 3, COL_BLACK);
    room_pixel(r->x + 8, r->y + 3, COL_BLACK);
}

static int rectangles_overlap(int ax, int ay, int aw, int ah,
                              int bx, int by, int bw, int bh)
{
    return ax < bx + bw && ax + aw > bx && ay < by + bh && ay + ah > by;
}

static int dynamic_overlap(void)
{
    int i;
    int j;
    Robot *r;

    for (i = 0; i < MAX_ROBOTS; ++i) {
        r = &sala.robots[i];
        if (!r->activo) {
            continue;
        }
        if (rectangles_overlap(jug.x, jug.y, JUG_ANCHO, JUG_ALTO,
                               r->x, r->y, ROBOT_ANCHO, ROBOT_ALTO)) {
            return 1;
        }
        for (j = i + 1; j < MAX_ROBOTS; ++j) {
            if (sala.robots[j].activo &&
                rectangles_overlap(r->x, r->y, ROBOT_ANCHO, ROBOT_ALTO,
                                   sala.robots[j].x, sala.robots[j].y,
                                   ROBOT_ANCHO, ROBOT_ALTO)) {
                return 1;
            }
        }
    }
    return 0;
}

static void draw_dynamic_uncached(void)
{
    int i;

    for (i = 0; i < MAX_ROBOTS; ++i) {
        if (sala.robots[i].activo) {
            draw_robot(i);
        }
    }
    draw_player();
}

static void update_dynamic(void)
{
    int i;
    int overlap;

    overlap = dynamic_overlap();
    if (uncached_dynamic && !overlap) {
        render_dibujar_sala_base(sala.def);
        uncached_dynamic = 0;
    }
    if (overlap) {
        render_dibujar_sala_base(sala.def);
        uncached_dynamic = 1;
        draw_dynamic_uncached();
        return;
    }

    if (player_cache.valid &&
        !cache_matches(&player_cache, jug.x, jug.y, JUG_ANCHO, JUG_ALTO)) {
        cache_restore(&player_cache);
    }
    for (i = 0; i < MAX_ROBOTS; ++i) {
        if (!sala.robots[i].activo) {
            if (robot_caches[i].valid) {
                cache_restore(&robot_caches[i]);
            }
        } else if (robot_caches[i].valid &&
                   !cache_matches(&robot_caches[i], sala.robots[i].x,
                                  sala.robots[i].y, ROBOT_ANCHO, ROBOT_ALTO)) {
            cache_restore(&robot_caches[i]);
        }
    }

    for (i = 0; i < MAX_ROBOTS; ++i) {
        if (sala.robots[i].activo && !robot_caches[i].valid) {
            cache_save(&robot_caches[i], sala.robots[i].x, sala.robots[i].y,
                       ROBOT_ANCHO, ROBOT_ALTO);
            draw_robot(i);
        }
    }
    if (!player_cache.valid) {
        cache_save(&player_cache, jug.x, jug.y, JUG_ANCHO, JUG_ALTO);
        draw_player();
    }
}

void render_dibujar_frame(void)
{
    if (base_needs_redraw()) {
        render_dibujar_sala_base(sala.def);
    }
    update_dynamic();
    plat_present();
}
