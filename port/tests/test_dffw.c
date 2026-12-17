/* RKO (24/10/26 19:32) — T7.10 (A2): pruebas del escritor de .dff (port/src/gfx/dff_escritor.h). La invariante principal es la IDA Y
 * VUELTA: una FIFO sintética con su RAM (BP/CP/XF, dibujos directos e indexados con NBT3 y los índices que saltan el vértice,
 * LOAD_INDX, CALL_DL, texturas con mipmaps, CI8 y cargas de TLUT, copias del EFB y del XFB, varios frames, memoria que cambia y
 * que vuelve a valer lo de antes) → dffw → dff_abrir → dff_repro a trozos → gxdec: cada orden da el mismo texto canónico y lee
 * los mismos bytes de la RAM (elementos de los arrays que usa cada vértice, texturas con sus mipmaps, origen de las TLUT) que en
 * la FIFO original con su RAM, con las DL en línea en los dos lados (o, con dl_en_linea = 0, el CALL_DL en los dos). Además: el
 * registro de gxdec tras dff_estado_fifo es el del momento del primer frame grabado; la TMEM grabada; frames no grabados antes
 * del rango; 0 frames; la sombra de las copias del EFB; errores de E/S y de gxdec; versión 5; las cifras de DffwEstad frente al
 * fichero, el prólogo y las lecturas de copias anteriores al rango (RKO 06/11/26 11:10 — T7.17, B), y un fuzz determinista
 * (FIFO válidas al azar con ida y vuelta, y mutaciones que no pueden romper el fichero).
 * El fichero de prueba (test_dffw.tmp.dff) se sobrescribe en cada caso; va en el directorio que se pase como argumento (ctest le pasa
 * el de la build: RKO (24/10/26 20:03) — T7.10 (A2), antes iba al directorio actual y una ejecución a mano lo dejó en la raíz del repo) o, sin
 * argumento, en el actual. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dff.h"
#include "dff_escritor.h"
#include "gxdec.h"

static char ruta_tmp[1024] = "test_dffw.tmp.dff";
#define RUTA ruta_tmp

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

static uint32_t semilla = 0x2468ACE1u;
static uint32_t azar(void) {
    semilla ^= semilla << 13;
    semilla ^= semilla >> 17;
    semilla ^= semilla << 5;
    return semilla;
}

static uint8_t* ram; /* MEM1 de la «consola» sintética */
static GxMemView vista;

static void pon32(uint32_t f, uint32_t v) {
    ram[f] = (uint8_t)(v >> 24), ram[f + 1] = (uint8_t)(v >> 16), ram[f + 2] = (uint8_t)(v >> 8), ram[f + 3] = (uint8_t)v;
}
static void pon16(uint32_t f, uint32_t v) { ram[f] = (uint8_t)(v >> 8), ram[f + 1] = (uint8_t)v; }
static uint32_t be16(const uint8_t* p) { return ((uint32_t)p[0] << 8) | (uint32_t)p[1]; }

/* ---- FIFO ---- */
typedef struct Fifo {
    uint8_t* b;
    uint32_t n, cap;
} Fifo;
static void f8(Fifo* o, uint32_t v) {
    if (o->n == o->cap) {
        o->cap = o->cap ? o->cap * 2u : 4096u;
        o->b = (uint8_t*)realloc(o->b, o->cap);
        if (o->b == NULL) abort();
    }
    o->b[o->n++] = (uint8_t)v;
}
static void f16(Fifo* o, uint32_t v) { f8(o, v >> 8), f8(o, v); }
static void f32(Fifo* o, uint32_t v) { f8(o, v >> 24), f8(o, v >> 16), f8(o, v >> 8), f8(o, v); }
static void fbp(Fifo* o, uint32_t reg, uint32_t v) { f8(o, 0x61), f32(o, (reg << 24) | (v & 0xFFFFFFu)); }
static void fcp(Fifo* o, uint32_t reg, uint32_t v) { f8(o, 0x08), f8(o, reg), f32(o, v); }
static void fxf(Fifo* o, uint32_t dir, uint32_t n, const uint32_t* w) {
    uint32_t i;
    f8(o, 0x10), f32(o, ((n - 1u) << 16) | dir);
    for (i = 0; i < n; i++) f32(o, w[i]);
}
static void findx(Fifo* o, uint32_t k, uint32_t idx, uint32_t n, uint32_t dir) {
    f8(o, 0x20 + 8u * k), f32(o, (idx << 16) | ((n - 1u) << 12) | (dir & 0xFFFu));
}
static void fcall(Fifo* o, uint32_t dir, uint32_t tam) { f8(o, 0x40), f32(o, dir), f32(o, tam); }
/* copia del XFB que cierra el frame (como GXCopyDisp) */
static void fxfb(Fifo* o) {
    fbp(o, 0x49, 0), fbp(o, 0x4A, 639u | (479u << 10)), fbp(o, 0x4B, 0x00400000u >> 5), fbp(o, 0x4D, 40), fbp(o, 0x4E, 256);
    fbp(o, 0x52, 0x4803);
}

/* ---- lo que ve cada orden: texto canónico y hash de los bytes de RAM que lee ---- */
typedef struct Reg {
    char* texto;
    uint64_t hash;
} Reg;
typedef struct Col {
    Reg* r;
    uint32_t n, cap;
    const GxMemView* mem;
    int dl_en_linea;
    int ver; /* 0: solo avanza el registro */
} Col;

static uint64_t fnv(uint64_t h, const uint8_t* p, uint32_t n) {
    uint32_t i;
    for (i = 0; i < n; i++) h = (h ^ p[i]) * UINT64_C(0x100000001b3);
    return h;
}
static uint64_t hram(uint64_t h, const GxMemView* m, uint32_t f, uint32_t n) {
    const uint8_t* p = gxdec_host(m, f, n);
    if (p == NULL) return h ^ UINT64_C(0xDEAD);
    return fnv(h, p, n);
}

static const uint8_t TCOMP[8] = {1, 1, 2, 2, 4, 4, 4, 4};
static const uint8_t TCOLOR[8] = {2, 3, 4, 2, 3, 4, 4, 4};
static uint32_t elem(unsigned i, const GxVtxAttr* x) {
    if (i == GXDEC_ATTR_POS) return (x->cnt ? 3u : 2u) * TCOMP[x->fmt & 7u];
    if (i == GXDEC_ATTR_NRM) return (x->nbt3 ? 3u : x->cnt ? 9u : 3u) * TCOMP[x->fmt & 7u];
    if (i == GXDEC_ATTR_CLR0 || i == GXDEC_ATTR_CLR1) return TCOLOR[x->fmt & 7u];
    return (x->cnt ? 2u : 1u) * TCOMP[x->fmt & 7u];
}
/* bytes de la textura del mapa m como los lee el hardware (nivel 0 y mipmaps hasta el de 1×1 o max_lod) */
static uint64_t htex(uint64_t h, const GxMemView* mem, const GxRegFile* r, unsigned m) {
    static const uint8_t NIB[16] = {1, 2, 2, 4, 4, 4, 8, 1, 1, 2, 4, 1, 1, 1, 1, 4};
    static const uint8_t BW[16] = {8, 8, 8, 4, 4, 4, 4, 8, 8, 8, 4, 8, 8, 8, 8, 16};
    static const uint8_t BH[16] = {8, 4, 4, 4, 4, 4, 4, 4, 8, 4, 4, 4, 4, 4, 8, 1};
    uint32_t b = m < 4 ? 0x80u + m : 0xA0u + m - 4u, img0 = r->bp[b + 8], fmt = (img0 >> 20) & 15u;
    uint32_t w = (img0 & 0x3FFu) + 1u, ht = ((img0 >> 10) & 0x3FFu) + 1u, f = (r->bp[b + 0x14] & 0xFFFFFFu) << 5, l, niveles = 1;
    if ((fmt == 8u || fmt == 9u || fmt == 10u) && ((r->bp[b + 0x18] >> 10) & 3u) > 2u) return h; /* paleta no válida: no se lee */
    if ((r->bp[b] >> 5) & 3u) {
        uint32_t lod = (((r->bp[b + 4] >> 8) & 0xFFu) + 15u) / 16u, d = w > ht ? w : ht, n = 1;
        while (d > 1) d >>= 1, n++;
        niveles = lod + 1u < n ? lod + 1u : n;
    }
    for (l = 0; l < niveles; l++) {
        uint32_t mw = w >> l ? w >> l : 1u, mh = ht >> l ? ht >> l : 1u;
        uint32_t t = (mw + BW[fmt] - 1u) / BW[fmt] * BW[fmt] * ((mh + BH[fmt] - 1u) / BH[fmt] * BH[fmt]) * NIB[fmt] / 2u;
        if (gxdec_host(mem, f, t) == NULL) break;
        h = hram(h, mem, f, t);
        f += t;
    }
    return h;
}

static int recoger(void* ud, const GxRegFile* r, const GxCmd* c) {
    Col* k = (Col*)ud;
    GxCmd cc = *c;
    char linea[4096];
    uint64_t h = 0;
    if (!k->ver) return 0;
    if (k->dl_en_linea) {
        if (c->tipo == GXDEC_CALL_DL || c->tipo == GXDEC_FIN_DL) return 0;
        cc.prof = 0;
    }
    gxdec_texto(&cc, linea, sizeof linea);
    if (c->tipo == GXDEC_DIBUJO) {
        GxVtxAttr at[GXDEC_NATTR];
        unsigned i, v, j;
        gxdec_vtx(r, c->vat, at);
        for (i = GXDEC_ATTR_POS; i < GXDEC_NATTR; i++) {
            const GxVtxAttr* x = &at[i];
            uint32_t isz, base = r->cp[0xA0 + x->array] & 0x3FFFFFFFu, paso = r->cp[0xB0 + x->array] & 0xFFu, e = elem(i, x);
            if (x->tipo < 2) continue;
            isz = x->tipo == 2 ? 1u : 2u;
            for (v = 0; v < c->nvtx; v++)
                for (j = 0; j < (x->nbt3 ? 3u : 1u); j++) {
                    const uint8_t* q = c->vtx + v * c->vsz + x->desp + j * isz;
                    uint32_t idx = isz == 1 ? q[0] : be16(q);
                    if (idx == (isz == 1 ? 0xFFu : 0xFFFFu)) continue; /* el vértice se salta */
                    h = hram(h, k->mem, base + idx * paso + j * e, e);
                }
        }
        if (c->nvtx > 0) {
            uint32_t ntev = ((r->bp[0] >> 10) & 15u) + 1u, s, usadas = 0;
            for (s = 0; s < ntev; s++) {
                uint32_t o = r->bp[0x28 + s / 2] >> ((s & 1) ? 12 : 0);
                if (o & 0x40u) usadas |= 1u << (o & 7u);
            }
            for (s = 0; s < 8; s++)
                if (usadas & (1u << s) && !((r->bp[(s < 4 ? 0x8C : 0xAC - 4) + s] >> 21) & 1u)) h = htex(h, k->mem, r, s);
        }
    } else if (c->tipo == GXDEC_BP && c->reg == 0x65) {
        h = hram(0, k->mem, (r->bp[0x64] << 5) & 0x01FFFFFFu, ((r->bp[0x65] >> 10) & 0x7FFu) * 32u);
    }
    if (k->n == k->cap) {
        k->cap = k->cap ? k->cap * 2u : 256u;
        k->r = (Reg*)realloc(k->r, k->cap * sizeof *k->r);
        if (k->r == NULL) abort();
    }
    k->r[k->n].texto = (char*)malloc(strlen(linea) + 1u);
    if (k->r[k->n].texto == NULL) abort();
    strcpy(k->r[k->n].texto, linea);
    k->r[k->n].hash = h;
    k->n++;
    return 0;
}
static void col_vaciar(Col* k) {
    uint32_t i;
    for (i = 0; i < k->n; i++) free(k->r[i].texto);
    k->n = 0;
}
static void col_liberar(Col* k) {
    col_vaciar(k);
    free(k->r);
    k->r = NULL;
    k->cap = 0;
}
/* las dos listas iguales; devuelve 1 si sí (y cuenta los fallos con detalle de la primera diferencia) */
static int col_iguales(const Col* a, const Col* b, const char* que, uint32_t frame) {
    uint32_t i, n = a->n < b->n ? a->n : b->n;
    for (i = 0; i < n; i++)
        if (strcmp(a->r[i].texto, b->r[i].texto) != 0 || a->r[i].hash != b->r[i].hash) {
            fprintf(stderr, "FALLO %s frame %lu orden %lu:\n  orig: %s [%016llx]\n  dff:  %s [%016llx]\n", que, (unsigned long)frame,
                    (unsigned long)i, a->r[i].texto, (unsigned long long)a->r[i].hash, b->r[i].texto,
                    (unsigned long long)b->r[i].hash);
            fallos++;
            return 0;
        }
    if (a->n != b->n) {
        fprintf(stderr, "FALLO %s frame %lu: %lu órdenes en el original y %lu en el .dff\n", que, (unsigned long)frame,
                (unsigned long)a->n, (unsigned long)b->n);
        fallos++;
        return 0;
    }
    return 1;
}

/* ---- una grabación: frames con su RAM ---- */
#define MAXF 8
typedef struct Esc {
    uint32_t n;
    Fifo fifo[MAXF];
    uint8_t* ram[MAXF];  /* la RAM de cada frame: copia de [lo, hi) (el resto, la de ram[] común) */
    int grabar[MAXF];
} Esc;
#define LO 0x00100000u
#define HI 0x00500000u

static void esc_frame(Esc* e, int grabar) {
    e->ram[e->n] = (uint8_t*)malloc(HI - LO);
    if (e->ram[e->n] == NULL) abort();
    memcpy(e->ram[e->n], ram + LO, HI - LO);
    e->grabar[e->n] = grabar;
    e->n++;
}
static void esc_liberar(Esc* e) {
    uint32_t i;
    for (i = 0; i < e->n; i++) free(e->fifo[i].b), free(e->ram[i]);
    memset(e, 0, sizeof *e);
}

/* escribe el .dff; devuelve lo que devuelva dffw_cerrar */
static int esc_grabar(const Esc* e, const DffwOpciones* op, DffwEstad* est, int* rc_frames) {
    char err[256];
    DffEscritor* w = dffw_abrir(RUTA, op, err, sizeof err);
    uint32_t i;
    *rc_frames = 0;
    if (w == NULL) {
        fprintf(stderr, "dffw_abrir: %s\n", err);
        return -100;
    }
    for (i = 0; i < e->n; i++) {
        int rc;
        memcpy(ram + LO, e->ram[i], HI - LO);
        rc = dffw_frame(w, e->fifo[i].b, e->fifo[i].n, &vista, e->grabar[i]);
        if (rc != 0 && *rc_frames == 0) *rc_frames = rc;
    }
    return dffw_cerrar(w, est);
}

/* ida y vuelta: el texto y los bytes de cada orden de los frames grabados, en el original y en el .dff; también el registro
 * tras el estado inicial. Devuelve 1 si todo coincide */
static int ida_vuelta(const Esc* e, const Dff* d, int dl_en_linea, const char* que) {
    GxDec* vivo = (GxDec*)malloc(sizeof *vivo);
    GxDec* rep = (GxDec*)malloc(sizeof *rep);
    Col a, b;
    DffRepro rp;
    uint32_t i, f = 0, n_est;
    uint8_t* est;
    int ok = 1, primero = 1;
    if (vivo == NULL || rep == NULL) abort();
    memset(&a, 0, sizeof a), memset(&b, 0, sizeof b);
    a.mem = &vista, a.dl_en_linea = dl_en_linea;
    gxdec_iniciar(vivo, &vista);
    CHECK(dff_repro_iniciar(&rp, d, 0) == DFF_OK);
    b.mem = &rp.mem, b.dl_en_linea = dl_en_linea;
    gxdec_iniciar(rep, &rp.mem);
    n_est = dff_estado_fifo(d, 0, NULL, 0);
    est = (uint8_t*)malloc(n_est);
    if (est == NULL) abort();
    dff_estado_fifo(d, 0, est, n_est);
    CHECK(gxdec_run(rep, est, n_est, NULL, NULL) == GXDEC_OK);
    free(est);
    for (i = 0; i < e->n; i++) {
        const uint8_t* p;
        uint32_t len;
        memcpy(ram + LO, e->ram[i], HI - LO);
        if (e->grabar[i] && primero) { /* el registro justo antes del primer frame grabado */
            const GxRegFile* x = &vivo->r;
            GxRegFile* y = &rep->r;
            GxRegFile z;
            unsigned j;
            int ig = 1;
            for (j = 0; j < 256; j++) {
                if (dff_bp_disparador(j)) continue;
                if (j == 0xFE) ig &= y->bp[j] == (x->bp_mascara & 0xFFFFFFu);
                else if (j != 0xFF || x->bp_mascara == 0xFFFFFFu) ig &= y->bp[j] == x->bp[j];
            }
            for (j = 0x30; j < 0xC0; j++) {
                int dol = j == 0x30 || j == 0x40 || j == 0x50 || j == 0x60 || (j >= 0x70 && j < 0x78) || (j >= 0x80 && j < 0x88) ||
                          (j >= 0x90 && j < 0x98) || j >= 0xA0;
                if (dol) ig &= y->cp[j] == (j >= 0xB0 ? x->cp[j] & 0xFFu : j >= 0xA0 ? x->cp[j] & 0x03FFFFFFu : x->cp[j]);
            }
            ig &= memcmp(y->xf_mem, x->xf_mem, sizeof y->xf_mem) == 0;
            for (j = 0; j < GXDEC_XF_REG; j++)
                if (!dff_xf_desconocido(0x1000u + j)) ig &= y->xf_reg[j] == x->xf_reg[j];
            if (!ig) fprintf(stderr, "FALLO %s: registro tras dff_estado_fifo\n", que), fallos++, ok = 0;
            dff_estado_regfile(d, &z); /* el estado grabado tal cual: el registro con las transformaciones de Dolphin */
            for (j = 0; j < 256; j++) ig &= z.bp[j] == (j == 0xFE ? x->bp_mascara & 0xFFFFFFu : x->bp[j]);
            ig &= memcmp(z.xf_mem, x->xf_mem, sizeof z.xf_mem) == 0 && memcmp(z.xf_reg, x->xf_reg, sizeof z.xf_reg) == 0;
            ig &= z.cp[0x50] == x->cp[0x50] && z.cp[0xA0] == (x->cp[0xA0] & 0x03FFFFFFu) && z.cp[0x00] == 0;
            if (!ig) fprintf(stderr, "FALLO %s: dff_estado_regfile\n", que), fallos++, ok = 0;
            primero = 0;
        }
        a.ver = e->grabar[i] != 0;
        col_vaciar(&a);
        CHECK(gxdec_run(vivo, e->fifo[i].b, e->fifo[i].n, recoger, &a) == GXDEC_OK);
        if (!e->grabar[i]) continue;
        if (f >= d->n_frames) {
            fprintf(stderr, "FALLO %s: el .dff tiene %lu frames\n", que, (unsigned long)d->n_frames), fallos++;
            ok = 0;
            break;
        }
        col_vaciar(&b);
        b.ver = 1;
        CHECK(dff_repro_frame(&rp, f) == DFF_OK);
        while (dff_repro_trozo(&rp, &p, &len))
            if (gxdec_run(rep, p, len, recoger, &b) != GXDEC_OK) {
                fprintf(stderr, "FALLO %s: gxdec en el frame %lu del .dff\n", que, (unsigned long)f), fallos++;
                ok = 0;
            }
        ok &= col_iguales(&a, &b, que, f);
        f++;
    }
    CHECK(f == d->n_frames);
    dff_repro_cerrar(&rp);
    col_liberar(&a), col_liberar(&b);
    free(vivo), free(rep);
    return ok && f == d->n_frames;
}

/* ---- el escenario principal ---- */
#define POS_A 0x00100000u /* s16 XYZ, paso 6 */
#define NRM_A 0x00110000u /* f32, N T B seguidos: paso 36 */
#define CLR_A 0x00120000u /* RGBA8 */
#define TEX_A 0x00130000u /* s16 ST */
#define MTX_A 0x00140000u /* matrices 3×4 f32 (paso 48) para LOAD_INDX A */
#define DL_A 0x00150000u
#define T0_A 0x00200000u  /* RGB5A3 64×32 con mipmaps */
#define T1_A 0x00210000u  /* C8 32×32 */
#define PAL_A 0x00220000u
#define PAL_B 0x00221000u
#define PAL_C 0x00222000u
#define COPIA_A 0x00300000u

static void ram_inicial(void) {
    uint32_t i;
    memset(ram + LO, 0, HI - LO);
    for (i = 0; i < 300; i++) pon16(POS_A + 6 * i, i), pon16(POS_A + 6 * i + 2, 2 * i + 1), pon16(POS_A + 6 * i + 4, 0x100 + i);
    for (i = 0; i < 9 * 64; i++) pon32(NRM_A + 4 * i, 0x3F800000u + i);
    for (i = 0; i < 256; i++) pon32(CLR_A + 4 * i, 0x10203040u + i * 0x01010101u), pon32(TEX_A + 4 * i, (i << 16) | (i * 3u));
    for (i = 0; i < 12 * 8; i++) pon32(MTX_A + 4 * i, 0x40000000u + i);
    for (i = 0; i < 5376; i++) ram[T0_A + i] = (uint8_t)(i * 7u + 1u);
    for (i = 0; i < 1024; i++) ram[T1_A + i] = (uint8_t)(i * 13u + 5u);
    for (i = 0; i < 512; i++) ram[PAL_A + i] = (uint8_t)(i + 1u), ram[PAL_B + i] = (uint8_t)(0xFF - i), ram[PAL_C + i] = (uint8_t)(i ^ 0x5A);
}

/* VCD/VAT del formato indexado (VAT 0): PNMTXIDX directo, POS idx16 s16 XYZ, NRM idx8 NBT3 f32, CLR0 idx8 RGBA8, TEX0 idx8 s16 ST */
static void fifo_formato_indexado(Fifo* o) {
    fcp(o, 0x50, 1u | (3u << 9) | (2u << 11) | (2u << 13));
    fcp(o, 0x60, 2u);
}
static void fifo_dibujo_indexado(Fifo* o, uint32_t n, uint32_t base) {
    uint32_t v;
    f8(o, 0x90), f16(o, n); /* TRIANGLES, VAT 0 */
    for (v = 0; v < n; v++) {
        uint32_t ip = base + 37u * v, ic = (v * 5u) & 0xFFu, it = base + v;
        f8(o, v * 3u);                            /* PNMTXIDX */
        f16(o, v == 1 ? 0xFFFFu : ip);            /* POS: 0xFFFF salta el vértice */
        f8(o, v), f8(o, v + 2u), f8(o, 2u * v);   /* NBT3 */
        f8(o, ic);
        f8(o, v == 2 ? 0xFFu : it);               /* TEX0: 0xFF también se salta */
    }
}

/* el frame de estado («GXInit»), sin grabar */
static void fifo_init(Fifo* o) {
    uint32_t xf[12], i;
    fbp(o, 0x00, (1u << 10) | 1u); /* 2 etapas de TEV, 1 texgen */
    fcp(o, 0x70, 1u | (3u << 1) | (1u << 9) | (4u << 10) | (1u << 13) | (5u << 14) | (1u << 21) | (3u << 22) | (1u << 31));
    fcp(o, 0x80, 0x80000000u), fcp(o, 0x90, 0);
    fcp(o, 0x71, 1u | (4u << 1) | (1u << 13) | (5u << 14)); /* VAT 1: POS f32 XYZ, CLR0 RGBA8 (directos) */
    fcp(o, 0xA0, POS_A), fcp(o, 0xB0, 6), fcp(o, 0xA1, NRM_A), fcp(o, 0xB1, 36), fcp(o, 0xA2, CLR_A), fcp(o, 0xB2, 4);
    fcp(o, 0xA4, TEX_A), fcp(o, 0xB4, 4), fcp(o, 0xAC, MTX_A), fcp(o, 0xBC, 48);
    fcp(o, 0x31, 0x123); /* alias de CP: gxdec lo guarda en 0x31, Dolphin no lo graba */
    /* RKO (24/10/26 20:39) — T7.10 (R): matiz: el .dff no lleva cp[0x31] (bien), pero Dolphin no lo ignora: CPState::LoadCPReg
     * reparte por (reg & 0xF0) y aplica 0x31 como MATINDEX_A (0x30), con un aviso. Aquí cp[0x30] queda con el valor de 0x30 (no
     * hay ninguno antes) y el estado inicial sale distinto del de Dolphin. El SDK solo escribe los registros canónicos: no pasa
     * con la FIFO del juego (control R2 de build/t710/rev/neg/test_dffw_neg.c). */
    for (i = 0; i < 12; i++) xf[i] = 0x3F000000u + i;
    fxf(o, 0x000, 12, xf), fxf(o, 0x400, 9, xf), fxf(o, 0x1008, 1, xf), fxf(o, 0x101A, 6, xf), fxf(o, 0x1013, 1, xf);
    /* texturas: mapa 0 RGB5A3 64×32 con mip (LIN_MIP_LIN, max_lod 2.0), mapa 1 C8 32×32 con la TLUT de la ranura 0 */
    fbp(o, 0x80, 6u << 5), fbp(o, 0x84, 0x20u << 8), fbp(o, 0x88, 63u | (31u << 10) | (5u << 20)), fbp(o, 0x94, T0_A >> 5);
    fbp(o, 0x81, 0), fbp(o, 0x89, 31u | (31u << 10) | (9u << 20)), fbp(o, 0x95, T1_A >> 5), fbp(o, 0x99, 0x200u | (2u << 10));
    fbp(o, 0x28, 0x40u | ((0x40u | 1u) << 12)); /* TEV: etapa 0 con el mapa 0, etapa 1 con el 1 */
    fbp(o, 0x64, PAL_A >> 5), fbp(o, 0x65, 0x200u | (16u << 10)); /* TLUT A en la ranura 0 */
    fbp(o, 0xFE, 0x00FF00u), fbp(o, 0x0F, 0x123456u), fbp(o, 0x41, 0x0004AAu); /* máscara: después queda 0xFFFFFF pendiente */
    fxfb(o);
}

static void fifo_dl(void) { /* la DL en DL_A: BP, LOAD_INDX y un dibujo indexado, con NOP hasta 96 bytes */
    Fifo d = {NULL, 0, 0};
    fbp(&d, 0x42, 0x000111u);
    findx(&d, 0, 2, 12, 12);
    fifo_dibujo_indexado(&d, 3, 40);
    while (d.n < 96) f8(&d, 0x00);
    memcpy(ram + DL_A, d.b, d.n);
    free(d.b);
}

static void fifo_grabado(Fifo* o) {
    uint32_t xf[4] = {1, 2, 3, 4};
    fxf(o, 0x1009, 1, xf);
    /* directo (VAT 1): VCD con POS y CLR0 directos */
    fcp(o, 0x50, (1u << 9) | (1u << 13)), fcp(o, 0x60, 0);
    f8(o, 0x80 | 1), f16(o, 4);
    {
        uint32_t v;
        for (v = 0; v < 4; v++) f32(o, 0x3F800000u + v), f32(o, 0x40000000u + v), f32(o, 0), f32(o, 0xFF00FF00u | v);
    }
    fifo_formato_indexado(o);
    findx(o, 0, 1, 12, 0);
    fifo_dibujo_indexado(o, 6, 10);
    fcall(o, DL_A, 96);
    fbp(o, 0x64, PAL_C >> 5), fbp(o, 0x65, 0x220u | (16u << 10)); /* TLUT C en la ranura 2, dentro del rango grabado */
    fifo_dibujo_indexado(o, 3, 250);                             /* POS hasta 250 + 74: el rango del array crece */
    /* copia del EFB a COPIA_A (RGB565 64×64) y un dibujo que la usa como textura del mapa 0 */
    fbp(o, 0x49, 0), fbp(o, 0x4A, 63u | (63u << 10)), fbp(o, 0x4B, COPIA_A >> 5), fbp(o, 0x4D, 16), fbp(o, 0x52, (8u << 3) | 3u);
    fbp(o, 0x80, 0), fbp(o, 0x88, 63u | (63u << 10) | (4u << 20)), fbp(o, 0x94, COPIA_A >> 5);
    fifo_dibujo_indexado(o, 3, 0);
    fbp(o, 0x80, 6u << 5), fbp(o, 0x88, 63u | (31u << 10) | (5u << 20)), fbp(o, 0x94, T0_A >> 5);
    f8(o, 0x90), f16(o, 0); /* dibujo de 0 vértices: los arrays (un elemento), sin texturas */
    fxfb(o);
}

static void escenario(Esc* e) {
    uint32_t i;
    memset(e, 0, sizeof *e);
    ram_inicial();
    fifo_dl();
    fifo_init(&e->fifo[0]);
    esc_frame(e, 0);
    { /* frame 1, sin grabar: TLUT B en la ranura 1 y un dibujo */
        Fifo* o = &e->fifo[1];
        fbp(o, 0x64, PAL_B >> 5), fbp(o, 0x65, 0x210u | (16u << 10));
        fifo_formato_indexado(o);
        fifo_dibujo_indexado(o, 3, 5);
        fxfb(o);
        esc_frame(e, 0);
    }
    fifo_grabado(&e->fifo[2]);
    esc_frame(e, 1);
    /* frame 3: cambia un vértice, la textura 0, la paleta C y una matriz */
    fifo_grabado(&e->fifo[3]);
    pon16(POS_A + 6 * 47, 0x7777), ram[T0_A + 4100] ^= 0xFF, ram[PAL_C + 3] ^= 0x11, pon32(MTX_A + 4 * 13, 0x12345678u);
    esc_frame(e, 1);
    /* frame 4: todo vuelve a valer lo del frame 2 (se graba otra vez: la sombra tiene lo del 3) */
    fifo_grabado(&e->fifo[4]);
    memcpy(ram + LO, e->ram[2], HI - LO);
    esc_frame(e, 1);
    /* frame 5: nada cambia */
    fifo_grabado(&e->fifo[5]);
    esc_frame(e, 1);
    (void)i;
}

static void prueba_principal(int dl_en_linea) {
    Esc e;
    DffwOpciones op;
    DffwEstad est;
    Dff d;
    int rcf, rc;
    const char* que = dl_en_linea ? "principal" : "principal (dl_en_linea = 0)";
    escenario(&e);
    dffw_opciones_defecto(&op);
    op.juego = "G4NJDA";
    op.dl_en_linea = dl_en_linea;
    rc = esc_grabar(&e, &op, &est, &rcf);
    CHECK(rc == 0 && rcf == 0);
    CHECK(dff_abrir(&d, RUTA) == DFF_OK);
    if (d.n_frames == 0) {
        fprintf(stderr, "FALLO %s: %s\n", que, d.error), fallos++;
        esc_liberar(&e);
        return;
    }
    CHECK(d.le == 1 && d.datos[0] == 0xF0 && d.datos[1] == 0xF1 && d.datos[2] == 0x01 && d.datos[3] == 0x0D);
    CHECK(d.cab.version == 6 && d.cab.version_min == 1 && d.cab.mem1 == DFF_RAM_TAM && d.cab.mem2 == 0x04000000u);
    CHECK(strcmp(d.cab.juego, "G4NJDA") == 0 && d.cab.banderas == 0 && d.cab.tmem_tam == DFF_TMEM_TAM);
    CHECK(d.cab.bp_n == 256 && d.cab.cp_n == 256 && d.cab.xf_n == 4096 && d.cab.xf_reg_n == 88);
    CHECK(d.n_frames == 4 && d.desordenadas == 0);
    CHECK(d.frames[0].fifo_ini == 0x012035A0u && d.frames[3].fifo_fin == 0x01283580u);
    CHECK(d.cp[0x31] == 0 && d.cp[0x50] != 0 && d.bp[0xFE] == 0xFFFFFFu);
    /* la TMEM: TLUT A y B (cargadas antes de grabar) en sus ranuras; la C, no (se carga dentro del rango) */
    CHECK(d.tmem != NULL && memcmp(d.tmem + (0x200u << 9), ram + PAL_A, 512) == 0);
    CHECK(d.tmem != NULL && memcmp(d.tmem + (0x210u << 9), ram + PAL_B, 512) == 0);
    {
        uint32_t j, cero = 1;
        for (j = 0; j < 512 && d.tmem != NULL; j++) cero &= d.tmem[(0x220u << 9) + j] == 0;
        CHECK(cero);
    }
    /* cifras: DffwEstad = lo que hay en el fichero; el frame 5 no tiene actualizaciones y el 4 sí */
    CHECK(est.frames_vistos == 6 && est.frames_grabados == 4);
    CHECK(est.n_act == d.n_acts && est.bytes_act == d.bytes_act && est.bytes_fifo == d.bytes_fifo);
    CHECK(est.act_por_tipo[0] + est.act_por_tipo[1] + est.act_por_tipo[2] + est.act_por_tipo[3] == est.n_act);
    CHECK(d.frames[3].n_act == 0 && d.frames[2].n_act > 0 && d.frames[1].n_act > 0 && d.frames[0].n_act > 0);
    CHECK(est.act_por_tipo[0] > 0 && est.act_por_tipo[1] > 0 && est.act_por_tipo[2] > 0 && est.act_por_tipo[3] > 0);
    {
        uint32_t f, k, tex_copia = 0, tmem3 = 0, tarde = 0;
        for (f = 0; f < d.n_frames; f++)
            for (k = 0; k < d.frames[f].n_act; k++) {
                const DffAct* a = &d.frames[f].act[k];
                if (a->tipo == DFF_ACT_TEXTURA && a->dir == COPIA_A) tex_copia++;
                if (f == 1 && a->tipo == DFF_ACT_TMEM) tmem3++;
                if (a->pos >= d.frames[f].fifo_tam) tarde++;
            }
        CHECK(tex_copia == 0 && tmem3 == 1 && tarde == 0);
        /* frame 0: la textura 0 entera con sus mipmaps (4096 + 1024 + 256) y la 1 (1024) */
        for (k = 0, f = 0; k < d.frames[0].n_act; k++) {
            const DffAct* a = &d.frames[0].act[k];
            if (a->tipo == DFF_ACT_TEXTURA) f |= (a->dir == T0_A && a->tam == 5376u) ? 1u : (a->dir == T1_A && a->tam == 1024u) ? 2u : 4u;
        }
        CHECK(f == 3);
        /* con las DL en línea no hay CALL_DL en la FIFO grabada */
        if (dl_en_linea)
            for (k = 0; k < d.n_acts; k++) CHECK(!(d.acts[k].dir == DL_A && d.acts[k].tam == 96u));
    }
    CHECK(ida_vuelta(&e, &d, dl_en_linea, que));
    dff_cerrar(&d);
    esc_liberar(&e);
}

/* versión 5: sin id del juego; el lector lo lee igual */
static void prueba_version5(void) {
    Esc e;
    DffwOpciones op;
    Dff d;
    int rcf;
    escenario(&e);
    dffw_opciones_defecto(&op);
    op.version = 5, op.juego = "G4NJDA";
    CHECK(esc_grabar(&e, &op, NULL, &rcf) == 0 && rcf == 0);
    CHECK(dff_abrir(&d, RUTA) == DFF_OK);
    CHECK(d.cab.version == 5 && d.cab.version_min == 1 && d.cab.juego[0] == '\0' && d.n_frames == 4);
    if (d.n_frames == 4) CHECK(ida_vuelta(&e, &d, 1, "versión 5"));
    dff_cerrar(&d);
    esc_liberar(&e);
}

/* 0 frames: abrir y cerrar, y frames sin grabar (el estado es el del cierre) */
static void prueba_cero(void) {
    DffEscritor* w;
    DffwEstad est;
    Dff d;
    Fifo o = {NULL, 0, 0};
    char err[128];
    w = dffw_abrir(RUTA, NULL, err, sizeof err);
    CHECK(w != NULL);
    if (w == NULL) return;
    CHECK(dffw_cerrar(w, &est) == 0);
    CHECK(est.frames_vistos == 0 && est.frames_grabados == 0 && est.n_act == 0);
    CHECK(dff_abrir(&d, RUTA) == DFF_OK && d.n_frames == 0 && d.cab.version == 6 && d.tmem != NULL);
    dff_cerrar(&d);

    ram_inicial();
    fifo_init(&o);
    w = dffw_abrir(RUTA, NULL, err, sizeof err);
    CHECK(w != NULL);
    if (w == NULL) return;
    CHECK(dffw_frame(w, o.b, o.n, &vista, 0) == 0);
    CHECK(dffw_frame(w, o.b, o.n, &vista, 0) == 0);
    CHECK(dffw_cerrar(w, &est) == 0 && est.frames_vistos == 2 && est.frames_grabados == 0);
    CHECK(dff_abrir(&d, RUTA) == DFF_OK && d.n_frames == 0);
    CHECK(d.bp[0x00] == ((1u << 10) | 1u) && d.cp[0xA0] == POS_A && d.xf_mem[3] == 0x3F000003u);
    CHECK(d.tmem != NULL && memcmp(d.tmem + (0x200u << 9), ram + PAL_A, 512) == 0);
    dff_cerrar(&d);
    free(o.b);
}

/* errores: argumentos, E/S y gxdec */
static void prueba_errores(void) {
    DffwOpciones op;
    DffEscritor* w;
    Dff d;
    Fifo o = {NULL, 0, 0};
    char err[128];
    FILE* full;
    dffw_opciones_defecto(&op);
    err[0] = '\0';
    CHECK(dffw_abrir("no_existe_este_dir/x.dff", &op, err, sizeof err) == NULL && err[0] != '\0');
    op.version = 4;
    CHECK(dffw_abrir(RUTA, &op, err, sizeof err) == NULL);
    op.version = 7;
    CHECK(dffw_abrir(RUTA, &op, NULL, 0) == NULL);
    CHECK(dffw_abrir(NULL, NULL, err, sizeof err) == NULL);
    CHECK(dffw_frame(NULL, NULL, 0, &vista, 1) == DFFW_ERR_ARG && dffw_cerrar(NULL, NULL) == DFFW_ERR_ARG);
    CHECK(strcmp(dffw_error(NULL), "") == 0);

    /* gxdec: el frame se graba hasta la orden que falla y el escritor sigue */
    w = dffw_abrir(RUTA, NULL, err, sizeof err);
    CHECK(w != NULL);
    if (w != NULL) {
        CHECK(dffw_frame(w, NULL, 0, NULL, 1) == DFFW_ERR_ARG);
        fbp(&o, 0x41, 0x000101u);
        f8(&o, 0x07); /* opcode desconocido */
        fbp(&o, 0x42, 1);
        CHECK(dffw_frame(w, o.b, o.n, &vista, 1) == DFFW_ERR_GXDEC);
        CHECK(strstr(dffw_error(w), "gxdec") != NULL);
        o.n = 0;
        fbp(&o, 0x43, 2);
        CHECK(dffw_frame(w, o.b, o.n, &vista, 1) == 0);
        CHECK(dffw_frame(w, NULL, 0, &vista, 1) == 0); /* frame vacío */
        CHECK(dffw_cerrar(w, NULL) == 0);
        CHECK(dff_abrir(&d, RUTA) == DFF_OK && d.n_frames == 3);
        if (d.n_frames == 3) CHECK(d.frames[0].fifo_tam == 5 && d.frames[1].fifo_tam == 5 && d.frames[2].fifo_tam == 0);
        dff_cerrar(&d);
    }
    free(o.b);

    /* E/S: /dev/full (si existe) acepta el fopen y falla al escribir */
    full = fopen("/dev/full", "wb");
    if (full != NULL) {
        int rc;
        fclose(full);
        w = dffw_abrir("/dev/full", NULL, err, sizeof err);
        if (w != NULL) { /* la cabecera cabe en el búfer de stdio: el fallo sale en el estado (1 MiB) o al cerrar */
            rc = dffw_frame(w, NULL, 0, &vista, 1);
            CHECK(rc == DFFW_ERR_ES || rc == 0);
            if (rc == DFFW_ERR_ES) CHECK(strstr(dffw_error(w), "escritura") != NULL);
            CHECK(dffw_cerrar(w, NULL) == DFFW_ERR_ES);
        }
    }
}

/* copias del EFB: su destino no se graba (sombra), salvo que la CPU lo cambie después; sin copia, sí */
static void dibujo_con_copia(Fifo* o, int copia) {
    fbp(o, 0x00, 0), fbp(o, 0x28, 0x40u), fbp(o, 0x80, 0), fbp(o, 0x88, 63u | (63u << 10) | (4u << 20)), fbp(o, 0x94, COPIA_A >> 5);
    fbp(o, 0x8C, 0);
    if (copia) fbp(o, 0x49, 0), fbp(o, 0x4A, 63u | (63u << 10)), fbp(o, 0x4B, COPIA_A >> 5), fbp(o, 0x4D, 16), fbp(o, 0x52, 8u << 3);
    fcp(o, 0x50, 1u << 9), fcp(o, 0x60, 0), fcp(o, 0x70, 1u | (4u << 1));
    f8(o, 0x90), f16(o, 3);
    {
        int i;
        for (i = 0; i < 9; i++) f32(o, 0x3F800000u);
    }
}
static uint32_t act_en(const Dff* d, uint32_t f, uint32_t dir, uint8_t tipo) {
    uint32_t k, n = 0;
    for (k = 0; k < d->frames[f].n_act; k++) n += d->frames[f].act[k].dir == dir && d->frames[f].act[k].tipo == tipo;
    return n;
}
static void prueba_copia_efb(void) {
    Fifo o = {NULL, 0, 0};
    DffEscritor* w;
    Dff d;
    char err[128];
    memset(ram + COPIA_A, 0xAB, 8192);
    w = dffw_abrir(RUTA, NULL, err, sizeof err);
    if (w == NULL) {
        CHECK(0);
        return;
    }
    dibujo_con_copia(&o, 1); /* frame 0: copia y dibujo que la lee: nada */
    CHECK(dffw_frame(w, o.b, o.n, &vista, 1) == 0);
    o.n = 0;
    dibujo_con_copia(&o, 0); /* frame 1: la CPU cambia el destino (sin copia): se graba */
    memset(ram + COPIA_A, 0xCD, 8192);
    CHECK(dffw_frame(w, o.b, o.n, &vista, 1) == 0);
    o.n = 0;
    dibujo_con_copia(&o, 0); /* frame 2: igual que en el 1: nada */
    CHECK(dffw_frame(w, o.b, o.n, &vista, 1) == 0);
    o.n = 0;
    dibujo_con_copia(&o, 1); /* frame 3: copia otra vez y el destino vuelve a 0xAB en la RAM del port: nada */
    memset(ram + COPIA_A, 0xAB, 8192);
    CHECK(dffw_frame(w, o.b, o.n, &vista, 1) == 0);
    CHECK(dffw_cerrar(w, NULL) == 0);
    CHECK(dff_abrir(&d, RUTA) == DFF_OK && d.n_frames == 4);
    if (d.n_frames == 4) {
        CHECK(act_en(&d, 0, COPIA_A, DFF_ACT_TEXTURA) == 0);
        CHECK(act_en(&d, 1, COPIA_A, DFF_ACT_TEXTURA) == 1);
        CHECK(act_en(&d, 2, COPIA_A, DFF_ACT_TEXTURA) == 0);
        CHECK(act_en(&d, 3, COPIA_A, DFF_ACT_TEXTURA) == 0);
    }
    dff_cerrar(&d);
    /* control: sin copia, la textura de 0xAB se graba en el primer frame */
    o.n = 0;
    dibujo_con_copia(&o, 0);
    w = dffw_abrir(RUTA, NULL, err, sizeof err);
    if (w != NULL) {
        CHECK(dffw_frame(w, o.b, o.n, &vista, 1) == 0);
        CHECK(dffw_cerrar(w, NULL) == 0);
        CHECK(dff_abrir(&d, RUTA) == DFF_OK && d.n_frames == 1);
        if (d.n_frames == 1) CHECK(act_en(&d, 0, COPIA_A, DFF_ACT_TEXTURA) == 1 && d.frames[0].act[0].tam == 8192u);
        dff_cerrar(&d);
    }
    memset(ram + COPIA_A, 0, 8192);
    free(o.b);
}

/* RKO (06/11/26 11:10) — T7.17 (B): copias del EFB hechas antes del rango y el prólogo (DFFW_PROLOGO). Los BP 0x52 de un frame del
 * fichero, en orden (n como mucho 8) */
static uint32_t bp52(const Dff* d, uint32_t f, uint32_t* v, uint32_t cap) {
    uint32_t i, n = 0;
    const uint8_t* q = d->frames[f].fifo;
    for (i = 0; i + 5u <= d->frames[f].fifo_tam; i++)
        if (q[i] == 0x61 && q[i + 1] == 0x52) {
            if (n < cap) v[n] = (uint32_t)q[i + 2] << 16 | (uint32_t)q[i + 3] << 8 | q[i + 4];
            n++;
        }
    return n;
}
/* tres frames: el 0 copia a COPIA_A y la lee, el 1 y el 2 solo la leen; cada uno acaba en la copia al XFB. g0: cómo se pasa el
 * 0 (0, no se graba; DFFW_PROLOGO); cpu: la CPU reescribe COPIA_A antes del 1 */
static void prologo_caso(int g0, int cpu, DffwEstad* est, Dff* d, int* ok) {
    Fifo o = {NULL, 0, 0};
    DffEscritor* w;
    char err[128];
    int i;
    *ok = 0;
    memset(ram + COPIA_A, 0, 8192); /* la RAM del port: la copia no está */
    w = dffw_abrir(RUTA, NULL, err, sizeof err);
    if (w == NULL) {
        CHECK(0);
        return;
    }
    for (i = 0; i < 3; i++) {
        o.n = 0;
        dibujo_con_copia(&o, i == 0);
        fxfb(&o);
        if (i == 1 && cpu) memset(ram + COPIA_A, 0xEE, 8192);
        CHECK(dffw_frame(w, o.b, o.n, &vista, i == 0 ? g0 : 1) == 0);
    }
    CHECK(dffw_cerrar(w, est) == 0);
    *ok = dff_abrir(d, RUTA) == DFF_OK;
    CHECK(*ok);
    memset(ram + COPIA_A, 0, 8192);
    free(o.b);
}
static void prueba_prologo(void) {
    DffwEstad e;
    Dff d;
    uint32_t v[8];
    int ok;
    /* sin prólogo: la copia del frame 0 no está en el .dff; las dos lecturas se cuentan, a 1 frame */
    prologo_caso(0, 0, &e, &d, &ok);
    if (ok) {
        CHECK(d.n_frames == 2 && e.frames_grabados == 2 && e.frames_prologo == 0);
        CHECK(e.lect_copia_previa == 2 && e.copia_previa_dist == 1 && e.lect_copia_prologo == 0);
        CHECK(act_en(&d, 0, COPIA_A, DFF_ACT_TEXTURA) == 0); /* RAM a cero: nada que grabar */
        dff_cerrar(&d);
    }
    /* con el frame 0 de prólogo: dentro del primero, con su copia a textura y su copia de pantalla convertida (bit 14 fuera, borrado
     * y pinza como estaban, RGB565, bit 16 y la marca DFF_BP52_PROLOGO) delante de la de verdad; ninguna lectura sin copia; la
     * numeración no se mueve */
    prologo_caso(DFFW_PROLOGO, 0, &e, &d, &ok);
    if (ok) {
        CHECK(d.n_frames == 2 && e.frames_grabados == 2 && e.frames_prologo == 1);
        CHECK(e.lect_copia_previa == 0 && e.copia_previa_dist == 0);
        CHECK(d.n_frames == 2 && bp52(&d, 0, v, 8) == 3 && v[0] == (8u << 3) && v[1] == (0x010843u | DFF_BP52_PROLOGO) && v[2] == 0x4803u);
        CHECK(d.n_frames == 2 && bp52(&d, 1, v, 8) == 1 && v[0] == 0x4803u);
        dff_cerrar(&d);
    }
    /* la CPU reescribe el destino antes del frame 1: ya no es la copia (se graba como textura de la RAM y no se cuenta) */
    prologo_caso(0, 1, &e, &d, &ok);
    if (ok) {
        CHECK(e.lect_copia_previa == 0 && act_en(&d, 0, COPIA_A, DFF_ACT_TEXTURA) == 1);
        dff_cerrar(&d);
    }
    /* un prólogo sin frame detrás sale como un frame al cerrar */
    {
        Fifo o = {NULL, 0, 0};
        char err[128];
        DffEscritor* w = dffw_abrir(RUTA, NULL, err, sizeof err);
        if (w != NULL) {
            dibujo_con_copia(&o, 1);
            fxfb(&o);
            CHECK(dffw_frame(w, o.b, o.n, &vista, DFFW_PROLOGO) == 0);
            CHECK(dffw_cerrar(w, &e) == 0);
            CHECK(e.frames_prologo == 1 && e.frames_grabados == 1);
            CHECK(dff_abrir(&d, RUTA) == DFF_OK && d.n_frames == 1);
            if (d.n_frames == 1) CHECK(bp52(&d, 0, v, 8) == 2 && v[1] == (0x010843u | DFF_BP52_PROLOGO));
            dff_cerrar(&d);
        } else {
            CHECK(0);
        }
        free(o.b);
    }
}

/* fifoStart/fifoEnd: la FIFO del juego (0x012035A0-0x01283580) salvo que la grabación lea algo dentro; un XFB que acaba justo en
 * 0x012035A0 (el segundo XFB del juego) no cuenta */
static void prueba_zona_fifo(void) {
    Fifo o = {NULL, 0, 0};
    DffEscritor* w;
    Dff d;
    char err[128];
    int caso;
    for (caso = 0; caso < 2; caso++) {
        o.n = 0;
        /* XFB de 640×480 en 0x0116D5A0 (1280 bytes por fila: acaba en 0x012035A0) */
        fbp(&o, 0x49, 0), fbp(&o, 0x4A, 639u | (479u << 10)), fbp(&o, 0x4B, 0x0116D5A0u >> 5), fbp(&o, 0x4D, 40), fbp(&o, 0x4E, 256);
        fbp(&o, 0x52, 0x4803);
        if (caso == 1) { /* una textura dentro de la zona */
            fbp(&o, 0x00, 0), fbp(&o, 0x28, 0x40u), fbp(&o, 0x80, 0), fbp(&o, 0x88, 7u | (7u << 10) | (1u << 20)), fbp(&o, 0x8C, 0);
            fbp(&o, 0x94, 0x01240000u >> 5), fcp(&o, 0x50, 1u << 9), fcp(&o, 0x60, 0), fcp(&o, 0x70, 1u | (4u << 1));
            f8(&o, 0x90), f16(&o, 3);
            {
                int i;
                for (i = 0; i < 9; i++) f32(&o, 0);
            }
        }
        w = dffw_abrir(RUTA, NULL, err, sizeof err);
        if (w == NULL) {
            CHECK(0);
            break;
        }
        CHECK(dffw_frame(w, o.b, o.n, &vista, 1) == 0);
        CHECK(dffw_cerrar(w, NULL) == 0);
        CHECK(dff_abrir(&d, RUTA) == DFF_OK && d.n_frames == 1);
        if (d.n_frames == 1) {
            if (caso == 0) CHECK(d.frames[0].fifo_ini == 0x012035A0u && d.frames[0].fifo_fin == 0x01283580u);
            else CHECK(d.frames[0].fifo_ini == 0x01780000u && d.frames[0].fifo_fin == 0x017FFFE0u);
        }
        dff_cerrar(&d);
    }
    free(o.b);
}

/* ---- fuzz ---- */
#define FZ 0x00100000u /* zona de datos del fuzz: [FZ, FZ + 256 KiB) */
static void fz_orden(Fifo* o, int con_dl) {
    uint32_t t = azar() % 12u, i;
    switch (t) {
    case 0: { /* BP al azar, salvo la copia del EFB (su destino no se graba: la ida y vuelta no lo vería igual) */
        uint32_t reg = azar() & 0xFFu;
        fbp(o, reg == 0x52 ? 0x53 : reg, azar());
        break;
    }
    case 1: { /* formato: VCD y un VAT con formatos válidos */
        uint32_t lo = 0, hi = 0, vat = azar() & 7u;
        lo |= azar() & 1u;
        lo |= (azar() % 4u) << 9, lo |= (azar() % 4u) << 11, lo |= (azar() % 4u) << 13, lo |= (azar() % 4u) << 15;
        hi |= azar() % 4u, hi |= (azar() % 4u) << 2;
        if (((lo >> 9) & 3u) == 0) lo |= 1u << 9;
        fcp(o, 0x50, lo), fcp(o, 0x60, hi);
        fcp(o, 0x70 + vat, (azar() & 1u) | ((azar() % 5u) << 1) | ((azar() & 1u) << 9) | ((azar() % 5u) << 10) | ((azar() & 1u) << 13) |
                               ((azar() % 6u) << 14) | ((azar() & 1u) << 17) | ((azar() % 6u) << 18) | ((azar() & 1u) << 21) |
                               ((azar() % 5u) << 22) | ((azar() & 1u) << 31));
        fcp(o, 0x80 + vat, (azar() & 1u) | ((azar() % 5u) << 1));
        break;
    }
    case 2: fcp(o, 0xA0 + (azar() & 15u), FZ + (azar() & 0xFFE0u)), fcp(o, 0xB0 + (azar() & 15u), azar() % 64u); break;
    case 3: {
        uint32_t w[16], n = 1u + azar() % 16u;
        for (i = 0; i < n; i++) w[i] = azar();
        fxf(o, (azar() & 1u) ? azar() % 0x600u : 0x1000u + azar() % 0x50u, n, w);
        break;
    }
    case 4: findx(o, azar() & 3u, azar() % 200u, 1u + azar() % 16u, azar() % 0x600u); break;
    case 5: case 6: case 7: break; /* los dibujos, en fz_dibujo (necesitan el registro) */
    case 8: fbp(o, 0x64, (FZ + (azar() & 0x3FFE0u)) >> 5), fbp(o, 0x65, (azar() & 0x3FFu) | ((azar() % 32u) << 10)); break;
    case 9: { /* textura del mapa m en la zona, con mip a veces, y la TEV que la usa */
        uint32_t m = azar() & 7u, b = m < 4 ? 0x80u + m : 0xA0u + m - 4u;
        fbp(o, b, (azar() & 1u) ? 6u << 5 : 0), fbp(o, b + 4, (azar() % 0x60u) << 8);
        fbp(o, b + 8, (azar() % 64u) | ((azar() % 64u) << 10) | ((azar() & 15u) << 20));
        fbp(o, b + 0x14, (FZ + 0x10000u + (azar() & 0xFFE0u)) >> 5), fbp(o, b + 0xC, (azar() % 8u) ? 0 : 1u << 21);
        fbp(o, b + 0x18, (azar() & 0x3FFu) | ((azar() % 4u) << 10));
        fbp(o, 0x28 + (azar() & 7u), (azar() & 0x7Fu) | ((azar() & 0x7Fu) << 12)), fbp(o, 0x00, (azar() & 15u) << 10);
        break;
    }
    case 10:
        if (con_dl) fcall(o, FZ + 0x30000u + 32u * (azar() % 4u), 32u * (1u + azar() % 3u));
        break;
    default: f8(o, (azar() & 1u) ? 0x00 : 0x48); break;
    }
}
/* añade un dibujo válido con el formato del registro r */
static void fz_dibujo(Fifo* o, const GxRegFile* r) {
    GxVtxAttr at[GXDEC_NATTR];
    uint32_t vat = azar() & 7u, vsz = gxdec_vtx(r, vat, at), n = azar() % 7u, v, i;
    f8(o, 0x80 | ((azar() % 8u) << 3) | vat), f16(o, n);
    for (v = 0; v < n; v++) {
        uint32_t ini = o->n;
        for (i = 0; i < vsz; i++) f8(o, azar() % 200u);
        for (i = 0; i < GXDEC_NATTR; i++)
            if (at[i].tipo == 3) {
                uint32_t j;
                for (j = 0; j < (at[i].nbt3 ? 3u : 1u); j++) {
                    uint32_t x = (azar() % 16u) ? azar() % 200u : 0xFFFFu;
                    o->b[ini + at[i].desp + 2u * j] = (uint8_t)(x >> 8), o->b[ini + at[i].desp + 2u * j + 1u] = (uint8_t)x;
                }
            } else if (at[i].tipo == 2 && !(azar() % 16u)) {
                o->b[ini + at[i].desp] = 0xFF;
            }
    }
}
/* un frame al azar que gxdec acepta: cada orden se prueba sobre una copia del registro y se quita si falla */
static void fz_frame(Fifo* o, GxDec* sim, int con_dl) {
    uint32_t k, n = 5u + azar() % 40u;
    for (k = 0; k < n; k++) {
        uint32_t ini = o->n;
        GxDec prueba = *sim;
        if (azar() % 3u == 0) fz_dibujo(o, &sim->r);
        else fz_orden(o, con_dl);
        if (o->n == ini) continue;
        if (gxdec_run(&prueba, o->b + ini, o->n - ini, NULL, NULL) != GXDEC_OK) o->n = ini;
        else *sim = prueba;
    }
    fxfb(o);
    gxdec_run(sim, o->b + o->n - 30u, 30u, NULL, NULL);
}
static void fz_dl_zona(void) { /* 4 DL de 96 bytes en FZ + 0x30000 (sin CALL_DL dentro) */
    uint32_t i;
    for (i = 0; i < 4u * 96u; i++) ram[FZ + 0x30000u + i] = 0;
    for (i = 0; i < 4; i++) {
        uint32_t p = FZ + 0x30000u + 32u * i;
        ram[p] = 0x61, ram[p + 1] = (uint8_t)(0x40 + i), ram[p + 2] = 0, ram[p + 3] = 0, ram[p + 4] = (uint8_t)i;
    }
}

static void prueba_fuzz(void) {
    uint32_t it, ok = 0, total = 0;
    for (it = 0; it < 40; it++) {
        Esc e;
        GxDec* sim = (GxDec*)malloc(sizeof *sim);
        DffwOpciones op;
        Dff d;
        uint32_t f, nf = 2u + azar() % 4u, ngrab = 1u + azar() % (nf - 1u), i;
        int rcf, dl = (it & 3u) != 3u;
        if (sim == NULL) abort();
        memset(&e, 0, sizeof e);
        memset(ram + LO, 0, HI - LO);
        for (i = 0; i < 0x30000u; i++) ram[FZ + i] = (uint8_t)azar();
        fz_dl_zona();
        gxdec_iniciar(sim, &vista);
        for (f = 0; f < nf; f++) {
            fz_frame(&e.fifo[f], sim, 1);
            if (f > 0) /* la memoria cambia, a veces vuelve a lo de dos frames antes */
                for (i = 0; i < 64; i++) ram[FZ + (azar() % 0x30000u)] = (uint8_t)azar();
            if (f >= 2 && (azar() & 1u)) memcpy(ram + LO, e.ram[f - 2], HI - LO);
            esc_frame(&e, f >= nf - ngrab);
        }
        dffw_opciones_defecto(&op);
        op.dl_en_linea = dl;
        op.con_tmem = (int)(azar() & 1u);
        total++;
        if (esc_grabar(&e, &op, NULL, &rcf) == 0 && rcf == 0 && dff_abrir(&d, RUTA) == DFF_OK) {
            char que[64];
            snprintf(que, sizeof que, "fuzz %lu", (unsigned long)it);
            if (d.n_frames == ngrab && ida_vuelta(&e, &d, dl, que)) ok++;
            dff_cerrar(&d);
        } else {
            fprintf(stderr, "FALLO fuzz %lu: rc %d\n", (unsigned long)it, rcf), fallos++;
        }
        esc_liberar(&e);
        free(sim);
    }
    CHECK(ok == total);
    printf("test_dffw: fuzz de ida y vuelta: %lu/%lu\n", (unsigned long)ok, (unsigned long)total);

    /* mutaciones: bytes al azar en una FIFO válida; el escritor no se rompe y el fichero siempre se lee */
    {
        Esc e;
        uint32_t m, leidos = 0, conerr = 0;
        escenario(&e);
        for (m = 0; m < 60; m++) {
            Esc x;
            uint32_t f, k;
            int rcf;
            Dff d;
            memset(&x, 0, sizeof x);
            for (f = 0; f < e.n; f++) {
                x.fifo[f].n = x.fifo[f].cap = e.fifo[f].n;
                x.fifo[f].b = (uint8_t*)malloc(e.fifo[f].n ? e.fifo[f].n : 1u);
                if (x.fifo[f].b == NULL) abort();
                memcpy(x.fifo[f].b, e.fifo[f].b, e.fifo[f].n);
                for (k = 0; k < 1u + azar() % 4u && e.fifo[f].n; k++) x.fifo[f].b[azar() % e.fifo[f].n] = (uint8_t)azar();
                if (azar() % 4u == 0) x.fifo[f].n = azar() % (e.fifo[f].n + 1u);
                x.ram[f] = (uint8_t*)malloc(HI - LO);
                if (x.ram[f] == NULL) abort();
                memcpy(x.ram[f], e.ram[f], HI - LO);
                x.grabar[f] = e.grabar[f];
            }
            x.n = e.n;
            CHECK(esc_grabar(&x, NULL, NULL, &rcf) == 0);
            conerr += rcf != 0;
            if (dff_abrir(&d, RUTA) == DFF_OK && d.n_frames == 4) leidos++;
            dff_cerrar(&d);
            esc_liberar(&x);
        }
        CHECK(leidos == 60);
        printf("test_dffw: mutaciones: %lu/60 ficheros válidos (%lu con error de gxdec)\n", (unsigned long)leidos,
               (unsigned long)conerr);
        esc_liberar(&e);
    }
}

int main(int argc, char** argv) {
    if (argc > 1) {
        int n = snprintf(ruta_tmp, sizeof ruta_tmp, "%s/test_dffw.tmp.dff", argv[1]);
        if (n < 0 || (size_t)n >= sizeof ruta_tmp) return 2;
    }
    ram = (uint8_t*)calloc(DFF_RAM_TAM, 1);
    if (ram == NULL) return 2;
    vista.base = ram;
    vista.size = DFF_RAM_TAM;
    prueba_principal(1);
    prueba_principal(0);
    prueba_version5();
    prueba_cero();
    prueba_errores();
    prueba_copia_efb();
    prueba_prologo(); /* RKO (06/11/26 11:10) — T7.17 (B) */
    prueba_zona_fifo();
    prueba_fuzz();
    free(ram);
    if (fallos) {
        fprintf(stderr, "test_dffw: %d fallos\n", fallos);
        return 1;
    }
    puts("test_dffw: ok");
    return 0;
}
