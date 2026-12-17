/* RKO (09/10/26 22:31) — T5.58: C del port de musyx/hw_memory.c (0x801FC448-0x801FC4D4): la memoria de MusyX pasa por
 * los ganchos que guarda sndSetHooks en salHooks (musyx_shim.c). En GNT4 son HSD_Alloc y HSD_Free (SOUND_Init →
 * AudioInitMalloc): el heap de HSD, el del resto del juego. Van en su propio fichero, como en el DOL, para que los
 * shims de musyx_shim.c los llamen por nombre igual que el asm (y ppcdiff los sustituya en los dos lados). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h> /* memmove (T8.15 B) */

#include "game/sdk.h"

extern gu32 salHooks[3];   /* malloc, mallocPhysical, free (direcciones de consola) */

/* gancho i; sin sndSetHooks, en la consola el bctrl salta a 0: aquí, aviso y fin */
static u32 sal_hook(int i) {
    u32 f = salHooks[i].v;

    if (f == 0) {
        fprintf(stderr, "musyx: memoria de MusyX sin sndSetHooks (gancho %d)\n", i);
        abort();
    }
    return f;
}

/* RKO (19/11/26 17:26) — T8.15 (B): nota de los bloques del montón que son de MusyX (estado de HERRAMIENTA, en la memoria del host: no
 * escribe la RAM de consola ni cambia lo que devuelven los ganchos). La lee la columna «juego» de SCON4_PAD_LOG (SCON4_PAD_JUEGO, os/pad.c):
 * el hash del montón sin lo que MusyX reserva. Se anota siempre (desde el primer salMalloc, que puede ir antes de PADInit): con el sonido
 * apagado los shims (musyx_shim.c) piden los mismos tamaños en el mismo orden, así que los bloques son los mismos en los dos casos.
 * [dirección de consola, bytes redondeados a 4]; salFree quita el suyo. Lleno, sal_nota_desborde = 1 (la columna lo avisa). */
#define SAL_NOTA_MAX 1024
static u32 sal_nota[SAL_NOTA_MAX][2];
static int sal_nota_n, sal_nota_desborde;

static void sal_anotar(void* p, u32 len) {
    if (p == NULL) return;
    if (sal_nota_n == SAL_NOTA_MAX) {
        sal_nota_desborde = 1;
        return;
    }
    sal_nota[sal_nota_n][0] = GADDR(p);
    sal_nota[sal_nota_n][1] = (len + 3u) & ~3u;
    sal_nota_n++;
}

/* los bloques anotados (en orden de petición) y, en *desborde, si alguno no cupo */
int gos_sal_bloques(const u32 (**b)[2], int* desborde) {
    *b = sal_nota;
    *desborde = sal_nota_desborde;
    return sal_nota_n;
}

void* salMalloc(u32 len) {
    void* p = GFNCALL(void* (*)(u32), sal_hook(0))(len);

    sal_anotar(p, len); /* T8.15 (B) */
    return p;
}

void* salMallocPhysical(u32 len) {
    void* p = GFNCALL(void* (*)(u32), sal_hook(1))(len);

    sal_anotar(p, len); /* T8.15 (B) */
    return p;
}

void salFree(void* addr) {
    if (addr != NULL) { /* T8.15 (B): fuera de la nota */
        u32 a = GADDR(addr);

        for (int i = 0; i < sal_nota_n; i++)
            if (sal_nota[i][0] == a) {
                memmove(sal_nota[i], sal_nota[i + 1], (size_t)(sal_nota_n - i - 1) * sizeof(sal_nota[0]));
                sal_nota_n--;
                break;
            }
    }
    GFNCALL(void (*)(void*), sal_hook(2))(addr);
}
