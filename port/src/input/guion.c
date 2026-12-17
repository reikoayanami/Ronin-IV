/* RKO (22/10/26 20:21) — T7.3: tablas de mando (guion.h). La lectura viene de padr_load (pad.c, T5.66) sin cambios de
 * comportamiento: mismas comprobaciones, mismos mensajes y la misma salida con 2. */
#include "guion.h"

#include <stdlib.h>
#include <string.h>

int guion_anadir(Guion* g, uint32_t frame, const EntradaFila* f) {
    if (g->n && frame <= g->filas[g->n - 1].frame) return -1;
    if (g->n == g->cap) {
        size_t cap = g->cap ? g->cap * 2 : 4096;
        GuionFila* p = realloc(g->filas, cap * sizeof(*p));
        if (!p) abort();
        g->filas = p, g->cap = cap;
    }
    g->filas[g->n].frame = frame;
    g->filas[g->n].f = *f;
    g->n++;
    return 0;
}

void guion_cargar(Guion* g, const char* ruta, const char* var) {
    FILE* f = fopen(ruta, "r");
    char ln[512];

    if (!f) {
        fprintf(stderr, "scon4: %s: no se puede abrir %s\n", var, ruta);
        exit(2);
    }
    while (fgets(ln, sizeof(ln), f)) {
        EntradaFila row;
        unsigned v[14];
        int n;

        if (ln[0] == '#' || ln[0] == '\n' || ln[0] == '\0') continue;
        n = sscanf(ln, "%x %x %x %x %x %x %x %x %x %x %x %x %x %x", &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6],
                   &v[7], &v[8], &v[9], &v[10], &v[11], &v[12], &v[13]);
        if (n != 14) {
            fprintf(stderr, "scon4: %s: fila mal formada en %s: %s", var, ruta, ln);
            exit(2);
        }
        for (int k = 0; k < 13; k++) row.w[k] = v[1 + k];
        if (guion_anadir(g, v[0], &row) != 0) {
            fprintf(stderr, "scon4: %s: frames desordenados o repetidos en %s (%u)\n", var, ruta, v[0]);
            exit(2);
        }
    }
    fclose(f);
}

const EntradaFila* guion_buscar(const Guion* g, uint32_t frame) {
    size_t lo = 0, hi = g->n;

    while (lo < hi) {
        size_t mid = (lo + hi) / 2;

        if (g->filas[mid].frame < frame) lo = mid + 1;
        else hi = mid;
    }
    return lo < g->n && g->filas[lo].frame == frame ? &g->filas[lo].f : NULL;
}

uint32_t guion_ultimo(const Guion* g) { return g->n ? g->filas[g->n - 1].frame : 0; }

void guion_escribir_fila(FILE* f, uint32_t frame, const EntradaFila* fila) {
    fprintf(f, "%08x", frame);
    for (int k = 0; k < 13; k++) fprintf(f, " %08x", fila->w[k]);
    fputc('\n', f);
}
