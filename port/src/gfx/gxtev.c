/* RKO (28/11/26 21:10) — T9.10a (A): gxtev, la descripción normalizada del material de GX, su clave y la referencia en C del píxel (aritmética entera
 * del TEV) y del vértice (texgens, canales y luces en f32). El contrato, la semántica regla a regla y sus fuentes están en gxtev.h (§P, §V,
 * «La forma»); aquí, cada paso remite a su regla. C99, solo libc; compilar con -ffp-contract=off (lo pone port/CMakeLists.txt). */
#include "gxtev.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* ---- el banco de 0xE0-0xE7 ---- */
void gxtev_banco_iniciar(GxTevBanco* k, const GxRegFile* r) {
    unsigned j;
    memset(k, 0, sizeof *k);
    for (j = 0; j < 8; j++) gxtev_banco_bp(k, 0xE0u + j, r->bp[0xE0 + j]);
}

void gxtev_banco_bp(GxTevBanco* k, unsigned reg, uint32_t valor) {
    unsigned i;
    uint32_t v = valor & 0xFFFFFFu;
    if (reg < 0xE0u || reg > 0xE7u) return;
    i = (reg - 0xE0u) >> 1;
    if (v & 0x800000u) {
        if (reg & 1u) k->kbg[i] = v;
        else k->kra[i] = v;
    } else {
        if (reg & 1u) k->bg[i] = v;
        else k->ra[i] = v;
    }
}

/* ---- ayudantes ---- */
static float f32_bits(uint32_t b) {
    float f;
    memcpy(&f, &b, 4);
    return f;
}
static int32_t s11(uint32_t v) { return (v & 0x400u) ? (int32_t)(v | ~0x7FFu) : (int32_t)(v & 0x7FFu); }
/* BP 0xEE / 0xF1 → f32 (§P9; aurora regs.cpp decode_fog_float) */
static float niebla_f32(uint32_t v) {
    return f32_bits(((v >> 19) & 1u) << 31 | ((v >> 11) & 0xFFu) << 23 | (v & 0x7FFu) << 12);
}

/* qué lee una etapa (según sus entradas crudas) */
enum { L_TEXC = 1, L_TEXA = 2, L_RASC = 4, L_RASA = 8, L_KC = 16, L_KA = 32 };
static unsigned lee_etapa(uint32_t cc, uint32_t ca) {
    unsigned l = 0, i;
    for (i = 0; i < 4; i++) {
        const unsigned x = (cc >> (4u * i)) & 0xFu, y = (ca >> (4u + 3u * i)) & 7u;
        if (x == 8) l |= L_TEXC;
        if (x == 9) l |= L_TEXA;
        if (x == 10) l |= L_RASC;
        if (x == 11) l |= L_RASA;
        if (x == 14) l |= L_KC;
        if (y == 4) l |= L_TEXA;
        if (y == 5) l |= L_RASA;
        if (y == 6) l |= L_KA;
    }
    return l;
}

/* ---- describir ---- */
void gxtev_describir(const GxRegFile* r, const GxTevBanco* k, GxTevDesc* d) {
    GxTevForma* f = &d->forma;
    GxTevValores* v = &d->val;
    const uint32_t gm = r->bp[0x00];
    const unsigned n = ((gm >> 10) & 0xFu) + 1u;
    const uint32_t ntg_xf = r->xf_reg[0x3F] & 0xFu, ncan_xf = r->xf_reg[0x09];
    const unsigned dual = r->xf_reg[0x12] & 1u;
    unsigned s, i, c;
    unsigned leidos_reg = 0, kon_usadas = 0, tg_usados = 0, luces = 0;
    unsigned swap_comp[4] = {0, 0, 0, 0}; /* bits 0-3: componentes r, g, b, a de cada tabla que se miran */
    unsigned can_comp[2] = {0, 0};        /* bit 0: COLORc (rgb) usado; bit 1: ALPHAc (a) usado */
    memset(d, 0, sizeof *d);
    f->n_etapas = (uint8_t)n;
    d->n_ind = (uint8_t)((gm >> 16) & 7u);
    if (d->n_ind) d->marcas |= GXTEV_M_IND;
    for (s = 0; s < n; s++) {
        GxTevEtapa* e = &f->etapa[s];
        const uint32_t cc = r->bp[0xC0 + 2 * s] & 0xFFFFFFu, ca = r->bp[0xC1 + 2 * s] & 0xFFFFFFu;
        const uint32_t tr = r->bp[0x28 + s / 2u], o = (s & 1u) ? tr >> 12 : tr;
        const uint32_t ks = r->bp[0xF6 + s / 2u], ksel = (s & 1u) ? ks >> 14 : ks >> 4;
        const uint32_t ind = r->bp[0x10 + s];
        const unsigned l = lee_etapa(cc, ca);
        unsigned x;
        e->c_d = (uint8_t)(cc & 0xFu), e->c_c = (uint8_t)((cc >> 4) & 0xFu), e->c_b = (uint8_t)((cc >> 8) & 0xFu), e->c_a = (uint8_t)((cc >> 12) & 0xFu);
        e->c_bias = (uint8_t)((cc >> 16) & 3u), e->c_op = (uint8_t)((cc >> 18) & 1u), e->c_clamp = (uint8_t)((cc >> 19) & 1u);
        e->c_esc = (uint8_t)((cc >> 20) & 3u), e->c_dest = (uint8_t)((cc >> 22) & 3u);
        e->a_d = (uint8_t)((ca >> 4) & 7u), e->a_c = (uint8_t)((ca >> 7) & 7u), e->a_b = (uint8_t)((ca >> 10) & 7u), e->a_a = (uint8_t)((ca >> 13) & 7u);
        e->a_bias = (uint8_t)((ca >> 16) & 3u), e->a_op = (uint8_t)((ca >> 18) & 1u), e->a_clamp = (uint8_t)((ca >> 19) & 1u);
        e->a_esc = (uint8_t)((ca >> 20) & 3u), e->a_dest = (uint8_t)((ca >> 22) & 3u);
        /* registros leídos (P1): color 0-7 → reg x/2; alfa 0-3 → reg x */
        for (i = 0; i < 4; i++) {
            x = (cc >> (4u * i)) & 0xFu;
            if (x < 8) leidos_reg |= 1u << (x >> 1);
            x = (ca >> (4u + 3u * i)) & 7u;
            if (x < 4) leidos_reg |= 1u << x;
        }
        if (l & L_KC) {
            e->kcsel = (uint8_t)(ksel & 31u);
            if (e->kcsel >= 8 && e->kcsel < 12) e->kcsel = 8; /* reservados: todos dan 0 (P5) */
            if (e->kcsel >= 12) kon_usadas |= 1u << (e->kcsel & 3u);
        }
        if (l & L_KA) {
            e->kasel = (uint8_t)((ksel >> 5) & 31u);
            if (e->kasel >= 8 && e->kasel < 16) e->kasel = 8;
            if (e->kasel >= 16) kon_usadas |= 1u << (e->kasel & 3u);
        }
        if (l & (L_TEXC | L_TEXA)) {
            e->tex = (uint8_t)((o >> 6) & 1u);
            if (e->tex) {
                e->texmap = (uint8_t)(o & 7u), e->texcoord = (uint8_t)((o >> 3) & 7u);
                e->swap_tex = (uint8_t)((ca >> 2) & 3u);
                tg_usados |= 1u << e->texcoord;
                if (l & L_TEXC) swap_comp[e->swap_tex] |= 7u;
                if (l & L_TEXA) swap_comp[e->swap_tex] |= 8u;
            }
        }
        if (l & (L_RASC | L_RASA)) {
            const unsigned ch = (o >> 7) & 7u;
            if (ch == 5 || ch == 6) d->marcas |= GXTEV_M_BUMP;
            else if (ch >= 2 && ch <= 4) d->marcas |= GXTEV_M_RARO;
            e->canal = (uint8_t)(ch <= 1 ? ch : 7u);
            if (ch <= 1) {
                e->swap_ras = (uint8_t)(ca & 3u);
                if (l & L_RASC) swap_comp[e->swap_ras] |= 7u;
                if (l & L_RASA) swap_comp[e->swap_ras] |= 8u;
            }
        }
        /* indirecta con efecto: matriz (9-12), wrap s/t (13-18), add_prev (20) o alfa de bump (7-8) (gx_bump.c GXSetTevIndirect) */
        if (ind & ((0xFu << 9) | (0x3Fu << 13) | (1u << 20) | (3u << 7))) d->ind_etapas |= (uint16_t)(1u << s), d->marcas |= GXTEV_M_IND;
    }
    /* tablas de swap y qué canal (COLOR/ALPHA) mira cada lectura rasterizada */
    for (i = 0; i < 4; i++) {
        const uint32_t lo = r->bp[0xF6 + 2 * i], hi = r->bp[0xF7 + 2 * i];
        const uint8_t t[4] = {(uint8_t)(lo & 3u), (uint8_t)((lo >> 2) & 3u), (uint8_t)(hi & 3u), (uint8_t)((hi >> 2) & 3u)};
        for (c = 0; c < 4; c++)
            if (swap_comp[i] & (1u << c)) f->swap[i][c] = t[c];
    }
    for (s = 0; s < n; s++) {
        const GxTevEtapa* e = &f->etapa[s];
        const unsigned l = lee_etapa(r->bp[0xC0 + 2 * s], r->bp[0xC1 + 2 * s]);
        unsigned j;
        if (e->canal > 1 || !(l & (L_RASC | L_RASA))) continue;
        for (j = 0; j < 4; j++) {
            const unsigned mira = (j < 3) ? (l & L_RASC) != 0 : (l & L_RASA) != 0;
            unsigned comp;
            if (!mira) continue;
            comp = f->swap[e->swap_ras][j];
            can_comp[e->canal] |= comp < 3 ? 1u : 2u;
        }
    }
    /* alpha compare (P8) */
    {
        const uint32_t ac = r->bp[0xF3];
        f->ac_comp0 = (uint8_t)((ac >> 16) & 7u), f->ac_comp1 = (uint8_t)((ac >> 19) & 7u), f->ac_op = (uint8_t)((ac >> 22) & 3u);
        if (f->ac_comp0 != 0 && f->ac_comp0 != 7) v->ac_ref0 = (uint8_t)(ac & 0xFFu);
        if (f->ac_comp1 != 0 && f->ac_comp1 != 7) v->ac_ref1 = (uint8_t)((ac >> 8) & 0xFFu);
    }
    /* niebla (P9) */
    {
        const uint32_t f3 = r->bp[0xF1];
        unsigned t = (f3 >> 21) & 7u;
        if (t == 1 || t == 3) d->marcas |= GXTEV_M_RARO, t = 0;
        f->niebla = (uint8_t)t;
        if (t) {
            const uint32_t clr = r->bp[0xF2];
            f->niebla_orto = (uint8_t)((f3 >> 20) & 1u);
            f->niebla_rango = (uint8_t)((r->bp[0xE8] >> 10) & 1u);
            v->niebla_a = niebla_f32(r->bp[0xEE]);
            v->niebla_c = niebla_f32(f3);
            if (!f->niebla_orto) v->niebla_bm = r->bp[0xEF] & 0xFFFFFFu, v->niebla_bs = r->bp[0xF0] & 31u;
            v->niebla_color[0] = (uint8_t)(clr >> 16), v->niebla_color[1] = (uint8_t)(clr >> 8), v->niebla_color[2] = (uint8_t)clr;
            if (f->niebla_rango) {
                v->niebla_centro = (int32_t)(r->bp[0xE8] & 0x3FFu) - 342;
                for (i = 0; i < 5; i++) {
                    v->niebla_k[2 * i] = (uint16_t)(r->bp[0xE9 + i] & 0xFFFu);
                    v->niebla_k[2 * i + 1] = (uint16_t)((r->bp[0xE9 + i] >> 12) & 0xFFFu);
                }
            }
        }
    }
    /* alfa de destino (P10) y textura Z (marca) */
    if ((r->bp[0x42] >> 8) & 1u) f->dst_alfa = 1, v->dst_alfa = (uint8_t)(r->bp[0x42] & 0xFFu);
    if ((r->bp[0xF5] >> 2) & 3u) d->marcas |= GXTEV_M_ZTEX;
    /* registros y konst leídos (valores) */
    for (i = 0; i < 4; i++) {
        if (leidos_reg & (1u << i)) {
            v->reg[i][0] = (int16_t)s11(k->ra[i]), v->reg[i][3] = (int16_t)s11(k->ra[i] >> 12);
            v->reg[i][2] = (int16_t)s11(k->bg[i]), v->reg[i][1] = (int16_t)s11(k->bg[i] >> 12);
        }
        if (kon_usadas & (1u << i)) {
            v->kon[i][0] = (uint8_t)k->kra[i], v->kon[i][3] = (uint8_t)(k->kra[i] >> 12);
            v->kon[i][2] = (uint8_t)k->kbg[i], v->kon[i][1] = (uint8_t)(k->kbg[i] >> 12);
        }
    }
    /* texgens usados (V3): cierre con los orígenes de los emboss (de mayor a menor: un origen solo puede ser otro texgen) */
    {
        unsigned cambio = 1;
        while (cambio) {
            cambio = 0;
            for (i = 0; i < GXTEV_NTEXGEN; i++) {
                const uint32_t tg = r->xf_reg[0x40 + i];
                if ((tg_usados & (1u << i)) && ((tg >> 4) & 7u) == 1u) {
                    const unsigned e = (tg >> 12) & 7u;
                    if (!(tg_usados & (1u << e))) tg_usados |= 1u << e, cambio = 1;
                }
            }
        }
    }
    for (i = 0; i < GXTEV_NTEXGEN; i++) {
        GxTevTexgen* t = &f->tg[i];
        const uint32_t tg = r->xf_reg[0x40 + i], pt = r->xf_reg[0x50 + i];
        unsigned tipo;
        if (!(tg_usados & (1u << i))) continue;
        if (i >= ntg_xf) d->marcas |= GXTEV_M_RARO;
        t->usado = 1;
        tipo = (tg >> 4) & 7u;
        if (tipo > 3) d->marcas |= GXTEV_M_RARO, tipo = 0;
        t->tipo = (uint8_t)tipo;
        if (tipo == 0) {
            const unsigned fila = (tg >> 7) & 0x1Fu;
            t->proy = (uint8_t)((tg >> 1) & 1u);
            t->fila = (uint8_t)fila;
            /* la forma de entrada importa salvo con TEXk (filas 5-12: c = 1 de todas formas); con las filas sin definir la entrada es (0, 0, 0) y
             * v.z = forma ? 0 : 1 (lo vio B, AVISOS 21:18) */
            if (fila < 5 || fila > 12) t->forma = (uint8_t)((tg >> 2) & 1u);
            if (fila == 2 || fila > 12) d->marcas |= GXTEV_M_RARO;
        } else if (tipo == 1) {
            t->emb_src = (uint8_t)((tg >> 12) & 7u), t->emb_luz = (uint8_t)((tg >> 15) & 7u);
            luces |= 1u << t->emb_luz;
        } else {
            can_comp[tipo - 2] |= 1u; /* SRTG: r, g del COLORc */
        }
        if (tipo != 1 && dual) {
            const unsigned fila = pt & 0x3Fu;
            unsigned w;
            t->post = 1;
            t->normalizar = (uint8_t)((pt >> 8) & 1u);
            /* fila ≤ 63: 0x500 + 4·63 + 11 = 0x607, dentro de la memoria de XF (0x680 palabras) */
            for (w = 0; w < 12; w++) v->post[i][w] = f32_bits(r->xf_mem[0x500 + 4 * fila + w]);
        }
    }
    /* canales (V2) */
    for (c = 0; c < 4; c++) {
        GxTevCanal* ch = &f->canal[c];
        const uint32_t cr = r->xf_reg[0x0E + c];
        const unsigned col = c & 1u, comp = (c < 2) ? 1u : 2u;
        unsigned j;
        if (!(can_comp[col] & comp)) continue;
        if (col >= ncan_xf) d->marcas |= GXTEV_M_RARO;
        ch->usado = 1;
        ch->mat_vtx = (uint8_t)(cr & 1u);
        ch->luz = (uint8_t)((cr >> 1) & 1u);
        if (!ch->mat_vtx) {
            const uint32_t m = r->xf_reg[0x0C + col];
            if (c < 2) for (j = 0; j < 3; j++) v->mat[col][j] = (uint8_t)(m >> (24 - 8 * j));
            else v->mat[col][3] = (uint8_t)m;
        }
        if (ch->luz) {
            const unsigned at = ((cr >> 9) & 1u) | (((cr >> 10) & 1u) << 1);
            ch->amb_vtx = (uint8_t)((cr >> 6) & 1u);
            ch->difusa = (uint8_t)((cr >> 7) & 3u);
            if (ch->difusa == 3) d->marcas |= GXTEV_M_RARO, ch->difusa = 0;
            if (at == 0) d->marcas |= GXTEV_M_RARO;
            ch->atenuacion = (uint8_t)(at == 1 || at == 3 ? at : 0u);
            ch->luces = (uint8_t)(((cr >> 2) & 0xFu) | (((cr >> 11) & 0xFu) << 4));
            luces |= ch->luces;
            if (!ch->amb_vtx) {
                const uint32_t m = r->xf_reg[0x0A + col];
                if (c < 2) for (j = 0; j < 3; j++) v->amb[col][j] = (uint8_t)(m >> (24 - 8 * j));
                else v->amb[col][3] = (uint8_t)m;
            }
        }
    }
    /* luces usadas (XF 0x600 + 16·i) */
    for (i = 0; i < 8; i++) {
        const uint32_t* w = &r->xf_mem[0x600 + 16 * i];
        GxTevLuz* L = &v->luz[i];
        unsigned j;
        if (!(luces & (1u << i))) continue;
        L->color[0] = (uint8_t)(w[3] >> 24), L->color[1] = (uint8_t)(w[3] >> 16), L->color[2] = (uint8_t)(w[3] >> 8), L->color[3] = (uint8_t)w[3];
        for (j = 0; j < 3; j++) {
            L->a[j] = f32_bits(w[4 + j]);
            L->k[j] = f32_bits(w[7 + j]);
            L->pos[j] = f32_bits(w[10 + j]);
            L->dir[j] = f32_bits(w[13 + j]);
        }
    }
}

/* ---- la clave ---- */
uint64_t gxtev_clave(const GxTevDesc* d) {
    const uint8_t* p = (const uint8_t*)&d->forma;
    const size_t n = offsetof(GxTevForma, etapa) + (size_t)d->forma.n_etapas * sizeof(GxTevEtapa);
    uint64_t h = 0xcbf29ce484222325ull;
    size_t i;
    for (i = 0; i < n; i++) h = (h ^ p[i]) * 0x100000001b3ull;
    return h;
}

int gxtev_forma_igual(const GxTevDesc* x, const GxTevDesc* y) { return memcmp(&x->forma, &y->forma, sizeof x->forma) == 0; }

/* ---- el píxel (§P) ---- */
static const int32_t KFRAC[8] = {255, 223, 191, 159, 128, 96, 64, 32}; /* P5 */

/* desplazamiento aritmético hacia −∞ sin depender de >> con signo (P6) */
static int32_t shr_floor(int32_t x, unsigned n) {
    if (n == 0) return x;
    return x >= 0 ? x >> n : -(int32_t)((((uint32_t)-x) + ((1u << n) - 1u)) >> n);
}

typedef struct Ctx {
    int32_t reg[4][4];
    int32_t texc[3], texa, rasc[3], rasa;
    int32_t kc[3], ka;
} Ctx;

static int32_t ent_color(const Ctx* x, unsigned sel, unsigned j) {
    switch (sel) {
    case 0: case 2: case 4: case 6: return x->reg[sel >> 1][j];
    case 1: case 3: case 5: case 7: return x->reg[sel >> 1][3];
    case 8: return x->texc[j];
    case 9: return x->texa;
    case 10: return x->rasc[j];
    case 11: return x->rasa;
    case 12: return 255;
    case 13: return 128;
    case 14: return x->kc[j];
    default: return 0;
    }
}
static int32_t ent_alfa(const Ctx* x, unsigned sel) {
    switch (sel) {
    case 0: case 1: case 2: case 3: return x->reg[sel][3];
    case 4: return x->texa;
    case 5: return x->rasa;
    case 6: return x->ka;
    default: return 0;
    }
}

static int32_t sujeta(int32_t r, unsigned clamp) {
    if (clamp) return r < 0 ? 0 : (r > 255 ? 255 : r);
    return r < -1024 ? -1024 : (r > 1023 ? 1023 : r);
}

/* P6 con bias ≠ 3 */
static int32_t formula(int32_t A, int32_t B, int32_t C, int32_t D, unsigned op, unsigned bias, unsigned esc) {
    static const unsigned IZQ[4] = {0, 1, 2, 0}, DER[4] = {0, 0, 0, 1};
    static const int32_t B0[3] = {0, 128, -128};
    const int32_t c2 = C + (C >> 7);
    int32_t L = A * (256 - c2) + B * c2, R;
    L = L * (1 << IZQ[esc]);
    L = L + (esc == 3 ? 0 : (op ? 127 : 128));
    L = L >> 8; /* L ≥ 0 */
    if (op) L = -L;
    R = (D + B0[bias]) * (1 << IZQ[esc]) + L;
    return shr_floor(R, DER[esc]);
}

static int comp_alfa(unsigned comp, int32_t a, int32_t ref) {
    switch (comp) {
    case 0: return 0;
    case 1: return a < ref;
    case 2: return a == ref;
    case 3: return a <= ref;
    case 4: return a > ref;
    case 5: return a != ref;
    case 6: return a >= ref;
    default: return 1;
    }
}

void gxtev_pixel(const GxTevDesc* d, const GxTevPixEnt* e, GxTevPixSal* s) {
    const GxTevForma* f = &d->forma;
    const GxTevValores* v = &d->val;
    Ctx x;
    unsigned st, i, j;
    int32_t out[4];
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++) x.reg[i][j] = v->reg[i][j]; /* P1 */
    for (st = 0; st < f->n_etapas; st++) {
        const GxTevEtapa* t = &f->etapa[st];
        int32_t ca[3], cb[3], cc[3], cd[3], aa, ab, ac, ad, rc[3], ra;
        /* P3/P4: texel y color rasterizado con su swap */
        if (t->tex) {
            const uint8_t* sw = f->swap[t->swap_tex];
            for (j = 0; j < 3; j++) x.texc[j] = e->tex[st][sw[j]];
            x.texa = e->tex[st][sw[3]];
        } else {
            x.texc[0] = x.texc[1] = x.texc[2] = x.texa = 255;
        }
        if (t->canal <= 1) {
            const uint8_t* sw = f->swap[t->swap_ras];
            for (j = 0; j < 3; j++) x.rasc[j] = e->ras[t->canal][sw[j]];
            x.rasa = e->ras[t->canal][sw[3]];
        } else {
            x.rasc[0] = x.rasc[1] = x.rasc[2] = x.rasa = 0;
        }
        /* P5 */
        if (t->kcsel < 8) x.kc[0] = x.kc[1] = x.kc[2] = KFRAC[t->kcsel];
        else if (t->kcsel < 12) x.kc[0] = x.kc[1] = x.kc[2] = 0;
        else if (t->kcsel < 16) for (j = 0; j < 3; j++) x.kc[j] = v->kon[t->kcsel & 3u][j];
        else x.kc[0] = x.kc[1] = x.kc[2] = v->kon[t->kcsel & 3u][(t->kcsel - 16u) >> 2];
        if (t->kasel < 8) x.ka = KFRAC[t->kasel];
        else if (t->kasel < 16) x.ka = 0;
        else x.ka = v->kon[t->kasel & 3u][(t->kasel - 16u) >> 2];
        /* P6: entradas (a, b, c a 8 bits) */
        for (j = 0; j < 3; j++) {
            ca[j] = ent_color(&x, t->c_a, j) & 255;
            cb[j] = ent_color(&x, t->c_b, j) & 255;
            cc[j] = ent_color(&x, t->c_c, j) & 255;
            cd[j] = ent_color(&x, t->c_d, j);
        }
        aa = ent_alfa(&x, t->a_a) & 255, ab = ent_alfa(&x, t->a_b) & 255, ac = ent_alfa(&x, t->a_c) & 255, ad = ent_alfa(&x, t->a_d);
        if (t->c_bias != 3) {
            for (j = 0; j < 3; j++) rc[j] = formula(ca[j], cb[j], cc[j], cd[j], t->c_op, t->c_bias, t->c_esc);
        } else {
            const unsigned modo = (unsigned)t->c_esc * 2u + t->c_op;
            int cond = 0;
            switch (modo >> 1) {
            case 0: cond = modo & 1 ? ca[0] == cb[0] : ca[0] > cb[0]; break;
            case 1: {
                const int32_t p = ca[1] * 256 + ca[0], q = cb[1] * 256 + cb[0];
                cond = modo & 1 ? p == q : p > q;
                break;
            }
            case 2: {
                const int32_t p = ca[2] * 65536 + ca[1] * 256 + ca[0], q = cb[2] * 65536 + cb[1] * 256 + cb[0];
                cond = modo & 1 ? p == q : p > q;
                break;
            }
            default: break;
            }
            for (j = 0; j < 3; j++) {
                const int cj = (modo >> 1) == 3 ? (modo & 1 ? ca[j] == cb[j] : ca[j] > cb[j]) : cond;
                rc[j] = cd[j] + (cj ? cc[j] : 0);
            }
        }
        if (t->a_bias != 3) {
            ra = formula(aa, ab, ac, ad, t->a_op, t->a_bias, t->a_esc);
        } else {
            const unsigned modo = (unsigned)t->a_esc * 2u + t->a_op;
            int cond;
            switch (modo >> 1) {
            case 0: cond = modo & 1 ? ca[0] == cb[0] : ca[0] > cb[0]; break;
            case 1: {
                const int32_t p = ca[1] * 256 + ca[0], q = cb[1] * 256 + cb[0];
                cond = modo & 1 ? p == q : p > q;
                break;
            }
            case 2: {
                const int32_t p = ca[2] * 65536 + ca[1] * 256 + ca[0], q = cb[2] * 65536 + cb[1] * 256 + cb[0];
                cond = modo & 1 ? p == q : p > q;
                break;
            }
            default: cond = modo & 1 ? aa == ab : aa > ab; break;
            }
            ra = ad + (cond ? ac : 0);
        }
        for (j = 0; j < 3; j++) x.reg[t->c_dest][j] = sujeta(rc[j], t->c_clamp);
        x.reg[t->a_dest][3] = sujeta(ra, t->a_clamp);
    }
    /* P7 */
    {
        const GxTevEtapa* u = &f->etapa[f->n_etapas - 1u];
        for (j = 0; j < 3; j++) out[j] = x.reg[u->c_dest][j] & 255;
        out[3] = x.reg[u->a_dest][3] & 255;
    }
    /* P8 */
    {
        const int p0 = comp_alfa(f->ac_comp0, out[3], v->ac_ref0), p1 = comp_alfa(f->ac_comp1, out[3], v->ac_ref1);
        int pasa;
        switch (f->ac_op) {
        case 0: pasa = p0 && p1; break;
        case 1: pasa = p0 || p1; break;
        case 2: pasa = p0 != p1; break;
        default: pasa = p0 == p1; break;
        }
        s->descartado = (uint8_t)!pasa;
    }
    /* P9 */
    if (f->niebla) {
        float ze, g, fz;
        int32_t q;
        if (!f->niebla_orto) {
            const float den = (float)((int32_t)v->niebla_bm - (int32_t)(e->z >> v->niebla_bs));
            ze = (v->niebla_a * 16777216.0f) / den;
        } else {
            ze = (v->niebla_a * (float)e->z) / 16777216.0f;
        }
        if (f->niebla_rango) {
            const int32_t dx = e->x - v->niebla_centro, dd = dx < 0 ? -dx : dx;
            const int32_t ii = dd >> 5, fr = dd & 31;
            const int32_t kb = ii == 0 ? 256 : v->niebla_k[ii - 1 > 9 ? 9 : ii - 1];
            const int32_t ka = v->niebla_k[ii > 9 ? 9 : ii];
            const int32_t kf = kb * (32 - fr) + ka * fr;
            ze = ze * ((float)kf / 8192.0f);
        }
        g = ze - v->niebla_c;
        if (!(g > 0.0f)) g = 0.0f;
        if (g > 1.0f) g = 1.0f;
        switch (f->niebla) {
        case 4: fz = 1.0f - exp2f(-8.0f * g); break;
        case 5: fz = 1.0f - exp2f((-8.0f * g) * g); break;
        case 6: fz = exp2f(-8.0f * (1.0f - g)); break;
        case 7: {
            const float h = 1.0f - g;
            fz = exp2f((-8.0f * h) * h);
            break;
        }
        default: fz = g; break;
        }
        q = (int32_t)(fz * 256.0f + 0.5f);
        if (q < 0) q = 0;
        if (q > 256) q = 256;
        for (j = 0; j < 3; j++) out[j] = (out[j] * (256 - q) + (int32_t)v->niebla_color[j] * q) >> 8;
    }
    for (j = 0; j < 4; j++) s->rgba[j] = (uint8_t)out[j];
    s->alfa_efb = f->dst_alfa ? v->dst_alfa : s->rgba[3]; /* P10 */
}

/* ---- el vértice (§V) ---- */
static float dot3(const float* a, const float* b) { return (a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]; }
static void norm3(float* v) {
    const float d2 = dot3(v, v);
    if (d2 > 0.0f) {
        const float d = sqrtf(d2);
        v[0] = v[0] / d, v[1] = v[1] / d, v[2] = v[2] / d;
    }
}
static float fila4(const float* m, float x, float y, float z, float w) { return ((m[0] * x + m[1] * y) + m[2] * z) + m[3] * w; }
static float sat(float x) { return !(x > 0.0f) ? 0.0f : (x > 1.0f ? 1.0f : x); }
static float b2f(uint8_t b) { return (float)b / 255.0f; }

/* V2: un canal (c = 0-3) → la componente j0..j1 de out */
static void canal(const GxTevDesc* d, unsigned c, const GxTevVtxEnt* e, const float* P, const float* N, float* out) {
    const GxTevCanal* ch = &d->forma.canal[c];
    const unsigned col = c & 1u, j0 = c < 2 ? 0u : 3u, j1 = c < 2 ? 3u : 4u;
    unsigned j, i;
    float mat[4], s[4];
    for (j = j0; j < j1; j++) mat[j] = ch->mat_vtx ? b2f(e->clr[col][j]) : b2f(d->val.mat[col][j]);
    if (!ch->luz) {
        for (j = j0; j < j1; j++) out[j] = mat[j];
        return;
    }
    for (j = j0; j < j1; j++) s[j] = ch->amb_vtx ? b2f(e->clr[col][j]) : b2f(d->val.amb[col][j]);
    for (i = 0; i < 8; i++) {
        const GxTevLuz* Lz = &d->val.luz[i];
        float L[3], d2, dd, at, df;
        if (!(ch->luces & (1u << i))) continue;
        L[0] = Lz->pos[0] - P[0], L[1] = Lz->pos[1] - P[1], L[2] = Lz->pos[2] - P[2];
        d2 = dot3(L, L);
        dd = sqrtf(d2);
        if (d2 > 0.0f) L[0] = L[0] / dd, L[1] = L[1] / dd, L[2] = L[2] / dd;
        if (ch->atenuacion == 3) {
            float cs = dot3(L, Lz->dir), ca, da;
            if (!(cs > 0.0f)) cs = 0.0f;
            ca = (Lz->a[0] + Lz->a[1] * cs) + Lz->a[2] * (cs * cs);
            da = (Lz->k[0] + Lz->k[1] * dd) + Lz->k[2] * d2;
            at = ca / da;
            if (!(at > 0.0f)) at = 0.0f;
        } else if (ch->atenuacion == 1) {
            float t = dot3(N, L) >= 0.0f ? dot3(N, Lz->dir) : 0.0f, ca, da, kk[3];
            if (!(t > 0.0f)) t = 0.0f;
            ca = (Lz->a[0] + Lz->a[1] * t) + Lz->a[2] * (t * t);
            kk[0] = Lz->k[0], kk[1] = Lz->k[1], kk[2] = Lz->k[2];
            if (ch->difusa != 0) norm3(kk);
            da = (kk[0] + kk[1] * t) + kk[2] * (t * t);
            at = ca / da;
            if (!(at > 0.0f)) at = 0.0f;
        } else {
            at = 1.0f;
        }
        if (ch->difusa == 1) {
            df = dot3(L, N);
        } else if (ch->difusa == 2) {
            df = dot3(L, N);
            if (!(df > 0.0f)) df = 0.0f;
        } else {
            df = 1.0f;
        }
        for (j = j0; j < j1; j++) s[j] = s[j] + (at * df) * b2f(Lz->color[j]);
    }
    for (j = j0; j < j1; j++) out[j] = mat[j] * sat(s[j]);
}

void gxtev_vertice(const GxTevDesc* d, const GxTevVtxEnt* e, GxTevVtxSal* s) {
    const GxTevForma* f = &d->forma;
    float P[3], N[3], T[3], B[3];
    unsigned c, n, k;
    /* V1 */
    for (k = 0; k < 3; k++) P[k] = fila4(&e->m_pos[4 * k], e->pos[0], e->pos[1], e->pos[2], 1.0f);
    for (k = 0; k < 3; k++) {
        N[k] = (e->m_nrm[3 * k] * e->nrm[0] + e->m_nrm[3 * k + 1] * e->nrm[1]) + e->m_nrm[3 * k + 2] * e->nrm[2];
        T[k] = (e->m_nrm[3 * k] * e->tan[0] + e->m_nrm[3 * k + 1] * e->tan[1]) + e->m_nrm[3 * k + 2] * e->tan[2];
        B[k] = (e->m_nrm[3 * k] * e->bin[0] + e->m_nrm[3 * k + 1] * e->bin[1]) + e->m_nrm[3 * k + 2] * e->bin[2];
    }
    if (dot3(N, N) > 1e-10f) norm3(N);
    memcpy(s->pos, P, sizeof P);
    memcpy(s->nrm, N, sizeof N);
    /* V2 */
    for (c = 0; c < 4; c++) {
        if (!f->canal[c].usado) {
            if (c < 2) s->clr[c][0] = s->clr[c][1] = s->clr[c][2] = 0.0f;
            else s->clr[c & 1u][3] = 0.0f;
            continue;
        }
        canal(d, c, e, P, N, s->clr[c & 1u]);
    }
    /* V3 */
    for (n = 0; n < GXTEV_NTEXGEN; n++) {
        const GxTevTexgen* t = &f->tg[n];
        float st[3];
        s->tex[n][0] = s->tex[n][1] = s->tex[n][2] = 0.0f;
        if (!t->usado) continue;
        if (t->tipo == 1) {
            const GxTevLuz* Lz = &d->val.luz[t->emb_luz];
            float L[3];
            const float s0 = t->emb_src < n ? s->tex[t->emb_src][0] : 0.0f, t0 = t->emb_src < n ? s->tex[t->emb_src][1] : 0.0f;
            L[0] = Lz->pos[0] - P[0], L[1] = Lz->pos[1] - P[1], L[2] = Lz->pos[2] - P[2];
            norm3(L);
            s->tex[n][0] = s0 + dot3(L, T);
            s->tex[n][1] = t0 + dot3(L, B);
            s->tex[n][2] = 1.0f;
            continue;
        }
        if (t->tipo == 0) {
            float a = 0.0f, b = 0.0f, cc = 0.0f, vv[4];
            const float* m = e->m_tex[n];
            switch (t->fila) {
            case 0: a = e->pos[0], b = e->pos[1], cc = e->pos[2]; break;
            case 1: a = e->nrm[0], b = e->nrm[1], cc = e->nrm[2]; break;
            case 3: a = e->bin[0], b = e->bin[1], cc = e->bin[2]; break;
            case 4: a = e->tan[0], b = e->tan[1], cc = e->tan[2]; break;
            default:
                if (t->fila >= 5 && t->fila <= 12) a = e->tex[t->fila - 5][0], b = e->tex[t->fila - 5][1], cc = 1.0f;
                break;
            }
            vv[0] = a, vv[1] = b, vv[2] = t->forma ? cc : 1.0f, vv[3] = 1.0f;
            st[0] = fila4(m, vv[0], vv[1], vv[2], vv[3]);
            st[1] = fila4(m + 4, vv[0], vv[1], vv[2], vv[3]);
            st[2] = t->proy ? fila4(m + 8, vv[0], vv[1], vv[2], vv[3]) : 1.0f;
        } else {
            st[0] = s->clr[t->tipo - 2u][0], st[1] = s->clr[t->tipo - 2u][1], st[2] = 1.0f;
        }
        if (t->post) {
            const float* p = d->val.post[n];
            float u[3];
            if (t->normalizar) norm3(st);
            for (k = 0; k < 3; k++) u[k] = fila4(p + 4 * k, st[0], st[1], st[2], 1.0f);
            memcpy(st, u, sizeof u);
        }
        memcpy(s->tex[n], st, sizeof st);
    }
}

/* ---- el volcado ---- */
typedef struct Sal {
    char* p;
    size_t n, len;
} Sal;
static void pon(Sal* o, const char* fmt, ...) {
    va_list ap;
    int k;
    va_start(ap, fmt);
    k = vsnprintf(o->len < o->n ? o->p + o->len : NULL, o->len < o->n ? o->n - o->len : 0, fmt, ap);
    va_end(ap);
    if (k > 0) o->len += (size_t)k;
}

int gxtev_texto(const GxTevDesc* d, char* out, size_t n) {
    const GxTevForma* f = &d->forma;
    const GxTevValores* v = &d->val;
    Sal o;
    unsigned i;
    o.p = out, o.n = n, o.len = 0;
    if (n) out[0] = 0;
    pon(&o, "TEV n=%u marcas=%x ind=%04x nind=%u clave=%08lx%08lx\n", (unsigned)f->n_etapas, (unsigned)d->marcas, (unsigned)d->ind_etapas,
        (unsigned)d->n_ind, (unsigned long)(gxtev_clave(d) >> 32), (unsigned long)(gxtev_clave(d) & 0xFFFFFFFFu));
    for (i = 0; i < f->n_etapas; i++) {
        const GxTevEtapa* e = &f->etapa[i];
        pon(&o, "E%u c=%u,%u,%u,%u op%u b%u s%u cl%u d%u | a=%u,%u,%u,%u op%u b%u s%u cl%u d%u | sw%u,%u k%u,%u tex%u m%u tc%u can%u\n", i, e->c_a,
            e->c_b, e->c_c, e->c_d, e->c_op, e->c_bias, e->c_esc, e->c_clamp, e->c_dest, e->a_a, e->a_b, e->a_c, e->a_d, e->a_op, e->a_bias,
            e->a_esc, e->a_clamp, e->a_dest, e->swap_ras, e->swap_tex, e->kcsel, e->kasel, e->tex, e->texmap, e->texcoord, e->canal);
    }
    for (i = 0; i < 4; i++) pon(&o, "SW%u %u%u%u%u\n", i, f->swap[i][0], f->swap[i][1], f->swap[i][2], f->swap[i][3]);
    for (i = 0; i < 4; i++)
        pon(&o, "REG%u %d %d %d %d  K%u %u %u %u %u\n", i, v->reg[i][0], v->reg[i][1], v->reg[i][2], v->reg[i][3], i, v->kon[i][0], v->kon[i][1],
            v->kon[i][2], v->kon[i][3]);
    pon(&o, "AC %u %u op%u ref %u %u  DST %u %u\n", f->ac_comp0, f->ac_comp1, f->ac_op, v->ac_ref0, v->ac_ref1, f->dst_alfa, v->dst_alfa);
    pon(&o, "NIEBLA t%u orto%u rango%u a=%.9g c=%.9g bm=%lu bs=%lu color=%u,%u,%u centro=%ld k=", f->niebla, f->niebla_orto, f->niebla_rango,
        (double)v->niebla_a, (double)v->niebla_c, (unsigned long)v->niebla_bm, (unsigned long)v->niebla_bs, v->niebla_color[0], v->niebla_color[1],
        v->niebla_color[2], (long)v->niebla_centro);
    for (i = 0; i < 10; i++) pon(&o, "%u%s", v->niebla_k[i], i < 9 ? "," : "\n");
    for (i = 0; i < 4; i++) {
        const GxTevCanal* c = &f->canal[i];
        pon(&o, "CAN%u us%u mat_vtx%u luz%u amb_vtx%u dif%u at%u luces=%02x  mat=%u amb=%u\n", i, c->usado, c->mat_vtx, c->luz, c->amb_vtx, c->difusa,
            c->atenuacion, c->luces, i < 2 ? v->mat[i][0] * 65536u + v->mat[i][1] * 256u + v->mat[i][2] : v->mat[i & 1u][3],
            i < 2 ? v->amb[i][0] * 65536u + v->amb[i][1] * 256u + v->amb[i][2] : v->amb[i & 1u][3]);
    }
    for (i = 0; i < GXTEV_NTEXGEN; i++) {
        const GxTevTexgen* t = &f->tg[i];
        if (!t->usado) continue;
        pon(&o, "TG%u t%u p%u f%u fila%u emb%u,%u post%u norm%u\n", i, t->tipo, t->proy, t->forma, t->fila, t->emb_src, t->emb_luz, t->post, t->normalizar);
    }
    for (i = 0; i < 8; i++) {
        const GxTevLuz* L = &v->luz[i];
        if (!(L->color[0] | L->color[1] | L->color[2] | L->color[3]) && L->k[0] == 0.0f && L->a[0] == 0.0f) continue;
        pon(&o, "LUZ%u col=%02x%02x%02x%02x a=%.9g,%.9g,%.9g k=%.9g,%.9g,%.9g pos=%.9g,%.9g,%.9g dir=%.9g,%.9g,%.9g\n", i, L->color[0], L->color[1],
            L->color[2], L->color[3], (double)L->a[0], (double)L->a[1], (double)L->a[2], (double)L->k[0], (double)L->k[1], (double)L->k[2],
            (double)L->pos[0], (double)L->pos[1], (double)L->pos[2], (double)L->dir[0], (double)L->dir[1], (double)L->dir[2]);
    }
    return (int)o.len;
}

/* RKO (02/12/26 19:08) — T9.10b (A): la memo de describir (gxtev.h, «la MEMO»): la foto de los registros que lee gxtev_describir y, con la foto igual, las
 * palabras de XF de las post-matrices y luces que la descripción anterior usó. */
static void memo_foto(uint32_t* f, const GxRegFile* r, const GxTevBanco* k) {
    unsigned i, n = 0;
    f[n++] = r->bp[0x00];
    for (i = 0x10; i <= 0x1F; i++) f[n++] = r->bp[i];
    for (i = 0x28; i <= 0x2F; i++) f[n++] = r->bp[i];
    f[n++] = r->bp[0x42];
    for (i = 0xC0; i <= 0xDF; i++) f[n++] = r->bp[i];
    for (i = 0xE8; i <= 0xFD; i++) f[n++] = r->bp[i];
    for (i = 0x09; i <= 0x12; i++) f[n++] = r->xf_reg[i];
    f[n++] = r->xf_reg[0x3F];
    for (i = 0x40; i <= 0x47; i++) f[n++] = r->xf_reg[i];
    for (i = 0x50; i <= 0x57; i++) f[n++] = r->xf_reg[i];
    for (i = 0; i < 4; i++) f[n++] = k->ra[i], f[n++] = k->bg[i], f[n++] = k->kra[i], f[n++] = k->kbg[i];
}

void gxtev_memo_iniciar(GxTevMemo* m) { memset(m, 0, sizeof *m); }

/* con la foto igual: ¿siguen iguales las palabras de XF que se copiaron en val? (las mismas luces y post-matrices usadas: las decide la foto) */
static int memo_xf_igual(const GxTevDesc* d, const GxRegFile* r) {
    unsigned i, c, luces = 0;
    for (i = 0; i < GXTEV_NTEXGEN; i++) {
        const GxTevTexgen* t = &d->forma.tg[i];
        if (!t->usado) continue;
        if (t->post && memcmp(d->val.post[i], &r->xf_mem[0x500 + 4 * (r->xf_reg[0x50 + i] & 0x3Fu)], 12 * sizeof(uint32_t)) != 0) return 0;
        if (t->tipo == 1) luces |= 1u << t->emb_luz;
    }
    for (c = 0; c < 4; c++)
        if (d->forma.canal[c].usado && d->forma.canal[c].luz) luces |= d->forma.canal[c].luces;
    for (i = 0; i < 8; i++) {
        const uint32_t* w = &r->xf_mem[0x600 + 16 * i];
        const GxTevLuz* L = &d->val.luz[i];
        if (!(luces & (1u << i))) continue;
        if (w[3] != ((uint32_t)L->color[0] << 24 | (uint32_t)L->color[1] << 16 | (uint32_t)L->color[2] << 8 | L->color[3])) return 0;
        if (memcmp(L->a, &w[4], sizeof L->a) || memcmp(L->k, &w[7], sizeof L->k) || memcmp(L->pos, &w[10], sizeof L->pos) ||
            memcmp(L->dir, &w[13], sizeof L->dir))
            return 0; /* a, k, pos, dir = palabras 4-15, bit a bit */
    }
    return 1;
}

/* RKO (02/12/26 19:18) — T9.10b (A): varias entradas (los lotes alternan materiales: A, B, A, B…); la última acertada se mira primero y un
 * memcmp con otra entrada sale en las primeras palabras si es otro material */
const GxTevDesc* gxtev_describir_memo(GxTevMemo* m, const GxRegFile* r, const GxTevBanco* k, int* nueva) {
    uint32_t f[GXTEV_MEMO_N];
    unsigned j;
    GxTevMemoEnt* e;
    memo_foto(f, r, k);
    for (j = 0; j < m->n; j++) {
        const unsigned i = j == 0 ? m->ultima : (j <= m->ultima ? j - 1u : j);
        e = &m->e[i];
        if (memcmp(f, e->foto, sizeof f) == 0 && memo_xf_igual(&e->d, r)) {
            m->ultima = (uint8_t)i;
            m->reutiliza++;
            if (nueva) *nueva = 0;
            return &e->d;
        }
    }
    if (m->n < GXTEV_MEMO_ENT) j = m->n++;
    else j = m->sig, m->sig = (uint8_t)((m->sig + 1u) % GXTEV_MEMO_ENT);
    e = &m->e[j];
    memcpy(e->foto, f, sizeof f);
    gxtev_describir(r, k, &e->d);
    m->ultima = (uint8_t)j;
    m->describe++;
    if (nueva) *nueva = 1;
    return &e->d;
}
