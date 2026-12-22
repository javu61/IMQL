# IMQL: notas técnicas del PC de desarrollo

**Entorno elegido:** Windows con **MSYS2 UCRT64**, **GCC** y **SDL2**. No se requiere instalar Linux ni WSL para el proyecto.

## 1. Instalación

1. Instalar **MSYS2** desde su sitio oficial: https://www.msys2.org/.
2. Abrir la consola **MSYS2 UCRT64** (no la consola MSYS ni MINGW64).
3. Actualizar los paquetes según las indicaciones del instalador. Comando habitual:

```sh
pacman -Syu
```

Si la actualización solicita cerrar la terminal, volver a abrir UCRT64 y repetirla hasta completarla.

4. Instalar compilador, depurador, herramientas y SDL2:

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb mingw-w64-ucrt-x86_64-SDL2 make pkgconf
```

5. Verificar:

```sh
gcc --version
pkg-config --modversion sdl2
```

Las versiones exactas de paquetes y comandos de enlace deberán verificarse en el entorno instalado; no se fijan versiones sin necesidad.

## 2. Compilación C89

Para el **código común**, emplear al menos:

```sh
gcc -std=c89 -pedantic -Wall -Wextra -Werror=implicit-function-declaration -g
```

`-std=c89 -pedantic` detecta muchas incompatibilidades, pero **no garantiza** que C68 acepte todo el código. La prueba definitiva de portabilidad es compilar periódicamente con `qcc`.

La implementación específica de SDL2 puede usar extensiones necesarias del compilador, siempre que no contaminen los módulos `game/`. Evitar dependencias de Windows en el motor común.

## 3. SDL2 y pantalla

La plataforma PC debe:

- Crear una superficie lógica de **512 × 256** píxeles.
- Mostrarla con escalado entero configurable (por ejemplo, 2× o 3×), sin modificar coordenadas lógicas.
- Mantener una representación de **32.768 bytes** compatible con el formato de vídeo del QL.
- Convertir esa representación a la textura o superficie SDL2 solo para presentarla.
- Evitar filtros que oculten errores de píxeles y máscaras durante las pruebas.

El PC puede reservar un framebuffer propio de 32 KB; **eso no autoriza a reservar otro igual en el QL**. Las rutinas de dibujo comunes deben probarse con el mismo formato de bits que utilizará el QL.

## 4. Teclado, sonido y reloj

- Mapear eventos SDL2 a un estado lógico de teclas, compatible con `plat_keys()`.
- Separar pulsaciones nuevas de teclas mantenidas cuando el juego lo requiera.
- Implementar un pitido simple detrás de `plat_beep()`; no incluir audio digitalizado.
- Usar un reloj de alta resolución para medir el paso lógico y el tiempo de presentación.
- Tomar **50 Hz** como referencia inicial, no como garantía de rendimiento en el QL.

La plataforma PC **no debe introducir reglas de juego propias**; solo adapta hardware y servicios.

## 5. Compilación y ejecución

El Makefile heredado ya contempla `make pc`, `make run-pc` y `make test`. Se revisará para funcionar de forma nativa en UCRT64, manteniendo el código común con C89 y la capa SDL2 separada.

Para enlazar SDL2, preferir los parámetros obtenidos del entorno instalado, por ejemplo:

```sh
pkg-config --cflags --libs sdl2
```

No se da por validado todavía el Makefile antiguo en esta nueva configuración.

## 6. Pruebas y depuración

- Compilar con símbolos `-g` y depurar con **GDB** desde UCRT64 o VS Code configurado para ese entorno.
- Mantener un modo de prueba sin interacción y con **semilla fija** cuando exista aleatoriedad.
- Conservar, si resulta útil, la prueba heredada que genera un archivo **PGM** para comparar imágenes.
- Añadir pruebas de patrones de píxeles, sprites con máscara, borrado, colisiones y transiciones.
- Medir tiempos de ejecución, pero no extrapolar directamente el rendimiento del PC al 68008.

## 7. Límites de la simulación en PC

La versión SDL2 reproduce la **lógica y la representación gráfica**, no el rendimiento ni todos los detalles del QDOS, el IPC o la memoria del QL. Por ello:

- El éxito en PC no demuestra que el ejecutable quepa en 128 KB.
- Un refresco fluido en PC no demuestra que el QL alcance 50 Hz.
- La lectura de teclado SDL2 no demuestra que la lectura QL permita las mismas combinaciones.
- La generación de pitidos SDL2 no garantiza la misma temporización en el QL.

## 8. Decisiones y pendientes

**Decidido:** Windows nativo; MSYS2 UCRT64; GCC; SDL2; código común C89; resolución lógica 512 × 256; pruebas reproducibles.

**Descartado:** WSL2/Ubuntu y GCC m68k-linux-gnu como requisitos del proyecto.

**Pendiente:** adaptar y validar Makefile; determinar la escala y el aspecto definitivo de la ventana; completar el mapeo de teclas y sonido; fijar pruebas de regresión compartidas entre PC y QL.
