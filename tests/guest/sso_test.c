/* RKO (24/11/26 20:47) — T8.27 (R): prueba barata de scalar_storage_order (DISC_STRUCT, gmem.h) con el compilador que se use para el port.
 * Por qué: el gcc 14.2 y el gcc 10.3 del Steam Runtime 3 «sniper» compilan MAL este patrón, sacado de fn_800BC8A8
 * (src/game/code_800bba48.c l. 11800-11806): juntan las pruebas de bits de U32AT(foe, 0x138) y la carga de después sale SIN bswap
 * (las constantes quedan «cruzadas» con el orden de bytes); el gcc 16 de EtrOS y el 16.2 compilado en sniper (tools/deck/gcc_sniper.sh),
 * bien. Sin avisos del compilador: solo se ve en el lockstep (modo_historia f8373). Además, guardar un f32[12] del host en una matriz
 * big-endian (PSMTXConcat, port/src/os/mtx.c: el gcc 10 la guardaba con los bytes al revés).
 * noipa (no noinline): con static + noinline el gcc 14 propaga las constantes al llamador y el fallo no se ve; a -O0 no sale.
 * Uso: tools/check.sh [10] (con gcc y con cada compilador de SSO_CC) y port/CMakeLists.txt (try_run al configurar). Sale con 0 si bien.
 * RKO (25/11/26 20:14) — T9.1 (B): la prueba, en sso_test_correr(msg, len) (0 = bien; el texto en msg); main solo sin SSO_TEST_EMBED. Con
 * SSO_TEST_EMBED=1 la incluye port/src/vita/banco_sso.c: la autoprueba «sso» del banco (corre en la Vita y en Vita3K con el compilador y las
 * opciones de cada preset: lo que no se puede ejecutar en el PC). */
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "guest/gmem.h"

#define U32AT(p, o) (((gu32 *)((u8 *)(p) + (o)))->v)
#define F32AT(p, o) (((gf32 *)((u8 *)(p) + (o)))->v)

__attribute__((noipa)) static int patron_800BC8A8(void *chr, void *foe, double lim, int k)
{
    if (k == 0x21 && (U32AT(foe, 0x138) & 4) && (U32AT(foe, 0x138) & 0x10000000)) return 5;
    if (U32AT(chr, 0x128) & 0x8000) return 4;
    float y = F32AT(chr, 0x1C4);
    if ((double)y > lim && !(U32AT(foe, 0x138) & 0x02000000)) return 1;
    u32 t = U32AT(foe, 0x138);
    if (t & 2) return 2;
    return 0;
}

typedef struct DISC_STRUCT { f32 m[12]; } MatrizBE;

__attribute__((noipa)) static void guarda_matriz(const f32 *a, f32 *dst)
{
    f32 r[12];
    for (int i = 0; i < 12; i++) r[i] = a[i] * 2.0f;
    for (int i = 0; i < 12; i++) ((MatrizBE *)dst)->m[i] = r[i];
}

int sso_test_correr(char *msg, size_t len);
int sso_test_correr(char *msg, size_t len)
{
    static u8 chr[0x200], foe[0x200];
    int k = 0;
    static const u32 vals[] = {0, 2, 0x02000000, 0x02000002};
    int mal = 0;
    for (int i = 0; i < 4; i++) {
        U32AT(foe, 0x138) = vals[i];
        F32AT(chr, 0x1C4) = 2.0f;
        int alto = !(vals[i] & 0x02000000) ? 1 : (vals[i] & 2 ? 2 : 0), bajo = vals[i] & 2 ? 2 : 0;
        int a = patron_800BC8A8(chr, foe, 1.0, 0), b = patron_800BC8A8(chr, foe, 3.0, 0);
        if (a != alto || b != bajo) {
            if (k >= 0 && (size_t)k < len)
                k += snprintf(msg + k, len - k, "MAL: U32AT = 0x%08x da %d %d (tiene que dar %d %d); ", (unsigned)vals[i], a, b, alto, bajo);
            mal = 1;
        }
    }
    f32 src[12], dst[12];
    for (int i = 0; i < 12; i++) src[i] = (f32)(i + 1) * 0.25f;
    guarda_matriz(src, dst);
    for (int i = 0; i < 12; i++) {
        f32 e = src[i] * 2.0f;
        u8 be[4], h[4];
        memcpy(h, &e, 4);
        memcpy(be, &dst[i], 4);
        if (be[0] != h[3] || be[1] != h[2] || be[2] != h[1] || be[3] != h[0]) {
            if (k >= 0 && (size_t)k < len) k += snprintf(msg + k, len - k, "MAL: la matriz big-endian, elemento %d; ", i);
            mal = 1;
            break;
        }
    }
    if (k >= 0 && (size_t)k < len)
        snprintf(msg + k, len - k, "%s", mal ? "el compilador NO sirve para el C del juego (scalar_storage_order)" : "scalar_storage_order bien");
    return mal;
}

#ifndef SSO_TEST_EMBED
int main(void)
{
    char msg[512];
    int mal = sso_test_correr(msg, sizeof msg);
    printf("sso_test: %s\n", mal ? msg : "OK");
    return mal;
}
#endif
