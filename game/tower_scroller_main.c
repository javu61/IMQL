#include "tower_scroller.h"
#include "plataforma.h"

#define WAIT_GUARD 10000u

int tower_scroller_main(int argc, char **argv)
{
    int playing = 1;
    InputState input;
    unsigned long next;
    unsigned long guard;
    unsigned long now;
    unsigned long last_poll;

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

        now = plat_get_ticks();
        last_poll = now;
        guard = 0;
        while (now < next) {
            plat_idle();
            ++guard;
            now = plat_get_ticks();
            if (now != last_poll) {
                last_poll = now;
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
