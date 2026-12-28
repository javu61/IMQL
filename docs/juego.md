# Juego: torres, ascensores, salas y módulos

## Propósito

Este documento fija el modelo de juego y la forma de llamar a sus componentes. La idea es tener piezas independientes que se incorporen cuando haga falta, sin un bucle único que mezcle torres, salas, dibujo y reglas.

Antes de entrar en el bucle de juego de una sala debe ejecutarse un paso previo que cargue y pinte esa sala. El bucle posterior solo se ocupa de la actualización y del refresco de lo dinámico.

## Terminología

| Concepto | Definición |
| --- | --- |
| **Torre** | Estructura que conecta salas. Tiene un ascensor central y salas a sus lados; no es una sala de juego. |
| **Ascensor** | Cabina cerrada situada fuera de las salas. Se desplaza verticalmente por una torre y se detiene en los enlaces disponibles a la izquierda o a la derecha. |
| **Elevador** | Plataforma móvil dentro de una sala. Permite moverse entre los pisos de esa sala. No es la cabina de la torre. |
| **Sala** | Espacio jugable con cuatro pisos, mobiliario, enemigos y sus propias entradas y conexiones. |

La distinción es importante en el código y en la interfaz: `ascensor` nombra siempre la cabina de la torre; `elevador` nombra siempre la plataforma interna de una sala.

## Mapa y reglas del mundo

- El juego se distribuye en **8 torres**.
- Cada torre tiene un **ascensor central**.
- A ambos lados de las torres hay salas individuales. La cantidad y disposición de **1 a 6** se tomará del mapa adjunto, no de una regla uniforme inventada.
- Cada sala tiene siempre **4 pisos**.
- Cada sala tiene **1 o 2 entradas**. Las entradas están siempre en el piso superior o inferior y a la izquierda o a la derecha.
- Cada sala se conecta con **una o dos torres contiguas**.
- El jugador comienza de forma aleatoria en la zona superior del ascensor de una de las torres.

El adjunto muestra identificadores de sala `00`–`1F`. Esos identificadores pueden servir de base para los datos, pero la correspondencia visual entre columnas, torres, salas y conexiones todavía debe confirmarse. No se derivarán conexiones únicamente por proximidad en la imagen.

## Escenas

El estado activo determina qué componente recibe la entrada y el dibujo:

- **Torre:** cabina, movimiento vertical, enlaces laterales y mapa de torres/salas visitadas.
- **Sala:** jugador, pisos, elevadores internos, enemigos, mobiliario y reglas de la habitación.
- **Transición:** entrada, salida, cambio de escena y scroll visual, cuando sea necesario.

El gestor de estado guarda la escena actual, la torre y sala activas, el mapa de visita y los datos generales del jugador. Los componentes no tienen un bucle propio: el gestor los llama cuando les corresponde.

## Componentes

Cada componente tendrá un ciclo de uso independiente: inicialización, carga de datos, actualización, pintado base cuando corresponda, pintado de fotograma y descarga. Los nombres concretos de las funciones se definirán al implementar cada módulo.

- **Estado y escenas:** selecciona la escena activa y orquesta las transiciones.
- **Entrada:** estado de teclas y pulsaciones nuevas, sin depender de la escena.
- **Reloj:** ticks comunes; la base actual usa 50 Hz y 2 ticks por ciclo, equivalente a 25 FPS.
- **Torre y ascensor:** carga la cabina, sus enlaces y el movimiento vertical.
- **Mapa:** representación de torres y salas visitadas.
- **Carga de sala:** copia los datos estáticos y el estado guardado de una habitación.
- **Pintado base:** paredes, pisos, puertas, mobiliario fijo, elevadores estáticos y HUD de la sala.
- **Pintado dinámico:** jugador, robots y elementos móviles, restaurando el fondo cuando corresponda.
- **Jugador, robots y elevadores:** componentes de actualización y colisión que se llaman desde la escena de sala.

## Flujo al entrar en una torre

1. Cargar la torre, su ascensor, sus enlaces y el mapa de visita.
2. Pintar la base de la torre: parte superior con la cabina y parte inferior con el mapa.
3. Presentar esa base antes de iniciar la actualización.
4. En el bucle de torre, leer los controles de subir/bajar, mover el ascensor y actualizar los enlaces disponibles.
5. Si hay una salida lateral abierta, permitir que el jugador entre en la sala correspondiente.

Durante el movimiento, la cabina permanece fija en pantalla; la animación hace scroll de los laterales de la torre. La parte inferior conserva el mapa de torres y salas visitadas.

Los elementos laterales de la interfaz están inactivos mientras el jugador está en la cabina. Se utilizarán en una sala especial, cuyas reglas concretas quedan pendientes de definición.

## Flujo al entrar en una sala

Este es el orden obligatorio:

1. Seleccionar la sala y cargar sus datos estáticos y su estado guardado.
2. **Paso anterior al bucle:** pintar completamente la base de la sala.
3. Presentar la base ya dibujada.
4. Entrar en el bucle de juego de la sala.
5. En cada ciclo: leer entrada, actualizar jugador, elevadores internos y enemigos, resolver colisiones y refrescar solo lo dinámico.
6. Al salir, guardar el estado de la sala y volver a la torre o ejecutar la transición correspondiente.

El pintado base es un paso previo independiente; no forma parte del bucle de actualización. Así el primer fotograma de juego ya tiene una sala completa y no una pantalla parcialmente inicializada.

## Orden propuesto de implementación

1. Gestor de estado y escenas, con la separación entre pintado base y bucle.
2. Torre, ascensor central y mapa de visita.
3. Carga y pintado base de salas.
4. Jugador, elevadores internos y enemigos dentro de la escena de sala.
5. Transiciones, scroll lateral, sala especial y generación aleatoria reproducible.

## Pendientes de cerrar

- Confirmar cómo se agrupan las 8 torres en el adjunto y convertir ese mapa en una tabla de torres, salas laterales y conexiones.
- Aclarar si el rango 1–6 se refiere a cada lado de la torre o al total de salas de cada torre.
- Definir la sala especial donde se activan los elementos laterales de la interfaz.
- Fijar las posiciones de entrada y las reglas exactas de las transiciones.
