#ifndef IMQL_PLATFORM_H
#define IMQL_PLATFORM_H

#include "types.h"

#define GAME_TICK_MS 20u
#define GAME_CYCLE_MS GAME_TICK_MS

/*
 * Capa de plataforma. El juego (carpeta game/) solo usa estas funciones.
 *   platform_pc/  -> SDL2 (Windows, Linux, WSL)
 *   platform_ql/  -> Sinclair QL (68008), acceso directo a hardware/QDOS
 */

/* Mascara de teclas devuelta por plat_keys() */
#define KEY_LEFT  0x01
#define KEY_RIGHT 0x02
#define KEY_UP    0x04
#define KEY_DOWN  0x08
#define KEY_FIRE  0x10
#define KEY_QUIT  0x80

void plat_init(void);
void plat_shutdown(void);

/* Framebuffer de 32768 bytes en formato QL modo 8 (ver fb.h). */
u8  *plat_fb(void);

/* Muestra el framebuffer (PC: lo vuelca a la ventana; QL: no hace nada). */
void plat_present(void);

/* Teclas pulsadas ahora mismo (estado, no eventos). */
u16  plat_keys(void);

void plat_cycle_begin(void);

/* Espera solo el tiempo restante para completar GAME_CYCLE_MS. */
void plat_wait_cycle(void);

/* Pitido: pitch 0..255 (como BEEP del QL), duracion en fotogramas. */
void plat_beep(u16 pitch, u16 frames);

#endif
