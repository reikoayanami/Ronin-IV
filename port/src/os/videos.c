/* RKO (22/11/26 23:42) — T8.19 (B): el interruptor de los vídeos, SCON4_VIDEOS (contrato en include/os/videos.h). */
#include "os/videos.h"
#include "os/sonido.h" /* T8.24 (D): gos_sonido, para la regla de arranque */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int videos; /* 0 apagada, 1 encendida; fijada al arrancar */

int gos_videos_entorno(void) {
    const char* v = getenv("SCON4_VIDEOS");
    if (v == NULL || *v == '\0' || strcmp(v, "0") == 0 || strcmp(v, "no") == 0) {
        videos = 0;
        return 0;
    }
    if (strcmp(v, "1") == 0 || strcmp(v, "si") == 0 || strcmp(v, "sí") == 0) {
        videos = 1;
        return 0;
    }
    fprintf(stderr, "scon4: SCON4_VIDEOS: «%s» no vale (0, no, 1 o si)\n", v);
    return 2;
}

int gos_videos(void) { return videos; }

void gos_videos_fijar(int encendida) { videos = encendida ? 1 : 0; }

/* RKO (23/11/26 22:41) — T8.24 (D): encendida por defecto con la ventana visible y el sonido encendido (os/videos.h) */
int gos_videos_arranque(int ventana_visible) {
    const char* v = getenv("SCON4_VIDEOS");

    if (v == NULL || *v == '\0') {
        videos = ventana_visible && gos_sonido() ? 1 : 0;
        return 0;
    }
    return gos_videos_entorno();
}
