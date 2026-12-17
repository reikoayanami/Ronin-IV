/* RKO (27/11/26 16:45) — T9.8 (A): gxestado, el estado del dibujo de GX común a los backends (contrato en gxestado.h). Sale de gxtrad.c
 * (T7.5-T7.24a) tal cual: el código y sus comentarios con historia vienen de allí, con el traductor (t) cambiado por el estado (es).
 * C99 puro: sin x86 ni intrínsecos, sin aurora; BE leído a mano con desplazamientos. */
#include "gxestado.h"

#include <stdlib.h>
#include <string.h>

#define FNV_BASE UINT64_C(0xcbf29ce484222325)
#define FNV_PRIMO UINT64_C(0x00000100000001b3)

static uint32_t be32(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

/* ---- hash del contenido (versión) y tabla de ids ---- */
static uint64_t rotl64(uint64_t x, unsigned r) { return (x << r) | (x >> (64u - r)); }
static uint64_t mezcla(uint64_t v) {
    v *= UINT64_C(0x87c37b91114253d5);
    v = rotl64(v, 31);
    return v * UINT64_C(0x4cf5ad432745937f);
}

uint32_t gxestado_hash(const uint8_t* p, uint32_t n) {
    uint64_t h = UINT64_C(0x9e3779b97f4a7c15) ^ (uint64_t)n, v;
    unsigned i;
    while (n >= 8) {
        v = (uint64_t)p[0] | ((uint64_t)p[1] << 8) | ((uint64_t)p[2] << 16) | ((uint64_t)p[3] << 24) |
            ((uint64_t)p[4] << 32) | ((uint64_t)p[5] << 40) | ((uint64_t)p[6] << 48) | ((uint64_t)p[7] << 56);
        h ^= mezcla(v);
        h = rotl64(h, 27) * 5u + UINT64_C(0x52dce729);
        p += 8;
        n -= 8;
    }
    if (n != 0) {
        v = 0;
        for (i = 0; i < n; i++) v |= (uint64_t)p[i] << (8u * i);
        h ^= mezcla(v);
    }
    h ^= h >> 33; /* fmix64 */
    h *= UINT64_C(0xff51afd7ed558ccd);
    h ^= h >> 33;
    h *= UINT64_C(0xc4ceb9fe1a85ec53);
    h ^= h >> 33;
    return (uint32_t)(h ^ (h >> 32));
}

static uint32_t hash_clave(const uint32_t* k) {
    uint64_t h = FNV_BASE;
    unsigned i, j;
    for (i = 0; i < GXESTADO_NCLAVE; i++)
        for (j = 0; j < 4; j++) {
            h ^= (k[i] >> (8u * j)) & 0xFFu;
            h *= FNV_PRIMO;
        }
    return (uint32_t)(h ^ (h >> 32));
}

static int crecer_ids(GxEstado* es) {
    uint32_t cap = es->cap_ids ? es->cap_ids * 2u : 256u, i;
    GxEstId* nuevo = (GxEstId*)calloc(cap, sizeof *nuevo);
    if (nuevo == NULL) return -1;
    for (i = 0; i < es->cap_ids; i++) {
        const GxEstId* e = &es->ids[i];
        uint32_t h;
        if (!e->usado) continue;
        h = hash_clave(e->clave) & (cap - 1u);
        while (nuevo[h].usado) h = (h + 1u) & (cap - 1u);
        nuevo[h] = *e;
    }
    free(es->ids);
    es->ids = nuevo;
    es->cap_ids = cap;
    return 0;
}

/* id estable de la clave: el mismo mientras viva el estado; los nuevos, en orden de primer uso (determinista) */
GxEstId* gxestado_id(GxEstado* es, const uint32_t clave[GXESTADO_NCLAVE]) {
    uint32_t h;
    if ((es->n_ids + 1u) * 2u > es->cap_ids && crecer_ids(es) != 0) return NULL;
    h = hash_clave(clave) & (es->cap_ids - 1u);
    while (es->ids[h].usado) {
        if (memcmp(es->ids[h].clave, clave, sizeof es->ids[h].clave) == 0) return &es->ids[h];
        h = (h + 1u) & (es->cap_ids - 1u);
    }
    memcpy(es->ids[h].clave, clave, sizeof es->ids[h].clave);
    es->ids[h].usado = 1;
    es->ids[h].id = clave[0] == 1 ? ++es->sig_id_tex : ++es->sig_id_tlut;
    es->ids[h].frame = 0;
    es->ids[h].version = 0;
    es->n_ids++;
    return &es->ids[h];
}

/* versión = hash del contenido, una vez por frame e id */
uint32_t gxestado_version(GxEstado* es, GxEstId* e, const uint8_t* p, uint32_t n) {
    if (e->frame != es->frame) {
        e->version = gxestado_hash(p, n);
        e->frame = es->frame;
        es->st.bytes_hash += n;
    }
    return e->version;
}

/* ---- arrays ---- */
static const uint8_t TAM_COLOR[8] = {2, 3, 4, 2, 3, 4, 4, 4};
static uint32_t tam_comp(uint32_t fmt) { return fmt <= 1 ? 1u : fmt <= 3 ? 2u : 4u; }

/* bytes de un elemento del array del atributo i (como en directo; NBT3: los 9 componentes de NBT) */
static uint32_t tam_elem(unsigned i, const GxVtxAttr* x) {
    if (i == GXDEC_ATTR_POS) return (x->cnt ? 3u : 2u) * tam_comp(x->fmt);
    if (i == GXDEC_ATTR_NRM) return (x->cnt ? 9u : 3u) * tam_comp(x->fmt);
    if (i == GXDEC_ATTR_CLR0 || i == GXDEC_ATTR_CLR1) return TAM_COLOR[x->fmt & 7u];
    return (x->cnt ? 2u : 1u) * tam_comp(x->fmt);
}

/* ---- TLUT y texturas ---- */
int gxestado_ranura_tlut(uint32_t tmem) {
    tmem &= 0x3FFu;
    if (tmem >= 0x200u && tmem < 0x300u && (tmem - 0x200u) % 16u == 0) return (int)((tmem - 0x200u) / 16u);
    if (tmem >= 0x300u && (tmem - 0x300u) % 64u == 0) return 16 + (int)((tmem - 0x300u) / 64u);
    return -1;
}

uint64_t gxestado_tam_textura(uint32_t fmt, uint32_t w, uint32_t h, uint32_t niveles) {
    uint32_t tx, ty, bytes, i;
    uint64_t tot = 0;
    switch (fmt) {
    case 0x0: case 0x8: case 0xE: tx = 8, ty = 8, bytes = 32; break;   /* I4, C4, CMPR */
    case 0x1: case 0x2: case 0x9: tx = 8, ty = 4, bytes = 32; break;   /* I8, IA4, C8 */
    case 0x3: case 0x4: case 0x5: case 0xA: tx = 4, ty = 4, bytes = 32; break; /* IA8, RGB565, RGB5A3, C14X2 */
    case 0x6: tx = 4, ty = 4, bytes = 64; break;                       /* RGBA8 */
    default: return 0;
    }
    for (i = 0; i < niveles; i++) {
        uint32_t mw = i < 32 ? w >> i : 0, mh = i < 32 ? h >> i : 0;
        if (mw == 0) mw = 1;
        if (mh == 0) mh = 1;
        tot += (uint64_t)((mw + tx - 1) / tx) * ((mh + ty - 1) / ty) * bytes;
    }
    return tot;
}

uint32_t gxestado_bp_mapa(unsigned m) { return m < 4 ? 0x80u + m : 0xA0u + (m - 4u); }

uint32_t gxestado_vertices(uint32_t prim, uint32_t n) {
    switch (prim) {
    case 0x80: case 0x88: return n - n % 4u;
    case 0x90: return n - n % 3u;
    case 0x98: case 0xA0: return n < 3u ? 0 : n;
    case 0xA8: return n - n % 2u;
    case 0xB0: return n < 2u ? 0 : n;
    default: return n;
    }
}

unsigned gxestado_tex_pendientes(GxEstado* es) {
    unsigned pend = (unsigned)(es->tex_sucia & es->tex_vista);
    es->tex_sucia = (uint8_t)(es->tex_sucia & ~pend);
    return pend;
}

int gxestado_tex_tlut(GxEstado* es, const GxRegFile* r, unsigned m, int* reemitir) {
    uint32_t b = gxestado_bp_mapa(m), fmt = (r->bp[b + 8] >> 20) & 0xFu, tl = r->bp[b + 0x18], tfmt;
    int rs;
    *reemitir = 0;
    if (fmt != 0x8 && fmt != 0x9 && fmt != 0xA) return -1; /* C4, C8, C14X2: la TLUT de BP 0x98.. */
    rs = gxestado_ranura_tlut(tl);
    if (rs < 0) {
        es->st.tlut_sin_ranura++;
        return -1;
    }
    tfmt = (tl >> 10) & 3u;
    if (es->tlut[rs].fmt != tfmt) {
        /* el formato de la paleta va en la textura (hardware) y en la carga (aurora, y quien la guarde con el formato) */
        es->tlut[rs].fmt = tfmt;
        *reemitir = es->tlut[rs].cargada;
    }
    return rs;
}

/* RKO (28/11/26 02:10) — T9.9b (A): la textura del mapa tal como la lee el hardware (gxestado.h, GxEstTex). Sale de emitir_texobj de gxtrad.c
 * (T7.5 R2) sin cambiar nada: el filtro con mips; max_lod recortado al nivel de 1×1 (lim = 1 + log2(máx(ancho, alto)) niveles: el
 * hardware no tiene más); niveles = max_lod/16 + 1; los bytes en la vista y, si con los mips no caben, sin mips. */
void gxestado_tex_desc(const GxEstado* es, const GxRegFile* r, unsigned m, GxEstTex* t) {
    uint32_t b = gxestado_bp_mapa(m), minf;
    t->bp = b;
    t->mode0 = r->bp[b], t->mode1 = r->bp[b + 4], t->img0 = r->bp[b + 8], t->img3 = r->bp[b + 0x14];
    t->ancho = (t->img0 & 0x3FFu) + 1u, t->alto = ((t->img0 >> 10) & 0x3FFu) + 1u, t->fmt = (t->img0 >> 20) & 0xFu;
    t->fis = (t->img3 & 0x1FFFFFu) << 5;
    minf = (t->mode0 >> 5) & 7u;
    t->filtro_mip = (uint8_t)(minf == 1 || minf == 2 || minf == 5 || minf == 6);
    t->mip = t->filtro_mip, t->fuera = 0, t->max_lod = 0, t->niveles = 1;
    if (t->filtro_mip) {
        uint32_t lim = 1, d = t->ancho > t->alto ? t->ancho : t->alto, mx = (t->mode1 >> 8) & 0xFFu;
        while ((d >>= 1) != 0) lim++;
        if (mx / 16u + 1u > lim) mx = 16u * (lim - 1u);
        t->max_lod = mx;
        t->niveles = mx / 16u + 1u;
    }
    t->tam = gxestado_tam_textura(t->fmt, t->ancho, t->alto, t->niveles);
    t->p = t->tam != 0 && t->tam <= 0xFFFFFFFFu ? gxdec_host(&es->dec.mem, t->fis, (uint32_t)t->tam) : NULL;
    if (t->p == NULL && t->tam != 0 && t->niveles > 1) { /* los mips no caben: sin mips */
        t->mip = 0, t->niveles = 1, t->fuera = 1;
        t->tam = gxestado_tam_textura(t->fmt, t->ancho, t->alto, 1);
        t->p = gxdec_host(&es->dec.mem, t->fis, (uint32_t)t->tam);
    } else if (t->p == NULL) {
        t->fuera = 1;
    }
}

/* ---- XF ---- */
uint32_t gxestado_xf_palabra(const GxRegFile* r, uint32_t a) {
    if (a < GXDEC_XF_MEM) return r->xf_mem[a];
    if (a >= 0x1000u && a < 0x1000u + GXDEC_XF_REG) return r->xf_reg[a - 0x1000u];
    return 0;
}

/* RKO (02/12/26 22:35) — T9.10c (A): la aproximación de las operaciones lógicas con la MEZCLA DE GX (gxtrad.c, cmode0_aurora: WebGPU no tiene
 * operaciones lógicas; GLES2 tampoco). Decisión del usuario (T9.10c, opción b): REESCRITA desde la semántica de GX, sin Dolphin (la tabla de
 * T7.14 salía de Dolphin, GPL: fuera); una sola tabla para aurora, el PC y la Vita (gxgl_logicop_gx de gxgl_estado.c la devuelve tal cual; gxgl,
 * que además puede tocar la salida del fragmento, usa gxgl_logicop). Semántica: GXLogicOp (GXEnum.h del SDK) en el orden de glLogicOp, bit a bit
 * entre s (TEV) y d (EFB). Derivación: build/t910c/a/logicop/derivar.py «gx», búsqueda exhaustiva de lo que el BP 0x41 puede expresar (salida s
 * sin tocar; suma con origen {0, 1, DSTCLR, INVDSTCLR} y destino {0, 1, SRCCLR, INVSRCCLR}, o la resta d − s de GX_BM_SUBTRACT) con el modelo
 * de la mezcla en unorm8 frente a la operación en los 65 536 pares (s, d). RKO (02/12/26 23:15) — T9.10c (A): decisión del usuario tras R,
 * el MISMO criterio que gxgl_logicop (el de B): exacta en las cuatro esquinas (s, d ∈ {0, 255}) > más pares exactos > menor error medio
 * (derivar_b.py «gx» → build/t910c/a/logicop/gx_b.txt; la suma y la resta saturadas son exactas en cualquier mezclador y en las máscaras
 * cuyos bits no se pisan); si ninguna mejora a COPY (dejar s), COPY (mezcla 0). Por fila (S, D en [0, 1]; pares exactos / error medio en
 * niveles de 8 bits): 0 CLEAR 0 + 0 (exacta; aurora la tiene nativa); 1 AND D·S (3588 / 18,7: S − D o D − (1−S), lo exacto, no lo expresa la
 * mezcla de GX: solo tiene d − s); 2 REVAND S·(1−D) (3588 / 18,7: ídem); 3 COPY; 4 INVAND d − s con GX_BM_SUBTRACT (12 866 / 21,1; antes
 * D·(1−S)); 5 NOOP D (exacta; nativa en aurora); 6 XOR S(1−D) + D(1−S) (2332 / 37,4); 7 OR S + D saturada, ONE·ONE (12 866 / 21,1; antes
 * S + D(1−S)); 8 NOR 0 (6561 / 63,75: sin invertir s ninguna es exacta en las esquinas); 9 EQUIV D·S (1291 / 74,8); 10 INV S·(1−D) (1148 /
 * 63,75); 11 REVOR COPY (6561 / 63,75); 12 INVCOPY D·(1−S) (1148 / 63,75); 13 INVOR D (6561 / 63,75); 14 NAND S(1−D) + D(1−S) (2006 / 66,1);
 * 15 SET S + D saturado (32 896 / 42,7).
 * Las que no se pueden expresar bien sin invertir s (NOR, EQUIV, INV, INVCOPY, SET…) las hace exactas o mejores gxgl con la salida del
 * fragmento (gxgl_logicop). En el corpus (120 .dff) el juego no usa ninguna; en directo, la 11 del combate de demostración de G4NJDA (T7.14):
 * con EFB RGB8 la imagen es la misma que con la tabla vieja (s), con otros bytes en el flujo a aurora. */
const uint8_t* gxestado_logicop_aprox(unsigned op) {
    static const uint8_t aprox[16][4] = {/* mezcla, resta, factor de origen, factor de destino (GX_BL_*) */
                                         {1, 0, 0, 0}, {1, 0, 0, 2}, {1, 0, 3, 0}, {0, 0, 1, 0}, {1, 1, 1, 1}, {1, 0, 0, 1},
                                         {1, 0, 3, 3}, {1, 0, 1, 1}, {1, 0, 0, 0}, {1, 0, 0, 2}, {1, 0, 3, 0}, {0, 0, 1, 0},
                                         {1, 0, 0, 3}, {1, 0, 0, 1}, {1, 0, 3, 3}, {1, 0, 1, 1}};
    return aprox[op & 0xFu];
}

/* ---- copias ---- */
/* GXTexFmt de GXSetTexCopyDst a partir de BP 0x52 (y del formato de píxel de PE para las de Z) */
static uint32_t fmt_copia(uint32_t cpv, int z) {
    static const uint8_t COLOR[16] = {0x20, 0x28, 0x22, 0x23, 0x4, 0x5, 0x6, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 6, 6, 6};
    static const uint8_t ZETA[16] = {0x30, 0x11, 0x16, 0x13, 0x16, 0x16, 0x16, 0x16, 0x16, 0x39, 0x3A, 0x13, 0x3C, 0x16, 0x16, 0x16};
    uint32_t f = (((cpv >> 3) & 1u) << 3) | ((cpv >> 4) & 7u);
    if (z) return ZETA[f];
    if (((cpv >> 15) & 3u) == 3u) { /* intensidad: I4, I8, IA4, IA8 y YUVA8 */
        if (f <= 3u) return f;
        if (f == 6u) return 0x26u;
    }
    return COLOR[f];
}

void gxestado_copia(const GxRegFile* r, uint32_t cpv, GxEstCopia* o) {
    uint32_t s0 = r->bp[0x49], s1 = r->bp[0x4A];
    o->cpv = cpv;
    o->x = s0 & 0x3FFu;
    o->y = (s0 >> 10) & 0x3FFu;
    o->ancho = (s1 & 0x3FFu) + 1u;
    o->alto = ((s1 >> 10) & 0x3FFu) + 1u;
    o->mip = (uint8_t)((cpv >> 9) & 1u);
    o->dst_ancho = o->mip ? (o->ancho / 2u ? o->ancho / 2u : 1u) : o->ancho; /* con mipmap, la caja de 2×2 deja la mitad */
    o->dst_alto = o->mip ? (o->alto / 2u ? o->alto / 2u : 1u) : o->alto;
    o->z = (uint8_t)((r->bp[0x43] & 7u) == 3u);
    o->fmt = fmt_copia(cpv, o->z);
    o->fis = (r->bp[0x4B] & 0x1FFFFFu) << 5;
    o->pantalla = (uint8_t)((cpv >> 14) & 1u);
}

/* RKO (13/11/26 07:36) — T7.22b (A): los destinos de las copias del EFB entero (la «copia de pantalla» del juego, scr_copy: 0,0 640×480).
 * Solo se anotan (también en 4:3): con el 16:9, quien los lee con coordenadas de pantalla del juego las lleva corregidas (ancho_uv) */
static void anotar_copia(GxEstado* es, const GxEstCopia* o) {
    if (o->x == 0 && o->y == 0 && o->ancho == 640u && o->alto == 480u) {
        unsigned i;
        for (i = 0; i < 4u && es->copia_pantalla[i] != o->fis; i++) {}
        if (i == 4u) {
            memmove(&es->copia_pantalla[1], &es->copia_pantalla[0], 3u * sizeof es->copia_pantalla[0]);
            es->copia_pantalla[0] = o->fis;
        }
    }
}

/* RKO (11/11/26 19:44) — T7.21a (A): anota la proyección en perspectiva y el viewport vigentes en un dibujo (GxEstado.persp). Solo lee el
 * registro; lo normal es que sea la misma pareja que la del dibujo anterior (una comparación de 12 palabras). */
/* RKO (13/11/26 07:36) — T7.22b (A): + k, la compresión alrededor del centro con la que se dibujó (GxEstPersp.k) */
/* RKO (04/12/26 10:03) — T9.13a (A): + ndib (los dibujos que se anotan de una vez, gxestado_dibujos; gxestado_orden, 1) */
static void anotar_persp(GxEstado* es, const GxRegFile* r, uint32_t ndib, uint32_t nvtx, float k) {
    uint32_t i;
    GxEstPersp* e;
    if (r->xf_reg[0x26] != 0) return; /* ortográfica */
    i = es->persp_ult;
    if (i >= es->n_persp || memcmp(es->persp[i].proy, &r->xf_reg[0x20], sizeof es->persp[i].proy) != 0 ||
        memcmp(es->persp[i].vp, &r->xf_reg[0x1A], sizeof es->persp[i].vp) != 0) {
        for (i = 0; i < es->n_persp; i++)
            if (memcmp(es->persp[i].proy, &r->xf_reg[0x20], sizeof es->persp[i].proy) == 0 &&
                memcmp(es->persp[i].vp, &r->xf_reg[0x1A], sizeof es->persp[i].vp) == 0)
                break;
        if (i == es->n_persp) {
            if (es->n_persp == GXESTADO_NPERSP) {
                es->persp_fuera += ndib;
                return;
            }
            e = &es->persp[es->n_persp++];
            memcpy(e->proy, &r->xf_reg[0x20], sizeof e->proy);
            memcpy(e->vp, &r->xf_reg[0x1A], sizeof e->vp);
            e->dibujos = e->vertices = 0;
            e->k = k;
        }
        es->persp_ult = i;
    }
    es->persp[i].dibujos += ndib;
    es->persp[i].vertices += nvtx;
}

/* ---- RKO (13/11/26 07:36) — T7.22b (A): el 16:9 sin tocar el juego (contrato en gxtrad.h, gxtrad_ancho) ----
 * La técnica. El EFB LÓGICO de aurora sigue en 640×480 (vi::configured_fb_size): el viewport, el scissor y las copias del EFB del
 * juego van en esas coordenadas y aurora las lleva al EFB FÍSICO con una escala X y otra Y (lib/gx/gx.cpp map_logical_viewport y
 * map_logical_scissor; gx_shared.cpp scale_copy_dst y map_logical_copy_rect, el del 0002/0004). El host pone el físico a W×H ≈ 16:9
 * (aurora_comun.cpp, efb_ancho): cada píxel lógico mide W/640 × H/480 y la imagen del juego saldría estirada 4/3 a lo ancho. gxtrad lo
 * compensa con k = (640/480)·(H/W) donde hace falta, y NO cambia nada más:
 *  - escena 3D (perspectiva con el viewport de pantalla entera): P0 y P1 × k → x_ndc × k: con el estirado, píxeles cuadrados y 1/k
 *    más de mundo a los lados (el truco de T7.10, build/t710/panoramica, pero rasterizado ya a 16:9: nítido, sin estirar al presentar);
 *  - HUD (ortográfica de pantalla entera que no cubre la pantalla): viewport y scissor comprimidos por k alrededor de x = 320 → el
 *    4:3 central sin deformar; lo que en la consola quedaba fuera del viewport sigue fuera (no asoma por los lados);
 *  - lo demás, tal cual: pasadas a textura con otro viewport (las sombras de 256×256: región y copia lógicas, se ven bien a cualquier
 *    escala) y el 2D que cubre toda la pantalla (fundidos, destellos, fondos, la copia de pantalla a pantalla entera): a lo ancho.
 * Las dos clases que se tocan llevan la x lógica del juego a 320 + k·(x − 320) (con el viewport de pantalla entera), así que el HUD y
 * la escena siguen casados (un rótulo sobre un luchador, el aura 2D de Naruto). La copia de pantalla (scr_copy, 640×480 lógicos) ya
 * guarda la imagen ancha entera: quien la lee con coordenadas de pantalla calculadas por el juego para 4:3 (GXProject / 640: la
 * refracción; el aura) las lleva corregidas en los vértices, s' = 0,5 + k·(s − 0,5); quien la pinta a pantalla entera (fundido,
 * pantalla de carga), tal cual. La clase se mira en cada dibujo y lo emitido al backend solo se rehace cuando cambia (T9.8: lo emitido,
 * emit_* de gxtrad, es del emisor; la clase y sus valores, de aquí).
 * RKO (27/11/26 17:02) — T9.8 (A): la técnica se escribió para aurora (sus fuentes, arriba), pero no depende de ella: vale para cualquier backend que
 * rasterice el EFB lógico de 640×480 en un objetivo de W×H con una escala por eje (la Vita, 960×544 o 720×408: T9.11). */
#define ANCHO_CX 320.0f   /* centro lógico de la pantalla */
#define ANCHO_VP0 342.0f  /* el desfase del hardware en el origen del viewport y en el scissor */

static float f32_de(uint32_t w) {
    float f;
    memcpy(&f, &w, 4);
    return f;
}
static uint32_t bits_de(float f) {
    uint32_t w;
    memcpy(&w, &f, 4);
    return w;
}
static float absf(float x) { return x < 0.0f ? -x : x; }

/* la proyección, con P0 y P1 × k si clase = ESCENA */
void gxestado_ancho_proy(const GxEstado* es, const GxRegFile* r, unsigned clase, uint32_t out[7]) {
    uint32_t i;
    for (i = 0; i < 7u; i++) {
        uint32_t w = r->xf_reg[0x20 + i];
        if (clase == GXESTADO_CLASE_ESCENA && i < 2u) w = bits_de(f32_de(w) * es->ancho_k);
        out[i] = w;
    }
}

/* el viewport, comprimido por k alrededor de x = 320 si clase = HUD (ancho y origen x); en valores del juego (el desfase de cada
 * backend lo pone el backend: gxtrad, xf_aurora) */
void gxestado_ancho_vp(const GxEstado* es, const GxRegFile* r, unsigned clase, uint32_t out[6]) {
    uint32_t i;
    for (i = 0; i < 6u; i++) {
        uint32_t w = r->xf_reg[0x1A + i];
        if (clase == GXESTADO_CLASE_HUD && i == 0u) w = bits_de(f32_de(w) * es->ancho_k);
        if (clase == GXESTADO_CLASE_HUD && i == 3u) {
            const float c = ANCHO_VP0 + ANCHO_CX;
            w = bits_de(c + es->ancho_k * (f32_de(w) - c));
        }
        out[i] = w;
    }
}

/* el scissor (BP 0x20 arriba | izquierda << 12; 0x21 abajo | derecha << 12; inclusivos, + 342; el BP 0x59 resta 2·hx − 342 en x):
 * con clase = HUD, izquierda y derecha comprimidas por k alrededor de x = 320 hacia fuera (floor / ceil: ningún píxel del 4:3 queda
 * fuera) */
void gxestado_ancho_sc(const GxEstado* es, const GxRegFile* r, unsigned clase, uint32_t* bp20, uint32_t* bp21) {
    uint32_t a = r->bp[0x20], b = r->bp[0x21];
    if (clase == GXESTADO_CLASE_HUD) {
        const float off = 2.0f * (float)(r->bp[0x59] & 0x3FFu) - ANCHO_VP0, base = ANCHO_VP0 + off;
        float izq = (float)((a >> 12) & 0x7FFu) - base, der = (float)((b >> 12) & 0x7FFu) - base + 1.0f;
        int32_t i0, d0;
        izq = ANCHO_CX + es->ancho_k * (izq - ANCHO_CX);
        der = ANCHO_CX + es->ancho_k * (der - ANCHO_CX);
        i0 = (int32_t)izq;
        if ((float)i0 > izq) i0--; /* floor */
        d0 = (int32_t)der;
        if ((float)d0 < der) d0++; /* ceil */
        i0 += (int32_t)base, d0 += (int32_t)base - 1;
        if (i0 < 0) i0 = 0;
        if (d0 < i0) d0 = i0;
        if (d0 > 0x7FF) d0 = 0x7FF;
        a = (a & ~(0x7FFu << 12)) | ((uint32_t)i0 & 0x7FFu) << 12;
        b = (b & ~(0x7FFu << 12)) | ((uint32_t)d0 & 0x7FFu) << 12;
    }
    *bp20 = a;
    *bp21 = b;
}

/* componente c (0 = x) de un atributo de posición o textura en p (BE), con su formato y su fracción */
static float ancho_comp(const uint8_t* p, unsigned fmt, unsigned frac, unsigned c) {
    float v;
    switch (fmt & 7u) {
    case 0: v = (float)p[c]; break;
    case 1: v = (float)(int8_t)p[c]; break;
    case 2: v = (float)(uint16_t)((uint32_t)p[2u * c] << 8 | p[2u * c + 1u]); break;
    case 3: v = (float)(int16_t)((uint32_t)p[2u * c] << 8 | p[2u * c + 1u]); break;
    default: return f32_de(be32(p + 4u * c)); /* f32 (y 5-7, como gxdec) sin fracción */
    }
    return frac ? v / (float)(1u << frac) : v;
}

/* RKO (13/11/26 07:49) — T7.22b (A): ¿es el viewport vigente el de la pantalla entera (640×480 desde 0,0: XF 0x101A = 320, 0x101B = −240, origen
 * 342 + 320 y 342 + 240)? */
static int ancho_vp_entero(const GxRegFile* r) {
    return absf(f32_de(r->xf_reg[0x1A]) - 320.0f) <= 0.25f && absf(f32_de(r->xf_reg[0x1B]) + 240.0f) <= 0.25f &&
           absf(f32_de(r->xf_reg[0x1D]) - (ANCHO_VP0 + ANCHO_CX)) <= 0.5f && absf(f32_de(r->xf_reg[0x1E]) - (ANCHO_VP0 + 240.0f)) <= 0.5f;
}

/* ¿cubre el dibujo ortográfico el viewport entero (x lógica mínima ≤ 0,5 y máxima ≥ 639,5; y igual con 479,5)? Posición directa o
 * indexada, con su matriz (PNMTXIDX del vértice o MATINDEX_A). 0 si algo no se puede leer (se queda en HUD). */
static int ancho_orto_cubre(GxEstado* es, const GxRegFile* r, const GxCmd* c, const GxVtxAttr* at, uint32_t ne) {
    const GxVtxAttr* ps = &at[GXDEC_ATTR_POS];
    const float p0 = f32_de(r->xf_reg[0x20]), p1 = f32_de(r->xf_reg[0x21]), p2 = f32_de(r->xf_reg[0x22]), p3 = f32_de(r->xf_reg[0x23]);
    const float sx = f32_de(r->xf_reg[0x1A]), sy = f32_de(r->xf_reg[0x1B]);
    const float ox = f32_de(r->xf_reg[0x1D]) - ANCHO_VP0, oy = f32_de(r->xf_reg[0x1E]) - ANCHO_VP0;
    float x0 = 1e30f, x1 = -1e30f, y0 = 1e30f, y1 = -1e30f;
    uint32_t v;
    if (ps->tipo == 0) return 0;
    for (v = 0; v < ne; v++) {
        const uint8_t* q = c->vtx + v * c->vsz;
        const uint8_t* e;
        uint32_t m = r->cp[0x30] & 0x3Fu, a;
        float x, y, z, xe, ye, xs, ys;
        if (at[GXDEC_ATTR_PNMTXIDX].tipo) m = q[at[GXDEC_ATTR_PNMTXIDX].desp] & 0x3Fu;
        if (ps->tipo == 1) {
            e = q + ps->desp;
        } else {
            uint32_t idx = ps->tipo == 2 ? q[ps->desp] : ((uint32_t)q[ps->desp] << 8 | q[ps->desp + 1u]);
            if ((ps->tipo == 2 && idx == 0xFFu) || (ps->tipo == 3 && idx == 0xFFFFu)) continue; /* el hardware lo salta */
            e = gxdec_host(&es->dec.mem, (r->cp[0xA0] & 0x3FFFFFFFu) + idx * (r->cp[0xB0] & 0xFFu), 12);
            if (e == NULL) return 0;
        }
        x = ancho_comp(e, ps->fmt, ps->frac, 0);
        y = ancho_comp(e, ps->fmt, ps->frac, 1);
        z = ps->cnt ? ancho_comp(e, ps->fmt, ps->frac, 2) : 0.0f;
        a = 4u * m;
        if (a + 7u >= GXDEC_XF_MEM) return 0;
        xe = f32_de(r->xf_mem[a]) * x + f32_de(r->xf_mem[a + 1u]) * y + f32_de(r->xf_mem[a + 2u]) * z + f32_de(r->xf_mem[a + 3u]);
        ye = f32_de(r->xf_mem[a + 4u]) * x + f32_de(r->xf_mem[a + 5u]) * y + f32_de(r->xf_mem[a + 6u]) * z + f32_de(r->xf_mem[a + 7u]);
        xs = ox + sx * (p0 * xe + p1);
        ys = oy + sy * (p2 * ye + p3);
        if (!(xs == xs) || !(ys == ys)) return 0; /* NaN */
        if (xs < x0) x0 = xs;
        if (xs > x1) x1 = xs;
        if (ys < y0) y0 = ys;
        if (ys > y1) y1 = ys;
    }
    return x0 <= 0.5f && x1 >= 639.5f && y0 <= 0.5f && y1 >= 479.5f;
}

/* ¿qué texturas lee el dibujo en sus etapas del TEV? 0 = ninguna; 1 = alguna que no es una copia de pantalla entera (copia_pantalla);
 * 2 = solo copias de pantalla. RKO (13/11/26 20:50) — T7.24a (A): en *copia (si no es NULL), 1 si alguna etapa lee una copia de pantalla */
static unsigned ancho_texturas(const GxEstado* es, const GxRegFile* r, unsigned* copia) {
    uint32_t g = r->bp[0x00], ntev = ((g >> 10) & 15u) + 1u, i, alguna = 0, otra = 0, lee_copia = 0;
    for (i = 0; i < ntev; i++) {
        uint32_t o = r->bp[0x28 + i / 2u] >> (12u * (i & 1u)), dir, j;
        if (!(o & 0x40u)) continue;
        alguna = 1;
        dir = (r->bp[gxestado_bp_mapa(o & 7u) + 0x14] & 0x1FFFFFu) << 5;
        for (j = 0; j < 4u && (es->copia_pantalla[j] != dir || dir == 0); j++) {}
        if (j == 4u) otra = 1;
        else lee_copia = 1;
    }
    if (copia != NULL) *copia = lee_copia;
    return !alguna ? 0u : otra ? 1u : 2u;
}

/* RKO (13/11/26 08:06) — T7.22b (A): la clase del FRAME. Hasta la v4 había una pasada previa de gxdec (sobre una copia del decodificador, parada en el
 * primer dibujo con color a pantalla entera: 3D → escena, 2D → MENÚ; regla de B de las 07:45). Fuera en la v5 (B, AVISOS 08:03): llamaba
 * ESCENA al título y a los carteles 対戦 (el 3D se pinta antes del cartel 2D) y costaba una decodificación más; el criterio que queda es
 * el de la imagen a pantalla entera del frame anterior (ancho_clase, gxestado_frame). */

/* la clase del dibujo (gxtrad.h), con el estado VIGENTE al dibujar (nunca al escribir la proyección: HSD_ShadowStartRender escribe su
 * ortográfica con el viewport de 640 de la cámara anterior y pone el de 256 después; mirarlo al escribir era la «banda negra» de T7.10,
 * B 07:41).
 * RKO (13/11/26 07:49) — T7.22b (A): la regla de B (07:45, versión 2), que sustituye a la provisional de las 07:43 (ortográfica = HUD salvo lo que
 * cubre el ancho sin textura o con la copia de pantalla; con ella el título salía bien, pero en el combate un 2D con textura a pantalla
 * entera se quedaba en el centro):
 *  (0) viewport que no es el de pantalla entera → tal cual (sombras de 256);
 *  (d) ortográfica que cubre el viewport y lee una copia de pantalla (pantalla de carga congelada, fundido entre rondas) → tal cual, en
 *      cualquier frame: la copia ya trae la imagen física entera;
 *  (b) frame MENÚ → todo al 4:3 central (HUD: viewport y scissor × k), también los modelos 3D: franjas a los lados;
 *  (c) frame ESCENA → perspectiva a lo ancho; ortográfica que cubre el viewport (borrados de Z, fundidos, destellos) → tal cual;
 *      el resto → HUD.
 * RKO (13/11/26 08:06) — T7.22b (A): «v5», la que queda (B, AVISOS 08:03, y A): (0) igual; (1) perspectiva → ESCENA (a lo ancho) o, en un frame
 * MENÚ, HUD; (2) ortográfica que cubre el viewport sin escribir color, sin textura o con la copia de pantalla → tal cual; (3) con una
 * textura propia → HUD, y el frame siguiente es MENÚ; (4) el resto → HUD. Frame MENÚ = el anterior pintó (3); lo mide B: en el combate
 * no sale nunca (solo en el título, los menús, los carteles 対戦 y las pantallas de final). */
/* RKO (13/11/26 07:53) — T7.22b (A): (c) con un matiz, «versión 3»: en un frame de escena, la ortográfica que cubre el viewport con una
 * textura que NO es la copia de pantalla (una imagen: el fondo y el logotipo del título, que el juego dibuja en frames con 3D) va al
 * 4:3 central (HUD): con la versión 2 el título salía estirado (build/t722b/a/mont/v2_1-4.png). Sin textura (borrados de Z, fundidos,
 * destellos) o con la copia de pantalla, a lo ancho. */
/* RKO (13/11/26 20:50) — T7.24a (A): el marcador estirado (gxtrad.h, gxtrad_marcador): en un frame de escena (no MENÚ) y mientras no se haya pintado en
 * él una imagen a pantalla entera, la regla 4 (el HUD) va tal cual salvo lo que lee la copia de pantalla (casado con la escena 3D).
 * Las demás reglas no cambian: la clase del frame (MENÚ) y sus fuentes son las mismas con centrado y con estirado. */
static unsigned ancho_hud(GxEstado* es, unsigned lee_copia) {
    if (es->ancho_estirar && !es->ancho_menu && !es->st.ancho_imagen && !lee_copia) {
        es->st.ancho_estirados++;
        return GXESTADO_CLASE_TAL;
    }
    return GXESTADO_CLASE_HUD;
}

static unsigned ancho_clase(GxEstado* es, const GxRegFile* r, const GxCmd* c, const GxVtxAttr* at, uint32_t ne) {
    const int orto = r->xf_reg[0x26] != 0;
    unsigned tex, copia = 0;
    if (!ancho_vp_entero(r)) return GXESTADO_CLASE_TAL;
    if (!orto) return es->ancho_menu ? GXESTADO_CLASE_HUD : GXESTADO_CLASE_ESCENA;
    /* RKO (13/11/26 08:02) — T7.22b (A): sin escritura de color (BP 0x41 sin el bit 3) la textura no cuenta: los borrados de Z de fn_800D3EBC y
     * fn_800D3CC8 dejan el mapa 0 apuntando a lo que fuera (B, AVISOS 07:58) y tienen que ir a lo ancho */
    tex = (r->bp[0x41] & 8u) ? ancho_texturas(es, r, &copia) : 0u;
    if (tex == 2u) return ancho_orto_cubre(es, r, c, at, ne) ? GXESTADO_CLASE_TAL : GXESTADO_CLASE_HUD; /* (d) */
    if (tex == 1u) {
        /* RKO (13/11/26 07:57) — T7.22b (A): una imagen (textura que no es la copia) que cubre el viewport: se anota (GxEstadoStats.ancho_imagen)
         * y va al centro. RKO (13/11/26 08:01): y el frame siguiente es de MENÚ (gxestado_frame): el título es frame de escena (su primer dibujo con
         * color es 3D) y, con la v3, sus rayos 3D salían por las franjas. Según el inventario de B (AVISOS 07:58), en los frames de escena
         * estas imágenes solo salen en la escena 3 (título, pantallas de final y de ranking: menús que pintan un modelo 3D pequeño antes del
         * fondo); en el combate, nunca (allí lo que cubre el viewport son los borrados de Z y la copia de pantalla redibujada) */
        /* RKO (13/11/26 20:50) — T7.24a (A): la imagen a pantalla entera sigue al centro; el resto, según el marcador (ancho_hud) */
        if (!es->st.ancho_imagen && ancho_orto_cubre(es, r, c, at, ne)) {
            es->st.ancho_imagen = 1;
            return GXESTADO_CLASE_HUD;
        }
        return ancho_hud(es, copia);
    }
    if (es->ancho_menu) return GXESTADO_CLASE_HUD;
    return ancho_orto_cubre(es, r, c, at, ne) ? GXESTADO_CLASE_TAL : ancho_hud(es, 0); /* T7.24a (A): ídem */
}

/* ¿lee el dibujo una copia de pantalla entera? Máscara de los atributos TEXn cuyas coordenadas hay que corregir; en uv[n], la matriz del
 * texgen que las lee (60 = la identidad) y si es STQ. Las lecturas que no se pueden corregir, a st.ancho_uv_no y ancho_uv_por.
 * RKO (13/11/26 08:04) — T7.22b (A): también con una matriz de textura que no es la identidad (la refracción de fn_8014DC18 y los efectos de
 * fn_80147F94 leen con GX_TG_MTX2x4 desde TEX0/TEX1 y TEXMTX0, que comparten dos texgens: por eso se corrige la coordenada del vértice y
 * no la matriz). Se puede si la fila 0 depende de s (m00 ≠ 0) y, con STQ, q no depende de s (m20 = 0); y si esa coordenada no la lee
 * también otro texgen para otra textura. */
typedef struct { uint32_t mtx; uint8_t proj; } AnchoUv;
/* RKO (11/12/26 12:33) — T9.19 (A): las coordenadas de textura que leen las etapas del TEV con una copia de pantalla (copia_tc) y con otra
 * textura (otra_tc): el primer bucle de ancho_uv_mascara, aparte (lo usa también gxestado_ancho_bloque). Solo lee */
static void ancho_tc(const GxEstado* es, const GxRegFile* r, uint32_t* copia_tc, uint32_t* otra_tc) {
    uint32_t g = r->bp[0x00], ntev = ((g >> 10) & 15u) + 1u, i;
    *copia_tc = 0, *otra_tc = 0;
    for (i = 0; i < ntev; i++) {
        uint32_t o = r->bp[0x28 + i / 2u] >> (12u * (i & 1u)), dir, j;
        if (!(o & 0x40u)) continue;
        dir = (r->bp[gxestado_bp_mapa(o & 7u) + 0x14] & 0x1FFFFFu) << 5;
        for (j = 0; j < 4u && (es->copia_pantalla[j] != dir || dir == 0); j++) {}
        if (j < 4u) *copia_tc |= 1u << ((o >> 3) & 7u);
        else *otra_tc |= 1u << ((o >> 3) & 7u);
    }
}
static uint32_t ancho_uv_mascara(GxEstado* es, const GxRegFile* r, const GxVtxAttr* at, AnchoUv uv[8]) {
    uint32_t g = r->bp[0x00], ntg = g & 15u, i, mask = 0, copia_tc = 0, otra_tc = 0;
    if (es->copia_pantalla[0] == 0) return 0;
    ancho_tc(es, r, &copia_tc, &otra_tc); /* T9.19 (A): el mismo bucle de antes, aparte */
    for (i = 0; i < 8u; i++) {
        uint32_t tg, src, mtx, j, a;
        unsigned por = 4u;
        if (!(copia_tc & (1u << i))) continue;
        tg = r->xf_reg[0x40 + i];
        src = (tg >> 7) & 0x1Fu;
        mtx = i < 4u ? (r->cp[0x30] >> (6u + 6u * i)) & 0x3Fu : (r->cp[0x40] >> (6u * (i - 4u))) & 0x3Fu;
        a = 4u * mtx;
        if (((tg >> 4) & 7u) != 0 || src < 5u || src > 12u) por = 0u;
        else if (at[GXDEC_ATTR_TEX0MTXIDX + i].tipo != 0 || (otra_tc & (1u << i))) por = 1u;
        else if (mtx != 60u && (a + 11u >= GXDEC_XF_MEM || f32_de(r->xf_mem[a]) == 0.0f || ((tg & 2u) && f32_de(r->xf_mem[a + 8u]) != 0.0f)))
            por = 1u;
        else if (at[GXDEC_ATTR_TEX0 + (src - 5u)].tipo != 1) por = 2u;
        for (j = 0; por == 4u && j < ntg && j < 8u; j++) /* la misma coordenada, para otra textura */
            if (j != i && (otra_tc & (1u << j)) && ((r->xf_reg[0x40 + j] >> 7) & 0x1Fu) == src) por = 1u;
        if (por < 4u) {
            es->st.ancho_uv_no++;
            es->st.ancho_uv_por[por]++;
            continue;
        }
        mask |= 1u << (src - 5u);
        uv[src - 5u].mtx = mtx, uv[src - 5u].proj = (uint8_t)((tg >> 1) & 1u);
    }
    return mask;
}

/* La coordenada s de los TEXn de la máscara (copia de los vértices en es->vbuf), para que lo que lee el texgen, u = (fila 0 · (s, t, 1, 1))
 * / q (q = fila 2 · (s, t, 1, 1) con STQ; 1 con ST), pase a ser 0,5 + k·(u − 0,5): s' = s + (u' − u)·q / m00. Con la identidad,
 * s' = 0,5 + k·(s − 0,5). */
static const uint8_t* ancho_uv_reescribir(GxEstado* es, const GxRegFile* r, const GxCmd* c, const GxVtxAttr* at, uint32_t ne,
                                          uint32_t mask, const AnchoUv uv[8]) {
    const uint32_t tam = ne * c->vsz;
    uint32_t v, i;
    if (tam > es->vcap) {
        uint8_t* nb = (uint8_t*)realloc(es->vbuf, tam);
        if (nb == NULL) return NULL;
        es->vbuf = nb, es->vcap = tam;
    }
    memcpy(es->vbuf, c->vtx, tam);
    for (i = 0; i < 8u; i++) {
        const GxVtxAttr* a = &at[GXDEC_ATTR_TEX0 + i];
        float m[4] = {1.0f, 0.0f, 0.0f, 0.0f}, n[4] = {0.0f, 0.0f, 1.0f, 0.0f};
        uint32_t j;
        if (!(mask & (1u << i))) continue;
        if (uv[i].mtx != 60u)
            for (j = 0; j < 4u; j++) m[j] = f32_de(r->xf_mem[4u * uv[i].mtx + j]), n[j] = f32_de(r->xf_mem[4u * uv[i].mtx + 8u + j]);
        for (v = 0; v < ne; v++) {
            uint8_t* p = es->vbuf + v * c->vsz + a->desp;
            const float s = ancho_comp(p, a->fmt, a->frac, 0), tt = a->cnt ? ancho_comp(p, a->fmt, a->frac, 1) : 0.0f;
            const float q = uv[i].proj ? n[0] * s + n[1] * tt + n[2] + n[3] : 1.0f;
            float u, s2;
            if (q == 0.0f) continue;
            u = (m[0] * s + m[1] * tt + m[2] + m[3]) / q;
            s2 = s + (0.5f + es->ancho_k * (u - 0.5f) - u) * q / m[0];
            if ((a->fmt & 7u) >= 4u) {
                const uint32_t w = bits_de(s2);
                p[0] = (uint8_t)(w >> 24), p[1] = (uint8_t)(w >> 16), p[2] = (uint8_t)(w >> 8), p[3] = (uint8_t)w;
            } else {
                static const float LIM[4][2] = {{0.0f, 255.0f}, {-128.0f, 127.0f}, {0.0f, 65535.0f}, {-32768.0f, 32767.0f}};
                float f = s2 * (float)(1u << a->frac);
                int32_t k;
                f = f < LIM[a->fmt][0] ? LIM[a->fmt][0] : f > LIM[a->fmt][1] ? LIM[a->fmt][1] : f;
                k = (int32_t)(f < 0.0f ? f - 0.5f : f + 0.5f);
                if (a->fmt < 2u) p[0] = (uint8_t)k;
                else p[0] = (uint8_t)((uint32_t)k >> 8), p[1] = (uint8_t)k;
            }
        }
    }
    return es->vbuf;
}

int gxestado_ancho(GxEstado* es, int activo, float k) {
    int cambia;
    if (!activo || !(k > 0.0f && k <= 2.0f)) activo = 0, k = 1.0f;
    cambia = k != es->ancho_k;
    es->ancho = (uint8_t)(activo != 0);
    es->ancho_k = k;
    return cambia;
}

void gxestado_marcador(GxEstado* es, int estirado) { es->ancho_estirar = (uint8_t)(estirado != 0); }

/* ---- el recorrido ---- */
typedef struct {
    GxEstado* es;
    GxEstVisitante v;
    void* ud;
} Recorrido;

/* lo que el estado hace con un BP de textura (vistos y sucios) */
/* RKO (27/11/26 19:03) — T9.8 (A2): el cuerpo, en gxestado.h (gxestado_bp_textura: gxestado_orden lo integra en el backend) */
static void bp_textura(GxEstado* es, uint32_t reg) { gxestado_bp_textura(es, reg); }

/* BP 0x65: carga de TLUT en una ranura (el tamaño de la región va en bloques de 16 entradas) */
static int bp_tlut(GxEstado* es, const GxRegFile* r, uint32_t valor, uint32_t* entradas) {
    uint32_t n = ((valor >> 10) & 0x7FFu) * 16u;
    int s = gxestado_ranura_tlut(valor);
    *entradas = n;
    if (s < 0) {
        es->st.tlut_sin_ranura++;
        return -1;
    }
    es->tlut[s].dir = (r->bp[0x64] & 0x1FFFFFu) << 5;
    es->tlut[s].entradas = n;
    es->tlut[s].cargada = 1;
    return s;
}

/* las texturas pendientes de un dibujo, sin emitir: el formato de las paletas (gxestado_tex_tlut) */
static void resolver_texturas(GxEstado* es, const GxRegFile* r) {
    unsigned m, pend = gxestado_tex_pendientes(es);
    int reemitir;
    for (m = 0; m < 8; m++)
        if (pend & (1u << m)) (void)gxestado_tex_tlut(es, r, m, &reemitir);
}
void gxestado_tex_resolver(GxEstado* es, const GxRegFile* r) { resolver_texturas(es, r); }

/* RKO (27/11/26 19:00) — T9.8 (A2): el cuerpo del recorrido, como paso suelto (gxestado_orden en gxestado.h) para el backend que pasa la FIFO
 * por gxdec con su propio visitante (gxtrad: una llamada indirecta menos por orden). Lo mismo que hacía recorrer(), sin el visitante. */
int gxestado_orden_aplicar(GxEstado* es, const GxRegFile* r, const GxCmd* c, GxEstOrden* o) {
    switch (c->tipo) {
    case GXDEC_XF_INDX:
        o->indx_array = 12u + c->indx;
        o->indx_nec = (uint64_t)c->indice * (r->cp[0xB0 + o->indx_array] & 0xFFu) + 4u * c->xf_n;
        break;
    case GXDEC_BP:
        if (c->reg == 0x52) {
            gxestado_copia(r, c->valor, &o->copia);
            if (o->copia.pantalla) es->fin_frame++; /* copia de pantalla: fin de frame */
            else anotar_copia(es, &o->copia);
        } else if (c->reg == 0x65) {
            o->tlut_ranura = bp_tlut(es, r, c->valor, &o->tlut_entradas);
        } else {
            bp_textura(es, c->reg);
        }
        break;
    case GXDEC_DIBUJO: {
        AnchoUv uv[8];
        uint32_t uvm = 0;
        unsigned i;
        o->ne = gxestado_vertices(c->prim, c->nvtx);
        if (o->ne == 0) {
            es->st.dibujos_quitados++;
            return 0;
        }
        gxdec_vtx(r, c->vat, o->at);
        o->clase = GXESTADO_CLASE_TAL;
        o->uv_vtx = NULL;
        /* RKO (13/11/26 07:36) — T7.22b (A): con el 16:9, la clase del dibujo y las coordenadas de la copia de pantalla («16:9», arriba) */
        if (es->ancho) {
            o->clase = ancho_clase(es, r, c, o->at, o->ne);
            es->st.ancho_dib[o->clase]++;
            if (o->clase != GXESTADO_CLASE_TAL) uvm = ancho_uv_mascara(es, r, o->at, uv);
        }
        o->k = o->clase != GXESTADO_CLASE_TAL ? es->ancho_k : 1.0f;
        anotar_persp(es, r, 1u, o->ne, o->k); /* RKO (11/11/26 19:44) — T7.21a (A): solo anota */
        for (i = 0; i < GXDEC_ATTR_POS; i++) o->array_nec[i] = 0;
        for (i = GXDEC_ATTR_POS; i < GXDEC_NATTR; i++) {
            uint64_t mx, paso, nec, elem;
            o->array_nec[i] = 0;
            if (o->at[i].tipo < 2 || c->idx_min[i] > c->idx_max[i]) continue;
            mx = c->idx_max[i];
            paso = r->cp[0xB0 + o->at[i].array] & 0xFFu;
            elem = tam_elem(i, &o->at[i]);
            nec = (mx + 1u) * paso;
            if (mx * paso + elem > nec) nec = mx * paso + elem; /* paso menor que el elemento */
            o->array_nec[i] = nec;
        }
        if (uvm != 0) {
            o->uv_vtx = ancho_uv_reescribir(es, r, c, o->at, o->ne, uvm, uv);
            if (o->uv_vtx != NULL) es->st.ancho_uv++;
            else es->st.ancho_uv_no++, es->st.ancho_uv_por[3]++;
        }
        break;
    }
    default:
        break;
    }
    return 1;
}

/* RKO (04/12/26 10:03) — T9.13a (A): gxestado.h, gxestado_dibujos */
void gxestado_dibujos(GxEstado* es, const GxRegFile* r, uint32_t n_vacios, uint32_t n, uint32_t ne) {
    es->st.dibujos_quitados += n_vacios;
    if (n != 0) anotar_persp(es, r, n, ne, 1.0f);
}
/* RKO (11/12/26 12:33) — T9.19 (A): gxestado.h, gxestado_ancho_bloque y gxestado_dibujos_ancho. La clase sale como en ancho_clase por las ramas
 * que no miran los vértices ni el VAT: sin 16:9 o viewport que no es el de pantalla entera → TAL; perspectiva → ESCENA (HUD en un frame de
 * MENÚ). La ortográfica mira vértices y texturas (y anota ancho_imagen): dibujo a dibujo. Con clase ≠ TAL, gxestado_orden llama a
 * ancho_uv_mascara, que no cambia nada solo si ninguna etapa lee una copia de pantalla (copia_tc = 0): si alguna la lee, dibujo a dibujo */
int gxestado_ancho_bloque(const GxEstado* es, const GxRegFile* r, unsigned* clase, float* k) {
    uint32_t copia_tc = 0, otra_tc = 0;
    *clase = GXESTADO_CLASE_TAL, *k = 1.0f;
    if (!es->ancho || !ancho_vp_entero(r)) return 1;
    if (r->xf_reg[0x26] != 0) return 0;
    *clase = es->ancho_menu ? GXESTADO_CLASE_HUD : GXESTADO_CLASE_ESCENA, *k = es->ancho_k;
    if (es->copia_pantalla[0] != 0) ancho_tc(es, r, &copia_tc, &otra_tc);
    return copia_tc == 0;
}
void gxestado_dibujos_ancho(GxEstado* es, const GxRegFile* r, uint32_t n_vacios, uint32_t n, uint32_t ne, unsigned clase, float k) {
    es->st.dibujos_quitados += n_vacios;
    if (n != 0) {
        if (es->ancho) es->st.ancho_dib[clase] += n;
        anotar_persp(es, r, n, ne, k);
    }
}

static int recorrer(void* ud, const GxRegFile* r, const GxCmd* c) {
    Recorrido* rc = (Recorrido*)ud;
    GxEstado* es = rc->es;
    GxEstOrden o;
    int ret;
    if (!gxestado_orden(es, r, c, &o)) return 0;
    ret = rc->v != NULL ? rc->v(rc->ud, es, r, c, &o) : 0;
    gxestado_orden_fin(es, r, c); /* lo que el visitante no resolvió en su sitio */
    return ret;
}

/* RKO (07/11/26 08:08) — T7.19 (B): el visitante del análisis lleva lo mismo que el recorrido deja en el estado serializable, y nada más: el
 * mapa de TLUT (BP 0x65), los mapas de textura vistos y pendientes (BP de textura) y, en cada dibujo que sale, el formato de TLUT de las
 * paletas de los mapas pendientes. Sin salida, sin hashes y sin arrays ni ids (son del render y gxtrad_restaurar_todo los rehace).
 * T9.8 (A): tampoco anota perspectivas, destinos de copias de pantalla ni el 16:9 (gxtrad_analizar no lo hacía: sigue igual). Si el
 * recorrido cambia lo que guarda en el estado serializable, este tiene que cambiar igual: test_estado_gx compara los dos estados frame
 * a frame en la FIFO completa, en la de varios frames y en el fuzz. */
static int recorrer_analisis(void* ud, const GxRegFile* r, const GxCmd* c) {
    GxEstado* es = (GxEstado*)ud;
    if (c->tipo == GXDEC_BP) {
        uint32_t reg = c->reg, n;
        if (reg == 0x52) {
            if (c->valor & (1u << 14)) es->fin_frame++;
        } else if (reg == 0x65) {
            (void)bp_tlut(es, r, c->valor, &n);
        } else {
            bp_textura(es, reg);
        }
    } else if (c->tipo == GXDEC_DIBUJO) {
        if (gxestado_vertices(c->prim, c->nvtx) == 0) { /* lo que el recorrido quita */
            es->st.dibujos_quitados++;
            return 0;
        }
        resolver_texturas(es, r);
    }
    return 0;
}

/* ---- API ---- */
void gxestado_iniciar(GxEstado* es) {
    memset(es, 0, sizeof *es);
    gxdec_iniciar(&es->dec, NULL);
    es->ancho_k = 1.0f; /* RKO (13/11/26 07:36) — T7.22b (A): 4:3 */
}

void gxestado_cerrar(GxEstado* es) {
    free(es->ids);
    es->ids = NULL;
    es->n_ids = es->cap_ids = 0;
    free(es->vbuf); /* RKO (13/11/26 07:36) — T7.22b (A) */
    es->vbuf = NULL;
    es->vcap = 0;
}

void gxestado_mem(GxEstado* es, const GxMemView* mem) {
    if (mem != NULL)
        es->dec.mem = *mem;
    else
        memset(&es->dec.mem, 0, sizeof es->dec.mem);
}

/* RKO (27/11/26 19:00) — T9.8 (A2): gxestado_frame en tres pasos (empezar, gxdec_run con gxestado_orden + visitante + gxestado_orden_fin,
 * acabar) para el backend que recorre con su propio visitante de gxdec (gxestado.h, «EL RECORRIDO») */
void gxestado_frame_empezar(GxEstado* es, const GxMemView* mem) {
    es->frame++;
    gxestado_mem(es, mem);
    es->dec.hash = FNV_BASE; /* hash del frame, como el backend nulo */
    es->fin_frame = 0;
    memset(&es->st, 0, sizeof es->st);
    es->n_persp = es->persp_ult = es->persp_fuera = 0; /* RKO (11/11/26 19:44) — T7.21a (A) */
    /* RKO (13/11/26 07:49) — T7.22b (A): con el 16:9, la clase del frame antes de recorrerlo */
    if (es->ancho) {
        /* RKO (13/11/26 08:01) — T7.22b (A): MENÚ si el frame anterior pintó una imagen a pantalla entera (ancho_clase, «v4»; desde la v5,
         * RKO 13/11/26 08:06, el único criterio) */
        es->ancho_menu = es->ancho_imagen_ant;
        if (es->ancho_menu) es->st.ancho_frames_menu++;
        else if (es->ancho_estirar) es->st.ancho_hud_estirado = 1; /* RKO (13/11/26 20:50) — T7.24a (A) */
    }
    es->tex_sucia |= es->tex_vista; /* versión nueva una vez por frame: el contenido puede haber cambiado sin tocar los BP */
}

void gxestado_frame_acabar(GxEstado* es, int rc) {
    es->rc = rc;
    es->ancho_imagen_ant = (uint8_t)(es->ancho && es->st.ancho_imagen); /* RKO (13/11/26 08:01) — T7.22b (A) */
}

int gxestado_frame(GxEstado* es, const uint8_t* fifo, uint32_t len, const GxMemView* mem, GxEstVisitante v, void* ud) {
    Recorrido rc;
    gxestado_frame_empezar(es, mem);
    rc.es = es, rc.v = v, rc.ud = ud;
    gxestado_frame_acabar(es, gxdec_run(&es->dec, fifo, len, recorrer, &rc));
    return es->rc;
}

int gxestado_analizar(GxEstado* es, const uint8_t* fifo, uint32_t len, const GxMemView* mem) {
    es->frame++; /* como gxestado_frame: el frame cuenta aunque no se dibuje */
    gxestado_mem(es, mem);
    es->dec.hash = FNV_BASE; /* el hash de la FIFO del frame sale igual que dibujando (lockstep durante la resimulación) */
    es->fin_frame = 0;
    memset(&es->st, 0, sizeof es->st);
    es->tex_sucia |= es->tex_vista;
    es->rc = gxdec_run(&es->dec, fifo, len, recorrer_analisis, es);
    return es->rc;
}

void gxestado_restaurar_registro(GxEstado* es, const GxRegFile* r) {
    unsigned m;
    es->dec.r = *r;
    es->tex_vista = 0;
    for (m = 0; m < 8; m++)
        if (r->bp[gxestado_bp_mapa(m) + 0x14] != 0) es->tex_vista |= (uint8_t)(1u << m);
    es->tex_sucia = es->tex_vista;
}

void gxestado_poner(GxEstado* es, const GxRegFile* r, const GxEstTlut tlut[GXESTADO_NTLUT], uint8_t tex_vista) {
    es->dec.r = *r;
    if (es->tlut != tlut) memcpy(es->tlut, tlut, sizeof es->tlut); /* (tlut puede ser el del propio estado) */
    es->tex_vista = tex_vista;
    es->tex_sucia = tex_vista;
}

/* ---- el viewport y el scissor del juego (T9.8: para los backends que no los toman en el dialecto del hardware) ---- */
void gxestado_viewport(const GxRegFile* r, float out[6]) {
    out[0] = f32_de(r->xf_reg[0x1A]);
    out[1] = f32_de(r->xf_reg[0x1B]);
    out[2] = f32_de(r->xf_reg[0x1C]);
    out[3] = f32_de(r->xf_reg[0x1D]) - ANCHO_VP0;
    out[4] = f32_de(r->xf_reg[0x1E]) - ANCHO_VP0;
    out[5] = f32_de(r->xf_reg[0x1F]);
}

void gxestado_scissor(const GxRegFile* r, int32_t out[4]) {
    const int32_t dx = 2 * (int32_t)(r->bp[0x59] & 0x3FFu), dy = 2 * (int32_t)((r->bp[0x59] >> 10) & 0x3FFu);
    out[0] = (int32_t)((r->bp[0x20] >> 12) & 0x7FFu) - dx;
    out[1] = (int32_t)(r->bp[0x20] & 0x7FFu) - dy;
    out[2] = (int32_t)((r->bp[0x21] >> 12) & 0x7FFu) - dx;
    out[3] = (int32_t)(r->bp[0x21] & 0x7FFu) - dy;
}
