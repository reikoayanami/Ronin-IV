/* RKO (14/11/26 08:42) — T8.1 (orq): el interruptor del sonido (contrato en include/os/sonido.h). */
#include "os/sonido.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int sonido; /* 0 apagado, 1 encendido; fijado al arrancar */
/* RKO (18/11/26 20:16) — T8.9 (orq): SCON4_MUSYX (os/sonido.h, gos_musyx): 0 = los shims de MusyX, 1 = el C del port
 * RKO (19/11/26 13:13) — T8.14 (D): EL INTERRUPTOR YA NO EXISTE (decisión del usuario del 18/11/26: hasta T8.14). gos_musyx() es «el sonido está
 * encendido»: se copia de `sonido` cada vez que este se fija (gos_sonido_entorno, gos_sonido_arranque, gos_sonido_fijar) y solo
 * gos_musyx_fijar (pruebas y ppcdiff) lo separa. Si alguien pone SCON4_MUSYX, un aviso de que ya no existe y se ignora. */
static int musyx;

static int musyx_entorno(void) {
    const char* v = getenv("SCON4_MUSYX");
    musyx = sonido;
    if (v != NULL && *v != '\0')
        fprintf(stderr, "scon4: SCON4_MUSYX ya no existe (T8.14): con el sonido encendido (SCON4_SONIDO) MusyX es siempre el C del port; se ignora\n");
    return 0;
}

int gos_musyx(void) { return musyx; }

void gos_musyx_fijar(int c) { musyx = c ? 1 : 0; }

void (*gos_musyx_tic_gancho)(int fin); /* RKO (24/11/26 09:26) — T8.25 (A): os/sonido.h; NULL por defecto */

int gos_sonido_entorno(void) {
    const char* v = getenv("SCON4_SONIDO");
    if (v == NULL || *v == '\0' || strcmp(v, "0") == 0 || strcmp(v, "no") == 0) {
        sonido = 0;
        return musyx_entorno();
    }
    if (strcmp(v, "1") == 0 || strcmp(v, "si") == 0 || strcmp(v, "sí") == 0) {
        sonido = 1;
        return musyx_entorno();
    }
    fprintf(stderr, "scon4: SCON4_SONIDO: «%s» no vale (0, no, 1 o si)\n", v);
    return 2;
}

int gos_sonido(void) { return sonido; }

void gos_sonido_fijar(int encendido) { musyx = sonido = encendido ? 1 : 0; /* RKO (19/11/26 13:13) — T8.14 (D): gos_musyx() = el sonido */ }

/* RKO (15/11/26 08:22) — T8.3 (B): la regla de encendido al arrancar (contrato en include/os/sonido.h) */
int gos_sonido_arranque(int ventana_visible, int* sdl) {
    const char* v = getenv("SCON4_SONIDO");
    const char* fs = getenv("SCON4_AUDIO_SDL");
    *sdl = 0;
    if (v == NULL || *v == '\0') sonido = ventana_visible ? 1 : 0; /* sin pedirlo: encendido solo al jugar (ventana visible) */
    else if (gos_sonido_entorno() != 0) return 2;
    if (fs == NULL || *fs == '\0') {
        *sdl = sonido && ventana_visible;
    } else if (strcmp(fs, "0") == 0 || strcmp(fs, "1") == 0) {
        *sdl = fs[0] == '1';
        if (*sdl && !sonido) {
            fprintf(stderr, "scon4: SCON4_AUDIO_SDL=1 con el sonido apagado (SCON4_SONIDO): no hace nada\n");
            *sdl = 0;
        }
    } else {
        fprintf(stderr, "scon4: SCON4_AUDIO_SDL: «%s» no vale (0 o 1)\n", fs);
        return 2;
    }
    /* RKO (18/11/26 22:01) — T8.9 (R): con SCON4_SONIDO puesto, gos_sonido_entorno ya leyó SCON4_MUSYX con el sonido fijado: no se repite
     * (el aviso «SCON4_MUSYX=c con el sonido apagado» salía dos veces). RKO (19/11/26 13:13) — T8.14 (D): ahora el aviso de que ya no existe; sin
     * SCON4_SONIDO, musyx_entorno copia el sonido que acaba de fijar la regla de la ventana */
    if (v != NULL && *v != '\0') return 0;
    return musyx_entorno();
}
