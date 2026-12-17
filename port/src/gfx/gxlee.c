/* RKO (04/12/26 14:39) — T9.13b-1 (B): gxlee y GxComprobar (contrato en gxlee.h). Los rangos salen de la misma lógica que el trazador del estudio de M1
 * (build/t913b/b/m1/m1_traza.c) y que el grabador de .dff (dff_escritor.c), salvo que los arrays van del índice MÍNIMO al máximo (lo que
 * lee gxpaq), no desde 0. */
#include "gxlee.h"
#include "gxtex.h" /* RKO (04/12/26 15:55) — T9.13b-1 (R): gxtex_mapas_usados */

#include <stdlib.h>
#include <string.h>

typedef struct {
    GxLeeCb cb;
    void* ud;
    const GxMemView* mem;
} Lee;

static void usar(Lee* l, uint32_t dir, uint32_t tam, unsigned tipo) {
    uint32_t f = dir & 0x3FFFFFFFu;
    if (tam == 0) return;
    l->cb(l->ud, f, tam, tipo);
}

static const uint8_t TAM_COMP[8] = {1, 1, 2, 2, 4, 4, 4, 4};
static const uint8_t TAM_COLOR[8] = {2, 3, 4, 2, 3, 4, 4, 4};
static uint32_t tam_directo(unsigned i, unsigned cnt, unsigned fmt) {
    if (i == GXDEC_ATTR_POS) return (cnt ? 3u : 2u) * TAM_COMP[fmt & 7u];
    if (i == GXDEC_ATTR_NRM) return (cnt ? 9u : 3u) * TAM_COMP[fmt & 7u];
    if (i == GXDEC_ATTR_CLR0 || i == GXDEC_ATTR_CLR1) return TAM_COLOR[fmt & 7u];
    return (cnt ? 2u : 1u) * TAM_COMP[fmt & 7u];
}
static uint32_t be16(const uint8_t* p) { return ((uint32_t)p[0] << 8) | (uint32_t)p[1]; }
/* RKO (04/12/26 15:52) — T9.13b-1 (R): SIN saltar los índices 0xFF/0xFFFF: gxpaq los lee como cualquier otro (gxpaq.c, elem y K_NBT3: base +
 * idx·paso) y su caché valida del idx_min al idx_max de gxdec, que también los cuenta; el trazador de M1 y dff_escritor.c los saltan
 * (Dolphin no lee el vértice), pero aquí manda lo que LEE el lado de GX del port: si no, COMPROBAR no vería un cambio que sí cambia la salida */
static void componente(Lee* l, const GxRegFile* r, const GxCmd* c, unsigned array, uint32_t desp, uint32_t isz, uint32_t comp, uint32_t extra) {
    uint32_t mn = 0xFFFFFFFFu, mx = 0, k, hay = 0, paso;
    for (k = 0; k < c->nvtx; k++) {
        const uint8_t* q = c->vtx + (size_t)k * c->vsz + desp;
        uint32_t idx = isz == 1u ? q[0] : be16(q);
        hay = 1;
        if (idx > mx) mx = idx;
        if (idx < mn) mn = idx;
    }
    if (!hay) return;
    paso = r->cp[0xB0 + array] & 0xFFu;
    usar(l, (r->cp[0xA0 + array] & 0x03FFFFFFu) + extra + paso * mn, paso * (mx - mn) + comp, GXLEE_VTX);
}
static const uint8_t TEX_NIB[16] = {1, 2, 2, 4, 4, 4, 8, 1, 1, 2, 4, 1, 1, 1, 1, 4};
static const uint8_t TEX_BW[16] = {8, 8, 8, 4, 4, 4, 4, 8, 8, 8, 4, 8, 8, 8, 8, 16};
static const uint8_t TEX_BH[16] = {8, 4, 4, 4, 4, 4, 4, 4, 8, 4, 4, 4, 4, 4, 8, 1};
static uint32_t redondear(uint32_t v, uint32_t a) { return (v + a - 1u) / a * a; }
static uint32_t tam_nivel(uint32_t fmt, uint32_t ancho, uint32_t alto) {
    return redondear(ancho, TEX_BW[fmt]) * redondear(alto, TEX_BH[fmt]) * TEX_NIB[fmt] / 2u;
}
static uint32_t log2_ent(uint32_t v) {
    uint32_t n = 0;
    while (v >>= 1) n++;
    return n;
}
static void textura(Lee* l, const GxRegFile* r, unsigned m) {
    uint32_t b = m < 4u ? 0x80u + m : 0xA0u + (m - 4u);
    uint32_t mode0 = r->bp[b], mode1 = r->bp[b + 4u], img0 = r->bp[b + 8u], img1 = r->bp[b + 0xCu], img3 = r->bp[b + 0x14u];
    uint32_t fmt = (img0 >> 20) & 0xFu, ancho = (img0 & 0x3FFu) + 1u, alto = ((img0 >> 10) & 0x3FFu) + 1u;
    uint32_t dir = (img3 & 0xFFFFFFu) << 5, f = dir & 0x3FFFFFFFu, resto, tam, total, mem = l->mem->size;
    if ((img1 >> 21) & 1u) return; /* precargada en la TMEM: la lee la precarga (BP 0x63) */
    tam = tam_nivel(fmt, ancho, alto);
    if (f >= mem || tam > mem - f) {
        usar(l, f, tam, GXLEE_TEX); /* fuera: lo cuenta quien recibe */
        return;
    }
    total = tam;
    resto = mem - f - tam;
    if ((mode0 >> 5) & 3u) { /* con mips: hasta max_lod y el nivel 1×1 (como gxestado_tex_desc) */
        uint32_t crudo = (((mode1 >> 8) & 0xFFu) + 0xFu) / 0x10u, lim = log2_ent(ancho > alto ? ancho : alto) + 1u, k;
        if (crudo + 1u < lim) lim = crudo + 1u;
        for (k = 1; k < lim; k++) {
            uint32_t mw = ancho >> k, mh = alto >> k, t = tam_nivel(fmt, mw ? mw : 1u, mh ? mh : 1u);
            if (t > resto) break;
            total += t, resto -= t;
        }
    }
    usar(l, dir, total, GXLEE_TEX);
}
/* RKO (04/12/26 15:55) — T9.13b-1 (R): los mapas, los de gxtex_mapas_usados (gxtex.c: TODAS las etapas indirectas encendidas, las use o no una
 * etapa del TEV): son los que convierte gxtex en el gancho de gxpaq (bg_cb_tex/vis_tex). Antes, solo las indirectas que usaba alguna etapa del
 * TEV con matriz o bias: un mapa indirecto encendido y sin usar lo leía gxtex y no estaba en la foto de COMPROBAR */
static void texturas(Lee* l, const GxRegFile* r) {
    const unsigned usadas = gxtex_mapas_usados(r);
    unsigned i;
    for (i = 0; i < 8; i++)
        if (usadas & (1u << i)) textura(l, r, i);
}
static void dibujo(Lee* l, const GxRegFile* r, const GxCmd* c) {
    GxVtxAttr at[GXDEC_NATTR];
    unsigned i;
    gxdec_vtx(r, c->vat, at);
    for (i = GXDEC_ATTR_POS; i < GXDEC_NATTR; i++) {
        const GxVtxAttr* x = &at[i];
        uint32_t isz;
        if (x->tipo < 2) continue;
        isz = x->tipo == 2 ? 1u : 2u;
        if (x->nbt3) {
            uint32_t e = 3u * TAM_COMP[x->fmt & 7u];
            componente(l, r, c, x->array, x->desp, isz, e, 0);
            componente(l, r, c, x->array, x->desp + isz, isz, e, e);
            componente(l, r, c, x->array, x->desp + 2u * isz, isz, e, 2u * e);
        } else {
            componente(l, r, c, x->array, x->desp, isz, tam_directo(i, x->cnt, x->fmt), 0);
        }
    }
    if (c->nvtx > 0) texturas(l, r);
}
static int visitar(void* ud, const GxRegFile* r, const GxCmd* c) {
    Lee* l = (Lee*)ud;
    switch (c->tipo) {
    case GXDEC_CALL_DL: usar(l, c->dl_dir, c->dl_tam, GXLEE_DL); break;
    case GXDEC_XF_INDX:
        usar(l, (r->cp[0xAC + c->indx] & 0x03FFFFFFu) + (r->cp[0xBC + c->indx] & 0xFFu) * c->indice, 4u * c->xf_n, GXLEE_XF);
        break;
    case GXDEC_DIBUJO: dibujo(l, r, c); break;
    case GXDEC_BP:
        if (c->reg == 0x65) {
            uint32_t v = r->bp[0x65];
            usar(l, (r->bp[0x64] << 5) & 0x01FFFFFFu, ((v >> 10) & 0x7FFu) * 32u, GXLEE_TLUT);
        } else if (c->reg == 0x63 && r->bp[0x63] != 0) {
            uint32_t cuenta = r->bp[0x63] & 0x7FFFu;
            usar(l, r->bp[0x60] << 5, cuenta * ((((r->bp[0x63] >> 15) & 3u) == 3u) ? 64u : 32u), GXLEE_TLUT);
        }
        break;
    default: break;
    }
    return 0;
}

int gxlee_frame(GxRegFile* r, const uint8_t* fifo, uint32_t len, const GxMemView* mem, GxLeeCb cb, void* ud) {
    GxDec d;
    Lee l;
    int rc;
    l.cb = cb, l.ud = ud, l.mem = mem;
    gxdec_iniciar(&d, mem);
    d.r = *r;
    rc = gxdec_run(&d, fifo, len, visitar, &l);
    *r = d.r;
    return rc;
}

/* ---- GxComprobar ---- */
typedef struct {
    uint32_t ini, fin; /* [ini, fin) */
    uint8_t tipo;
} Rango;

static int cmp_rango(const void* a, const void* b) {
    const Rango *x = (const Rango*)a, *y = (const Rango*)b;
    return x->ini < y->ini ? -1 : x->ini > y->ini;
}
static void apuntar(void* ud, uint32_t fis, uint32_t tam, unsigned tipo) {
    GxComprobar* c = (GxComprobar*)ud;
    Rango* v;
    if (fis >= c->mem->size || tam > c->mem->size - fis) {
        c->fuera++;
        return;
    }
    if (c->n_crudo == c->cap_crudo) {
        uint32_t nc = c->cap_crudo ? 2u * c->cap_crudo : 4096u;
        void* q = realloc(c->crudo, (size_t)nc * sizeof(Rango));
        if (q == NULL) {
            c->rc = -1;
            return;
        }
        c->crudo = q, c->cap_crudo = nc;
    }
    v = (Rango*)c->crudo + c->n_crudo++;
    v->ini = fis, v->fin = fis + tam, v->tipo = (uint8_t)tipo;
}

void gxcomprobar_iniciar(GxComprobar* c, const GxMemView* mem, const GxRegFile* r_ini) {
    memset(c, 0, sizeof *c);
    c->mem = mem;
    if (r_ini) c->r = *r_ini;
}

int gxcomprobar_foto(GxComprobar* c, const uint8_t* fifo, uint32_t len) {
    Rango* v;
    uint32_t i, n = 0, nb = 0;
    c->n_crudo = 0, c->n = 0, c->n_bytes = 0, c->fuera = 0, c->rc = 0;
    {
        int rc = gxlee_frame(&c->r, fifo, len, c->mem, apuntar, c);
        if (c->rc < 0) return -1;
        c->rc = rc;
    }
    v = (Rango*)c->crudo;
    if (c->n_crudo > 1) qsort(v, c->n_crudo, sizeof *v, cmp_rango);
    for (i = 0; i < c->n_crudo; i++) /* juntar los solapados y los seguidos (en el sitio) */
        if (n > 0 && v[i].ini <= v[n - 1].fin) {
            if (v[i].fin > v[n - 1].fin) v[n - 1].fin = v[i].fin;
            v[n - 1].tipo |= v[i].tipo;
        } else {
            v[n++] = v[i];
        }
    if (n > c->cap) {
        uint32_t *a = (uint32_t*)realloc(c->ini, (size_t)n * 4u), *b = a ? (uint32_t*)realloc(c->tam, (size_t)n * 4u) : NULL;
        uint8_t* t = b ? (uint8_t*)realloc(c->tipo, n) : NULL;
        if (a) c->ini = a;
        if (b) c->tam = b;
        if (t == NULL) return -1;
        c->tipo = t, c->cap = n;
    }
    for (i = 0; i < n; i++) c->ini[i] = v[i].ini, c->tam[i] = v[i].fin - v[i].ini, c->tipo[i] = v[i].tipo, nb += c->tam[i];
    if (nb > c->cap_bytes) {
        uint8_t* q = (uint8_t*)realloc(c->bytes, nb);
        if (q == NULL) return -1;
        c->bytes = q, c->cap_bytes = nb;
    }
    for (i = 0, nb = 0; i < n; i++) memcpy(c->bytes + nb, c->mem->base + c->ini[i], c->tam[i]), nb += c->tam[i];
    c->n = n, c->n_bytes = nb;
    return 0;
}

uint32_t gxcomprobar_ver(const GxComprobar* c, GxComprobarRes* res) {
    uint32_t i, o = 0, malos = 0;
    GxComprobarRes x;
    memset(&x, 0, sizeof x);
    for (i = 0; i < c->n; o += c->tam[i], i++) {
        const uint8_t *a = c->bytes + o, *b = c->mem->base + c->ini[i];
        uint32_t j, m = 0;
        if (memcmp(a, b, c->tam[i]) == 0) continue;
        for (j = 0; j < c->tam[i]; j++)
            if (a[j] != b[j]) {
                if (!malos && !m) x.primero = c->ini[i] + j;
                m++;
            }
        malos += m, x.rangos++, x.tipos |= c->tipo[i];
    }
    x.bytes = malos;
    if (res) *res = x;
    return malos;
}

void gxcomprobar_cerrar(GxComprobar* c) {
    free(c->ini), free(c->tam), free(c->tipo), free(c->bytes), free(c->crudo);
    memset(c, 0, sizeof *c);
}
