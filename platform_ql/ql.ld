/*
 * Script de enlace para el QL.
 *
 * El programa se enlaza en la direccion 0 y se relocaliza al arrancar
 * (crt0.S + tools/mkql.py), asi que puede cargarse en cualquier direccion
 * que devuelva RESPR/ALCHP. Orden: texto, datos de solo lectura, datos y
 * BSS al final (el BSS no ocupa espacio en el fichero).
 */
OUTPUT_FORMAT("elf32-m68k")
ENTRY(_start)

SECTIONS
{
    . = 0;
    .text : {
        KEEP(*(.text.start))
        *(.text .text.*)
    }
    .rodata : {
        *(.rodata .rodata.*)
    }
    .data : {
        *(.data .data.*)
    }
    . = ALIGN(2);
    .bss : {
        __bss_start = .;
        *(.bss .bss.* COMMON)
        . = ALIGN(2);
        __bss_end = .;
    }
    /DISCARD/ : {
        *(.comment)
        *(.note*)
        *(.eh_frame*)
        *(.gnu.*)
    }
}
