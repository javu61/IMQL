#ifndef IMQL_GAME_H
#define IMQL_GAME_H

#include "types.h"

/* Bucle principal. Lo llaman los main() de cada plataforma. */
void game_run(void);

/* Piezas del bucle, por si una plataforma necesita su propio bucle. */
void game_init(u8 *fb);
void game_frame(u8 *fb, u16 keys);

/*
 * Guion de teclas para pruebas sin teclado: derecha, abajo, izquierda, arriba
 * y luego KEY_QUIT. Lo usan --demo en PC y, de momento, el QL (hasta que
 * funcione la lectura real de teclas). Permite comparar PC y QL pixel a pixel.
 */
u16 game_demo_keys(u16 frame);

#endif
