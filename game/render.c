#include "plataforma.h"
#include "fb.h"

#define ROOM_X 8
#define ROOM_Y 0
#define ROOM_W (SALA_COLS * BLOQUE_PIXEL)
#define ROOM_H (SALA_FILAS * BLOQUE_PIXEL)
#define HUD_Y  ROOM_H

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

static void draw_block(int x, int y, unsigned char type)
{
    int px;
    int py;

    px = ROOM_X + x * BLOQUE_PIXEL;
    py = ROOM_Y + y * BLOQUE_PIXEL;
    if (type == BLOQUE_PARED) {
        fb_rect(plat_fb(), (i16)px, (i16)py, BLOQUE_PIXEL, BLOQUE_PIXEL, COL_YELLOW);
        fb_rect(plat_fb(), (i16)px, (i16)(py + 4), BLOQUE_PIXEL, 4, COL_BLACK);
        fb_hline(plat_fb(), (i16)px, (i16)py, BLOQUE_PIXEL, COL_WHITE);
    } else if (type == BLOQUE_SUELO_NORMAL || type == BLOQUE_SUELO_CINTA) {
        fb_rect(plat_fb(), (i16)px, (i16)py, BLOQUE_PIXEL, BLOQUE_PIXEL, COL_YELLOW);
        fb_hline(plat_fb(), (i16)px, (i16)(py + 4), BLOQUE_PIXEL, COL_BLACK);
        fb_hline(plat_fb(), (i16)px, (i16)py, BLOQUE_PIXEL, COL_WHITE);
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
    fb_clear(plat_fb());
}

void render_dibujar_sala_base(const SalaDef *def)
{
    int i;
    int k;

    fb_rect(plat_fb(), 0, 0, FB_W, ROOM_H, COL_BLACK);
    if (def == 0) {
        draw_hud();
        return;
    }
    fb_rect(plat_fb(), ROOM_X, ROOM_Y, ROOM_W, ROOM_H, def->color_fondo);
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
        fb_rect(plat_fb(), ROOM_X, ROOM_Y + def->puerta_izq_y * BLOQUE_PIXEL,
                4, BLOQUE_PIXEL, COL_BLACK);
    }
    if (def->puerta_der_y < SALA_FILAS) {
        fb_rect(plat_fb(), ROOM_X + ROOM_W - 4,
                ROOM_Y + def->puerta_der_y * BLOQUE_PIXEL,
                4, BLOQUE_PIXEL, COL_BLACK);
    }
    draw_hud();
}

static void draw_player(void)
{
    int row;
    int column;
    int px;
    int py;
    u16 bit;

    for (row = 0; row < JUG_ALTO; ++row) {
        for (column = 0; column < JUG_ANCHO; ++column) {
            bit = (u16)(0x800 >> column);
            px = ROOM_X + jug.x + column;
            py = ROOM_Y + jug.y + row;
            if (px >= ROOM_X && px < ROOM_X + ROOM_W &&
                py >= ROOM_Y && py < ROOM_Y + ROOM_H &&
                (player_mask[row] & bit) != 0 &&
                (player_rows[row] & bit) != 0) {
                fb_pset(plat_fb(), (i16)px, (i16)py, COL_WHITE);
            }
        }
    }
}

void render_dibujar_frame(void)
{
    int i;

    render_dibujar_sala_base(sala.def);
    for (i = 0; i < MAX_ASCENSORES; ++i) {
        if (sala.ascensores[i].activo) {
            fb_rect(plat_fb(), ROOM_X + sala.ascensores[i].x,
                    ROOM_Y + sala.ascensores[i].y, 16, 4, COL_YELLOW);
            fb_hline(plat_fb(), ROOM_X + sala.ascensores[i].x,
                     ROOM_Y + sala.ascensores[i].y, 16, COL_WHITE);
        }
    }
    for (i = 0; i < MAX_MUEBLES; ++i) {
        if (sala.muebles[i].activo) {
            fb_rect(plat_fb(), ROOM_X + sala.muebles[i].x,
                    ROOM_Y + sala.muebles[i].y, 8, 8,
                    sala.muebles[i].estado == 2 ? COL_BLACK : COL_GREEN);
            fb_frame(plat_fb(), ROOM_X + sala.muebles[i].x,
                     ROOM_Y + sala.muebles[i].y, 8, 8, COL_WHITE);
        }
    }
    for (i = 0; i < MAX_ROBOTS; ++i) {
        if (sala.robots[i].activo) {
            fb_rect(plat_fb(), ROOM_X + sala.robots[i].x,
                    ROOM_Y + sala.robots[i].y,
                    ROBOT_ANCHO, ROBOT_ALTO, COL_RED);
            fb_pset(plat_fb(), ROOM_X + sala.robots[i].x + 2,
                    ROOM_Y + sala.robots[i].y + 3, COL_BLACK);
            fb_pset(plat_fb(), ROOM_X + sala.robots[i].x + 8,
                    ROOM_Y + sala.robots[i].y + 3, COL_BLACK);
        }
    }
    draw_player();
    plat_present();
}
