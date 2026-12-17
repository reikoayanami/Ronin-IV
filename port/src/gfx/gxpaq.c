/* RKO (27/11/26 23:02) — T9.9a (A): gxpaq, la geometría en paquetes de dibujo (contrato y porqués en gxpaq.h; ADR 008, fila T9.9a).
 *
 * C99 puro, solo libc. El camino caliente no reserva memoria por vértice: las arenas del frame (vértices, ranuras, índices, paleta,
 * dibujos, estados) crecen a saltos y se conservan entre frames; la caché de DL reserva por entrada nueva (un fallo), nunca en un acierto.
 * Big-endian de la FIFO y de la RAM de consola, leído a mano con desplazamientos (vale igual en x86-64 y en el ARM de la Vita). */
#include "gxpaq.h"
#include "gxtex.h" /* RKO (04/12/26 10:05) — T9.13a (A): gxtex_iguales (la comparación de B), para validar la caché contra copia */

#include <stdlib.h>
#include <string.h>

/* el vértice canónico va en el orden del host y el contrato dice little-endian: los dos hosts (x86-64 y el Cortex-A9 de la Vita) lo son */
#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__)
#if __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__
#error "gxpaq: el vértice canónico es little-endian (x86-64 y la Vita); en un host big-endian habría que darle la vuelta al escribirlo"
#endif
#endif

#define GXPAQ_SALTO 0x50415131    /* el visitante corta gxdec_run tras un acierto de la caché de DL (no es un código de gxdec: > 0) */
#define GXPAQ_SIN_MEM 0x50415132  /* sin memoria: gxpaq_frame devuelve GXPAQ_ERR_MEMORIA */
#define SIN_OFF 0xFFFFFFFFu
#ifdef GXPAQ_DIAG /* diagnóstico (solo builds a mano para medir): qué registro corta cada lote por estado y qué suceso */
uint32_t gxpaq_diag_corte[GXPAQ_NREG], gxpaq_diag_todos[GXPAQ_NREG], gxpaq_diag_suceso[256];
static uint8_t diag_ult_suceso;
#endif

static uint32_t be16(const uint8_t* p) { return ((uint32_t)p[0] << 8) | (uint32_t)p[1]; }
static uint32_t be32(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}
static uint32_t fbits(float f) {
    uint32_t w;
    memcpy(&w, &f, 4);
    return w;
}

/* RKO (04/12/26 09:36) — T9.13a (A): el reloj del desglose (GxPaqConfig.reloj; 0 sin él) */
static uint64_t ahora(const GxPaq* p) { return p->cfg.reloj != NULL ? p->cfg.reloj() : 0u; }

/* ---- arenas ---- */
static void* arena_res(GxPaqArena* a, uint32_t mas) {
    if (mas > UINT32_MAX - a->n) return NULL;
    if (a->n + mas > a->cap) {
        uint32_t cap = a->cap ? a->cap : 4096u;
        uint8_t* nb;
        while (cap < a->n + mas) cap = cap > UINT32_MAX / 2u ? UINT32_MAX : 2u * cap;
        nb = (uint8_t*)realloc(a->p, cap);
        if (nb == NULL) return NULL;
        a->p = nb, a->cap = cap;
    }
    return a->p + a->n;
}
static void arena_libre(GxPaqArena* a) {
    free(a->p);
    a->p = NULL, a->n = a->cap = 0;
}

/* ---- códigos de registro y la lista blanca (gxpaq.h) ---- */
#define COD_BP(r) ((unsigned)(r))
#define COD_CP(r) (0x100u + (unsigned)(r))
#define COD_XFM(a) (0x200u + (unsigned)(a))
#define COD_XFR(a) (0x900u + (unsigned)(a))

static int blanca_calc(unsigned c) {
    if (c < 0x100u) return c == 0x45u || c == 0x47u || c == 0x48u || c == 0xFEu;                      /* W8, W7 */
    if (c < 0x200u) {
        unsigned r = c - 0x100u;
        return r == 0x30u || r == 0x40u || r == 0x50u || r == 0x60u || (r >= 0x70u && r <= 0x77u) ||  /* W3, W5 */
               (r >= 0x80u && r <= 0x87u) || (r >= 0x90u && r <= 0x97u) || (r >= 0xA0u && r <= 0xBFu); /* W5, W6 */
    }
    if (c < 0x200u + GXDEC_XF_MEM) {
        unsigned a = c - 0x200u;
        return a <= 0x10Bu || (a >= 0x400u && a <= 0x467u); /* W1, W2 */
    }
    if (c >= 0x900u && c < 0x900u + GXDEC_XF_REG) return c - 0x900u == 0x18u || c - 0x900u == 0x19u; /* W4 */
    return 0;
}
int gxpaq_lista_blanca(unsigned codigo) { return codigo < GXPAQ_NREG ? blanca_calc(codigo) : 0; }

static uint32_t* reg_ptr(GxRegFile* f, unsigned c) {
    if (c < 0x100u) return &f->bp[c];
    if (c < 0x200u) return &f->cp[c - 0x100u];
    if (c < 0x900u) return &f->xf_mem[c - 0x200u];
    return &f->xf_reg[c - 0x900u];
}
static uint32_t reg_val(const GxRegFile* f, unsigned c) { return *reg_ptr((GxRegFile*)f, c); }

static void tocar(GxPaq* p, unsigned c) {
    const uint8_t b = (uint8_t)(1u << (c & 7u));
    if ((p->blanca[c >> 3] & b) | (p->marca[c >> 3] & b)) return;
    p->marca[c >> 3] |= b;
    p->tocados[p->n_tocados++] = (uint16_t)c;
}

/* RKO (02/12/26 22:15) — T9.10c (A): ¿lee gxtev_describir el registro de código c? (la foto de la memo, gxtev.h GxTevMemo; GxPaqLote.tev_cambia) */
static int es_tev(unsigned c) {
    if (c < 0x100u) return c == 0x00u || (c >= 0x10u && c <= 0x1Fu) || (c >= 0x28u && c <= 0x2Fu) || c == 0x42u || (c >= 0xC0u && c <= 0xFDu);
    if (c < 0x200u) return 0;
    if (c < 0x900u) return c - 0x200u >= 0x500u && c - 0x200u <= 0x67Fu;
    c -= 0x900u;
    return (c >= 0x09u && c <= 0x12u) || c == 0x3Fu || (c >= 0x40u && c <= 0x47u) || (c >= 0x50u && c <= 0x57u);
}

/* los registros tocados desde el último dibujo metido en un lote: ¿alguno tiene otro valor? (y la sombra se pone al día). Devuelve el
 * primer código distinto o -1 */
static int tocados_cambian(GxPaq* p, const GxRegFile* r) {
    int dif = -1;
    uint32_t i;
    for (i = 0; i < p->n_tocados; i++) {
        const unsigned c = p->tocados[i];
        uint32_t* s = reg_ptr(&p->sombra, c);
        const uint32_t v = reg_val(r, c);
        if (*s != v) {
#ifdef GXPAQ_DIAG
            if (p->abierto && !p->suceso) gxpaq_diag_todos[c]++;
#endif
            if (dif < 0) dif = (int)c;
            if (es_tev(c)) p->tev_cambia = 1; /* RKO (02/12/26 22:15) — T9.10c (A) */
            *s = v;
        }
        p->marca[c >> 3] &= (uint8_t)~(1u << (c & 7u));
    }
    p->n_tocados = 0;
    return dif;
}

/* una escritura de XF en [dir, dir + n) (r ya la lleva): registros tocados y, con un lote abierto, las matrices de su paleta que dejan de
 * valer (si el valor cambió: recargar la misma matriz, lo normal en HSD, no gasta otra ranura) */
static void tocar_xf(GxPaq* p, const GxRegFile* r, uint32_t dir, uint32_t n) {
    uint32_t i;
    /* RKO (04/12/26 10:32) — T9.13a (A): por tramos de direcciones, en el mismo orden (fuera las matrices, W1/W2 de la lista blanca: no se
     * tocan; son casi todas las cargas) */
    {
        static const uint32_t T[3][2] = {{0x10Cu, 0x400u}, {0x468u, GXDEC_XF_MEM}, {0x1000u, 0x1000u + GXDEC_XF_REG}};
        const uint32_t fin = dir + n;
        unsigned t;
        for (t = 0; t < 3u; t++) {
            uint32_t a = dir > T[t][0] ? dir : T[t][0], b = fin < T[t][1] ? fin : T[t][1];
            for (; a < b; a++) tocar(p, t < 2u ? COD_XFM(a) : COD_XFR(a - 0x1000u));
        }
    }
    if (p->abierto && n > 0) {
        const GxPaqMatriz* pal = (const GxPaqMatriz*)(const void*)p->a_pal.p + p->lotes[p->n_lotes - 1u].o_pal;
        const uint32_t fin = dir + n - 1u; /* inclusiva */
        if (dir <= 0x10Bu) {               /* filas de 12 palabras desde 4·i que se solapan con [dir, fin] */
            uint32_t i0 = dir < 11u ? 0u : (dir - 11u + 3u) / 4u, i1 = fin / 4u;
            if (i1 > 63u) i1 = 63u;
            for (i = i0; i <= i1; i++)
                if (p->ranura_pt[i] != 0xFFu && memcmp(pal[p->ranura_pt[i]].w, &r->xf_mem[4u * i], 48) != 0) p->ranura_pt[i] = 0xFFu;
        }
        if (fin >= 0x400u && dir <= 0x467u) { /* normales de 9 palabras desde 0x400 + 3·j */
            uint32_t j0 = dir < 0x400u + 8u ? 0u : (dir - 0x400u - 8u + 2u) / 3u, j1 = (fin - 0x400u) / 3u;
            if (j1 > 31u) j1 = 31u;
            for (i = j0; i <= j1; i++)
                if (p->ranura_n[i] != 0xFFu && memcmp(pal[p->ranura_n[i]].w, &r->xf_mem[0x400u + 3u * i], 36) != 0) p->ranura_n[i] = 0xFFu;
        }
    }
}

/* BP 0x65 (carga de TLUT): ¿cambia la TMEM? No si recarga en la misma ranura (región por defecto del SDK) exactamente lo que la última
 * carga de esa ranura en ESTE frame (BP 0x64 y 0x65 iguales: misma RAM, que no cambia dentro del frame, misma región y mismas entradas)
 * y nada pudo pisarla entre medias (una carga fuera de las regiones por defecto, más larga que su región o una precarga de TMEM, BP
 * 0x60-0x63, olvidan todas). HSD recarga la paleta antes de cada dibujo con textura de paleta: sin esto, cada uno sería un lote. */
static int tlut_cambia(GxPaq* p, const GxRegFile* r, uint32_t valor) {
    const int s = gxestado_ranura_tlut(valor);
    const uint32_t bytes = ((valor >> 10) & 0x7FFu) * 32u, k0 = r->bp[0x64], k1 = valor & 0xFFFFFFu;
    /* el límite, con la unidad más pequeña posible del campo de TMEM (32 bytes: 256 entradas en TLUT0-15, 1024 en BIGTLUT0-3); con la de
     * 512 bytes del SDK (GXInitTlutRegion: (tmem − 0x80000) >> 9) las regiones son mayores y esto solo es más estricto */
    if (s < 0 || bytes > (s < 16 ? 16u : 64u) * 32u) {
        memset(p->tlut_frame, 0, sizeof p->tlut_frame);
        return 1;
    }
    if (p->tlut_frame[s] == p->frame && p->tlut_k[s][0] == k0 && p->tlut_k[s][1] == k1) return 0;
    p->tlut_frame[s] = p->frame, p->tlut_k[s][0] = k0, p->tlut_k[s][1] = k1;
    return 1;
}

/* las constantes de la tabla de la caché (dl_ranura). RKO (04/12/26 10:05) — T9.13a (A): el hash de validación (hv, 4 carriles como xxHash32) se fue: la caché
 * se valida por bloques contra una copia (sello_rango) */
#define H1 0x9E3779B1u
#define H2 0x85EBCA77u

/* FNV-1a de 64 bits (el de gxdec, para cfg.hash_dec, y el de las matrices de la forma canónica) */
#define FNV_PRIMO UINT64_C(0x00000100000001b3)
#define FNV_BASE UINT64_C(0xcbf29ce484222325)
static uint64_t fnv(uint64_t h, const uint8_t* p, uint32_t n) {
    uint32_t i;
    for (i = 0; i < n; i++) h = (h ^ p[i]) * FNV_PRIMO;
    return h;
}

/* RKO (04/12/26 10:05) — T9.13a (A): la VALIDACIÓN de la caché, exacta y por ancho de banda (antes, hv_rango: un hash de 64 bits por bloque, ≈ 81 MB/s en el A9).
 * La RAM de consola se mira por bloques de GXPAQ_BLQ bytes alineados, cada uno COMO MUCHO UNA VEZ POR FRAME (la RAM no cambia dentro del
 * frame: gxpaq.h, M1): se compara con una copia guardada (gxtex_iguales, de B: NEON en el A9, ≈ 350 MB/s); si difiere (o no había copia) se
 * copia y el bloque recibe un SELLO nuevo (p->sello + 1: crece siempre). Una entrada de la caché guarda el sello global del momento en que se
 * grabó (después de mirar todos sus bloques); vale mientras ningún bloque suyo tenga un sello mayor, es decir, mientras ningún byte de sus
 * bloques haya cambiado desde entonces. Sin colisiones posibles (es comparación byte a byte); un cambio y vuelta atrás (A→B→A) invalida (más
 * estricto, nunca menos). Cubre los bloques enteros (como antes). Devuelve el sello mayor de los bloques de [ini, ini + n) o UINT32_MAX sin
 * memoria (= no vale / no se puede guardar). Los arrays de vértices de un modelo se comparten entre muchas DL: cada bloque, una vez. */
#define GXPAQ_BLQ 512u
/* RKO (04/12/26 15:21) — T9.13b-1 (A): el bloque b se acaba de mirar en este frame: a la lista del frame (para el barrido del siguiente; sin memoria, no se
 * apunta: el barrido solo deja de adelantarlo) */
static void visto(GxPaq* p, uint32_t b) {
    GxPaqArena* a = &p->a_vistos[p->vis_c];
    if (arena_res(a, 4u) != NULL) memcpy(a->p + a->n, &b, 4u), a->n += 4u;
}
static uint32_t sello_rango(GxPaq* p, uint32_t ini, uint32_t n) {
    const GxMemView* m = &p->es->dec.mem;
    const uint32_t nb = (m->size + GXPAQ_BLQ - 1u) / GXPAQ_BLQ;
    uint32_t b, b1, mx = 0, sin_racha = 0;
    if (n == 0) return 0;
    if (nb > p->n_blq) { /* RKO (04/12/26 11:19) — T9.13a (A): + blq_ref */
        uint32_t* x[4];
        unsigned k;
        x[0] = p->blq_frame, x[1] = p->blq_sello, x[2] = p->blq_copia, x[3] = p->blq_ref;
        for (k = 0; k < 4u; k++) {
            uint32_t* nx = (uint32_t*)realloc(x[k], (size_t)nb * sizeof *nx);
            if (nx == NULL) break;
            memset(nx + p->n_blq, 0, (size_t)(nb - p->n_blq) * sizeof *nx);
            x[k] = nx;
        }
        p->blq_frame = x[0], p->blq_sello = x[1], p->blq_copia = x[2], p->blq_ref = x[3];
        if (k < 4u) return UINT32_MAX; /* los que crecieron se quedan (con ceros al final) y n_blq no cambia */
        p->n_blq = nb;
    }
    b1 = (ini + n - 1u) / GXPAQ_BLQ;
    for (b = ini / GXPAQ_BLQ; b <= b1; b++) {
        /* RKO (04/12/26 10:31) — T9.13a (A): una racha de bloques sin mirar en este frame, enteros y con las copias seguidas (se hicieron en el
         * mismo orden), se compara de UNA vez (lectura seguida: el pld de gxtex_iguales no se corta); si difiere en algo, bloque a bloque
         * (abajo, como siempre). Mismo resultado: iguales todos ⇔ iguales uno a uno */
        if (p->blq_frame[b] != p->frame && p->blq_copia[b] != 0 && b < b1 && b >= sin_racha) {
            uint32_t e = b;
            while (e < b1 && p->blq_frame[e + 1u] != p->frame && p->blq_copia[e + 1u] == p->blq_copia[e] + 1u && (e + 2u) * GXPAQ_BLQ <= m->size) e++;
            if (e > b && (b + 1u) * GXPAQ_BLQ <= m->size &&
                gxtex_iguales(m->base + (size_t)b * GXPAQ_BLQ, p->a_copias.p + (size_t)(p->blq_copia[b] - 1u) * GXPAQ_BLQ, (e - b + 1u) * GXPAQ_BLQ)) {
                p->st.bytes_hv += (e - b + 1u) * GXPAQ_BLQ;
                for (; b < e; b++) {
                    p->blq_frame[b] = p->frame, visto(p, b);
                    if (p->blq_sello[b] > mx) mx = p->blq_sello[b];
                }
                p->blq_frame[e] = p->frame, visto(p, e); /* b = e: el for lo pasa */
                if (p->blq_sello[e] > mx) mx = p->blq_sello[e];
                continue;
            }
            sin_racha = e + 1u; /* difiere: esta racha, bloque a bloque */
        }
        if (p->blq_frame[b] != p->frame) {
            const uint32_t o = b * GXPAQ_BLQ, k = m->size - o < GXPAQ_BLQ ? m->size - o : GXPAQ_BLQ;
            uint8_t* cp;
            if (p->blq_copia[b] == 0) {
                if (p->n_libres > 0) { /* RKO (04/12/26 11:19) — T9.13a (A): un hueco de una copia liberada */
                    p->blq_copia[b] = 1u + p->libres[--p->n_libres];
                } else {
                    if (arena_res(&p->a_copias, GXPAQ_BLQ) == NULL) return UINT32_MAX;
                    p->blq_copia[b] = 1u + p->a_copias.n / GXPAQ_BLQ;
                    p->a_copias.n += GXPAQ_BLQ;
                }
                p->vivas++;
                cp = p->a_copias.p + (size_t)(p->blq_copia[b] - 1u) * GXPAQ_BLQ;
                memcpy(cp, m->base + o, k);
                p->blq_sello[b] = ++p->sello;
            } else {
                cp = p->a_copias.p + (size_t)(p->blq_copia[b] - 1u) * GXPAQ_BLQ;
                if (!gxtex_iguales(m->base + o, cp, k)) {
                    memcpy(cp, m->base + o, k);
                    p->blq_sello[b] = ++p->sello;
                }
            }
            p->blq_frame[b] = p->frame, visto(p, b);
            p->st.bytes_hv += k; /* RKO (04/12/26 10:05) — T9.13a (A): bytes comparados (antes, hasheados) */
        }
        if (p->blq_sello[b] > mx) mx = p->blq_sello[b];
    }
    return mx;
}

/* ---- formato canónico ---- */
static void formato_de(const GxVtxAttr* at, GxPaqFormato* f) {
    unsigned n, o = 0;
    memset(f, 0, sizeof *f);
    f->npos = (uint8_t)(at[GXDEC_ATTR_POS].tipo ? (at[GXDEC_ATTR_POS].cnt ? 3u : 2u) : 0u);
    f->nnrm = (uint8_t)(at[GXDEC_ATTR_NRM].tipo ? (at[GXDEC_ATTR_NRM].cnt ? 9u : 3u) : 0u);
    f->hay_clr = (uint8_t)((at[GXDEC_ATTR_CLR0].tipo ? 1u : 0u) | (at[GXDEC_ATTR_CLR1].tipo ? 2u : 0u));
    f->d_pos = (uint8_t)o, o += 4u * f->npos;
    f->d_nrm = (uint8_t)o, o += 4u * f->nnrm;
    f->d_clr[0] = (uint8_t)o, o += (f->hay_clr & 1u) ? 4u : 0u;
    f->d_clr[1] = (uint8_t)o, o += (f->hay_clr & 2u) ? 4u : 0u;
    for (n = 0; n < 8u; n++) {
        const GxVtxAttr* x = &at[GXDEC_ATTR_TEX0 + n];
        f->ntex[n] = (uint8_t)(x->tipo ? x->cnt + 1u : 0u);
        f->d_tex[n] = (uint8_t)o, o += 4u * f->ntex[n];
    }
    f->tam = (uint8_t)o;
}

static unsigned clase_prim(unsigned prim) { return prim >= 0xB8u ? GXPAQ_PUN : prim >= 0xA8u ? GXPAQ_LIN : GXPAQ_TRI; }

static uint32_t n_indices(unsigned prim, uint32_t ne) {
    switch (prim) {
    case 0x80: case 0x88: return ne / 4u * 6u;
    case 0x98: case 0xA0: return ne < 3u ? 0u : (ne - 2u) * 3u;
    case 0xB0: return ne < 2u ? 0u : (ne - 1u) * 2u;
    default: return ne; /* TRIANGLES, LINES, POINTS (ne ya es múltiplo de 3 / 2) */
    }
}
static void indices(unsigned prim, uint32_t ne, uint32_t b, uint16_t* d) {
    uint32_t i;
    switch (prim) {
    case 0x80: case 0x88: /* (0,1,2) y (0,2,3) */
        for (i = 0; i + 4u <= ne; i += 4u, d += 6)
            d[0] = (uint16_t)(b + i), d[1] = (uint16_t)(b + i + 1u), d[2] = (uint16_t)(b + i + 2u), d[3] = (uint16_t)(b + i),
            d[4] = (uint16_t)(b + i + 2u), d[5] = (uint16_t)(b + i + 3u);
        break;
    case 0x98: /* tira: par (i, i+1, i+2), impar (i+1, i, i+2): el giro se conserva */
        for (i = 0; i + 3u <= ne; i++, d += 3)
            d[0] = (uint16_t)(b + i + (i & 1u)), d[1] = (uint16_t)(b + i + 1u - (i & 1u)), d[2] = (uint16_t)(b + i + 2u);
        break;
    case 0xA0: /* abanico: (0, i+1, i+2) */
        for (i = 0; i + 3u <= ne; i++, d += 3) d[0] = (uint16_t)b, d[1] = (uint16_t)(b + i + 1u), d[2] = (uint16_t)(b + i + 2u);
        break;
    case 0xB0: /* tira de líneas */
        for (i = 0; i + 2u <= ne; i++, d += 2) d[0] = (uint16_t)(b + i), d[1] = (uint16_t)(b + i + 1u);
        break;
    default:
        for (i = 0; i < ne; i++) d[i] = (uint16_t)(b + i);
        break;
    }
}

/* ---- la conversión (atributos canónicos) ---- */
/* la malla guardada de un dibujo de una DL: atributos canónicos, índices de matriz crudos (de los MTXIDX del vértice) e índices locales */
typedef struct MallaOff {
    GxPaqFormato f;        /* sin ntexgen ni las ranuras (se ponen al meterla en un lote) */
    uint32_t ne, n_ind, o_attr, o_ind, o_pn, o_tx[8];
    uint32_t m_pn[2], m_tx[8][2]; /* las filas que usan los índices de matriz del vértice (para no recorrerlos en cada acierto) */
    uint8_t clase;
    /* RKO (04/12/26 10:08) — T9.13a (A): tras dl_plan, los datos van por TRAMOS (atributos, índices y MTXIDX de los dibujos de un tramo, seguidos): o_* apuntan al
     * trozo de este dibujo y sus índices son relativos al primer vértice del tramo: vofs = su primer vértice dentro del tramo (0 antes) */
    uint32_t vofs;
} MallaOff;

/* un lector por atributo (POS…TEX7) presente; se recorre ATRIBUTO A ATRIBUTO (el bucle de vértices de cada uno no tiene ramas de formato) */
enum { K_F32, K_ENT, K_NBT3, K_RGBA8, K_COLOR };
typedef struct Lector {
    uint8_t k, tipo, fmt, n, desp, dst, tc;
    float esc;
    const uint8_t* arr;
    uint32_t paso;
} Lector;

/* 2^-f, exactos (constantes: no es estado del host, tools/estado_host.py) */
static const float ESC[32] = {0x1p0f,   0x1p-1f,  0x1p-2f,  0x1p-3f,  0x1p-4f,  0x1p-5f,  0x1p-6f,  0x1p-7f,  0x1p-8f,  0x1p-9f,  0x1p-10f,
                              0x1p-11f, 0x1p-12f, 0x1p-13f, 0x1p-14f, 0x1p-15f, 0x1p-16f, 0x1p-17f, 0x1p-18f, 0x1p-19f, 0x1p-20f, 0x1p-21f,
                              0x1p-22f, 0x1p-23f, 0x1p-24f, 0x1p-25f, 0x1p-26f, 0x1p-27f, 0x1p-28f, 0x1p-29f, 0x1p-30f, 0x1p-31f};

static uint32_t comp(const uint8_t* s, unsigned fmt, float esc) {
    float v;
    switch (fmt) {
    case 0: v = (float)s[0]; break;
    case 1: v = (float)((int32_t)s[0] - (int32_t)((s[0] & 0x80u) << 1)); break;
    case 2: v = (float)be16(s); break;
    case 3: { uint32_t u = be16(s); v = (float)((int32_t)u - (int32_t)((u & 0x8000u) << 1)); break; }
    default: return be32(s); /* f32 (y 5-7, como gxdec): los bits tal cual */
    }
    return fbits(v * esc);
}

static void color(const uint8_t* s, unsigned fmt, uint8_t* d) {
    uint32_t v;
    switch (fmt) {
    case 0: /* RGB565 */
        v = be16(s);
        d[0] = (uint8_t)(((v >> 11) << 3) | ((v >> 11) >> 2));
        d[1] = (uint8_t)((((v >> 5) & 63u) << 2) | (((v >> 5) & 63u) >> 4));
        d[2] = (uint8_t)(((v & 31u) << 3) | ((v & 31u) >> 2));
        d[3] = 255;
        break;
    case 1: case 2: /* RGB8, RGBX8 */
        d[0] = s[0], d[1] = s[1], d[2] = s[2], d[3] = 255;
        break;
    case 3: /* RGBA4 */
        v = be16(s);
        d[0] = (uint8_t)((v >> 12) * 17u), d[1] = (uint8_t)(((v >> 8) & 15u) * 17u), d[2] = (uint8_t)(((v >> 4) & 15u) * 17u),
        d[3] = (uint8_t)((v & 15u) * 17u);
        break;
    case 4: /* RGBA6 */
        v = ((uint32_t)s[0] << 16) | ((uint32_t)s[1] << 8) | s[2];
        d[0] = (uint8_t)((((v >> 18) & 63u) << 2) | (((v >> 18) & 63u) >> 4));
        d[1] = (uint8_t)((((v >> 12) & 63u) << 2) | (((v >> 12) & 63u) >> 4));
        d[2] = (uint8_t)((((v >> 6) & 63u) << 2) | (((v >> 6) & 63u) >> 4));
        d[3] = (uint8_t)(((v & 63u) << 2) | ((v & 63u) >> 4));
        break;
    default: /* RGBA8 y 6-7 */
        d[0] = s[0], d[1] = s[1], d[2] = s[2], d[3] = s[3];
        break;
    }
}

static uint32_t tam_comp(unsigned fmt) { return fmt <= 1u ? 1u : fmt <= 3u ? 2u : 4u; }

/* los lectores de los atributos POS…TEX7 del dibujo (y las rarezas que se cuentan) */
static unsigned lectores(GxPaq* p, const GxRegFile* r, const GxVtxAttr* at, const GxPaqFormato* f, Lector* L) {
    const uint8_t* mb = p->es->dec.mem.base;
    unsigned i, nl = 0;
    for (i = GXDEC_ATTR_POS; i < GXDEC_NATTR; i++) {
        const GxVtxAttr* x = &at[i];
        Lector* l;
        if (x->tipo == 0) continue;
        l = &L[nl++];
        memset(l, 0, sizeof *l);
        l->tipo = x->tipo, l->fmt = (uint8_t)(x->fmt & 7u), l->desp = x->desp, l->tc = (uint8_t)tam_comp(x->fmt & 7u);
        if (x->tipo >= 2) {
            l->arr = mb + (r->cp[0xA0 + x->array] & 0x3FFFFFFFu);
            l->paso = r->cp[0xB0 + x->array] & 0xFFu;
        }
        l->k = l->fmt >= 4u ? K_F32 : K_ENT;
        if (i == GXDEC_ATTR_POS) {
            l->n = f->npos, l->dst = f->d_pos, l->esc = ESC[x->frac & 31u];
        } else if (i == GXDEC_ATTR_NRM) {
            /* la normal lleva fracción fija: 6 bits con 8 bits, 14 con 16 (YAGCD; SDK GXSetVtxAttrFmt) */
            l->n = f->nnrm, l->dst = f->d_nrm, l->esc = l->tc == 1u ? ESC[6] : ESC[14];
            if (f->nnrm == 9u) p->st.nbt++;
            if (x->nbt3) l->k = K_NBT3, p->st.nbt3++;
            if (l->fmt == 0u || l->fmt == 2u) p->st.nrm_sin_signo++;
        } else if (i <= GXDEC_ATTR_CLR1) {
            l->dst = f->d_clr[i - GXDEC_ATTR_CLR0];
            l->k = l->fmt >= 5u ? K_RGBA8 : K_COLOR;
        } else {
            l->n = f->ntex[i - GXDEC_ATTR_TEX0], l->dst = f->d_tex[i - GXDEC_ATTR_TEX0], l->esc = ESC[x->frac & 31u];
        }
    }
    if (f->npos == 0) p->st.sin_pos++;
    return nl;
}

/* el elemento que lee el vértice q (directo o por índice de 8/16 bits) */
static const uint8_t* elem(const Lector* l, const uint8_t* q) {
    if (l->tipo == 1) return q;
    return l->arr + (l->tipo == 2 ? (uint32_t)q[0] : be16(q)) * l->paso;
}

/* los atributos de ne vértices (src, vsz bytes cada uno) en out (tam bytes cada uno) */
static void convertir(const Lector* L, unsigned nl, const uint8_t* src, uint32_t vsz, uint32_t ne, uint8_t* out, uint32_t tam) {
    unsigned i;
    for (i = 0; i < nl; i++) {
        const Lector* l = &L[i];
        const uint8_t* q = src + l->desp;
        uint8_t* d = out + l->dst;
        uint32_t v, j, k, w;
        switch (l->k) {
        case K_F32:
            for (v = 0; v < ne; v++, q += vsz, d += tam) {
                const uint8_t* s = elem(l, q);
                for (j = 0; j < l->n; j++) w = be32(s + 4u * j), memcpy(d + 4u * j, &w, 4);
            }
            break;
        case K_ENT:
            for (v = 0; v < ne; v++, q += vsz, d += tam) {
                const uint8_t* s = elem(l, q);
                for (j = 0; j < l->n; j++) w = comp(s + j * l->tc, l->fmt, l->esc), memcpy(d + 4u * j, &w, 4);
            }
            break;
        case K_NBT3: /* tres índices: N, B y T, cada uno un vector de 3 en su elemento (base + idx·paso + k·3·tamaño) */
            for (v = 0; v < ne; v++, q += vsz, d += tam)
                for (k = 0; k < 3u; k++) {
                    const uint32_t ix = l->tipo == 2 ? q[k] : be16(q + 2u * k);
                    const uint8_t* s = l->arr + ix * l->paso + k * 3u * l->tc;
                    for (j = 0; j < 3u; j++) w = comp(s + j * l->tc, l->fmt, l->esc), memcpy(d + 4u * (3u * k + j), &w, 4);
                }
            break;
        case K_RGBA8:
            for (v = 0; v < ne; v++, q += vsz, d += tam) memcpy(d, elem(l, q), 4);
            break;
        default:
            for (v = 0; v < ne; v++, q += vsz, d += tam) color(elem(l, q), l->fmt, d);
            break;
        }
    }
}

/* ---- RKO (04/12/26 13:43) — T9.13b-1 (A): LA ARENA ESTABLE (RKO (04/12/26 13:53): por arena, con reservas, huecos y sin marca de agua) ----
 * Antes las arenas a_vtx/a_mtx/a_idx se llenaban de 0 en adelante cada frame: si algo de delante cambiaba de tamaño (un fresco más largo, un
 * modelo que aparece) TODO lo de detrás se corría y el «ya está» de dl_rapido se caía (frames 0, 27 y 34 de vscom: el p99). Ahora cada lote
 * tiene en cada arena una ZONA [o, o + res) (res = su tamaño + holgura). Al abrir un lote se busca el del frame anterior con su misma clave (la
 * de su primer elemento: un tramo de la caché = (gen, n.º de tramo, vez en el frame); un fresco = la del último tramo metido —abriera lote o no—
 * + el ordinal de los lotes abiertos por frescos desde él); si lo hay y nadie ha tomado aún su zona en este frame, el lote la hereda (modo 0);
 * si no, en cada arena va al HUECO más grande entre las zonas del frame anterior (modo 2) o, sin huecos, a la COLA (desde t0 = el fin de todas
 * las zonas del frame anterior; modo 1). Si en una arena el lote crece más que su zona o su hueco, en esa arena se MUDA a la cola (se copian sus
 * bytes; lo de antes se abandona: nadie más lo toma en este frame). Al cerrar un lote de la cola o de un hueco, su zona = su tamaño + 1/8 + 64
 * bytes (la holgura para que el frame siguiente pueda crecer un poco sin mudarse; en un hueco, como mucho hasta su fin). Un lote es contiguo en
 * cada arena (sus índices son relativos a su primer vértice), pero los lotes no tienen que ir seguidos, ni en orden, ni a la par en las tres
 * arenas: la salida (los lotes, su contenido y su orden) es la misma; solo cambia DÓNDE está cada uno (L->vtx/mtx/idx).
 * INVARIANTE (lo que hace exacto el «ya está»): las zonas de un frame son disjuntas (cada zona del anterior la toma como mucho un lote; los huecos
 * son lo que no era de ninguna y se gastan de delante hacia atrás; la cola va seguida más allá de t0), así que dentro de un frame ningún byte de
 * estas arenas se escribe dos veces. Si un tramo se escribe en la MISMA posición en la que lo escribió (o lo encontró) el frame anterior, sus
 * bytes siguen ahí: nadie los tocó después en ese frame ni antes en este. COMPACTACIÓN (red de seguridad): si al acabar un frame las zonas
 * ocupan más de 3× lo usado + 256 KiB en alguna arena, el siguiente no reutiliza («limpio»: todo a la cola desde 0, como antes de T9.13b-1). */
#ifdef GXPAQ_ZDIAG /* diagnóstico (builds a mano): lotes que heredan su zona / sin clave / con la zona ya tomada / mudanzas (por arena) / compactaciones */
uint32_t gxpaq_zdiag[8];
#endif
typedef struct LoteLay {
    uint64_t clave;
    uint32_t o[3], res[3];
    uint8_t tomada, pad_[7];
} LoteLay;
typedef struct Hueco {
    uint32_t ini, fin;
} Hueco;
static GxPaqArena* zar(GxPaq* p, unsigned k) { return k == 0 ? &p->a_vtx : k == 1 ? &p->a_mtx : &p->a_idx; }
static uint32_t lote_o(const GxPaqLote* L, unsigned k) { return k == 0 ? L->o_vtx : k == 1 ? L->o_mtx : 2u * L->o_idx; }
static void lote_o_poner(GxPaqLote* L, unsigned k, uint32_t o) {
    if (k == 0) L->o_vtx = o;
    else if (k == 1) L->o_mtx = o;
    else L->o_idx = o / 2u;
}
static Hueco* huecos(GxPaq* p, unsigned k) {
    Hueco* h = (Hueco*)(void*)p->a_scr.p;
    unsigned j;
    for (j = 0; j < k; j++) h += p->n_hue[j];
    return h;
}
/* capacidad hasta fin (bytes), conservando el contenido (realloc); a->n = lo ocupado (el máximo pedido) */
static int cap_hasta(GxPaqArena* a, uint32_t fin) {
    if (fin > a->cap) {
        uint32_t cap = a->cap ? a->cap : 4096u;
        uint8_t* nb;
        while (cap < fin) cap = cap > UINT32_MAX / 2u ? UINT32_MAX : 2u * cap;
        nb = (uint8_t*)realloc(a->p, cap);
        if (nb == NULL) return -1;
        a->p = nb, a->cap = cap;
    }
    if (fin > a->n) a->n = fin;
    return 0;
}
static uint64_t clave_mezcla(uint64_t a, uint64_t b) {
    uint64_t h = (a ^ (b * UINT64_C(0x9E3779B97F4A7C15))) * UINT64_C(0xBF58476D1CE4E5B9);
    return h ^ (h >> 31);
}
/* la zona de un lote de n bytes: n + 1/8 + 64, múltiplo de 4 (vértices de 4 en 4, índices de 2 en 2) */
static uint32_t zona_holgura(uint32_t n) {
    const uint64_t x = (uint64_t)n + n / 8u + 64u;
    return x > UINT32_MAX - 3u ? UINT32_MAX & ~3u : (uint32_t)((x + 3u) & ~(uint64_t)3u);
}
/* el lote del frame anterior con la clave c (NULL: ninguno) */
static LoteLay* lay_buscar(GxPaq* p, uint64_t c) {
    LoteLay* x = (LoteLay*)(void*)p->a_log[p->log_ant].p;
    uint32_t k;
    if (p->n_lay_tabla == 0 || p->limpio) return NULL;
    k = (uint32_t)(c ^ (c >> 32)) & (p->n_lay_tabla - 1u);
    while (p->lay_tabla[k] >= 0) {
        if (x[p->lay_tabla[k]].clave == c) return &x[p->lay_tabla[k]];
        k = (k + 1u) & (p->n_lay_tabla - 1u);
    }
    return NULL;
}
/* el lote abierto deja de crecer: en la cola o en un hueco, su zona (con holgura) */
static void zona_cerrar(GxPaq* p) {
    LoteLay* y;
    unsigned k;
    if (p->n_lotes == 0) return;
    y = (LoteLay*)(void*)p->a_log[p->log_ant ^ 1u].p + (p->n_lotes - 1u);
    for (k = 0; k < 3u; k++) {
        const uint32_t o = lote_o(&p->lotes[p->n_lotes - 1u], k);
        if (p->modo[k] == 0) continue; /* la heredada: y ya la tiene */
        y->o[k] = o, y->res[k] = zona_holgura(p->w[k] - o);
        if (p->modo[k] == 1) {
            p->tl[k] = o + y->res[k];
        } else {
            Hueco* h = huecos(p, k) + p->hue_i[k];
            if (y->res[k] > h->fin - o) y->res[k] = h->fin - o; /* cabe: w ≤ lim = h->fin */
            h->ini = o + y->res[k];
        }
    }
}
/* coloca el lote nuevo L (anota su clave y su zona en el registro de este frame) */
static int zona_colocar(GxPaq* p, GxPaqLote* L, uint64_t clave) {
    LoteLay* x = lay_buscar(p, clave);
    LoteLay* y;
    unsigned k;
    if (arena_res(&p->a_log[p->log_ant ^ 1u], (uint32_t)sizeof *y) == NULL) return -1;
    y = (LoteLay*)(void*)(p->a_log[p->log_ant ^ 1u].p + p->a_log[p->log_ant ^ 1u].n);
    p->a_log[p->log_ant ^ 1u].n += (uint32_t)sizeof *y;
    memset(y, 0, sizeof *y);
    y->clave = clave;
#ifdef GXPAQ_ZDIAG
    gxpaq_zdiag[x == NULL ? 1 : x->tomada ? 2 : 0]++;
#endif
    if (x != NULL && !x->tomada) {
        x->tomada = 1;
        for (k = 0; k < 3u; k++) p->modo[k] = 0, y->o[k] = x->o[k], y->res[k] = x->res[k], p->w[k] = x->o[k], p->lim[k] = x->o[k] + x->res[k];
    } else {
        for (k = 0; k < 3u; k++) { /* el hueco más grande de cada arena; sin huecos (de 64 bytes o más), la cola */
            const Hueco* h = huecos(p, k);
            uint32_t j, mj = 0, mx = 0;
            for (j = 0; j < p->n_hue[k]; j++)
                if (h[j].fin - h[j].ini > mx) mx = h[j].fin - h[j].ini, mj = j;
            if (mx >= 64u) p->modo[k] = 2, p->hue_i[k] = mj, p->w[k] = h[mj].ini, p->lim[k] = h[mj].fin;
            else p->modo[k] = 1, p->w[k] = p->tl[k];
        }
    }
    for (k = 0; k < 3u; k++) lote_o_poner(L, k, p->w[k]);
    return 0;
}
/* el lote abierto L no cabe en su zona o su hueco de la arena k: en esa arena, a la cola (sus bytes, copiados; lo de antes se abandona:
 * la zona heredada sigue «tomada» y el hueco avanza por detrás de lo escrito) */
static int zona_mudar(GxPaq* p, GxPaqLote* L, unsigned k) {
    GxPaqArena* a = zar(p, k);
    const uint32_t o = lote_o(L, k), n = p->w[k] - o;
#ifdef GXPAQ_ZDIAG
    gxpaq_zdiag[3]++;
#endif
    if (cap_hasta(a, p->tl[k] + n) != 0) return -1;
    if (n > 0) memcpy(a->p + p->tl[k], a->p + o, n);
    if (p->modo[k] == 2) huecos(p, k)[p->hue_i[k]].ini = p->w[k]; /* lo escrito en el hueco, abandonado */
    lote_o_poner(L, k, p->tl[k]);
    p->w[k] = p->tl[k] + n, p->modo[k] = 1;
    return 0;
}
/* sitio para mv, mm y mi bytes más en el lote abierto L (en su zona o hueco; si no cabe, en esa arena a la cola) */
static int zona_res(GxPaq* p, GxPaqLote* L, uint32_t mv, uint32_t mm, uint32_t mi) {
    const uint32_t mas[3] = {mv, mm, mi};
    unsigned k;
    for (k = 0; k < 3u; k++) {
        if (mas[k] > UINT32_MAX - p->w[k]) return -1;
        if (p->modo[k] != 1 && p->w[k] + mas[k] > p->lim[k] && zona_mudar(p, L, k) != 0) return -1;
        if (cap_hasta(zar(p, k), p->w[k] + mas[k]) != 0) return -1;
    }
    return 0;
}
/* al empezar el frame: la cola, tras todas las zonas del anterior (t0, de zona_acabar; 0 y sin huecos si toca compactar) */
static void zona_empezar(GxPaq* p) {
    unsigned k;
    for (k = 0; k < 3u; k++) {
        if (p->limpio) p->t0[k] = 0, p->n_hue[k] = 0;
        p->tl[k] = p->t0[k], p->w[k] = p->t0[k], p->lim[k] = p->t0[k], p->usado[k] = 0, p->modo[k] = 1;
    }
    p->clave_base = 0, p->n_fresco = 0, p->item_tramo = 0;
}
static int cmp_u64(const void* a, const void* b) {
    const uint64_t x = *(const uint64_t*)a, y = *(const uint64_t*)b;
    return x < y ? -1 : x > y;
}
/* al acabar el frame: las zonas de sus lotes (para el siguiente), su tabla, el fin de todas (t0), los huecos entre ellas y si el siguiente
 * compacta */
static void zona_acabar(GxPaq* p) {
    LoteLay* y = (LoteLay*)(void*)p->a_log[p->log_ant ^ 1u].p;
    const uint32_t n = p->a_log[p->log_ant ^ 1u].n / (uint32_t)sizeof *y < p->n_lotes ? p->a_log[p->log_ant ^ 1u].n / (uint32_t)sizeof *y : p->n_lotes;
    uint32_t i, cap, k, fin[3] = {0, 0, 0};
    zona_cerrar(p);
    for (i = 0; i < n; i++) {
        const GxPaqLote* L = &p->lotes[i];
        p->usado[0] += L->n_vtx * L->fmt.tam, p->usado[1] += L->n_vtx * L->fmt.nmtx, p->usado[2] += 2u * L->n_idx;
        y[i].tomada = 0;
        for (k = 0; k < 3u; k++)
            if (y[i].o[k] + y[i].res[k] > fin[k]) fin[k] = y[i].o[k] + y[i].res[k];
    }
    p->limpio = 0;
    for (k = 0; k < 3u; k++) {
        if (fin[k] > 3u * p->usado[k] + 262144u) p->limpio = 1;
        p->t0[k] = fin[k];
    }
    if (p->limpio) p->acum_compactar++;
#ifdef GXPAQ_ZDIAG
    gxpaq_zdiag[4] += p->limpio;
#endif
    /* los huecos de cada arena (lo que no es de ninguna zona por debajo de t0, de 64 bytes o más): las zonas ordenadas (en a_scr, detrás de
     * donde irán los huecos: como mucho n + 1 por arena) */
    p->n_hue[0] = p->n_hue[1] = p->n_hue[2] = 0;
    p->a_scr.n = 0;
    if (!p->limpio && arena_res(&p->a_scr, (3u * (n + 1u) + n) * 8u) != NULL) {
        uint64_t* z = (uint64_t*)(void*)(p->a_scr.p + 3u * (n + 1u) * 8u);
        for (k = 0; k < 3u; k++) {
            Hueco* h = huecos(p, k);
            uint32_t ult = 0;
            for (i = 0; i < n; i++) z[i] = (uint64_t)y[i].o[k] << 32 | (uint64_t)(y[i].o[k] + y[i].res[k]);
            qsort(z, n, sizeof *z, cmp_u64);
            for (i = 0; i < n; i++) {
                const uint32_t ini = (uint32_t)(z[i] >> 32), f = (uint32_t)z[i];
                if (ini >= ult + 64u) h[p->n_hue[k]].ini = ult, h[p->n_hue[k]].fin = ini, p->n_hue[k]++;
                if (f > ult) ult = f;
            }
        }
    }
    /* la tabla (direccionamiento abierto, ≥ 2× los lotes) */
    for (cap = 64u; cap < 2u * n + 2u; cap *= 2u) {}
    if (cap != p->n_lay_tabla) {
        int32_t* t = (int32_t*)realloc(p->lay_tabla, (size_t)cap * sizeof *t);
        if (t == NULL) { /* sin tabla: el frame siguiente no reutiliza (todo a los huecos o a la cola) */
            free(p->lay_tabla), p->lay_tabla = NULL, p->n_lay_tabla = 0;
            p->log_ant ^= 1u;
            return;
        }
        p->lay_tabla = t, p->n_lay_tabla = cap;
    }
    for (i = 0; i < cap; i++) p->lay_tabla[i] = -1;
    for (i = 0; i < n; i++) {
        uint32_t s = (uint32_t)(y[i].clave ^ (y[i].clave >> 32)) & (cap - 1u);
        while (p->lay_tabla[s] >= 0) {
            if (y[p->lay_tabla[s]].clave == y[i].clave) break; /* clave repetida: vale la primera */
            s = (s + 1u) & (cap - 1u);
        }
        if (p->lay_tabla[s] < 0) p->lay_tabla[s] = (int32_t)i;
    }
    p->log_ant ^= 1u; /* el registro de este frame pasa a ser el del anterior */
}

/* ---- los lotes ---- */
static GxPaqLote* lote_nuevo(GxPaq* p, const GxRegFile* r, const GxPaqFormato* f, const GxEstOrden* o, unsigned clase) {
    GxPaqLote* L;
    GxPaqEstado* e;
    const uint64_t t0 = ahora(p); /* RKO (04/12/26 09:36) — T9.13a (A): us_lote */
    if (p->n_lotes == p->cap_lotes) {
        uint32_t cap = p->cap_lotes ? 2u * p->cap_lotes : 256u;
        GxPaqLote* nb = (GxPaqLote*)realloc(p->lotes, cap * sizeof *nb);
        if (nb == NULL) return NULL;
        p->lotes = nb, p->cap_lotes = cap;
    }
    if ((e = (GxPaqEstado*)arena_res(&p->a_est, sizeof *e)) == NULL) return NULL;
    if (p->cfg.ablar & GXPAQ_ABL_ESTADO) goto sin_estado; /* RKO (04/12/26 09:36) — T9.13a (A): solo medida */
    memcpy(e->bp, r->bp, sizeof e->bp);
    memcpy(e->xf_reg, r->xf_reg, sizeof e->xf_reg);
    e->hay_luces = (uint8_t)(((r->xf_reg[0x0E] | r->xf_reg[0x0F] | r->xf_reg[0x10] | r->xf_reg[0x11]) >> 1) & 1u);
    /* RKO (28/11/26 21:11) — T9.10a (A): y con un texgen EMBOSS (XF 0x1040 + n bits 4-6 = 1, n < ntexgen): su desplazamiento lee la posición de
     * la luz de los bits 15-17 (gxtev.h §V3; pendiente de T9.9a, docs/f9/geometria.md §4) */
    if (!e->hay_luces) {
        unsigned n;
        for (n = 0; n < f->ntexgen; n++)
            if (((r->xf_reg[0x40 + n] >> 4) & 7u) == 1u) e->hay_luces = 1;
    }
    e->hay_post = (uint8_t)(r->xf_reg[0x12] & 1u);
    e->banco = p->banco; /* RKO (28/11/26 21:55) — T9.10a (R) */
    if (e->hay_luces) memcpy(e->luces, &r->xf_mem[0x600], sizeof e->luces);
    if (e->hay_post) memcpy(e->post, &r->xf_mem[0x500], sizeof e->post);
sin_estado:
    zona_cerrar(p); /* RKO (04/12/26 13:43) — T9.13b-1 (A): el lote anterior deja de crecer */
    L = &p->lotes[p->n_lotes];
    memset(L, 0, sizeof *L);
    { /* RKO (04/12/26 13:43) — T9.13b-1 (A): la clave del lote (arriba, «ARENA ESTABLE») y su sitio */
        uint64_t clave;
        if (p->item_tramo) clave = p->clave_item;
        else clave = clave_mezcla(p->clave_base, 0x46000000u + ++p->n_fresco);
        if (zona_colocar(p, L, clave) != 0) return NULL;
    }
    L->num = p->n_lotes++;
    L->clase = (uint8_t)clase;
    L->clase_ancho = (uint8_t)o->clase;
    L->k = o->k;
    L->fmt = *f;
    L->o_est = p->a_est.n / (uint32_t)sizeof *e;
    p->a_est.n += (uint32_t)sizeof *e;
    L->o_pal = p->a_pal.n / (uint32_t)sizeof(GxPaqMatriz);
    L->o_dib = p->a_dib.n / (uint32_t)sizeof(GxPaqDibujo); /* RKO (04/12/26 13:43) — T9.13b-1 (A): o_vtx/o_mtx/o_idx los pone zona_colocar */
    memset(p->ranura_pt, 0xFF, sizeof p->ranura_pt);
    memset(p->ranura_n, 0xFF, sizeof p->ranura_n);
    p->abierto = 1;
    p->st.lotes++;
    /* RKO (02/12/26 22:15) — T9.10c (A): la memo por lote y el gancho del backend (gxpaq.h, GxPaqConfig.cb_lote) */
    L->tev_cambia = (uint8_t)(p->tev_cambia || L->num == 0);
    p->tev_cambia = 0;
    if (p->cfg.cb_lote != NULL) p->cfg.cb_lote(p->cfg.ud, p->es, r, L->num);
    if (p->cfg.reloj != NULL) p->st.us_lote += (uint32_t)(ahora(p) - t0);
    return L;
}

/* el bit más bajo puesto de x ≠ 0 */
static unsigned bajo(uint32_t x) {
#if defined(__GNUC__)
    return (unsigned)__builtin_ctz(x);
#else
    unsigned n = 0;
    while (!(x & 1u)) x >>= 1, n++;
    return n;
#endif
}

static int ranura(GxPaq* p, GxPaqLote* L, const GxRegFile* r, unsigned fila, int normal) {
    uint8_t* m = normal ? &p->ranura_n[fila] : &p->ranura_pt[fila];
    if (*m == 0xFFu) {
        GxPaqMatriz* x = (GxPaqMatriz*)arena_res(&p->a_pal, sizeof *x);
        if (x == NULL) return -1;
        if (normal) {
            memcpy(x->w, &r->xf_mem[0x400u + 3u * fila], 9u * 4u);
            x->w[9] = x->w[10] = x->w[11] = 0;
        } else {
            memcpy(x->w, &r->xf_mem[4u * fila], 12u * 4u);
        }
        p->a_pal.n += (uint32_t)sizeof *x;
        *m = (uint8_t)L->n_paleta++;
        p->st.matrices++;
    }
    return *m;
}

/* la disposición completa (texgens y ranuras) y los índices de matriz por defecto (CP 0x30/0x40, como gxestado.c) */
/* RKO (04/12/26 10:08) — T9.13a (A): sin la cuenta (completar_puro) y la cuenta aparte (matidx_distinto), para el plan de una DL */
static int matidx_distinto(const GxRegFile* r) {
    return (r->cp[0x30] & 0x3FFFFFFFu) != (r->xf_reg[0x18] & 0x3FFFFFFFu) || (r->cp[0x40] & 0xFFFFFFu) != (r->xf_reg[0x19] & 0xFFFFFFu);
}
static void completar_puro(const GxRegFile* r, GxPaqFormato* f, unsigned* def_pn, unsigned def_tx[8]) {
    unsigned n;
    f->ntexgen = (uint8_t)(r->xf_reg[0x3F] & 0xFu);
    if (f->ntexgen > 8u) f->ntexgen = 8u;
    f->m_nrm = (uint8_t)(f->nnrm ? 1u : 0u);
    f->m_tex = (uint8_t)(1u + f->m_nrm);
    f->nmtx = (uint8_t)(f->m_tex + f->ntexgen);
    *def_pn = r->cp[0x30] & 0x3Fu;
    for (n = 0; n < 8u; n++) def_tx[n] = n < 4u ? (r->cp[0x30] >> (6u + 6u * n)) & 0x3Fu : (r->cp[0x40] >> (6u * (n - 4u))) & 0x3Fu;
}
static void completar(GxPaq* p, const GxRegFile* r, GxPaqFormato* f, unsigned* def_pn, unsigned def_tx[8]) {
    completar_puro(r, f, def_pn, def_tx);
    if (matidx_distinto(r)) p->st.matidx_cp_xf++;
}

/* el lote para un dibujo (disposición f completa, clase de primitivo, ne vértices, filas de matrices pt —posición y textura— y nm
 * —normales—): el abierto si cumple la clave (gxpaq.h) o uno nuevo; con las ranuras ya puestas. NULL: sin memoria */
/* RKO (04/12/26 09:36) — T9.13a (A): rep = 1 desde un acierto de la caché (para la ablación GXPAQ_ABL_CLAVE: ni registros tocados ni banco) */
/* RKO (04/12/26 10:08) — T9.13a (A): la decisión (sin poner las ranuras), aparte: lote_para para un dibujo y, para un TRAMO de una DL de la caché (orden != NULL:
 * sus n_orden filas en el orden en que los dibujos las pedirían, gxpaq.c dl_plan), la misma clave con las filas y los vértices del tramo
 * entero. Si el abierto vale por todo salvo que no caben las filas nuevas del tramo en la paleta o sus vértices en u16, devuelve el abierto
 * con *parcial = 1 y sin tocar nada más: dibujo a dibujo, el corte caería a mitad del tramo (el llamador sigue con lote_para por dibujo; los
 * registros tocados ya se consumieron sin cambio, así que el primer dibujo ve la misma clave). Si abre uno nuevo, el tramo cabe entero
 * (dl_plan lo parte para que sus filas quepan en cfg.max_paleta y sus vértices en u16): dibujo a dibujo tampoco habría cortes dentro. */
static GxPaqLote* lote_decidir(GxPaq* p, const GxRegFile* r, const GxEstOrden* o, const GxPaqFormato* f, unsigned clase, uint32_t ne,
                               const uint32_t pt[2], uint32_t nm, const uint8_t* orden, unsigned n_orden, int rep, int* parcial) {
    GxPaqLote* L = p->abierto ? &p->lotes[p->n_lotes - 1u] : NULL;
    const int sin_clave = rep && (p->cfg.ablar & GXPAQ_ABL_CLAVE) != 0;
    const int dif = sin_clave ? -1 : tocados_cambian(p, r);
    /* RKO (28/11/26 21:55) — T9.10a (R): y el banco de 0xE0-0xE7 (registros TEV y konst): parte el lote aunque bp[] haya quedado igual */
    const int dbanco = sin_clave ? 0 : memcmp(&p->banco, &p->banco_sombra, sizeof p->banco) != 0;
    unsigned n;
    if (dbanco) p->banco_sombra = p->banco, p->tev_cambia = 1; /* RKO (02/12/26 22:15) — T9.10c (A): el banco también es del TEV */
    if (L != NULL) {
        uint32_t* cnt = NULL;
        if (p->suceso) {
            cnt = &p->st.corte_suceso;
#ifdef GXPAQ_DIAG
            gxpaq_diag_suceso[diag_ult_suceso]++;
#endif
        } else if (dif >= 0 || dbanco) {
#ifdef GXPAQ_DIAG
            if (dif >= 0) gxpaq_diag_corte[dif]++;
#endif
            if (dif < 0) p->st.corte_banco++; /* en reg_corte, con el código de BP 0xE0 */
            cnt = &p->st.corte_estado;
            for (n = 0; n < 3u; n++)
                if (p->st.reg_corte[n] == 0) {
                    p->st.reg_corte[n] = (uint32_t)(dif >= 0 ? dif : (int)COD_BP(0xE0)) + 1u;
                    break;
                }
        } else if (memcmp(f, &L->fmt, sizeof *f) != 0) {
            cnt = &p->st.corte_formato;
        } else if (L->clase != clase) {
            cnt = &p->st.corte_clase;
        } else if (L->clase_ancho != o->clase || L->k != o->k) {
            cnt = &p->st.corte_ancho;
        } else if (orden != NULL) { /* RKO (04/12/26 10:08) — T9.13a (A): un tramo */
            uint32_t nuevas = 0, k;
            for (k = 0; k < n_orden; k++) nuevas += (orden[k] < 64u ? p->ranura_pt[orden[k]] : p->ranura_n[orden[k] - 64u]) == 0xFFu;
            if (L->n_vtx + ne > 65536u || L->n_paleta + nuevas > p->cfg.max_paleta) {
                *parcial = 1;
                return L;
            }
        } else if (L->n_vtx + ne > 65536u) {
            cnt = &p->st.corte_u16;
        } else {
            uint32_t nuevas = 0, x;
            for (x = pt[0]; x; x &= x - 1u) nuevas += p->ranura_pt[bajo(x)] == 0xFFu;
            for (x = pt[1]; x; x &= x - 1u) nuevas += p->ranura_pt[32u + bajo(x)] == 0xFFu;
            for (x = nm; x; x &= x - 1u) nuevas += p->ranura_n[bajo(x)] == 0xFFu;
            if (L->n_paleta + nuevas > p->cfg.max_paleta) cnt = &p->st.corte_paleta;
        }
        if (cnt != NULL) (*cnt)++, L = NULL;
    }
    if (L == NULL && (L = lote_nuevo(p, r, f, o, clase)) == NULL) return NULL;
    p->suceso = 0;
    return L;
}
static GxPaqLote* lote_para(GxPaq* p, const GxRegFile* r, const GxEstOrden* o, const GxPaqFormato* f, unsigned clase, uint32_t ne,
                            const uint32_t pt[2], uint32_t nm, int rep) {
    GxPaqLote* L = lote_decidir(p, r, o, f, clase, ne, pt, nm, NULL, 0, rep, NULL);
    if (L == NULL) return NULL;
    {
        uint32_t x;
        for (x = pt[0]; x; x &= x - 1u)
            if (ranura(p, L, r, bajo(x), 0) < 0) return NULL;
        for (x = pt[1]; x; x &= x - 1u)
            if (ranura(p, L, r, 32u + bajo(x), 0) < 0) return NULL;
        for (x = nm; x; x &= x - 1u)
            if (ranura(p, L, r, bajo(x), 1) < 0) return NULL;
    }
    if (L->n_paleta > p->st.max_paleta_lote) p->st.max_paleta_lote = L->n_paleta;
    return L;
}

/* sitio al final de las arenas para ne vértices y n_ind índices del lote L, y el dibujo anotado. NULL: sin memoria */
/* RKO (04/12/26 13:43) — T9.13b-1 (A): vtx/mtx/idx en la zona del lote (zona_res: puede mudarlo; se escribe en p->w[]) */
static GxPaqDibujo* reservar(GxPaq* p, GxPaqLote* L, uint32_t ne, uint32_t n_ind) {
    GxPaqDibujo* d;
    if (zona_res(p, L, ne * L->fmt.tam, ne * L->fmt.nmtx, n_ind * 2u) != 0 || (d = (GxPaqDibujo*)arena_res(&p->a_dib, sizeof *d)) == NULL)
        return NULL;
    return d;
}
static void anotar(GxPaq* p, GxPaqLote* L, GxPaqDibujo* d, uint32_t num, uint32_t ne, uint32_t n_ind, unsigned prim, uint8_t de_cache) {
    d->num = num, d->vtx_ini = L->n_vtx, d->vtx_n = ne, d->idx_ini = L->n_idx, d->idx_n = n_ind, d->prim = (uint8_t)prim, d->de_cache = de_cache;
    p->w[0] += ne * L->fmt.tam, p->w[1] += ne * L->fmt.nmtx, p->w[2] += n_ind * 2u, p->a_dib.n += (uint32_t)sizeof *d; /* RKO (04/12/26 13:43) — T9.13b-1 (A) */
    L->n_vtx += ne, L->n_idx += n_ind, L->n_dib++;
    p->st.vertices += ne, p->st.indices += n_ind;
    p->st.primitivos += n_ind / (L->clase == GXPAQ_TRI ? 3u : L->clase == GXPAQ_LIN ? 2u : 1u);
    if (de_cache) p->st.dib_cache++, p->st.vtx_cache += ne;
}

/* ---- la caché de DL ---- */
typedef struct DlDib {
    uint32_t pos, len, vsz;
    uint16_t nvtx;
    uint8_t op, vacio;
    uint16_t idx_min[GXDEC_NATTR], idx_max[GXDEC_NATTR];
    MallaOff mo;
} DlDib;

/* RKO (04/12/26 10:08) — T9.13a (A): el PLAN de una DL guardada, para repetirla como un bloque (dl_plan, dl_rapido): sus dibujos con vértices en TRAMOS
 * (consecutivos, misma disposición completa y clase de primitivo; los vacíos de entre medias van dentro y no cuentan), cada uno con sus datos
 * seguidos en e->datos (atributos; índices relativos al primer vértice del tramo; los MTXIDX crudos por atributo), la unión de sus filas
 * de matrices y el ORDEN en que los dibujos, uno a uno, pedirían ranura (0-63 posición/textura, 64 + fila las normales): con eso, meter el
 * tramo entero da los mismos bytes, ranuras, lotes y cuentas que meterlo dibujo a dibujo (lote_decidir). Y DlMin, lo poco de cada dibujo que
 * hace falta para anotarlo (8 bytes en vez de los 256 de DlDib). */
/* RKO (04/12/26 13:43) — T9.13b-1 (A): el registro del «ya está» de un tramo (antes LogTramo, por posición en un log del frame): dónde lo escribió
 * (o lo encontró ya escrito) en el frame `frame` la vez n.º k de la entrada en ese frame (DlTramo.ya[k]; una DL llamada dos veces en un frame
 * deja dos), con el b0 de los índices y la firma de las ranuras. frame = 0: nada */
#define GXPAQ_VECES 8u /* RKO (04/12/26 14:15) — T9.13b-1 (A): 4 → 8 (ver_1v1, 2.ª mitad: DL llamadas 5-8 veces por frame; 16 no da más) */
typedef struct YaRec {
    uint32_t frame, o[3];
    uint16_t b0;
    uint8_t n_sig, pad_;
    uint8_t sig[16];
    uint32_t filas[3]; /* RKO (04/12/26 13:55) — T9.13b-1 (A): el de un dibujo (meter_guardado): sus filas pt[0], pt[1] y nm (las de la firma) */
} YaRec;
/* RKO (04/12/26 14:25) — T9.13b-1 (A): el de un dibujo de la caché (tramos parciales y vía lenta): además, lo que su salida toma del REGISTRO del momento (la
 * disposición completada y las matrices por defecto): la vía lenta corre justo cuando el registro no es el del plan, y el mismo dibujo puede
 * salir con otra disposición u otras ranuras (red de triángulos, a169 y estrés). Comparado entero, sin hash */
typedef struct YaDib {
    YaRec y;
    GxPaqFormato f;
    uint8_t pad_[3];
    uint32_t def[9];
} YaDib;
typedef struct DlTramo {
    GxPaqFormato f;
    uint8_t clase, n_orden, hay_pn, pad_;
    uint32_t d0, nd, n_lleno, ne, n_ind, prim_n;
    uint32_t o_attr, o_ind, o_pn, o_tx[8];
    uint32_t pt[2], nm, mpn[2];
    uint8_t orden[96];
    YaRec ya[GXPAQ_VECES]; /* RKO (04/12/26 13:43) — T9.13b-1 (A) */
} DlTramo;
typedef struct DlMin {
    uint16_t ne;
    uint8_t prim, vacio;
    uint32_t n_ind;
} DlMin;

struct GxPaqDl {
    uint32_t dir, tam;
    uint32_t sello; /* RKO (04/12/26 10:05) — T9.13a (A): el sello global al grabarla (sello_rango; antes h_dl y rango[].h) */
    uint32_t vcd[2], vat[3][8], arr_base[12], arr_paso[12];
    uint8_t vats, guardable, ocupada, pad_;
    uint16_t arrays;
    uint32_t n_rango;
    struct { uint32_t ini, n; } rango[12];
    GxPaqArena dib;   /* DlDib */
    GxPaqArena datos; /* las mallas */
    uint32_t n_dib, n_ordenes, n_vtx, ult_frame;
    /* RKO (04/12/26 10:08) — T9.13a (A): el plan (plan = 1 si lo hay) y la clave con la que se hizo (lo que completar saca del registro y el
     * plan usa: el número de texgens y los índices de matriz POR DEFECTO —CP 0x30/0x40— que de verdad lee algún dibujo: el de posición si
     * el VCD no trae PNMTXIDX, el del texgen n < texgens si no trae TEXnMTXIDX; RKO (04/12/26 10:13) — T9.13a (A): antes, CP 0x30/0x40 enteros, y las DL que se
     * llaman con otro GXSetCurrentMtx iban dibujo a dibujo); el resto del registro que importa ya lo compara dl_valida (VCD, VAT, arrays) y
     * dentro de la DL no hay estado */
    GxPaqArena tramos, mini; /* DlTramo, DlMin */
    uint32_t n_tramos, n_vacios, n_lleno, ne_tot;
    uint32_t gen; /* RKO (04/12/26 10:14) — T9.13a (A): generación de la grabación (p->gen; única: nunca se repite) */
    uint8_t plan, k_ntg, k_usa_pn, k_usa_tx, k_def_pn, k_def_tx[8];
    uint8_t ref_dl, ref_rangos; /* RKO (04/12/26 11:19) — T9.13a (A): cuenta tomada en blq_ref por la DL y por sus ref_rangos primeros rangos */
    uint32_t vez_frame, vez; /* RKO (04/12/26 13:43) — T9.13b-1 (A): aciertos de la entrada en el frame vez_frame (la vez de cada uno: YaRec y la clave del lote) */
    GxPaqArena ya_dib; /* RKO (04/12/26 13:55) — T9.13b-1 (A): el «ya está» de los dibujos que van de uno en uno en un tramo «parcial»: YaRec[n_dib][2] (vez 0 y 1), al primer uso */
};

/* RKO (04/12/26 11:19) — T9.13a (A): TOPE Y LIBERACIÓN de las copias (gxpaq.h). Un bloque sin entradas que lo usen pierde su copia: el hueco va a libres y el
 * bloque se olvida (blq_frame = 0: si se vuelve a mirar, copia nueva y sello nuevo, mayor que el de cualquier entrada que exista) */
static void blq_soltar(GxPaq* p, uint32_t b) {
    if (p->blq_copia[b] != 0) {
        if (p->n_libres == p->cap_libres) {
            const uint32_t nc = p->cap_libres ? 2u * p->cap_libres : 1024u;
            uint32_t* nl = (uint32_t*)realloc(p->libres, (size_t)nc * sizeof *nl);
            if (nl != NULL) p->libres = nl, p->cap_libres = nc;
        }
        if (p->n_libres < p->cap_libres) p->libres[p->n_libres++] = p->blq_copia[b] - 1u; /* sin memoria, el hueco se pierde hasta compactar */
        p->blq_copia[b] = 0, p->vivas--;
    }
    p->blq_frame[b] = 0;
}
static void refs_rango(GxPaq* p, uint32_t ini, uint32_t n, int mas) {
    uint32_t b, b1;
    if (n == 0 || p->n_blq == 0) return;
    b1 = (ini + n - 1u) / GXPAQ_BLQ;
    if (b1 >= p->n_blq) b1 = p->n_blq - 1u;
    for (b = ini / GXPAQ_BLQ; b <= b1; b++) {
        if (mas) p->blq_ref[b]++;
        else if (p->blq_ref[b] != 0 && --p->blq_ref[b] == 0) blq_soltar(p, b);
    }
}
static void refs_soltar(GxPaq* p, GxPaqDl* e) {
    uint32_t i;
    if (e->ref_dl) refs_rango(p, e->dir & 0x3FFFFFFFu, e->tam, 0);
    for (i = 0; i < e->ref_rangos; i++) refs_rango(p, e->rango[i].ini, e->rango[i].n, 0);
    e->ref_dl = 0, e->ref_rangos = 0;
}
/* las copias sin dueño fuera y, si sobran huecos (más de 1/4 de lo vivo), a_copias de nuevo en el orden de los bloques (las rachas de
 * sello_rango vuelven a ser seguidas) y del tamaño justo */
static void copias_ordenar(GxPaq* p);
static void copias_recoger(GxPaq* p) {
    uint32_t b;
    for (b = 0; b < p->n_blq; b++)
        if (p->blq_copia[b] != 0 && p->blq_ref[b] == 0) blq_soltar(p, b);
    if (p->a_copias.n / GXPAQ_BLQ - p->vivas <= p->vivas / 4u) return;
    copias_ordenar(p);
}
/* RKO (04/12/26 15:21) — T9.13b-1 (A): a_copias en el orden de los bloques y del tamaño justo (aparte, para el barrido de val_barrer) */
static void copias_ordenar(GxPaq* p) {
    uint32_t b, k = 0;
    GxPaqArena na;
    p->orden_frame = p->frame;
    memset(&na, 0, sizeof na);
    if (p->vivas > 0 && arena_res(&na, p->vivas * GXPAQ_BLQ) == NULL) return;
    for (b = 0; b < p->n_blq; b++)
        if (p->blq_copia[b] != 0) {
            memcpy(na.p + (size_t)k * GXPAQ_BLQ, p->a_copias.p + (size_t)(p->blq_copia[b] - 1u) * GXPAQ_BLQ, GXPAQ_BLQ);
            p->blq_copia[b] = 1u + k++;
        }
    na.n = k * GXPAQ_BLQ;
    arena_libre(&p->a_copias);
    p->a_copias = na, p->n_libres = 0;
}

static uint32_t dl_ranura(uint32_t dir, uint32_t tam, uint32_t mask) { return ((dir * H1) ^ (tam * H2) ^ (dir >> 7)) & mask; }

static int tabla_rehacer(GxPaq* p, uint32_t cap) {
    int32_t* t = (int32_t*)malloc((size_t)cap * sizeof *t);
    uint32_t i;
    if (t == NULL) return -1;
    for (i = 0; i < cap; i++) t[i] = -1;
    for (i = 0; i < p->n_dl; i++) {
        uint32_t k;
        if (!p->dl[i].ocupada) continue;
        k = dl_ranura(p->dl[i].dir, p->dl[i].tam, cap - 1u);
        while (t[k] >= 0) k = (k + 1u) & (cap - 1u);
        t[k] = (int32_t)i;
    }
    free(p->tabla);
    p->tabla = t, p->n_tabla = cap;
    return 0;
}

/* RKO (11/12/26 12:00) — T9.19 (A): LAS VARIANTES. El CP del que depende una entrada (lo que dl_valida mira antes de la RAM: VCD, VAT de los formatos que
 * usa, base y paso de sus arrays). En combate (PC, sesión entera del 1v1, build/t919/a/trab) la MISMA DL se llama en el mismo frame con dos VAT
 * distintos en la mitad de los frames: con una entrada por DL, cada llamada invalidaba la grabación de la otra (92 DL convertidas de nuevo en cada
 * frame; gxpaq ×1,9). Ahora hay hasta GXPAQ_VARIANTES entradas por (dir, tam), una por CP: dl_buscar da la que tiene el CP de r (si no, la menos usada,
 * que dl_valida rechaza) y llamada_dl graba una variante nueva mientras quepa. La validación es la de siempre: la salida no cambia. */
#define GXPAQ_VARIANTES 4u
static int dl_cp_igual(const GxPaqDl* e, const GxRegFile* r) {
    uint32_t i;
    if (r->cp[0x50] != e->vcd[0] || r->cp[0x60] != e->vcd[1]) return 0;
    for (i = 0; i < 8u; i++)
        if (((e->vats >> i) & 1u) && (r->cp[0x70 + i] != e->vat[0][i] || r->cp[0x80 + i] != e->vat[1][i] || r->cp[0x90 + i] != e->vat[2][i]))
            return 0;
    for (i = 0; i < 12u; i++)
        if (((e->arrays >> i) & 1u) && (r->cp[0xA0 + i] != e->arr_base[i] || r->cp[0xB0 + i] != e->arr_paso[i])) return 0;
    return 1;
}
/* la entrada de (dir, tam) para el CP de r: una que no se puede guardar (manda, como antes), la del mismo CP o, si no hay, la de ult_frame más viejo;
 * -1 sin ninguna. n_var (si no es NULL): cuántas hay de (dir, tam) cuando ninguna tiene ese CP (0 si se devuelve la del mismo CP) */
static int32_t dl_buscar(const GxPaq* p, uint32_t dir, uint32_t tam, const GxRegFile* r, uint32_t* n_var) {
    uint32_t k, n = 0;
    int32_t viejo = -1;
    if (n_var != NULL) *n_var = 0;
    if (p->n_tabla == 0) return -1;
    k = dl_ranura(dir, tam, p->n_tabla - 1u);
    while (p->tabla[k] >= 0) {
        const int32_t j = p->tabla[k];
        const GxPaqDl* e = &p->dl[j];
        if (e->dir == dir && e->tam == tam) {
            if (!e->guardable || dl_cp_igual(e, r)) return j;
            if (viejo < 0 || e->ult_frame < p->dl[viejo].ult_frame) viejo = j;
            n++;
        }
        k = (k + 1u) & (p->n_tabla - 1u);
    }
    if (n_var != NULL) *n_var = n;
    return viejo;
}

static int32_t dl_nueva(GxPaq* p, uint32_t dir, uint32_t tam) {
    GxPaqDl* e;
    uint32_t i;
    for (i = 0; i < p->n_dl && p->dl[i].ocupada; i++) {}
    if (i == p->n_dl) {
        if (p->n_dl == p->cap_dl) {
            uint32_t cap = p->cap_dl ? 2u * p->cap_dl : 256u;
            GxPaqDl* nb = (GxPaqDl*)realloc(p->dl, cap * sizeof *nb);
            if (nb == NULL) return -1;
            p->dl = nb, p->cap_dl = cap;
        }
        memset(&p->dl[p->n_dl], 0, sizeof p->dl[0]);
        p->n_dl++;
    }
    e = &p->dl[i];
    e->dir = dir, e->tam = tam, e->ocupada = 1;
    if (2u * (p->n_dl + 1u) > p->n_tabla && tabla_rehacer(p, p->n_tabla ? 2u * p->n_tabla : 1024u) != 0) return -1;
    {
        uint32_t k = dl_ranura(dir, tam, p->n_tabla - 1u);
        while (p->tabla[k] >= 0 && p->tabla[k] != (int32_t)i) k = (k + 1u) & (p->n_tabla - 1u);
        p->tabla[k] = (int32_t)i;
    }
    return (int32_t)i;
}

static void dl_cuenta(GxPaq* p) {
    uint32_t i, kb = 0, n = 0;
    for (i = 0; i < p->n_dl; i++)
        if (p->dl[i].ocupada) n++, kb += (p->dl[i].dib.cap + p->dl[i].datos.cap + p->dl[i].tramos.cap + p->dl[i].mini.cap + p->dl[i].ya_dib.cap + 1023u) / 1024u; /* RKO (04/12/26 13:57) — T9.13b-1 (A): + ya_dib */ /* RKO (04/12/26 10:08) — T9.13a (A) */
    kb += (p->a_copias.cap + 1023u) / 1024u; /* RKO (04/12/26 10:05) — T9.13a (A): y las copias de los bloques (validación) */
    p->st.copias_kb = (p->a_copias.cap + 1023u) / 1024u; /* RKO (04/12/26 11:19) — T9.13a (A) */
    p->st.cache_entradas = n, p->st.cache_kb = kb;
    p->dl_bytes = kb;
}

/* ¿vale la entrada tal como está la RAM y el registro? (CP, bytes de la DL, rangos de array) */
static int dl_valida(GxPaq* p, const GxPaqDl* e, const GxRegFile* r) {
    uint32_t i;
    if (r->cp[0x50] != e->vcd[0] || r->cp[0x60] != e->vcd[1]) return 0;
    for (i = 0; i < 8u; i++)
        if (((e->vats >> i) & 1u) && (r->cp[0x70 + i] != e->vat[0][i] || r->cp[0x80 + i] != e->vat[1][i] || r->cp[0x90 + i] != e->vat[2][i]))
            return 0;
    for (i = 0; i < 12u; i++)
        if (((e->arrays >> i) & 1u) && (r->cp[0xA0 + i] != e->arr_base[i] || r->cp[0xB0 + i] != e->arr_paso[i])) return 0;
    if (p->cfg.ablar & GXPAQ_ABL_VALIDAR) return 1; /* RKO (04/12/26 09:36) — T9.13a (A): solo medida */
    if (sello_rango(p, e->dir & 0x3FFFFFFFu, e->tam) > e->sello) return 0;
    for (i = 0; i < e->n_rango; i++)
        if (gxdec_host(&p->es->dec.mem, e->rango[i].ini, e->rango[i].n) == NULL || sello_rango(p, e->rango[i].ini, e->rango[i].n) > e->sello)
            return 0;
    return 1;
}

/* al acabar de grabar una DL (FIN_DL): el CP del que depende y los rangos de array que lee */
static void dl_cerrar(GxPaq* p, GxPaqDl* e, const GxRegFile* r) {
    uint32_t mn[12], mxe[12], i, j;
    const DlDib* d = (const DlDib*)(const void*)e->dib.p;
    if (!e->guardable) return;
    for (i = 0; i < 12u; i++) mn[i] = UINT32_MAX, mxe[i] = 0;
    e->vats = 0, e->arrays = 0;
    for (j = 0; j < e->n_dib; j++) {
        GxVtxAttr at[GXDEC_NATTR];
        const unsigned vat = d[j].op & 7u;
        e->vats |= (uint8_t)(1u << vat);
        if (d[j].nvtx == 0) continue;
        gxdec_vtx(r, vat, at);
        for (i = GXDEC_ATTR_POS; i < GXDEC_NATTR; i++) {
            const GxVtxAttr* x = &at[i];
            uint32_t a, paso, elem, ini, fin;
            if (x->tipo < 2 || d[j].idx_min[i] > d[j].idx_max[i]) continue;
            a = x->array;
            paso = r->cp[0xB0 + a] & 0xFFu;
            if (i == GXDEC_ATTR_POS) elem = (x->cnt ? 3u : 2u) * tam_comp(x->fmt & 7u);
            else if (i == GXDEC_ATTR_NRM) elem = (x->cnt ? 9u : 3u) * tam_comp(x->fmt & 7u);
            else if (i <= GXDEC_ATTR_CLR1) elem = (x->fmt & 7u) == 0 || (x->fmt & 7u) == 3 ? 2u : (x->fmt & 7u) == 1 || (x->fmt & 7u) == 4 ? 3u : 4u;
            else elem = (x->cnt ? 2u : 1u) * tam_comp(x->fmt & 7u);
            ini = (r->cp[0xA0 + a] & 0x3FFFFFFFu) + d[j].idx_min[i] * paso;
            fin = (r->cp[0xA0 + a] & 0x3FFFFFFFu) + d[j].idx_max[i] * paso + elem;
            e->arrays |= (uint16_t)(1u << a);
            if (ini < mn[a]) mn[a] = ini;
            if (fin > mxe[a]) mxe[a] = fin;
        }
    }
    e->vcd[0] = r->cp[0x50], e->vcd[1] = r->cp[0x60];
    for (i = 0; i < 8u; i++) e->vat[0][i] = r->cp[0x70 + i], e->vat[1][i] = r->cp[0x80 + i], e->vat[2][i] = r->cp[0x90 + i];
    e->n_rango = 0;
    for (i = 0; i < 12u; i++) {
        e->arr_base[i] = r->cp[0xA0 + i], e->arr_paso[i] = r->cp[0xB0 + i];
        if ((e->arrays >> i) & 1u) {
            const uint8_t* q = gxdec_host(&p->es->dec.mem, mn[i], mxe[i] - mn[i]);
            if (q == NULL) { e->guardable = 0; return; }
            e->rango[e->n_rango].ini = mn[i], e->rango[e->n_rango].n = mxe[i] - mn[i];
            if (sello_rango(p, mn[i], mxe[i] - mn[i]) == UINT32_MAX) { e->guardable = 0; return; }
            e->n_rango++;
        }
    }
    for (i = 0; i < e->n_rango; i++) refs_rango(p, e->rango[i].ini, e->rango[i].n, 1); /* RKO (04/12/26 11:19) — T9.13a (A): los rangos, con dueño */
    e->ref_rangos = (uint8_t)e->n_rango;
    e->sello = p->sello; /* RKO (04/12/26 10:05) — T9.13a (A): todos sus bloques mirados en este frame: vale mientras ninguno cambie */
}

/* ---- las ranuras de matriz de los vértices ---- */
/* las filas (bits de 0-63) que leen n índices de matriz q[0], q[paso]… */
static void filas_de(const uint8_t* q, uint32_t paso, uint32_t ne, uint32_t out[2]) {
    uint32_t v;
    for (v = 0; v < ne; v++, q += paso) {
        const unsigned t = q[0] & 0x3Fu;
        out[t >> 5] |= 1u << (t & 31u);
    }
}
/* las filas de posición/textura (pt) y de normales (nm) de un dibujo: las del vértice (mpn / mtx[n], si los trae) o las de CP */
static void filas(const GxPaqFormato* f, const uint32_t* mpn, const uint32_t (*mtx)[2], const uint8_t* const tx[8], unsigned def_pn,
                  const unsigned def_tx[8], uint32_t pt[2], uint32_t* nm) {
    unsigned n;
    if (mpn != NULL) pt[0] |= mpn[0], pt[1] |= mpn[1];
    else pt[def_pn >> 5] |= 1u << (def_pn & 31u);
    *nm = f->nnrm ? pt[0] | pt[1] : 0u; /* fila & 31 */
    for (n = 0; n < f->ntexgen; n++) {
        if (tx[n] != NULL) pt[0] |= mtx[n][0], pt[1] |= mtx[n][1];
        else pt[def_tx[n] >> 5] |= 1u << (def_tx[n] & 31u);
    }
}
/* las ranuras de ne vértices en m (f->nmtx por vértice): la fila de cada uno sale de pn[v·pp] / tx[n][v·tp] (& 0x3F) o, sin ellos, de CP */
static void poner_ranuras(const GxPaq* p, const GxPaqFormato* f, uint32_t ne, const uint8_t* pn, uint32_t pp, const uint32_t mpn[2],
                          const uint8_t* const tx[8], uint32_t tp, unsigned def_pn, const unsigned def_tx[8], uint8_t* m) {
    uint8_t pat[2u + 8u], dtx[8];
    unsigned n;
    uint32_t v;
    int fijo = pn == NULL;
    for (n = 0; n < f->ntexgen; n++) {
        dtx[n] = p->ranura_pt[def_tx[n]];
        if (tx[n] != NULL) fijo = 0;
    }
    if (fijo) { /* todos los vértices con las mismas ranuras */
        pat[0] = p->ranura_pt[def_pn];
        if (f->nnrm) pat[f->m_nrm] = p->ranura_n[def_pn & 31u];
        for (n = 0; n < f->ntexgen; n++) pat[f->m_tex + n] = dtx[n];
        if (f->nmtx == 1u) memset(m, pat[0], ne);
        else
            for (v = 0; v < ne; v++, m += f->nmtx) memcpy(m, pat, f->nmtx);
        return;
    }
    if (fijo == 0 && pn != NULL) {
        int sin_tx = 1;
        for (n = 0; n < f->ntexgen; n++)
            if (tx[n] != NULL) sin_tx = 0;
        if (sin_tx && f->nmtx <= 4u) { /* lo normal (envolventes de HSD): las ranuras solo dependen de la fila de PNMTXIDX: una tabla por fila */
            uint8_t tab[64][4];
            uint32_t x, k;
            for (k = 0; k < 2u; k++)
                for (x = mpn[k]; x; x &= x - 1u) { /* solo las filas que usa (mpn) */
                    const unsigned fila = 32u * k + bajo(x);
                    tab[fila][0] = p->ranura_pt[fila];
                    if (f->nnrm) tab[fila][f->m_nrm] = p->ranura_n[fila & 31u];
                    for (n = 0; n < f->ntexgen; n++) tab[fila][f->m_tex + n] = dtx[n];
                }
            switch (f->nmtx) {
            case 1: for (v = 0; v < ne; v++) m[v] = tab[pn[v * pp] & 0x3Fu][0]; break;
            case 2: for (v = 0; v < ne; v++, m += 2) memcpy(m, tab[pn[v * pp] & 0x3Fu], 2); break;
            case 3: for (v = 0; v < ne; v++, m += 3) memcpy(m, tab[pn[v * pp] & 0x3Fu], 3); break;
            default: for (v = 0; v < ne; v++, m += 4) memcpy(m, tab[pn[v * pp] & 0x3Fu], 4); break;
            }
            return;
        }
    }
    for (v = 0; v < ne; v++, m += f->nmtx) {
        const unsigned fila = pn != NULL ? pn[v * pp] & 0x3Fu : def_pn;
        m[0] = p->ranura_pt[fila];
        if (f->nnrm) m[f->m_nrm] = p->ranura_n[fila & 31u];
        for (n = 0; n < f->ntexgen; n++) m[f->m_tex + n] = tx[n] != NULL ? p->ranura_pt[tx[n][v * tp] & 0x3Fu] : dtx[n];
    }
}

/* índices de un dibujo guardado (locales) al lote: + b0 */
static void rebasar(uint16_t* restrict ix, const uint16_t* restrict li, uint32_t n, uint32_t b0) {
    uint32_t v;
    const uint16_t b = (uint16_t)b0;
    for (v = 0; v < n; v++) ix[v] = (uint16_t)(li[v] + b);
}

/* ---- RKO (04/12/26 10:09) — T9.13a (A): la DL de la caché como UN BLOQUE (el plan y su repetición; contrato y porqués en DlTramo y lote_decidir) ---- */
/* un dibujo guardado al lote, dibujo a dibujo (la vía de siempre; f completa, ya con las cuentas de completar hechas por el llamador) */
/* RKO (04/12/26 13:55) — T9.13b-1 (A): rec ≠ NULL (solo desde dl_rapido, con la clave del plan: misma disposición y filas por defecto que lee) = el
 * «ya está» de este dibujo (como el de los tramos, dl_rapido; la firma de ranuras va con sus filas) */
static int meter_guardado(GxPaq* p, const GxRegFile* r, const GxEstOrden* o, const MallaOff* mo, const GxPaqFormato* f, const uint8_t* base,
                          uint32_t num, unsigned prim, unsigned def_pn, const unsigned def_tx[8], YaDib* yd) {
    const uint32_t abl = p->cfg.ablar;
    const uint8_t* pn = mo->o_pn != SIN_OFF ? base + mo->o_pn : NULL;
    const uint8_t* tx[8];
    const uint16_t* li = (const uint16_t*)(const void*)(base + mo->o_ind);
    uint32_t pt[2] = {0, 0}, nm = 0, b0;
    unsigned n;
    GxPaqLote* L;
    GxPaqDibujo* d;
    uint16_t* ix;
    uint8_t sig[16], n_sig = 0;
    int ant = 0, ya_m = 0, ya_i = 0;
    for (n = 0; n < 8u; n++) tx[n] = mo->o_tx[n] != SIN_OFF ? base + mo->o_tx[n] : NULL;
    filas(f, pn != NULL ? mo->m_pn : NULL, mo->m_tx, tx, def_pn, def_tx, pt, &nm);
    if ((L = lote_para(p, r, o, f, mo->clase, mo->ne, pt, nm, 1)) == NULL || (d = reservar(p, L, mo->ne, mo->n_ind)) == NULL) return GXPAQ_SIN_MEM;
    b0 = L->n_vtx;
    YaRec* rec = yd != NULL && abl == 0 ? &yd->y : NULL; /* RKO (04/12/26 14:25) — T9.13b-1 (A): YaDib */
    if (rec != NULL) { /* RKO (04/12/26 13:55) — T9.13b-1 (A): la firma (ranura de cada fila, en el orden de las filas) y el «ya está» */
        const uint32_t w3[3] = {pt[0], pt[1], nm};
        uint32_t x, q;
        for (q = 0; q < 3u; q++)
            for (x = w3[q]; x; x &= x - 1u) {
                const unsigned fila = bajo(x);
                if (n_sig < 16u) sig[n_sig] = q == 2u ? p->ranura_n[fila] : p->ranura_pt[32u * q + fila];
                if (n_sig < 0xFFu) n_sig++;
            }
        ant = rec->frame != 0 && rec->frame + 1u == p->frame && rec->o[0] == p->w[0] && memcmp(&yd->f, f, sizeof *f) == 0;
        ya_m = ant && rec->o[1] == p->w[1] && yd->def[0] == def_pn && memcmp(yd->def + 1, def_tx, sizeof yd->def - sizeof yd->def[0]) == 0 &&
               n_sig <= 16u && rec->n_sig == n_sig && rec->filas[0] == pt[0] && rec->filas[1] == pt[1] &&
               rec->filas[2] == nm && memcmp(rec->sig, sig, n_sig) == 0;
        ya_i = ant && rec->o[2] == p->w[2] && rec->b0 == (uint16_t)b0;
    }
    /* RKO (04/12/26 09:36) — T9.13a (A): las ablaciones (solo medida) y los bytes copiados */
    if (ant) p->st.ya_vtx += mo->ne * f->tam;
    else if (!(abl & GXPAQ_ABL_COPIA)) memcpy(p->a_vtx.p + p->w[0], base + mo->o_attr, (size_t)mo->ne * f->tam); /* RKO (04/12/26 13:43) — T9.13b-1 (A): p->w */
    p->st.bytes_copia += mo->ne * f->tam;
#ifdef GXPAQ_ZDIAG
    if (!ant) gxpaq_zdiag[5] += mo->ne * f->tam;
#endif
    if (ya_m) p->st.ya_mtx += mo->ne * f->nmtx;
    else if (!(abl & GXPAQ_ABL_RANURAS)) poner_ranuras(p, f, mo->ne, pn, 1, mo->m_pn, tx, 1, def_pn, def_tx, p->a_mtx.p + p->w[1]);
    ix = (uint16_t*)(void*)(p->a_idx.p + p->w[2]);
    if (ya_i) p->st.ya_idx += mo->n_ind * 2u;
    else if (!(abl & GXPAQ_ABL_INDICES)) rebasar(ix, li, mo->n_ind, b0 - mo->vofs); /* los índices guardados empiezan en vofs (dl_plan) */
    if (rec != NULL) { /* los bytes ya están: el registro, para el frame siguiente */
        rec->frame = p->frame, rec->o[0] = p->w[0], rec->o[1] = p->w[1], rec->o[2] = p->w[2], rec->b0 = (uint16_t)b0, rec->n_sig = n_sig;
        rec->filas[0] = pt[0], rec->filas[1] = pt[1], rec->filas[2] = nm;
        memcpy(rec->sig, sig, n_sig <= 16u ? n_sig : 16u);
        yd->f = *f, yd->def[0] = def_pn, memcpy(yd->def + 1, def_tx, sizeof yd->def - sizeof yd->def[0]);
    }
    anotar(p, L, d, num, mo->ne, mo->n_ind, prim, 1);
    return 0;
}

/* al cerrar una DL guardable: los tramos (DlTramo), DlMin y los datos de e->datos reordenados por tramos (cada MallaOff apunta a su trozo,
 * con vofs). Con el registro r de la grabación (el mismo de todos sus dibujos: dentro no hay estado). Sin memoria, sin plan (vía lenta). */
static void dl_plan(GxPaq* p, GxPaqDl* e, const GxRegFile* r) {
    DlDib* dd = (DlDib*)(void*)e->dib.p;
    DlMin* mi;
    GxPaqArena nd;
    uint32_t j, k, nt = 0, seen[3] = {0, 0, 0};
    unsigned def_pn, def_tx[8];
    e->plan = 0, e->tramos.n = 0, e->mini.n = 0, e->n_tramos = 0, e->n_vacios = 0, e->n_lleno = 0, e->ne_tot = 0;
    e->ya_dib.n = 0; /* RKO (04/12/26 13:57) — T9.13b-1 (A): plan nuevo, registros nuevos (a cero al primer uso) */
    if (!e->guardable || e->n_dib == 0) return;
    if (arena_res(&e->mini, e->n_dib * (uint32_t)sizeof(DlMin)) == NULL) return;
    mi = (DlMin*)(void*)e->mini.p;
    e->mini.n = e->n_dib * (uint32_t)sizeof(DlMin);
    for (j = 0; j < e->n_dib; j++) {
        MallaOff* mo = &dd[j].mo;
        DlTramo* t = nt ? (DlTramo*)(void*)e->tramos.p + (nt - 1u) : NULL;
        GxPaqFormato f = mo->f;
        const uint8_t* tx[8];
        uint8_t nuevas[96];
        uint32_t pt[2] = {0, 0}, nm = 0, x, w[3], vis[3];
        unsigned n, nn = 0, q;
        mi[j].ne = (uint16_t)mo->ne, mi[j].prim = (uint8_t)(dd[j].op & 0xF8u), mi[j].vacio = dd[j].vacio, mi[j].n_ind = mo->n_ind;
        if (dd[j].vacio) {
            e->n_vacios++;
            if (t != NULL) t->nd = j + 1u - t->d0;
            continue;
        }
        completar_puro(r, &f, &def_pn, def_tx);
        for (n = 0; n < 8u; n++) tx[n] = mo->o_tx[n] != SIN_OFF ? e->datos.p : NULL; /* filas solo mira si hay */
        filas(&f, mo->o_pn != SIN_OFF ? mo->m_pn : NULL, mo->m_tx, tx, def_pn, def_tx, pt, &nm);
        w[0] = pt[0], w[1] = pt[1], w[2] = nm;
        /* las filas nuevas para el tramo abierto, en el orden de lote_para (pt[0], pt[1], nm; de menor a mayor) */
        for (q = 0; q < 2u; q++) {
            const int nuevo = q == 1u;
            if (nuevo) nn = 0;
            vis[0] = nuevo ? 0u : seen[0], vis[1] = nuevo ? 0u : seen[1], vis[2] = nuevo ? 0u : seen[2];
            for (k = 0; k < 3u; k++)
                for (x = w[k] & ~vis[k]; x; x &= x - 1u) nuevas[nn++] = (uint8_t)((k == 2u ? 64u : 32u * k) + bajo(x));
            if (nuevo || t == NULL) break;
            if (memcmp(&t->f, &mo->f, sizeof f) == 0 && t->clase == mo->clase && t->ne + mo->ne <= 65536u &&
                t->n_orden + nn <= p->cfg.max_paleta && t->n_orden + nn <= 96u)
                break;
            t = NULL; /* corta el tramo: se recuentan las filas para uno nuevo */
        }
        if (t == NULL) {
            if (arena_res(&e->tramos, (uint32_t)sizeof(DlTramo)) == NULL) return;
            t = (DlTramo*)(void*)e->tramos.p + nt++;
            e->tramos.n += (uint32_t)sizeof(DlTramo);
            memset(t, 0, sizeof *t);
            t->f = mo->f, t->clase = mo->clase, t->d0 = j, t->hay_pn = (uint8_t)(mo->o_pn != SIN_OFF);
            seen[0] = seen[1] = seen[2] = 0;
        }
        memcpy(t->orden + t->n_orden, nuevas, nn);
        t->n_orden = (uint8_t)(t->n_orden + nn);
        seen[0] |= w[0], seen[1] |= w[1], seen[2] |= w[2];
        t->pt[0] |= pt[0], t->pt[1] |= pt[1], t->nm |= nm, t->mpn[0] |= mo->m_pn[0], t->mpn[1] |= mo->m_pn[1];
        mo->vofs = t->ne;
        t->ne += mo->ne, t->n_ind += mo->n_ind, t->n_lleno++, t->nd = j + 1u - t->d0;
        t->prim_n += mo->n_ind / (mo->clase == GXPAQ_TRI ? 3u : mo->clase == GXPAQ_LIN ? 2u : 1u);
        e->n_lleno++, e->ne_tot += mo->ne;
    }
    /* los datos, por tramos */
    memset(&nd, 0, sizeof nd);
    for (k = 0; k < nt; k++) {
        DlTramo* t = (DlTramo*)(void*)e->tramos.p + k;
        const uint32_t tam = t->ne * t->f.tam, ti = (t->n_ind * 2u + 3u) & ~3u;
        const MallaOff* m0 = &dd[t->d0].mo;
        uint32_t nmi = t->hay_pn, n, o, iofs = 0;
        while (dd[t->d0 + iofs].vacio) iofs++; /* el primero con vértices (los vacíos no tienen MallaOff) */
        m0 = &dd[t->d0 + iofs].mo;
        for (n = 0; n < 8u; n++) nmi += m0->o_tx[n] != SIN_OFF;
        if (arena_res(&nd, tam + ti + nmi * t->ne + 3u) == NULL) { arena_libre(&nd); return; }
        nd.n = (nd.n + 3u) & ~3u;
        t->o_attr = nd.n, t->o_ind = nd.n + tam, o = t->o_ind + ti;
        t->o_pn = SIN_OFF;
        if (t->hay_pn) t->o_pn = o, o += t->ne;
        for (n = 0; n < 8u; n++) {
            t->o_tx[n] = SIN_OFF;
            if (m0->o_tx[n] != SIN_OFF) t->o_tx[n] = o, o += t->ne;
        }
        iofs = 0;
        for (j = t->d0; j < t->d0 + t->nd; j++) {
            MallaOff* mo = &dd[j].mo;
            const uint16_t* li;
            uint16_t* di;
            uint32_t v;
            if (dd[j].vacio) continue;
            memcpy(nd.p + t->o_attr + mo->vofs * t->f.tam, e->datos.p + mo->o_attr, (size_t)mo->ne * t->f.tam);
            li = (const uint16_t*)(const void*)(e->datos.p + mo->o_ind);
            di = (uint16_t*)(void*)(nd.p + t->o_ind) + iofs;
            for (v = 0; v < mo->n_ind; v++) di[v] = (uint16_t)(li[v] + mo->vofs);
            if (t->hay_pn) memcpy(nd.p + t->o_pn + mo->vofs, e->datos.p + mo->o_pn, mo->ne);
            for (n = 0; n < 8u; n++)
                if (t->o_tx[n] != SIN_OFF) memcpy(nd.p + t->o_tx[n] + mo->vofs, e->datos.p + mo->o_tx[n], mo->ne);
            mo->o_attr = t->o_attr + mo->vofs * t->f.tam, mo->o_ind = t->o_ind + 2u * iofs;
            if (t->hay_pn) mo->o_pn = t->o_pn + mo->vofs;
            for (n = 0; n < 8u; n++)
                if (t->o_tx[n] != SIN_OFF) mo->o_tx[n] = t->o_tx[n] + mo->vofs;
            iofs += mo->n_ind;
        }
        nd.n = o;
    }
    arena_libre(&e->datos);
    e->datos = nd;
    e->n_tramos = nt;
    if (nt == 0) { e->plan = 0; return; } /* RKO (04/12/26 10:20) — T9.13a (A): DL sin dibujos con vértices: sin plan (la vía de siempre) */
    { /* la clave (struct GxPaqDl) */
        GxPaqFormato f0 = ((const DlTramo*)(const void*)e->tramos.p)->f;
        unsigned n;
        completar_puro(r, &f0, &def_pn, def_tx);
        e->k_ntg = f0.ntexgen, e->k_def_pn = (uint8_t)def_pn, e->k_usa_tx = 0;
        e->k_usa_pn = (uint8_t)!((const DlTramo*)(const void*)e->tramos.p)->hay_pn;
        for (n = 0; n < 8u; n++) {
            e->k_def_tx[n] = (uint8_t)def_tx[n];
            if (n < f0.ntexgen && ((const DlTramo*)(const void*)e->tramos.p)->o_tx[n] == SIN_OFF) e->k_usa_tx |= (uint8_t)(1u << n);
        }
    }
    e->plan = nt != 0;
}

/* el acierto como un bloque (dl_repetir lo elige: hay plan, sin 16:9 y la misma clave): gxestado de una vez (gxestado_dibujos) y cada tramo
 * de una vez (una decisión de lote, sus ranuras en el orden del plan, una copia de atributos, ranuras e índices del tramo entero). Lo que
 * sale (lotes, bytes, cuentas, el estado de gxestado al acabar) es lo mismo que dibujo a dibujo. Diferencia, solo de orden y solo para
 * el gancho cb_lote: las cuentas de gxestado (dibujos_quitados, perspectivas) de toda la DL ya están sumadas cuando se abre su primer lote. */
/* RKO (04/12/26 10:14) — T9.13a (A): «LA SALIDA YA ESTÁ AHÍ». Las arenas del frame (a_vtx, a_mtx, a_idx) las escribe solo gxpaq y NADIE más
 * las toca (el backend las lee: punteros const; la capacidad crece con realloc, que conserva el contenido). Si un tramo de la caché va a
 * escribir en la MISMA posición en la que el frame anterior escribió el MISMO tramo (misma entrada y generación de la caché: sus datos guardados
 * no han cambiado; mismo n.º de tramo), esos bytes ya están: los atributos siempre; las ranuras si además las filas del tramo tienen las mismas
 * ranuras (la firma: la ranura de cada fila de su orden, hasta 16); los índices si además el primer vértice del lote (b0) es el mismo.
 * Es EXACTO (no se adivina: se comprueba la procedencia de los bytes que hay) y depende de que el frame se parezca al anterior: si no, se
 * escribe como siempre. Solo sin ablaciones (con ellas la arena no tiene lo que dice el registro).
 * RKO (04/12/26 13:45) — T9.13b-1 (A): el registro va en el propio tramo (YaRec, uno por vez que se repite la entrada en el frame) y la posición la
 * da la ARENA ESTABLE (arriba): la garantía de que nadie pisó esos bytes es su invariante (ningún byte se escribe dos veces en un frame). */
/* RKO (04/12/26 14:15) — T9.13b-1 (A): el registro del «ya está» del dibujo j de la entrada en su vez del frame (n_dib × GXPAQ_VECES, a cero al
 * primer uso; *rec = NULL si la vez pasa de GXPAQ_VECES). Lo comparten los tramos parciales (dl_rapido) y la vía lenta (dl_repetir): dice qué
 * se escribió y dónde, no por qué vía. -1 = sin memoria */
static int ya_dib_rec(GxPaqDl* e, uint32_t j, uint32_t vez, YaDib** rec) {
    const uint32_t nb = e->n_dib * GXPAQ_VECES * (uint32_t)sizeof(YaDib);
    *rec = NULL;
    if (vez >= GXPAQ_VECES) return 0;
    if (e->ya_dib.n < nb) {
        if (arena_res(&e->ya_dib, nb - e->ya_dib.n) == NULL) return -1;
        memset(e->ya_dib.p + e->ya_dib.n, 0, nb - e->ya_dib.n);
        e->ya_dib.n = nb;
    }
    *rec = (YaDib*)(void*)e->ya_dib.p + GXPAQ_VECES * j + vez;
    return 0;
}

/* RKO (11/12/26 12:33) — T9.19 (A): + clase_ancho y k (gxestado_ancho_bloque: las que gxestado_orden daría a cada dibujo de la DL; sin 16:9, TAL y 1) */
static int dl_rapido(GxPaq* p, const GxRegFile* r, GxPaqDl* e, uint32_t vez, unsigned clase_ancho, float k_ancho) {
    DlTramo* tr = (DlTramo*)(void*)e->tramos.p;
    const DlMin* mi = (const DlMin*)(const void*)e->mini.p;
    const DlDib* dd = (const DlDib*)(const void*)e->dib.p;
    const uint8_t* base = e->datos.p;
    const uint32_t num0 = p->n_dib, abl = p->cfg.ablar;
    const int mtxd = matidx_distinto(r);
    GxEstOrden o;
    GxCmd cf;
    uint32_t k;
    o.clase = clase_ancho, o.k = k_ancho, o.uv_vtx = NULL;
    cf.tipo = GXDEC_DIBUJO;
    p->n_dib += e->n_dib;
    p->st.vacios += e->n_vacios;
    if (!(abl & GXPAQ_ABL_ORDEN)) gxestado_dibujos_ancho(p->es, r, e->n_vacios, e->n_lleno, e->ne_tot, clase_ancho, k_ancho); /* T9.19 (A): con la clase */
    /* RKO (04/12/26 14:17) — T9.13b-1 (A): cb_dibujo una vez por DL (dentro de una DL guardada no hay órdenes de estado: el mismo estado en todos sus dibujos) */
    if (p->cfg.cb_dibujo != NULL && e->n_lleno != 0 && !(abl & GXPAQ_ABL_ORDEN)) p->cfg.cb_dibujo(p->cfg.ud, p->es, r);
    for (k = 0; k < e->n_tramos; k++) {
        DlTramo* t = &tr[k];
        GxPaqFormato f = t->f;
        unsigned def_pn, def_tx[8], n;
        int parcial = 0;
        uint32_t j;
        GxPaqLote* L;
        completar_puro(r, &f, &def_pn, def_tx);
        p->item_tramo = 1, p->n_fresco = 0, p->clave_base = p->clave_item = clave_mezcla(clave_mezcla(e->gen, k), vez); /* RKO (04/12/26 13:45) — T9.13b-1 (A): la clave del lote si abre uno */
        if ((L = lote_decidir(p, r, &o, &f, t->clase, t->ne, NULL, 0, t->orden, t->n_orden, 1, &parcial)) == NULL) return GXPAQ_SIN_MEM;
        p->st.tramos++;
        if (parcial) {
            p->st.tramos_parciales++;
            for (j = t->d0; j < t->d0 + t->nd; j++)
                if (!mi[j].vacio) {
                    int rc;
                    p->item_tramo = 1, p->n_fresco = 0, p->clave_base = p->clave_item = clave_mezcla(clave_mezcla(e->gen, 0x10000u + j), vez); /* RKO (04/12/26 13:45) — T9.13b-1 (A) */
                    { /* RKO (04/12/26 13:55) — T9.13b-1 (A): su «ya está» (vez 0..GXPAQ_VECES-1, 14:15; el registro, al primer uso) */
                        YaDib* rec = NULL;
                        if (abl == 0 && ya_dib_rec(e, j, vez, &rec) != 0) return GXPAQ_SIN_MEM;
                        rc = meter_guardado(p, r, &o, &dd[j].mo, &f, base, num0 + j, mi[j].prim, def_pn, def_tx, rec);
                    }
                    if (rc != 0) return rc;
                    /* RKO (04/12/26 11:05) — T9.13a (R): como la vía de siempre, gxestado_orden_fin tras CADA dibujo: si un dibujo de en medio abre lote,
                     * su cb_lote ve las texturas ya resueltas (la vía de siempre las resuelve tras el primero; aquí, antes, solo al final del tramo) */
                    if (!(abl & GXPAQ_ABL_ORDEN)) gxestado_orden_fin(p->es, r, &cf);
                }
        } else {
            const uint8_t* tx[8];
            GxPaqDibujo* d;
            uint32_t vofs = 0, iofs = 0;
            YaRec* rec = abl == 0 && vez < GXPAQ_VECES ? &t->ya[vez] : NULL;
            uint8_t sig[16], n_sig;
            int ant, ya_m, ya_i;
            uint16_t b0;
            for (j = 0; j < t->n_orden; j++)
                if (ranura(p, L, r, t->orden[j] < 64u ? t->orden[j] : t->orden[j] - 64u, t->orden[j] >= 64u) < 0) return GXPAQ_SIN_MEM;
            if (L->n_paleta > p->st.max_paleta_lote) p->st.max_paleta_lote = L->n_paleta;
            /* RKO (04/12/26 13:45) — T9.13b-1 (A): sitio en la zona del lote (puede mudarlo a la cola: antes de mirar el «ya está») */
            if (zona_res(p, L, t->ne * f.tam, t->ne * f.nmtx, t->n_ind * 2u) != 0 || arena_res(&p->a_dib, t->n_lleno * (uint32_t)sizeof *d) == NULL)
                return GXPAQ_SIN_MEM;
            b0 = (uint16_t)L->n_vtx;
            n_sig = (uint8_t)(t->n_orden <= 16u ? t->n_orden : 0xFFu);
            for (j = 0; j < t->n_orden && j < 16u; j++) sig[j] = t->orden[j] < 64u ? p->ranura_pt[t->orden[j]] : p->ranura_n[t->orden[j] - 64u];
            /* «la salida ya está ahí»: el tramo se escribió (o se encontró) aquí mismo en el frame anterior */
            ant = rec != NULL && rec->frame != 0 && rec->frame + 1u == p->frame && rec->o[0] == p->w[0];
            ya_m = ant && rec->o[1] == p->w[1] && rec->n_sig == n_sig && n_sig <= 16u && memcmp(rec->sig, sig, n_sig) == 0;
            ya_i = ant && rec->o[2] == p->w[2] && rec->b0 == b0;
            for (n = 0; n < 8u; n++) tx[n] = t->o_tx[n] != SIN_OFF ? base + t->o_tx[n] : NULL;
            if (ant) p->st.ya_vtx += t->ne * f.tam;
            else if (!(abl & GXPAQ_ABL_COPIA)) memcpy(p->a_vtx.p + p->w[0], base + t->o_attr, (size_t)t->ne * f.tam);
            if (ya_m) p->st.ya_mtx += t->ne * f.nmtx;
            else if (!(abl & GXPAQ_ABL_RANURAS))
                poner_ranuras(p, &f, t->ne, t->hay_pn ? base + t->o_pn : NULL, 1, t->mpn, tx, 1, def_pn, def_tx, p->a_mtx.p + p->w[1]);
            if (ya_i) p->st.ya_idx += t->n_ind * 2u;
            else if (!(abl & GXPAQ_ABL_INDICES))
                rebasar((uint16_t*)(void*)(p->a_idx.p + p->w[2]), (const uint16_t*)(const void*)(base + t->o_ind), t->n_ind, L->n_vtx);
            if (rec != NULL) { /* los bytes ya están escritos: el registro, para el frame siguiente */
                rec->frame = p->frame, rec->o[0] = p->w[0], rec->o[1] = p->w[1], rec->o[2] = p->w[2], rec->b0 = b0, rec->n_sig = n_sig;
                memcpy(rec->sig, sig, n_sig <= 16u ? n_sig : 16u);
            }
            d = (GxPaqDibujo*)(void*)(p->a_dib.p + p->a_dib.n);
            for (j = t->d0; j < t->d0 + t->nd; j++) {
                if (mi[j].vacio) continue;
                d->num = num0 + j, d->vtx_ini = L->n_vtx + vofs, d->vtx_n = mi[j].ne, d->idx_ini = L->n_idx + iofs, d->idx_n = mi[j].n_ind;
                d->prim = mi[j].prim, d->de_cache = 1;
                d++, vofs += mi[j].ne, iofs += mi[j].n_ind;
            }
            p->w[0] += t->ne * f.tam, p->w[1] += t->ne * f.nmtx, p->w[2] += t->n_ind * 2u, p->a_dib.n += t->n_lleno * (uint32_t)sizeof *d;
            L->n_vtx += t->ne, L->n_idx += t->n_ind, L->n_dib += t->n_lleno;
            p->st.vertices += t->ne, p->st.indices += t->n_ind, p->st.primitivos += t->prim_n;
            p->st.dib_cache += t->n_lleno, p->st.vtx_cache += t->ne, p->st.bytes_copia += t->ne * f.tam;
        }
        if (mtxd) p->st.matidx_cp_xf += t->n_lleno;
        if (!(abl & GXPAQ_ABL_ORDEN)) gxestado_orden_fin(p->es, r, &cf);
    }
    return 0;
}

/* ---- el visitante ---- */
/* la malla de un dibujo de la DL que se graba: atributos (ya convertidos en attr), índices locales y los índices de matriz del vértice */
static int guardar(GxPaqDl* e, DlDib* dd, const GxPaqFormato* f, uint32_t ne, uint32_t n_ind, unsigned prim, const uint8_t* attr,
                   const uint8_t* src, uint32_t vsz, const GxVtxAttr* at) {
    MallaOff* mo = &dd->mo;
    GxPaqArena* a = &e->datos;
    const uint32_t tam = ne * f->tam, ti = (n_ind * 2u + 3u) & ~3u;
    uint32_t i, k, nmi = 0, v;
    for (i = 0; i <= 8u; i++) nmi += at[i].tipo ? 1u : 0u;
    if (arena_res(a, tam + ti + nmi * ne + 3u) == NULL) return -1;
    a->n = (a->n + 3u) & ~3u;
    mo->f = *f, mo->ne = ne, mo->n_ind = n_ind, mo->clase = (uint8_t)clase_prim(prim);
    mo->o_attr = a->n;
    memcpy(a->p + a->n, attr, tam);
    mo->o_ind = a->n + tam;
    indices(prim, ne, 0, (uint16_t*)(void*)(a->p + mo->o_ind));
    k = mo->o_ind + ti;
    mo->o_pn = SIN_OFF;
    for (i = 0; i < 8u; i++) mo->o_tx[i] = SIN_OFF;
    memset(mo->m_pn, 0, sizeof mo->m_pn);
    memset(mo->m_tx, 0, sizeof mo->m_tx);
    for (i = 0; i <= 8u; i++) {
        uint8_t* d;
        if (!at[i].tipo) continue;
        if (i == 0) mo->o_pn = k;
        else mo->o_tx[i - 1u] = k;
        d = a->p + k;
        for (v = 0; v < ne; v++) d[v] = (uint8_t)(src[v * vsz + at[i].desp] & 0x3Fu);
        filas_de(d, 1, ne, i == 0 ? mo->m_pn : mo->m_tx[i - 1u]);
        k += ne;
    }
    a->n = k;
    return 0;
}

/* un dibujo que se decodifica (de la FIFO, de una DL sin acierto o con las uv del 16:9): se convierte directamente al final del lote; si
 * dd no es NULL, además se guarda su malla en la entrada e de la caché */
static int fresco(GxPaq* p, const GxRegFile* r, const GxCmd* c, const GxEstOrden* o, uint32_t num, GxPaqDl* e, DlDib* dd) {
    const GxVtxAttr* at = o->at;
    const uint8_t* src = o->uv_vtx != NULL ? o->uv_vtx : c->vtx;
    const uint32_t ne = o->ne, vsz = c->vsz, n_ind = n_indices(c->prim, ne);
    const unsigned clase = clase_prim(c->prim);
    GxPaqFormato f;
    Lector Lc[GXDEC_NATTR];
    unsigned def_pn, def_tx[8], n, nl;
    uint32_t pt[2] = {0, 0}, nm = 0, mpn[2] = {0, 0}, mtx[8][2];
    const uint8_t* tx[8];
    GxPaqLote* L;
    GxPaqDibujo* d;
    uint8_t* out;

    memset(mtx, 0, sizeof mtx);
    formato_de(at, &f);
    completar(p, r, &f, &def_pn, def_tx);
    /* las filas de matrices que usa (PNMTXIDX / TEXnMTXIDX del vértice o las de CP) */
    for (n = 0; n < 8u; n++) {
        tx[n] = at[1u + n].tipo ? src + at[1u + n].desp : NULL;
        if (tx[n] != NULL && n < f.ntexgen) filas_de(tx[n], vsz, ne, mtx[n]);
    }
    if (at[0].tipo) filas_de(src + at[0].desp, vsz, ne, mpn);
    filas(&f, at[0].tipo ? mpn : NULL, (const uint32_t(*)[2])mtx, tx, def_pn, def_tx, pt, &nm);
    p->item_tramo = 0; /* RKO (04/12/26 13:45) — T9.13b-1 (A): si abre lote, su clave es la de un fresco (zona_colocar) */
    if ((L = lote_para(p, r, o, &f, clase, ne, pt, nm, 0)) == NULL || (d = reservar(p, L, ne, n_ind)) == NULL) return GXPAQ_SIN_MEM;
    if (o->uv_vtx != NULL) p->st.uv_ancho++;
    out = p->a_vtx.p + p->w[0]; /* RKO (04/12/26 13:45) — T9.13b-1 (A): p->w */
    nl = lectores(p, r, at, &f, Lc);
    convertir(Lc, nl, src, vsz, ne, out, f.tam);
    poner_ranuras(p, &f, ne, at[0].tipo ? src + at[0].desp : NULL, vsz, mpn, tx, vsz, def_pn, def_tx, p->a_mtx.p + p->w[1]);
    indices(c->prim, ne, L->n_vtx, (uint16_t*)(void*)(p->a_idx.p + p->w[2]));
    if (dd != NULL && guardar(e, dd, &f, ne, n_ind, c->prim, out, src, vsz, at) != 0) return GXPAQ_SIN_MEM;
    anotar(p, L, d, num, ne, n_ind, c->prim, 0);
    return 0;
}

static int dibujo(GxPaq* p, const GxRegFile* r, const GxCmd* c) {
    GxEstOrden o;
    GxPaqDl* e = p->grabando >= 0 && c->prof == 1 ? &p->dl[p->grabando] : NULL;
    const uint32_t num = p->n_dib++;
    DlDib* dd = NULL;
    int rc;
    if (e != NULL && e->guardable) {
        if ((dd = (DlDib*)arena_res(&e->dib, sizeof *dd)) == NULL) return GXPAQ_SIN_MEM;
        memset(dd, 0, sizeof *dd);
        dd->pos = c->pos, dd->len = c->len, dd->vsz = c->vsz, dd->nvtx = c->nvtx, dd->op = c->op;
        memcpy(dd->idx_min, c->idx_min, sizeof dd->idx_min);
        memcpy(dd->idx_max, c->idx_max, sizeof dd->idx_max);
        e->dib.n += (uint32_t)sizeof *dd;
        e->n_dib++;
    }
    if (!gxestado_orden(p->es, r, c, &o)) {
        p->st.vacios++;
        if (dd != NULL) dd->vacio = 1;
        return 0;
    }
    if (dd != NULL && o.uv_vtx != NULL) e->guardable = 0, dd = NULL; /* las uv del 16:9 dependen del estado: esta DL no se guarda */
    if (p->cfg.cb_dibujo != NULL) p->cfg.cb_dibujo(p->cfg.ud, p->es, r); /* RKO (04/12/26 14:17) — T9.13b-1 (A) */
    {
        const uint64_t t0 = ahora(p); /* RKO (04/12/26 09:36) — T9.13a (A): us_fre */
        rc = fresco(p, r, c, &o, num, e, dd);
        if (p->cfg.reloj != NULL) p->st.us_fre += (uint32_t)(ahora(p) - t0);
        if (rc != 0) return rc;
    }
    gxestado_orden_fin(p->es, r, c);
    return 0;
}

/* RKO (04/12/26 10:13) — T9.13a (A): ¿vale el plan con este registro? (la clave de struct GxPaqDl) */
static int plan_vale(const GxPaqDl* e, const GxRegFile* r) {
    GxPaqFormato f;
    unsigned def_pn, def_tx[8], n;
    memset(&f, 0, sizeof f);
    completar_puro(r, &f, &def_pn, def_tx);
    if (f.ntexgen != e->k_ntg || (e->k_usa_pn && def_pn != e->k_def_pn)) return 0;
    for (n = 0; n < 8u; n++)
        if (((e->k_usa_tx >> n) & 1u) && def_tx[n] != e->k_def_tx[n]) return 0;
    return 1;
}

/* acierto: los dibujos de la entrada, con gxestado viendo cada uno como si se hubiera decodificado */
static int dl_repetir(GxPaq* p, const GxRegFile* r, GxPaqDl* e, const uint8_t* dl) {
    const DlDib* dd = (const DlDib*)(const void*)e->dib.p;
    const uint8_t* base = e->datos.p;
    const uint32_t abl = p->cfg.ablar; /* RKO (04/12/26 09:36) — T9.13a (A) */
    uint32_t j, vez;
    GxCmd c;
    unsigned cl_ancho = GXESTADO_CLASE_TAL; /* RKO (11/12/26 12:33) — T9.19 (A) */
    float k_ancho = 1.0f;
    /* RKO (04/12/26 13:46) — T9.13b-1 (A): la vez de esta entrada en el frame (YaRec y claves de los lotes) */
    if (e->vez_frame != p->frame) e->vez_frame = p->frame, e->vez = 0;
    vez = e->vez++;
    /* RKO (04/12/26 10:09) — T9.13a (A): como un bloque si hay plan, sin 16:9 (la clase y las uv de cada dibujo dependen de él) y con la clave del plan */
    /* RKO (11/12/26 12:33) — T9.19 (A): y CON el 16:9 si la clase de la DL sale sin mirar los vértices (gxestado_ancho_bloque; cfg.ancho_lento = antes) */
    if (e->plan && (!p->es->ancho || (!p->cfg.ancho_lento && gxestado_ancho_bloque(p->es, r, &cl_ancho, &k_ancho))) && !(abl & GXPAQ_ABL_CLAVE) &&
        plan_vale(e, r)) {
        const int rc = dl_rapido(p, r, e, vez, cl_ancho, k_ancho);
        p->st.dl_bloque++;
        if (rc != 0) return rc;
        p->es->dec.n_ordenes += e->n_ordenes;
        p->es->dec.n_dibujos += e->n_dib;
        p->es->dec.n_vertices += e->n_vtx;
        if (p->cfg.hash_dec) p->es->dec.hash = fnv(p->es->dec.hash, dl, e->tam);
        return 0;
    }
    p->st.dl_lentas++;
    memset(&c, 0, sizeof c);
    c.tipo = GXDEC_DIBUJO;
    c.prof = 1;
    for (j = 0; j < e->n_dib; j++) {
        const MallaOff* mo = &dd[j].mo;
        const uint32_t num = p->n_dib++;
        GxEstOrden o;
        c.op = dd[j].op, c.pos = dd[j].pos, c.bytes = dl + dd[j].pos, c.len = dd[j].len, c.prim = (uint8_t)(dd[j].op & 0xF8u),
        c.vat = (uint8_t)(dd[j].op & 7u), c.nvtx = dd[j].nvtx, c.vsz = dd[j].vsz, c.vtx = c.bytes + 3;
        memcpy(c.idx_min, dd[j].idx_min, sizeof c.idx_min);
        memcpy(c.idx_max, dd[j].idx_max, sizeof c.idx_max);
        if (abl & GXPAQ_ABL_ORDEN) { /* RKO (04/12/26 09:36) — T9.13a (A): solo medida (gxestado no ve el dibujo) */
            if (mo->ne == 0) continue;
            o.uv_vtx = NULL, o.clase = GXESTADO_CLASE_TAL, o.k = 1.0f;
        } else if (!gxestado_orden(p->es, r, &c, &o)) {
            p->st.vacios++;
            continue;
        } else if (p->cfg.cb_dibujo != NULL) p->cfg.cb_dibujo(p->cfg.ud, p->es, r); /* RKO (04/12/26 14:17) — T9.13b-1 (A) */
        if (o.uv_vtx != NULL) { /* las uv del 16:9 (otro estado que al grabar): se convierte en el momento */
            int rc = fresco(p, r, &c, &o, num, NULL, NULL);
            if (rc != 0) return rc;
        } else {
            GxPaqFormato f = mo->f;
            unsigned def_pn, def_tx[8];
            int rc;
            completar(p, r, &f, &def_pn, def_tx);
            p->item_tramo = 1, p->n_fresco = 0, p->clave_base = p->clave_item = clave_mezcla(clave_mezcla(e->gen, 0x20000u + j), vez); /* RKO (04/12/26 13:46) — T9.13b-1 (A) */
            { /* RKO (04/12/26 14:15) — T9.13b-1 (A): también aquí el «ya está» por dibujo (el mismo registro que los tramos parciales) */
                YaDib* rec = NULL;
                if (!(abl & GXPAQ_ABL_ORDEN) && abl == 0 && ya_dib_rec(e, j, vez, &rec) != 0) return GXPAQ_SIN_MEM;
                if ((rc = meter_guardado(p, r, &o, mo, &f, base, num, c.prim, def_pn, def_tx, rec)) != 0) return rc; /* RKO (04/12/26 10:09) — T9.13a (A) */
            }
        }
        if (!(abl & GXPAQ_ABL_ORDEN)) gxestado_orden_fin(p->es, r, &c);
    }
    p->es->dec.n_ordenes += e->n_ordenes;
    p->es->dec.n_dibujos += e->n_dib;
    p->es->dec.n_vertices += e->n_vtx;
    if (p->cfg.hash_dec) p->es->dec.hash = fnv(p->es->dec.hash, dl, e->tam);
    return 0;
}

static int llamada_dl(GxPaq* p, const GxRegFile* r, const GxCmd* c) {
    const uint8_t* dl;
    int32_t i;
    GxPaqDl* e;
    uint32_t sd, n_var;
    p->st.dl++;
    if (!p->cfg.cache_dl) return 0;
    if (c->bytes < p->fifo || c->bytes >= p->fifo + p->fifo_len) { /* dentro de una pseudo-orden del port: sin caché */
        p->st.dl_expansion++;
        return 0;
    }
    dl = gxdec_host(&p->es->dec.mem, c->dl_dir, c->dl_tam); /* gxdec ya lo comprobó */
    i = dl_buscar(p, c->dl_dir, c->dl_tam, r, &n_var); /* T9.19 (A): la variante del CP de r */
    if (i >= 0) {
        uint64_t t0 = ahora(p); /* RKO (04/12/26 09:36) — T9.13a (A): us_val y us_rep */
        int ok;
        e = &p->dl[i];
        e->ult_frame = p->frame;
        ok = e->guardable && dl_valida(p, e, r);
        if (p->cfg.reloj != NULL) {
            const uint64_t t1 = ahora(p);
            p->st.us_val += (uint32_t)(t1 - t0);
            t0 = t1;
        }
        if (ok) {
            int rc;
            p->st.dl_aciertos++, p->acum_aciertos++;
            rc = dl_repetir(p, r, e, dl);
            if (p->cfg.reloj != NULL) p->st.us_rep += (uint32_t)(ahora(p) - t0);
            if (rc != 0) return rc;
            p->reanudar = p->base + c->pos + 9u;
            return GXPAQ_SALTO;
        }
        if (!e->guardable) {
            if (sello_rango(p, c->dl_dir & 0x3FFFFFFFu, c->dl_tam) <= e->sello) { /* ya se sabe que no se puede guardar (y no ha cambiado) */
                p->st.dl_no_guardables++;
                return 0;
            }
        } else if (n_var > 0u && n_var < GXPAQ_VARIANTES) { /* RKO (11/12/26 12:00) — T9.19 (A): otro CP y aún caben variantes: una nueva */
            if ((i = dl_nueva(p, c->dl_dir, c->dl_tam)) < 0) return GXPAQ_SIN_MEM;
        } else {
            p->st.dl_invalidadas++, p->acum_invalidadas++;
        }
    } else if ((i = dl_nueva(p, c->dl_dir, c->dl_tam)) < 0) {
        return GXPAQ_SIN_MEM;
    }
    p->st.dl_fallos++, p->acum_fallos++;
    e = &p->dl[i];
    { /* RKO (04/12/26 11:19) — T9.13a (A): se regraba: los rangos de array viejos sueltan sus bloques (la DL es la misma: su cuenta se queda) */
        uint32_t j;
        for (j = 0; j < e->ref_rangos; j++) refs_rango(p, e->rango[j].ini, e->rango[j].n, 0);
        e->ref_rangos = 0;
    }
    /* RKO (04/12/26 10:05) — T9.13a (A): los bloques de la DL, mirados (y copiados) ya en este frame; sin memoria, no se guarda (y se vuelve a intentar) */
    sd = sello_rango(p, c->dl_dir & 0x3FFFFFFFu, c->dl_tam);
    if (sd != UINT32_MAX && !e->ref_dl) refs_rango(p, c->dl_dir & 0x3FFFFFFFu, c->dl_tam, 1), e->ref_dl = 1; /* RKO (04/12/26 11:19) — T9.13a (A) */
    e->sello = sd == UINT32_MAX ? 0u : p->sello;
    e->gen = ++p->gen;
    e->plan = 0, e->tramos.n = 0, e->mini.n = 0, e->n_tramos = 0; /* RKO (04/12/26 10:08) — T9.13a (A) */
    e->guardable = (uint8_t)(sd != UINT32_MAX), e->n_dib = 0, e->n_ordenes = 0, e->n_vtx = 0, e->dib.n = 0, e->datos.n = 0, e->ult_frame = p->frame;
    p->grabando = i;
    return 0;
}

static int visitante(void* ud, const GxRegFile* r, const GxCmd* c) {
    GxPaq* p = (GxPaq*)ud;
    GxEstOrden o;
    if (p->grabando >= 0 && c->prof == 1) {
        GxPaqDl* e = &p->dl[p->grabando];
        e->n_ordenes++;
        if (c->tipo == GXDEC_DIBUJO) e->n_vtx += c->nvtx;
        else if (c->tipo != GXDEC_NOP && c->tipo != GXDEC_METRICS && c->tipo != GXDEC_INVAL_VTX) e->guardable = 0; /* estado dentro */
    }
    switch (c->tipo) {
    case GXDEC_DIBUJO: return dibujo(p, r, c);
    case GXDEC_BP:
        tocar(p, COD_BP(c->reg));
        gxtev_banco_bp(&p->banco, c->reg, c->valor); /* RKO (28/11/26 21:55) — T9.10a (R): solo 0xE0-0xE7; c->valor ya lleva la máscara (gxdec.h) */
        if (c->reg >= 0x60 && c->reg <= 0x63) memset(p->tlut_frame, 0, sizeof p->tlut_frame); /* precarga de TMEM */
        /* sucesos: copia del EFB, precarga de TMEM (0x60-0x63), carga de TLUT que cambia la TMEM (0x65; 0x64 es solo su dirección: se
         * compara como estado) e invalidar la caché de texturas (0x66) */
        if (c->reg == 0x52 || (c->reg >= 0x60 && c->reg <= 0x63) || c->reg == 0x66 || (c->reg == 0x65 && tlut_cambia(p, r, c->valor))) {
            p->suceso = 1;
            if (c->reg == 0x52 && p->cfg.cb_suceso != NULL) p->cfg.cb_suceso(p->cfg.ud, p->es, r, c, p->n_lotes); /* RKO (02/12/26 22:15) — T9.10c (A) */
#ifdef GXPAQ_DIAG
            diag_ult_suceso = c->reg;
#endif
        }
        break;
    case GXDEC_CP: tocar(p, COD_CP(c->reg)); break;
    case GXDEC_XF:
    case GXDEC_XF_INDX: tocar_xf(p, r, c->xf_dir, c->xf_n); break;
    case GXDEC_CALL_DL: return llamada_dl(p, r, c); /* gxestado no hace nada con un CALL_DL */
    case GXDEC_FIN_DL:
        if (p->grabando >= 0) {
            dl_cerrar(p, &p->dl[p->grabando], r);
            dl_plan(p, &p->dl[p->grabando], r); /* RKO (04/12/26 10:09) — T9.13a (A) */
            p->grabando = -1;
        }
        return 0;
    default: break;
    }
    if (gxestado_orden(p->es, r, c, &o)) gxestado_orden_fin(p->es, r, c);
    return 0;
}

/* RKO (04/12/26 14:42) — T9.13b-1 (A): EL RECORRIDO PROPIO de la FIFO del frame (nivel 0), en vez de gxdec_run + visitante orden a orden. Las órdenes de
 * siempre se hacen aquí mismo, sin GxCmd ni llamada indirecta y con EXACTAMENTE lo que harían gxdec (registro, hash de la FIFO si el gxdec de
 * cfg lo lleva, n_ordenes) y el visitante (tocar, banco TEV, sucesos, gxestado_bp_textura): NOP/METRICS/INVAL_VTX, CP, XF, BP (salvo 0x52 y
 * 0x65) y los CALL_DL con ACIERTO en la caché (dl_valida antes: si falla, la orden va por la vía de siempre, que vuelve a validar —un bloque
 * se compara como mucho una vez por frame: el segundo intento solo mira sellos— y saca lo mismo). Lo demás (dibujos frescos, CALL_DL sin
 * acierto —que graba la DL—, LOAD_INDX, BP 0x52/0x65, la pseudo-orden del port, opcodes malos y órdenes cortadas) va por gxdec_run sobre
 * el trozo JUSTO de esa orden con el visitante de siempre: los mismos errores (código; la posición, sumada al trozo). El hash: el gxdec_run de
 * gxdec.c lo lleva (salvo compilado con GXDEC_SIN_HASH); cfg.dec_run es el gxdec SIN hash del banco (gxpaq.h): con él, no se calcula.
 * p->dec_viejo = 1 (solo pruebas): el recorrido de antes (gxdec_run de toda la FIFO con el visitante), para compararlos. */
static uint32_t be32p(const uint8_t* b) { return ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) | ((uint32_t)b[2] << 8) | (uint32_t)b[3]; }
static int con_hash(const GxPaq* p) {
#ifdef GXDEC_SIN_HASH
    (void)p;
    return 0;
#else
    return p->cfg.dec_run == NULL && !gxdec_sin_hash; /* RKO (11/12/26 13:30) — T9.19 (A): + gxdec_sin_hash (gxdec.h) */
#endif
}
/* el tamaño de una orden que va por gxdec (como mucho resto: si no cabe, gxdec da el mismo error con el trozo que con el resto) */
static uint32_t orden_tam(const GxRegFile* r, const uint8_t* b, uint32_t resto) {
    uint32_t n = 1;
    const uint8_t op = b[0];
    if (op == 0x20 || op == 0x28 || op == 0x30 || op == 0x38 || op == 0x61) n = 5;
    else if (op == 0x08) n = 6;
    else if (op == 0x40) n = 9;
    else if (op == 0x10) n = resto >= 5u ? 5u + 4u * (((be32p(b + 1) >> 16) & 0xFu) + 1u) : 5u;
    else if (op == GXDEC_OP_PORT) n = resto >= 4u ? 4u + (((uint32_t)b[2] << 8) | b[3]) : 4u;
    else if ((op & 0xC0) == 0x80) {
        GxVtxAttr at[GXDEC_NATTR];
        if (resto < 3u) return resto;
        {
            const uint64_t t = 3u + (uint64_t)(((uint32_t)b[1] << 8) | b[2]) * gxdec_vtx(r, op & 7u, at);
            return t < resto ? (uint32_t)t : resto;
        }
    }
    return n < resto ? n : resto;
}
/* RKO (04/12/26 14:47) — T9.13b-1 (A): una orden por gxdec sin saber antes su tamaño (dibujos: sin calcular su VAT dos veces): el visitante de siempre y, tras
 * la primera orden de nivel 0 (un CALL_DL, tras su FIN_DL), GXPAQ_UNO con su fin en p->reanudar (relativo al trozo) */
#define GXPAQ_UNO 0x50415133
static int visitante_uno(void* ud, const GxRegFile* r, const GxCmd* c) {
    GxPaq* p = (GxPaq*)ud;
    const int rc = visitante(ud, r, c);
    if (rc != 0 || c->prof != 0 || c->tipo == GXDEC_CALL_DL) return rc;
    p->reanudar = c->pos + (c->tipo == GXDEC_FIN_DL ? 9u : c->len);
    return GXPAQ_UNO;
}
static int recorrer_propio(GxPaq* p, const uint8_t* fifo, uint32_t len) {
    GxDec* d = &p->es->dec;
    GxRegFile* r = &d->r;
    const int hsh = con_hash(p);
    int (*run)(GxDec*, const uint8_t*, uint32_t, GxVisitante, void*) = p->cfg.dec_run != NULL ? p->cfg.dec_run : gxdec_run;
    uint32_t pos = 0;
    d->err_pos = 0, d->err_prof = 0; /* como gxdec_run */
    while (pos < len) {
        const uint8_t* b = fifo + pos;
        const uint32_t resto = len - pos;
        const uint8_t op = b[0];
        uint32_t n;
        int rc;
        uint64_t td; /* RKO (11/12/26 13:52) — T9.19 (A): us_dec */
        switch (op) {
        case 0x00:
        case 0x44:
        case 0x48:
            n = 1;
            goto hecha;
        case 0x08:
            if (resto < 6u) break;
            r->cp[b[1]] = be32p(b + 2);
            tocar(p, COD_CP(b[1]));
            n = 6;
            goto hecha;
        case 0x10: {
            uint32_t h, k, i;
            if (resto < 5u) break;
            h = be32p(b + 1), k = ((h >> 16) & 0xFu) + 1u;
            if ((resto - 5u) / 4u < k) break;
            /* xf_escribir de gxdec.c */
            if ((h & 0xFFFFu) + k <= GXDEC_XF_MEM) {
                for (i = 0; i < k; i++) r->xf_mem[(h & 0xFFFFu) + i] = be32p(b + 5 + 4 * i);
            } else {
                for (i = 0; i < k; i++) {
                    const uint32_t a = (h & 0xFFFFu) + i, w = be32p(b + 5 + 4 * i);
                    if (a < GXDEC_XF_MEM) r->xf_mem[a] = w;
                    else if (a >= 0x1000u && a < 0x1000u + GXDEC_XF_REG) r->xf_reg[a - 0x1000u] = w;
                }
            }
            tocar_xf(p, r, h & 0xFFFFu, k);
            n = 5u + 4u * k;
            goto hecha;
        }
        case 0x61: {
            uint32_t w, reg, esc, m, nuevo;
            if (resto < 5u) break;
            w = be32p(b + 1), reg = w >> 24;
            if (reg == 0x52 || reg == 0x65) break; /* la copia y la TLUT: por gxdec (llevan algo en GxEstOrden) */
            esc = w & 0xFFFFFFu, m = r->bp_mascara & 0xFFFFFFu;
            nuevo = ((r->bp[reg] & ~m) | (esc & m)) & 0xFFFFFFu;
            r->bp[reg] = nuevo;
            r->bp_mascara = reg == 0xFE ? nuevo : 0xFFFFFFu;
            /* el visitante (BP) */
            tocar(p, COD_BP(reg));
            gxtev_banco_bp(&p->banco, reg, nuevo);
            if (reg >= 0x60 && reg <= 0x63) memset(p->tlut_frame, 0, sizeof p->tlut_frame), p->suceso = 1;
            else if (reg == 0x66) p->suceso = 1;
            gxestado_bp_textura(p->es, reg);
            n = 5;
            goto hecha;
        }
        case 0x40: {
            uint32_t dir, tam;
            const uint8_t* dl;
            int32_t i;
            GxPaqDl* e;
            uint64_t t0;
            if (resto < 9u || !p->cfg.cache_dl) break;
            dir = be32p(b + 1) & ~31u, tam = be32p(b + 5) & ~31u;
            if ((dl = gxdec_host(&d->mem, dir, tam)) == NULL || (i = dl_buscar(p, dir, tam, r, NULL)) < 0 || !p->dl[i].guardable) break; /* T9.19 (A): la variante */
            e = &p->dl[i];
            t0 = ahora(p);
            if (!dl_valida(p, e, r)) break; /* la vía de siempre la vuelve a mirar (y graba) */
            /* acierto: lo de gxdec (hash, n_ordenes) y lo de llamada_dl */
            if (hsh) d->hash = fnv(d->hash, b, 9);
            d->n_ordenes++;
            p->st.dl++;
            e->ult_frame = p->frame;
            if (p->cfg.reloj != NULL) {
                const uint64_t t1 = ahora(p);
                p->st.us_val += (uint32_t)(t1 - t0);
                t0 = t1;
            }
            p->st.dl_aciertos++, p->acum_aciertos++;
            rc = dl_repetir(p, r, e, dl);
            if (p->cfg.reloj != NULL) p->st.us_rep += (uint32_t)(ahora(p) - t0);
            if (rc != 0) return rc;
            pos += 9;
            continue;
        }
        default:
            break;
        }
        /* por gxdec, la orden sola: la pseudo-orden del port (lo expandido también es de nivel 0) y los opcodes malos, en su trozo justo; lo
         * demás, con el resto de la FIFO y cortando tras la orden (visitante_uno) */
        p->base = pos;
        td = ahora(p);
        if (op == GXDEC_OP_PORT || ((op & 0xC0) != 0x80 && op != 0x40 && op != 0x61 && op != 0x08 && op != 0x10 && op != 0x20 && op != 0x28 &&
                                    op != 0x30 && op != 0x38)) {
            n = orden_tam(r, b, resto);
            rc = run(d, b, n, visitante, p);
        } else {
            p->reanudar = 0;
            rc = run(d, b, resto, visitante_uno, p);
            if (rc == GXPAQ_UNO) rc = 0, n = p->reanudar;
            else if (rc == GXPAQ_SALTO) rc = 0, n = 9u; /* un acierto que la vía rápida no vio (no pasa: dl_valida ya dijo que no) */
            else n = resto; /* rc = 0 sin cortar: no pasa (la orden de nivel 0 siempre llega al visitante salvo error) */
        }
        if (p->cfg.reloj != NULL) p->st.us_dec += (uint32_t)(ahora(p) - td); /* T9.19 (A) */
        if (rc == GXPAQ_SALTO) rc = 0;
        if (rc != 0) {
            if (rc < 0 && d->err_prof == 0) d->err_pos += pos;
            return rc;
        }
        pos += n;
        continue;
    hecha:
        if (hsh) d->hash = fnv(d->hash, b, n);
        d->n_ordenes++;
        pos += n;
    }
    return 0;
}

/* ---- API ---- */
void gxpaq_iniciar(GxPaq* p, const GxPaqConfig* cfg) {
    unsigned c;
    memset(p, 0, sizeof *p);
    if (cfg != NULL) {
        p->cfg = *cfg;
    } else {
        p->cfg.max_paleta = GXPAQ_PALETA_DEF;
        p->cfg.cache_kb = GXPAQ_CACHE_KB_DEF;
        p->cfg.cache_dl = 1;
    }
    if (p->cfg.max_paleta < 8u) p->cfg.max_paleta = 8u;
    if (p->cfg.max_paleta > 255u) p->cfg.max_paleta = 255u;
    for (c = 0; c < GXPAQ_NREG; c++)
        if (blanca_calc(c)) p->blanca[c >> 3] |= (uint8_t)(1u << (c & 7u));
    p->grabando = -1;
}

void gxpaq_cache_vaciar(GxPaq* p) {
    uint32_t i;
    /* RKO (04/12/26 11:19) — T9.13a (A): sin entradas, ninguna copia tiene dueño: fuera todas (y los bloques olvidados) */
    if (p->n_blq > 0) {
        memset(p->blq_frame, 0, (size_t)p->n_blq * sizeof *p->blq_frame), memset(p->blq_copia, 0, (size_t)p->n_blq * sizeof *p->blq_copia);
        memset(p->blq_ref, 0, (size_t)p->n_blq * sizeof *p->blq_ref);
    }
    arena_libre(&p->a_copias);
    p->n_libres = 0, p->vivas = 0;
    for (i = 0; i < p->n_dl; i++)
        arena_libre(&p->dl[i].dib), arena_libre(&p->dl[i].datos), arena_libre(&p->dl[i].tramos), arena_libre(&p->dl[i].mini); /* RKO (04/12/26 10:08) — T9.13a (A): + el plan */
    for (i = 0; i < p->n_dl; i++) arena_libre(&p->dl[i].ya_dib); /* RKO (04/12/26 13:57) — T9.13b-1 (A) */
    free(p->dl), free(p->tabla);
    p->dl = NULL, p->tabla = NULL;
    p->n_dl = p->cap_dl = p->n_tabla = 0;
    p->grabando = -1;
    p->dl_bytes = 0;
}

void gxpaq_cerrar(GxPaq* p) {
    gxpaq_cache_vaciar(p);
    free(p->blq_frame), free(p->blq_sello), free(p->blq_copia), arena_libre(&p->a_copias); /* RKO (04/12/26 10:05) — T9.13a (A) */
    free(p->blq_ref), free(p->libres); /* RKO (04/12/26 11:19) — T9.13a (A) */
    arena_libre(&p->a_vistos[0]), arena_libre(&p->a_vistos[1]); /* RKO (04/12/26 15:21) — T9.13b-1 (A) */
    arena_libre(&p->a_bar); /* RKO (11/12/26 12:45) — T9.19 (A) */
    p->blq_frame = p->blq_sello = p->blq_copia = p->blq_ref = p->libres = NULL, p->n_blq = 0, p->n_libres = p->cap_libres = 0;
    arena_libre(&p->a_vtx), arena_libre(&p->a_mtx), arena_libre(&p->a_idx), arena_libre(&p->a_pal), arena_libre(&p->a_dib);
    arena_libre(&p->a_est), arena_libre(&p->a_scr), arena_libre(&p->a_log[0]), arena_libre(&p->a_log[1]); /* RKO (04/12/26 10:14) — T9.13a (A): + a_log */
    free(p->lay_tabla), p->lay_tabla = NULL, p->n_lay_tabla = 0; /* RKO (04/12/26 13:47) — T9.13b-1 (A) */
    memset(p->w, 0, sizeof p->w), memset(p->lim, 0, sizeof p->lim), memset(p->t0, 0, sizeof p->t0), memset(p->tl, 0, sizeof p->tl);
    free(p->lotes);
    p->lotes = NULL, p->n_lotes = p->cap_lotes = 0;
}

/* se pasa del tope: fuera las entradas que no se usaron en el frame anterior ni en este (y sus copias; RKO (04/12/26 11:19) — T9.13a (A): con histéresis, gxpaq.h) */
static void cache_podar(GxPaq* p) {
    uint32_t i;
    if (p->dl_bytes <= p->cfg.cache_kb) return;
    if (p->poda_frame != 0 && p->dl_bytes <= p->poda_kb + p->cfg.cache_kb / 8u && p->frame < p->poda_frame + 64u) return;
    p->acum_podas++;
    for (i = 0; i < p->n_dl; i++) {
        GxPaqDl* e = &p->dl[i];
        if (e->ocupada && e->ult_frame + 1u < p->frame) {
            refs_soltar(p, e); /* RKO (04/12/26 11:19) — T9.13a (A) */
            arena_libre(&e->dib), arena_libre(&e->datos), arena_libre(&e->tramos), arena_libre(&e->mini); /* RKO (04/12/26 10:08) — T9.13a (A): + el plan */
            arena_libre(&e->ya_dib); /* RKO (04/12/26 13:57) — T9.13b-1 (A) */
            memset(e, 0, sizeof *e);
        }
    }
    if (p->n_tabla) tabla_rehacer(p, p->n_tabla);
    copias_recoger(p); /* RKO (04/12/26 11:19) — T9.13a (A) */
    dl_cuenta(p);
    p->poda_kb = p->dl_bytes, p->poda_frame = p->frame;
}

/* RKO (04/12/26 15:21) — T9.13b-1 (A): EL BARRIDO DE LA VALIDACIÓN. Al empezar el frame, los bloques que miró el frame anterior (y siguen con copia) se miran
 * YA, en orden de dirección y por tiradas de bloques seguidos (sello_rango de cada tirada: las rachas de comparación pasan de ≈ 5 bloques a
 * decenas: lectura seguida de la RAM y de las copias, que se ordenan por bloque si están desordenadas, como mucho cada 64 frames). Es la MISMA
 * comparación (la misma función) adelantada: la RAM no cambia dentro del frame (M1), así que cada bloque da lo mismo ahora que cuando lo
 * pida un CALL_DL (que lo encuentra ya mirado en este frame: solo mira el sello). Un bloque que el frame ya no usa se compara de más (una vez);
 * si cambió, su sello nuevo invalida a quien lo use (como lo haría al usarlo). Sin memoria en sello_rango: se para (lo demás, como antes). */
static int cmp_u32(const void* a, const void* b) {
    const uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;
    return x < y ? -1 : x > y;
}
static void val_barrer(GxPaq* p) {
    GxPaqArena* ant;
    uint32_t* v;
    uint32_t n, i, j, saltos = 0, tiradas = 0;
    p->vis_c ^= 1u, p->a_vistos[p->vis_c].n = 0;
    ant = &p->a_vistos[p->vis_c ^ 1u];
    n = ant->n / 4u, v = (uint32_t*)(void*)ant->p;
    if (n == 0 || p->n_blq == 0) return;
    qsort(v, n, sizeof *v, cmp_u32);
    /* las copias, en orden de bloque si las tiradas se cortan mucho por ellas */
    for (i = 0; i + 1u < n; i++)
        if (v[i + 1u] == v[i] + 1u && p->blq_copia[v[i]] != 0 && p->blq_copia[v[i + 1u]] != p->blq_copia[v[i]] + 1u) saltos++;
    if (saltos > 16u && (p->orden_frame == 0 || p->frame >= p->orden_frame + 64u)) copias_ordenar(p);
    for (i = 0; i < n; i = j) {
        j = i + 1u;
        if (v[i] >= p->n_blq || p->blq_copia[v[i]] == 0 || p->blq_frame[v[i]] == p->frame) continue;
        while (j < n && v[j] == v[j - 1u] + 1u && p->blq_copia[v[j]] != 0 && p->blq_frame[v[j]] != p->frame) j++;
        tiradas++;
        if (sello_rango(p, v[i] * GXPAQ_BLQ, (j - i) * GXPAQ_BLQ) == UINT32_MAX) break;
    }
    (void)tiradas;
}

/* RKO (11/12/26 12:45) — T9.19 (A): EL BARRIDO EN TRES PASOS (gxpaq.h, gxpaq_barrer_*). Lo que val_barrer hace con cada bloque de la lista (los que
 * cumplen la condición de sus tiradas: dentro de n_blq, con copia y sin mirar en este frame; en el orden de v, sin repetidos: a_vistos apunta cada
 * bloque una vez por frame) solo depende de si la RAM es igual a su copia (sello_rango: la racha entera es igual ⇔ cada bloque lo es; si no, bloque
 * a bloque). Así que: preparar = lo de val_barrer hasta las tiradas (vistos, qsort, copias_ordenar) + la lista; trabajar = el «igual» de cada bloque
 * (gxtex_iguales con su tamaño k, de BAR_TROZO en BAR_TROZO bloques: cada hilo coge el siguiente trozo libre con un atómico); aplicar = por la
 * lista en orden, lo que sello_rango hace con cada bloque (copiar si cambió + sello nuevo, frame, visto, bytes_hv). Mismos sellos, mismo orden de
 * vistos, mismas copias. Si las tablas tendrían que crecer (sello_rango las crece) o no hay memoria para la lista, el barrido de siempre. */
#define BAR_TROZO 64u /* RKO (11/12/26 13:14) — T9.19 (A): 16 → 64 (las rachas dentro del trozo; ≈ 2300 bloques por frame = ≈ 36 trozos) */
void gxpaq_barrer_preparar(GxPaq* p) {
    GxPaqArena* ant;
    uint32_t *v, *L, n, i, k = 0, saltos = 0;
    const GxMemView* m;
    p->bar_lleno = 0, p->bar_n = 0, __atomic_store_n(&p->bar_sig, 0u, __ATOMIC_RELAXED);
    if (!p->cfg.cache_dl || (p->cfg.ablar & GXPAQ_ABL_VALIDAR)) return;
    m = &p->es->dec.mem;
    if ((m->size + GXPAQ_BLQ - 1u) / GXPAQ_BLQ > p->n_blq) return; /* aplicar hará el de siempre */
    ant = &p->a_vistos[p->vis_c];
    n = ant->n / 4u;
    if (n != 0 && arena_res(&p->a_bar, n * 5u) == NULL) return; /* ídem (aún no se ha tocado nada) */
    p->bar_lleno = 1;
    p->vis_c ^= 1u, p->a_vistos[p->vis_c].n = 0;
    ant = &p->a_vistos[p->vis_c ^ 1u];
    v = (uint32_t*)(void*)ant->p;
    if (n == 0 || p->n_blq == 0) return;
    qsort(v, n, sizeof *v, cmp_u32);
    for (i = 0; i + 1u < n; i++)
        if (v[i + 1u] == v[i] + 1u && p->blq_copia[v[i]] != 0 && p->blq_copia[v[i + 1u]] != p->blq_copia[v[i]] + 1u) saltos++;
    if (saltos > 16u && (p->orden_frame == 0 || p->frame >= p->orden_frame + 64u)) copias_ordenar(p);
    L = (uint32_t*)(void*)p->a_bar.p;
    /* (v puede repetir un bloque —soltado y vuelto a mirar en el mismo frame—: en val_barrer el segundo ya lo encuentra mirado; aquí, fuera) */
    for (i = 0; i < n; i++)
        if ((i == 0 || v[i] != v[i - 1u]) && v[i] < p->n_blq && p->blq_copia[v[i]] != 0 && p->blq_frame[v[i]] != p->frame) L[k++] = v[i];
    p->bar_n = k;
}
void gxpaq_barrer_trabajar(GxPaq* p) {
    const GxMemView* m = &p->es->dec.mem;
    const uint32_t* L = (const uint32_t*)(const void*)p->a_bar.p;
    uint8_t* igual = p->a_bar.p + 4u * (size_t)p->bar_n;
    const uint32_t n = p->bar_n;
    if (p->bar_lleno != 1) return;
    for (;;) {
        const uint32_t t0 = __atomic_fetch_add(&p->bar_sig, BAR_TROZO, __ATOMIC_RELAXED);
        uint32_t i;
        if (t0 >= n) break;
        const uint32_t t1 = n - t0 < BAR_TROZO ? n : t0 + BAR_TROZO;
        uint32_t j;
        for (i = t0; i < t1; i = j) {
            /* RKO (11/12/26 13:14) — T9.19 (A): una racha (bloques seguidos con copias seguidas, como las tiradas de val_barrer) se compara de una vez;
             * igual ⇔ cada bloque lo es; si no, bloque a bloque */
            const uint32_t b = L[i], o = b * GXPAQ_BLQ;
            uint32_t k;
            j = i + 1u;
            while (j < t1 && L[j] == L[j - 1u] + 1u && p->blq_copia[L[j]] == p->blq_copia[L[j - 1u]] + 1u) j++;
            k = (j - i) * GXPAQ_BLQ;
            if (k > m->size - o) k = m->size - o;
            if (j - i > 1u && gxtex_iguales(m->base + o, p->a_copias.p + (size_t)(p->blq_copia[b] - 1u) * GXPAQ_BLQ, k)) {
                memset(igual + i, 1, j - i);
                continue;
            }
            for (; i < j; i++) {
                const uint32_t bb = L[i], oo = bb * GXPAQ_BLQ, kk = m->size - oo < GXPAQ_BLQ ? m->size - oo : GXPAQ_BLQ;
                igual[i] = (uint8_t)(gxtex_iguales(m->base + oo, p->a_copias.p + (size_t)(p->blq_copia[bb] - 1u) * GXPAQ_BLQ, kk) != 0);
            }
        }
    }
}
void gxpaq_barrer_aplicar(GxPaq* p) {
    const GxMemView* m = &p->es->dec.mem;
    const uint32_t* L = (const uint32_t*)(const void*)p->a_bar.p;
    const uint8_t* igual = p->a_bar.p + 4u * (size_t)p->bar_n;
    uint32_t i;
    if (p->bar_lleno != 1) { /* el de siempre (preparar no tocó nada) */
        if (p->cfg.cache_dl && !(p->cfg.ablar & GXPAQ_ABL_VALIDAR)) val_barrer(p);
        return;
    }
    for (i = 0; i < p->bar_n; i++) {
        const uint32_t b = L[i], o = b * GXPAQ_BLQ, k = m->size - o < GXPAQ_BLQ ? m->size - o : GXPAQ_BLQ;
        if (!igual[i]) {
            memcpy(p->a_copias.p + (size_t)(p->blq_copia[b] - 1u) * GXPAQ_BLQ, m->base + o, k);
            p->blq_sello[b] = ++p->sello;
        }
        p->blq_frame[b] = p->frame, visto(p, b);
        p->st.bytes_hv += k;
    }
    p->bar_lleno = 0;
}

/* RKO (11/12/26 12:20) — T9.19 (A): gxpaq_frame EN TRES TROZOS (gxpaq.h): empezar (hasta antes del barrido), barrer (el barrido de la validación,
 * en el hilo que sea) y seguir (el resto). gxpaq_frame = los tres seguidos: el mismo código en el mismo orden */
void gxpaq_frame_empezar(GxPaq* p, GxEstado* es, const uint8_t* fifo, uint32_t len, const GxMemView* mem) {
    const GxPaqStats ant = p->st;
    p->frame++;
    if (p->cfg.cache_dl) cache_podar(p);
    memset(&p->st, 0, sizeof p->st);
    p->st.cache_entradas = ant.cache_entradas, p->st.cache_kb = ant.cache_kb, p->st.copias_kb = ant.copias_kb;
    p->n_lotes = 0;
    /* RKO (04/12/26 13:47) — T9.13b-1 (A): la colocación de los lotes de este frame se anota desde 0 (la del anterior queda en a_log[log_ant]); a_vtx,
     * a_mtx y a_idx NO se vacían (la ARENA ESTABLE: zona_empezar) */
    p->a_log[p->log_ant ^ 1u].n = 0, p->log_c = 0;
    zona_empezar(p);
    p->a_pal.n = p->a_dib.n = p->a_est.n = 0;
    p->es = es;
    p->fifo = fifo, p->fifo_len = fifo != NULL ? len : 0u;
    p->n_dib = 0, p->abierto = 0, p->suceso = 0, p->grabando = -1;
    p->tev_cambia = 0; /* RKO (02/12/26 22:15) — T9.10c (A): el primer lote del frame lo lleva a 1 siempre */
    p->n_tocados = 0;
    memset(p->marca, 0, sizeof p->marca);
    gxestado_frame_empezar(es, mem);
}
void gxpaq_frame_barrer(GxPaq* p) {
    if (p->cfg.cache_dl && !(p->cfg.ablar & GXPAQ_ABL_VALIDAR)) { /* RKO (04/12/26 15:21) — T9.13b-1 (A): el barrido (con el reloj, en us_val) */
        const uint64_t t0 = ahora(p);
        if (p->cfg.barrido_viejo) val_barrer(p);
        else gxpaq_barrer_preparar(p), gxpaq_barrer_trabajar(p), gxpaq_barrer_aplicar(p); /* RKO (11/12/26 12:45) — T9.19 (A): lo mismo en tres pasos */
        if (p->cfg.reloj != NULL) p->st.us_val += (uint32_t)(ahora(p) - t0);
    }
}
int gxpaq_frame_seguir(GxPaq* p) {
    GxEstado* const es = p->es;
    const uint8_t* const fifo = p->fifo;
    uint32_t ini = 0, i;
    int rc;
    p->sombra = es->dec.r;
    /* RKO (28/11/26 21:55) — T9.10a (R): el banco se concilia con el registro (la última escritura de cada 0xE0-0xE7 a su sitio por el bit 23; la otra
     * mitad se queda la de frames anteriores: en el primero, a 0, como gxtev_banco_iniciar) */
    {
        unsigned j;
        for (j = 0; j < 8u; j++) gxtev_banco_bp(&p->banco, 0xE0u + j, es->dec.r.bp[0xE0 + j]);
        p->banco_sombra = p->banco;
    }
    if (!p->dec_viejo) { /* RKO (04/12/26 14:42) — T9.13b-1 (A): el recorrido propio */
        rc = recorrer_propio(p, fifo, p->fifo_len);
    } else for (;;) {
        p->base = ini;
        rc = (p->cfg.dec_run != NULL ? p->cfg.dec_run : gxdec_run)(&es->dec, fifo != NULL ? fifo + ini : NULL, p->fifo_len - ini, visitante, p); /* RKO (04/12/26 09:36) — T9.13a (A) */
        if (rc == GXPAQ_SALTO) {
            ini = p->reanudar;
            continue;
        }
        break;
    }
    if (p->dec_viejo && rc < 0 && es->dec.err_prof == 0) es->dec.err_pos += ini; /* al del frame (el recorrido propio ya la suma) */
    if (p->grabando >= 0) { /* error de gxdec dentro de la DL: no se guarda */
        p->dl[p->grabando].guardable = 0;
        p->grabando = -1;
    }
    if (rc == GXPAQ_SIN_MEM) rc = GXPAQ_ERR_MEMORIA;
    gxestado_frame_acabar(es, rc);
    zona_acabar(p); /* RKO (04/12/26 13:47) — T9.13b-1 (A): la colocación, para el frame siguiente */
    /* los punteros de los lotes */
    for (i = 0; i < p->n_lotes; i++) {
        GxPaqLote* L = &p->lotes[i];
        L->est = (const GxPaqEstado*)(const void*)p->a_est.p + L->o_est;
        L->paleta = (const GxPaqMatriz*)(const void*)p->a_pal.p + L->o_pal;
        L->vtx = p->a_vtx.p + L->o_vtx;
        L->mtx = p->a_mtx.p + L->o_mtx;
        L->idx = (const uint16_t*)(const void*)p->a_idx.p + L->o_idx;
        L->dib = (const GxPaqDibujo*)(const void*)p->a_dib.p + L->o_dib;
    }
    p->st.dibujos = p->n_dib;
    p->st.bytes_vtx = p->usado[0], p->st.bytes_mtx = p->usado[1], p->st.bytes_idx = p->usado[2], p->st.bytes_paleta = p->a_pal.n; /* RKO (04/12/26 13:47) — T9.13b-1 (A) */
    p->st.bytes_estado = p->a_est.n;
    if (p->cfg.cache_dl) dl_cuenta(p);
    return rc;
}
int gxpaq_frame(GxPaq* p, GxEstado* es, const uint8_t* fifo, uint32_t len, const GxMemView* mem) {
    gxpaq_frame_empezar(p, es, fifo, len, mem);
    gxpaq_frame_barrer(p);
    return gxpaq_frame_seguir(p);
}

/* ---- la forma canónica ---- */
static uint64_t fnv_mtx(const GxPaqMatriz* m, unsigned n) {
    uint64_t h = FNV_BASE;
    unsigned i;
    for (i = 0; i < n; i++) {
        uint8_t b[4];
        b[0] = (uint8_t)(m->w[i] >> 24), b[1] = (uint8_t)(m->w[i] >> 16), b[2] = (uint8_t)(m->w[i] >> 8), b[3] = (uint8_t)m->w[i];
        h = fnv(h, b, 4);
    }
    return h;
}

static void canon_vtx(const GxPaqLote* L, uint32_t vi, GxPaqCanVtx* o) {
    const GxPaqFormato* f = &L->fmt;
    const uint8_t* v = L->vtx + (size_t)vi * f->tam;
    const uint8_t* s = L->mtx + (size_t)vi * f->nmtx;
    unsigned n;
    memset(o, 0, sizeof *o);
    o->npos = f->npos, o->nnrm = f->nnrm, o->hay_clr = f->hay_clr;
    memcpy(o->pos, v + f->d_pos, 4u * f->npos);
    memcpy(o->nrm, v + f->d_nrm, 4u * f->nnrm);
    if (f->hay_clr & 1u) memcpy(o->clr[0], v + f->d_clr[0], 4);
    if (f->hay_clr & 2u) memcpy(o->clr[1], v + f->d_clr[1], 4);
    for (n = 0; n < 8u; n++) {
        o->ntex[n] = f->ntex[n];
        memcpy(o->tex[n], v + f->d_tex[n], 4u * f->ntex[n]);
    }
    o->m_pos = fnv_mtx(&L->paleta[s[0]], 12);
    if (f->nnrm) o->m_nrm = fnv_mtx(&L->paleta[s[f->m_nrm]], 9);
    for (n = 0; n < f->ntexgen; n++) o->m_tex[n] = fnv_mtx(&L->paleta[s[f->m_tex + n]], 12);
}

int gxpaq_canonico(const GxPaq* p, GxPaqCanCb cb, void* ud) {
    uint32_t l, d, k, j;
    GxPaqCanPrim pr;
    for (l = 0; l < p->n_lotes; l++) {
        const GxPaqLote* L = &p->lotes[l];
        const unsigned nv = L->clase == GXPAQ_TRI ? 3u : L->clase == GXPAQ_LIN ? 2u : 1u;
        for (d = 0; d < L->n_dib; d++) {
            const GxPaqDibujo* D = &L->dib[d];
            for (k = 0; k + nv <= D->idx_n; k += nv) {
                int rc;
                memset(&pr, 0, sizeof pr);
                pr.dibujo = D->num, pr.lote = L->num, pr.clase = L->clase, pr.nv = (uint8_t)nv;
                for (j = 0; j < nv; j++) canon_vtx(L, L->idx[D->idx_ini + k + j], &pr.v[j]);
                if ((rc = cb(ud, &pr)) != 0) return rc;
            }
        }
    }
    return 0;
}
