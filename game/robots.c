#include "plataforma.h"

void robots_actualizar(void)
{
    int i;
    Robot *r;

    for (i = 0; i < MAX_ROBOTS; ++i) {
        r = &sala.robots[i];
        if (!r->activo) {
            continue;
        }
        r->x += r->dir;
        if (r->x <= r->x_min) {
            r->x = r->x_min;
            r->dir = 1;
        } else if (r->x >= r->x_max) {
            r->x = r->x_max;
            r->dir = -1;
        }
        r->timer++;
        r->frame = (r->timer >> 2) & 3;
    }
}

int comprobar_peligros(void)
{
    int i;
    Robot *r;

    if (jug.y >= SALA_FILAS * BLOQUE_PIXEL) {
        return 1;
    }
    for (i = 0; i < MAX_ROBOTS; ++i) {
        r = &sala.robots[i];
        if (!r->activo) {
            continue;
        }
        if (jug.x < r->x + ROBOT_ANCHO &&
            jug.x + JUG_ANCHO > r->x &&
            jug.y < r->y + ROBOT_ALTO &&
            jug.y + JUG_ALTO > r->y) {
            return 1;
        }
    }
    return 0;
}
