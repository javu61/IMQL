# IMQL: diseño del juego

**Estado:** especificación funcional inicial. Las reglas no verificadas en la versión de referencia se marcan como pendientes.

## 1. Alcance

Portar **Impossible Mission** tomando como referencia su versión para ZX Spectrum y la habitación gráfica facilitada para las pruebas. Se busca conservar su identidad jugable: exploración, plataformas, robots, búsqueda de objetos y resolución del puzle. Se prescinde de voces y sonidos digitalizados, sustituyéndolos cuando proceda por texto o pitidos sencillos.

No se plantea inventar un juego distinto ni rediseñar arbitrariamente las habitaciones: las adaptaciones deberán responder a la pantalla, memoria y rendimiento del QL.

## 2. Mecánicas que se estudiarán

- Desplazamiento del personaje, carrera, salto, caídas y colisiones.
- Plataformas, pasillos y elevadores.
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
- Destino QL: **modo 8, 256 × 256 píxeles físicos y 8 colores**, con **32.768 bytes** de pantalla.
- La API común conserva coordenadas lógicas de **512 × 256**; la X física se obtiene dividiendo la X lógica entre 2 para no rediseñar las salas y la física.

Antes de convertir todos los recursos se probará una habitación y el personaje animado. Se compararán escalado horizontal, ajuste de proporciones, área de juego e interfaz. La disposición definitiva queda **pendiente**.

El motor utilizará recursos compactos y un formato de dibujo coherente con el framebuffer del QL. Se evitará duplicar fondos completos en RAM.

**Referencia gráfica:** `graficos/ImpossibleMission.png` contiene el mapa completo del Spectrum. Para las pruebas de la fase 6 se utiliza `graficos/sala_pruebas.png`, simplificada a paredes, suelos y elevadores. El fondo es cian; los suelos son placas horizontales amarillas y negras, y los elevadores usan el mismo esquema con rayas diagonales.

## 4. Modelo del juego

Se propone separar:

1. **Estado global:** partida, tiempo, progreso, mapa y puzle.
2. **Habitación activa:** plataformas, mobiliario, elevadores y robots presentes.
3. **Jugador:** posición, movimiento, animación y estado.
4. **Reglas:** colisiones, interacción, eventos y transiciones.
5. **Recursos:** sprites, máscaras, datos de salas y elementos de interfaz.

Los datos de las salas deben estar separados de su representación en pantalla para facilitar pruebas y adaptación de escala. No se decidirá todavía si los recursos se precargan o se leen bajo demanda; dependerá del presupuesto de memoria y del soporte disponible en el QL físico.

## 5. Control y sonido

Acciones lógicas previstas: izquierda, derecha, arriba, abajo, acción/salto, pausa y salida. El mapeo físico de teclas será específico de cada plataforma. Se deben probar combinaciones simultáneas y distinguir teclas mantenidas de pulsaciones nuevas cuando la mecánica lo requiera.

**Decidido para la fase 5:** los cursores solo cambian la velocidad horizontal en el suelo. Durante el salto o la caída se conserva la inercia del despegue y las pulsaciones de izquierda/derecha se ignoran.

El sonido inicial consistirá en **pitidos simples**. No se utilizará audio digitalizado ni se exigirá hardware sonoro adicional.

## 6. Elevadores

Los elevadores son elementos móviles de la habitación de referencia `graficos/sala_pruebas.png`. Su comportamiento forma parte del diseño permanente, no solo de la implementación de la fase 6.

### Regla de movimiento

- Solo se acciona cuando el jugador está apoyado sobre el elevador.
- El desplazamiento es continuo y a velocidad constante. A 50 Hz, un piso habitual de 32 píxeles lógicos tarda aproximadamente 1,5 s; los huecos más altos tardan proporcionalmente más.
- `ARRIBA` o `ABAJO` produce un trayecto hasta el siguiente piso contiguo accesible por pulsación nueva.
- Si el elevador cabe en el hueco pero no hay una plataforma contigua, se continúa buscando; por eso puede recorrer varios niveles.
- Si un suelo o techo intersecta el hueco o el recorrido completo antes de encontrar esa plataforma, el movimiento se bloquea: no se traspasan suelos ni techos.
- Mantener la tecla no repite el trayecto. Hay que soltarla y pulsar de nuevo para continuar.
- Si se pulsan ambas direcciones a la vez o el jugador está en el aire, el elevador no se mueve.
- El jugador viaja con el elevador solo mientras está apoyado sobre él.

### Paradas de la habitación de referencia

Las coordenadas son lógicas; cada fila indica la X del elevador y los valores Y de sus paradas.

| Elevador | X | Paradas Y | Número |
|---|---:|---|---:|
| Derecho | `440` | `64, 124, 188, 244` | 4 |
| Superior izquierdo | `64` | `64, 124, 188` | 3 |
| Extremo izquierdo | `24` | `188, 244` | 2 |
| Central | `296` | `156, 220` | 2 |

## 7. Aleatoriedad y reproducibilidad

Si se confirman reglas aleatorias, el generador de partidas deberá poder utilizar una **semilla fija durante las pruebas** para reproducir distribución de habitaciones, objetos y robots en PC y QL. En el juego final podrá elegirse una semilla variable. El algoritmo deberá ser portable y de coste moderado para el 68008.

## 8. Fases de desarrollo

| Fase | Resultado verificable | Estado |
|---|---|
| 00 | Probar el entorno. | Hola Mundo validado en ambos sistemas |
| 01 | Compilación mínima común con GCC y xtc68 | Parcial: Hola Mundo validado; IMQL con xtc68 pendiente |
| 02 | Formato de pantalla y primitivas gráficas equivalentes | Validado |
| 03 | Sprites monocromos con máscaras y borrado correcto | Cerrada |
| 04 | Una habitación de prueba | Cerrada |
| 05 | Jugador, movimiento, salto y colisiones | Cerrada |
| 06 | Elevadores y conexiones | En curso |
| 07 | Robots y muerte | - |
| 08 | Mobiliario, búsqueda y objetos | - |
| 09 | Mapa, generación y puzle | - |
| 10 | Integración y reglas completas | - |
| 11 | Optimización y validación final en QL físico | - |

Cada fase debe funcionar en PC y compilar para QL antes de considerarse cerrada. Las pruebas de memoria y rendimiento en hardware real se introducirán cuanto antes.

## 9. Proceso de cada fase

1. Creación de un documento docs/FaseX.md con lo que se va a hacer en la fase
2. Desarrollo y validación hasta que no haya errores
3. Una vez cerrado el código, se cierra la fase copiando los fuentes a un directorio faseX antes de continuar con la siguiente fase, por si hay que volver atrás en un momento dado.

## 10. Decisiones y cuestiones abiertas

**Decidido:** port de la versión del Spectrum con presentación en color mediante QL modo 8; motor común en C; sin voces digitalizadas; QL original de 128 KB como destino obligatorio.

**Pendiente:** reglas exactas del original, representación visual, número y disposición de habitaciones, comportamiento de robots, formato final de recursos, sistema de carga y frecuencia efectiva de juego.

**Descartado como requisito:** catálogo de salas nuevo e independiente del juego de referencia; ampliación de RAM obligatoria.

