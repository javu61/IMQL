# Fase 4: Una habitación de prueba

**Estado:** cerrada; fuentes archivados en `fase 4/`; validación QL física pendiente para la fase 11

**Objetivo:** disponer de una habitación gráfica de prueba con paredes, suelo y plataformas, y comprobar que el sprite puede moverse por ella sin alterar incorrectamente el fondo.

## Alcance

- Una sola habitación con marco exterior, suelo, tres plataformas y un muro vertical.
- El sprite de la fase 3 se mantiene con su máscara y su búfer de restauración.
- Movimiento por teclado o por el guion determinista de 120 fotogramas.
- Conservación de los volcados raw PC/QL y del comparador existente.

No se incluyen física de colisiones, saltos, ascensores, conexiones entre salas, robots ni jugador controlado por reglas de juego.

## Implementación prevista

1. Dibujar la habitación en `game/game.c` con las primitivas existentes de `fb.c`.
2. Mantener el sprite dentro de los límites de la pantalla y restaurar la región anterior antes de dibujarlo en la nueva.
3. Usar un recorrido determinista que pase sobre la primera plataforma para ejercitar el borrado sobre elementos del escenario.
4. Documentar los resultados en este mismo archivo y archivar los fuentes solo al cerrar la fase.

## Criterios de cierre

- Las paredes, el suelo y las plataformas permanecen intactos después de que el sprite pase por encima.
- El raw inicial y final del guion de 120 fotogramas son idénticos.
- Los fotogramas intermedios coinciden con un modelo independiente de la habitación y del sprite.
- PC y QL generan el mismo raw final cuando el ejecutable QL esté disponible.
- La validación en QL físico queda para la fase 11.

## Verificación prevista

- Compilación C89 de los fuentes comunes.
- Ejecución PC del guion completo y comparación de los raw intermedios y final.
- Comparación PC/QL cuando esté disponible el volcado QL.

## Resultado de la implementación

- `game/game.c` dibuja el marco exterior, el suelo, tres plataformas y el muro vertical.
- El sprite conserva su máscara y restaura correctamente el escenario al moverse.
- Los raw PC de los fotogramas 0, 30, 60, 90 y 120 coinciden con el modelo independiente de la habitación.
- El raw inicial y final son idénticos; checksum `538752`.
- Los fuentes comunes de esta fase se han archivado en `fase 4/`.
- Falta ejecutar QL y comparar su raw; la validación en QL físico queda para la fase 11.
