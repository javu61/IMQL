/* platform_ql/timer_ql.c
 * Temporizador de 50Hz independiente de la velocidad de CPU para QDOS (xtc68)
 */

volatile unsigned long ql_ticks_50hz = 0;

/* Bloque de control para la lista de tareas de polling de QDOS (8 bytes) */
static struct {
    void *siguiente;    /* Puntero al siguiente nodo (gestionado por QDOS) */
    void (*rutina)(void);
} nodo_poll;

static int timer_instalado = 0;

/* Rutina en ensamblador 68000 ejecutada 50 veces por segundo por QDOS.
 * Importante: en MT.LPOLL, QDOS permite modificar D0-D3 y A0-A3 libremente.
 */
extern void ql_poll_isr(void);

asm(
    "   .text\n"
    "   .even\n"
    "   .globl _ql_poll_isr\n"
    "_ql_poll_isr:\n"
    "   addq.l #1, _ql_ticks_50hz\n"
    "   rts\n"
);

void plat_timer_init(void) {
    if (timer_instalado) return;

    ql_ticks_50hz = 0;
    nodo_poll.siguiente = 0;
    nodo_poll.rutina = ql_poll_isr;

    /* Trap #1, D0 = $1C (MT.LPOLL), A0 = direccion del bloque */
    asm(
        "   move.l %0, %%a0\n"
        "   moveq  #0x1C, %%d0\n"
        "   trap   #1\n"
        :
        : "g" (&nodo_poll)
        : "d0", "a0", "cc", "memory"
    );

    timer_instalado = 1;
}

void plat_timer_shutdown(void) {
    if (!timer_instalado) return;

    /* Trap #1, D0 = $1D (MT.RPOLL), A0 = direccion del bloque */
    asm(
        "   move.l %0, %%a0\n"
        "   moveq  #0x1D, %%d0\n"
        "   trap   #1\n"
        :
        : "g" (&nodo_poll)
        : "d0", "a0", "cc", "memory"
    );

    timer_instalado = 0;
}

unsigned long plat_get_ticks(void) {
    return ql_ticks_50hz;
}

void plat_idle(void) {
    /* En el QL real no hacemos nada; la interrupción de 50Hz actualizará ql_ticks_50hz */
}