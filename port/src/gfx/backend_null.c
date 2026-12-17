/* RKO (23/10/26 16:50) — T7.5: el backend nulo (docs/f7/imagen.md §3.2): sin ventana ni GPU. Pasa la FIFO de cada frame por
 * gxdec con un registro que persiste entre frames (como la GPU de verdad: HSD no reenvía el estado que cree puesto), guarda el
 * hash de gxdec del frame y, si se pidió, escribe el volcado en texto canónico: una línea «FRAME <n>» (no es una orden: ninguna
 * empieza así) y después las líneas de gxdec_texto, con «ERROR <código> @<pos>» al final si el frame falla. Para scon4-core,
 * ctest y la frontera. No escribe en la RAM de consola. */
#include "gfx_backend.h"

#include <stdlib.h>
#include <string.h>

static GxDec nulo_dec;
static FILE* nulo_volcado;
static uint64_t nulo_hash;
static uint32_t nulo_frames;

static int nulo_vis(void* ud, const GxRegFile* r, const GxCmd* c) {
    char pila[512];
    int k = gxdec_texto(c, pila, sizeof pila);
    (void)ud;
    (void)r;
    if (k < 0) return 0;
    if ((size_t)k < sizeof pila) {
        fputs(pila, nulo_volcado);
    } else {
        /* un XF largo no cabe en la pila */
        char* m = (char*)malloc((size_t)k + 1u);
        if (m != NULL) {
            gxdec_texto(c, m, (size_t)k + 1u);
            fputs(m, nulo_volcado);
            free(m);
        }
    }
    fputc('\n', nulo_volcado);
    return 0;
}

static int nulo_iniciar(const GxBackendConfig* cfg) {
    gxdec_iniciar(&nulo_dec, NULL);
    nulo_hash = nulo_dec.hash;
    nulo_frames = 0;
    /* RKO (23/10/26 17:21) — T7.5 (R1): un segundo iniciar sin cerrar no deja abierto el volcado anterior */
    if (nulo_volcado != NULL) fclose(nulo_volcado);
    nulo_volcado = NULL;
    if (cfg != NULL && cfg->volcado != NULL) {
        nulo_volcado = fopen(cfg->volcado, "w");
        if (nulo_volcado == NULL) return -1;
    }
    return 0;
}

static int nulo_enviar(const uint8_t* fifo, uint32_t len, const GxMemView* mem) {
    int rc, i;
    if (mem != NULL)
        nulo_dec.mem = *mem;
    else
        memset(&nulo_dec.mem, 0, sizeof nulo_dec.mem);
    /* el hash es del frame (base de FNV-1a, como gxdec_iniciar); registro y contadores siguen */
    nulo_dec.hash = UINT64_C(0xcbf29ce484222325);
    if (nulo_volcado != NULL) fprintf(nulo_volcado, "FRAME %lu\n", (unsigned long)nulo_frames);
    rc = gxdec_run(&nulo_dec, fifo, len, nulo_volcado != NULL ? nulo_vis : NULL, NULL);
    if (rc != GXDEC_OK && nulo_volcado != NULL) {
        for (i = 0; i < nulo_dec.err_prof; i++) fputs("  ", nulo_volcado);
        fprintf(nulo_volcado, "ERROR %d @%lx\n", rc, (unsigned long)nulo_dec.err_pos);
    }
    nulo_hash = nulo_dec.hash;
    nulo_frames++;
    return rc;
}

static void nulo_presentar(void) {
    if (nulo_volcado != NULL) fflush(nulo_volcado);
}

static void nulo_restaurar(const GxRegFile* r) {
    if (r != NULL) nulo_dec.r = *r;
}

static uint64_t nulo_hash_frame(void) { return nulo_hash; }

static void nulo_cerrar(void) {
    if (nulo_volcado != NULL) fclose(nulo_volcado);
    nulo_volcado = NULL;
}

const GxBackend gx_backend_nulo = {
    "nulo", nulo_iniciar, nulo_enviar, nulo_presentar, nulo_restaurar, nulo_hash_frame, nulo_cerrar,
};
