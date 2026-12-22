# IMQL

Imposible Misión para el PC y el Sinclair QL, by javu61

Un único código en C (`game/`) que se compila para dos destinos:

| Destino | Carpeta | Cómo se compila |
|---|---|---|
| PC (Windows / Linux / WSL) | `platform_pc/` | gcc + SDL2 |
| Sinclair QL (68008) | `platform_ql/` | cross-compilador m68k + `tools/mkql.py` |

El juego solo habla con la capa `game/platform.h`. Cada plataforma la implementa a su manera.
La pantalla es un framebuffer **en el formato nativo del QL** (modo 4, 512×256) también en el PC,
así que el código de dibujo que se prueba en el PC es el mismo que corre en el QL.

> No se incluyen gráficos, sonidos ni código del juego original: todo el material es propio.

## Estado

Hito 0 (verificación de la cadena de herramientas): un cuadrado que se mueve dentro de un marco.

- PC: funciona con SDL2.
- QL: el binario 68000 se ha probado en un emulador genérico (QEMU m68k) y pinta **exactamente**
  la misma pantalla que la versión de PC. Falta probarlo en QemuLator/QPC2 y en un QL real.
- Pendiente en el QL (provisional): teclado real, temporización a 50 Hz y sonido. Ver `docs/NOTAS_QL.md`.

## Instalación recomendada (Windows 10/11): WSL2 + Ubuntu

Es el entorno con el que se ha probado todo.

1. Abre PowerShell como administrador: `wsl --install -d Ubuntu` y reinicia.
2. En la consola de Ubuntu:

   ```bash
   sudo apt update
   sudo apt install -y build-essential make python3 git gdb \
       libsdl2-dev gcc-m68k-linux-gnu binutils-m68k-linux-gnu
   ```
3. En Windows instala **VS Code** y las extensiones recomendadas (**WSL**, **C/C++**).
4. Clona el repositorio **dentro de WSL** (por ejemplo en `~/IMQL`, no en `/mnt/c`) y ábrelo con
   `code .` desde la consola de Ubuntu.
5. El PC se ve con WSLg (incluido en Windows 11 y en Windows 10 actualizado).

### Alternativa solo para PC: MSYS2 (Windows nativo)

```
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb \
    mingw-w64-ucrt-x86_64-SDL2 make python
```
Sirve para `make pc`. Para el QL sigue haciendo falta el cross-compilador (WSL).

## Compilar y probar

```bash
make pc          # build/pc/imql
make run-pc      # compila y ejecuta (cursores mueven, Esc sale)
make test        # prueba sin ventana, genera build/pc/demo.pgm
make ql          # build/ql/imql_bin
make clean
```

Opciones del ejecutable de PC: `--demo` (guion de teclas), `--frames N`, `--dump f.pgm`, `--scale N`.

## Probar en el QL (emulador)

1. Define la carpeta que el emulador ve como unidad (por ejemplo la que QemuLator monta como `mdv1_`):
   `export IMQL_QL_DIR=/mnt/c/QL/mdv1`
2. `make deploy QL_DIR=$IMQL_QL_DIR` (o la tarea de VS Code *QL: compilar y copiar al emulador*)
   copia `imql_bin` y `boot`.
3. Arranca el emulador con **F1** (monitor, modo 4: 512×256) y escribe `LRUN mdv1_boot`.
   Ajusta `DEV$` en `ql/boot` si usas otra unidad.
4. El hito 0 mueve el cuadrado siguiendo el guion de demo y vuelve a SuperBASIC.

## Estructura

```
game/          lógica y dibujo (C89, sin dependencias)
platform_pc/   SDL2
platform_ql/   arranque (crt0.S), enlazado (ql.ld), runtime mínimo (rt.c), plataforma QL
tools/mkql.py  convierte el ELF en un binario autorrelocalizable
ql/boot        cargador SuperBASIC
docs/          notas de diseño y de QL
.vscode/       tareas, depuración y ajustes
```

## Reglas para que el código pase al QL

- C89 (sin `//`, declaraciones al principio del bloque).
- Tipos propios `u8/u16/u32` de `game/types.h`; no usar `<stdint.h>` ni la libc.
- Sin `float`, sin `long long`, sin `malloc`, sin recursión.
- Evitar `*`, `/` y `%` de 32 bits en bucles críticos (el 68008 no los tiene en hardware).
- Los punteros en datos estáticos funcionan (el arranque relocaliza), pero cuidado con el tamaño.
