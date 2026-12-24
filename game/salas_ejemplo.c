#include "sala_tipos.h"

static const TramoDef sala01_tramos[] = {
    { BLOQUE_SUELO_NORMAL,  0,  5, 10 }, /* Plataforma superior izquierda */
    { BLOQUE_SUELO_NORMAL, 14,  5, 16 }, /* Plataforma superior derecha */
    { BLOQUE_PARED,        18,  0,  5 }, /* Tabique divisor arriba */
    { BLOQUE_SUELO_NORMAL,  0, 12,  8 }, /* Plataforma media izquierda */
    { BLOQUE_SUELO_NORMAL, 14, 12, 16 }, /* Plataforma media derecha */
    { BLOQUE_SUELO_NORMAL,  0, 23, 30 }  /* Suelo completo inferior */
};

static const AscensorDef sala01_ascensores[] = {
    { 10, 5, 5, 19, 0x07 }
};

static const RobotDef sala01_robots[] = {
    { 1, 16, 10, 15, 27 }
};

static const MuebleDef sala01_muebles[] = {
    { 1,  2,  3, 1 },
    { 2, 22, 10, 2 },
    { 3, 26, 21, 3 }
};

const SalaDef sala_01 = {
    0, 5, /* Color fondo y color suelo */
    5,    /* Puerta izquierda en fila 5 */
    23,   /* Puerta derecha en fila 23 */
    6, sala01_tramos,
    1, sala01_ascensores,
    1, sala01_robots,
    3, sala01_muebles
};
