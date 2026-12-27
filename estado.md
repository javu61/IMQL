# Estado del proyecto: IMQL

## Base de trabajo actual

- Se eliminó `old/` y se conservó en la base activa el framebuffer modo 8, la plataforma PC y la prueba Hola Mundo.
- Se unificó la API entre `game/`, `platform_pc/` y `platform_ql/`.
- El bucle usa un contador de 50 Hz con 2 ticks por ciclo: 25 FPS y 40 ms por ciclo.
- `game/main.c` inicializa la plataforma, la sala y el jugador.
- `game/sala_loader.c` y `game/salas_ejemplo.c` separan los datos de la habitación de su estado activo.
- `game/jugador.c` implementa movimiento, salto, gravedad y colisiones básicas.
- `game/robots.c` implementa patrulla básica y contacto peligroso.
- `game/entorno.c` implementa movimiento básico de elevadores.
- `game/render.c` cachea la sala base y actualiza solo los sprites que cambian; `game/fb.c` escribe las líneas por tramos.

## Verificación

- Comprobación sintáctica C89 del código común: correcta.
- Compilación PC debug y release enlazadas con un stub SDL2 de prueba: correctas.
- `make test`: demo de 30 ciclos ejecutada; genera PGM y raw de 32 768 bytes.
- Prueba del framebuffer: los 8 colores y las coordenadas 256 × 256 son correctos.
- Sintaxis y enlace QL con stub QDOS: correctos.
- Demo PC con AddressSanitizer y UBSan: sin errores.
- `fb_hline` optimizado: coincide con el dibujo píxel a píxel en las pruebas exhaustivas.
- Raw del cache de render: idénticos al render original en los fotogramas 1, 10, 30, 70 y 100.
- Espera con ticks detenidos: `ESC` interrumpe correctamente la prueba del watchdog.

Pendiente de validación real: SDL2 en MSYS2 UCRT64, compilación con xtc68, ejecución en Q-emuLator y comportamiento en QL físico.

## Próximos pasos

1. Compilar y ejecutar el base PC y corregir los ajustes de colisiones, sprite y dibujado.
2. Compilar el mismo código con xtc68 y comparar los volcados raw PC/QL.
3. Medir memoria y tiempo de ciclo en QL antes de optimizar el redibujado.
4. Ampliar habitaciones, comportamientos de robots, objetos y reglas de juego.
5. Validar teclado, temporización y memoria en QL físico de 128 KB.
