/* game/sala_loader.c */
#include "sala_tipos.h"

/* Estado global de la habitación activa */
SalaActual sala;

/* Persistencia de muebles registrados para hasta 32 salas (1 bit por mueble) */
unsigned short estado_muebles_salas[32];

void salas_reset_progreso(void) {
    int i;
    for (i = 0; i < 32; i++) {
        estado_muebles_salas[i] = 0;
    }
}

void cargar_sala(unsigned char id_sala, const SalaDef *def) {
    int f, c, i, k;
    unsigned short mask_registrados = estado_muebles_salas[id_sala & 31];

    sala.id_sala = id_sala;
    sala.def = def;

    /* 1. Limpiar matriz de colisiones (720 bytes) */
    for (f = 0; f < SALA_FILAS; f++) {
        for (c = 0; c < SALA_COLS; c++) {
            sala.mapa_col[f][c] = BLOQUE_AIRE;
        }
    }

    /* 2. Volcar tramos estáticos a la matriz de colisiones */
    for (i = 0; i < def->num_tramos; i++) {
        const TramoDef *t = &def->tramos[i];

        if (t->tipo == BLOQUE_PARED) {
            for (k = 0; k < t->longitud; k++) {
                if ((t->y + k) < SALA_FILAS && t->x < SALA_COLS) {
                    sala.mapa_col[t->y + k][t->x] = BLOQUE_PARED;
                }
            }
        } else {
            /* Suelos normales, cintas o marcas horizontales */
            for (k = 0; k < t->longitud; k++) {
                if (t->y < SALA_FILAS && (t->x + k) < SALA_COLS) {
                    sala.mapa_col[t->y][t->x + k] = t->tipo;
                }
            }
        }
    }

    /* 3. Inicializar ascensores (convertir bloques de 8x8 a píxeles físicos) */
    for (i = 0; i < MAX_ASCENSORES; i++) {
        if (i < def->num_ascensores) {
            const AscensorDef *ad = &def->ascensores[i];
            sala.ascensores[i].activo    = 1;
            sala.ascensores[i].x         = ad->x << 3;
            sala.ascensores[i].y         = ad->y_ini << 3;
            sala.ascensores[i].y_min     = ad->y_min << 3;
            sala.ascensores[i].y_max     = ad->y_max << 3;
            sala.ascensores[i].y_destino = sala.ascensores[i].y;
            sala.ascensores[i].vy        = 0;
        } else {
            sala.ascensores[i].activo = 0;
        }
    }

    /* 4. Inicializar robots */
    for (i = 0; i < MAX_ROBOTS; i++) {
        if (i < def->num_robots) {
            const RobotDef *rd = &def->robots[i];
            sala.robots[i].activo = 1;
            sala.robots[i].tipo   = rd->tipo;
            sala.robots[i].estado = 0; /* Patrulla normal */
            sala.robots[i].x      = rd->x_ini << 3;
            sala.robots[i].y      = rd->y_ini << 3;
            sala.robots[i].x_min  = rd->x_min << 3;
            sala.robots[i].x_max  = rd->x_max << 3;
            sala.robots[i].dir    = 1;
            sala.robots[i].timer  = 0;
            sala.robots[i].frame  = 0;
        } else {
            sala.robots[i].activo = 0;
        }
    }

    /* 5. Inicializar muebles respetando los ya registrados */
    for (i = 0; i < MAX_MUEBLES; i++) {
        if (i < def->num_muebles) {
            const MuebleDef *md = &def->muebles[i];
            sala.muebles[i].activo    = 1;
            sala.muebles[i].tipo      = md->tipo;
            sala.muebles[i].id_objeto = md->id_objeto;
            sala.muebles[i].x         = md->x << 3;
            sala.muebles[i].y         = md->y << 3;

            if (mask_registrados & (1 << i)) {
                sala.muebles[i].estado   = 2; /* VACIO / YA REGISTRADO */
                sala.muebles[i].progreso = 100;
            } else {
                sala.muebles[i].estado   = 0; /* INTACTO */
                sala.muebles[i].progreso = 0;
            }
        } else {
            sala.muebles[i].activo = 0;
        }
    }

    /* 6. Limpiar disparos activos */
    for (i = 0; i < MAX_DISPAROS; i++) {
        sala.disparos[i].activo = 0;
    }
}
