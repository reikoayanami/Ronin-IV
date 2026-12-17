/* RKO (15/11/26 08:22) — T8.3 (A): lectura de la ISO para la salida de sonido (contrato en port/include/audio/iso.h). */
#define _GNU_SOURCE
#include "audio/iso.h"

#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define TROZO     (256u << 10) /* 256 KiB ≈ 1,5 s de música ADP */
#define ADELANTO  (1u << 20)   /* lo que se pide al núcleo por delante del trozo */

int au_iso_abrir(AuIso* s, const char* ruta) {
    struct stat st;

    memset(s, 0, sizeof *s);
    s->fd = -1;
    if (ruta == NULL) return -1;
    s->fd = open(ruta, O_RDONLY | O_CLOEXEC);
    if (s->fd < 0) return -1;
    if (fstat(s->fd, &st) != 0 || (s->c = malloc(TROZO)) == NULL) {
        close(s->fd);
        s->fd = -1;
        return -1;
    }
    s->tam = (uint64_t)st.st_size;
    return 0;
}

void au_iso_cerrar(AuIso* s) {
    if (s->fd >= 0) close(s->fd);
    free(s->c);
    memset(s, 0, sizeof *s);
    s->fd = -1;
}

/* trae a la caché el trozo alineado que contiene off */
static int traer(AuIso* s, uint32_t off) {
    uint32_t base = off & ~(TROZO - 1u);
    uint64_t quiere = TROZO;
    ssize_t n;
    size_t hecho = 0;

    if (base >= s->tam) return -1;
    if (base + quiere > s->tam) quiere = s->tam - base;
    while (hecho < quiere) {
        n = pread(s->fd, s->c + hecho, (size_t)(quiere - hecho), (off_t)base + (off_t)hecho);
        if (n <= 0) {
            s->c_len = 0;
            return -1;
        }
        hecho += (size_t)n;
    }
    s->lecturas++;
    s->c_off = base;
    s->c_len = (uint32_t)quiere;
#ifdef POSIX_FADV_WILLNEED
    (void)posix_fadvise(s->fd, (off_t)base + TROZO, ADELANTO, POSIX_FADV_WILLNEED);
#endif
    return 0;
}

int au_iso_leer(void* ctx, uint32_t off, uint32_t len, uint8_t* buf) {
    AuIso* s = (AuIso*)ctx;

    while (len > 0) {
        uint32_t k;

        if (s->c_len == 0 || off < s->c_off || off >= s->c_off + s->c_len) {
            if (off >= s->tam) {   /* fuera de la ISO: ceros */
                memset(buf, 0, len);
                return 0;
            }
            if (traer(s, off) != 0) return -1;
        }
        k = s->c_off + s->c_len - off;
        if (k > len) k = len;
        memcpy(buf, s->c + (off - s->c_off), k);
        buf += k, off += k, len -= k;
    }
    return 0;
}
