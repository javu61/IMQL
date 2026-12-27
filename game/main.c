#include "plataforma.h"

extern const SalaDef sala_01;

int game_main(int argc, char **argv)
{
    int jugando = 1;

    if (!plat_init(argc, argv)) {
        return 1;
    }
    render_init();
    salas_reset_progreso();
    cargar_sala(0, &sala_01);
    render_dibujar_sala_base(&sala_01);
    jugador_init(8, 16, 1);
    game_loop(&jugando);
    plat_shutdown();
    return 0;
}
