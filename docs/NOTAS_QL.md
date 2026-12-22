# Notas técnicas del QL

Qué está verificado y qué no. **Actualizar según se compruebe en el emulador.**

## Verificado (en QEMU m68k, CPU genérica)

- El binario se autorrelocaliza (crt0.S + tools/mkql.py) y arranca desde una dirección cualquiera.
- El código generado es 68000 puro (`-m68000`), con multiplicación y división propias (`platform_ql/rt.c`).
- Dibuja en `0x20000` y la pantalla resultante es idéntica píxel a píxel a la del PC.

## Pendiente de verificar en QemuLator / QPC2 / QL real

| Tema | Suposición actual | Qué comprobar |
|---|---|---|
| Base de pantalla | `0x20000` | Correcto para el QL estándar; comprobar en SMSQ/E |
| Modo de pantalla | El usuario arranca con F1 (modo 4) | Fijar el modo desde el programa (trap `MT.DMODE`) |
| Planos de color del modo 4 | byte par = bit alto, byte impar = bit bajo | En blanco/negro da igual; importa si se usa color |
| `CALL` | El código se ejecuta en modo usuario sin privilegios | Que no haya problemas con la pila propia |
| Carga | `RESPR` + `LBYTES` + `CALL` | `RESPR` no libera memoria: cada ejecución gasta ~18 KB hasta reiniciar |
| Caché en 68020 (Super Gold Card, Q60...) | No se ha tenido en cuenta | El arranque modifica código al relocalizar; puede hacer falta vaciar la caché |

## Por hacer (hito 1 en adelante)

1. **Teclado**: lectura del estado de teclas con `KEYROW` (comando de IPC). QDOS no da evento de "tecla soltada".
2. **Temporización a 50 Hz**: sustituir el bucle de espera (`WAIT_LOOPS`) por el contador de interrupción de fotograma de QDOS.
3. **Sonido**: `BEEP` por el IPC (un tono, sin polifonía). Sin voz digitalizada.
4. Doble búfer o redibujado selectivo: la RAM de vídeo es lenta en el QL estándar.
5. Memoria: con 128 KB hay poco margen; probar siempre también con la configuración mínima.

## Depuración de la parte QL

Sin depurador a nivel de código fuente en los emuladores. Alternativas:

- Probar la lógica en PC (gdb) y dejar el QL para lo específico de la máquina.
- Prueba de regresión: ejecutar el binario en QEMU (`qemu-system-m68k -M virt -cpu m68040`),
  volcar `0x20000..0x27FFF` y comparar con `make test` del PC. Así se ha validado el hito 0.
