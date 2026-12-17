/* RKO (24/11/26 19:32) — T8.27 (B): lo que el Dawn precompilado (encounter/dawn v20260807.225922, compilado con un glibc reciente) pide
 * a glibc y la 2.31 del Steam Runtime 3 «sniper» no tiene. Solo para la build portable (tools/deck/dentro_sniper.sh lo compila en
 * libdeck_glibc.a y lo enlaza con --exclude-libs: el ejecutable no lo exporta y el glibc del sistema de la Deck sigue siendo el suyo).
 *   __isoc23_strto{l,ll,ul,ull} (glibc 2.38): las strto* de C23, que además aceptan el prefijo 0b/0B con base 0 o 2. Aquí: ese caso
 *     se resuelve a mano y lo demás va a las strto* de siempre (Dawn/SPIRV-Tools/abseil solo leen números de texto: versiones de GL,
 *     literales de SPIR-V, /proc/cpuinfo).
 *   __libc_single_threaded (glibc 2.32): libstdc++ la mira para saltarse los atómicos si el proceso tiene un solo hilo. 0 = «puede
 *     haber varios hilos»: siempre atómicos, lo seguro (el port tiene hilos: sonido, vídeo).
 * Nada de esto toca la simulación (Dawn solo dibuja). */
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>

char __libc_single_threaded = 0;

/* ¿empieza (tras espacios y signo) por 0b/0B seguido de un dígito binario con base 0 o 2? Devuelve el puntero a los dígitos o NULL */
static const char *prefijo_binario(const char *s, int base, int *neg)
{
    if (base != 0 && base != 2) return NULL;
    while (isspace((unsigned char)*s)) ++s;
    *neg = 0;
    if (*s == '+' || *s == '-') { *neg = *s == '-'; ++s; }
    if (s[0] == '0' && (s[1] == 'b' || s[1] == 'B') && (s[2] == '0' || s[2] == '1')) return s + 2;
    return NULL;
}

#define DEF(nombre, tipo, base_fn, utipo, maximo, minimo, sin_signo)                                    \
    tipo nombre(const char *restrict s, char **restrict fin, int base);                                 \
    tipo nombre(const char *restrict s, char **restrict fin, int base)                                  \
    {                                                                                                   \
        int neg;                                                                                        \
        const char *d = prefijo_binario(s, base, &neg);                                                 \
        if (!d) return base_fn(s, fin, base);                                                           \
        utipo v = 0; int desborda = 0;                                                                  \
        for (; *d == '0' || *d == '1'; ++d) {                                                           \
            if (v > ((utipo)-1) / 2) desborda = 1;                                                      \
            v = v * 2 + (utipo)(*d - '0');                                                              \
        }                                                                                               \
        if (fin) *fin = (char *)d;                                                                      \
        if (sin_signo) {                                                                                \
            if (desborda) { errno = ERANGE; return (tipo)maximo; }                                      \
            return neg ? (tipo)(0 - v) : (tipo)v;                                                       \
        }                                                                                               \
        if (!neg && (desborda || v > (utipo)maximo)) { errno = ERANGE; return (tipo)maximo; }           \
        if (neg && (desborda || v > (utipo)maximo + 1)) { errno = ERANGE; return (tipo)minimo; }        \
        return neg ? (tipo)(0 - v) : (tipo)v;                                                           \
    }

DEF(__isoc23_strtol, long, strtol, unsigned long, LONG_MAX, LONG_MIN, 0)
DEF(__isoc23_strtoll, long long, strtoll, unsigned long long, LLONG_MAX, LLONG_MIN, 0)
DEF(__isoc23_strtoul, unsigned long, strtoul, unsigned long, ULONG_MAX, 0, 1)
DEF(__isoc23_strtoull, unsigned long long, strtoull, unsigned long long, ULLONG_MAX, 0, 1)
