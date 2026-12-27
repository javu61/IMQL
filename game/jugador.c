#include "plataforma.h"

#define JUG_PARADO      0
#define JUG_CORRIENDO   1
#define JUG_SALTANDO    2
#define JUG_CAYENDO     3
#define JUG_REGISTRANDO 4
#define JUG_ASCENSOR    5

static const signed char tabla_salto_dy[16] = {
    -4, -4, -3, -3, -2, -2, -1,  0,
     0,  1,  2,  2,  3,  3,  4,  4
};

Jugador jug;

void jugador_init(int x_ini, int y_ini, signed char dir_ini)
{
    jug.x = x_ini;
    jug.y = y_ini;
    jug.dir = dir_ini;
    jug.estado = JUG_PARADO;
    jug.frame = 0;
    jug.paso_salto = 0;
    jug.idx_ascensor = -1;
    jug.idx_mueble = -1;
}

static int hay_pared(int x, int y_top, int y_bot)
{
    int col;
    int f_ini;
    int f_fin;
    int f;

    col = x >> 3;
    f_ini = y_top >> 3;
    f_fin = (y_bot - 1) >> 3;
    if (col < 0 || col >= SALA_COLS) {
        return 1;
    }
    if (f_ini < 0) {
        f_ini = 0;
    }
    if (f_fin >= SALA_FILAS) {
        f_fin = SALA_FILAS - 1;
    }
    for (f = f_ini; f <= f_fin; ++f) {
        if (sala.mapa_col[f][col] == BLOQUE_PARED) {
            return 1;
        }
    }
    return 0;
}

static int suelo_en(int fila, int col)
{
    if (fila < 0 || fila >= SALA_FILAS || col < 0 || col >= SALA_COLS) {
        return 0;
    }
    return sala.mapa_col[fila][col] == BLOQUE_SUELO_NORMAL;
}

static int hay_suelo_bajo_pies(int x, int y_pies)
{
    int fila;
    int col_izq;
    int col_der;
    int i;
    int ax;
    int ay;

    jug.idx_ascensor = -1;
    fila = y_pies >> 3;
    col_izq = (x + 2) >> 3;
    col_der = (x + JUG_ANCHO - 3) >> 3;
    if ((y_pies & 7) == 0 && fila >= 0 && fila < SALA_FILAS) {
        if (suelo_en(fila, col_izq) || suelo_en(fila, col_der)) {
            return 1;
        }
    }

    for (i = 0; i < MAX_ASCENSORES; ++i) {
        if (sala.ascensores[i].activo) {
            ax = sala.ascensores[i].x;
            ay = sala.ascensores[i].y;
            if (y_pies >= ay && y_pies <= ay + 3 &&
                (x + JUG_ANCHO - 2) >= ax && (x + 2) <= (ax + 16)) {
                jug.y = ay - JUG_ALTO;
                jug.idx_ascensor = (signed char)i;
                return 1;
            }
        }
    }
    return 0;
}

void jugador_actualizar(const InputState *in)
{
    int dx;
    int dy;
    int paso;

    dx = 0;
    dy = 0;
    if (jug.estado == JUG_SALTANDO) {
        dx = jug.dir * 2;
        dy = tabla_salto_dy[jug.paso_salto];
        jug.paso_salto++;
        jug.frame = (jug.paso_salto >> 1) & 7;
        if (jug.paso_salto >= 16) {
            jug.estado = JUG_CAYENDO;
        }
    } else if (jug.estado == JUG_CAYENDO) {
        dy = 4;
    } else {
        if (in->salto_press) {
            jug.estado = JUG_SALTANDO;
            jug.paso_salto = 0;
            jug.idx_ascensor = -1;
            return;
        }
        if (in->izq) {
            jug.dir = -1;
            dx = -2;
            jug.estado = JUG_CORRIENDO;
            jug.frame = (jug.frame + 1) & 7;
        } else if (in->der) {
            jug.dir = 1;
            dx = 2;
            jug.estado = JUG_CORRIENDO;
            jug.frame = (jug.frame + 1) & 7;
        } else {
            jug.estado = JUG_PARADO;
            jug.frame = 0;
        }
    }

    if (dx < 0) {
        if (!hay_pared(jug.x + dx, jug.y + 2, jug.y + JUG_ALTO)) {
            jug.x += dx;
        }
    } else if (dx > 0) {
        if (!hay_pared(jug.x + JUG_ANCHO + dx, jug.y + 2, jug.y + JUG_ALTO)) {
            jug.x += dx;
        }
    }
    if (jug.x < 0) {
        jug.x = 0;
    }
    if (jug.x > SALA_COLS * BLOQUE_PIXEL - JUG_ANCHO) {
        jug.x = SALA_COLS * BLOQUE_PIXEL - JUG_ANCHO;
    }

    if (dy < 0) {
        if (!hay_pared(jug.x + (JUG_ANCHO >> 1), jug.y + dy, jug.y)) {
            jug.y += dy;
        } else {
            jug.estado = JUG_CAYENDO;
        }
    } else if (dy > 0) {
        for (paso = 0; paso < dy; ++paso) {
            jug.y++;
            if (hay_suelo_bajo_pies(jug.x, jug.y + JUG_ALTO)) {
                jug.estado = JUG_PARADO;
                break;
            }
        }
    } else if (!hay_suelo_bajo_pies(jug.x, jug.y + JUG_ALTO)) {
        jug.estado = JUG_CAYENDO;
    }
}

void jugador_morir(void)
{
    jugador_init(8, 16, 1);
}
