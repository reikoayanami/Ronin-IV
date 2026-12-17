/* RKO (05/11/26 21:50) — T7.15 (A): tabla de mando anclada (anclada.h; contrato tools/pad/ANCLAS.md). Lectura del texto de
 * padgen.py --anclada y la reproducción: anclas, segmentos y reposo. */
#include "anclada.h"

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

static int fallo(char* err, size_t nerr, int linea, const char* fmt, ...) {
    va_list ap;
    int n = snprintf(err, nerr, "línea %d: ", linea);

    va_start(ap, fmt);
    if (n >= 0 && (size_t)n < nerr) vsnprintf(err + n, nerr - (size_t)n, fmt, ap);
    va_end(ap);
    return -1;
}

/* número con signo (0x…, decimal o -1) dentro de [lo, hi] */
static int num(const char* s, long long lo, long long hi, long long* v) {
    char* e;

    *v = strtoll(s, &e, 0);
    return e != s && *e == '\0' && *v >= lo && *v <= hi;
}

/* palabra de 32 bits en hexadecimal sin prefijo */
static int palabra(const char* s, uint32_t* v) {
    char* e;
    unsigned long long x;

    if (*s == '-' || *s == '+') return 0;
    x = strtoull(s, &e, 16);
    if (e == s || *e != '\0' || x > 0xFFFFFFFFull) return 0;
    *v = (uint32_t)x;
    return 1;
}

/* parte la línea en campos (espacios o tabuladores); devuelve cuántos (como mucho max) */
static int campos(char* ln, char** c, int max) {
    int n = 0;

    while (*ln) {
        while (*ln == ' ' || *ln == '\t' || *ln == '\n' || *ln == '\r') *ln++ = '\0';
        if (!*ln) break;
        if (n == max) return max + 1;
        c[n++] = ln;
        while (*ln && *ln != ' ' && *ln != '\t' && *ln != '\n' && *ln != '\r') ln++;
    }
    return n;
}

static int popcount4(uint32_t m) { return (int)(m & 1) + (int)(m >> 1 & 1) + (int)(m >> 2 & 1) + (int)(m >> 3 & 1); }

/* «# anclada v1» y fin de línea (o de fichero) */
static int es_cabecera(const char* ln) {
    size_t n = strlen(ANCLADA_CABECERA);

    return strncmp(ln, ANCLADA_CABECERA, n) == 0 && (ln[n] == '\n' || ln[n] == '\r' || ln[n] == '\0');
}

int anclada_es(const char* ruta) {
    FILE* f = fopen(ruta, "r");
    char ln[64];
    int si = 0;

    if (!f) return 0;
    if (fgets(ln, sizeof ln, f)) si = es_cabecera(ln);
    fclose(f);
    return si;
}

void anclada_liberar(Anclada* t) {
    free(t->a);
    free(t->s);
    memset(t, 0, sizeof *t);
}

void anclada_reiniciar(Anclada* t) {
    t->ultima = -1;
    t->F = 0;
    t->espera = 0;
    t->armado = t->impl.fin;
    t->parada = 0;
    t->visto = 0;
    t->ult_frame = 0;
}

int anclada_leer(Anclada* t, FILE* f, char* err, size_t nerr) {
    char ln[1024], *c[16];
    int linea = 0, hay_p = 0;
    size_t capa = 0, caps = 0;

    memset(t, 0, sizeof *t);
    t->impl.escena = t->impl.modo = t->impl.menu_i = -1;
    while (fgets(ln, sizeof ln, f)) {
        int n;
        long long v[8], x;

        linea++;
        if (!strchr(ln, '\n') && !feof(f)) return fallo(err, nerr, linea, "demasiado larga");
        if (linea == 1) {
            if (!es_cabecera(ln))
                return fallo(err, nerr, linea, "falta la cabecera «%s»", ANCLADA_CABECERA);
            continue;
        }
        if (ln[0] == '#') continue;
        n = campos(ln, c, 14);
        if (n == 0) continue;
        if (strcmp(c[0], "P") == 0) {
            if (hay_p) return fallo(err, nerr, linea, "P repetida");
            if (n != 7 || !num(c[1], 1, 4, &v[0])) return fallo(err, nerr, linea, "P puertos w2×4 w12");
            t->puertos = (uint32_t)v[0];
            for (int k = 0; k < 4; k++)
                if (!palabra(c[2 + k], &t->w2[k])) return fallo(err, nerr, linea, "palabra mal formada: %s", c[2 + k]);
            if (!palabra(c[6], &t->w12)) return fallo(err, nerr, linea, "palabra mal formada: %s", c[6]);
            hay_p = 1;
        } else if (strcmp(c[0], "A") == 0) {
            AncladaAncla* a;

            if (n != 10) return fallo(err, nerr, linea, "A k opcional tope escena modo menu_i menu_v mem_addr mem_val");
            if (!num(c[1], 0, 0xFE, &v[0]) || (size_t)v[0] != t->na)
                return fallo(err, nerr, linea, "anclas fuera de orden (se esperaba la %lu)", (unsigned long)t->na);
            if (!num(c[2], 0, 1, &v[1]) || !num(c[3], 0, 0xFFFFFFFFll, &v[2]) || !num(c[4], -0x8000, 0x7FFF, &v[3]) ||
                !num(c[5], -0x8000, 0x7FFF, &v[4]) || !num(c[6], -1, 127, &v[5]) || !num(c[7], -0x8000, 0x7FFF, &v[6]) ||
                !num(c[8], 0, 0xFFFFFFFFll, &v[7]) || !num(c[9], 0, 0xFFFFFFFFll, &x))
                return fallo(err, nerr, linea, "campo de A fuera de rango");
            if (v[7] != 0 && (v[7] % 4 != 0 || v[7] < 0x80000000ll || v[7] > 0x817FFFFCll)) /* v2: alineada y en MEM1 */
                return fallo(err, nerr, linea, "mem_addr %llx: alineada a 4 y dentro de MEM1 (o 0)", v[7]);
            if (t->na == capa) {
                capa = capa ? capa * 2 : 16;
                a = realloc(t->a, capa * sizeof *a);
                if (!a) abort();
                t->a = a;
            }
            a = &t->a[t->na++];
            memset(a, 0, sizeof *a);
            a->opcional = (int)v[1];
            a->tope = (uint32_t)v[2];
            a->escena = (int32_t)v[3];
            a->modo = (int32_t)v[4];
            a->menu_i = (int32_t)v[5];
            a->menu_v = (int32_t)v[6];
            a->mem_addr = (uint32_t)v[7];
            a->mem_val = (uint32_t)x;
        } else if (strcmp(c[0], "S") == 0) {
            AncladaSeg* s;
            int np;

            if (n < 5 || !num(c[1], -1, 0xFE, &v[0]) || !num(c[2], 0, 0xFFFFFFFFll, &v[1]) ||
                !num(c[3], 0, 0xFFFFFFFFll, &v[2]) || !num(c[4], 0, 0xF, &v[3]) || v[2] < v[1])
                return fallo(err, nerr, linea, "S k desde hasta mask w0 w1…");
            np = popcount4((uint32_t)v[3]);
            if (n != 5 + 2 * np) return fallo(err, nerr, linea, "mask %llx pide %d palabras", v[3], 2 * np);
            if (t->ns == caps) {
                caps = caps ? caps * 2 : 256;
                s = realloc(t->s, caps * sizeof *s);
                if (!s) abort();
                t->s = s;
            }
            s = &t->s[t->ns];
            memset(s, 0, sizeof *s);
            s->ancla = (int32_t)v[0];
            s->desde = (uint32_t)v[1];
            s->hasta = (uint32_t)v[2];
            s->mask = (uint32_t)v[3];
            for (int p = 0, i = 5; p < 4; p++)
                if (s->mask >> p & 1) {
                    if (!palabra(c[i], &s->w[p][0]) || !palabra(c[i + 1], &s->w[p][1]))
                        return fallo(err, nerr, linea, "palabra mal formada");
                    i += 2;
                }
            if (t->ns) { /* orden: por ancla (la implícita primero) y por desde, sin solaparse */
                const AncladaSeg* q = &t->s[t->ns - 1];

                if (s->ancla < q->ancla || (s->ancla == q->ancla && s->desde <= q->hasta))
                    return fallo(err, nerr, linea, "segmentos desordenados o solapados");
            }
            t->ns++;
        } else {
            return fallo(err, nerr, linea, "registro desconocido «%s» (P, A o S)", c[0]);
        }
    }
    if (linea == 0) return fallo(err, nerr, 1, "fichero vacío");
    if (!hay_p) return fallo(err, nerr, linea, "falta la línea P");
    for (size_t i = 0; i < t->ns; i++) {
        AncladaSeg* s = &t->s[i];
        AncladaAncla* a;

        if (s->ancla >= (int32_t)t->na)
            return snprintf(err, nerr, "segmento del ancla %d, que no existe (%lu anclas)", s->ancla, (unsigned long)t->na), -1;
        a = s->ancla < 0 ? &t->impl : &t->a[s->ancla];
        if (!a->nseg) a->seg0 = i;
        a->nseg++;
        if (s->hasta + 1u > a->fin) a->fin = s->hasta + 1u;
    }
    anclada_reiniciar(t);
    return 0;
}

void anclada_cargar(Anclada* t, const char* ruta, const char* var) {
    FILE* f = fopen(ruta, "r");
    char err[256];

    if (!f) {
        fprintf(stderr, "scon4: %s: no se puede abrir %s\n", var, ruta);
        exit(2);
    }
    if (anclada_leer(t, f, err, sizeof err) != 0) {
        fprintf(stderr, "scon4: %s: tabla anclada mal formada en %s: %s\n", var, ruta, err);
        exit(2);
    }
    fclose(f);
}

static int cumple(const AncladaAncla* a, const AncladaJuego* j) {
    if (a->escena != -1 && j->escena() != a->escena) return 0;
    if (a->modo != -1 && j->modo() != a->modo) return 0;
    if (a->menu_i >= 0 && j->menu(a->menu_i) != (int16_t)a->menu_v) return 0;
    if (a->mem_addr && j->mem(a->mem_addr) != a->mem_val) return 0; /* v2 */
    return 1;
}

static void mirar(Anclada* t, uint32_t f, const AncladaJuego* j) {
    while (t->espera < t->na && f >= t->armado) {
        size_t k = t->espera;
        const AncladaAncla* a = &t->a[k];

        if (cumple(a, j)) {
            t->ultima = (int)k;
            t->F = f;
            t->armado = f + a->fin;
            t->espera = k + 1;
            if (t->log) fprintf(t->log, "ANCLA %lu f=%u escena=%d modo=%d\n", (unsigned long)k, f, (int)j->escena(), (int)j->modo());
            continue; /* la siguiente, en este mismo frame si ya está armada */
        }
        if (a->opcional && k + 1 < t->na && cumple(&t->a[k + 1], j)) {
            if (t->log) fprintf(t->log, "ANCLA-SALTADA %lu\n", (unsigned long)k);
            t->espera = k + 1;
            continue;
        }
        if (a->tope && f - t->armado >= a->tope) {
            if (t->log) fprintf(t->log, a->opcional ? "ANCLA-SALTADA %lu\n" : "ANCLA-FALLO %lu\n", (unsigned long)k);
            if (!a->opcional) {
                t->parada = 1;
                return;
            }
            t->espera = k + 1;
            continue;
        }
        break;
    }
}

int anclada_fila(Anclada* t, uint32_t frame, const AncladaJuego* j, EntradaFila* out) {
    const AncladaAncla* a;

    if (t->parada) return 0;
    if (!t->visto || frame != t->ult_frame) {
        t->visto = 1;
        t->ult_frame = frame;
        mirar(t, frame, j);
        if (t->parada) return 0;
    }
    for (int p = 0; p < 4; p++) out->w[3 * p] = 0, out->w[3 * p + 1] = 0, out->w[3 * p + 2] = t->w2[p];
    out->w[12] = t->w12;
    a = t->ultima < 0 ? &t->impl : &t->a[t->ultima];
    if (a->nseg && frame >= t->F) {
        uint32_t r = frame - t->F;
        size_t lo = a->seg0, hi = a->seg0 + a->nseg;

        while (lo < hi) { /* el primero con hasta ≥ r */
            size_t mid = (lo + hi) / 2;

            if (t->s[mid].hasta < r) lo = mid + 1;
            else hi = mid;
        }
        if (lo < a->seg0 + a->nseg && t->s[lo].desde <= r) {
            const AncladaSeg* s = &t->s[lo];

            for (int p = 0; p < 4; p++)
                if (s->mask >> p & 1) out->w[3 * p] = s->w[p][0], out->w[3 * p + 1] = s->w[p][1];
        }
    }
    return 1;
}

int anclada_terminada(const Anclada* t, uint32_t frame) {
    const AncladaAncla* a = t->ultima < 0 ? &t->impl : &t->a[t->ultima];

    if (t->parada) return 1;
    return t->espera >= t->na && frame >= t->F && frame - t->F >= a->fin;
}
