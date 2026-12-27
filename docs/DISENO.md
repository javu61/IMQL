# Diseño actual de IMQL

## Objetivo

Portar Impossible Mission al Sinclair QL original de 128 KB, usando PC con SDL2 para desarrollo y depuración. La base actual prioriza una compilación común, una habitación jugable y una base de entidades comprensible; las reglas completas del juego se añaden después.

## Tiempo y bucle

- El contador de plataforma avanza a 50 Hz.
- Cada ciclo consume inicialmente **2 ticks**.
- Resultado: **25 FPS**, con un objetivo de **40 ms por ciclo**.
- La física avanza una vez por ciclo; no consulta el reloj directamente.
- El bucle espera hasta el próximo deadline y descarta el retraso acumulado si un ciclo se pasa.
- La pausa detiene la actualización lógica, pero mantiene la presentación y la espera.

## Pantalla y coordenadas

- QL modo 8: 256 × 256 píxeles físicos, 8 colores y 32 768 bytes.
- El framebuffer común usa coordenadas físicas.
- La sala ocupa 240 × 192 píxeles dentro de la pantalla.
- El resto de la pantalla se reserva para el HUD.
- La rejilla de colisiones tiene 30 columnas × 24 filas de bloques de 8 × 8 píxeles.
- No se reserva un segundo framebuffer completo en el QL.

## Arquitectura

- `game/main.c`: inicialización y arranque.
- `game/game_loop.c`: entrada, actualización, dibujado y espera del ciclo.
- `game/sala_tipos.h`: tipos y límites de salas y entidades.
- `game/sala_loader.c`: copia de datos estáticos al estado activo.
- `game/salas_ejemplo.c`: datos de la habitación de prueba.
- `game/jugador.c`: movimiento, salto y colisiones del jugador.
- `game/entorno.c`: movimiento básico de elevadores.
- `game/robots.c`: patrulla y contacto peligroso.
- `game/render.c`: sala base cacheada, entidades y HUD; actualiza solo los sprites que cambian.
- `game/fb.c`: primitivas del framebuffer QL modo 8 y líneas por tramos.
- `platform_pc/`: SDL2, teclado, reloj y presentación.
- `platform_ql/`: QDOS, pantalla, teclado y contador de 50 Hz.

## Entrada

`InputState` distingue los estados mantenidos de las pulsaciones nuevas mediante `arriba_press`, `abajo_press` y `salto_press`. El bucle calcula estas pulsaciones a partir del estado anterior. Las direcciones izquierda/derecha se leen como estado continuado.

## Estado de la base

Implementado como base:

- Carga de una habitación de ejemplo.
- Movimiento horizontal, salto, gravedad y colisiones básicas.
- Patrulla horizontal de robots y detección de contacto.
- Elevadores con destino mínimo/máximo y transporte del jugador.
- Dibujado de la sala base y de los sprites con restauración del fondo.
- Demo PC con salida automática y volcados PGM/raw.

Pendiente para el siguiente desarrollo:

- Ajustar sprite, colisiones y transiciones entre salas.
- Completar comportamientos de robots, objetos y mobiliario.
- Medir y ajustar el cache de dibujado en el QL.
- Incorporar reglas de partida, tiempo, vidas y progresión.
- Validar compilación y comportamiento en QL real.

## Plan de trabajo

1. Dejar compilables PC y QL con la base actual.
2. Verificar y ajustar habitación, jugador y enemigos en PC.
3. Comparar framebuffer y medir memoria/tiempo en QL.
4. Ampliar contenido y reglas sin romper la base común.
5. Optimización y validación final en hardware QL de 128 KB.
