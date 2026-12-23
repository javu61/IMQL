/*
 * Plataforma Sinclair QL (68008).
 *
 * ESTADO: PROVISIONAL (hito 0). Solo dibuja en la pantalla y sigue el guion
 * de teclas game_demo_keys(). Pendiente de implementar (ver docs/NOTAS_QL.md):
 *   - lectura real de teclas (via IPC, por verificar)
 *   - sincronizacion real a 50 Hz
 *   - pitidos (por verificar)
 *
 * Pendiente: seleccionar el modo 4 (512x256) explicitamente, sin depender de F1.
 */
#include <qdos.h>
#include "game.h"
#include "platform.h"
#include "fb.h"

/*
 * HIPOTESIS A VERIFICAR EN EL QL FISICO: la pantalla (modo 4, 32 KB) empieza
 * en 0x20000. Es el valor habitual, pero no esta comprobado; verificarlo
 * (p. ej. con SCR_BASE/consulta del sistema) antes de fiarse de el.
 */
#define SCREEN_BASE ((u8 *)0x20000L)

/* Iteraciones del bucle de espera por fotograma. Aproximado. */
#define WAIT_LOOPS 2500

static u16 frame;

void plat_init(void)
{
    short mode = 4;     /* 4 = 512x256, 4 colores */
    short type = -1;    /* -1 = no cambiar el tipo de monitor */

    /*
     * Seleccion explicita del modo 4 (NOTAS_QL: no depender de F1). Sin
     * esto, el QL/emulador arranca en modo 8 (256x256, 8 colores) y el
     * mismo contenido de memoria se interpreta distinto (colores y parpadeo).
     * mt_dmode: trap #1 con D0 = $10.
     */
    mt_dmode(&mode, &type);
    frame = 0;
}

void plat_shutdown(void)
{
}

u8 *plat_fb(void)
{
    return SCREEN_BASE;
}

void plat_present(void)
{
    /* Se dibuja directamente en la RAM de video. */
}

u16 plat_keys(void)
{
    return game_demo_keys(frame);
}

void plat_wait_frame(void)
{
    volatile u32 i;

    frame++;
    for (i = 0; i < WAIT_LOOPS; i++) {
        /* espera */
    }
}

void plat_beep(u16 pitch, u16 frames)
{
    (void)pitch;
    (void)frames;
}

int main(void)
{
    game_run();
    return 0;
}
