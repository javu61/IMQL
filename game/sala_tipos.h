#ifndef SALA_TIPOS_H
#define SALA_TIPOS_H

/* --- LÍMITES FIJOS EN RAM POR SALA --- */
#define MAX_ASCENSORES 4
#define MAX_ROBOTS     6
#define MAX_MUEBLES    8
#define MAX_DISPAROS   4

/* --- REJILLA DE BLOQUES (8x8 píxeles físicos en Modo 8) --- */
#define SALA_COLS      30   /* 240 píxeles de ancho jugable */
#define SALA_FILAS     24   /* 192 píxeles de alto jugable */

/* --- TIPOS DE BLOQUE ESTÁTICO --- */
#define BLOQUE_AIRE          0
#define BLOQUE_SUELO_NORMAL  1
#define BLOQUE_PARED         2
#define BLOQUE_SUELO_CINTA   3
#define BLOQUE_HUECO_ASC     4

/* --- DEFINICIÓN ESTÁTICA (Solo lectura) --- */
typedef struct {
    unsigned char tipo;
    unsigned char x;        /* Columna inicial (0..29) */
    unsigned char y;        /* Fila inicial (0..23) */
    unsigned char longitud; /* Bloques en X (suelo) o en Y (pared) */
} TramoDef;

typedef struct {
    unsigned char x;
    unsigned char y_ini;
    unsigned char y_min;
    unsigned char y_max;
    unsigned char paradas;  /* Máscara de bits con las paradas */
} AscensorDef;

typedef struct {
    unsigned char tipo;
    unsigned char x_ini;
    unsigned char y_ini;
    unsigned char x_min;
    unsigned char x_max;
} RobotDef;

typedef struct {
    unsigned char tipo;
    unsigned char x;
    unsigned char y;
    unsigned char id_objeto;
} MuebleDef;

typedef struct {
    unsigned char color_fondo;
    unsigned char color_suelo;
    unsigned char puerta_izq_y;     /* 255 = sin puerta */
    unsigned char puerta_der_y;     /* 255 = sin puerta */
    unsigned char num_tramos;
    const TramoDef    *tramos;
    unsigned char num_ascensores;
    const AscensorDef *ascensores;
    unsigned char num_robots;
    const RobotDef    *robots;
    unsigned char num_muebles;
    const MuebleDef   *muebles;
} SalaDef;

/* --- ENTIDADES DINÁMICAS EN RAM --- */
typedef struct {
    unsigned char activo;
    int x;
    int y;
    int y_min;
    int y_max;
    int y_destino;
    signed char vy;
} Ascensor;

typedef struct {
    unsigned char activo;
    unsigned char tipo;
    unsigned char estado;
    int x, y;
    int x_min, x_max;
    signed char dir;
    unsigned char timer;
    unsigned char frame;
} Robot;

typedef struct {
    unsigned char activo;
    unsigned char tipo;
    unsigned char estado;
    unsigned char progreso;
    unsigned char id_objeto;
    int x, y;
} Mueble;

typedef struct {
    unsigned char activo;
    int x, y;
    int ancho;
    signed char vx;
    unsigned char timer;
} Disparo;

typedef struct {
    unsigned char id_sala;
    unsigned char mapa_col[SALA_FILAS][SALA_COLS]; /* 720 bytes para colisiones O(1) */
    Ascensor ascensores[MAX_ASCENSORES];
    Robot    robots[MAX_ROBOTS];
    Mueble   muebles[MAX_MUEBLES];
    Disparo  disparos[MAX_DISPAROS];
} SalaActual;

#endif /* SALA_TIPOS_H */
