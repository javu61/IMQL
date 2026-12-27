Log del Proyecto: IMQL
📌 Decisiones Clave y Enfoque Actual

    Descarte de old/: Las fases y pruebas en old/ se archivan como prototipo descartado (se conservan en Git, pero no como base activa; solo se revalida el framebuffer si es útil).
    Referencia Visual: Objetivo basado en la versión de Sinclair Spectrum adaptada a QL Modo 8 (256 × 256 px, 8 colores).
    Bucle de Juego (50 Hz / 20 ms): Basado en deadlines absolutos para evitar la acumulación de retrasos acumulativos entre ciclos tardíos.
    Hito Prioritario Temprano: Probar el sprite real animado del jugador (quieto, carrera, salto, caída) sobre suelo liso antes de dibujar habitaciones, evaluando el rendimiento en C para decidir si requiere rutinas en ensamblador.

🚀 Plan de Fases

    Fase 0: Limpieza y Esqueleto Mínimo (Pendiente)
        Limpiar dependencias de old/ en Makefile y scripts.
        Dejar base mínima en game/ compilable para PC y QL.
    Fase 1: Bucle de Tiempo y Entrada (Pendiente)
        Scheduler de 20 ms por ciclo con control de retardos.
        Control de teclado (lectura de estado, pausa y salida).
    Fase 2: Sprite Real del Jugador y Física Básica (Prioridad Alta)
        Definición de frames (quieto, carrera, salto, caída) y máscaras.
        Animación y movimiento básico sin fondo ni salas.
        Medición de tiempos en QL (evaluar si requiere C o ensamblador).
    Fase 3: Framebuffer QL Modo 8 y Primera Habitación (Pendiente)
        Framebuffer QL de 32 KB.
        Carga y renderizado estático de salas a partir de las tablas nuevas (sala_tipos.h, salas_ejemplo.c).
    Fase 4: Enemigos, Ascensores y Objetos (Pendiente)
        Movimiento de robots, peligros y colisiones mortales.
        Ascensores y búsqueda en mobiliario.
    Fase 5: Reglas de Juego y Progresión (Pendiente)
        Reloj global, vidas, reaparición y lógica de victoria/derrota.
    Fase 6: Contenido, Memoria y Validación Final (Pendiente)
        Carga de todas las habitaciones.
        Prueba de memoria y velocidad en Sinclair QL real de 128 KB y emuladores.
