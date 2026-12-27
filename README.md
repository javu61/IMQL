# IMQL: Impossible Mission para Sinclair QL

## Objetivo

IMQL es un proyecto para portar **Impossible Mission** al **Sinclair QL**, tomando como referencia el ZX Spectrum y la habitación gráfica de pruebas facilitada, y prescindiendo de voces y sonidos digitalizados.

**Objetivo:** el juego debe funcionar y ser jugable en un **Sinclair QL original con 128 KB de RAM, sin ampliaciones**. Los emuladores son herramientas de desarrollo y prueba, no el destino final. La fidelidad jugable y la compatibilidad con 128 KB tienen prioridad sobre efectos accesorios.

## Enfoque

Un único motor de juego en **C compatible con C89/C68**, con dos implementaciones de plataforma:

- **PC Windows:** GCC de MSYS2 UCRT64 y SDL2 para desarrollar, probar y depurar.
- **Sinclair QL:** xtc68/C68, QDOS y acceso a los recursos nativos del QL.

El código común contendrá lógica, habitaciones, colisiones y dibujo. Las funciones de pantalla, teclado, sonido y temporización se aislarán en una interfaz de plataforma. El QL usa **modo 8, 256 × 256 píxeles físicos y 32 KB**; la API común conserva **512 × 256 coordenadas lógicas** y no se reservará de entrada un segundo framebuffer completo.

## Estado

**estado.md** En este fichero se encuentra el estado actualziado del proyecto, con el plan de trabajo, lo ejecutado y los temas pendientes.
