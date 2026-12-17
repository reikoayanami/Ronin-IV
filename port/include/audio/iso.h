/* RKO (15/11/26 08:22) — T8.3 (A): lectura de la ISO en el host para la salida de sonido (port/src/audio/iso.c). Descriptor propio de
 * solo lectura (open + pread), aparte del de os/dvd.c, con un trozo en caché y lectura adelantada (posix_fadvise de lo siguiente);
 * solo la usa el hilo de audio. C99. */
#ifndef PORT_AUDIO_ISO_H
#define PORT_AUDIO_ISO_H

#include <stdint.h>

typedef struct AuIso {
    int fd;
    uint64_t tam;      /* bytes de la ISO */
    uint32_t c_off;    /* trozo en caché: desplazamiento y bytes válidos */
    uint32_t c_len;
    uint8_t* c;
    uint32_t lecturas; /* preads hechos (diagnóstico) */
} AuIso;

int au_iso_abrir(AuIso* s, const char* ruta); /* 0 = bien */
void au_iso_cerrar(AuIso* s);
/* AuLeer (audio/render.h): copia len bytes desde off; lo que cae fuera de la ISO, a 0. 0 = bien, -1 si falla la lectura */
int au_iso_leer(void* s, uint32_t off, uint32_t len, uint8_t* buf);

#endif
