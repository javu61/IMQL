# IMQL: Impossible Mission para Sinclair QL

## Objetivo

IMQL es un proyecto para portar **Impossible Mission** al **Sinclair QL**, tomando como referencia la versión monocroma del ZX Spectrum y prescindiendo de voces y sonidos digitalizados.

**Objetivo:** el juego debe funcionar y ser jugable en un **Sinclair QL original con 128 KB de RAM, sin ampliaciones**. Los emuladores son herramientas de desarrollo y prueba, no el destino final.

## Enfoque

Un único motor de juego en **C compatible con C89/C68**, con dos implementaciones de plataforma:

- **PC Windows:** GCC de MSYS2 UCRT64 y SDL2 para desarrollar, probar y depurar.
- **Sinclair QL:** xtc68/C68, QDOS y acceso a los recursos nativos del QL.

El código común contendrá lógica, habitaciones, colisiones y dibujo. Las funciones de pantalla, teclado, sonido y temporización se aislarán en una interfaz de plataforma. El formato gráfico de referencia será el de la pantalla QL de **512 × 256, 32 KB**; en el QL no se reservará de entrada un segundo framebuffer completo.

## Organización

- `game/`: código C común; `game/game.c` contiene la pantalla de patrones de la fase 1.
- `platform_pc/`: implementación SDL2.
- `platform_ql/`: implementación QL.
- `xtc68/`: scripts de compilación para QL (`compilar.bat`, `Convert-QDOS.ps1`).
- `hola/`: copia de trabajo del Hola Mundo para mantener los makes actuales.
- `fase 0/`: archivo de la fase 0; `Fase 1/`: archivo de la fase 1 al cerrarla.
- `tools/compare_fb.ps1`: comparación de volcados raw PC/QL.
- `docs/DISENO.md`: reglas, mecánicas y adaptación del juego.
- `docs/NOTAS_QL.md`: restricciones, implementación y pruebas en QL.
- `docs/NOTAS_PC.md`: instalación, compilación y depuración en PC.

## Estado

**Fase actual: fase 1, formato de pantalla y primitivas gráficas equivalentes.** `game/game.c` contiene la pantalla de patrones y las plataformas pueden generar volcados raw de 32 768 bytes. La comparación visual y la validación del volcado QL todavía están pendientes; la fase no se da por cerrada.

La fase 0 queda archivada en `fase 0/`; `hola/` mantiene la copia usada por los makes existentes.

## Criterios de trabajo

- Las decisiones actuales prevalecen sobre los borradores antiguos.
- No se elimina código heredado hasta revisar sus dependencias y utilidad.
- Se documentan los resultados reales de las pruebas, diferenciándolos de hipótesis.
- La fidelidad jugable y la compatibilidad con 128 KB tienen prioridad sobre efectos accesorios.
