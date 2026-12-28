# IMQL: Impossible Mission para Sinclair QL

IMQL es un port de Impossible Mission para Sinclair QL. El PC se usa para desarrollar y depurar; el destino final es un QL original con 128 KB de RAM.

## Base actual

- Motor común en C89 para PC y QL.
- Contador de ticks a 50 Hz y **2 ticks por ciclo: 25 FPS / 40 ms**.
- Framebuffer QL modo 8 de 256 × 256 píxeles y 32 KB.
- Área jugable de 240 × 192 píxeles físicos y HUD inferior.
- Datos de salas separados de su dibujado.
- Jugador con movimiento, salto y colisiones básicas.
- Elevadores básicos y robots con patrulla y contacto peligroso.
- Plataforma PC con SDL2 y plataforma QL con QDOS.

El directorio `old/` se ha retirado. Los prototipos duplicados permanecen en el historial de Git; la base activa está en `game/`, `platform_pc/` y `platform_ql/`.

## Compilación PC

Requiere MSYS2 UCRT64, GCC, Make, pkg-config y SDL2.

```sh
make debug
make release
make test
make run
make scroller-pc
make scroller-test
```

`make test` ejecuta la demostración sin interacción y genera `build/debug/demo.pgm` y `build/debug/demo.raw`.

`make scroller-pc` compila la demo independiente de torres y `make scroller-test` ejecuta 30 ciclos, generando `build/debug/scroller.pgm` y `build/debug/scroller.raw`. La demo dibuja las franjas laterales con copias de palabras C; las bandas verdes continuas son pasillos y la cabina central queda fija entre ellos. Aún no incluye jugador ni mapa.

## Compilación QL

Requiere Windows, xtc68/C68 y PowerShell.

```sh
make ql
make scroller-ql
make hola
make todo
```

`make ql` genera `build/ql/imql_bin`; `make scroller-ql` genera `build/ql/tower_scroller_bin`. `make todo` compila la base y la demo de scroll en PC y QL. La validación en xtc68, Q-emuLator y QL físico, incluida la velocidad del scroll, queda pendiente hasta ejecutarla en ese entorno.

## Documentación

- [Diseño y plan actual](docs/DISENO.md)
- [Estado del proyecto](estado.md)
- [Notas PC](docs/NOTAS_PC.md)
- [Notas QL](docs/NOTAS_QL.md)
