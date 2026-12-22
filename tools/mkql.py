#!/usr/bin/env python3
"""
mkql.py - convierte el ELF del QL en un binario autorrelocalizable.

Entrada : ELF enlazado en la direccion 0 con --emit-relocs (ver Makefile)
Salida  : fichero que se carga con LBYTES y se ejecuta con CALL.

Formato (ver platform_ql/crt0.S):
    [imagen: cabecera 20 bytes + texto + rodata + datos]
    [tabla: un u32 big-endian por cada direccion absoluta de 32 bits]
El BSS no se guarda: empieza justo al final de la imagen.
"""
import argparse
import os
import re
import struct
import subprocess
import sys


def run(cmd):
    return subprocess.run(cmd, check=True, capture_output=True, text=True).stdout


def fail(msg):
    print("mkql: ERROR: " + msg, file=sys.stderr)
    sys.exit(1)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("elf")
    ap.add_argument("out")
    ap.add_argument("--cross", default="m68k-linux-gnu-")
    ap.add_argument("--extra", type=int, default=16384,
                    help="bytes extra reservados tras el fichero (BSS + pila)")
    ap.add_argument("--stack", type=int, default=4096,
                    help="bytes de pila")
    a = ap.parse_args()

    tmp = a.out + ".tmp"
    run([a.cross + "objcopy", "-O", "binary", a.elf, tmp])
    with open(tmp, "rb") as f:
        img = bytearray(f.read())
    os.remove(tmp)

    syms = {}
    for line in run([a.cross + "nm", a.elf]).splitlines():
        p = line.split()
        if len(p) == 3:
            syms[p[2]] = int(p[0], 16)
    if "__bss_start" not in syms or "__bss_end" not in syms:
        fail("faltan __bss_start/__bss_end (usa platform_ql/ql.ld)")
    bss_start, bss_end = syms["__bss_start"], syms["__bss_end"]

    if len(img) > bss_start:
        fail("la imagen (%d) es mayor que __bss_start (%d)" % (len(img), bss_start))
    img += b"\0" * (bss_start - len(img))
    if len(img) % 2 or (bss_end - bss_start) % 2:
        fail("imagen o BSS de longitud impar")
    bss_size = bss_end - bss_start

    if img[0:2] != b"\x60\x00":
        fail("el fichero no empieza por 'bra.w' (falta crt0.S al principio)")

    relocs = []
    cur = None
    allowed = (".rela.text", ".rela.rodata", ".rela.data")
    for line in run([a.cross + "readelf", "-rW", a.elf]).splitlines():
        m = re.match(r"Relocation section '([^']+)'", line)
        if m:
            cur = m.group(1)
            continue
        m = re.match(r"\s*([0-9a-fA-F]+)\s+([0-9a-fA-F]+)\s+(R_68K_\w+)", line)
        if not m or cur not in allowed:
            continue
        off, typ = int(m.group(1), 16), m.group(3)
        if typ == "R_68K_32":
            if off % 2 or off + 4 > len(img):
                fail("relocacion en posicion invalida: 0x%x" % off)
            relocs.append(off)
        elif typ in ("R_68K_PC32", "R_68K_PC16", "R_68K_PC8"):
            pass                      # relativas: no cambian al mover
        else:
            fail("tipo de relocacion no soportado: %s en 0x%x (evita "
                 "direcciones de 8/16 bits)" % (typ, off))
    relocs = sorted(set(relocs))

    total_len = len(img) + 4 * len(relocs)
    needed = len(img) + bss_size + a.stack
    available = total_len + a.extra
    if needed > available:
        fail("no cabe: hacen falta %d bytes y hay %d (sube --extra y 'EXTRA' "
             "en crt0.S y ql/boot)" % (needed, available))

    struct.pack_into(">4I", img, 4, len(img), len(relocs), total_len, bss_size)
    blob = bytes(img) + b"".join(struct.pack(">I", r) for r in relocs)
    with open(a.out, "wb") as f:
        f.write(blob)

    print("mkql: %s  imagen=%d  relocs=%d  fichero=%d  bss=%d  reservar=%d"
          % (os.path.basename(a.out), len(img), len(relocs), len(blob),
             bss_size, len(blob) + a.extra))


if __name__ == "__main__":
    main()
