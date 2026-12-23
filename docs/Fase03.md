# Fase 3: sprites monocromos en movimiento

**Estado:** cerrada

**Objetivo:** demostrar un sprite monocromo de 8 × 8 píxeles con máscara, movimiento por píxeles no alineados y restauración exacta del fondo en PC y QL.

## Alcance

- Un sprite de prueba, con bitmap y máscara independientes.
- Movimiento horizontal y vertical controlado por teclado o por el guion determinista de demostración.
- Fondo estático con bordes y damas para hacer visible cualquier error de borrado.
- Conservación de los volcados raw y del comparador de la fase 2.

No se incluyen física de jugador, colisiones, habitaciones, robots ni varios sprites a la vez.

## Implementación prevista

1. Añadir a `fb.c` las primitivas de lectura de píxeles, guardado de una región de 8 píxeles de ancho, restauración y dibujo con máscara. Un bit a 1 de la máscara marca píxeles visibles; un bit a 0 deja intacto el fondo.
2. Guardar los colores de la región ocupada por el sprite en un búfer pequeño de 64 bytes, sin reservar otro framebuffer completo en el QL.
3. Al mover el sprite, restaurar primero la posición anterior, guardar el fondo de la nueva posición y dibujar de nuevo. Limitar la posición para que el sprite permanezca dentro de `(0,0)-(511,255)`.
4. Usar un guion de 120 fotogramas para que PC y QL terminen en el mismo estado y puedan compararse los volcados raw.

## Criterios de cierre

- Dibujar y restaurar un sprite sobre un fondo conocido produce exactamente los mismos 32 768 bytes que antes, incluso con `x=3` y píxeles transparentes.
- El movimiento no deja restos del sprite en la posición anterior.
- PC y QL generen el mismo volcado raw al final del guion de 120 fotogramas.
- La validación en QL físico queda para la fase 11.

## Verificación prevista

- Prueba local de dibujo, máscara, desplazamiento no alineado y restauración byte a byte.
- Ejecución PC del guion completo y volcado raw final.
- Comparación PC/QL cuando el ejecutable QL y su volcado estén disponibles.

## Resultado de la implementación

- Se añadieron `fb_getpixel`, `fb_sprite_save`, `fb_sprite_restore` y `fb_sprite_draw` a `game/fb.c`.
- El demo de `game/game.c` usa un búfer de 64 bytes y un recorrido de 120 fotogramas que vuelve a la posición inicial.
- La prueba de primitivas verificó máscara, `x=3` y restauración byte a byte, incluidas posiciones solapadas.
- Los raw PC de los fotogramas 0, 30, 60, 90 y 120 coinciden con un modelo independiente del fondo, la máscara y las posiciones.
- El raw inicial y final son idénticos; checksum `818112`.
- Validación reportada: el sprite se mueve con el cursor en PC y mediante el guion en QL; el fondo y el borrado no presentan errores.
- El leve parpadeo QL queda pendiente para la fase de sincronización.
- Los fuentes de la fase quedan archivados en `fase 3/`.
