# Fase 2: Formato de pantalla y primitivas gráficas equivalentes

**Estado:** Validado

**Objetivo:** comprobar con patrones conocidos que las primitivas de `fb.c` producen el mismo framebuffer en PC y QL y que la interpretación visual del modo 4 es correcta. La igualdad de dos volcados por sí sola no basta: como ambas plataformas usan el mismo código, un error común podría reproducirse en los dos dumps.

**Criterio de cierre:** los dos volcados de 32 768 bytes coinciden, el script no encuentra diferencias y la pantalla QL muestra visualmente los colores, la orientación, el marco y los patrones esperados. La validación en QL físico o emulador sigue pendiente hasta realizar esas comprobaciones.

1. Pantalla de prueba de patrones (`game/game.c`, común a PC y QL)

La pantalla estática usa solo las primitivas existentes:

- Los cuatro colores en barras verticales para identificar los bytes de verde y rojo.
- Píxeles sueltos en las esquinas y en el centro para comprobar orientación y el bit 7 como píxel izquierdo.
- Líneas horizontales con inicio y fin en las posiciones 0 a 7 de un byte para verificar las máscaras.
- Líneas verticales y rectángulos de 1 y 2 píxeles para comprobar cambios de byte.
- Un rectángulo que empieza en `x=3` y cruza varios bytes, y líneas que tocan la fila 255 para detectar errores de stride y de offsets impares.
- Un marco en `(0,0)-(511,255)` para comprobar los 128 bytes por línea.
- Dos damas, de 1 y 2 píxeles.

No se dibuja ningún texto de depuración sobre este framebuffer: cualquier escrito así invalidaría la comparación.

2. Volcados raw y equivalencia píxel a píxel

- **PC:** además del PGM existente con `--dump`, `--dump-raw <archivo>` guarda los 32 768 bytes crudos. El checksum se escribe por la salida de error, nunca en la pantalla.
- **QL:** `plat_shutdown()` abre `mdv1_imql.raw` con `io_open`, escribe la pantalla con `fs_save` y cierra el canal con `io_close`. No depende de una captura del emulador.
- **Base de pantalla QL:** la implementación provisional obtiene las variables de sistema con `MT.INF`, lee `SV_CHBASE` (`$78`), toma el canal 0 y lee `SD_SCRB` (`$32`) del bloque de canal. `0x20000` queda solo como respaldo. Estos offsets deben verificarse en Q-emuLator y QPC2; si SMSQ/E o PtrGen no exponen la misma estructura, se usará `SD.EXTOP` para obtener `SD_SCRB` sin asumir la tabla.

3. Comparación

`tools/compare_fb.ps1` comprueba primero que ambos archivos tengan 32 768 bytes, calcula los checksum y, si difieren, informa del primer offset, del total de bytes distintos y de la línea (`offset / 128`) y el byte dentro de la línea. Ejemplo:

```powershell
powershell -File tools/compare_fb.ps1 -PcPath build/debug/pc.raw -QlPath mdv1_imql.raw
```

El checksum es una ayuda rápida, no sustituye al diff byte a byte.

4. MT.INF y temporización

`SV_RAND` en el offset `$2E` es un número aleatorio, no un contador de 50 Hz. Se ha retirado la hipótesis de leer `$2802E` como temporización. La fase 1 no depende del reloj; el contador real, la sincronización y el parpadeo se tratan como trabajo posterior (1b), con una verificación específica en QDOS y en cada emulador.

5. Alcance de las primitivas

No se añaden líneas arbitrarias ni sprites en esta fase. `fb_blit8` y el sprite móvil con máscaras se reservan para la fase 2; su desplazamiento para `x` no alineado a 8 se corregirá y probará allí.

6. Organización de las copias

El código de trabajo permanece en las rutas que ya usan los makes. Al cerrar una fase se guarda una copia en su directorio de archivo: `Fase 1/game.c` para esta fase y `fase 0/hola.c` para la fase 0. La copia actual de `Fase 1/game.c` es provisional hasta la validación QL. `hola/hola.c` conserva una copia de trabajo para que `make hola` y `xtc68/compilar.bat hola` sigan funcionando sin cambios.

**Orden:**

1. Patrones y volcado raw en PC.
2. Base de pantalla y volcado raw en QL.
3. Comparación visual en QL y script PowerShell.
4. Documentar el resultado real en `NOTAS_QL` §2 y cerrar o archivar la fase solo cuando ambos criterios estén verificados.