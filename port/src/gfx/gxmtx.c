/* RKO (26/11/26 12:59) — T9.3 (A): órdenes de matriz solo-GX y su ejecutor exacto (contrato en gxmtx.h; ADR 008, O1).
 * El ejecutor repite, llamada a llamada, lo que hacía la rama C del port de pobj3.c / displayfunc2.c antes de O1: las
 * mismas funciones (PSMTX* de port/src/os/mtx.c, HSD_Mtx* de src/sysdolphin/baselib), con los mismos argumentos y los
 * mismos alias (la tmp8 = «cat», la tmp38 = el ACUMULADOR, la tmp68 = el NODO), y las mismas GXLoad*MtxImm en el mismo
 * orden: en modo inmediato la FIFO no cambia ni un byte. C portable: nada de NEON ni de hilos (T9.6/T9.13). */
#include <stdlib.h>
#include <string.h>

#include "game/sdk.h"
#include "guest/ppcfp.h"
#include "gxmtx.h"

/* las matrices son gf32[12] (big-endian, como en la RAM de consola) y se pasan como f32* a funciones que las leen en
 * big-endian (como en pobj3.c) */
#pragma GCC diagnostic ignored "-Wscalar-storage-order"

void GXLoadNrmMtxImm(void* mtx, u32 id);
void GXLoadTexMtxImm(void* mtx, u32 id, s32 type);
u32 PSMTXInvXpose(const f32* src, f32* dst);
u32 PSMTXInverse(const f32* src, f32* inv);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void HSD_MtxScaledAdd(void* src, void* add, void* dst, f32 scale);
u32 HSD_MtxInverseConcat(const f32* inv, const f32* src, f32* dest);

#define F(p) ((f32*)(void*)(p))
#define CF(p) ((const f32*)(const void*)(p))

/* los dos registros del ejecutor (estado del lado de GX) */
static gf32 gxmtx_acum[12]; /* tmp38 de SetupSharedVtxModelMtx */
static gf32 gxmtx_nodo[12]; /* tmp68: la matriz de _HSD_mkEnvelopeModelNodeMtx */

static int gxmtx_modo_v = -1;

int gxmtx_modo(void) {
    if (gxmtx_modo_v < 0) {
        const char* v = getenv("SCON4_O1");

        gxmtx_modo_v = (v != NULL && strcmp(v, "diferido") == 0) ? GXMTX_MODO_DIFERIDO : GXMTX_MODO_INMEDIATO;
    }
    return gxmtx_modo_v;
}

void gxmtx_fijar_modo(int modo) { gxmtx_modo_v = modo; }

/* el modo diferido lo pone B (pseudo-orden en la FIFO, gxfifo.c); sin él, ejecutar en el acto */
__attribute__((weak)) void gxmtx_diferir(const GxmtxOrden* o) { gxmtx_ejecutar(o); }

void gxmtx_emitir(GxmtxOrden* o) {
    o->ni = (u8)PPC_GET_NI();
    if (gxmtx_modo() == GXMTX_MODO_DIFERIDO) {
        gxmtx_diferir(o);
    } else {
        gxmtx_ejecutar(o);
    }
}

/* lo que hacía pobj_load_nrm_tex con la matriz ya cargada: T = InvXpose(M) o copia si no es invertible (T es la tmp
 * del llamador: tmp68 en los rígidos, tmp38 = ACUMULADOR en la piel) y las cargas de normal y de textura */
static void gxmtx_nrm_tex(const GxmtxOrden* o, const gf32* m, gf32* t) {
    if (!(o->bits & GXMTX_B_INV)) return;
    if (PSMTXInvXpose(CF(m), F(t)) == 0) PSMTXCopy(CF(m), F(t));
    if (o->bits & GXMTX_B_NRM) GXLoadNrmMtxImm(t, o->nrm_id);
    if (o->bits & GXMTX_B_TEX) GXLoadTexMtxImm(t, o->tex_id, 0);
}

static void gxmtx_ejecutar_ni(const GxmtxOrden* o) {
    gf32 cat[12]; /* tmp8 */
    gf32 t[12];   /* tmp68 de SetupRigidModelMtx / tmp de SetupEnvelopeModelMtx */
    const gf32* x;
    u32 inv;
    int k;

    switch (o->tipo) {
    case GXMTX_CARGA:
        x = o->m[0];
        if (o->bits & GXMTX_B_CONCAT) {
            PSMTXConcat(CF(o->m[0]), CF(o->m[1]), F(cat));
            x = cat;
        }
        if (o->bits & GXMTX_B_POS) GXLoadPosMtxImm((f32(*)[4])(void*)x, o->pos_id);
        gxmtx_nrm_tex(o, x, t);
        break;
    case GXMTX_NODO:
        /* PSMTXInverse / HSD_MtxInverseConcat no escriben si no es invertible: antes la tmp68 quedaba sin inicializar
         * (pila del host: indeterminada, solo iba a GX); aquí, a cero, para que el resultado sea determinista. Caso sin
         * datos reales (envelopemtx singular) y fuera del estado de la consola. */
        switch (o->bits & GXMTX_NODO_MASK) {
        case GXMTX_NODO_INV:
            inv = PSMTXInverse(CF(o->m[0]), F(gxmtx_nodo));
            break;
        case GXMTX_NODO_INVCAT:
            inv = HSD_MtxInverseConcat(CF(o->m[0]), CF(o->m[1]), F(gxmtx_nodo));
            break;
        case GXMTX_NODO_CAT_INV: {
            gf32 tmp[12];

            PSMTXConcat(CF(o->m[0]), CF(o->m[1]), F(tmp));
            inv = HSD_MtxInverseConcat(CF(tmp), CF(o->m[2]), F(gxmtx_nodo));
            break;
        }
        default:
            abort();
        }
        if (inv == 0) memset(gxmtx_nodo, 0, sizeof gxmtx_nodo);
        break;
    case GXMTX_MEZCLA_INI:
        for (k = 0; k < 12; k++) gxmtx_acum[k].v = o->m[0][0].v;
        break;
    case GXMTX_MEZCLA_SUMA:
        PSMTXConcat(CF(o->m[0]), CF(o->m[1]), F(cat));
        HSD_MtxScaledAdd(cat, gxmtx_acum, gxmtx_acum, o->w);
        break;
    case GXMTX_PIEL:
        if (o->bits & GXMTX_B_ACUM) {
            x = gxmtx_acum;
        } else if (o->bits & GXMTX_B_ENV) {
            PSMTXConcat(CF(o->m[0]), CF(o->m[1]), F(gxmtx_acum));
            x = gxmtx_acum;
        } else {
            x = o->m[0];
        }
        if (o->bits & GXMTX_B_NODO) {
            PSMTXConcat(CF(x), CF(gxmtx_nodo), F(gxmtx_acum)); /* x es el ACUMULADOR: Concat lee todo antes de escribir */
            x = gxmtx_acum;
        }
        PSMTXConcat(CF(o->m[2]), CF(x), F(cat));
        GXLoadPosMtxImm((f32(*)[4])(void*)cat, o->pos_id);
        gxmtx_nrm_tex(o, cat, gxmtx_acum);
        break;
    default:
        abort();
    }
}

/* RKO (26/11/26 13:11) — T9.3 (A): las matrices que lee gxmtx_ejecutar_ni, caso a caso (gxmtx.h) */
unsigned gxmtx_matrices(const GxmtxOrden* o) {
    switch (o->tipo) {
    case GXMTX_CARGA:
        return (o->bits & GXMTX_B_CONCAT) ? 3u : 1u;
    case GXMTX_NODO:
        switch (o->bits & GXMTX_NODO_MASK) {
        case GXMTX_NODO_INV: return 1u;
        case GXMTX_NODO_INVCAT: return 3u;
        default: return 7u;
        }
    case GXMTX_MEZCLA_INI:
        return 1u; /* solo m[0][0] */
    case GXMTX_MEZCLA_SUMA:
        return 3u;
    case GXMTX_PIEL:
        if (o->bits & GXMTX_B_ACUM) return 4u;
        return (o->bits & GXMTX_B_ENV) ? 7u : 5u;
    default:
        return 7u;
    }
}

void gxmtx_ejecutar(const GxmtxOrden* o) {
    int ni0 = PPC_GET_NI();

    if (o->ni == ni0) {
        gxmtx_ejecutar_ni(o);
    } else {
        PPC_SET_NI(o->ni);
        gxmtx_ejecutar_ni(o);
        PPC_SET_NI(ni0);
    }
}
