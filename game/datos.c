#define MAX_ASCENSORES 4
#define MAX_ROBOTS     6
#define MAX_MUEBLES    8
#define MAX_DISPAROS   4

/* 1. Plataformas de ascensor */
typedef struct {
    unsigned char activo;
    int x;
    int y;
    int y_min;          /* Tope superior */
    int y_max;          /* Tope inferior */
    int y_destino;      /* Piso al que se dirige tras pulsar arriba/abajo */
    signed char vy;     /* Velocidad: -2, 0, +2 */
} Ascensor;

/* 2. Robots */
typedef struct {
    unsigned char activo;
    unsigned char tipo;     /* Patrulla, perseguidor, estático, etc. */
    unsigned char estado;   /* MOVIENDO, GIRANDO, DISPARANDO, PARALIZADO */
    int x, y;
    int x_min, x_max;       /* Límites de su plataforma */
    signed char dir;        /* -1 izquierda, +1 derecha */
    unsigned char timer;    /* Contador de ticks para pausas, giros o disparos */
    unsigned char frame;    /* Fotograma de animación actual */
} Robot;

/* 3. Muebles registrables y terminales */
typedef struct {
    unsigned char activo;
    unsigned char tipo;         /* Escritorio, ordenador, librería, terminal... */
    unsigned char estado;       /* INTACTO, REGISTRANDO, VACIO */
    unsigned char progreso;     /* 0 a 100 (barra de búsqueda) */
    unsigned char id_objeto;    /* Pieza de puzle, tarjeta, snooze o nada */
    int x, y;
} Mueble;

/* 4. Rayos eléctricos o bolas de plasma */
typedef struct {
    unsigned char activo;
    int x, y;
    int ancho;              /* Para rayos horizontales de robots */
    signed char vx;
    unsigned char timer;    /* Duración en ticks */
} Disparo;