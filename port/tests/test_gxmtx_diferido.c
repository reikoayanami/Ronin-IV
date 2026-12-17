/* RKO (26/11/26 13:45) — T9.3 (B): «gxmtx_diferido»: O1 en modo DIFERIDO de punta a punta, con TODOS los casos del ejecutor (port/src/gfx/gxmtx.h:
 * CARGA con y sin CONCAT y cualquier mezcla de POS/INV/NRM/TEX; NODO de los tres tipos; MEZCLA_INI + MEZCLA_SUMA con pesos < 1, = 1 y > 1; PIEL con
 * ACUM, ENV o rígida, con y sin NODO; NI 0 y 1; matrices normales, diminutas, con NaN y singulares). Cada secuencia (con la forma que tienen en el
 * juego: un registro se escribe antes de leerlo) se emite con gxmtx_emitir dos veces: en inmediato (los bytes de GX de la FIFO) y en diferido
 * (pseudo-órdenes empaquetadas, gxfifo.c) y después gxdec la recorre con gxdec_expansor = gxfifo_expandir: lo que ve gxdec en la FIFO del frame
 * tiene que ser BYTE A BYTE lo de inmediato. En los 75 escenarios de la regresión el juego solo usa parte (build/t93/b/cob: ni ENV, ni NODO, ni
 * CONCAT, ni pesos >= 1, ni NI = 0): esto cubre el resto del empaquetado (gxmtx_matrices) y de la expansión. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/sdk.h"
#include "guest/gxfifo.h"
#include "guest/ppcfp.h"
#include "guestmem.h"
#include "gxdec.h"
#include "../src/gfx/gxmtx.h"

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
static void sec_emitir(void) {
    int ni0 = PPC_GET_NI();
    for (int i = 0; i < nsec; i++) {
        GxmtxOrden o = sec[i];
        PPC_SET_NI(ni_sec[i]);
        gxmtx_emitir(&o);
    }
    PPC_SET_NI(ni0);
}

/* lo que ve gxdec en la FIFO del frame (prof 0), concatenado */
static uint8_t vista_b[1 << 16];
static uint32_t vista_n;
static int ver(void* ud, const GxRegFile* r, const GxCmd* c) {
    (void)ud, (void)r;
    if (c->prof == 0 && c->tipo != GXDEC_FIN_DL) {
        if (vista_n + c->len > sizeof vista_b) abort();
        memcpy(vista_b + vista_n, c->bytes, c->len);
        vista_n += c->len;
    }
    return 0;
}

int main(void) {
    static uint8_t inm[1 << 16], dif[1 << 18];
    static uint8_t ram[64];
    GxMemView m = {ram, sizeof ram};
    GxDec* d = malloc(sizeof *d);
    uint64_t casos[8] = {0}, pseudo = 0, bytes_inm = 0, bytes_dif = 0;

    if (!d || gmem_init() != 0) {
        fprintf(stderr, "FALLO gmem_init\n");
        return 1;
    }
    lbl_8027C168.v = 0.0f;
    lbl_8027C16C.v = 1.0f;
    gxdec_expansor = gxfifo_expandir;
    gxfifo_modo(GXFIFO_BUFER, NULL);
    for (int it = 0; it < 20000; it++) {
        uint32_t ni, nd;
        uint64_t p0;
        sec_nueva();
        for (int i = 0; i < nsec; i++) casos[sec[i].tipo]++;
        gxmtx_fijar_modo(GXMTX_MODO_INMEDIATO);
        gxfifo_nuevo_frame();
        sec_emitir();
        {
            const uint8_t* q = gxfifo_frame(&ni); /* primero la llamada: ni sale de ella */
            if (ni > sizeof inm) abort();
            memcpy(inm, q, ni);
        }
        gxmtx_fijar_modo(GXMTX_MODO_DIFERIDO);
        gxfifo_nuevo_frame();
        p0 = gxfifo_pseudo_escritas();
        sec_emitir();
        {
            const uint8_t* q = gxfifo_frame(&nd);
            if (nd > sizeof dif) abort();
            memcpy(dif, q, nd);
        }
        CHECK(gxfifo_pseudo_escritas() - p0 == (uint64_t)nsec);
        CHECK(nd > 0 && dif[0] == GXFIFO_PSEUDO_OP);
        pseudo += (uint64_t)nsec, bytes_inm += ni, bytes_dif += nd;
        /* la FIFO cruda de diferido no lleva ni un byte de GX: solo pseudo-órdenes */
        {
            uint32_t q = 0, k = 0;
            while (q + 4 <= nd && dif[q] == GXFIFO_PSEUDO_OP) q += 4u + ((uint32_t)dif[q + 2] << 8 | dif[q + 3]), k++;
            CHECK(q == nd && k == (uint32_t)nsec);
        }
        gxdec_iniciar(d, &m);
        vista_n = 0;
        CHECK(gxdec_run(d, dif, nd, ver, NULL) == GXDEC_OK);
        CHECK(vista_n == ni && memcmp(vista_b, inm, ni) == 0);
        if (vista_n != ni || memcmp(vista_b, inm, ni) != 0) {
            uint32_t q = 0;
            while (q < ni && q < vista_n && vista_b[q] == inm[q]) q++;
            fprintf(stderr, "  secuencia %d: %d órdenes, inmediato %u bytes, expandido %u; primer byte distinto %u:", it, nsec, ni, vista_n, q);
            for (uint32_t i = q > 8 ? q - 8 : 0; i < q + 8 && i < ni; i++) fprintf(stderr, " %02x/%02x", inm[i], vista_b[i]);
            fputc('\n', stderr);
            for (int i = 0; i < nsec; i++) fprintf(stderr, "    orden %d: tipo %d bits %03x ni %d\n", i, sec[i].tipo, sec[i].bits, ni_sec[i]);
            if (fallos > 5) break;
        }
    }
    /* en descartar, diferido no escribe ni ejecuta: solo cuenta los bytes */
    {
        uint64_t t0 = gx_fifo.total, e0 = gxfifo_pseudo_expandidas();
        uint32_t n;
        gxfifo_modo(GXFIFO_DESCARTAR, NULL);
        sec_nueva();
        sec_emitir();
        CHECK(gx_fifo.total > t0 && gxfifo_pseudo_expandidas() == e0);
        gxfifo_frame(&n);
        CHECK(n == 0);
    }
    gxmtx_fijar_modo(GXMTX_MODO_INMEDIATO);
    gxdec_expansor = NULL;
    free(d);
    printf("gxmtx_diferido: %s (%d fallos de %d comprobaciones; órdenes CARGA %llu NODO %llu INI %llu SUMA %llu PIEL %llu; %llu pseudo-órdenes, "
           "FIFO cruda %.2f× la de inmediato)\n", fallos ? "FALLA" : "bien", fallos, comprobadas, (unsigned long long)casos[1],
           (unsigned long long)casos[2], (unsigned long long)casos[3], (unsigned long long)casos[4], (unsigned long long)casos[5],
           (unsigned long long)pseudo, bytes_inm ? (double)bytes_dif / (double)bytes_inm : 0.0);
    return fallos ? 1 : 0;
}
