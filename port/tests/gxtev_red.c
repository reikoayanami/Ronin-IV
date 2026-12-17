/* RKO (28/11/26 21:15) — T9.10a (B): gxtev_red, la RED DE LA DESCRIPCIÓN Y EL TEV de T9.10a (build/t910a/REGLAS.md, «Validación»): A (gxtev_describir +
 * gxtev_pixel / gxtev_vertice, de port/src/gfx/gxtev.c) frente a la REFERENCIA INDEPENDIENTE de B desde los registros crudos (gxtev_ref.c), bit a
 * bit, sobre las .dff (no es ctest con ellas: son datos del juego; sale 77 sin .dff) y en modo sintético (sí es ctest).
 *
 *   gxtev_red [--semilla S] [--n N] [--bancos M] [--vmax V] [--difs K] [--lista FICH] FICHERO.dff…      gxtev_red --sintetico N [--semilla S] [--difs K]
 *
 * Con .dff (como gxpaq_red/gxtex_red: registro inicial + FIFO de estado como un frame más; cada frame entero con dff_repro_frame_entero por
 * gxestado_frame con un visitante). En cada BP 0xE0-0xE7 se lleva la sombra de B (propia) y la de A (gxtev_banco_bp): tienen que ser iguales
 * (banco_dif). En cada dibujo con vértices efectivos:
 *  (1) PÍXEL: N entradas al azar (texeles, colores rasterizados, z de 24 bits, x) + 8 de borde (todo 0, todo 255, mezclas, z = 0, z = 0xFFFFFF,
 *      z con b_m − (z >> b_s) = 0) → gxtev_pixel(gxtev_describir(r, banco)) = gxtev_ref_pixel(r, banco), memcmp de GxTevPixSal;
 *      y M bancos MUTADOS (registros s11 al azar con −1024/1023/−1/0 de borde y konst al azar) con 4 entradas cada uno.
 *  (2) VÉRTICE: los vértices reales del dibujo (hasta V; posición, NBT, colores y coordenadas de su VAT; matrices por valor desde XF con
 *      PNMTXIDX/TEXnMTXIDX del vértice o CP 0x30/0x40, como gxpaq_oraculo) → gxtev_vertice = gxtev_ref_vertice, bits de cada float.
 *  (3) LA CLAVE: tabla por gxtev_clave. Misma clave y distinta forma = colisión. Misma forma: el sombreador de X con los valores de Y
 *      ({forma X, val Y}) = ref(registros de Y) con las mismas entradas (clave_dif). Y la de B: misma forma Y mismos val (tabla aparte) ⇒
 *      ref(registros de X) = ref(registros de Y) con las mismas entradas (fv_dif: la normalización se comió algo que cambia el resultado).
 * --sintetico N: N registros al azar con TODO (1-16 etapas, todos los op/COMP/bias/escala/clamp/destino, ksel, swaps, alpha compare, niebla
 *   de todos los tipos con y sin rango, alfa de destino, canales con todas las difusas/atenuaciones y 8 luces, texgens de todos los tipos y
 *   filas con y sin dual tex/normalizar, emboss) y vértices/matrices al azar: A = B en píxeles y vértices; y por cada uno, mutaciones de UNA
 *   palabra (BP, XF o la sombra): si A dice que forma y val no cambian, ref antes = ref después (fv_dif).
 * Salida (stdout, TSV): una línea por .dff y el total; la primera diferencia de cada .dff por stderr (gxtev_texto de A + campos crudos de B
 * + entradas + las dos salidas). Código: 0 todo igual; 1 alguna diferencia; 77 sin .dff. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dff.h"
#include "gxdec.h"
#include "gxestado.h"
#include "gxpaq_oraculo.h"
#include "gxtev.h"
#include "gxtev_ref.h"

/* ---- azar (semilla fija) ---- */
static uint64_t g_s = 0x9E3779B97F4A7C15ull;
static uint32_t az(void) {
    g_s = g_s * 6364136223846793005ull + 1442695040888963407ull;
    return (uint32_t)(g_s >> 33);
}
static uint32_t azn(uint32_t n) { return n ? az() % n : 0; }
static uint8_t azb(void) { /* byte con bordes */
    const uint32_t q = azn(16);
    return q == 0 ? 0 : q == 1 ? 255 : q == 2 ? 128 : q == 3 ? 1 : (uint8_t)az();
}

typedef struct Cuentas {
    uint64_t frames, dibujos, pix, pix_dif, vtx, vtx_dif, claves, colis, clave_cmp, clave_dif, fv, fv_cmp, fv_dif, banco_dif, mut_bancos;
    uint64_t marcas[4], forma_desc;
} Cuentas;
static Cuentas C, T;
static const char* g_dff = "";
static int g_primera;
static int g_max_difs = 1; /* --difs K: cuántas diferencias se vuelcan por .dff */
static unsigned g_n = 16, g_bancos = 2, g_vmax = 1u << 30;

/* ---- la primera diferencia ---- */
static void volcar_dif(const char* que, const GxRegFile* r, const GxTevBanco* k, const GxTevDesc* d, const void* ent, size_t nent, const void* sa,
                       const void* sb, size_t nsal) {
    static char txt[16384];
    size_t i;
    if (g_primera >= g_max_difs) return;
    g_primera++;
    fprintf(stderr, "== %s: primera diferencia (%s) en el dibujo %llu\n", g_dff, que, (unsigned long long)C.dibujos);
    gxtev_texto(d, txt, sizeof txt);
    fprintf(stderr, "-- A (gxtev_texto):\n%s", txt);
    gxtev_ref_texto(r, k, txt, sizeof txt);
    fprintf(stderr, "-- B (crudos): %s\n-- entrada:", txt);
    for (i = 0; i < nent; i++) fprintf(stderr, "%s%02x", i % 32 ? "" : "\n   ", ((const uint8_t*)ent)[i]);
    fprintf(stderr, "\n-- salida A:");
    for (i = 0; i < nsal; i++) fprintf(stderr, " %02x", ((const uint8_t*)sa)[i]);
    fprintf(stderr, "\n-- salida B:");
    for (i = 0; i < nsal; i++) fprintf(stderr, " %02x", ((const uint8_t*)sb)[i]);
    fprintf(stderr, "\n");
    if (nsal == sizeof(GxTevVtxSal)) {
        const float* fa = (const float*)sa;
        const float* fb = (const float*)sb;
        for (i = 0; i < nsal / 4; i++)
            if (memcmp(&fa[i], &fb[i], 4) != 0) fprintf(stderr, "   float %u: A %.9g B %.9g\n", (unsigned)i, fa[i], fb[i]);
    }
}

/* ---- entradas del píxel ---- */
static void pix_azar(GxTevPixEnt* e) {
    unsigned i, j;
    memset(e, 0, sizeof *e);
    for (i = 0; i < GXTEV_NETAPAS; i++)
        for (j = 0; j < 4; j++) e->tex[i][j] = azb();
    for (i = 0; i < 2; i++)
        for (j = 0; j < 4; j++) e->ras[i][j] = azb();
    switch (azn(8)) {
    case 0: e->z = 0; break;
    case 1: e->z = 0xFFFFFFu; break;
    default: e->z = az() & 0xFFFFFFu; break;
    }
    e->x = (int32_t)azn(700) - 30;
}
static void pix_borde(const GxRegFile* r, unsigned b, GxTevPixEnt* e) {
    const unsigned v0 = (b & 1) ? 255 : 0, v1 = (b & 2) ? 255 : 0;
    unsigned i, j;
    memset(e, 0, sizeof *e);
    for (i = 0; i < GXTEV_NETAPAS; i++)
        for (j = 0; j < 4; j++) e->tex[i][j] = (uint8_t)v0;
    for (i = 0; i < 2; i++)
        for (j = 0; j < 4; j++) e->ras[i][j] = (uint8_t)v1;
    e->z = (b & 4) ? 0xFFFFFFu : 0;
    e->x = (b & 4) ? 639 : 0;
    if (b == 7) { /* z con den = 0 en la niebla en perspectiva (si cabe en 24 bits) */
        const uint32_t bm = r->bp[0xEF] & 0xFFFFFFu, bs = r->bp[0xF0] & 31u;
        if (bs < 24 && ((uint64_t)bm << bs) <= 0xFFFFFFu) e->z = bm << bs;
    }
}

/* comparar un píxel: A con d, B desde (r, k) */
static int cmp_pixel(const GxRegFile* r, const GxTevBanco* k, const GxTevDesc* d, const GxTevPixEnt* e) {
    GxTevPixSal a, b;
    memset(&a, 0, sizeof a), memset(&b, 0, sizeof b);
    gxtev_pixel(d, e, &a);
    gxtev_ref_pixel(r, k, e, &b);
    C.pix++;
    if (memcmp(&a, &b, sizeof a) != 0) {
        C.pix_dif++;
        volcar_dif("pixel", r, k, d, e, sizeof *e, &a, &b, sizeof a);
        return 1;
    }
    return 0;
}
static int cmp_vertice(const GxRegFile* r, const GxTevBanco* k, const GxTevDesc* d, const GxTevVtxEnt* e) {
    GxTevVtxSal a, b;
    memset(&a, 0, sizeof a), memset(&b, 0, sizeof b);
    gxtev_vertice(d, e, &a);
    gxtev_ref_vertice(r, k, e, &b);
    C.vtx++;
    if (memcmp(&a, &b, sizeof a) != 0) {
        C.vtx_dif++;
        volcar_dif("vertice", r, k, d, e, sizeof *e, &a, &b, sizeof a);
        return 1;
    }
    return 0;
}

/* ---- la sombra propia de BP 0xE0-0xE7 (B) ---- */
static GxTevBanco g_kb, g_ka;
static void banco_b(GxTevBanco* k, unsigned reg, uint32_t v) {
    const unsigned i = (reg - 0xE0u) / 2u, hi = (reg - 0xE0u) & 1u;
    v &= 0xFFFFFFu;
    if (reg < 0xE0 || reg > 0xE7) return;
    if (v & 0x800000u) {
        if (hi) k->kbg[i] = v; else k->kra[i] = v;
    } else {
        if (hi) k->bg[i] = v; else k->ra[i] = v;
    }
}
static void banco_b_de(GxTevBanco* k, const GxRegFile* r) {
    unsigned j;
    memset(k, 0, sizeof *k);
    for (j = 0xE0; j <= 0xE7; j++) banco_b(k, j, r->bp[j]);
}
static void banco_mutar(GxTevBanco* k) {
    unsigned i;
    for (i = 0; i < 4; i++) {
        uint32_t c[4], q;
        for (q = 0; q < 4; q++) {
            const uint32_t t = azn(8);
            c[q] = (t == 0 ? 0x400u : t == 1 ? 0x3FFu : t == 2 ? 0x7FFu : t == 3 ? 0u : az()) & 0x7FFu;
        }
        k->ra[i] = c[0] | c[1] << 12, k->bg[i] = c[2] | c[3] << 12;
        k->kra[i] = (az() & 0x0FF0FFu) | 0x800000u, k->kbg[i] = (az() & 0x0FF0FFu) | 0x800000u;
    }
}

/* ---- la tabla de claves ---- */
typedef struct Ent {
    uint64_t h;
    int con_val;      /* 0: tabla de claves (forma); 1: tabla de forma + val */
    GxTevDesc d;
    GxRegFile* r;
    GxTevBanco k;
} Ent;
typedef struct Tabla {
    Ent* v;
    uint32_t n, cap;
} Tabla;
static Tabla g_tk, g_tv;
static uint64_t fnv(uint64_t h, const void* p, size_t n) {
    size_t i;
    for (i = 0; i < n; i++) h = (h ^ ((const uint8_t*)p)[i]) * 0x100000001b3ull;
    return h;
}
static Ent* tabla_buscar(Tabla* t, uint64_t h, const GxTevDesc* d, int con_val, int* nueva, int* colis) {
    uint32_t i;
    *nueva = 0, *colis = 0;
    for (i = 0; i < t->n; i++) {
        if (t->v[i].h != h) continue;
        if (!gxtev_forma_igual(&t->v[i].d, d) || (con_val && memcmp(&t->v[i].d.val, &d->val, sizeof d->val) != 0)) {
            *colis = 1;
            continue;
        }
        return &t->v[i];
    }
    if (t->n == t->cap) {
        t->cap = t->cap ? 2 * t->cap : 256;
        t->v = (Ent*)realloc(t->v, t->cap * sizeof *t->v);
    }
    *nueva = 1;
    memset(&t->v[t->n], 0, sizeof t->v[t->n]);
    t->v[t->n].h = h, t->v[t->n].con_val = con_val, t->v[t->n].d = *d;
    return &t->v[t->n++];
}
static void tabla_vaciar(Tabla* t) {
    uint32_t i;
    for (i = 0; i < t->n; i++) free(t->v[i].r);
    t->n = 0;
}

/* ---- el vértice real ---- */
static float bf(uint32_t w) { float f; memcpy(&f, &w, 4); return f; }
static unsigned tam_comp(unsigned fmt) { return fmt <= 1 ? 1u : fmt <= 3 ? 2u : 4u; }
static unsigned tam_color(unsigned fmt) { return (fmt == 0 || fmt == 3) ? 2u : (fmt == 1 || fmt == 4) ? 3u : 4u; }
static const uint8_t* elem(const GxMemView* m, const GxRegFile* r, const uint8_t* vtx, const GxVtxAttr* a, unsigned attr, unsigned parte,
                           uint32_t extra, uint32_t tam) {
    uint32_t idx, arr;
    if (a->tipo == 1) return vtx + a->desp;
    arr = a->array;
    idx = a->tipo == 2 ? vtx[a->desp + parte] : ((uint32_t)vtx[a->desp + 2 * parte] << 8 | vtx[a->desp + 2 * parte + 1]);
    (void)attr;
    return gxdec_host(m, (r->cp[0xA0 + arr] & 0x3FFFFFFFu) + idx * (r->cp[0xB0 + arr] & 0xFFu) + extra, tam);
}
static void vtx_real(const GxMemView* m, const GxRegFile* r, const GxCmd* c, const GxEstOrden* o, uint32_t i, GxTevVtxEnt* v) {
    const uint8_t* vtx = c->vtx + (size_t)i * c->vsz;
    const GxVtxAttr* a = o->at;
    unsigned j, q, pn = r->cp[0x30] & 63u, tm[8];
    memset(v, 0, sizeof *v);
    v->nrm[0] = 1.0f; /* sin normal: (1, 0, 0) como aurora (contrato, AVISOS 21:04) */
    if (a[9].tipo) {
        const unsigned nc = a[9].cnt ? 3u : 2u, cs = tam_comp(a[9].fmt);
        const uint8_t* p = elem(m, r, vtx, &a[9], 9, 0, 0, nc * cs);
        if (p) for (q = 0; q < nc; q++) v->pos[q] = bf(gxor_comp(p + q * cs, a[9].fmt, a[9].frac));
    }
    if (a[10].tipo) {
        const unsigned nc = a[10].cnt ? 9u : 3u, cs = tam_comp(a[10].fmt);
        float n9[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
        if (a[10].nbt3) {
            for (j = 0; j < 3; j++) {
                const uint8_t* p = elem(m, r, vtx, &a[10], 10, j, j * 3u * cs, 3u * cs);
                if (p) for (q = 0; q < 3; q++) n9[3 * j + q] = bf(gxor_comp(p + q * cs, a[10].fmt, a[10].frac));
            }
        } else {
            const uint8_t* p = elem(m, r, vtx, &a[10], 10, 0, 0, nc * cs);
            if (p) for (q = 0; q < nc; q++) n9[q] = bf(gxor_comp(p + q * cs, a[10].fmt, a[10].frac));
        }
        memcpy(v->nrm, n9, 12), memcpy(v->bin, n9 + 3, 12), memcpy(v->tan, n9 + 6, 12);
    }
    for (j = 0; j < 2; j++)
        if (a[11 + j].tipo) {
            const uint8_t* p = elem(m, r, vtx, &a[11 + j], 11 + j, 0, 0, tam_color(a[11 + j].fmt));
            if (p) gxor_color(p, a[11 + j].fmt, v->clr[j]);
        }
    for (j = 0; j < 8; j++)
        if (a[13 + j].tipo) {
            const unsigned nc = a[13 + j].cnt ? 2u : 1u, cs = tam_comp(a[13 + j].fmt);
            const uint8_t* p = elem(m, r, vtx, &a[13 + j], 13 + j, 0, 0, nc * cs);
            if (p) for (q = 0; q < nc; q++) v->tex[j][q] = bf(gxor_comp(p + q * cs, a[13 + j].fmt, a[13 + j].frac));
        }
    for (j = 0; j < 8; j++) tm[j] = j < 4 ? (r->cp[0x30] >> (6 + 6 * j)) & 63u : (r->cp[0x40] >> (6 * (j - 4))) & 63u;
    if (a[0].tipo) pn = vtx[a[0].desp] & 63u;
    for (j = 0; j < 8; j++)
        if (a[1 + j].tipo) tm[j] = vtx[a[1 + j].desp] & 63u;
    for (q = 0; q < 12; q++) v->m_pos[q] = bf(r->xf_mem[4 * pn + q]);
    for (q = 0; q < 9; q++) v->m_nrm[q] = bf(r->xf_mem[0x400 + 3 * (pn & 31u) + q]);
    for (j = 0; j < 8; j++)
        for (q = 0; q < 12; q++) v->m_tex[j][q] = bf(r->xf_mem[(4 * tm[j] + q) % GXDEC_XF_MEM]);
}

/* ---- un dibujo ---- */
static const GxMemView* g_mem;
static void dibujo(const GxRegFile* r, const GxCmd* c, const GxEstOrden* o) {
    static GxTevDesc d, dxy;
    static GxTevPixEnt pe[32];
    unsigned i, np = 0, nueva, colis;
    int nv, cl;
    uint64_t h;
    Ent* x;
    C.dibujos++;
    if (memcmp(&g_ka, &g_kb, sizeof g_ka) != 0) C.banco_dif++;
    memset(&d, 0, sizeof d);
    gxtev_describir(r, &g_ka, &d);
    for (i = 0; i < 4; i++) if (d.marcas >> i & 1u) C.marcas[i]++;
    /* (1) el píxel */
    for (i = 0; i < g_n && np < 32; i++) pix_azar(&pe[np++]);
    for (i = 0; i < 8 && np < 32; i++) pix_borde(r, i, &pe[np++]);
    for (i = 0; i < np; i++) cmp_pixel(r, &g_kb, &d, &pe[i]);
    for (i = 0; i < g_bancos; i++) {
        static GxTevDesc dm;
        GxTevBanco km = g_kb;
        unsigned j;
        banco_mutar(&km);
        memset(&dm, 0, sizeof dm);
        gxtev_describir(r, &km, &dm);
        C.mut_bancos++;
        for (j = 0; j < 4; j++) cmp_pixel(r, &km, &dm, &pe[j]);
    }
    /* (2) el vértice */
    {
        GxTevVtxEnt ve;
        uint32_t n = o->ne < g_vmax ? o->ne : g_vmax;
        for (i = 0; i < n; i++) vtx_real(g_mem, r, c, o, i, &ve), cmp_vertice(r, &g_kb, &d, &ve);
    }
    /* (3) la clave */
    h = gxtev_clave(&d);
    x = tabla_buscar(&g_tk, h, &d, 0, (int*)&nueva, (int*)&colis);
    if (colis) C.colis++;
    if (nueva) {
        C.claves++;
    } else {
        GxTevVtxEnt ve;
        dxy = d, dxy.forma = x->d.forma; /* el sombreador de X con los valores de Y */
        for (i = 0; i < 4; i++) {
            C.clave_cmp++;
            if (cmp_pixel(r, &g_kb, &dxy, &pe[i])) C.clave_dif++;
        }
        if (o->ne > 0) {
            vtx_real(g_mem, r, c, o, 0, &ve);
            C.clave_cmp++;
            if (cmp_vertice(r, &g_kb, &dxy, &ve)) C.clave_dif++;
        }
    }
    h = fnv(fnv(0xcbf29ce484222325ull, &d.forma, sizeof d.forma), &d.val, sizeof d.val);
    x = tabla_buscar(&g_tv, h, &d, 1, (int*)&nueva, (int*)&colis);
    if (nueva) {
        C.fv++;
        x->r = (GxRegFile*)malloc(sizeof *r), *x->r = *r, x->k = g_kb;
    } else {
        GxTevVtxEnt ve;
        for (i = 0; i < 4; i++) {
            GxTevPixSal a, b;
            memset(&a, 0, sizeof a), memset(&b, 0, sizeof b);
            gxtev_ref_pixel(x->r, &x->k, &pe[i], &a);
            gxtev_ref_pixel(r, &g_kb, &pe[i], &b);
            C.fv_cmp++;
            if (memcmp(&a, &b, sizeof a) != 0) C.fv_dif++, volcar_dif("forma+val iguales, ref distinta (pixel)", r, &g_kb, &d, &pe[i], sizeof pe[i], &a, &b, sizeof a);
        }
        if (o->ne > 0) {
            GxTevVtxSal a, b;
            vtx_real(g_mem, r, c, o, 0, &ve);
            memset(&a, 0, sizeof a), memset(&b, 0, sizeof b);
            gxtev_ref_vertice(x->r, &x->k, &ve, &a);
            gxtev_ref_vertice(r, &g_kb, &ve, &b);
            C.fv_cmp++;
            if (memcmp(&a, &b, sizeof a) != 0) C.fv_dif++, volcar_dif("forma+val iguales, ref distinta (vertice)", r, &g_kb, &d, &ve, sizeof ve, &a, &b, sizeof a);
        }
    }
    (void)nv, (void)cl;
}

static int visitar(void* ud, GxEstado* es, const GxRegFile* r, const GxCmd* c, const GxEstOrden* o) {
    (void)ud, (void)es;
    if (c->tipo == GXDEC_BP && c->reg >= 0xE0 && c->reg <= 0xE7) {
        banco_b(&g_kb, c->reg, c->valor);
        gxtev_banco_bp(&g_ka, c->reg, c->valor);
    }
    if (c->tipo == GXDEC_DIBUJO && o->ne > 0) dibujo(r, c, o);
    return 0;
}

static void sumar(Cuentas* t, const Cuentas* c) {
    const uint64_t* a = (const uint64_t*)c;
    uint64_t* b = (uint64_t*)t;
    size_t i;
    for (i = 0; i < sizeof *c / 8; i++) b[i] += a[i];
}
static int escribir(const char* nombre, const Cuentas* c) {
    printf("%s\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu,%llu,%llu,%llu\n", nombre,
           (unsigned long long)c->frames, (unsigned long long)c->dibujos, (unsigned long long)c->pix, (unsigned long long)c->pix_dif,
           (unsigned long long)c->vtx, (unsigned long long)c->vtx_dif, (unsigned long long)c->claves, (unsigned long long)c->colis,
           (unsigned long long)c->clave_cmp, (unsigned long long)c->clave_dif, (unsigned long long)c->fv, (unsigned long long)c->fv_cmp,
           (unsigned long long)c->fv_dif, (unsigned long long)c->banco_dif, (unsigned long long)c->mut_bancos, (unsigned long long)c->marcas[0],
           (unsigned long long)c->marcas[1], (unsigned long long)c->marcas[2], (unsigned long long)c->marcas[3]);
    fflush(stdout);
    return (c->pix_dif | c->vtx_dif | c->colis | c->clave_dif | c->fv_dif | c->banco_dif) != 0;
}

static int pasar_dff(const char* ruta, const Dff* d) {
    static GxRegFile ref;
    static GxEstado es;
    DffRepro rp;
    uint32_t n_est, f;
    uint8_t* est;
    memset(&C, 0, sizeof C);
    g_dff = ruta, g_primera = 0;
    if (dff_repro_iniciar(&rp, d, 1) != DFF_OK) return 1;
    n_est = dff_estado_fifo(d, DFF_ESTADO_TLUT, NULL, 0);
    est = (uint8_t*)malloc(n_est ? n_est : 1u);
    if (est == NULL) return 1;
    dff_estado_fifo(d, DFF_ESTADO_TLUT, est, n_est);
    dff_estado_regfile(d, &ref);
    gxestado_iniciar(&es);
    gxestado_restaurar_registro(&es, &ref);
    banco_b_de(&g_kb, &ref), gxtev_banco_iniciar(&g_ka, &ref);
    g_mem = &rp.mem;
    gxestado_frame(&es, est, n_est, &rp.mem, visitar, NULL);
    for (f = 0; f < d->n_frames; f++) {
        const uint8_t* p;
        uint32_t n;
        dff_repro_frame_entero(&rp, f, &p, &n);
        gxestado_frame(&es, p, n, &rp.mem, visitar, NULL);
        C.frames++;
    }
    gxestado_cerrar(&es);
    free(est);
    dff_repro_cerrar(&rp);
    sumar(&T, &C);
    return escribir(ruta, &C);
}

/* ---- --sintetico ---- */
static float fz(void) { /* flotante «razonable» con bordes */
    switch (azn(16)) {
    case 0: return 0.0f;
    case 1: return 1.0f;
    case 2: return -1.0f;
    case 3: return -0.0f;
    case 4: return 0.5f;
    default: return ((float)(int32_t)(az() % 20001u) - 10000.0f) / 2500.0f;
    }
}
static uint32_t fwz(void) { float f = fz(); uint32_t w; memcpy(&w, &f, 4); return w; }
static uint32_t f20de(float f) { uint32_t w; memcpy(&w, &f, 4); return ((w >> 31) & 1u) << 19 | ((w >> 23) & 0xFFu) << 11 | ((w >> 12) & 0x7FFu); }
static void reg_azar(GxRegFile* r, GxTevBanco* k) {
    unsigned i;
    memset(r, 0, sizeof *r), memset(k, 0, sizeof *k);
    {
        const unsigned ntev = azn(4) == 0 ? 16u : 1u + azn(16);
        r->bp[0x00] = azn(9) | azn(3) << 4 | (ntev - 1u) << 10 | (azn(6) == 0 ? azn(5) : 0u) << 16;
    }
    for (i = 0; i < 16; i++) {
        r->bp[0xC0 + 2 * i] = az() & 0xFFFFFFu;
        r->bp[0xC1 + 2 * i] = az() & 0xFFFFFFu;
        if (azn(3) == 0) r->bp[0xC0 + 2 * i] &= ~(3u << 16); /* más ADD/SUB normales */
        if (azn(3) == 0) r->bp[0xC1 + 2 * i] &= ~(3u << 16);
        r->bp[0x10 + i] = azn(8) == 0 ? (az() & 0x1FFFFFu) : 0u;
    }
    for (i = 0; i < 8; i++) {
        r->bp[0x28 + i] = az() & 0xFFFFFFu;
        r->bp[0xF6 + i] = az() & 0xFFFFFFu;
    }
    for (i = 0; i < 4; i++) {
        k->ra[i] = az() & 0x7FF7FFu, k->bg[i] = az() & 0x7FF7FFu;
        k->kra[i] = (az() & 0x0FF0FFu) | 0x800000u, k->kbg[i] = (az() & 0x0FF0FFu) | 0x800000u;
    }
    r->bp[0xF3] = az() & 0xFFFFFFu;
    r->bp[0xF5] = azn(8) == 0 ? (az() & 0xF) : 0u;
    r->bp[0x42] = az() & 0x1FFu;
    {   /* niebla: todos los tipos (también 0, 1 y 3), con y sin rango; parámetros como los del SDK y al azar */
        static const unsigned tipos[8] = {0, 1, 2, 3, 4, 5, 6, 7};
        const unsigned t = tipos[azn(8)], orto = azn(2);
        float a = (float)(azn(1000) + 1) / 997.0f, c = (float)azn(1000) / 1999.0f;
        if (azn(6) == 0) a = -a;
        r->bp[0xEE] = f20de(a);
        r->bp[0xEF] = (azn(4) == 0) ? (az() & 0xFFFFFFu) : 0x400000u + (az() & 0x3FFFFFu);
        r->bp[0xF0] = azn(32);
        r->bp[0xF1] = f20de(c) | orto << 20 | t << 21;
        r->bp[0xF2] = az() & 0xFFFFFFu;
        r->bp[0xE8] = (az() & 0x3FFu) | azn(2) << 10;
        for (i = 0; i < 5; i++) r->bp[0xE9 + i] = (256u + azn(3000)) | (256u + azn(3000)) << 12;
    }
    r->xf_reg[0x09] = azn(3);
    for (i = 0; i < 4; i++) r->xf_reg[0x0A + i] = az();
    for (i = 0; i < 4; i++) r->xf_reg[0x0E + i] = az() & 0x7FFFu;
    r->xf_reg[0x12] = azn(2);
    r->xf_reg[0x3F] = azn(9);
    for (i = 0; i < 8; i++) {
        uint32_t tg = az() & 0x3FFFEu;
        if (azn(3) != 0) tg = (tg & ~(7u << 4)) | azn(4) << 4; /* tipos 0-3 casi siempre */
        if (azn(2)) tg = (tg & ~(31u << 7)) | azn(13) << 7;
        r->xf_reg[0x40 + i] = tg;
        r->xf_reg[0x50 + i] = (azn(4) == 0 ? 61u : azn(64)) | azn(2) << 8;
    }
    for (i = 0; i < GXDEC_XF_MEM; i++) r->xf_mem[i] = fwz();
    for (i = 0; i < 8; i++) r->xf_mem[0x600 + 16 * i + 3] = az();
}
static void vtx_azar(GxTevVtxEnt* v) {
    unsigned i, j;
    memset(v, 0, sizeof *v);
    for (i = 0; i < 3; i++) v->pos[i] = fz(), v->nrm[i] = fz(), v->bin[i] = fz(), v->tan[i] = fz();
    /* RKO (28/11/26 21:28) — T9.10a (B): normales diminutas (|N|² entre 1e-10 y 1e-3: el umbral de V1; lo pidió el mutante normal_umbral) y nulas */
    if (azn(4) == 0) for (i = 0; i < 3; i++) v->nrm[i] = v->nrm[i] * 0.001f;
    else if (azn(16) == 0) v->nrm[0] = v->nrm[1] = v->nrm[2] = 0.0f;
    for (i = 0; i < 2; i++)
        for (j = 0; j < 4; j++) v->clr[i][j] = azb();
    for (i = 0; i < 8; i++) v->tex[i][0] = fz(), v->tex[i][1] = fz();
    for (i = 0; i < 12; i++) v->m_pos[i] = fz();
    for (i = 0; i < 9; i++) v->m_nrm[i] = fz();
    for (i = 0; i < 8; i++)
        for (j = 0; j < 12; j++) v->m_tex[i][j] = fz();
}
static int sintetico(uint32_t n_iter) {
    static GxRegFile r, r2;
    static GxTevDesc d, d2;
    GxTevBanco k, k2;
    uint32_t it;
    unsigned i;
    memset(&C, 0, sizeof C);
    g_dff = "sintetico", g_primera = 0;
    for (it = 0; it < n_iter; it++) {
        GxTevPixEnt pe[8];
        GxTevVtxEnt ve[4];
        reg_azar(&r, &k);
        memset(&d, 0, sizeof d);
        gxtev_describir(&r, &k, &d);
        C.dibujos++;
        for (i = 0; i < 4; i++) if (d.marcas >> i & 1u) C.marcas[i]++;
        for (i = 0; i < 8; i++) {
            if (i < 6) pix_azar(&pe[i]); else pix_borde(&r, 7 * (i - 6), &pe[i]);
            cmp_pixel(&r, &k, &d, &pe[i]);
        }
        for (i = 0; i < 4; i++) vtx_azar(&ve[i]), cmp_vertice(&r, &k, &d, &ve[i]);
        /* mutaciones de una palabra: si A no ve cambio en forma y val, B tampoco puede verlo en el resultado */
        for (i = 0; i < 24; i++) {
            const uint32_t q = azn(10);
            unsigned j;
            int igual;
            r2 = r, k2 = k;
            if (q < 5) {
                static const unsigned bps[] = {0x00, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8,
                                               0xC9, 0xDE, 0xDF, 0xE8, 0xE9, 0xEE, 0xEF, 0xF0, 0xF1, 0xF2, 0xF3, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA, 0xFB,
                                               0xFC, 0xFD, 0x42, 0x10, 0x11};
                const unsigned b = bps[azn(sizeof bps / sizeof bps[0])];
                r2.bp[b] ^= 1u << azn(24);
            } else if (q < 7) {
                static const unsigned xr[] = {0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45,
                                              0x46, 0x47, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57};
                r2.xf_reg[xr[azn(sizeof xr / sizeof xr[0])]] ^= 1u << azn(32);
            } else if (q < 9) {
                r2.xf_mem[0x500 + azn(0x180)] ^= 1u << azn(32);
            } else {
                uint32_t* w = &k2.ra[0] + azn(16);
                *w ^= 1u << azn(23);
            }
            memset(&d2, 0, sizeof d2);
            gxtev_describir(&r2, &k2, &d2);
            igual = gxtev_forma_igual(&d, &d2) && memcmp(&d.val, &d2.val, sizeof d.val) == 0;
            if (!igual) continue;
            C.fv++;
            for (j = 0; j < 8; j++) {
                GxTevPixSal a, b;
                memset(&a, 0, sizeof a), memset(&b, 0, sizeof b);
                gxtev_ref_pixel(&r, &k, &pe[j], &a), gxtev_ref_pixel(&r2, &k2, &pe[j], &b);
                C.fv_cmp++;
                if (memcmp(&a, &b, sizeof a) != 0) C.fv_dif++, volcar_dif("mutacion invisible para A (pixel)", &r2, &k2, &d2, &pe[j], sizeof pe[j], &a, &b, sizeof a);
            }
            for (j = 0; j < 4; j++) {
                GxTevVtxSal a, b;
                memset(&a, 0, sizeof a), memset(&b, 0, sizeof b);
                gxtev_ref_vertice(&r, &k, &ve[j], &a), gxtev_ref_vertice(&r2, &k2, &ve[j], &b);
                C.fv_cmp++;
                if (memcmp(&a, &b, sizeof a) != 0) C.fv_dif++, volcar_dif("mutacion invisible para A (vertice)", &r2, &k2, &d2, &ve[j], sizeof ve[j], &a, &b, sizeof a);
            }
        }
    }
    return escribir("sintetico", &C);
}

int main(int argc, char** argv) {
    static Dff d;
    unsigned i, n_rutas = 0, cap = 0, abiertos = 0;
    char** rutas = NULL;
    long sint = -1;
    int a, mal = 0;
    for (a = 1; a < argc; a++) {
        if (strcmp(argv[a], "--semilla") == 0 && a + 1 < argc) g_s = strtoull(argv[++a], NULL, 0);
        else if (strcmp(argv[a], "--sintetico") == 0 && a + 1 < argc) sint = atol(argv[++a]);
        else if (strcmp(argv[a], "--n") == 0 && a + 1 < argc) g_n = (unsigned)atoi(argv[++a]);
        else if (strcmp(argv[a], "--bancos") == 0 && a + 1 < argc) g_bancos = (unsigned)atoi(argv[++a]);
        else if (strcmp(argv[a], "--vmax") == 0 && a + 1 < argc) g_vmax = (unsigned)atoi(argv[++a]);
        else if (strcmp(argv[a], "--difs") == 0 && a + 1 < argc) g_max_difs = atoi(argv[++a]);
        else if (strcmp(argv[a], "--lista") == 0 && a + 1 < argc) {
            FILE* l = fopen(argv[++a], "r");
            char linea[4096];
            if (l == NULL) return fprintf(stderr, "gxtev_red: no puedo leer %s\n", argv[a]), 2;
            while (fgets(linea, sizeof linea, l) != NULL) {
                size_t n = strcspn(linea, "\r\n");
                linea[n] = '\0';
                if (n == 0 || linea[0] == '#') continue;
                if (n_rutas == cap) rutas = (char**)realloc(rutas, (cap = cap ? 2u * cap : 64u) * sizeof *rutas);
                rutas[n_rutas] = (char*)malloc(n + 1);
                memcpy(rutas[n_rutas++], linea, n + 1);
            }
            fclose(l);
        } else if (argv[a][0] == '-') {
            fprintf(stderr, "uso: %s [--semilla S] [--n N] [--bancos M] [--vmax V] [--lista F] FICHERO.dff… | --sintetico N\n", argv[0]);
            return 2;
        } else {
            const size_t n = strlen(argv[a]);
            if (n_rutas == cap) rutas = (char**)realloc(rutas, (cap = cap ? 2u * cap : 64u) * sizeof *rutas);
            rutas[n_rutas] = (char*)malloc(n + 1);
            memcpy(rutas[n_rutas++], argv[a], n + 1);
        }
    }
    printf("#dff\tframes\tdibujos\tpixeles\tpix_dif\tvertices\tvtx_dif\tclaves\tcolisiones\tclave_cmp\tclave_dif\tforma+val\tfv_cmp\tfv_dif\tbanco_dif\tbancos_mutados\tmarcas(ind,ztex,bump,raro)\n");
    if (sint >= 0) return sintetico((uint32_t)sint);
    for (i = 0; i < n_rutas; i++) {
        if (dff_abrir(&d, rutas[i]) != DFF_OK) {
            fprintf(stderr, "gxtev_red: %s: %s\n", rutas[i], d.error);
            mal = 1;
            continue;
        }
        abiertos++;
        tabla_vaciar(&g_tv); /* forma+val por .dff (las claves, en todo el corpus) */
        mal |= pasar_dff(rutas[i], &d);
        dff_cerrar(&d);
    }
    if (abiertos == 0) {
        fprintf(stderr, "gxtev_red: ningún .dff (son datos del juego: no se versionan)\n");
        return 77;
    }
    T.claves = g_tk.n;
    mal |= escribir("TOTAL", &T);
    /* RKO (28/11/26 21:29) — T9.10a (B): todo liberado (la pasada con ASan+LSan sale limpia) */
    for (i = 0; i < n_rutas; i++) free(rutas[i]);
    free(rutas);
    tabla_vaciar(&g_tk), tabla_vaciar(&g_tv), free(g_tk.v), free(g_tv.v);
    return mal;
}
