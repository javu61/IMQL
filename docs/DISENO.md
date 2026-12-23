# IMQL: diseño del juego

**Estado:** especificación funcional inicial. Las reglas no verificadas en la versión de referencia se marcan como pendientes.

## 1. Alcance

Portar **Impossible Mission** tomando como referencia su versión en blanco y negro para ZX Spectrum. Se busca conservar su identidad jugable: exploración, plataformas, robots, búsqueda de objetos y resolución del puzle. Se prescinde de voces y sonidos digitalizados, sustituyéndolos cuando proceda por texto o pitidos sencillos.

No se plantea inventar un juego distinto ni rediseñar arbitrariamente las habitaciones: las adaptaciones deberán responder a la pantalla, memoria y rendimiento del QL.

## 2. Mecánicas que se estudiarán

- Desplazamiento del personaje, carrera, salto, caídas y colisiones.
- Plataformas, pasillos y ascensores.
- Exploración de habitaciones y conexiones entre ellas.
- Robots, movimientos, patrones de vigilancia y consecuencias del contacto.
- Registro y búsqueda de mobiliario u objetos.
- Recogida y combinación de piezas de puzle, contraseña y resolución final.
- Tiempo límite, penalizaciones, muerte, victoria y derrota.
- Mapa de exploración que se completa durante la partida.

### Referencias del borrador anterior, pendientes de contrastar

El diseño previo proponía **32 salas**, distribución aleatoria por partida, piezas y contraseña aleatorias, comportamiento de robots elegido por partida, **seis horas** de tiempo límite y **diez minutos** de penalización por muerte. Estas cifras y reglas **no se adoptan todavía como hechos confirmados**: se verificarán contra la versión Spectrum que se use como referencia. El antiguo catálogo de **8–12 salas inventadas** queda descartado como objetivo del port, aunque podría servir para prototipos técnicos.

## 3. Pantalla y presentación

- Referencia Spectrum: **256 × 192**.
- Destino QL: **512 × 256**, modo de cuatro colores, con presentación monocroma.
- El escalado 2× en ambos ejes no cabe verticalmente: 192 × 2 = 384 > 256.

Antes de convertir todos los recursos se probará una habitación y el personaje animado. Se compararán escalado horizontal, ajuste de proporciones, área de juego e interfaz. La disposición definitiva queda **pendiente**.

El motor utilizará recursos compactos y un formato de dibujo coherente con el framebuffer del QL. Se evitará duplicar fondos completos en RAM.

## 4. Modelo del juego

Se propone separar:

1. **Estado global:** partida, tiempo, progreso, mapa y puzle.
2. **Habitación activa:** plataformas, mobiliario, ascensores y robots presentes.
3. **Jugador:** posición, movimiento, animación y estado.
4. **Reglas:** colisiones, interacción, eventos y transiciones.
5. **Recursos:** sprites, máscaras, datos de salas y elementos de interfaz.

Los datos de las salas deben estar separados de su representación en pantalla para facilitar pruebas y adaptación de escala. No se decidirá todavía si los recursos se precargan o se leen bajo demanda; dependerá del presupuesto de memoria y del soporte disponible en el QL físico.

## 5. Control y sonido

Acciones lógicas previstas: izquierda, derecha, arriba, abajo, acción/salto, pausa y salida. El mapeo físico de teclas será específico de cada plataforma. Se deben probar combinaciones simultáneas y distinguir teclas mantenidas de pulsaciones nuevas cuando la mecánica lo requiera.

El sonido inicial consistirá en **pitidos simples**. No se utilizará audio digitalizado ni se exigirá hardware sonoro adicional.

## 6. Aleatoriedad y reproducibilidad

Si se confirman reglas aleatorias, el generador de partidas deberá poder utilizar una **semilla fija durante las pruebas** para reproducir distribución de habitaciones, objetos y robots en PC y QL. En el juego final podrá elegirse una semilla variable. El algoritmo deberá ser portable y de coste moderado para el 68008.

## 7. Fases de desarrollo

| Fase | Resultado verificable | Estado |
|---|---|
| 0 | Compilación mínima común con GCC y xtc68 | Parcial: Hola Mundo validado; IMQL con xtc68 pendiente |
| 1 | Formato de pantalla y primitivas gráficas equivalentes | En curso: implementación PC; validación QL pendiente |
| 2 | Sprites monocromos con máscaras y borrado correcto | - |
| 3 | Una habitación de prueba | - |
| 4 | Jugador, movimiento, salto y colisiones | - |
| 5 | Ascensores y conexiones | - |
| 6 | Robots y muerte | - |
| 7 | Mobiliario, búsqueda y objetos | - |
| 8 | Mapa, generación y puzle | - |
| 9 | Integración y reglas completas | - |
| 10 | Optimización y validación final en QL físico | - |

Cada fase debe funcionar en PC y compilar para QL antes de considerarse cerrada. Las pruebas de memoria y rendimiento en hardware real se introducirán cuanto antes.

## 8. Decisiones y cuestiones abiertas

**Decidido:** port de la versión monocroma del Spectrum; motor común en C; sin voces digitalizadas; QL original de 128 KB como destino obligatorio.

**Pendiente:** reglas exactas del original, representación visual, número y disposición de habitaciones, comportamiento de robots, formato final de recursos, sistema de carga y frecuencia efectiva de juego.

**Descartado como requisito:** catálogo de salas nuevo e independiente del juego de referencia; ampliación de RAM obligatoria.

## Plan de la fase 1 («Formato de pantalla y primitivas gráficas equivalentes»)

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