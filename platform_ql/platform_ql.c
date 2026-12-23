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

/*
 * HIPOTESIS A VERIFICAR (QL real y emulador): contador de fotogramas a 50 Hz.
 * No esta documentado; se ha observado como una palabra de 16 bits en
 * SV_RAND (offset $2E de las variables del sistema, que en QL con ROM JS
 * estan en $28000), es decir en $2802E. En otras ROM/SMSQ puede no existir.
 * Por seguridad se detecta al arrancar; si no avanza, se usa la espera por
 * bucle (sin calibrar, solo como ultimo recurso).
 */
#define FRAME_CTR ((volatile u16 *)0x2802EL)

/* Iteraciones del bucle de respaldo y tope de seguridad del bucle principal. */
#define WAIT_LOOPS 2500
#define DETECT_LOOPS 30000

static u16 use_ctr;
static u16 last_ctr;

static u16 frame;

static void detect_ctr(void)
{
    volatile u32 i;
    u16 c0 = *FRAME_CTR;

    use_ctr = 0;
    for (i = 0; i < DETECT_LOOPS; i++) {
        if (*FRAME_CTR != c0) {
            use_ctr = 1;
            break;
        }
    }
    last_ctr = *FRAME_CTR;
}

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
    detect_ctr();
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
    if (use_ctr) {
        /* Un fotograma como minimo (50 Hz); si se va con retraso no espera. */
        for (i = 0; i < DETECT_LOOPS && *FRAME_CTR == last_ctr; i++) {
            /* espera */
        }
        last_ctr = *FRAME_CTR;
        return;
    }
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
