#ifndef IMQL_TYPES_H
#define IMQL_TYPES_H

/*
 * Tipos de ancho fijo propios (sin <stdint.h>):
 *   - C68 / xtc68 (QL):         short = 16, long = 32, int puede ser 16
 *   - gcc MinGW (Windows):      short = 16, long = 32
 *
 * u32/i32 son 'long' para no depender del tamano de int en C68.
 * OJO: en Linux de 64 bits (solo pruebas) long = 64. Por eso la capa PC usa
 * los tipos de SDL (Uint32) para el buffer de pixeles, no u32.
 *
 * Regla: en el codigo del juego NO se usa 'int' para nada que dependa del
 * tamano. Usar siempre i16/u16/i32/u32.
 */
typedef unsigned char  u8;
typedef signed char    i8;
typedef unsigned short u16;
typedef short          i16;
typedef unsigned long  u32;
typedef long           i32;

#endif
