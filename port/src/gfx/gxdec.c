/* RKO (23/10/26 16:49) — T7.5: gxdec, el decodificador común de la FIFO de GX (contrato en gxdec.h; docs/f7/imagen.md §3.2).
 *
 * C99 puro: sin x86 ni intrínsecos, big-endian leído a mano con desplazamientos (vale igual en x86-64 y en el ARM de la Vita).
 * Ninguna lectura sale del búfer de la orden ni de la vista de la RAM: antes de tocar un byte se comprueba que cabe, así que
 * una entrada cualquiera (bytes al azar) acaba en un GXDEC_ERR_* limpio.
 *
 * Decisiones que el contrato no fija (las mismas que debe seguir el oráculo de tools/gxfifo.py):
 *  - Opcodes exactos (los de gxdec.h); 0x80-0xBF son dibujos y cualquier otro byte es GXDEC_ERR_OPCODE.
 *    RKO (26/11/26 13:02) — T9.3 (B): salvo 0xF8, la pseudo-orden del port, si hay gxdec_expansor (gxdec.h); sin él, ERR_OPCODE como antes.
 *  - Una orden que no cabe es GXDEC_ERR_CORTA, y eso se mira antes que lo demás (también un CALL_DL cortado dentro de una DL).
 *  - err_pos es el desplazamiento del opcode de la orden que falla, en su búfer (la FIFO o la DL); err_prof, el de ese búfer.
 *  - Arrays (LOAD_INDX y dibujos): física = (base & 0x3FFFFFFF) + índice · paso, sin dar la vuelta, con el paso de 8 bits
 *    (& 0xFF: el u8 stride de GXSetArray; Dolphin y aurora lo cortan igual).
 *  - BP: nuevo = (viejo & ~máscara) | (escrito & máscara), también para 0xFE (como Dolphin); tras 0xFE la máscara pasa a ser el
 *    valor final de 0xFE y tras cualquier otro registro vuelve a 0xFFFFFF.
 *  - XF: n = ((cabecera >> 16) & 0xF) + 1, de 1 a 16 (4 bits de cuenta, como Dolphin; los bits 20-31 no cuentan). Cada
 *    palabra va a su dirección (dir + i, sin dar la vuelta): 0x000-0x67F a xf_mem, 0x1000-0x1057 a xf_reg y el resto se
 *    descarta; igual en LOAD_INDX.
 *  - Formatos de componente 5-7 (inválidos): 4 bytes, como f32 (Dolphin los trata como float). Colores 6-7: 4 bytes.
 *  - NBT3 solo cuenta con NRM indexada y cnt = NBT (bit 9 del VAT_A) y el bit 31 del VAT_A puesto.
 *  - Dibujos: para cada atributo indexado, idx_min/idx_max sobre todos sus índices (los tres de NBT3); con n = 0 o sin índice,
 *    idx_min = 0xFFFF > idx_max = 0 (no usado: el texto no lo lista). Con n > 0, lo que el hardware lee del array tiene que
 *    caber en la vista: [física(idx_min), física(idx_max) + tamaño del elemento), con el tamaño del atributo en directo (NBT3:
 *    el de NBT, 9 componentes); si no, GXDEC_ERR_MEMORIA. El traductor a aurora, que sube [base, base + (máx + 1) · paso)
 *    (imagen.md §3.4), tiene que comprobar ese otro rango con gxdec_host.
 *  - Hash: FNV-1a de los bytes de cada orden aceptada (el CALL_DL y después los de su lista); la orden que falla no entra.
 *  - RKO (23/10/26 17:15) — T7.5 (R1): CALL_DL con dirección y tamaño alineados a 32 (& ~31, como el CP y Dolphin); GxCmd y el
 *    texto llevan los valores efectivos (los escritos siguen en c.bytes). */
#include "gxdec.h"

#include <stdarg.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define FNV_BASE UINT64_C(0xcbf29ce484222325)
#define FNV_PRIMO UINT64_C(0x00000100000001b3)

static uint32_t be16(const uint8_t* p) { return ((uint32_t)p[0] << 8) | (uint32_t)p[1]; }
static uint32_t be32(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

/* física ya traducida, en 64 bits (sin dar la vuelta) → puntero del host; NULL si [f, f + len) se sale */
static const uint8_t* rango(const GxMemView* m, uint64_t f, uint64_t len) {
    if (m == NULL || m->base == NULL || f > m->size || len > m->size - f) return NULL;
    return m->base + f;
}

static uint64_t fnv(uint64_t h, const uint8_t* p, uint32_t n) {
    uint32_t i;
#ifdef GXDEC_SIN_HASH /* RKO (26/11/26 08:00) — T9.2 (A): solo el banco (port/src/vita/banco_gx_sinhash.c, con otros nombres) para medir gxdec sin el hash */
    (void)i, (void)p, (void)n;
    return h;
#else
    if (gxdec_sin_hash) return h; /* RKO (11/12/26 13:30) — T9.19 (A): gxdec.h (la app de la Vita, ADR 008) */
#endif
    for (i = 0; i < n; i++) {
        h ^= p[i];
        h *= FNV_PRIMO;
    }
    return h;
}

const uint8_t* gxdec_host(const GxMemView* m, uint32_t dir, uint32_t len) {
    uint32_t f;
    if (m == NULL || m->base == NULL) return NULL;
    f = dir & 0x3FFFFFFFu;
    if (f > m->size || len > m->size - f) return NULL;
    return m->base + f;
}

/* ---- formato de vértice ---- */
static const uint8_t TAM_COMP[8] = {1, 1, 2, 2, 4, 4, 4, 4};  /* u8 s8 u16 s16 f32 y los inválidos 5-7 como f32 */
static const uint8_t TAM_COLOR[8] = {2, 3, 4, 2, 3, 4, 4, 4}; /* RGB565 RGB8 RGBX8 RGBA4 RGBA6 RGBA8 y 6-7 como RGBA8 */

/* bytes del atributo i (POS en adelante) en directo: también el tamaño de un elemento de su array */
static uint32_t tam_directo(unsigned i, unsigned cnt, unsigned fmt) {
    if (i == GXDEC_ATTR_POS) return (cnt ? 3u : 2u) * TAM_COMP[fmt & 7u];
    if (i == GXDEC_ATTR_NRM) return (cnt ? 9u : 3u) * TAM_COMP[fmt & 7u];
    if (i == GXDEC_ATTR_CLR0 || i == GXDEC_ATTR_CLR1) return TAM_COLOR[fmt & 7u];
    return (cnt ? 2u : 1u) * TAM_COMP[fmt & 7u];
}

/* cnt, fmt y frac de cada TEXn en VAT_A/B/C: registro (0 A, 1 B, 2 C) y bit de cada campo */
static const uint8_t TEX_VAT[8][6] = {
    /* reg cnt, bit cnt, reg fmt, bit fmt, reg frac, bit frac */
    {0, 21, 0, 22, 0, 25}, {1, 0, 1, 1, 1, 4},     {1, 9, 1, 10, 1, 13},  {1, 18, 1, 19, 1, 22},
    {1, 27, 1, 28, 2, 0},  {2, 5, 2, 6, 2, 9},     {2, 14, 2, 15, 2, 18}, {2, 23, 2, 24, 2, 27},
};

uint32_t gxdec_vtx(const GxRegFile* r, unsigned vat, GxVtxAttr out[GXDEC_NATTR]) {
    GxVtxAttr a[GXDEC_NATTR];
    uint32_t lo = r->cp[0x50], hi = r->cp[0x60], v[3], off = 0;
    unsigned i;

    vat &= 7u;
    v[0] = r->cp[0x70 + vat];
    v[1] = r->cp[0x80 + vat];
    v[2] = r->cp[0x90 + vat];
    memset(a, 0, sizeof a);

    for (i = GXDEC_ATTR_PNMTXIDX; i <= 8; i++) a[i].tipo = (uint8_t)((lo >> i) & 1u);
    a[GXDEC_ATTR_POS].tipo = (uint8_t)((lo >> 9) & 3u);
    a[GXDEC_ATTR_NRM].tipo = (uint8_t)((lo >> 11) & 3u);
    a[GXDEC_ATTR_CLR0].tipo = (uint8_t)((lo >> 13) & 3u);
    a[GXDEC_ATTR_CLR1].tipo = (uint8_t)((lo >> 15) & 3u);
    for (i = 0; i < 8; i++) a[GXDEC_ATTR_TEX0 + i].tipo = (uint8_t)((hi >> (2 * i)) & 3u);

    a[GXDEC_ATTR_POS].cnt = (uint8_t)(v[0] & 1u);
    a[GXDEC_ATTR_POS].fmt = (uint8_t)((v[0] >> 1) & 7u);
    a[GXDEC_ATTR_POS].frac = (uint8_t)((v[0] >> 4) & 31u);
    a[GXDEC_ATTR_NRM].cnt = (uint8_t)((v[0] >> 9) & 1u);
    a[GXDEC_ATTR_NRM].fmt = (uint8_t)((v[0] >> 10) & 7u);
    a[GXDEC_ATTR_CLR0].cnt = (uint8_t)((v[0] >> 13) & 1u);
    a[GXDEC_ATTR_CLR0].fmt = (uint8_t)((v[0] >> 14) & 7u);
    a[GXDEC_ATTR_CLR1].cnt = (uint8_t)((v[0] >> 17) & 1u);
    a[GXDEC_ATTR_CLR1].fmt = (uint8_t)((v[0] >> 18) & 7u);
    for (i = 0; i < 8; i++) {
        const uint8_t* t = TEX_VAT[i];
        GxVtxAttr* x = &a[GXDEC_ATTR_TEX0 + i];
        x->cnt = (uint8_t)((v[t[0]] >> t[1]) & 1u);
        x->fmt = (uint8_t)((v[t[2]] >> t[3]) & 7u);
        x->frac = (uint8_t)((v[t[4]] >> t[5]) & 31u);
    }
    a[GXDEC_ATTR_NRM].nbt3 =
        (uint8_t)(a[GXDEC_ATTR_NRM].tipo >= 2 && a[GXDEC_ATTR_NRM].cnt == 1 && ((v[0] >> 31) & 1u) != 0);

    for (i = 0; i < GXDEC_NATTR; i++) {
        GxVtxAttr* x = &a[i];
        uint32_t tam = 0;
        if (i >= GXDEC_ATTR_POS) x->array = (uint8_t)(i - GXDEC_ATTR_POS);
        if (x->tipo == 0) {
            tam = 0;
        } else if (i < GXDEC_ATTR_POS) {
            tam = 1; /* MTXIDX: un byte directo */
        } else if (x->tipo >= 2) {
            tam = x->tipo == 2 ? 1u : 2u;
            if (x->nbt3) tam *= 3u;
        } else {
            tam = tam_directo(i, x->cnt, x->fmt);
        }
        x->tam = (uint8_t)tam;
        x->desp = (uint8_t)off;
        off += tam;
    }
    if (out != NULL) memcpy(out, a, sizeof a);
    return off;
}

/* ---- recorrido ---- */
/* RKO (26/11/26 13:02) — T9.3 (B): el gancho de la pseudo-orden del port (gxdec.h); la copia sin hash (GXDEC_SIN_HASH) usa el de aquí */
#ifndef GXDEC_SIN_HASH
GxDecExpansor gxdec_expansor;
int gxdec_sin_hash; /* RKO (11/12/26 13:30) — T9.19 (A): gxdec.h */
#endif

void gxdec_iniciar(GxDec* d, const GxMemView* mem) {
    memset(d, 0, sizeof *d);
    d->r.bp_mascara = 0xFFFFFFu;
    if (mem != NULL) d->mem = *mem;
    d->hash = FNV_BASE;
}

static void xf_escribir(GxRegFile* r, uint32_t dir, uint32_t n, const uint8_t* datos) {
    uint32_t i;
    if (dir + n <= GXDEC_XF_MEM) { /* RKO (04/12/26 10:32) — T9.13a (A): todo en la memoria de XF (las matrices): sin mirar cada dirección */
        for (i = 0; i < n; i++) r->xf_mem[dir + i] = be32(datos + 4 * i);
        return;
    }
    for (i = 0; i < n; i++) {
        uint32_t a = dir + i, w = be32(datos + 4 * i);
        if (a < GXDEC_XF_MEM)
            r->xf_mem[a] = w;
        else if (a >= 0x1000u && a < 0x1000u + GXDEC_XF_REG)
            r->xf_reg[a - 0x1000u] = w;
    }
}

#define FALLA(codigo)          \
    do {                       \
        d->err_pos = pos;      \
        d->err_prof = prof;    \
        return (codigo);       \
    } while (0)

/* T9.3 (B): exp = 1 dentro de lo expandido de una pseudo-orden (ahí no puede haber otra) */
static int recorrer(GxDec* d, const uint8_t* buf, uint32_t len, uint8_t prof, uint8_t exp, GxVisitante v, void* ud) {
    uint32_t pos = 0;
    while (pos < len) {
        const uint8_t* p = buf + pos;
        uint32_t resto = len - pos;
        uint8_t op = p[0];
        GxCmd c;
        int rc;

        /* RKO (04/12/26 10:32) — T9.13a (A): sin idx_min/idx_max (los pone el dibujo, el único que los lleva): la mitad de bytes por orden */
        memset(&c, 0, offsetof(GxCmd, idx_min));
        c.op = op;
        c.prof = prof;
        c.pos = pos;
        c.bytes = p;
        switch (op) {
        case 0x00:
            c.tipo = GXDEC_NOP;
            c.len = 1;
            break;
        case 0x08:
            if (resto < 6) FALLA(GXDEC_ERR_CORTA);
            c.tipo = GXDEC_CP;
            c.len = 6;
            c.reg = p[1];
            c.valor = be32(p + 2);
            d->r.cp[c.reg] = c.valor;
            break;
        case 0x10: {
            uint32_t h, n;
            if (resto < 5) FALLA(GXDEC_ERR_CORTA);
            h = be32(p + 1);
            n = ((h >> 16) & 0xFu) + 1u;
            if ((resto - 5u) / 4u < n) FALLA(GXDEC_ERR_CORTA);
            c.tipo = GXDEC_XF;
            c.len = 5u + 4u * n;
            c.xf_dir = (uint16_t)(h & 0xFFFFu);
            c.xf_n = (uint16_t)n;
            c.xf_datos = p + 5;
            xf_escribir(&d->r, h & 0xFFFFu, n, c.xf_datos);
            break;
        }
        case 0x20:
        case 0x28:
        case 0x30:
        case 0x38: {
            uint32_t w, k, n, base, paso;
            const uint8_t* src;
            if (resto < 5) FALLA(GXDEC_ERR_CORTA);
            w = be32(p + 1);
            k = (uint32_t)(op - 0x20) >> 3;
            n = ((w >> 12) & 0xFu) + 1u;
            base = d->r.cp[0xA0 + 12 + k];
            paso = d->r.cp[0xB0 + 12 + k] & 0xFFu;
            src = rango(&d->mem, (uint64_t)(base & 0x3FFFFFFFu) + (uint64_t)(w >> 16) * paso, 4u * n);
            if (src == NULL) FALLA(GXDEC_ERR_MEMORIA);
            c.tipo = GXDEC_XF_INDX;
            c.len = 5;
            c.indx = (uint8_t)k;
            c.indice = (uint16_t)(w >> 16);
            c.xf_dir = (uint16_t)(w & 0xFFFu);
            c.xf_n = (uint16_t)n;
            c.xf_datos = src;
            xf_escribir(&d->r, w & 0xFFFu, n, src);
            break;
        }
        case 0x40: {
            const uint8_t* dl;
            if (resto < 9) FALLA(GXDEC_ERR_CORTA);
            if (prof != 0) FALLA(GXDEC_ERR_DL_ANIDADA);
            c.tipo = GXDEC_CALL_DL;
            c.len = 9;
            /* RKO (23/10/26 17:15) — T7.5 (R1): el CP lee las DL por bloques de 32 bytes y no mira los 5 bits bajos de la
             * dirección ni del tamaño (Dolphin, OpcodeDecoder: «Force 32-byte alignment», address & ~31 y size & ~31; el SDK
             * exige los dos alineados). dl_dir y dl_tam son ya los efectivos: CALL_DL 0x1010, 0x30 recorre 0x1000-0x101F */
            c.dl_dir = be32(p + 1) & ~31u;
            c.dl_tam = be32(p + 5) & ~31u;
            dl = gxdec_host(&d->mem, c.dl_dir, c.dl_tam);
            if (dl == NULL) FALLA(GXDEC_ERR_MEMORIA);
            d->hash = fnv(d->hash, p, 9);
            d->n_ordenes++;
            if (v != NULL && (rc = v(ud, &d->r, &c)) != 0) return rc;
            rc = recorrer(d, dl, c.dl_tam, (uint8_t)(prof + 1u), 0, v, ud);
            if (rc != 0) return rc;
            c.tipo = GXDEC_FIN_DL;
            c.len = 0;
            if (v != NULL && (rc = v(ud, &d->r, &c)) != 0) return rc;
            pos += 9;
            continue;
        }
        case GXDEC_OP_PORT: { /* RKO (26/11/26 13:02) — T9.3 (B): la pseudo-orden del port, expandida en su sitio (gxdec.h) */
            const uint8_t* xo = NULL;
            uint32_t xn = 0, n;
            if (prof != 0 || exp || gxdec_expansor == NULL) FALLA(GXDEC_ERR_OPCODE);
            if (resto < 4) FALLA(GXDEC_ERR_CORTA);
            n = be16(p + 2);
            if (resto - 4u < n) FALLA(GXDEC_ERR_CORTA);
            if (gxdec_expansor(p[1], p + 4, n, &xo, &xn) != 0) FALLA(GXDEC_ERR_OPCODE);
            d->err_pos = UINT32_MAX;
            rc = recorrer(d, xo, xn, prof, 1, v, ud);
            if (rc != 0 && d->err_pos != UINT32_MAX) { /* un error dentro de lo expandido: se señala la pseudo-orden */
                d->err_pos = pos;
                d->err_prof = prof;
                return rc;
            }
            d->err_pos = 0;
            if (rc != 0) return rc; /* lo paró el visitante */
            pos += 4u + n;
            continue;
        }
        case 0x44:
            c.tipo = GXDEC_METRICS;
            c.len = 1;
            break;
        case 0x48:
            c.tipo = GXDEC_INVAL_VTX;
            c.len = 1;
            break;
        case 0x61: {
            uint32_t w, esc, mascara, nuevo;
            if (resto < 5) FALLA(GXDEC_ERR_CORTA);
            w = be32(p + 1);
            c.tipo = GXDEC_BP;
            c.len = 5;
            c.reg = (uint8_t)(w >> 24);
            esc = w & 0xFFFFFFu;
            mascara = d->r.bp_mascara & 0xFFFFFFu;
            nuevo = ((d->r.bp[c.reg] & ~mascara) | (esc & mascara)) & 0xFFFFFFu;
            d->r.bp[c.reg] = nuevo;
            d->r.bp_mascara = c.reg == 0xFE ? nuevo : 0xFFFFFFu;
            c.valor = nuevo;
            c.escrito = esc;
            break;
        }
        default: {
            GxVtxAttr at[GXDEC_NATTR];
            uint32_t vsz, nvtx, i;
            if ((op & 0xC0) != 0x80) FALLA(GXDEC_ERR_OPCODE);
            if (resto < 3) FALLA(GXDEC_ERR_CORTA);
            nvtx = be16(p + 1);
            vsz = gxdec_vtx(&d->r, op & 7u, at);
            if ((uint64_t)nvtx * vsz > (uint64_t)(resto - 3u)) FALLA(GXDEC_ERR_CORTA);
            c.tipo = GXDEC_DIBUJO;
            c.len = 3u + nvtx * vsz;
            c.prim = (uint8_t)(op & 0xF8u);
            c.vat = (uint8_t)(op & 7u);
            c.nvtx = (uint16_t)nvtx;
            c.vsz = vsz;
            c.vtx = p + 3;
            for (i = 0; i < GXDEC_NATTR; i++) {
                const GxVtxAttr* x = &at[i];
                uint32_t mn = 0xFFFFu, mx = 0, k;
                c.idx_min[i] = 0xFFFFu;
                c.idx_max[i] = 0;
                if (i < GXDEC_ATTR_POS || x->tipo < 2 || nvtx == 0) continue;
                for (k = 0; k < nvtx; k++) {
                    const uint8_t* q = c.vtx + k * vsz + x->desp;
                    uint32_t j, nidx = x->nbt3 ? 3u : 1u;
                    for (j = 0; j < nidx; j++) {
                        uint32_t idx = x->tipo == 2 ? q[j] : be16(q + 2 * j);
                        if (idx < mn) mn = idx;
                        if (idx > mx) mx = idx;
                    }
                }
                {
                    uint64_t base = d->r.cp[0xA0 + x->array] & 0x3FFFFFFFu, paso = d->r.cp[0xB0 + x->array] & 0xFFu;
                    uint64_t ini = base + mn * paso, fin = base + mx * paso + tam_directo(i, x->cnt, x->fmt);
                    if (rango(&d->mem, ini, fin - ini) == NULL) FALLA(GXDEC_ERR_MEMORIA);
                }
                c.idx_min[i] = (uint16_t)mn;
                c.idx_max[i] = (uint16_t)mx;
            }
            d->n_dibujos++;
            d->n_vertices += nvtx;
            break;
        }
        }
        d->hash = fnv(d->hash, p, c.len);
        d->n_ordenes++;
        if (v != NULL && (rc = v(ud, &d->r, &c)) != 0) return rc;
        pos += c.len;
    }
    return GXDEC_OK;
}

int gxdec_run(GxDec* d, const uint8_t* fifo, uint32_t len, GxVisitante v, void* ud) {
    d->err_pos = 0;
    d->err_prof = 0;
    if (fifo == NULL) len = 0;
    return recorrer(d, fifo, len, 0, 0, v, ud);
}

/* ---- texto canónico ---- */
typedef struct Texto {
    char* out;
    size_t n;
    size_t tot;
} Texto;

static void tx(Texto* t, const char* fmt, ...) {
    va_list ap;
    size_t libre = t->tot < t->n ? t->n - t->tot : 0;
    int k;
    va_start(ap, fmt);
    k = vsnprintf(libre ? t->out + t->tot : NULL, libre, fmt, ap);
    va_end(ap);
    if (k > 0) t->tot += (size_t)k;
}

static const char* const NOMBRE_PRIM[8] = {"QUADS", "QUADS2", "TRIANGLES", "TRISTRIP",
                                           "TRIFAN", "LINES", "LINESTRIP", "POINTS"};
static const char* const NOMBRE_ATTR[GXDEC_NATTR] = {
    "PNMTXIDX", "TEX0MTXIDX", "TEX1MTXIDX", "TEX2MTXIDX", "TEX3MTXIDX", "TEX4MTXIDX", "TEX5MTXIDX",
    "TEX6MTXIDX", "TEX7MTXIDX", "POS", "NRM", "CLR0", "CLR1", "TEX0", "TEX1", "TEX2", "TEX3", "TEX4",
    "TEX5", "TEX6", "TEX7"};

static void palabras(Texto* t, const uint8_t* p, uint32_t n) {
    uint32_t i;
    for (i = 0; i < n; i++) tx(t, " %08lx", (unsigned long)be32(p + 4 * i));
}

int gxdec_texto(const GxCmd* c, char* out, size_t n) {
    Texto t;
    unsigned i;
    t.out = out;
    t.n = n;
    t.tot = 0;
    if (out != NULL && n > 0) out[0] = '\0';
    else t.n = 0;
    for (i = 0; i < c->prof; i++) tx(&t, "  ");
    switch (c->tipo) {
    case GXDEC_NOP: tx(&t, "NOP"); break;
    case GXDEC_BP: tx(&t, "BP %02x %06lx", (unsigned)c->reg, (unsigned long)c->valor); break;
    case GXDEC_CP: tx(&t, "CP %02x %08lx", (unsigned)c->reg, (unsigned long)c->valor); break;
    case GXDEC_XF:
        tx(&t, "XF %04x %u :", (unsigned)c->xf_dir, (unsigned)c->xf_n);
        palabras(&t, c->xf_datos, c->xf_n);
        break;
    case GXDEC_XF_INDX:
        tx(&t, "XFIDX %c %04x %u i=%u :", 'A' + (c->indx & 3), (unsigned)c->xf_dir, (unsigned)c->xf_n,
           (unsigned)c->indice);
        palabras(&t, c->xf_datos, c->xf_n);
        break;
    case GXDEC_CALL_DL: tx(&t, "CALLDL %08lx %lu", (unsigned long)c->dl_dir, (unsigned long)c->dl_tam); break;
    case GXDEC_FIN_DL: tx(&t, "FINDL"); break;
    case GXDEC_INVAL_VTX: tx(&t, "INVAL"); break;
    case GXDEC_METRICS: tx(&t, "METRICS"); break;
    case GXDEC_DIBUJO: {
        int primero = 1;
        tx(&t, "DIBUJO %s vat=%u n=%u vsz=%lu", NOMBRE_PRIM[(c->prim >> 3) & 7], (unsigned)c->vat, (unsigned)c->nvtx,
           (unsigned long)c->vsz);
        for (i = 0; i < GXDEC_NATTR; i++) {
            if (c->idx_min[i] > c->idx_max[i]) continue;
            tx(&t, "%s%s:%u-%u", primero ? " idx=" : ",", NOMBRE_ATTR[i], (unsigned)c->idx_min[i],
               (unsigned)c->idx_max[i]);
            primero = 0;
        }
        break;
    }
    default: tx(&t, "?"); break;
    }
    return (int)t.tot;
}

/* ---- volcado de un frame ---- */
static int vis_volcar(void* ud, const GxRegFile* r, const GxCmd* c) {
    FILE* f = (FILE*)ud;
    char pila[512];
    int k = gxdec_texto(c, pila, sizeof pila);
    (void)r;
    if (k < 0) return 0;
    if ((size_t)k < sizeof pila) {
        fputs(pila, f);
    } else {
        char* m = (char*)malloc((size_t)k + 1u);
        if (m == NULL) return 0;
        gxdec_texto(c, m, (size_t)k + 1u);
        fputs(m, f);
        free(m);
    }
    fputc('\n', f);
    return 0;
}

int gxdec_volcar(const GxMemView* mem, const GxRegFile* inicial, const uint8_t* fifo, uint32_t len, FILE* f) {
    GxDec* d = (GxDec*)malloc(sizeof *d);
    int rc, i;
    if (d == NULL) return GXDEC_ERR_MEMORIA;
    gxdec_iniciar(d, mem);
    if (inicial != NULL) d->r = *inicial;
    rc = gxdec_run(d, fifo, len, vis_volcar, f);
    if (rc != GXDEC_OK) {
        for (i = 0; i < d->err_prof; i++) fputs("  ", f);
        fprintf(f, "ERROR %d @%lx\n", rc, (unsigned long)d->err_pos);
    }
    free(d);
    return rc;
}
