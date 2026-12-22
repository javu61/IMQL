/*
 * Arranque para el QL: se carga con LBYTES en memoria reservada y se
 * ejecuta con CALL desde SuperBASIC (ver ql/boot).
 *
 * Cabecera (la rellena tools/mkql.py):
 *    0: bra.w start2
 *    4: desplazamiento de la tabla de relocaciones (= fin de la imagen,
 *       donde empieza el BSS)
 *    8: numero de relocaciones
 *   12: longitud total del fichero (imagen + tabla)
 *   16: tamano del BSS en bytes
 *
 * Pasos: guarda registros, relocaliza (suma la direccion de carga a cada
 * direccion absoluta de 32 bits), pone a cero el BSS, cambia a una pila
 * propia al final del bloque, llama a main() y vuelve a SuperBASIC.
 *
 * El bloque reservado debe medir: longitud del fichero + EXTRA.
 * EXTRA debe coincidir con 'extra' en ql/boot y con --extra en el Makefile.
 */
        .equ    EXTRA, 16384

        .section .text.start,"ax"
        .globl  _start
_start:
        bra.w   start2
        .long   0                       /* 4: reloc_off  */
        .long   0                       /* 8: reloc_cnt  */
        .long   0                       /* 12: total_len */
        .long   0                       /* 16: bss_size  */
start2:
        moveml  %d0-%d7/%a0-%a6,%sp@-
        lea     %pc@(_start),%a4        /* a4 = direccion de carga */
        move.l  %sp,%a5                 /* a5 = pila original */

        /* --- relocaciones --- */
        move.l  %a4@(4),%d0
        lea     %a4@(0,%d0:l),%a0       /* a0 = tabla */
        move.l  %a4@(8),%d1             /* d1 = numero */
        beq.s   2f
        move.l  %a4,%d3
1:      move.l  %a0@+,%d2
        add.l   %d3,%a4@(0,%d2:l)
        subq.l  #1,%d1
        bne.s   1b
2:
        /* --- BSS a cero (empieza donde estaba la tabla: ya no hace falta) --- */
        move.l  %a4@(4),%d0
        lea     %a4@(0,%d0:l),%a0
        move.l  %a4@(16),%d1
        beq.s   4f
        lsr.l   #1,%d1
3:      clr.w   %a0@+
        subq.l  #1,%d1
        bne.s   3b
4:
        /* --- pila propia al final del bloque --- */
        move.l  %a4@(12),%d0
        move.l  %a4,%a0
        adda.l  %d0,%a0
        adda.l  #EXTRA,%a0
        move.l  %a0,%sp

        jsr     main

        move.l  %a5,%sp
        moveml  %sp@+,%d0-%d7/%a0-%a6
        moveq   #0,%d0
        rts

        .section .note.GNU-stack,"",@progbits
