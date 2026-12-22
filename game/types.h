#ifndef IMQL_TYPES_H
#define IMQL_TYPES_H

/*
 * Tipos de ancho fijo propios. No se usa <stdint.h> para que el codigo
 * compile igual con gcc (PC y m68k) y, si hiciera falta, con C68.
 *
 * Con gcc: short = 16 bits, int = 32 bits en PC (x86/x64) y en m68k.
 * Con C68 el int puede ser de 16 bits: en ese caso habria que cambiar
 * u32/i32 a "unsigned long"/"long".
 */
typedef unsigned char  u8;
typedef signed char    i8;
typedef unsigned short u16;
typedef short          i16;
typedef unsigned int   u32;
typedef int            i32;

#endif
