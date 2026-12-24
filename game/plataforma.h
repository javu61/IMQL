#ifndef PLATAFORMA_H
#define PLATAFORMA_H

#include "sala_tipos.h"

/* Estado de controles independiente del hardware */
typedef struct {
    unsigned char izq;
    unsigned char der;
    unsigned char arriba;
    unsigned char abajo;
    unsigned char salto;
    unsigned char pausa;
    unsigned char salir;
} InputState;

/* --- INTERFAZ DE PLATAFORMA (implementada en platform_pc y platform_ql) --- */
int           plat_init(void);
void          plat_shutdown(void);
unsigned long plat_get_ticks(void);
void          plat_poll_input(InputState *in);
void          plat_idle(void);

/* --- INTERFAZ DE RENDERIZADO (ventana jugable 240x192 + HUD) --- */
void render_init(void);
void render_dibujar_sala_base(const SalaDef *def);
void render_dibujar_frame(void);

/* --- FUNCIONES DEL MOTOR EN game/ --- */
void salas_reset_progreso(void);
void cargar_sala(unsigned char id_sala, const SalaDef *def);
void jugador_init(int x_ini, int y_ini, signed char dir_ini);
void jugador_actualizar(const InputState *in);
void entorno_actualizar(void);
void robots_actualizar(void);
int  comprobar_peligros(void);
void jugador_morir(void);
void game_loop(int *jugando);

#endif /* PLATAFORMA_H */
