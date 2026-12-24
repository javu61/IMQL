#include "plataforma.h"

/* Definida en game/salas_ejemplo.c */
extern const SalaDef sala_01;

int main(int argc, char **argv) {
    int jugando = 1;

    /* Evitar warnings de parámetros sin usar en C89 (-Wall -Wextra) */
    (void)argc;
    (void)argv;

    /* 1. Inicializar pantalla (Modo 8 en QL / SDL2 en PC) y reloj 50Hz */
    if (!plat_init()) {
        return 1;
    }

    /* 2. Preparar el subsistema de renderizado */
    render_init();

    /* 3. Inicializar partida y cargar la primera estancia */
    salas_reset_progreso();
    cargar_sala(0, &sala_01);

    /* Dibujar el marco, el HUD inferior y los bloques fijos de la sala */
    render_dibujar_sala_base(&sala_01);

    /* Colocar al agente junto a la puerta izquierda (fila 5 -> y = 5*8 - 24 = 16) */
    jugador_init(8, 16, 1);

    /* 4. Ejecutar el bucle principal determinista (25 FPS) */
    game_loop(&jugando);

    /* 5. Restaurar QDOS / cerrar SDL2 limpiamente */
    plat_shutdown();

    return 0;
}
