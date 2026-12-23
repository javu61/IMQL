# IMQL: notas técnicas del Sinclair QL

**Destino obligatorio:** QL físico original, **68008 a 7,5 MHz y 128 KB de RAM sin ampliaciones**. Las pruebas en emuladores no sustituyen la validación en la máquina real.

## 1. Cadena de compilación

Se utilizará **xtc68/C68 en Windows**, sin WSL ni GCC m68k-linux-gnu. Ya se ha probado por separado un programa C «Hola Mundo» compilado con `qcc` y ejecutado en **Q-emuLator 4 y QPC2**.

Ejemplo de compilación mínima:

```bat
set "PATH=C:\xtc68\bin;%PATH%"
set "QDOS=C:\xtc68\share\qdos"
qcc -o hola hola.c
```

En la prueba realizada, el ejecutable generado por xtc68 llevaba un tráiler `XTcc` seguido del *dataspace*. Q-emuLator devolvía `Bad Parameter` al ejecutarlo directamente desde el directorio montado; el script `Convert-QDOS.ps1` resolvió el problema al convertirlo al formato de cabecera QDOS que acepta el emulador. El BAT `compilar.bat` automatiza compilación, conversión y copia opcional a un directorio. El binario convertido se ejecutó en ambos emuladores.

Ejemplo de ejecución:

```text
EXEC_W MDV1_hola_bin
```

La migración de **IMQL** a esta cadena está pendiente. No se deben confundir las pruebas del «Hola Mundo» con pruebas del juego.

## 2. Memoria y pantalla

- Pantalla QL modo 8: **256 × 256 píxeles físicos**, **8 colores** y **32.768 bytes** de memoria.
- La API común usa **512 × 256 coordenadas lógicas**; la X física es `x / 2`. Cada palabra contiene cuatro píxeles con bits `G F R B`; el bit de parpadeo se ignora.
- Colores lógicos: negro `0`, azul `1`, rojo `2`, magenta `3`, verde `4`, cian `5`, amarillo `6` y blanco `7`.
- La dirección base no se fija como requisito: la implementación actual usa `MT.INF`, `SV_CHBASE` (`$78`) y `SD_SCRB` (`$32`) del canal 0, con `0x20000` solo como respaldo. La validación en QL físico queda para la fase 11. Para SMSQ/E será necesario contrastar `SD.EXTOP`.
- Seleccionar el modo 8 explícitamente al iniciar; no depender de que el usuario pulse F1.
- Al terminar, `plat_shutdown()` escribe `mdv1_imql.raw` con `io_open`/`fs_save`/`io_close`; el archivo contiene los 32 768 bytes empaquetados del framebuffer en modo 8, sin cabecera PGM.

**Decisión actual:** no reservar de entrada un segundo framebuffer permanente de 32 KB en el QL. Preferir acceso a pantalla y redibujado de regiones modificadas; evaluar pequeños búferes de restauración de fondo. La capa común conservará la representación de vídeo del QL.

Los **128 KB son memoria total**: sistema, pantalla, programa, datos y pila compiten por ese espacio. No se fijará una cifra de RAM libre sin medirla en el QL real.

## 3. Medición de memoria

Registrar para cada hito relevante:

- Tamaño del ejecutable y *dataspace* solicitado.
- Memoria libre antes y después de cargarlo.
- Uso de memoria estática, pila y recursos.
- Máximo consumo durante cambios de habitación y escenas con varios sprites.
- Margen libre en el caso más desfavorable.

Evitar asignaciones dinámicas frecuentes, recursión y duplicación de recursos. Estudiar carga bajo demanda si es necesaria, pero **sin asumir disco duro ni ampliación**: el soporte de almacenamiento físico queda pendiente de decidir.

## 4. Código C y rendimiento

El motor común se escribirá en C89 compatible con C68. Comprobar tamaños de tipos (`u8`, `u16`, `u32`) y no presuponer que `int` o las estructuras tienen la misma representación que en GCC de PC.

Evitar en bucles críticos operaciones de 32 bits costosas, conversiones innecesarias y repintado de toda la pantalla. Medir antes de introducir ensamblador 68000; cualquier optimización específica debe quedar aislada de la lógica común.

## 5. Teclado

La capa QL consulta **estado de teclas** mediante `plat_keys()`, sin depender de un canal de consola. Usa `MT.IPCOM` comando 9 —el mismo mecanismo de `keyrow()` de C68— para leer directamente las filas 1 y 7 del teclado:

- Fila 1: flecha izquierda (`0x02`), arriba (`0x04`), derecha (`0x10`), `ESC` (`0x08`), `SPACE` (`0x40`) y abajo (`0x80`).
- Fila 7: `CTRL` (`0x02`).

`SPACE` o `CTRL` producen `KEY_FIRE`; `ESC` produce `KEY_QUIT` y cierra el bucle para guardar `mdv1_imql.raw`. La lectura devuelve el estado simultáneo de las teclas y los errores IPC negativos se ignoran. El guion `--demo` se mantiene solo en PC. La lectura directa puede tener problemas de ghosting con ciertas combinaciones y debe validarse en Q-emuLator y QL físico; la compilación con stub no demuestra ese comportamiento.

## 6. Temporización

El bucle común ejecuta un **tick** lógico de **20 ms**. `plat_cycle_begin()` marca el inicio y `plat_wait_cycle()` espera solo el tiempo restante. La física no lee el reloj de la plataforma. En QL, `plat_init()` registra una rutina con `MT.LPOLL`, el polling de 50/60 Hz documentado por QDOS; la rutina solo incrementa un contador volátil de 32 bits. El inicio se sincroniza con ese evento y la espera final se basa en la diferencia de eventos. Al cerrar se retira con `MT.RPOLL`.

El objetivo es el QL PAL de **50 Hz**, equivalente a un ciclo de 20 ms. El polling QDOS también puede ser de 60 Hz según el sistema/video; en ese caso hará falta ajustar la sincronización y validarlo. Si el trabajo supera el ciclo no hay espera final y el juego puede ralentizarse ligeramente. No se utiliza `MT.RCLCK` para la física porque devuelve segundos y no proporciona resolución de milisegundos. `SV_RAND` (`$2E`) es un número aleatorio y **no** es el contador de 50 Hz; la antigua dirección `$2802E` se ha retirado.

La llamada desde C a la rutina de polling, su frecuencia real, la sincronización inicial y la espera final deben validarse en Q-emuLator y QL físico. La compilación con stub no demuestra ese comportamiento. El parpadeo se tratará como trabajo independiente.

## 7. Sonido

Implementar inicialmente `plat_beep(pitch, frames)` con pitidos simples del QL. Verificar duración, bloqueo y comportamiento de la llamada real. Sin voces digitalizadas ni hardware adicional.

## 8. Compatibilidad y depuración

- **Q-emuLator 4:** comprobar ejecución QDOS, pantalla y teclado con configuración de QL original.
- **QPC2:** pruebas funcionales complementarias; SMSQ/E no equivale exactamente al QDOS y hardware originales.
- **QL físico:** criterio definitivo de memoria, velocidad, teclado y sonido.

Mantener pruebas reproducibles de píxeles, máscaras, sprite móvil, colisiones, teclado y tiempos. La depuración detallada de lógica se hará prioritariamente en PC, sin asumir que la ejecución en PC valida el hardware QL.

## 9. Arquitectura antigua y migración

El prototipo previo empleaba `m68k-linux-gnu-gcc`, `crt0.S`, `ql.ld`, `rt.c`, `mkql.py`, relocalización propia y carga mediante `RESPR + LBYTES + CALL`. Son **decisiones heredadas, no requisitos actuales**; ya se han retirado del árbol (siguen en el historial de git); el nuevo destino usa el arranque y enlace de C68 y ejecución mediante `EXEC_W`.

El borrador anterior documentaba pruebas con QEMU m68k y escritura en `0x20000`; esas pruebas pertenecen a la cadena antigua. No demuestran todavía que IMQL funcione con xtc68 en un QL físico.

## 10. Pendientes prioritarios

1. Compilar el código común existente con C68.
2. Verificar la base del framebuffer, el modo gráfico y la igualdad de los volcados raw de la fase 1.
3. Validar en Q-emuLator y QL físico el teclado, el polling `MT.LPOLL`, la sincronización y duración real del ciclo y el pitido; no usar `SV_RAND` como reloj.
4. Medir memoria y rendimiento en el QL de 128 KB.
5. Determinar soporte de almacenamiento y carga de habitaciones.

**Compilación actual:** `xtc68\compilar.bat [destino]` compila `game/` + `platform_ql/` con `qcc -O -Igame` y genera `build\ql\imql_bin` con `xtc68\Convert-QDOS.ps1`. Pendiente de validar el multifichero y `-I` con xtc68.

**Fase 1 (patrones y volcados):** en PC se ejecuta el binario con `--demo --dump-raw <archivo.raw>`; en QL se ejecuta el binario de prueba y `plat_shutdown()` genera `mdv1_imql.raw`. Después se compara con `tools/compare_fb.ps1`. La validación PC/QL reportada fue correcta y la fase está cerrada; la copia archivada está en `Fase 1/`.

**Fase 0 (prueba del sistema):** `make hola` (PC y QL) y `make ql` (PC debug + `build\ql\imql_bin`). La copia archivada está en `fase 0/hola.c` y la copia de trabajo en `hola/hola.c`. Directorio opcional de copia: `make ql QL_DIR=C:/emu/mdv1` (barras normales). Ruta del compilador: variable `XTC68` (por defecto `C:\xtc68`). Con `compilar.bat` a mano: `xtc68\compilar.bat [hola] [destino]`; una ruta relativa de destino cuenta desde la raíz del repositorio.
