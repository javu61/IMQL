Log del Proyecto: IMQL
## Decisiones Clave y Enfoque Actual ##

- **Descarte de old/**: Las fases y pruebas en old/ se archivan como prototipo descartado (se conservan en Git, pero no como base activa; solo se revalida el framebuffer si es útil).
- **Referencia Visual**: Objetivo basado en la versión de Sinclair Spectrum adaptada a QL Modo 8 (256 × 256 px, 8 colores).
- **Bucle de Juego (50 Hz / 20 ms)**: Basado en deadlines absolutos para evitar la acumulación de retrasos acumulativos entre ciclos tardíos.
- **Hito Prioritario Temprano**: Probar el sprite real animado del jugador (quieto, carrera, salto, caída) sobre suelo liso antes de dibujar habitaciones, evaluando el rendimiento en C para decidir si requiere rutinas en ensamblador.

## Plan de Fases

| Fase | Título | Estado | Tareas |
| :--- | :--- | :--- | :--- |
| F0 | Limpieza y Esqueleto Mínimo | Pendiente | • Limpiar dependencias de `old/` en Makefile y scripts.<br>• Dejar base mínima en `game/` compilable para PC y QL. |
| F1 | Bucle de Tiempo y Entrada | Pendiente | • Scheduler de 20 ms por ciclo con control de retardos.<br>• Control de teclado (lectura de estado, pausa y salida). |
| F2 | Sprite Real del Jugador y Física Básica | Pendiente | • Definición de frames (quieto, carrera, salto, caída) y máscaras.<br>• Animación y movimiento básico sin fondo ni salas.<br>• Medición de tiempos en QL (evaluar si requiere C o ensamblador). |
| F3 | Framebuffer QL Modo 8 y Primera Habitación | Pendiente | • Framebuffer QL de 32 KB.<br>• Carga y renderizado estático de salas a partir de las tablas nuevas (`sala_tipos.h`, `salas_ejemplo.c`). |
| F4 | Enemigos, Ascensores y Objetos | Pendiente | • Movimiento de robots, peligros y colisiones mortales.<br>• Ascensores y búsqueda en mobiliario. |
| F5 | Reglas de Juego y Progresión | Pendiente | • Reloj global, vidas, reaparición y lógica de victoria/derrota. |
| F6 | Contenido, Memoria y Validación Final | Pendiente | • Carga de todas las habitaciones.<br>• Prueba de memoria y velocidad en Sinclair QL real de 128 KB y emuladores. |

