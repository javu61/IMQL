#include "tower_scroller.h"
#include "plataforma.h"

#define WAIT_GUARD 10000u

int tower_scroller_main(int argc, char **argv)
{
    int playing = 1;
    InputState input;
    unsigned long next;
    unsigned long guard;

    if (!plat_init(argc, argv)) {
        return 1;
    }
    tower_scroller_init();
    next = plat_get_ticks() + GAME_TICKS_PER_CYCLE;
    while (playing) {
        plat_poll_input(&input);
        if (input.salir) {
            break;
        }
        tower_scroller_advance(input.arriba ? -1 : (input.abajo ? 1 : 0));
        tower_scroller_draw();
        plat_present();

        guard = 0;
        while (plat_get_ticks() < next) {
            plat_idle();
            ++guard;
            if ((guard & 63u) == 0) {
                plat_poll_input(&input);
                if (input.salir) {
                    playing = 0;
                    break;
                }
            }
            if (guard >= WAIT_GUARD) {
                break;
            }
        }
        if (!playing) {
            break;
        }
        next += GAME_TICKS_PER_CYCLE;
        if (plat_get_ticks() >= next) {
            next = plat_get_ticks() + GAME_TICKS_PER_CYCLE;
        }
    }
    plat_shutdown();
    return 0;
}
