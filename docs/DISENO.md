# Diseño del juego (borrador)

Inspirado en Impossible Mission (Epyx, 1984), versión sencilla y monocroma. Sin voces.

## Reglas que se mantienen del original

- 32 salas conectadas por ascensores y pasillos, **dispuestas al azar en cada partida**.
- Se buscan piezas de un puzle repartidas en el mobiliario; las piezas y la contraseña se reparten al azar.
- Los robots cambian de comportamiento entre partidas, pero es constante dentro de una partida.
- Tiempo límite de seis horas de juego, con diez minutos menos por cada muerte.
- Mapa que se va rellenando con las salas visitadas (el "ordenador de bolsillo").

## Decisiones propias

- Catálogo de salas **diseñado desde cero** (empezar con 8–12), no copiado del original.
- Un generador coloca las salas, reparte las piezas y elige el comportamiento de los robots.
- Sonido: pitidos por el altavoz del QL; texto en pantalla en lugar de voz.

## Hitos

0. Cadena de herramientas (hecho): PC y QL pintan lo mismo.
1. Sala fija: plataformas, jugador que corre y salta.
2. Ascensores y colisiones.
3. Robots y muerte.
4. Mobiliario y búsqueda de piezas.
5. Generador de salas y puzle final.
6. QL real: teclado, 50 Hz, sonido.
