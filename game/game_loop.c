#include "plataforma.h"

void game_loop(int *jugando)
{
    InputState input;
    InputState previous = {0};
    int have_previous = 0;
    unsigned long t_siguiente = plat_get_ticks() + GAME_TICKS_PER_CYCLE;

    while (*jugando) {
        plat_poll_input(&input);
        input.arriba_press = (unsigned char)(input.arriba &&
            (!have_previous || !previous.arriba));
        input.abajo_press = (unsigned char)(input.abajo &&
            (!have_previous || !previous.abajo));
        input.salto_press = (unsigned char)(input.salto &&
            (!have_previous || !previous.salto));
        previous = input;
        have_previous = 1;

        if (input.salir) {
            break;
        }
        if (!input.pausa) {
            jugador_actualizar(&input);
            entorno_actualizar(&input);
            robots_actualizar();
            if (comprobar_peligros()) {
                jugador_morir();
            }
        }
        render_dibujar_frame();

        while (plat_get_ticks() < t_siguiente) {
            plat_idle();
        }
        t_siguiente += GAME_TICKS_PER_CYCLE;
        if (plat_get_ticks() >= t_siguiente) {
            t_siguiente = plat_get_ticks() + GAME_TICKS_PER_CYCLE;
        }
    }
}
