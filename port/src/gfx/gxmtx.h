/* RKO (26/11/26 12:58) — T9.3 (A): órdenes de matriz «solo-GX» (O1 de la ADR 008). Las matrices que solo van a GX (las de
 * SetupRigidModelMtx, SetupSharedVtxModelMtx, SetupEnvelopeModelMtx, pobj_load_nrm_tex y el nodo de
 * _HSD_mkEnvelopeModelNodeMtx; rama C del port de src/game/pobj3.c y displayfunc2.c) ya no se calculan en la simulación:
 * la simulación hace su estado (marcas, PerfCount, SetupMatrixSub, MTX_LOADS, asertos) y EMITE una orden con las entradas
 * COPIADAS (matrices de consola tal cual, big-endian, 48 bytes; el peso; los ids de GX; qué se carga) y el modo NI de la
 * coma flotante del momento (gos_fp_ni). El lado de GX la EJECUTA: las mismas cuentas exactas de hoy (PSMTXConcat,
 * PSMTXInvXpose y su copia si no es invertible, HSD_MtxScaledAdd, PSMTXInverse, HSD_MtxInverseConcat) y las mismas cargas
 * (GXLoadPosMtxImm, GXLoadNrmMtxImm, GXLoadTexMtxImm), en el mismo orden.
 *
 * Modos (SCON4_O1, leída una vez, en la primera orden):
 *  - «inmediato» (por defecto): emitir = ejecutar en el acto, en el mismo hilo; la FIFO sale byte a byte igual que antes
 *    de O1 por construcción (mismas funciones, mismos argumentos, mismos alias, mismo orden de escritura en la FIFO).
 *  - «diferido» (agente B): emitir = gxmtx_diferir(o), que escribe una pseudo-orden en la FIFO; gxdec la expande con
 *    gxmtx_ejecutar. Mientras B no lo defina, el gxmtx_diferir débil de gxmtx.c ejecuta en el acto (= inmediato).
 *
 * El ejecutor tiene DOS registros (estado del lado de GX, no de la simulación): el ACUMULADOR (la tmp38 de
 * SetupSharedVtxModelMtx: la mezcla de una envolvente y el resultado con el nodo) y el NODO (la tmp68: la matriz de
 * _HSD_mkEnvelopeModelNodeMtx). Las órdenes se ejecutan en el orden en que se emiten (en diferido, el de la FIFO), así
 * que MEZCLA_INI → MEZCLA_SUMA… → PIEL y NODO → PIEL… se ven siempre en ese orden. */
#ifndef SCON4_GFX_GXMTX_H
#define SCON4_GFX_GXMTX_H

#include "guest/gmem.h"

#ifdef __cplusplus
extern "C" {
#endif

/* tipos de orden */
enum {
    GXMTX_CARGA = 1,     /* M = m[0] (o m[0]·m[1] con B_CONCAT); B_POS: carga de posición; B_INV: T = InvXpose(M) (copia si
                          * no es invertible) y B_NRM/B_TEX: cargas de normal / textura con T. Rígidos y formas animadas. */
    GXMTX_NODO = 2,      /* registro NODO desde m[0..2] según bits & GXMTX_NODO_MASK (los tres casos del asm) */
    GXMTX_MEZCLA_INI = 3,/* ACUMULADOR = 12 × m[0][0] (lbl_8027BFF8 copiado: el 0 de la envolvente) */
    GXMTX_MEZCLA_SUMA = 4,/* ACUMULADOR = w · (m[0]·m[1]) + ACUMULADOR (PSMTXConcat + HSD_MtxScaledAdd) */
    GXMTX_PIEL = 5,      /* matriz de un elemento de piel compartida: X = ACUMULADOR (B_ACUM), m[0]·m[1] en el ACUMULADOR
                          * (B_ENV) o m[0]; con B_NODO, ACUMULADOR = X·NODO y X = ACUMULADOR; luego M = m[2]·X (vista) y
                          * la carga de posición, y las de normal / textura como en CARGA. */
};

/* bits */
#define GXMTX_B_POS    0x0001u /* GXLoadPosMtxImm(M, pos_id) */
#define GXMTX_B_INV    0x0002u /* T = InvXpose(M) o copia (needs & 1 de pobj3.c) */
#define GXMTX_B_NRM    0x0004u /* GXLoadNrmMtxImm(T, nrm_id) (la JObj tiene iluminación) */
#define GXMTX_B_TEX    0x0008u /* GXLoadTexMtxImm(T, tex_id, 0) (needs & 6) */
#define GXMTX_B_CONCAT 0x0010u /* CARGA: M = m[0]·m[1] */
#define GXMTX_B_ACUM   0x0020u /* PIEL: X = ACUMULADOR */
#define GXMTX_B_ENV    0x0040u /* PIEL: ACUMULADOR = m[0]·m[1] (matriz de la JObj · envelopemtx) y X = ACUMULADOR */
#define GXMTX_B_NODO   0x0080u /* PIEL: ACUMULADOR = X·NODO, X = ACUMULADOR */
/* NODO: cuál de los tres casos de _HSD_mkEnvelopeModelNodeMtx */
#define GXMTX_NODO_MASK     0x0300u
#define GXMTX_NODO_INV      0x0100u /* x == jobj: PSMTXInverse(m[0] = envelopemtx de x) */
#define GXMTX_NODO_INVCAT   0x0200u /* x con el bit 2: HSD_MtxInverseConcat(m[0] = matriz de x, m[1] = matriz de jobj) */
#define GXMTX_NODO_CAT_INV  0x0300u /* si no: tmp = m[0]·m[1] (matriz y envelopemtx de x); HSD_MtxInverseConcat(tmp, m[2] = de jobj) */

/* una orden: tamaño fijo (0xA8 bytes), sin punteros; las matrices, copiadas en su formato de consola (big-endian) */
typedef struct GxmtxOrden {
    u8 tipo;     /* GXMTX_* */
    u8 ni;       /* gos_fp_ni al emitir (FPSCR.NI del juego) */
    u16 bits;    /* GXMTX_B_* / GXMTX_NODO_* */
    u32 pos_id;  /* GXLoadPosMtxImm */
    u32 nrm_id;  /* GXLoadNrmMtxImm */
    u32 tex_id;  /* GXLoadTexMtxImm (tipo 0 = 3×4) */
    f32 w;       /* MEZCLA_SUMA: el peso (env->weight) */
    u32 pad;
    gf32 m[3][12];
} GxmtxOrden;

enum { GXMTX_MODO_INMEDIATO = 0, GXMTX_MODO_DIFERIDO = 1 };

/* modo (SCON4_O1 = «inmediato» | «diferido»; otro valor o sin poner = inmediato), leído una vez */
int gxmtx_modo(void);
/* para pruebas: fija el modo sin mirar el entorno */
void gxmtx_fijar_modo(int modo);

/* emisión (lado de la simulación): copia el modo NI actual en o->ni y la ejecuta o la difiere según el modo */
void gxmtx_emitir(GxmtxOrden* o);
/* copia una matriz de consola (48 bytes) a una orden
 * RKO (26/11/26 14:21) — T9.3 (R): en línea (la llaman 2-3 veces por orden; fuera de línea era una llamada más por matriz) */
static inline void gxmtx_copiar(gf32* dst, const void* src) { __builtin_memcpy(dst, src, 0x30); }
/* RKO (26/11/26 14:21) — T9.3 (R): bytes de la cabecera (todo lo de antes de m: 24) */
#define GXMTX_CAB_TAM ((unsigned)(sizeof(GxmtxOrden) - sizeof(((GxmtxOrden*)0)->m)))

/* ejecutor (lado de GX): la cuenta y las cargas; pone el NI de la orden mientras calcula (y deja el de antes) */
void gxmtx_ejecutar(const GxmtxOrden* o);
/* RKO (26/11/26 13:11) — T9.3 (A, a petición de B): máscara de las m[i] que lee gxmtx_ejecutar para esta orden (bit i = m[i]); el
 * resto de las matrices no importa (el modo diferido solo empaqueta estas). Va junto al ejecutor: si cambia uno, el otro. */
unsigned gxmtx_matrices(const GxmtxOrden* o);

/* gancho del modo diferido (B lo define en gxfifo.c; el débil de gxmtx.c ejecuta en el acto) */
void gxmtx_diferir(const GxmtxOrden* o);

#ifdef __cplusplus
}
#endif

#endif
