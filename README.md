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

- `game/`: código C común.
- `platform_pc/`: implementación SDL2.
- `platform_ql/`: implementación QL.
- `xtc68/`: scripts de compilación para QL (`compilar.bat`, `Convert-QDOS.ps1`).
- `hola/`: Hola Mundo de prueba de la cadena de compilación (PC y QL).
- `docs/DISENO.md`: reglas, mecánicas y adaptación del juego.
- `docs/NOTAS_QL.md`: restricciones, implementación y pruebas en QL.
- `docs/NOTAS_PC.md`: instalación, compilación y depuración en PC.

## Estado

**Fase actual: revisión y adaptación del prototipo existente.** La cadena independiente de prueba `xtc68 → ejecutable QDOS → conversión de cabecera` ya ha ejecutado un «Hola Mundo» en Q-emuLator 4 y QPC2. Esto **no equivale** a haber compilado y validado IMQL con xtc68.

Próximo hito: adaptar el prototipo gráfico a GCC/MSYS2 y xtc68, verificar el formato de pantalla y mostrar un sprite móvil en ambas plataformas, midiendo memoria y rendimiento en el QL físico cuando sea posible.

## Criterios de trabajo

- Las decisiones actuales prevalecen sobre los borradores antiguos.
- No se elimina código heredado hasta revisar sus dependencias y utilidad.
- Se documentan los resultados reales de las pruebas, diferenciándolos de hipótesis.
- La fidelidad jugable y la compatibilidad con 128 KB tienen prioridad sobre efectos accesorios.
