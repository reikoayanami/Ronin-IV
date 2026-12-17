/* RKO (11/12/26 11:18) — T9.19 (A): «gxmtx_exp»: el expansor de O1 en otro hilo (port/src/gfx/gxmtx_exp.h) frente a inmediato, BYTE A BYTE. Las secuencias de
 * órdenes de test_gxmtx_diferido (todos los casos del ejecutor; matrices normales, diminutas, con NaN y singulares), mezcladas con bytes de GX
 * cualesquiera entre orden y orden (lo que el juego escribe entre carga y carga), y una FIFO de varios «frames» seguidos:
 *   inmediato: gxmtx_emitir en GXMTX_MODO_INMEDIATO, la FIFO del frame tal cual;
 *   expansor:  la FIFO cruda (sin las órdenes) + la cola (off = gx_fifo.len al emitir), ejecutada con gxmtx_exp_ejecutar (al emitir cada una, o todas
 *              al final del frame, como el hilo que va por detrás) y juntada con gxmtx_exp_juntar (la cola en un anillo pequeño, que da la vuelta).
 * NI: cada secuencia con uno (0 o 1), puesto antes de emitir y de ejecutar (el contrato del expansor: no cambia con órdenes pendientes). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/sdk.h"
#include "guest/gxfifo.h"
#include "guest/ppcfp.h"
#include "guestmem.h"
#include "../src/gfx/gxmtx.h"
#include "../src/gfx/gxmtx_exp.h"

#pragma GCC diagnostic ignored "-Wscalar-storage-order"

extern gf32 lbl_8027C168, lbl_8027C16C; /* 0 y 1 de HSD_MtxInverseConcat (RAM de consola) */

static int fallos, comprobadas;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        comprobadas++;                                                                   \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

static uint32_t semilla = 0x2545F491u;
static uint32_t rnd(void) {
    semilla ^= semilla << 13;
    semilla ^= semilla >> 17;
    semilla ^= semilla << 5;
    return semilla;
}
static void mat(gf32* m) {
    int clase = (int)(rnd() % 8); /* 0-3 normal, 4 diminuta, 5 mixta, 6 con NaN, 7 singular */
    for (int i = 0; i < 12; i++) {
        float f = ((float)(rnd() & 0xFFFFF) / 0x80000) - 1.0f;
        if (clase == 4) f *= 3e-20f;
        else if (clase == 5) f *= (rnd() & 1) ? 3e-20f : 4.0f;
        else if (clase == 6 && i == (int)(rnd() % 12)) f = __builtin_nanf("");
        else f *= 4.0f;
        m[i].v = f;
    }
    if (clase == 7) m[8].v = m[9].v = m[10].v = 0.0f;
}

/* una orden al azar de un tipo; las matrices, todas al azar (gxmtx_matrices decide cuáles viajan) */
static void orden(GxmtxOrden* o, int tipo, unsigned bits) {
    memset(o, 0x5A, sizeof *o); /* basura en lo que no se usa: no puede cambiar nada */
    o->tipo = (u8)tipo;
    o->bits = (u16)bits;
    o->pos_id = (rnd() % 10) * 3;
    o->nrm_id = rnd() % 10;
    o->tex_id = 0x1E + (rnd() % 8) * 3;
    o->w = (rnd() % 4 == 0) ? 1.0f : (rnd() % 3 == 0) ? 1.5f : ((float)(rnd() & 0xFFFF) / 0x10000);
    for (int i = 0; i < 3; i++) mat(o->m[i]);
}
static unsigned bits_carga(void) { return rnd() & (GXMTX_B_POS | GXMTX_B_INV | GXMTX_B_NRM | GXMTX_B_TEX | GXMTX_B_CONCAT); }
static unsigned bits_nt(void) { return rnd() & (GXMTX_B_INV | GXMTX_B_NRM | GXMTX_B_TEX); }

/* una secuencia como las del juego; emitir = gxmtx_emitir con un NI al azar (la orden lo copia) */
#define MAXO 64
static GxmtxOrden sec[MAXO];
static int nsec, ni_sec[MAXO];
static void sec_nueva(void) {
    int nodo = 0;
    nsec = 0;
    for (int g = 0; g < 6; g++) {
        int caso = (int)(rnd() % 5);
        if (caso == 0) { /* rígido / forma animada */
            orden(&sec[nsec++], GXMTX_CARGA, bits_carga());
            continue;
        }
        if (!nodo && rnd() % 2) { /* el nodo de la piel compartida (una vez por Setup*) */
            static const unsigned NODOS[3] = {GXMTX_NODO_INV, GXMTX_NODO_INVCAT, GXMTX_NODO_CAT_INV};
            orden(&sec[nsec++], GXMTX_NODO, NODOS[rnd() % 3]);
            nodo = 1;
        }
        if (caso == 1 || caso == 2) { /* envolvente mezclada: INI, SUMA×k, PIEL con ACUM */
            int k = 1 + (int)(rnd() % 4);
            orden(&sec[nsec++], GXMTX_MEZCLA_INI, 0);
            for (int i = 0; i < k; i++) orden(&sec[nsec++], GXMTX_MEZCLA_SUMA, 0);
            orden(&sec[nsec++], GXMTX_PIEL, GXMTX_B_ACUM | (nodo && rnd() % 2 ? GXMTX_B_NODO : 0) | bits_nt());
        } else if (caso == 3) {
            orden(&sec[nsec++], GXMTX_PIEL, GXMTX_B_ENV | (nodo && rnd() % 2 ? GXMTX_B_NODO : 0) | bits_nt());
        } else {
            orden(&sec[nsec++], GXMTX_PIEL, (nodo && rnd() % 2 ? GXMTX_B_NODO : 0) | bits_nt());
        }
    }
    for (int i = 0; i < nsec; i++) ni_sec[i] = (int)(rnd() & 1);
}

#define MASK 63u /* el anillo de la cola: 64 entradas (las secuencias llevan hasta ~30 órdenes por frame) */
static GxmtxExpEnt anillo[MASK + 1];
static uint32_t pub; /* órdenes metidas desde el principio (el índice del anillo da la vuelta) */

int main(void) {
    static uint8_t inm[1 << 16], cruda[1 << 16], junta[1 << 17];
    GxmtxExpSal s;
    uint64_t ordenes = 0, frames = 0, bytes = 0;

    memset(&s, 0, sizeof s);
    if (gmem_init() != 0) {
        fprintf(stderr, "FALLO gmem_init\n");
        return 1;
    }
    lbl_8027C168.v = 0.0f;
    lbl_8027C16C.v = 1.0f;
    gxfifo_modo(GXFIFO_BUFER, NULL);
    for (int it = 0; it < 20000; it++) {
        const int ni = (int)(rnd() & 1), tarde = (int)(rnd() & 1);
        uint32_t basura[MAXO + 1], ni_n, cr_n, i0, k, w;
        int ni0 = PPC_GET_NI();

        sec_nueva();
        for (int i = 0; i <= nsec; i++) basura[i] = (rnd() % 3 == 0) ? 0u : 1u + rnd() % 40u; /* bytes de GX antes de cada orden y al final */
        PPC_SET_NI(ni);
        /* inmediato */
        gxmtx_fijar_modo(GXMTX_MODO_INMEDIATO);
        gxfifo_nuevo_frame();
        {
            uint32_t sem = semilla;
            for (int i = 0; i <= nsec; i++) {
                for (uint32_t b = 0; b < basura[i]; b++) gxfifo_u8((uint8_t)(0x61 + (b * 7 + (uint32_t)i) % 13));
                if (i < nsec) {
                    GxmtxOrden o = sec[i];
                    gxmtx_emitir(&o);
                }
            }
            semilla = sem;
            const uint8_t* q = gxfifo_frame(&ni_n);
            if (ni_n > sizeof inm) abort();
            memcpy(inm, q, ni_n);
        }
        /* expansor: la FIFO cruda sin las órdenes y la cola */
        gxfifo_nuevo_frame();
        i0 = pub, k = 0;
        for (int i = 0; i <= nsec; i++) {
            for (uint32_t b = 0; b < basura[i]; b++) gxfifo_u8((uint8_t)(0x61 + (b * 7 + (uint32_t)i) % 13));
            if (i < nsec) {
                GxmtxExpEnt* e = &anillo[pub & MASK];
                e->off = gx_fifo.len, e->primera = (k == 0), e->o = sec[i], e->o.ni = (u8)PPC_GET_NI();
                pub++, k++;
                if (!tarde) CHECK(gxmtx_exp_ejecutar(&s, e) == 0);
            }
        }
        if (tarde)
            for (uint32_t j = 0; j < k; j++) CHECK(gxmtx_exp_ejecutar(&s, &anillo[(i0 + j) & MASK]) == 0);
        {
            const uint8_t* q = gxfifo_frame(&cr_n);
            memcpy(cruda, q, cr_n);
        }
        CHECK(cr_n + s.len == ni_n);
        w = gxmtx_exp_juntar(junta, cruda, cr_n, &s, anillo, MASK, i0, k);
        CHECK(w == ni_n && memcmp(junta, inm, ni_n) == 0);
        if (w != ni_n || memcmp(junta, inm, ni_n) != 0) {
            uint32_t q = 0;
            while (q < ni_n && q < w && junta[q] == inm[q]) q++;
            fprintf(stderr, "  secuencia %d: %d órdenes, inmediato %u bytes, juntado %u; primer byte distinto %u (NI %d, %s)\n", it, nsec, ni_n, w, q, ni,
                    tarde ? "al final" : "al emitir");
            if (fallos > 5) break;
        }
        PPC_SET_NI(ni0);
        ordenes += (uint64_t)nsec, frames++, bytes += ni_n;
    }
    CHECK(s.ni_distinto == 0 && s.sin_memoria == 0 && s.ordenes == ordenes);
    /* el contador de NI distinto: una orden con el otro NI */
    {
        GxmtxExpEnt e;
        int ni0 = PPC_GET_NI();
        sec_nueva();
        memset(&e, 0, sizeof e);
        e.primera = 1, e.o = sec[0], e.o.ni = (u8)(ni0 ^ 1);
        CHECK(gxmtx_exp_ejecutar(&s, &e) == 0 && s.ni_distinto == 1);
    }
    gxmtx_exp_cerrar(&s);
    printf("gxmtx_exp: %s (%d fallos de %d comprobaciones; %llu frames, %llu órdenes, %llu bytes de FIFO comparados)\n", fallos ? "FALLA" : "bien",
           fallos, comprobadas, (unsigned long long)frames, (unsigned long long)ordenes, (unsigned long long)bytes);
    return fallos ? 1 : 0;
}
