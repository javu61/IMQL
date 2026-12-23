# Fase 5: Jugador, movimiento, salto y colisiones

**Estado:** en curso

**Objetivo:** convertir el sprite de demostración en un jugador controlado por la habitación de la fase 4, con movimiento horizontal, salto, gravedad y colisiones con el suelo, las plataformas y el muro vertical.

## Alcance

- Movimiento horizontal con `KEY_LEFT` y `KEY_RIGHT`.
- Inercia horizontal durante el salto y la caída: si se sueltan los cursores en el aire, se conserva la dirección; al aterrizar se detiene si no hay dirección pulsada.
- Salto con `KEY_FIRE` únicamente cuando el jugador está apoyado.
- Gravedad y caída al salir de una plataforma.
- Colisiones por ejes con los rectángulos sólidos de la habitación.
- Aterrizaje sobre la parte superior de una plataforma y parada horizontal ante un muro.
- Guion determinista de 120 fotogramas que ejerza desplazamiento, salto y aterrizaje, y termine en la posición inicial.
- Conservación del framebuffer, la máscara del sprite y el búfer de 64 bytes de fondo.
- Teclado real en QL mediante `MT.IPCOM`: cursores, `SPACE`/`CTRL` para saltar y `ESC` para salir.

No se incluyen animación del jugador, ascensores, robots, muerte, varias habitaciones ni validación física en QL; esta última queda para la fase 11. El parpadeo QL se mantiene aparte para el trabajo de sincronización.

## Implementación

1. Representar los sólidos de la habitación como rectángulos `(x, y, ancho, alto)` compatibles con los dibujados en `game/game.c`.
2. Guardar la posición vertical en punto fijo de 16 bits (8 partes por píxel), con gravedad y velocidad de salto enteros; no usar punto flotante.
3. Guardar la velocidad horizontal `player_vx`: se actualiza con las direcciones pulsadas, se conserva sin dirección en el aire y se cancela al aterrizar o chocar.
4. Separar el movimiento horizontal y vertical: primero se comprueban las colisiones horizontales y después la gravedad y el aterrizaje vertical.
5. Detectar apoyo comprobando si la base del sprite coincide con la parte superior de un sólido y sus rangos horizontales se solapan.
6. Actualizar el guion de demostración: derecha durante 20 frames, salto con derecha en el frame 20, espera para comprobar la inercia, izquierda hasta el frame 80 y espera hasta el frame 120.
7. Mantener `Makefile` y `xtc68/compilar.bat` sin cambios.

## Criterios de cierre

- El jugador no atraviesa el suelo, las plataformas ni el muro vertical.
- El salto solo se inicia desde una posición apoyada y la gravedad devuelve al jugador a una superficie.
- Los raw PC de los fotogramas 0, 30, 60, 90 y 120 coinciden con un modelo independiente.
- El raw inicial y final del guion son idénticos.
- Los fuentes comunes compilan como C89 y para la sintaxis QL disponible en el sandbox.
- Al cerrar la fase se copiarán los fuentes actuales a `fase 5/`.

## Verificación prevista

- Compilación estricta C89 con stub SDL y comprobación de sintaxis QL con stub QDOS.
- Ejecución PC del guion completo y comparación de raw contra un modelo independiente.
- Pruebas adicionales de caída al suelo y parada contra el muro vertical.
- No se dará por válida la ejecución en QL físico en esta fase.

## Resultado de la implementación

- `game/game.c` implementa movimiento horizontal con inercia en el aire, salto con `KEY_FIRE`, gravedad en punto fijo de 16 bits, apoyo, aterrizaje y colisiones por ejes.
- La habitación usa los mismos rectángulos sólidos que los elementos dibujados; los límites del jugador quedan dentro del marco exterior.
- El guion de 120 fotogramas salta con dirección horizontal, comprueba la inercia al soltar los cursores y termina en la posición inicial `(64, 88)`.
- Los raw PC de los fotogramas 0, 30, 60, 90 y 120 coinciden byte a byte con el modelo independiente; posiciones `(64,88)`, `(184,63)`, `(144,65)`, `(64,88)` y `(64,88)`, con checksum `538752` en todos ellos.
- La prueba específica de inercia confirma que, al saltar con derecha y soltar las teclas, `sprite_x` avanza `MOVE_X` por frame; en el suelo se detiene.
- Las pruebas adicionales de caída al suelo (`y=216`), parada ante el muro (`x=216`), salto solo desde apoyo y 100.000 frames aleatorios sin colisiones inválidas han pasado.
- `platform_ql/platform_ql.c` lee el teclado QL real con `MT.IPCOM` y ya no utiliza el guion automático.
- Compilación estricta C89 y sintaxis QL con stub QDOS verificadas; no se ha ejecutado QL físico.
- Los fuentes todavía no se archivan en `fase 5/` porque la fase está en curso.
