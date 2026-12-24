/* game/jugador.c */
#include "sala_tipos.h"

extern SalaActual sala;

/* Estados del agente */
#define JUG_PARADO      0
#define JUG_CORRIENDO   1
#define JUG_SALTANDO    2
#define JUG_CAYENDO     3
#define JUG_REGISTRANDO 4
#define JUG_ASCENSOR    5

/* Dimensiones del sprite del jugador en píxeles físicos (Modo 8: 12x24) */
#define JUG_ANCHO 12
#define JUG_ALTO  24

/* Tabla de desplazamiento vertical (dy) por tick para el salto acrobático (16 frames) */
static const signed char tabla_salto_dy[16] = {
    -4, -4, -3, -3, -2, -2, -1,  0,
     0,  1,  2,  2,  3,  3,  4,  4
};

typedef struct {
    int x, y;               /* Coordenada superior izquierda en ventana jugable (0..239, 0..191) */
    signed char dir;        /* -1 izquierda, +1 derecha */
    unsigned char estado;
    unsigned char frame;
    unsigned char paso_salto;
    signed char idx_ascensor; /* Índice del ascensor que pisa (-1 si ninguno) */
    signed char idx_mueble;   /* Índice del mueble que registra (-1 si ninguno) */
} Jugador;

Jugador jug;

/* Copia de la estructura InputState de game_loop.c */
typedef struct {
    unsigned char izq;
    unsigned char der;
    unsigned char arriba;
    unsigned char abajo;
    unsigned char salto;
    unsigned char pausa;
} InputState;

void jugador_init(int x_ini, int y_ini, signed char dir_ini) {
    jug.x = x_ini;
    jug.y = y_ini;
    jug.dir = dir_ini;
    jug.estado = JUG_PARADO;
    jug.frame = 0;
    jug.paso_salto = 0;
    jug.idx_ascensor = -1;
    jug.idx_mueble = -1;
}

/* Comprueba si hay pared sólida en un rectángulo vertical */
static int hay_pared(int x, int y_top, int y_bot) {
    int col = x >> 3;
    int f_ini = y_top >> 3;
    int f_fin = (y_bot - 1) >> 3;
    int f;

    if (col < 0 || col >= SALA_COLS) return 1;
    if (f_ini < 0) f_ini = 0;
    if (f_fin >= SALA_FILAS) f_fin = SALA_FILAS - 1;

    for (f = f_ini; f <= f_fin; f++) {
        if (sala.mapa_col[f][col] == BLOQUE_PARED) return 1;
    }
    return 0;
}

/* Comprueba si los pies del jugador pisan suelo estático o plataforma de ascensor */
static int hay_suelo_bajo_pies(int x, int y_pies) {
    int fila = y_pies >> 3;
    int col_izq = (x + 2) >> 3;
    int col_der = (x + JUG_ANCHO - 3) >> 3;
    int i;

    /* 1. Suelo estático (solo si los pies caen exactamente en el borde superior del bloque) */
    if ((y_pies & 7) == 0 && fila >= 0 && fila < SALA_FILAS) {
        if (sala.mapa_col[fila][col_izq] == BLOQUE_SUELO_NORMAL ||
            sala.mapa_col[fila][col_der] == BLOQUE_SUELO_NORMAL) {
            return 1;
        }
    }

    /* 2. Plataformas de ascensor */
    for (i = 0; i < MAX_ASCENSORES; i++) {
        if (sala.ascensores[i].activo) {
            int ax = sala.ascensores[i].x;
            int ay = sala.ascensores[i].y;
            if (y_pies >= ay && y_pies <= ay + 3 &&
                (x + JUG_ANCHO - 2) >= ax && (x + 2) <= (ax + 16)) {
                jug.y = ay - JUG_ALTO; /* Alinear exactamente encima de la plataforma */
                jug.idx_ascensor = (signed char)i;
                return 1;
            }
        }
    }

    jug.idx_ascensor = -1;
    return 0;
}

void jugador_actualizar(const InputState *in) {
    int dx = 0;
    int dy = 0;

    /* --- MÁQUINA DE ESTADOS --- */
    if (jug.estado == JUG_SALTANDO) {
        /* Arco fijo de salto: no se puede cambiar de dirección en el aire */
        dx = jug.dir * 2;
        dy = tabla_salto_dy[jug.paso_salto];
        jug.paso_salto++;
        jug.frame = (jug.paso_salto >> 1) & 7;

        if (jug.paso_salto >= 16) {
            jug.estado = JUG_CAYENDO;
        }
    } else if (jug.estado == JUG_CAYENDO) {
        dy = 4; /* Caída vertical tras terminar el arco de salto */
    } else {
        /* En el suelo o sobre un ascensor */
        if (in->salto) {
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

    /* --- RESOLUCIÓN DE COLISIÓN HORIZONTAL (X) --- */
    if (dx < 0) {
        if (!hay_pared(jug.x + dx, jug.y + 2, jug.y + JUG_ALTO)) {
            jug.x += dx;
        }
    } else if (dx > 0) {
        if (!hay_pared(jug.x + JUG_ANCHO + dx, jug.y + 2, jug.y + JUG_ALTO)) {
            jug.x += dx;
        }
    }

    /* --- RESOLUCIÓN DE COLISIÓN VERTICAL (Y) --- */
    if (dy < 0) {
        /* Subiendo: comprobar techo sólido */
        if (!hay_pared(jug.x + (JUG_ANCHO >> 1), jug.y + dy, jug.y)) {
            jug.y += dy;
        } else {
            jug.estado = JUG_CAYENDO;
        }
    } else if (dy > 0) {
        /* Bajando: avanzar píxel a píxel hasta tocar suelo para no atravesar plataformas */
        int paso;
        for (paso = 0; paso < dy; paso++) {
            jug.y++;
            if (hay_suelo_bajo_pies(jug.x, jug.y + JUG_ALTO)) {
                jug.estado = JUG_PARADO;
                break;
            }
        }
    } else {
        /* dy == 0: comprobar si seguimos teniendo suelo bajo los pies */
        if (!hay_suelo_bajo_pies(jug.x, jug.y + JUG_ALTO)) {
            jug.estado = JUG_CAYENDO;
        }
    }
}
