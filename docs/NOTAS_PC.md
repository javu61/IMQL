# IMQL: notas técnicas del PC de desarrollo

**Entorno elegido:** Windows con **MSYS2 UCRT64**, **GCC** y **SDL2**. No se requiere instalar Linux ni WSL para el proyecto. **Requisito de distribución:** la versión Release deberá ser un único archivo `imql.exe`, sin DLL adicionales ni instalación de MSYS2 en el equipo de destino (aparte de componentes propios de Windows).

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
- Guardar esa representación con `--dump-raw <archivo>` para compararla byte a byte con QL; `--dump` sigue generando el PGM.
- Convertir esa representación a la textura o superficie SDL2 solo para presentarla.
- Evitar filtros que oculten errores de píxeles y máscaras durante las pruebas.

El PC puede reservar un framebuffer propio de 32 KB; **eso no autoriza a reservar otro igual en el QL**. Las rutinas de dibujo comunes deben probarse con el mismo formato de bits que utilizará el QL.

## 4. Teclado, sonido y reloj

- Mapear eventos SDL2 a un estado lógico de teclas, compatible con `plat_keys()`.
- Separar pulsaciones nuevas de teclas mantenidas cuando el juego lo requiera.
- Implementar un pitido simple detrás de `plat_beep()`; no incluir audio digitalizado.
- Marcar el inicio con `plat_cycle_begin()` y usar `SDL_GetPerformanceCounter()` y `SDL_GetPerformanceFrequency()` para esperar solo el resto de `GAME_CYCLE_MS`; el tick lógico no consulta el reloj.
- Tomar **50 Hz / 20 ms** como referencia inicial del ciclo, no como garantía de rendimiento en el QL.

La plataforma PC **no debe introducir reglas de juego propias**; solo adapta hardware y servicios.

## 5. Compilación y ejecución

El Makefile ofrece `make debug`, `make release`, `make check-release`, `make run`, `make test` y `make clean`, con el código común en C89 y la capa SDL2 separada. **Validado solo en Linux (debug y test); pendiente de validar en MSYS2 UCRT64 real**, sobre todo el enlace estático de `make release`.

Para enlazar SDL2, preferir los parámetros obtenidos del entorno instalado, por ejemplo:

```sh
pkg-config --cflags --libs sdl2
```

No se da por validado todavía el Makefile antiguo en esta nueva configuración.

## 6. Pruebas y depuración

- Compilar con símbolos `-g` y depurar con **GDB** desde UCRT64 o VS Code configurado para ese entorno.
- Mantener un modo de prueba sin interacción y con **semilla fija** cuando exista aleatoriedad.
- Conservar, si resulta útil, la prueba heredada que genera un archivo **PGM** para comparar imágenes.
- Para la fase 1: `build/debug/imql --demo --dump build/debug/patterns.pgm --dump-raw build/debug/pc.raw`; el checksum se muestra por la salida de error.
- Añadir pruebas de patrones de píxeles, sprites con máscara, borrado, colisiones y transiciones.
- Medir tiempos de ejecución, pero no extrapolar directamente el rendimiento del PC al 68008.

## 7. Límites de la simulación en PC

La versión SDL2 reproduce la **lógica y la representación gráfica**, no el rendimiento ni todos los detalles del QDOS, el IPC o la memoria del QL. Por ello:

- El éxito en PC no demuestra que el ejecutable quepa en 128 KB.
- Un refresco fluido en PC no demuestra que el QL alcance 50 Hz.
- La lectura de teclado SDL2 no demuestra que la lectura QL permita las mismas combinaciones.
- La generación de pitidos SDL2 no garantiza la misma temporización en el QL.

## 8. Alternativas evaluadas

| Entorno | Ventajas | Inconvenientes | Decisión |
|---|---|---|---|
| **MSYS2 UCRT64 + GCC** | Paquetes actualizables, SDL2 y GDB fáciles de instalar, Makefile | Hay que configurar el enlace estático para el EXE autónomo | **Elegido** |
| **w64devkit** | GCC, GDB y Make portátiles, sin instalación tradicional; runtimes propios estáticos | SDL2 debe añadirse y configurarse manualmente | Alternativa si se desea portar también el entorno de desarrollo |
| **Visual Studio / MSVC** | IDE y depurador integrados; puede enlazar SDL2 estática | Herramientas más voluminosas y distinto compilador del GCC usado para validar C89 | No elegido para la compilación PC de IMQL |

No es necesario incorporar CMake ni Ninja inicialmente. Mantendremos el **Makefile** mientras resulte suficiente. La existencia de `xtc68` para QL es independiente de esta elección.

## 9. Compilaciones Debug y Release

Se propone adaptar el Makefile para admitir dos objetivos diferenciados (implementados en el Makefile como `make debug` y `make release`; el release estático está **pendiente de validar** en UCRT64 con `make check-release`):

- **`make debug`**: símbolos `-g`, advertencias estrictas, SDL2 dinámica si simplifica el ciclo de depuración, ejecución desde el entorno MSYS2.
- **`make release`**: optimización y **enlace estático de SDL2 y de las bibliotecas auxiliares que sean necesarias**, produciendo `imql.exe` sin DLL de terceros.

El código compartido se compilará con `-std=c89 -pedantic -Wall -Wextra -Werror=implicit-function-declaration` en ambos perfiles. No es obligatorio que el código específico de `platform_pc/` siga las mismas restricciones si utiliza APIs SDL2 que requieran otras extensiones, pero estas no deben propagarse al motor común.

**Importante:** `-static` o `-static-libgcc` por sí solos **no garantizan** que SDL2 quede integrada. Hay que enlazar la biblioteca SDL2 **realmente estática**, no su biblioteca de importación de `SDL2.dll`. SDL2 proporciona la posibilidad de usar el objetivo `SDL2::SDL2-static` en CMake; con Makefile habrá que comprobar la biblioteca instalada y las dependencias de enlace.

En el entorno UCRT64, la primera comprobación práctica será:

```sh
pkg-config --static --libs sdl2
```

Esta orden informa de opciones y dependencias, pero **no demuestra** por sí sola que se haya elegido la biblioteca estática correcta. Verificar el enlazado real y ajustar el Makefile cuando revisemos los archivos existentes. No fijar todavía una línea de enlace supuestamente universal sin comprobar la instalación.

## 10. Distribución: un único EXE

La entrega final para PC será **`imql.exe`**, ejecutable mediante doble clic en un Windows compatible, sin requerir MSYS2, SDL2 instalada, PATH especial ni redistribuibles de terceros. Las bibliotecas del propio sistema operativo Windows seguirán siendo dependencias normales.

Diferencia esencial:

- **Enlace dinámico de SDL2:** `imql.exe` necesita `SDL2.dll`.
- **Enlace estático de SDL2:** el código de SDL2 se incorpora a `imql.exe`; hay que comprobar además las demás bibliotecas y runtimes.

Comprobar las dependencias desde UCRT64:

```sh
objdump -p build/pc/imql.exe | grep 'DLL Name'
```

La ruta se ajustará al Makefile definitivo. Si aparecen `SDL2.dll`, `libgcc_s_seh-1.dll`, `libwinpthread-1.dll` u otras DLL ajenas a Windows, el objetivo de distribución **no está cumplido**. La lista de DLL de Windows, como `KERNEL32.dll` o `USER32.dll`, es normal.

**Prueba de aceptación obligatoria:** copiar únicamente `imql.exe` a un equipo Windows limpio, o una máquina virtual sin MSYS2 ni SDL2 instalados, y comprobar apertura, vídeo, teclado, pitido y cierre. Inspeccionar las dependencias es necesario, pero no sustituye esta prueba.

## 11. Decisiones y pendientes

**Decidido:** Windows nativo; MSYS2 UCRT64; GCC; SDL2; código común C89; resolución lógica 512 × 256; pruebas reproducibles; Makefile sin añadir CMake/Ninja por ahora; Release como **un único EXE independiente**.

**Descartado:** WSL2/Ubuntu y GCC m68k-linux-gnu como requisitos del proyecto.

**Pendiente:** adaptar y validar Makefile; crear objetivos Debug y Release; verificar disponibilidad y enlace de SDL2 estática en UCRT64; comprobar dependencias del EXE y probarlo en Windows limpio; determinar escala y aspecto de ventana; completar mapeo de teclas y sonido; fijar pruebas de regresión compartidas entre PC y QL.

# INSTALACION (Ejecutado 23/12/2026)

## 1. Instalar MSYS2

Descárgalo desde su página oficial. Durante la instalación:

Mantén el directorio predeterminado C:\msys64.
Completa la instalación.
Abre MSYS2 UCRT64 desde el menú Inicio.

Es importante utilizar UCRT64, no MSYS2 MSYS ni MINGW64. Este entorno genera ejecutables nativos de Windows

## 2. Actualizar MSYS2

En la terminal UCRT64 ejecuta varias veces hasta que diga nada que actualziar: pacman -Syu

## 3. Instalar GCC, SDL2 y las herramientas

En la terminal de MSYS2 ejecuta:

pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb mingw-w64-ucrt-x86_64-SDL2 make pkgconf
 
Esto instalará:
GCC para Windows de 64 bits.
GDB.
SDL2 y sus archivos de desarrollo.
GNU Make.
pkg-config para localizar bibliotecas.

## 4. Comprobar la instalación

Ejecutar:

gcc --version
make --version
pkg-config --modversion sdl2

Los tres comandos deben devolver información sin errores. Comprueba también que estás en el entorno correcto:

echo $MSYSTEM
 
Debe mostrar: UCRT64

## 5. Configurar VS Code

Instala la extensión oficial C/C++ de Microsoft.

Después podremos configurar:
    tasks.json para compilar con GCC.
    launch.json para depurar con GDB.
    c_cpp_properties.json para localizar las cabeceras.

Microsoft documenta esta integración de VS Code con GCC y GDB mediante MSYS2. No hace falta modificar todavía el PATH global de Windows. Trabajaremos desde UCRT64 para evitar conflictos con otros compiladores.

## 6. El EXE independiente vendrá luego

Primero conseguiremos que IMQL compile y funcione con SDL2. Después configuraremos la compilación Release con enlace estático, para que el resultado sea un único imql.exe, sin necesidad de distribuir SDL2.dll.