/* RKO (11/12/26 11:17) — T9.19 (A): el expansor de O1 en otro hilo (contrato en gxmtx_exp.h). El ejecutor es gxmtx.c TAL CUAL, compilado aquí otra vez con
 * otros nombres (macros antes del #include): sus funciones y sus dos registros estáticos son de este fichero, y sus tres cargas (GXLoadPosMtxImm,
 * GXLoadNrmMtxImm, GXLoadTexMtxImm) son las de abajo, que escriben lo mismo que las de port/src/os/gx/gx_transform.c (comando 0x10, la palabra
 * de XF y las palabras de la matriz tal como están en la RAM, big-endian) en la salida del expansor en vez de en gx_fifo. Las cuentas (PSMTX* de
 * port/src/os/mtx.c, HSD_Mtx* de src/sysdolphin/baselib) son funciones puras: leen gos_fp_ni y el modo de O2, que no cambian en el juego. */
#include <stdlib.h>
#include <string.h>

#define gxmtx_modo gxmtx_exp_modo_
#define gxmtx_fijar_modo gxmtx_exp_fijar_modo_
#define gxmtx_diferir gxmtx_exp_diferir_
#define gxmtx_emitir gxmtx_exp_emitir_
#define gxmtx_ejecutar gxmtx_exp_ejecutar_
#define gxmtx_matrices gxmtx_exp_matrices_
#define GXLoadPosMtxImm gxmtx_exp_pos_
#define GXLoadNrmMtxImm gxmtx_exp_nrm_
#define GXLoadTexMtxImm gxmtx_exp_tex_
#include "gxmtx.c" /* con gxmtx.h por primera vez: sus prototipos, con los nombres de aquí */
#undef gxmtx_modo
#undef gxmtx_fijar_modo
#undef gxmtx_diferir
#undef gxmtx_emitir
#undef gxmtx_ejecutar
#undef gxmtx_matrices
#undef GXLoadPosMtxImm
#undef GXLoadNrmMtxImm
#undef GXLoadTexMtxImm
#include "gxmtx_exp.h" /* gxmtx.h ya está: solo GxmtxOrden */

static GxmtxExpSal* sal; /* la salida de la orden en curso (solo el hilo que ejecuta) */

static void put8(uint8_t v) { sal->p[sal->len++] = v; }
static void put32(uint32_t v) {
    uint8_t* q = sal->p + sal->len;
    q[0] = (uint8_t)(v >> 24), q[1] = (uint8_t)(v >> 16), q[2] = (uint8_t)(v >> 8), q[3] = (uint8_t)v;
    sal->len += 4;
}
/* como gxt_mtx_words: las palabras w[ix[0..n-1]] de una matriz de consola, como sus 32 bits */
static void palabras(const void* mtx, const u8* ix, u32 n) {
    const gu32* m = (const gu32*)mtx;
    u32 i;

    for (i = 0; i < n; i++) put32(m[ix[i]].v);
}
static const u8 ix34[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
static const u8 ix33[9] = {0, 1, 2, 4, 5, 6, 8, 9, 10};

void gxmtx_exp_pos_(Mtx mtx, u32 id) {
    put8(0x10);
    put32((id << 2) | 0xB0000u);
    palabras(mtx, ix34, 12);
}
void gxmtx_exp_nrm_(void* mtx, u32 id) {
    put8(0x10);
    put32((id * 3u + 0x400u) | 0x80000u);
    palabras(mtx, ix33, 9);
}
void gxmtx_exp_tex_(void* mtx, u32 id, s32 type) {
    u32 addr = id >= 0x40 ? ((id - 0x40) << 2) + 0x500 : id << 2;
    u32 count = type == 1 ? 8 : 12;

    put8(0x10);
    put32(addr | ((count - 1) << 16));
    palabras(mtx, ix34, type == 0 ? 12 : 8);
}

/* lo más que escribe una orden: posición (53) + normal (41) + textura (53) */
#define GXMTX_EXP_MAX 160u

int gxmtx_exp_ejecutar(GxmtxExpSal* s, GxmtxExpEnt* e) {
    if (e->primera) s->len = 0;
    if (s->cap - s->len < GXMTX_EXP_MAX) {
        uint32_t cap = s->cap ? s->cap * 2u : 65536u;
        uint8_t* p = (uint8_t*)realloc(s->p, cap);
        if (p == NULL) {
            s->sin_memoria++;
            e->fin = s->len;
            return -1;
        }
        s->p = p, s->cap = cap;
    }
    if (e->o.ni != (u8)PPC_GET_NI()) s->ni_distinto++;
    sal = s;
    gxmtx_ejecutar_ni(&e->o); /* con el NI de ahora (el de la orden, por contrato): nunca PPC_SET_NI desde aquí */
    sal = NULL;
    s->ordenes++;
    e->fin = s->len;
    return 0;
}

/* RKO (11/12/26 14:08) — T9.19 (A): la junta hace ≈ 2 × 3850 copias por frame, casi todas cortas (una orden de matriz, un trozo de FIFO entre dos):
 * las de hasta 256 bytes, de 8 en 8 con memcpy de tamaño fijo (cargas sin alinear del A9, sin llamada) y la cola byte a byte; las largas, memcpy.
 * Los mismos bytes en el mismo sitio (dst no se solapa con raw ni con s) */
#if defined(__GNUC__) && !defined(__clang__)
__attribute__((optimize("no-tree-loop-distribute-patterns"))) /* que GCC no vuelva a hacer de los bucles una llamada a memcpy */
#endif
static inline void copiar(uint8_t* d, const uint8_t* o, uint32_t n) {
    if (n > 256u) {
        memcpy(d, o, n);
        return;
    }
    for (; n >= 8u; n -= 8u, d += 8, o += 8) {
        uint64_t t;
        memcpy(&t, o, 8);
        memcpy(d, &t, 8);
    }
    while (n--) *d++ = *o++;
}
uint32_t gxmtx_exp_juntar(uint8_t* dst, const uint8_t* raw, uint32_t n, const GxmtxExpSal* s, const GxmtxExpEnt* ent, uint32_t mask, uint32_t i0,
                          uint32_t k) {
    uint32_t w = 0, r = 0, x = 0, j;

    for (j = 0; j < k; j++) {
        const GxmtxExpEnt* e = &ent[(i0 + j) & mask];
        const uint32_t off = e->off < n ? e->off : n, fin = e->fin < s->len ? e->fin : s->len; /* por si acaso: nunca fuera de raw ni de s */
        if (off > r) copiar(dst + w, raw + r, off - r), w += off - r, r = off;
        if (fin > x) copiar(dst + w, s->p + x, fin - x), w += fin - x, x = fin;
    }
    if (n > r) memcpy(dst + w, raw + r, n - r), w += n - r;
    return w;
}

void gxmtx_exp_cerrar(GxmtxExpSal* s) {
    free(s->p);
    memset(s, 0, sizeof *s);
}
