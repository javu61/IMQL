# IMQL: Impossible Mission para Sinclair QL

## Objetivo

IMQL es un proyecto para portar **Impossible Mission** al **Sinclair QL**, tomando como referencia el ZX Spectrum y la habitación gráfica de pruebas facilitada, y prescindiendo de voces y sonidos digitalizados.

**Objetivo:** el juego debe funcionar y ser jugable en un **Sinclair QL original con 128 KB de RAM, sin ampliaciones**. Los emuladores son herramientas de desarrollo y prueba, no el destino final.

## Enfoque

Un único motor de juego en **C compatible con C89/C68**, con dos implementaciones de plataforma:

- **PC Windows:** GCC de MSYS2 UCRT64 y SDL2 para desarrollar, probar y depurar.
- **Sinclair QL:** xtc68/C68, QDOS y acceso a los recursos nativos del QL.

El código común contendrá lógica, habitaciones, colisiones y dibujo. Las funciones de pantalla, teclado, sonido y temporización se aislarán en una interfaz de plataforma. El QL usa **modo 8, 256 × 256 píxeles físicos y 32 KB**; la API común conserva **512 × 256 coordenadas lógicas** y no se reservará de entrada un segundo framebuffer completo.

## Organización

- `game/`: código C común; `game/game.c` contiene la pantalla de patrones de la fase 1.
- `platform_pc/`: implementación SDL2.
- `platform_ql/`: implementación QL.
- `xtc68/`: scripts de compilación para QL (`compilar.bat`, `Convert-QDOS.ps1`).
- `hola/`: copia de trabajo del Hola Mundo para mantener los makes actuales.
- `fase 0/`: archivo revisado de la fase 0; `Fase 1/`: archivo cerrado de la fase 1.
- `graficos/sala_pruebas.png`: referencia de la habitación simplificada de la fase 6.
- `tools/compare_fb.ps1`: comparación de volcados raw PC/QL.
- `docs/DISENO.md`: reglas, mecánicas y adaptación del juego.
- `docs/NOTAS_QL.md`: restricciones, implementación y pruebas en QL.
- `docs/NOTAS_PC.md`: instalación, compilación y depuración en PC.

## Estado

**Fase 6 en curso.** La primera habitación de pruebas usa paredes, suelos y elevadores basados en la referencia gráfica, con presentación QL modo 8 y desplazamiento continuo por ticks hasta el siguiente piso contiguo por pulsación. El bucle ejecuta un tick por ciclo, marca el inicio y espera solo el tiempo restante para completar 20 ms. `Fase 1/` y `fase 0/` conservan las copias archivadas de las fases anteriores.

El trabajo actual se documenta en `docs/Fase06.md`; `hola/` mantiene la copia usada por los makes existentes.

## Criterios de trabajo

- Las decisiones actuales prevalecen sobre los borradores antiguos.
- No se elimina código heredado hasta revisar sus dependencias y utilidad.
- Se documentan los resultados reales de las pruebas, diferenciándolos de hipótesis.
- La fidelidad jugable y la compatibilidad con 128 KB tienen prioridad sobre efectos accesorios.
