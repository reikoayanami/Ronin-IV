/* RKO (11/12/26 06:53) — T9.18b (C): el lockstep con el código de la app (app_lockstep.h). */
#include "app_lockstep.h"

#include <stdlib.h>
#include <string.h>

#include "plataforma.h"

static int leido, activo;
static char nombre[64];
static unsigned frames, heap;
static char motivo[400]; /* cabe una ruta entera (256) y el texto */

static void leer(void) {
    char ruta[256], l[256];
    FILE* f;

    leido = 1;
    snprintf(ruta, sizeof ruta, "%s/pruebas/app_lockstep.txt", plat_dir());
    if ((f = fopen(ruta, "r")) == NULL) return; /* lo normal: sin el fichero, nada */
    snprintf(motivo, sizeof motivo, "%s sin una línea «nombre frames heap»", ruta);
    while (fgets(l, sizeof l, f)) {
        unsigned fr = 0, hp = 60;
        char n[64];
        int k;
        if (l[0] == '#' || l[0] == '\n' || l[0] == '\r') continue;
        k = sscanf(l, "%63s %u %u", n, &fr, &hp);
        if (k < 2 || fr == 0) {
            l[strcspn(l, "\r\n")] = 0;
            snprintf(motivo, sizeof motivo, "línea mala en %s: %.60s", ruta, l);
            break;
        }
        snprintf(nombre, sizeof nombre, "%s", n);
        frames = fr;
        heap = hp;
        snprintf(ruta, sizeof ruta, "%s/esc/%s.tsv", plat_dir(), nombre);
        {
            FILE* t = fopen(ruta, "r");
            if (!t) {
                snprintf(motivo, sizeof motivo, "falta la tabla del mando %s", ruta);
                break;
            }
            fclose(t);
        }
        activo = 1;
        motivo[0] = 0;
        break;
    }
    fclose(f);
    if (!activo) { /* el motivo, donde lo vea quien baje registros/ (la app sigue como siempre) */
        snprintf(ruta, sizeof ruta, "%s/registros/lockstep_entorno.txt", plat_dir());
        if ((f = fopen(ruta, "w")) != NULL) {
            fprintf(f, "LOCKSTEP NO: %s → la app va como siempre (mando vivo)\n", motivo);
            fclose(f);
        }
    }
}

int appl_activo(void) {
    if (!leido) leer();
    return activo;
}

void appl_entorno(FILE* reg) {
    char ruta[256];

    if (!appl_activo()) return;
    snprintf(ruta, sizeof ruta, "%s/esc/%s.tsv", plat_dir(), nombre);
    setenv("SCON4_PAD_REPLAY", ruta, 1);
    if (reg) fprintf(reg, "LOCKSTEP: SCON4_PAD_REPLAY=%s\n", ruta);
    unsetenv("SCON4_PAD_LIVE");
    snprintf(ruta, sizeof ruta, "%s/registros/%s.LS.app3h.frames", plat_dir(), nombre);
    remove(ruta); /* el de una vez anterior (Vita3K no trunca con «w»; como banco.c) */
    setenv("SCON4_PAD_LOG", ruta, 1);
    if (reg) fprintf(reg, "LOCKSTEP: SCON4_PAD_LOG=%s\n", ruta);
    snprintf(ruta, sizeof ruta, "%u", heap);
    setenv("SCON4_PAD_HEAP", ruta, 1);
    snprintf(ruta, sizeof ruta, "%u", frames);
    setenv("SCON4_MAX_FRAMES", ruta, 1);
    if (reg)
        fprintf(reg, "LOCKSTEP: %s, %u frames (SCON4_MAX_FRAMES: el juego sale con 4), hash del montón cada %u; sin SCON4_PAD_LIVE; comparar con "
                "la referencia «con sonido» (compara.py --pases %s:LS)\n",
                nombre, frames, heap, nombre);
}
