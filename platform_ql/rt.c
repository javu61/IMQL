/*
 * Mini runtime para el 68000 (sin libc ni libgcc).
 *
 * El 68000/68008 no tiene multiplicacion ni division de 32 bits, y gcc
 * genera llamadas a __mulsi3, __divsi3, etc. Aqui van implementaciones
 * propias (lentas pero correctas). En el codigo del juego conviene evitar
 * '*', '/' y '%' con variables de 32 bits en bucles criticos; con
 * constantes potencia de 2 gcc usa desplazamientos.
 *
 * Importante: dentro de este fichero NO se pueden usar '*', '/', '%' sobre
 * 32 bits ni bucles que gcc convierta en memcpy/memset (de ahi el flag
 * -fno-tree-loop-distribute-patterns en el Makefile).
 */

typedef unsigned int  u32_;
typedef unsigned long size_t_;

void *memset(void *d, int c, size_t_ n)
{
    unsigned char *p = (unsigned char *)d;

    while (n--) {
        *p++ = (unsigned char)c;
    }
    return d;
}

void *memcpy(void *d, const void *s, size_t_ n)
{
    unsigned char *dp = (unsigned char *)d;
    const unsigned char *sp = (const unsigned char *)s;

    while (n--) {
        *dp++ = *sp++;
    }
    return d;
}

void *memmove(void *d, const void *s, size_t_ n)
{
    unsigned char *dp = (unsigned char *)d;
    const unsigned char *sp = (const unsigned char *)s;

    if (dp < sp) {
        while (n--) {
            *dp++ = *sp++;
        }
    } else {
        dp += n;
        sp += n;
        while (n--) {
            *--dp = *--sp;
        }
    }
    return d;
}

u32_ __mulsi3(u32_ a, u32_ b)
{
    u32_ r = 0;

    while (b) {
        if (b & 1) {
            r += a;
        }
        a <<= 1;
        b >>= 1;
    }
    return r;
}

static u32_ udivmod(u32_ n, u32_ d, u32_ *rem)
{
    u32_ q = 0;
    u32_ r = 0;
    int i;

    if (d == 0) {
        *rem = 0;
        return 0;
    }
    for (i = 31; i >= 0; i--) {
        r = (r << 1) | ((n >> i) & 1);
        if (r >= d) {
            r -= d;
            q |= ((u32_)1 << i);
        }
    }
    *rem = r;
    return q;
}

u32_ __udivsi3(u32_ n, u32_ d)
{
    u32_ r;

    return udivmod(n, d, &r);
}

u32_ __umodsi3(u32_ n, u32_ d)
{
    u32_ r;

    udivmod(n, d, &r);
    return r;
}

int __divsi3(int n, int d)
{
    u32_ un = (n < 0) ? (0u - (u32_)n) : (u32_)n;
    u32_ ud = (d < 0) ? (0u - (u32_)d) : (u32_)d;
    u32_ r;
    u32_ q = udivmod(un, ud, &r);

    return ((n < 0) != (d < 0)) ? (int)(0u - q) : (int)q;
}

int __modsi3(int n, int d)
{
    u32_ un = (n < 0) ? (0u - (u32_)n) : (u32_)n;
    u32_ ud = (d < 0) ? (0u - (u32_)d) : (u32_)d;
    u32_ r;

    udivmod(un, ud, &r);
    return (n < 0) ? (int)(0u - r) : (int)r;
}
