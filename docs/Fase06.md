# Fase 6: Ascensores y conexiones

**Estado:** en curso; alcance confirmado: ascensor y dos salas

**Objetivo:** disponer de una primera implementación verificable de una plataforma ascensor y de la transición entre dos habitaciones de prueba, sin incorporar todavía robots, objetos ni reglas completas del juego.

## Alcance

- Dos habitaciones estáticas de prueba, conectadas lateralmente en ambas direcciones.
- Un ascensor vertical automático con posición, velocidad, límites y representación gráfica.
- El ascensor espera en la parte superior hasta que el jugador se sube; después recorre entre `y=96` y `y=160`.
- Transporte del jugador cuando está apoyado sobre el ascensor.
- Cambio de habitación al alcanzar la salida lateral y colocación del jugador en una entrada segura.
- Controles y física de la fase 5, sin control horizontal en el aire.
- Demostración determinista en PC y lectura de teclado real en QL.

## Referencia y decisiones de prototipo

- `graficos/ImpossibleMission.png` se usa como referencia visual de los conductos verticales, las cabinas y los pasillos entre habitaciones.
- Los fondos verde/cian del mapa Spectrum son una referencia gráfica; el QL conserva su presentación monocroma.
- Las dos salas y las posiciones de entrada son un prototipo técnico, no una reproducción completa del mapa.
- El ascensor se mueve automáticamente una vez activado y el jugador lo acompaña solo mientras está apoyado sobre él.

## Implementación prevista

1. Separar los datos y el dibujado de la habitación actual de su representación fija en `game/game.c`.
2. Incorporar el estado del ascensor y las reglas de apoyo/transporte del jugador.
3. Incorporar el estado de habitación activa y las posiciones de entrada/salida.
4. Actualizar la demostración para probar el ascensor y la transición, conservando las pruebas de colisiones de la fase 5.
5. Validar C89, raw PC y sintaxis QL; no dar por válida la ejecución física sin probarla.

## Criterios de cierre

- El ascensor se detiene en sus límites y no arrastra al jugador cuando este no está sobre él.
- La transición cambia de habitación una sola vez y coloca al jugador en la entrada correcta.
- No se pierden colisiones, inercia ni comportamiento de teclado de la fase 5.
- Los fuentes se archivan en `fase 6/` al cerrar la fase.

## Verificación prevista

- Compilación estricta C89 y build PC con stub SDL.
- Raw PC y modelo independiente para las posiciones relevantes.
- Sintaxis QL con stub QDOS y prueba del mapeo de teclado.
- Validación en Q-emuLator/QL físico y optimización de rendimiento para las fases posteriores.

## Resultado de la implementación

- `game/game.c` separa los sólidos y el dibujado de dos habitaciones y mantiene el ascensor como sólido dinámico de la primera.
- El ascensor espera en `y=96` hasta que el jugador se sube, después se mueve entre `y=96` y `y=160` y transporta al jugador solo mientras está apoyado sobre él.
- La salida derecha de la primera sala lleva a la segunda en `(32,216)`; la salida izquierda de la segunda regresa a la primera en `(456,216)`.
- La demo de 360 frames sube al ascensor, desciende, sale, cruza a la segunda sala y regresa; los cambios de habitación son visibles en los raw 175 y 320.
- Los raw PC de los frames 0, 60, 120, 174, 175, 240, 319, 320 y 360 coinciden byte a byte con el modelo independiente.
- Las pruebas directas de arrastre, límites, aterrizaje sobre el ascensor, borrado de su posición anterior, ausencia de arrastre fuera de él y transiciones bidireccionales han pasado.
- `graficos/ImpossibleMission.png` queda documentado como referencia visual; los fondos de color del Spectrum no cambian el destino monocromo del QL.
- Compilación C89 y sintaxis QL con stubs verificadas. La lentitud QL se difiere a la fase 11 y no se ha ejecutado QL físico.
- Los fuentes todavía no se archivan en `fase 6/` porque la fase está en curso.
