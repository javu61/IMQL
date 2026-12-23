/*
 * Hola Mundo: prueba de la cadena de compilacion (PC y QL).
 * C89, sin dependencias salvo la biblioteca estandar.
 */
#include <stdio.h>

int main(void)
{
    printf("Hola Mundo desde IMQL\n");
    printf("sizeof: short=%d int=%d long=%d ptr=%d\n",
           (int)sizeof(short), (int)sizeof(int), (int)sizeof(long),
           (int)sizeof(char *));
    return 0;
}
