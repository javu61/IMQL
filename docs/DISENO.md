# IMQL: diseño del juego

**Estado:** especificación funcional inicial. Las reglas no verificadas en la versión de referencia se marcan como pendientes.

## 1. Alcance

Portar **Impossible Mission** tomando como referencia su versión en blanco y negro para ZX Spectrum. Se busca conservar su identidad jugable: exploración, plataformas, robots, búsqueda de objetos y resolución del puzle. Se prescinde de voces y sonidos digitalizados, sustituyéndolos cuando proceda por texto o pitidos sencillos.

No se plantea inventar un juego distinto ni rediseñar arbitrariamente las habitaciones: las adaptaciones deberán responder a la pantalla, memoria y rendimiento del QL.

## 2. Mecánicas que se estudiarán

- Desplazamiento del personaje, carrera, salto, caídas y colisiones.
- Plataformas, pasillos y ascensores.
- Exploración de habitaciones y conexiones entre ellas.
- Robots, movimientos, patrones de vigilancia y consecuencias del contacto.
- Registro y búsqueda de mobiliario u objetos.
- Recogida y combinación de piezas de puzle, contraseña y resolución final.
- Tiempo límite, penalizaciones, muerte, victoria y derrota.
- Mapa de exploración que se completa durante la partida.

### Referencias del borrador anterior, pendientes de contrastar

El diseño previo proponía **32 salas**, distribución aleatoria por partida, piezas y contraseña aleatorias, comportamiento de robots elegido por partida, **seis horas** de tiempo límite y **diez minutos** de penalización por muerte. Estas cifras y reglas **no se adoptan todavía como hechos confirmados**: se verificarán contra la versión Spectrum que se use como referencia. El antiguo catálogo de **8–12 salas inventadas** queda descartado como objetivo del port, aunque podría servir para prototipos técnicos.

## 3. Pantalla y presentación

- Referencia Spectrum: **256 × 192**.
- Destino QL: **512 × 256**, modo de cuatro colores, con presentación monocroma.
- El escalado 2× en ambos ejes no cabe verticalmente: 192 × 2 = 384 > 256.

Antes de convertir todos los recursos se probará una habitación y el personaje animado. Se compararán escalado horizontal, ajuste de proporciones, área de juego e interfaz. La disposición definitiva queda **pendiente**.

El motor utilizará recursos compactos y un formato de dibujo coherente con el framebuffer del QL. Se evitará duplicar fondos completos en RAM.

## 4. Modelo del juego

Se propone separar:

1. **Estado global:** partida, tiempo, progreso, mapa y puzle.
2. **Habitación activa:** plataformas, mobiliario, ascensores y robots presentes.
3. **Jugador:** posición, movimiento, animación y estado.
4. **Reglas:** colisiones, interacción, eventos y transiciones.
5. **Recursos:** sprites, máscaras, datos de salas y elementos de interfaz.

Los datos de las salas deben estar separados de su representación en pantalla para facilitar pruebas y adaptación de escala. No se decidirá todavía si los recursos se precargan o se leen bajo demanda; dependerá del presupuesto de memoria y del soporte disponible en el QL físico.

## 5. Control y sonido

Acciones lógicas previstas: izquierda, derecha, arriba, abajo, acción/salto, pausa y salida. El mapeo físico de teclas será específico de cada plataforma. Se deben probar combinaciones simultáneas y distinguir teclas mantenidas de pulsaciones nuevas cuando la mecánica lo requiera.

El sonido inicial consistirá en **pitidos simples**. No se utilizará audio digitalizado ni se exigirá hardware sonoro adicional.

## 6. Aleatoriedad y reproducibilidad

Si se confirman reglas aleatorias, el generador de partidas deberá poder utilizar una **semilla fija durante las pruebas** para reproducir distribución de habitaciones, objetos y robots en PC y QL. En el juego final podrá elegirse una semilla variable. El algoritmo deberá ser portable y de coste moderado para el 68008.

## 7. Fases de desarrollo

| Fase | Resultado verificable | Estado |
|---|---|
| 0 | Compilación mínima común con GCC y xtc68 | OK 23/12/26 |
| 1 | Formato de pantalla y primitivas gráficas equivalentes | - |
| 2 | Sprites monocromos con máscaras y borrado correcto | - |
| 3 | Una habitación de prueba | - |
| 4 | Jugador, movimiento, salto y colisiones | - |
| 5 | Ascensores y conexiones | - |
| 6 | Robots y muerte | - |
| 7 | Mobiliario, búsqueda y objetos | - |
| 8 | Mapa, generación y puzle | - |
| 9 | Integración y reglas completas | - |
| 10 | Optimización y validación final en QL físico | - |

Cada fase debe funcionar en PC y compilar para QL antes de considerarse cerrada. Las pruebas de memoria y rendimiento en hardware real se introducirán cuanto antes.

## 8. Decisiones y cuestiones abiertas

**Decidido:** port de la versión monocroma del Spectrum; motor común en C; sin voces digitalizadas; QL original de 128 KB como destino obligatorio.

**Pendiente:** reglas exactas del original, representación visual, número y disposición de habitaciones, comportamiento de robots, formato final de recursos, sistema de carga y frecuencia efectiva de juego.

**Descartado como requisito:** catálogo de salas nuevo e independiente del juego de referencia; ampliación de RAM obligatoria.

## Plan de la fase 1 («Formato de pantalla y primitivas gráficas equivalentes»)

**Objetivo** Comprobar, con patrones conocidos, que cada píxel que dibuja fb.c sale igual en PC y en QL. Hasta ahora solo se ha comprobado que un cuadrado blanco se ve bien, y eso no distingue qué byte lleva cada plano de color.

1. Pantalla de prueba de patrones (game/test_patterns.c, común a PC y QL)
Una pantalla estática, dibujada solo con las primitivas actuales:

Los 4 colores en barras verticales. Es lo que resuelve la duda de qué byte es el verde y cuál el rojo.
Un píxel suelto en las esquinas y en el centro, para comprobar la orientación y que el píxel de la izquierda es el bit 7.
Líneas horizontales con inicio y fin en cada posición de 0 a 7 dentro de un byte, para comprobar las máscaras de los extremos.
Líneas verticales y rectángulos de 1 y 2 píxeles de ancho, para comprobar el cambio de byte.
Un marco en el borde exacto de la pantalla (0,0)-(511,255), para comprobar el stride de 128 bytes y que no hay desplazamientos.
Un patrón de damas de 1 píxel y otro de 2 píxeles.

2. Equivalencia píxel a píxel

PC: el programa guarda la imagen en PGM, como ya hace --dump, y añado una opción para guardar los 32 768 bytes crudos del framebuffer.
QL: tengo que volcar la pantalla del emulador. SBYTES de 0x20000 a un fichero desde el propio programa, usar la dirección que obtengas de MT.INF para el volcado, no la constante, así el test también valida el punto 3
Comparación: un script en PowerShell (tools o xtc68) compara el volcado crudo del QL con el del PC y marca el primer byte distinto. 

3. Cierre de lo pendiente que afecta a la fase 0

Obtener la dirección de pantalla del QL con MT.INF en lugar de fijar 0x20000, que sigue siendo una hipótesis. Lo mismo para el contador de 50 Hz, que hoy está fijado en $2802E.
Corregir el parpadeo que aún se nota al borrar. Hay dos caminos: sincronizar con el retrazado, o dibujar en el orden adecuado respecto al haz. Puedo plantearlo después de verificar el formato, porque cambia según cómo se organicen los planos.

4. Primitivas que faltan según el diseño
Líneas rectas arbitrarias solo si hacen falta; ahora solo hay horizontales, verticales, rectángulos y marcos. Propongo no añadir nada hasta que la fase 3 (la habitación de prueba) lo pida.

5. Qué entra en la fase 2 y qué no
Los sprites con máscara y el sprite móvil quedan para la fase 2, como indica la tabla. En la fase 1 solo dejo verificado el formato y las primitivas.

**Revisar con esto**
- En la pantalla de patrones, añade desplazamientos impares: un rectángulo que empiece en x=3 y cruce varios bytes, y lo mismo en y con una línea que toque la última fila (255). Los errores de stride y de máscara suelen aparecer solo en offsets que no son ni 0 ni alineados.

- Un checksum rápido en pantalla: mientras depuras, imprimir la suma simple de los 32.768 bytes (con aritmética de 32 bits portable) te dice en 5 segundos si dos volcados difieren, antes de ir al diff byte a byte. Es una línea de código en ambas plataformas.

- MT.INF y el contador: bien encaminado. MT.INF te da la base de las variables de sistema y de ahí salen tanto SCRBase como el contador de 50 Hz; la dirección absoluta $2802E solo es válida si la base es la estándar. Implementalo como "sysvar base + offset" detrás de plat_* y verifica el offset real en el debugger de Q-emuLator antes de darlo por bueno. Y bajo QPC2/PtrGen la base de pantalla puede no ser 0x20000, así que el punto 3 es más urgente de lo que parece: es lo que hará que el código funcione igual en los tres entornos.

- Parpadeo: cuando llegues a él, el camino barato primero es sincronizar el borrado con el contador de 50 Hz (esperar cambio de frame antes del borrado en franjas). Si no basta, el orden respecto al haz. No es necesario decidirlo ahora, pero evita diseñar primitivas que lo dificulten (por eso el borrado por regiones/bytes ya lo tienes bien orientado).

- Script de comparación: que el PowerShell compare tamaño primero, luego busque el primer byte distinto y reporte también cuántos bytes difieren y en qué líneas/región caen (offset/128 = línea). Saber que todos los errores están en la primera línea de cada plano ya te dice casi qué bug es.


**Orden**:

Pantalla de patrones y volcado crudo en PC.
Lo mismo en el QL, con el volcado a fichero.
Dirección de pantalla y contador con MT.INF.
Script de comparación en PowerShell.
Documentar el resultado en NOTAS_QL §2.