#include "plataforma.h"

#define ELEVADOR_VELOCITY 2

void entorno_actualizar(const InputState *in)
{
    int i;

    for (i = 0; i < MAX_ASCENSORES; ++i) {
        Ascensor *e;
        int old_y;
        int dy;

        e = &sala.ascensores[i];
        if (!e->activo) {
            continue;
        }
        if (e->vy == 0 && jug.idx_ascensor == i &&
            !(in->arriba_press && in->abajo_press)) {
            if (in->arriba_press) {
                e->y_destino = e->y_min;
                e->vy = -ELEVADOR_VELOCITY;
            } else if (in->abajo_press) {
                e->y_destino = e->y_max;
                e->vy = ELEVADOR_VELOCITY;
            }
        }
        if (e->vy == 0) {
            continue;
        }

        old_y = e->y;
        if (e->vy < 0) {
            e->y += e->vy;
            if (e->y <= e->y_destino) {
                e->y = e->y_destino;
                e->vy = 0;
            }
        } else {
            e->y += e->vy;
            if (e->y >= e->y_destino) {
                e->y = e->y_destino;
                e->vy = 0;
            }
        }
        dy = e->y - old_y;
        if (jug.idx_ascensor == i) {
            jug.y += dy;
        }
    }
}
