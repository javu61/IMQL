# Notas PC

## Entorno

- Windows con MSYS2 UCRT64.
- GCC, Make, pkg-config, GDB y SDL2.
- El código común se compila con C89 estricto; la capa SDL2 puede usar GNU99.

Instalación habitual:

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb mingw-w64-ucrt-x86_64-SDL2 make pkgconf
```

## Objetivos

```sh
make debug          # binario con símbolos y SDL2 dinámica
make release        # binario optimizado con enlace estático
make check-release  # lista las DLL del release
make run            # compila debug y ejecuta
make demo           # demostración automática
make test           # demo corta sin ventana + PGM y raw
make scroller-pc    # demo independiente de scroll de torres
make scroller-test  # 30 ciclos del scroller + PGM y raw
make clean
```

## Opciones del ejecutable

```text
--demo             guion automático de teclas
--frames N         termina después de N ciclos
--dump archivo.pgm genera una imagen PGM
--dump-raw archivo.raw genera los 32 768 bytes del framebuffer
--scale N          escala entera de la ventana
```

El raw usa el mismo formato físico QL modo 8 que el framebuffer común. Para compararlo con QL se puede usar `tools/compare_fb.ps1`.

## Demo de scroll

`make scroller-pc` genera `build/debug/tower_scroller`. La demo usa un patrón repetido de 32 filas y copia palabras C en las dos franjas laterales; no dibuja píxel a píxel durante el scroll. Las bandas verdes continuas son pasillos, no textura de muro, y la cabina permanece fija en el hueco central entre ellos. No hay jugador, mapa ni transiciones de sala.

`make scroller-test` genera `build/debug/scroller.pgm` y `build/debug/scroller.raw`. Las opciones `--frames`, `--dump` y `--dump-raw` son las mismas que para la demo principal.

## Release

El objetivo release intenta enlazar SDL2 y sus dependencias estáticamente. Debe comprobarse con `make check-release` y con una ejecución en Windows limpio antes de considerar cumplido el requisito de un único EXE sin DLL de terceros.
