# Notas QL

## Destino

Sinclair QL original: 68008 a 7,5 MHz y 128 KB de RAM sin ampliaciones. Q-emuLator y QPC2 son herramientas de prueba; el hardware real es la validación final.

## Compilación

Se usa xtc68/C68 en Windows desde MSYS2:

```sh
make ql
```

`xtc68/compilar.bat` compila el código común de `game/` junto con `platform_ql/platform_ql.c`, convierte el resultado con `xtc68/Convert-QDOS.ps1` y genera `build/ql/imql_bin`.

La prueba independiente de la cadena se compila con `make hola` y su fuente está en `hola/hola.c`.

## Pantalla

- Modo 8 explícito: 256 × 256 píxeles físicos y 8 colores.
- Framebuffer de 32 768 bytes, 128 bytes por línea.
- Cada grupo de cuatro píxeles comparte una palabra de memoria.
- La base de pantalla se obtiene de las variables de canal de QDOS, con `0x20000` como respaldo.
- No se reserva un segundo framebuffer permanente.
- Al salir, `plat_shutdown()` guarda `mdv1_imql.raw` para comparación con PC.

## Temporización

`platform_ql` registra una rutina con `MT.LPOLL` que incrementa un contador volátil a 50 Hz. El bucle común consume 2 ticks por ciclo:

```text
50 ticks/s ÷ 2 ticks/ciclo = 25 ciclos/s
25 ciclos/s = 40 ms/ciclo
```

No se usa `SV_RAND` como reloj. Si el trabajo de un ciclo supera su deadline, no se acumulan ciclos para recuperarlo automáticamente.

El bloque `QL_LINK_t` se reserva con `MT.ALCHP` en el heap común de QDOS y se libera con `MT.RECHP` al salir. La espera incluye un contador de seguridad que consulta `ESC` para no quedar bloqueada si el polling no avanza; el ritmo de 25 FPS sigue dependiendo de la validación del reloj real.

## Teclado y salida

La lectura usa `MT.IPCOM` para las filas 1 y 7:

- Cursores: movimiento y elevadores.
- `SPACE` o `CTRL`: salto.
- `ESC`: salida.

Las combinaciones simultáneas y el ghosting deben validarse en Q-emuLator y QL físico.

## Pendientes de hardware

1. Compilar con xtc68 real y resolver cualquier diferencia de C68.
2. Comparar los raw PC y QL.
3. Validar pantalla, teclado, `MT.LPOLL` y duración real del ciclo.
4. Medir memoria libre y tiempo de redibujado en QL de 128 KB.
5. Validar que el cache de sprites reduce el tiempo de redibujado sin dejar rastros.
