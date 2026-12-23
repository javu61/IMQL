# Fase 6: Elevadores y conexiones

**Estado:** en curso; alcance confirmado: habitación de referencia, elevadores por huecos y transiciones

**Objetivo:** disponer de una primera implementación verificable de la habitación de pruebas facilitada, con paredes, suelos y elevadores, sin incorporar todavía robots, objetos, mobiliario ni reglas completas del juego.

## Alcance

- Primera habitación basada en `graficos/sala_pruebas.png`, simplificada a paredes, suelos y elevadores.
- Fondo cian, suelos de placas horizontales amarillas y negras, y elevadores con rayas diagonales.
- Cuatro elevadores con paradas determinadas por los huecos y las plataformas contiguas de la referencia.
- Transporte del jugador cuando está apoyado sobre el elevador.
- Segunda sala conservada para las transiciones laterales ya probadas; la entrada de retorno a la primera queda en `(104,116)`.
- Controles y física de la fase 5, sin control horizontal en el aire.
- Bucle común de un tick por ciclo, con marca de inicio, colisiones y espera del tiempo restante para completar 20 ms.
- Presentación QL modo 8 y demostración determinista en PC; lectura de teclado real en QL.

## Regla de movimiento de los elevadores

Cada pulsación nueva de `ARRIBA` o `ABAJO` produce un trayecto hasta el siguiente piso contiguo accesible:

1. Se examinan los niveles siguientes en la dirección pedida.
2. Si el elevador cabe en el hueco pero no hay una plataforma contigua, se continúa buscando; por eso puede recorrer varios niveles.
3. Si encuentra una plataforma contigua, se detiene ahí.
4. Si un suelo o techo intersecta el hueco o el recorrido completo antes de encontrar esa plataforma, el movimiento se bloquea: no se traspasan suelos ni techos.

El movimiento es continuo y se interpola en punto fijo por tick, sin salto instantáneo entre niveles. `ELEVADOR_TICKS_PER_FLOOR` es una constante de **75 ticks por nivel**: a 20 ms por ciclo, un nivel tarda 1,5 s y un trayecto de `N` niveles tarda `75 × N` ticks. La física avanza con `game_tick()`; no consulta el reloj de la plataforma.

Mantener la tecla no repite el trayecto. Hay que soltarla y pulsar de nuevo para continuar. Si se pulsan ambas direcciones a la vez o el jugador está en el aire, el elevador no se mueve.

Cada iteración comienza con `plat_cycle_begin()` y termina con `plat_wait_cycle()`. El tick dura 20 ms como referencia; la espera final es solo la diferencia entre ese objetivo y el trabajo realizado. Si el dibujado supera 20 ms no hay pausa y el juego puede ir algo más lento. Las colisiones se resuelven antes de presentar; los robots, rayos y demás elementos móviles utilizarán el mismo tick cuando se incorporen.

Las paradas resultantes de `graficos/sala_pruebas.png` son:

| Elevador | Posición lógica X | Pisos de parada (Y) | Número |
|---|---:|---|---:|
| Derecho | `440` | `64, 124, 188, 244` | 4 |
| Superior izquierdo | `64` | `64, 124, 188` | 3 |
| Extremo izquierdo | `24` | `188, 244` | 2 |
| Central | `296` | `156, 220` | 2 |

## Referencia y decisiones de prototipo

- `graficos/sala_pruebas.png` es la referencia de la habitación; `graficos/ImpossibleMission.png` conserva el mapa completo como referencia general.
- Se omiten deliberadamente el personaje y los robots de la imagen de referencia, además del mobiliario, objetos y decoraciones; se añadirán en fases posteriores.
- La segunda sala es un prototipo de conexión, no una reproducción completa del mapa.
- La API común conserva coordenadas lógicas de `512 × 256`; QL modo 8 tiene `256 × 256` píxeles físicos y la X física es `x / 2`.

## Implementación

1. Separar los datos y el dibujado de la habitación actual de su representación fija en `game/game.c`.
2. Incorporar los cuatro elevadores, sus huecos, plataformas contiguas y transporte del jugador.
3. Detectar pulsaciones nuevas de subida/bajada y animar el trayecto por ticks para no repetirlo mientras la tecla permanezca pulsada.
4. Mantener el estado de habitación activa y las posiciones de entrada/salida.
5. Actualizar la demostración para probar los trayectos y conservando las pruebas de colisiones de la fase 5.
6. Marcar el inicio de cada ciclo y esperar solo el tiempo restante, sin usar el reloj de la plataforma para avanzar la física.
7. Validar C89, raw PC, pruebas de ticks y sintaxis QL; no dar por válida la ejecución física sin probarla.

## Criterios de cierre

- Cada elevador utiliza las paradas derivadas de la referencia y no cruzan suelos ni techos.
- El jugador viaja con el elevador y no se arrastra cuando no está apoyado sobre él.
- Mantener una dirección no produce trayectos consecutivos; una pulsación nueva sí.
- La transición cambia de habitación una sola vez y coloca al jugador en una entrada segura.
- No se pierden colisiones, inercia ni comportamiento de teclado de la fase 5.
- Los fuentes se archivan en `fase 6/` al cerrar la fase.

## Verificación realizada

- Compilación estricta C89 de `game/fb.c` y `game/game.c`.
- Build PC con stub SDL y generación de un raw de 32 768 bytes.
- Prueba directa de los trayectos con reloj de ticks: 75 ticks por nivel y 150 ticks al recorrer dos niveles, interpolación en cada tick, paradas 4, 3, 2 y 2, saltos sobre niveles sin plataforma, bloqueo por suelo/techo, pulsación mantenida, jugador en el aire y transiciones bidireccionales.
- Prueba PC con reloj controlado de `plat_cycle_begin()` y `plat_wait_cycle()`: la espera final se reduce cuando aumenta el trabajo y un ciclo tardío no añade pausa.
- Regresiones de inercia, control en el aire y colisiones aleatorias de la fase 5.
- Sintaxis QL con stub QDOS, prueba del mapeo de teclado y pruebas del contador modular, la espera bloqueante y la sincronización de `MT.LPOLL` con eventos ficticios.
- La compilación xtc68 real, la comparación raw con QL y la validación en Q-emuLator/QL físico siguen pendientes; la lentitud QL se difiere a la fase 11.

## Resultado de la implementación

- `game/game.c` contiene la habitación de referencia simplificada y la segunda sala de conexión.
- Los elevadores calculan su siguiente parada a partir de los suelos estáticos: hueco libre, plataforma contigua y ausencia de bloqueos intermedios.
- La demo de 240 ticks camina hasta el elevador superior izquierdo, inicia un descenso continuo hasta el siguiente piso contiguo y después se desplaza hacia la derecha.
- El bucle común usa `game_tick()`, marca el inicio con `plat_cycle_begin()` y termina con `plat_wait_cycle()`; los elevadores no consultan el reloj.
- El raw generado en PC tiene 32 768 bytes; su comparación con QL físico queda pendiente.
- Los fuentes todavía no se archivan en `fase 6/` porque la fase está en curso.
