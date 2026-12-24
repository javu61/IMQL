#include "sala_tipos.h"

#define TICKS_POR_FRAME 2  /* 2 ticks de 50Hz = 25 FPS constantes */

typedef struct {
    unsigned char izq;
    unsigned char der;
    unsigned char arriba;
    unsigned char abajo;
    unsigned char salto;
    unsigned char pausa;
} InputState;

/* Funciones de interfaz de plataforma (implementadas en platform_ql y platform_pc) */
extern unsigned long plat_get_ticks(void);
extern void plat_poll_input(InputState *in);
extern void plat_idle(void);

/* Funciones del motor común */
extern void jugador_actualizar(const InputState *in);
extern void entorno_actualizar(void);
extern void robots_actualizar(void);
extern int  comprobar_peligros(void);
extern void jugador_morir(void);
extern void render_dibujar_frame(void);

void game_loop(int *jugando) {
    unsigned long t_siguiente = plat_get_ticks() + TICKS_POR_FRAME;
    InputState input;

    while (*jugando) {
        /* 1. Leer controles */
        plat_poll_input(&input);
        if (input.pausa) {
            /* Gestión de pausa */
        }

        /* 2. Física y colisión con escenario del jugador */
        jugador_actualizar(&input);

        /* 3. Ascensores, muebles y robots */
        entorno_actualizar();
        robots_actualizar();

        /* 4. Interacciones y muerte (hitboxes) */
        if (comprobar_peligros()) {
            jugador_morir();
        }

        /* 5. Volcado gráfico (solo ventana jugable + cambios HUD) */
        render_dibujar_frame();

        /* 6. Sincronización exacta independiente de la máquina */
        while (plat_get_ticks() < t_siguiente) {
            plat_idle();
        }
        t_siguiente += TICKS_POR_FRAME;
    }
}
