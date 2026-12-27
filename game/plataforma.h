#ifndef PLATAFORMA_H
#define PLATAFORMA_H

#include "sala_tipos.h"

#define GAME_TICK_HZ       50u
#define GAME_TICKS_PER_CYCLE 2u
#define GAME_FPS           (GAME_TICK_HZ / GAME_TICKS_PER_CYCLE)
#define GAME_CYCLE_MS      40u

typedef struct {
    unsigned char izq;
    unsigned char der;
    unsigned char arriba;
    unsigned char abajo;
    unsigned char salto;
    unsigned char pausa;
    unsigned char salir;
    unsigned char arriba_press;
    unsigned char abajo_press;
    unsigned char salto_press;
} InputState;

extern SalaActual sala;
extern Jugador jug;

int           plat_init(int argc, char **argv);
void          plat_shutdown(void);
unsigned long plat_get_ticks(void);
void          plat_poll_input(InputState *in);
int           plat_quit_requested(void);
void          plat_idle(void);
unsigned char *plat_fb(void);
void          plat_present(void);

void render_init(void);
void render_dibujar_sala_base(const SalaDef *def);
void render_dibujar_frame(void);

void salas_reset_progreso(void);
void cargar_sala(unsigned char id_sala, const SalaDef *def);
void jugador_init(int x_ini, int y_ini, signed char dir_ini);
void jugador_actualizar(const InputState *in);
void jugador_morir(void);
void entorno_actualizar(const InputState *in);
void robots_actualizar(void);
int  comprobar_peligros(void);
void game_loop(int *jugando);
int  game_main(int argc, char **argv);

#endif
