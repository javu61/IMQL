#include "game.h"
#include "fb.h"
#include "platform.h"

/*
 * HITO 0: demo de verificacion de la cadena de herramientas.
 * Un cuadrado de 16x16 que se mueve con los cursores dentro de un marco.
 * Se sustituira por el juego real a partir del hito 1.
 */

#define SQ        16
#define BORDER    4
#define SPEED     2
#define MIN_X     (BORDER + 2)
#define MIN_Y     (BORDER + 2)
#define MAX_X     (FB_W - BORDER - 2 - SQ)
#define MAX_Y     (FB_H - BORDER - 2 - SQ)

static i16 px;
static i16 py;
static u16 prev_keys;

void game_init(u8 *fb)
{
    fb_clear(fb);
    fb_frame(fb, 0, 0, FB_W, FB_H, COL_WHITE);
    fb_frame(fb, BORDER - 1, BORDER - 1, FB_W - 2 * (BORDER - 1),
             FB_H - 2 * (BORDER - 1), COL_WHITE);
    px = 64;
    py = 64;
    prev_keys = 0;
    fb_rect(fb, px, py, SQ, SQ, COL_WHITE);
}

/*
 * Mueve el cuadrado minimizando el parpadeo y el trabajo: se pinta primero
 * la posicion nueva y despues se borra solo lo que la vieja ocupaba y la
 * nueva no (una franja vertical y otra horizontal). Un movimiento de SPEED
 * pixeles toca ~16 filas pintadas + dos franjas, en lugar de 32 filas
 * completas. Requiere |desplazamiento| < SQ (SPEED = 2).
 */
static void move_square(u8 *fb, i16 nx, i16 ny)
{
    i16 dx = (i16)(nx - px);
    i16 dy = (i16)(ny - py);
    i16 xs = px;                 /* inicio X de lo que queda por borrar */
    i16 ws = SQ;                 /* ancho de lo que queda por borrar    */

    fb_rect(fb, nx, ny, SQ, SQ, COL_WHITE);
    if (dx > 0) {
        fb_rect(fb, px, py, dx, SQ, COL_BLACK);
        xs = (i16)(px + dx);
        ws = (i16)(SQ - dx);
    } else if (dx < 0) {
        fb_rect(fb, (i16)(nx + SQ), py, (i16)(-dx), SQ, COL_BLACK);
        ws = (i16)(SQ + dx);
    }
    if (dy > 0) {
        fb_rect(fb, xs, py, ws, dy, COL_BLACK);
    } else if (dy < 0) {
        fb_rect(fb, xs, (i16)(ny + SQ), ws, (i16)(-dy), COL_BLACK);
    }
    px = nx;
    py = ny;
}

void game_frame(u8 *fb, u16 keys)
{
    i16 nx = px;
    i16 ny = py;

    if (keys & KEY_LEFT)  nx = (i16)(nx - SPEED);
    if (keys & KEY_RIGHT) nx = (i16)(nx + SPEED);
    if (keys & KEY_UP)    ny = (i16)(ny - SPEED);
    if (keys & KEY_DOWN)  ny = (i16)(ny + SPEED);

    if (nx < MIN_X) nx = MIN_X;
    if (nx > MAX_X) nx = MAX_X;
    if (ny < MIN_Y) ny = MIN_Y;
    if (ny > MAX_Y) ny = MAX_Y;

    if (nx != px || ny != py) {
        move_square(fb, nx, ny);
    }

    /* Pitido al pulsar fuego (flanco de subida). */
    if ((keys & KEY_FIRE) && !(prev_keys & KEY_FIRE)) {
        plat_beep(40, 5);
    }
    prev_keys = keys;
}

u16 game_demo_keys(u16 frame)
{
    if (frame < 100) return KEY_RIGHT;
    if (frame < 160) return KEY_DOWN;
    if (frame < 220) return KEY_LEFT;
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
