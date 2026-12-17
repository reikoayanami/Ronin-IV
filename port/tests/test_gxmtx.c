/* RKO (26/11/26 13:02) — T9.3 (A): «gxmtx»: el ejecutor de órdenes de matriz solo-GX (port/src/gfx/gxmtx.{h,c}, O1 de la
 * ADR 008) frente al camino de antes de O1, copiado aquí literal de la rama C de src/game/pobj3.c (pobj_load_nrm_tex,
 * SetupRigidModelMtx, SetupSharedVtxModelMtx, SetupEnvelopeModelMtx) y de _HSD_mkEnvelopeModelNodeMtx
 * (src/game/displayfunc2.c): los mismos bytes en la FIFO (modo búfer) para cada tipo de orden, con matrices aleatorias
 * normales, diminutas (resultados subnormales: NI cambia los bits), con NaN y singulares (InvXpose no invertible → copia;
 * nodo no invertible), con NI = 0 y 1, con el NI de la orden distinto del actual (se pone y se deja como estaba), y
 * gxmtx_emitir en modo inmediato (captura el NI y ejecuta). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/sdk.h"
#include "guest/gxfifo.h"
#include "guest/ppcfp.h"
#include "guestmem.h"
#include "../src/gfx/gxmtx.h"

#pragma GCC diagnostic ignored "-Wscalar-storage-order"

void GXLoadNrmMtxImm(void* mtx, u32 id);
void GXLoadTexMtxImm(void* mtx, u32 id, s32 type);
u32 PSMTXInvXpose(const f32* src, f32* dst);
u32 PSMTXInverse(const f32* src, f32* inv);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void HSD_MtxScaledAdd(void* src, void* add, void* dst, f32 scale);
u32 HSD_MtxInverseConcat(const f32* inv, const f32* src, f32* dest);
extern gf32 lbl_8027C168, lbl_8027C16C; /* 0 y 1 de HSD_MtxInverseConcat (RAM de consola) */

#define F(p) ((f32*)(void*)(p))

static int fallos, comprobadas;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        comprobadas++;                                                                   \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

/* ------------------------------------------------------------------ datos ---- */
static uint32_t semilla = 0x9E3779B9u;
static uint32_t rnd(void) {
    semilla ^= semilla << 13;
    semilla ^= semilla >> 17;
    semilla ^= semilla << 5;
    return semilla;
}
enum { MAT_NORMAL, MAT_DIMINUTA, MAT_MIXTA, MAT_NAN, MAT_SINGULAR, MAT_CERO };
static void mat(gf32* m, int clase) {
    for (int i = 0; i < 12; i++) {
        float f = ((float)(rnd() & 0xFFFFF) / 0x80000) - 1.0f; /* [-1, 1) */

        switch (clase) {
        case MAT_DIMINUTA: f *= 3e-20f; break;                     /* productos ≈ 1e-40: subnormales en simple */
        case MAT_MIXTA: f *= (rnd() & 1) ? 3e-20f : 4.0f; break;
        case MAT_NAN: if (i == (int)(rnd() % 12)) f = __builtin_nanf(""); break;
        case MAT_CERO: f = 0.0f; break;
        default: f *= 4.0f; break;
        }
        m[i].v = f;
    }
    if (clase == MAT_SINGULAR) { /* fila 2 de la 3×3 a cero: det = 0 exacto (con fila 2 = fila 0 el redondeo deja det ≠ 0) */
        m[8].v = 0.0f;
        m[9].v = 0.0f;
        m[10].v = 0.0f;
    }
}

/* ---------------------------------------------------- la FIFO de cada camino ---- */
static uint8_t ref_b[4096], eje_b[4096];
static uint32_t ref_n, eje_n;
static void fifo_empezar(void) { gxfifo_nuevo_frame(); }
static void fifo_guardar(uint8_t* b, uint32_t* n) {
    uint32_t len;
    const uint8_t* p = gxfifo_frame(&len);

    if (len > sizeof ref_b) abort();
    memcpy(b, p, len);
    *n = len;
}
static int fifo_igual(void) { return ref_n == eje_n && memcmp(ref_b, eje_b, ref_n) == 0; }

/* -------------------------------------- el camino de antes de O1 (pobj3.c literal) ---- */
/* pobj_load_nrm_tex con la iluminación como booleano y tex_id ya resuelto */
static void viejo_nrm_tex(void* mtx, gf32* tmp, int luz, u32 needs, u32 nrm_id, u32 tex_id) {
    if (PSMTXInvXpose(mtx, F(tmp)) == 0) PSMTXCopy(mtx, F(tmp));
    if (luz) GXLoadNrmMtxImm(tmp, nrm_id);
    if (needs & 6) GXLoadTexMtxImm(tmp, tex_id, 0);
}
/* SetupRigidModelMtx sin las marcas: las dos cargas */
static void viejo_rigido(gf32* mtx, gf32* vmtx, gf32* jm, int luz, u32 needs) {
    gf32 tmp8[12], tmp38[12], tmp68[12];

    GXLoadPosMtxImm((f32(*)[4])(void*)mtx, 0);
    if (needs & 1) viejo_nrm_tex(mtx, tmp68, luz, needs, 0, 0x1E);
    PSMTXConcat(F(vmtx), F(jm), F(tmp8));
    GXLoadPosMtxImm((f32(*)[4])(void*)tmp8, 3);
    if (needs & 1) viejo_nrm_tex(tmp8, tmp38, luz, needs, 3, 0x21);
}
/* _HSD_mkEnvelopeModelNodeMtx sin la subida (caso: 1 inversa, 2 inversa·concat, 3 concat y luego inversa·concat) */
static void viejo_nodo(int caso, gf32* a, gf32* b, gf32* c, gf32* mtx) {
    if (caso == 1) {
        PSMTXInverse(F(a), F(mtx));
    } else if (caso == 2) {
        HSD_MtxInverseConcat(F(a), F(b), F(mtx));
    } else {
        gf32 tmp[12];

        PSMTXConcat(F(a), F(b), F(tmp));
        HSD_MtxInverseConcat(F(tmp), F(c), F(mtx));
    }
}
/* un elemento de SetupSharedVtxModelMtx: nenv = 0 → peso ≥ 1 (jm[0], envm[0]); si no, la mezcla de nenv */
static void viejo_piel(gf32* vmtx, gf32 (*jm)[12], gf32 (*envm)[12], f32* w, int nenv, gf32* node_mtx, int luz,
                       u32 needs, u32 pnmtx, u32 tex_id) {
    gf32 tmp8[12], tmp38[12];
    gf32* m;

    if (nenv == 0) {
        if (node_mtx != NULL) {
            PSMTXConcat(F(jm[0]), F(envm[0]), F(tmp38));
            m = tmp38;
        } else {
            m = jm[0];
        }
    } else {
        for (int k = 0; k < 12; k++) tmp38[k].v = lbl_8027C168.v;
        for (int e = 0; e < nenv; e++) {
            PSMTXConcat(F(jm[e]), F(envm[e]), F(tmp8));
            HSD_MtxScaledAdd(tmp8, tmp38, tmp38, w[e]);
        }
        m = tmp38;
    }
    if (node_mtx != NULL) PSMTXConcat(F(m), F(node_mtx), F(tmp38));
    PSMTXConcat(F(vmtx), F(m), F(tmp8));
    GXLoadPosMtxImm((f32(*)[4])(void*)tmp8, pnmtx);
    if (needs & 1) viejo_nrm_tex(tmp8, tmp38, luz, needs, pnmtx, tex_id);
}

/* ------------------------------------------- las órdenes (como las emite pobj3.c) ---- */
static void orden(GxmtxOrden* o, u32 tipo, int ni) {
    memset(o, 0, sizeof *o);
    o->tipo = (u8)tipo;
    o->ni = (u8)ni;
}
static void orden_nrm_tex(GxmtxOrden* o, int luz, u32 needs, u32 nrm_id, u32 tex_id) {
    if (luz) o->bits |= GXMTX_B_NRM, o->nrm_id = nrm_id;
    if (needs & 6) o->bits |= GXMTX_B_TEX, o->tex_id = tex_id;
    if (o->bits & (GXMTX_B_NRM | GXMTX_B_TEX)) o->bits |= GXMTX_B_INV;
}
static void nuevo_rigido(gf32* mtx, gf32* vmtx, gf32* jm, int luz, u32 needs, int ni) {
    GxmtxOrden o;

    orden(&o, GXMTX_CARGA, ni);
    o.bits = GXMTX_B_POS;
    gxmtx_copiar(o.m[0], mtx);
    if (needs & 1) orden_nrm_tex(&o, luz, needs, 0, 0x1E);
    gxmtx_ejecutar(&o);
    orden(&o, GXMTX_CARGA, ni);
    o.bits = GXMTX_B_POS | GXMTX_B_CONCAT;
    o.pos_id = 3;
    gxmtx_copiar(o.m[0], vmtx);
    gxmtx_copiar(o.m[1], jm);
    if (needs & 1) orden_nrm_tex(&o, luz, needs, 3, 0x21);
    gxmtx_ejecutar(&o);
}
static void nuevo_nodo(int caso, gf32* a, gf32* b, gf32* c, int ni) {
    GxmtxOrden o;

    orden(&o, GXMTX_NODO, ni);
    o.bits = caso == 1 ? GXMTX_NODO_INV : caso == 2 ? GXMTX_NODO_INVCAT : GXMTX_NODO_CAT_INV;
    gxmtx_copiar(o.m[0], a);
    if (caso >= 2) gxmtx_copiar(o.m[1], b);
    if (caso == 3) gxmtx_copiar(o.m[2], c);
    gxmtx_ejecutar(&o);
}
static void nuevo_piel(gf32* vmtx, gf32 (*jm)[12], gf32 (*envm)[12], f32* w, int nenv, int nodo, int luz, u32 needs,
                       u32 pnmtx, u32 tex_id, int ni) {
    GxmtxOrden o, s;

    orden(&o, GXMTX_PIEL, ni);
    o.pos_id = pnmtx;
    if (nenv == 0) {
        gxmtx_copiar(o.m[0], jm[0]);
        if (nodo) o.bits |= GXMTX_B_ENV, gxmtx_copiar(o.m[1], envm[0]);
    } else {
        orden(&s, GXMTX_MEZCLA_INI, ni);
        memcpy(&s.m[0][0], &lbl_8027C168, 4);
        gxmtx_ejecutar(&s);
        for (int e = 0; e < nenv; e++) {
            orden(&s, GXMTX_MEZCLA_SUMA, ni);
            gxmtx_copiar(s.m[0], jm[e]);
            gxmtx_copiar(s.m[1], envm[e]);
            s.w = w[e];
            gxmtx_ejecutar(&s);
        }
        o.bits |= GXMTX_B_ACUM;
    }
    if (nodo) o.bits |= GXMTX_B_NODO;
    gxmtx_copiar(o.m[2], vmtx);
    if (needs & 1) orden_nrm_tex(&o, luz, needs, pnmtx, tex_id);
    gxmtx_ejecutar(&o);
}

/* --------------------------------------------------------------- pruebas ---- */
static const u32 NEEDS[] = {1, 3, 5, 7}; /* needs & 1 siempre (si no, no se llama a nrm_tex) */
static int nni_distintos;               /* casos en que NI cambia los bytes (para que la prueba de NI no sea vacía) */

/* corre el camino viejo con NI = ni_ref y el nuevo con el NI actual = ni_act y la orden con ni_ref */
#define COMPARAR(ni_ref, ni_act, VIEJO, NUEVO)            \
    do {                                                  \
        PPC_SET_NI(ni_ref);                               \
        fifo_empezar();                                   \
        VIEJO;                                            \
        fifo_guardar(ref_b, &ref_n);                      \
        PPC_SET_NI(ni_act);                               \
        fifo_empezar();                                   \
        NUEVO;                                            \
        fifo_guardar(eje_b, &eje_n);                      \
        CHECK(PPC_GET_NI() == (ni_act));                  \
        CHECK(fifo_igual());                              \
    } while (0)

static void prueba_rigido(int clase) {
    gf32 mtx[12], vmtx[12], jm[12];

    mat(mtx, clase);
    mat(vmtx, clase == MAT_SINGULAR ? MAT_NORMAL : clase);
    mat(jm, clase);
    for (int ni = 0; ni < 2; ni++)
        for (int act = 0; act < 2; act++)
            for (unsigned k = 0; k < 4; k++)
                for (int luz = 0; luz < 2; luz++)
                    COMPARAR(ni, act, viejo_rigido(mtx, vmtx, jm, luz, NEEDS[k]),
                             nuevo_rigido(mtx, vmtx, jm, luz, NEEDS[k], ni));
    /* needs sin el bit 1 (Rigid con solo la marca de la JObj): sin normales ni textura */
    COMPARAR(1, 1, viejo_rigido(mtx, vmtx, jm, 1, 0), nuevo_rigido(mtx, vmtx, jm, 1, 0, 1));
}

static void prueba_piel(int clase, int nenv, int caso_nodo) {
    gf32 vmtx[12], jm[4][12], envm[4][12], na[12], nb[12], nc[12], nodo_viejo[12];
    f32 w[4];
    int n = nenv == 0 ? 1 : nenv;

    mat(vmtx, clase == MAT_SINGULAR ? MAT_NORMAL : clase);
    for (int e = 0; e < n; e++) {
        mat(jm[e], clase);
        mat(envm[e], clase == MAT_SINGULAR ? MAT_NORMAL : clase);
        w[e] = (float)(rnd() % 1000) / 1000.0f;
    }
    mat(na, clase);
    mat(nb, clase);
    mat(nc, clase);
    for (int ni = 0; ni < 2; ni++)
        for (int act = 0; act < 2; act++)
            for (unsigned k = 0; k < 4; k++)
                for (int luz = 0; luz < 2; luz++) {
                    /* el nodo: el viejo lo calcula en una temporal (sin inicializar si no es invertible; aquí, a cero
                     * como el ejecutor); el nuevo, en el registro NODO del ejecutor */
                    if (caso_nodo) {
                        memset(nodo_viejo, 0, sizeof nodo_viejo); /* «no invertible»: el ejecutor deja el nodo a cero */
                        PPC_SET_NI(ni);
                        viejo_nodo(caso_nodo, na, nb, nc, nodo_viejo);
                    }
                    COMPARAR(ni, act,
                             viejo_piel(vmtx, jm, envm, w, nenv, caso_nodo ? nodo_viejo : NULL, luz, NEEDS[k], 6, 0x21),
                             do {
                                 if (caso_nodo) nuevo_nodo(caso_nodo, na, nb, nc, ni);
                                 nuevo_piel(vmtx, jm, envm, w, nenv, caso_nodo != 0, luz, NEEDS[k], 6, 0x21, ni);
                             } while (0));
                }
}

int main(void) {
    gxmtx_fijar_modo(GXMTX_MODO_INMEDIATO);
    if (gmem_init() != 0) {
        fprintf(stderr, "FALLO gmem_init\n");
        return 1;
    }
    lbl_8027C168.v = 0.0f;
    lbl_8027C16C.v = 1.0f;
    gxfifo_modo(GXFIFO_BUFER, NULL);
    CHECK(sizeof(GxmtxOrden) == 0xA8);

    /* las clases de matrices cubren lo que importa */
    {
        gf32 s[12], t[12];

        mat(s, MAT_SINGULAR);
        CHECK(PSMTXInvXpose(F(s), F(t)) == 0); /* «no invertible» → copia */
        mat(s, MAT_CERO);
        CHECK(HSD_MtxInverseConcat(F(s), F(s), F(t)) == 0);
        CHECK(PSMTXInverse(F(s), F(t)) == 0);
    }
    for (int r = 0; r < 40; r++) {
        for (int clase = MAT_NORMAL; clase <= MAT_SINGULAR; clase++) {
            prueba_rigido(clase);
            for (int nenv = 0; nenv <= 3; nenv++)
                for (int caso = 0; caso <= 3; caso++) prueba_piel(clase, nenv, caso);
        }
    }
    /* NI no es una prueba vacía: con matrices diminutas, NI = 0 y NI = 1 dan bytes distintos en el camino viejo */
    for (int r = 0; r < 20; r++) {
        gf32 mtx[12], vmtx[12], jm[12];

        mat(mtx, MAT_DIMINUTA);
        mat(vmtx, MAT_MIXTA);
        mat(jm, MAT_MIXTA);
        PPC_SET_NI(0);
        fifo_empezar();
        viejo_rigido(mtx, vmtx, jm, 1, 7);
        fifo_guardar(ref_b, &ref_n);
        PPC_SET_NI(1);
        fifo_empezar();
        viejo_rigido(mtx, vmtx, jm, 1, 7);
        fifo_guardar(eje_b, &eje_n);
        if (!fifo_igual()) nni_distintos++;
    }
    CHECK(nni_distintos > 0);

    /* gxmtx_emitir en modo inmediato: captura el NI del momento y ejecuta */
    for (int ni = 0; ni < 2; ni++) {
        gf32 mtx[12], vmtx[12], jm[12];
        GxmtxOrden o;

        mat(mtx, MAT_MIXTA);
        mat(vmtx, MAT_DIMINUTA);
        mat(jm, MAT_MIXTA);
        PPC_SET_NI(ni);
        fifo_empezar();
        viejo_rigido(mtx, vmtx, jm, 1, 7);
        fifo_guardar(ref_b, &ref_n);
        fifo_empezar();
        orden(&o, GXMTX_CARGA, !ni); /* emitir lo sobrescribe con el NI actual */
        o.bits = GXMTX_B_POS | GXMTX_B_INV | GXMTX_B_NRM | GXMTX_B_TEX;
        o.nrm_id = 0;
        o.tex_id = 0x1E;
        gxmtx_copiar(o.m[0], mtx);
        gxmtx_emitir(&o);
        CHECK(o.ni == ni);
        orden(&o, GXMTX_CARGA, !ni);
        o.bits = GXMTX_B_POS | GXMTX_B_CONCAT | GXMTX_B_INV | GXMTX_B_NRM | GXMTX_B_TEX;
        o.pos_id = 3;
        o.nrm_id = 3;
        o.tex_id = 0x21;
        gxmtx_copiar(o.m[0], vmtx);
        gxmtx_copiar(o.m[1], jm);
        gxmtx_emitir(&o);
        fifo_guardar(eje_b, &eje_n);
        CHECK(fifo_igual());
        CHECK(PPC_GET_NI() == ni);
    }

    /* gxmtx_matrices: las m[i] que no lista no cambian nada (el modo diferido solo empaqueta las que lista) */
    for (int r = 0; r < 2000; r++) {
        static const u16 BITS_PIEL[] = {0, GXMTX_B_ACUM, GXMTX_B_ENV, GXMTX_B_ACUM | GXMTX_B_NODO, GXMTX_B_ENV | GXMTX_B_NODO};
        static const u16 BITS_NODO[] = {GXMTX_NODO_INV, GXMTX_NODO_INVCAT, GXMTX_NODO_CAT_INV};
        GxmtxOrden o, b;
        unsigned msk;
        u32 t = 1 + rnd() % 5;

        orden(&o, t, (int)(rnd() & 1));
        for (int i = 0; i < 3; i++) mat(o.m[i], MAT_MIXTA);
        o.w = 0.25f;
        o.pos_id = 6;
        o.nrm_id = 6;
        o.tex_id = 0x24;
        if (t == GXMTX_CARGA) o.bits = (u16)((rnd() & 1 ? GXMTX_B_CONCAT : 0) | GXMTX_B_POS);
        if (t == GXMTX_NODO) o.bits = BITS_NODO[rnd() % 3];
        if (t == GXMTX_PIEL) o.bits = BITS_PIEL[rnd() % 5];
        if (t == GXMTX_CARGA || t == GXMTX_PIEL) o.bits |= GXMTX_B_INV | GXMTX_B_NRM | GXMTX_B_TEX;
        msk = gxmtx_matrices(&o);
        b = o;
        for (int i = 0; i < 3; i++)
            if (!(msk & (1u << i))) mat(b.m[i], MAT_NAN), b.m[i][0].v = __builtin_nanf(""), b.m[i][5].v = -1e30f;
        if (t == GXMTX_MEZCLA_INI)
            for (int k = 1; k < 12; k++) b.m[0][k].v = __builtin_nanf("");
        /* mismo estado de los registros antes de cada camino: NODO y ACUMULADOR fijados con órdenes */
        for (int camino = 0; camino < 2; camino++) {
            GxmtxOrden z;

            orden(&z, GXMTX_NODO, 1);
            z.bits = GXMTX_NODO_INV;
            memcpy(z.m[0], o.m[2], sizeof z.m[0]);
            gxmtx_ejecutar(&z);
            orden(&z, GXMTX_MEZCLA_INI, 1);
            z.m[0][0].v = 0.5f;
            gxmtx_ejecutar(&z);
            fifo_empezar();
            gxmtx_ejecutar(camino == 0 ? &o : &b);
            if (camino == 0) fifo_guardar(ref_b, &ref_n);
            else fifo_guardar(eje_b, &eje_n);
        }
        CHECK(fifo_igual());
        if (t == GXMTX_NODO || t == GXMTX_MEZCLA_INI || t == GXMTX_MEZCLA_SUMA) { /* sin FIFO: comparar con una PIEL que lee el registro */
            GxmtxOrden q;

            for (int camino = 0; camino < 2; camino++) {
                GxmtxOrden z;

                orden(&z, GXMTX_NODO, 1);
                z.bits = GXMTX_NODO_INV;
                memcpy(z.m[0], o.m[2], sizeof z.m[0]);
                gxmtx_ejecutar(&z);
                orden(&z, GXMTX_MEZCLA_INI, 1);
                z.m[0][0].v = 0.5f;
                gxmtx_ejecutar(&z);
                gxmtx_ejecutar(camino == 0 ? &o : &b);
                orden(&q, GXMTX_PIEL, 1);
                q.bits = (u16)(t == GXMTX_NODO ? GXMTX_B_ACUM | GXMTX_B_NODO : GXMTX_B_ACUM);
                q.pos_id = 9;
                memcpy(q.m[2], o.m[1], sizeof q.m[2]);
                fifo_empezar();
                gxmtx_ejecutar(&q);
                if (camino == 0) fifo_guardar(ref_b, &ref_n);
                else fifo_guardar(eje_b, &eje_n);
            }
            CHECK(fifo_igual());
        }
    }

    printf("gxmtx: %d comprobaciones, %d fallos (NI cambia los bytes en %d/20 casos diminutos)\n", comprobadas, fallos,
           nni_distintos);
    return fallos != 0;
}
