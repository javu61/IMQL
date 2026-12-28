# Juego: torres de ascensor, salas y módulos

## Propósito

Este documento fija el modelo de juego y la forma de llamar a sus componentes. La idea es tener piezas independientes que se incorporen cuando haga falta, sin un bucle único que mezcle torres, salas, dibujo y reglas.

Antes de entrar en el bucle de juego de una sala debe ejecutarse un paso previo que cargue y pinte esa sala. El bucle posterior solo se ocupa de la actualización y del refresco de lo dinámico.

## Terminología

| Concepto | Definición |
| --- | --- |
| **Torre de ascensor (A–H)** | Cada una de las ocho columnas de ascensor señaladas A–H en el plano, con salas a ambos lados; no es una sala de juego. |
| **<scensor** | Cabina cerrada situada fuera de las salas. Se desplaza verticalmente por una torre de ascensor y se detiene en los enlaces disponibles a la izquierda o a la derecha. |
| **Elevador** | Plataforma móvil dentro de una sala. Permite moverse entre los pisos de esa sala. No es la cabina de la torre. |
| **Sal>** | Espacio jugable con cuatro pisos, mobiliario, enemigos y sus propias entradas y conexiones. |

En adelante, **torre de ascensor** designa las columnas A–H; **<scensor** designa la cabina y **<levador** la plataforma interna de una sala.

## Estructura fija del mapa

- Hay **8 torres de ascensor**, identificadas como **A, B, C, D, E, F, G y H**. Las letras señalan las columnas de ascensor, no las franjas verdes de salas.
- Cada torre de ascensor tiene un **<scensor central** y salas a ambos lados.
- El mapa fija **32 salas**, con códigos hexadecimales `00`–`1F`.
- La distribución actual es fija. En una fase posterior se estudiará una distribución aleatoria con más salas disponibles que las **32** que se colocarán en cada partida; eso no forma parte de la estructura actual.


| Sala |   A    | Sala |   B    | Sala |   C    | Sala |   D    | Sala |   E    | Sala |   F    | Sala |   G    | Sala |   H    | Sala |
| :--: | :----: | :--: | :----: | :--: | :----: | :--: | :----: | :--: | :----: | :--: | :----: | :--: | :----: | :--: | :----: | :--: |
| `05` | **<_** | `1D` | **<>** | `19` |        | `0C` |        |      |        | `17` |        |      | **_>** | `10` | **<_** |      |
| `05` | **_>** | `1D` |        | `19` | **<_** | `0C` | **<_** |      | **_>** | `17` | **<_** |      |        | `10` |        |      |
|      |        |      |        | `16` |        |      | **_>** | `13` | **<>** | `1A` |        | `09` | **_>** | `0B` |        |      |
|      |        |      | **_>** | `16` | **<_** |      |        | `13` |        | `1A` | **<>** | `09` |        | `0B` |        |      |
| `07` | **<>** | `03` | **_>** | `02` |        | `14` |        |      |        |      | **_>** | `1B` |        |      |        |      |
| `07` |        | `03` |        | `02` | **_>** | `14` | **<_** |      |        |      |        | `1B` | **<_** |      |        |      |
| `0D` |        | `15` |        | `0E` |        |      |        |      |        | `08` |        |      | **_>** | `12` | **<_** |      |
| `0D` | **<>** | `15` | **<_** | `0E` | **<_** |      |        |      | **_>** | `08` |        |      |        | `12` |        |      |
|      |        |      |        | `00` | **_>** | `11` | **<_** |      |        | `06` | **<_** | `1E` | **<_** | `04` | **<>** | `01` |
|      |        |      | **_>** | `00` |        | `11` |        |      |        | `06` | **_>** | `1E` |        | `04` |        | `01` |
|      |        | `1F` | **<_** |      |        | `0A` |        | `1C` | **<_** | `18` |        |      |        | `0F` |        |      |
|      | **_>** | `1F` |        |      | **_>** | `0A` | **_>** | `1C` | **_>** | `18` | **<_** |      |        | `0F` | **<_** |      |


El total único del plano es **32 salas**; no se obtiene sumando las filas de la tabla. Cada sala tendrá su propio mapa.
Cada sala tiene siempre **4 pisos** y **1 o 2 entradas**. Las entradas están siempre en el piso superior o inferior y a la izquierda o a la derecha. Cada sala se conecta con **una o dos torres de ascensor contiguas** mediante sus enlaces.

En el mapa cada sala aparece dos veces según la entrada esté en el piso superior o el inferior. 
En el mapa las salidas de los acensores están marcadas como **<** si existe salidas hacia la izqwuierda o **>** si es a la derecha, **_** sin salida


Cada sala será un registro con su código, torre de ascensor, pisos, entradas y enlaces a los ascensores de torre. Esos enlaces se transcribirán del plano como datos independientes; no se deduirán del bucle ni de la proximidad visual.

El jugador comienza de forma aleatoria en la zona superior del ascensor de una de las torres de ascensor.

Los acensores se mueven arriba y abajo por el teclado, con hasta 12 posibles paradas, pero solo se para si hay un enlace a izquierda o derecha, mientras se mueve no puede cambiar de dirección. En la parada superior y en la mas baja posible de un ascensor hay un bloqueo por encima o por debajo para indicar que no puede moverse en esa dirección (como en la torre G no llega al piso inferior nunca)

En la zona inferior del ascensor aparece el plano de torres de ascensor y salas, pero solo de lo que se ha visitado alguna vez, sin indicación de cual es la sala 0.

### Sala especial `00`

La sala `00`, que aparece en la franja entre las torres de ascensor **B** y **C** en el plano actual, es la sala especial usada para resolver el objetivo del juego.

Es la principal candidata a aparecer de forma aleatoria en una fase posterior. También se estudiará la posibilidad de incluir más de una, pero esa decisión queda pendiente.

## Escenas

El estado activo determina qué componente recibe la entrada y el dibujo:

- **Torre de ascensor:** cabina, movimiento vertical, enlaces laterales y mapa de torres/salas visitadas.
- **Sala:** jugador, pisos, elevadores internos, enemigos, mobiliario y reglas de la habitación.
- **Transición:** entrada, salida, cambio de escena y scroll visual, cuando sea necesario.

El gestor de estado guarda la escena actual, la torre de ascensor y la sala activas, el mapa de visita y los datos generales del jugador. Los componentes no tienen un bucle propio: el gestor los llama cuando les corresponde.

## Componentes

Cada componente tendrá un ciclo de uso independiente: inicialización, carga de datos, actualización, pintado base cuando corresponda, pintado de fotograma y descarga. Los nombres concretos de las funciones se definirán al implementar cada módulo.

- **Estado y escenas:** selecciona la escena activa y orquesta las transiciones.
- **Entrada:** estado de teclas y pulsaciones nuevas, sin depender de la escena.
- **Reloj:** ticks comunes; la base actual usa 50 Hz y 2 ticks por ciclo, equivalente a 25 FPS.
- **Torre de ascensor y ascensor:** carga la cabina, sus enlaces y el movimiento vertical.
- **Mapa:** representación de torres de ascensor y salas visitadas.
- **<arga de sala:** copia los datos estáticos y el estado guardado de una habitación.
- **Pintado base:** paredes, pisos, puertas, mobiliario fijo, elevadores estáticos y HUD de la sala.
- **Pintado dinámico:** jugador, robots y elementos móviles, restaurando el fondo cuando corresponda.
- **Jugador, robots y elevadores:** componentes de actualización y colisión que se llaman desde la escena de sala.

## Flujo al entrar en una torre de ascensor

1. Cargar la torre de ascensor, su ascensor, sus enlaces y el mapa de visita.
2. Pintar la base: parte superior con la cabina y parte inferior con el mapa.
3. Presentar esa base antes de iniciar la actualización.
4. En el bucle de torre, leer los controles de subir/bajar, mover el ascensor y actualizar los enlaces disponibles.
5. El ascensor se detiene cuando hay un enlace con una sala a la izquierda, a la derecha o a ambos lados.
6. Si hay una salida lateral abierta, permitir que el jugador entre en la sala correspondiente.

Durante el movimiento, la cabina permanece fija en pantalla; la animación hace scroll de los laterales de la torre de ascensor. La parte inferior conserva el mapa de torres y salas visitadas.

Los elementos laterales de la interfaz están inactivos mientras el jugador está en la cabina. Se utilizarán en la sala especial, cuyas reglas concretas quedan pendientes de definición.

## Flujo al entrar en una sala

Este es el orden obligatorio:

1. Seleccionar la sala y cargar sus datos estáticos y su estado guardado.
2. **Paso anterior al bucle:** pintar completamente la base de la sala.
3. Presentar la base ya dibujada.
4. Entrar en el bucle de juego de la sala.
5. En cada ciclo: leer entrada, actualizar jugador, elevadores internos y enemigos, resolver colisiones y refrescar solo lo dinámico.
6. Al salir, guardar el estado de la sala y volver a la torre de ascensor o ejecutar la transición correspondiente.

El pintado base es un paso previo independiente; no forma parte del bucle de actualización. Así el primer fotograma de juego ya tiene una sala completa y no una pantalla parcialmente inicializada.

## Orden propuesto de implementación

1. Gestor de estado y escenas, con la separación entre pintado base y bucle.
2. Torre de ascensor, ascensor central y mapa de visita.
3. Carga y pintado base de salas.
4. Jugador, elevadores internos y enemigos dentro de la escena de sala.
5. Transiciones, scroll lateral, sala especial y generación aleatoria reproducible.

## Tiempo del juego

Se juega a "tiempo real", dispones de 6 horas reales para acabar el juego, pero cada vez que mueres se restan 10 minutos al juego, y cuando usas un ordenador de una sala para detener robots o reiniciar elevadores se restan 2 minutos.


## Pendientes de cerrar

- Transcribir del plano la tabla completa de enlaces entre cada sala y sus ascensores de torre.
- Definir el comportamiento exacto de la sala especial `00` y su posible uso aleatorio o múltiple.
- Fijar las posiciones de entrada y las reglas exactas de las transiciones.
