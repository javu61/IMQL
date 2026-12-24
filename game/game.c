#include "fb.h"
#include "platform.h"

#define TICKS_POR_FRAME 2  /* 2 ticks de 50Hz = 25 FPS constantes */

void game_loop(void) {
    unsigned long t_siguiente = plat_get_ticks() + TICKS_POR_FRAME;
    InputState input;

    while (estado_juego == JUGANDO) {
        /* 1. Leer controles */
        plat_poll_input(&input);
        if (input.pausa) { /* gestionar pausa */ }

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
            /* En PC (SDL2) aquí llamamos a SDL_Delay(1) para no quemar CPU */
            /* En QL simplemente esperamos al siguiente tick de 50Hz */
            plat_idle();
        }
        t_siguiente += TICKS_POR_FRAME;
    }
}
