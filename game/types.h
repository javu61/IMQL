#ifndef IMQL_TYPES_H
#define IMQL_TYPES_H

/*
 * Tipos de ancho fijo propios (sin <stdint.h>), validos para:
 *   - gcc/g++ en Windows (MinGW): short = 16, long = 32
 *   - C68 / xtc68 para el QL:     short = 16, long = 32, int puede ser 16
 *   - gcc en Linux de 64 bits (solo pruebas): long = 64, por eso se usa int
 *
 * Regla: en el codigo del juego NO se usa 'int' para nada que dependa del
 * tamano. Usar siempre i16/u16/i32/u32.
 */
typedef unsigned char  u8;
typedef signed char    i8;
typedef unsigned short u16;
typedef short          i16;

#if defined(__LP64__)
typedef unsigned int   u32;
typedef int            i32;
#else
typedef unsigned long  u32;
typedef long           i32;
#endif

#endif
