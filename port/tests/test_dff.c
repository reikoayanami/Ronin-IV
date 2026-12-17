/* RKO (23/10/26 18:29) — T7.6: pruebas del lector de .dff y del reproductor (port/src/gfx/dff.h). Un escritor de .dff sintéticos
 * con la misma estructura que el de Dolphin (FifoDataFile::Save: cabecera, lista de frames, BP, CP, XF, regs de XF, TMEM y, por
 * frame, su FIFO, la lista de actualizaciones y sus datos), en los dos órdenes de bytes y en las versiones 1-6; leer y comprobar
 * cada campo; ficheros cortados (todas las longitudes en uno pequeño), firma mala, versiones desconocidas, Wii, MEM1 distinta y
 * desplazamientos fuera del fichero → error limpio; el reproductor (trozos en las posiciones de las actualizaciones, la RAM
 * que ve cada orden, saltos de frame, actualizaciones fuera de MEM1 o tras el fin); el estado inicial como FIFO frente al
 * registro grabado (con las TLUT de la TMEM y el borrado del EFB); y un fuzz determinista de mutaciones (también con ASan+UBSan:
 * dff_leer copia el fichero a un búfer justo). Los .dff del usuario (build/t76/) NO entran aquí: tests/dff_info.c. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dff.h"
#include "gxdec.h"

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

static uint32_t semilla = 0x12345678u;
static uint32_t azar(void) {
    semilla ^= semilla << 13;
    semilla ^= semilla >> 17;
    semilla ^= semilla << 5;
    return semilla;
}

/* ---- escritor de .dff (como FifoDataFile::Save) ---- */
typedef struct Buf {
    uint8_t* b;
    size_t n, cap;
} Buf;
static void reservar(Buf* o, size_t n) {
    if (o->n + n > o->cap) {
        o->cap = (o->n + n) * 2u + 4096u;
        o->b = (uint8_t*)realloc(o->b, o->cap);
        if (o->b == NULL) abort();
    }
}
static void poner(Buf* o, const void* p, size_t n) {
    reservar(o, n);
    if (n) memcpy(o->b + o->n, p, n);
    o->n += n;
}
static void relleno(Buf* o, size_t n) {
    reservar(o, n);
    memset(o->b + o->n, 0, n);
    o->n += n;
}
static void p32(uint8_t* p, int le, uint32_t v) {
    int i;
    for (i = 0; i < 4; i++) p[le ? i : 3 - i] = (uint8_t)(v >> (8 * i));
}
static void p64(uint8_t* p, int le, uint64_t v) {
    p32(p + (le ? 0 : 4), le, (uint32_t)v);
    p32(p + (le ? 4 : 0), le, (uint32_t)(v >> 32));
}
static void w32s(Buf* o, int le, const uint32_t* v, uint32_t n) {
    uint32_t i;
    reservar(o, 4u * (size_t)n);
    for (i = 0; i < n; i++) p32(o->b + o->n + 4u * i, le, v[i]);
    o->n += 4u * (size_t)n;
}

typedef struct ActS {
    uint32_t pos, dir, tam;
    uint8_t tipo;
    const uint8_t* datos;
} ActS;
typedef struct FrameS {
    const uint8_t* fifo;
    uint32_t tam, ini, fin, n;
    const ActS* act;
} FrameS;
typedef struct Sint {
    int le;
    uint32_t version, version_min, banderas, mem1, mem2;
    char juego[8];
    uint32_t bp_n, cp_n, xf_n, xf_reg_n; /* cuentas que se escriben (y palabras que se ponen) */
    uint32_t bp[256], cp[256], xf[4096], xf_reg[100];
    const uint8_t* tmem;                /* DFF_TMEM_TAM bytes, o NULL (versión < 4: sin bloque) */
    uint32_t n_frames;
    const FrameS* frames;
} Sint;

/* desplazamientos de cada parte, para estropearlos después */
typedef struct Mapa {
    size_t bp, cp, xf, xf_reg, tmem, lista, fifo[8], acts[8], datos[8][8];
} Mapa;

static Buf escribir(const Sint* s, Mapa* m) {
    Buf o = {NULL, 0, 0};
    uint8_t* h;
    uint32_t f, k;
    Mapa mm;
    if (m == NULL) m = &mm;
    memset(m, 0, sizeof *m);
    relleno(&o, DFF_TAM_CABECERA);
    m->lista = o.n;
    relleno(&o, (size_t)s->n_frames * DFF_TAM_FRAME);
    m->bp = o.n, w32s(&o, s->le, s->bp, s->bp_n);
    m->cp = o.n, w32s(&o, s->le, s->cp, s->cp_n);
    m->xf = o.n, w32s(&o, s->le, s->xf, s->xf_n);
    m->xf_reg = o.n, w32s(&o, s->le, s->xf_reg, s->xf_reg_n);
    if (s->tmem != NULL) m->tmem = o.n, poner(&o, s->tmem, DFF_TMEM_TAM);
    for (f = 0; f < s->n_frames; f++) {
        const FrameS* fr = &s->frames[f];
        size_t fifo = o.n, lista;
        uint8_t* fi;
        poner(&o, fr->fifo, fr->tam);
        lista = o.n;
        relleno(&o, (size_t)fr->n * DFF_TAM_ACT);
        for (k = 0; k < fr->n; k++) {
            const ActS* a = &fr->act[k];
            size_t dd = o.n;
            uint8_t* x;
            poner(&o, a->datos, a->tam);
            x = o.b + lista + (size_t)k * DFF_TAM_ACT;
            p32(x, s->le, a->pos);
            p32(x + 4, s->le, a->dir);
            p64(x + 8, s->le, dd);
            p32(x + 16, s->le, a->tam);
            x[20] = a->tipo;
            x[21] = 0xAA, x[22] = 0xBB, x[23] = 0xCC; /* reservados: el lector no los mira */
            if (f < 8 && k < 8) m->datos[f][k] = lista + (size_t)k * DFF_TAM_ACT;
        }
        fi = o.b + m->lista + (size_t)f * DFF_TAM_FRAME;
        p64(fi, s->le, fifo);
        p32(fi + 8, s->le, fr->tam);
        p32(fi + 12, s->le, fr->ini);
        p32(fi + 16, s->le, fr->fin);
        p64(fi + 20, s->le, lista);
        p32(fi + 28, s->le, fr->n);
        memset(fi + 32, 0x5A, 32);
        if (f < 8) m->fifo[f] = m->lista + (size_t)f * DFF_TAM_FRAME, m->acts[f] = lista;
    }
    h = o.b;
    p32(h, s->le, DFF_FIRMA);
    p32(h + 4, s->le, s->version);
    p32(h + 8, s->le, s->version_min);
    p64(h + 12, s->le, m->bp), p32(h + 20, s->le, s->bp_n);
    p64(h + 24, s->le, m->cp), p32(h + 32, s->le, s->cp_n);
    p64(h + 36, s->le, m->xf), p32(h + 44, s->le, s->xf_n);
    p64(h + 48, s->le, m->xf_reg), p32(h + 56, s->le, s->xf_reg_n);
    p64(h + 60, s->le, m->lista), p32(h + 68, s->le, s->n_frames);
    p32(h + 72, s->le, s->banderas);
    if (s->version >= 4) p64(h + 76, s->le, m->tmem), p32(h + 84, s->le, s->tmem ? DFF_TMEM_TAM : 0);
    if (s->version >= 5) p32(h + 88, s->le, s->mem1), p32(h + 92, s->le, s->mem2);
    else memset(h + 88, 0xEE, 8); /* en versiones viejas, basura: el lector pone las de serie */
    if (s->version >= 6) memcpy(h + 96, s->juego, 8);
    else memcpy(h + 96, "BASURA!!", 8);
    memset(h + 104, 0x77, 24);
    return o;
}

/* ---- FIFO de prueba ---- */
typedef struct Fifo {
    uint8_t b[4096];
    uint32_t n;
} Fifo;
static void f8(Fifo* f, uint32_t v) { f->b[f->n++] = (uint8_t)v; }
static void f16(Fifo* f, uint32_t v) { f8(f, v >> 8), f8(f, v & 0xFF); }
static void f32(Fifo* f, uint32_t v) { f16(f, v >> 16), f16(f, v & 0xFFFF); }
static void cp(Fifo* f, uint32_t reg, uint32_t v) { f8(f, 0x08), f8(f, reg), f32(f, v); }
static void bp(Fifo* f, uint32_t reg, uint32_t v) { f8(f, 0x61), f32(f, (reg << 24) | (v & 0xFFFFFFu)); }
static void indx(Fifo* f, uint32_t k, uint32_t idx, uint32_t n, uint32_t dir) {
    f8(f, 0x20 + 8 * k), f32(f, (idx << 16) | ((n - 1) << 12) | dir);
}

/* el visitante guarda las palabras de cada XFIDX y los índices de los dibujos */
typedef struct Visto {
    uint32_t n_xfidx, xfidx[8][4];
    uint32_t n_dib, pos_x[8]; /* primera palabra (x de la POS 0) de cada dibujo, leída de la RAM */
    const GxMemView* mem;
} Visto;
static uint32_t be32(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}
static int vis(void* ud, const GxRegFile* r, const GxCmd* c) {
    Visto* v = (Visto*)ud;
    if (c->tipo == GXDEC_XF_INDX && v->n_xfidx < 8) {
        unsigned i;
        for (i = 0; i < 4 && i < c->xf_n; i++) v->xfidx[v->n_xfidx][i] = be32(c->xf_datos + 4 * i);
        v->n_xfidx++;
    }
    if (c->tipo == GXDEC_DIBUJO && v->n_dib < 8) {
        const uint8_t* p = gxdec_host(v->mem, r->cp[0xA0] + c->idx_min[GXDEC_ATTR_POS] * (r->cp[0xB0] & 0xFF), 4);
        v->pos_x[v->n_dib++] = p ? be32(p) : 0xDEADBEEFu;
    }
    return 0;
}

static uint8_t* tmem_prueba;
static void sint_base(Sint* s, int le, uint32_t version) {
    unsigned i;
    memset(s, 0, sizeof *s);
    s->le = le;
    s->version = version;
    s->version_min = 1;
    s->mem1 = DFF_RAM_TAM;
    s->mem2 = 0x04000000u;
    memcpy(s->juego, "SG4JDA\0\0", 8);
    s->bp_n = 256, s->cp_n = 256, s->xf_n = 4096, s->xf_reg_n = 88;
    for (i = 0; i < 256; i++) s->bp[i] = azar() & 0xFFFFFFu, s->cp[i] = azar();
    for (i = 0; i < 4096; i++) s->xf[i] = azar();
    for (i = 0; i < 100; i++) s->xf_reg[i] = azar();
    s->bp[0xFE] = 0xFFFFFFu; /* lo normal al grabar: sin máscara pendiente */
    s->tmem = version >= 4 ? tmem_prueba : NULL;
}

/* ---- datos de los frames ---- */
static uint8_t vtxA[36], vtxB[36], xfA[16], xfB[16], tex[64], fuera1[8], tarde[4];
static Fifo fifo0, fifo1, fifo2;
static ActS act0[4], act1[5], act2[1];
static FrameS frames[3];
static uint32_t pos_dib0, pos_indx1a, pos_indx1b;

static void preparar_frames(void) {
    unsigned i;
    for (i = 0; i < 36; i++) vtxA[i] = (uint8_t)(0x10 + i), vtxB[i] = (uint8_t)(0x80 + i);
    for (i = 0; i < 16; i++) xfA[i] = (uint8_t)(0x40 + i), xfB[i] = (uint8_t)(0xC0 + i);
    for (i = 0; i < 64; i++) tex[i] = (uint8_t)(i * 3);
    memset(fuera1, 0x99, sizeof fuera1);
    memset(tarde, 0x77, sizeof tarde);

    /* frame 0: POS indexada (8 bits) del array 0 en 0x1000, paso 12; dibujo de 3 vértices (índices 0-2) */
    fifo0.n = 0;
    cp(&fifo0, 0x50, 2u << 9);           /* VCD: POS índice de 8 bits */
    cp(&fifo0, 0x70, 1u | (4u << 1));    /* VAT_A 0: POS XYZ f32 */
    cp(&fifo0, 0xA0, 0x1000u);
    cp(&fifo0, 0xB0, 12u);
    bp(&fifo0, 0x94, 0x2000u >> 5);      /* image3 del mapa 0 (la textura de abajo) */
    pos_dib0 = fifo0.n;
    f8(&fifo0, 0x90), f16(&fifo0, 3), f8(&fifo0, 0), f8(&fifo0, 1), f8(&fifo0, 2);
    bp(&fifo0, 0x52, 1u << 14);          /* copia a XFB */
    act0[0].pos = pos_dib0, act0[0].dir = 0x1000u, act0[0].tam = 36, act0[0].tipo = DFF_ACT_VERTICES, act0[0].datos = vtxA;
    act0[1].pos = pos_dib0, act0[1].dir = 0x2000u, act0[1].tam = 64, act0[1].tipo = DFF_ACT_TEXTURA, act0[1].datos = tex;
    act0[2].pos = 0, act0[2].dir = 0x10000000u | 0x3000u, act0[2].tam = 8, act0[2].tipo = DFF_ACT_TMEM, act0[2].datos = fuera1;
    act0[3].pos = fifo0.n, act0[3].dir = 0x5000u, act0[3].tam = 4, act0[3].tipo = DFF_ACT_VERTICES, act0[3].datos = tarde;
    frames[0].fifo = fifo0.b, frames[0].tam = fifo0.n, frames[0].ini = 0x00300000u, frames[0].fin = 0x00340000u;
    frames[0].n = 4, frames[0].act = act0;

    /* frame 1: dos LOAD_INDX A del mismo índice con la RAM cambiada entre ellos, y el dibujo con los vértices nuevos */
    fifo1.n = 0;
    cp(&fifo1, 0xAC, 0x4000u);
    cp(&fifo1, 0xBC, 16u);
    pos_indx1a = fifo1.n;
    indx(&fifo1, 0, 0, 4, 0x010);
    f8(&fifo1, 0x00);
    pos_indx1b = fifo1.n;
    indx(&fifo1, 0, 0, 4, 0x020);
    f8(&fifo1, 0x90), f16(&fifo1, 3), f8(&fifo1, 2), f8(&fifo1, 1), f8(&fifo1, 0);
    /* desordenadas a propósito (el lector las ordena de forma estable) */
    act1[0].pos = pos_indx1b, act1[0].dir = 0x4000u, act1[0].tam = 16, act1[0].tipo = DFF_ACT_XF, act1[0].datos = xfB;
    act1[1].pos = pos_indx1a, act1[1].dir = 0x4000u, act1[1].tam = 16, act1[1].tipo = DFF_ACT_XF, act1[1].datos = xfA;
    act1[2].pos = pos_indx1b + 5u + 1u - 1u, act1[2].dir = 0x1000u, act1[2].tam = 36, act1[2].tipo = DFF_ACT_VERTICES;
    act1[2].datos = vtxB;
    act1[3].pos = 0, act1[3].dir = DFF_RAM_TAM - 4u, act1[3].tam = 8, act1[3].tipo = DFF_ACT_VERTICES, act1[3].datos = fuera1;
    act1[4].pos = 0, act1[4].dir = 0x6000u, act1[4].tam = 0, act1[4].tipo = 0x40, act1[4].datos = tex; /* tipo raro, tam 0 */
    frames[1].fifo = fifo1.b, frames[1].tam = fifo1.n, frames[1].ini = 0x00300000u, frames[1].fin = 0x00340000u;
    frames[1].n = 5, frames[1].act = act1;

    /* frame 2: solo un NOP y una actualización en 0x7000 */
    fifo2.n = 0;
    f8(&fifo2, 0x00);
    act2[0].pos = 0, act2[0].dir = 0x80007000u & 0x01FFFFFFu, act2[0].tam = 16, act2[0].tipo = DFF_ACT_TEXTURA;
    act2[0].datos = xfA;
    frames[2].fifo = fifo2.b, frames[2].tam = fifo2.n, frames[2].ini = 0, frames[2].fin = 0, frames[2].n = 1;
    frames[2].act = act2;
}

/* ---- 1. ida y vuelta ---- */
static void prueba_campos(int le, uint32_t version) {
    Sint s;
    Buf b;
    Dff d;
    Mapa m;
    int rc;
    unsigned i, k;
    sint_base(&s, le, version);
    if (version < 4) s.xf_reg_n = 96; /* de más (como un fichero viejo): se leen 88 */
    if (version < 3) s.bp_n = 200;   /* de menos: el resto a cero */
    s.n_frames = 3, s.frames = frames;
    b = escribir(&s, &m);
    rc = dff_leer(&d, b.b, b.n);
    CHECK(rc == DFF_OK);
    if (rc != DFF_OK) {
        fprintf(stderr, "  %s\n", d.error);
        free(b.b);
        return;
    }
    CHECK(d.le == le);
    CHECK(d.cab.firma == DFF_FIRMA && d.cab.version == version && d.cab.version_min == 1 && d.cab.banderas == 0);
    CHECK(d.cab.bp_desp == m.bp && d.cab.cp_desp == m.cp && d.cab.xf_desp == m.xf && d.cab.xf_reg_desp == m.xf_reg);
    CHECK(d.cab.bp_n == s.bp_n && d.cab.cp_n == 256 && d.cab.xf_n == 4096 && d.cab.xf_reg_n == s.xf_reg_n);
    CHECK(d.cab.frames_desp == m.lista && d.cab.n_frames == 3 && d.n_frames == 3);
    CHECK(d.cab.mem1 == DFF_RAM_TAM && d.cab.mem2 == 0x04000000u);
    CHECK(strcmp(d.cab.juego, version >= 6 ? "SG4JDA" : "") == 0);
    CHECK(d.efb_roto == (version < 2));
    for (i = 0; i < 256; i++) CHECK(d.bp[i] == (i < s.bp_n ? s.bp[i] : 0));
    for (i = 0; i < 256; i++) CHECK(d.cp[i] == s.cp[i]);
    for (i = 0; i < 4096; i++) CHECK(d.xf_mem[i] == s.xf[i]);
    for (i = 0; i < 88; i++) CHECK(d.xf_reg[i] == s.xf_reg[i]);
    if (version >= 4) {
        CHECK(d.tmem != NULL && d.tmem_tam == DFF_TMEM_TAM && d.cab.tmem_desp == m.tmem && d.cab.tmem_tam == DFF_TMEM_TAM);
        CHECK(d.tmem != NULL && memcmp(d.tmem, tmem_prueba, DFF_TMEM_TAM) == 0);
    } else {
        CHECK(d.tmem == NULL && d.tmem_tam == 0);
    }
    for (i = 0; i < 3; i++) {
        const DffFrame* fr = &d.frames[i];
        CHECK(fr->fifo_tam == frames[i].tam && memcmp(fr->fifo, frames[i].fifo, frames[i].tam) == 0);
        CHECK(fr->fifo_ini == frames[i].ini && fr->fifo_fin == frames[i].fin && fr->n_act == frames[i].n);
    }
    /* frame 0, en su orden (ya venían ordenadas por pos: la de pos 0 va después en el fichero → se mueve delante) */
    CHECK(d.frames[0].act[0].pos == 0 && d.frames[0].act[0].dir == (0x10000000u | 0x3000u));
    CHECK(d.frames[0].act[1].pos == pos_dib0 && d.frames[0].act[1].dir == 0x1000u && d.frames[0].act[1].tipo == DFF_ACT_VERTICES);
    CHECK(d.frames[0].act[2].pos == pos_dib0 && d.frames[0].act[2].dir == 0x2000u && d.frames[0].act[2].tipo == DFF_ACT_TEXTURA);
    CHECK(d.frames[0].act[2].tam == 64 && memcmp(d.frames[0].act[2].datos, tex, 64) == 0);
    CHECK(d.frames[0].act[3].pos == fifo0.n && d.frames[0].n_tarde == 1);
    /* frame 1: orden estable por pos: 3 (0), 4 (0), 1 (a), 0 (b), 2 */
    CHECK(d.frames[1].act[0].dir == DFF_RAM_TAM - 4u && d.frames[1].act[1].dir == 0x6000u && d.frames[1].act[1].tipo == 0x40);
    CHECK(d.frames[1].act[1].tam == 0);
    CHECK(d.frames[1].act[2].pos == pos_indx1a && memcmp(d.frames[1].act[2].datos, xfA, 16) == 0);
    CHECK(d.frames[1].act[3].pos == pos_indx1b && memcmp(d.frames[1].act[3].datos, xfB, 16) == 0);
    CHECK(d.frames[1].act[4].dir == 0x1000u && memcmp(d.frames[1].act[4].datos, vtxB, 36) == 0);
    CHECK(d.desordenadas == 3); /* frame 0: la de pos 0 tras dos de pos_dib0; frame 1: la «a» tras la «b» y una de pos 0 */
    CHECK(d.n_acts == 10 && d.bytes_fifo == (uint64_t)fifo0.n + fifo1.n + fifo2.n);
    CHECK(d.bytes_act == 36u + 64 + 8 + 4 + 16 + 16 + 36 + 8 + 0 + 16);
    for (k = 0; k < 3; k++)
        for (i = 1; i < d.frames[k].n_act; i++) CHECK(d.frames[k].act[i - 1].pos <= d.frames[k].act[i].pos);
    dff_cerrar(&d);
    free(b.b);
}

/* ---- 2. errores ---- */
static int leer_y_cerrar(const uint8_t* p, size_t n) {
    Dff d;
    int rc = dff_leer(&d, p, n);
    if (rc != DFF_OK) {
        CHECK(d.error[0] != '\0' && d.datos == NULL && d.frames == NULL && d.acts == NULL);
    }
    dff_cerrar(&d);
    return rc;
}

static void prueba_errores(void) {
    Sint s;
    Buf b;
    Mapa m;
    uint8_t* c;
    size_t n;
    int rc, le;

    for (le = 0; le < 2; le++) {
        sint_base(&s, le, 3); /* sin TMEM: pequeño, se cortan todas las longitudes */
        s.n_frames = 3, s.frames = frames;
        b = escribir(&s, &m);
        CHECK(leer_y_cerrar(b.b, b.n) == DFF_OK);
        for (n = 0; n < b.n; n++) {
            rc = leer_y_cerrar(b.b, n);
            CHECK(rc == (n < 4 ? DFF_ERR_CORTO : n < DFF_TAM_CABECERA ? DFF_ERR_CORTO : DFF_ERR_FUERA));
        }
        c = (uint8_t*)malloc(b.n);
#define ESTROPEAR(cod, esperado)            \
    do {                                    \
        memcpy(c, b.b, b.n);                \
        cod;                                \
        rc = leer_y_cerrar(c, b.n);         \
        CHECK(rc == (esperado));            \
        if (rc != (esperado)) fprintf(stderr, "  rc %d\n", rc); \
    } while (0)
        ESTROPEAR(c[0] ^= 0x01, DFF_ERR_FIRMA);
        ESTROPEAR(memcpy(c, "GCM\0", 4), DFF_ERR_FIRMA);
        ESTROPEAR(p32(c + 8, le, 7), DFF_ERR_VERSION);              /* pide un lector de la 7 */
        ESTROPEAR(p32(c + 4, le, 0), DFF_ERR_VERSION);
        /* RKO (23/10/26 18:53) — T7.6 (R): versión 9 que admite lectores de la 1, sobre un fichero de la 3 (sin bloque de TMEM):
         * desde la 4 se lee 1 MiB de TMEM y no está, así que se rechaza, como en Dolphin (antes se leían 0 bytes). La versión 9
         * aceptada va más abajo, sobre uno de la 6 */
        ESTROPEAR((p32(c + 4, le, 9), p32(c + 88, le, DFF_RAM_TAM)), DFF_ERR_FUERA);
        ESTROPEAR(p32(c + 4, le, 9), DFF_ERR_RAM);                  /* … pero con MEM1 basura (el campo es de la 5) */
        ESTROPEAR(p32(c + 72, le, 1), DFF_ERR_WII);
        ESTROPEAR((p32(c + 4, le, 5), p32(c + 88, le, 0x04000000u)), DFF_ERR_RAM);
        ESTROPEAR(p64(c + 12, le, b.n - 4u), DFF_ERR_FUERA);        /* BP al final */
        ESTROPEAR(p64(c + 12, le, UINT64_C(1) << 63), DFF_ERR_FUERA);
        ESTROPEAR(p64(c + 12, le, UINT64_MAX), DFF_ERR_FUERA);
        ESTROPEAR(p64(c + 24, le, b.n), DFF_ERR_FUERA);             /* CP justo tras el fin */
        ESTROPEAR(p32(c + 32, le, 0), DFF_OK);                      /* CP vacío: a cero */
        ESTROPEAR(p64(c + 36, le, b.n - 100u), DFF_ERR_FUERA);
        ESTROPEAR(p64(c + 48, le, UINT64_MAX - 3u), DFF_ERR_FUERA);
        ESTROPEAR(p32(c + 68, le, 0xFFFFFFFFu), DFF_ERR_FUERA);     /* lista de frames enorme */
        ESTROPEAR(p32(c + 68, le, 0), DFF_OK);                      /* sin frames */
        ESTROPEAR(p64(c + 60, le, UINT64_MAX - 63u), DFF_ERR_FUERA);
        ESTROPEAR(p64(c + m.fifo[1], le, b.n - 2u), DFF_ERR_FUERA); /* FIFO del frame 1 */
        ESTROPEAR(p32(c + m.fifo[1] + 8, le, 0xFFFFFFFFu), DFF_ERR_FUERA);
        ESTROPEAR(p64(c + m.fifo[2] + 20, le, UINT64_MAX), DFF_ERR_FUERA); /* lista de actualizaciones */
        ESTROPEAR(p32(c + m.fifo[2] + 28, le, 0x7FFFFFFFu), DFF_ERR_FUERA);
        ESTROPEAR(p64(c + m.datos[1][2] + 8, le, b.n - 15u), DFF_ERR_FUERA); /* datos de una actualización */
        ESTROPEAR(p32(c + m.datos[1][2] + 16, le, 0xFFFFFFF0u), DFF_ERR_FUERA);
        ESTROPEAR(p64(c + m.datos[0][0] + 8, le, UINT64_C(1) << 40), DFF_ERR_FUERA);
        free(c);
        free(b.b);
    }
    /* versión 4+ con la TMEM fuera; y un tamaño de TMEM distinto de 1 MiB en la cabecera */
    /* RKO (23/10/26 18:47) — T7.6 (R): como FifoDataFile::Load (ReadArray de la TMEM entera), se leen siempre 1 MiB desde el
     * desplazamiento, diga lo que diga el tamaño (antes, min(tamaño, 1 MiB)); y con 1 MiB que no cabe, error aunque el tamaño
     * sea pequeño */
    sint_base(&s, 1, 6);
    s.n_frames = 1, s.frames = frames;
    b = escribir(&s, &m);
    c = (uint8_t*)malloc(b.n);
    ESTROPEAR(p64(c + 76, 1, b.n - DFF_TMEM_TAM + 1u), DFF_ERR_FUERA);
    ESTROPEAR((p64(c + 76, 1, b.n - 1000u), p32(c + 84, 1, 1000u)), DFF_ERR_FUERA);
    ESTROPEAR(p32(c + 84, 1, 0x200000u), DFF_OK); /* más de 1 MiB: se leen 1 MiB */
    ESTROPEAR(p32(c + 84, 1, 1000u), DFF_OK);
    ESTROPEAR(p32(c + 84, 1, 0u), DFF_OK);
    ESTROPEAR(p32(c + 4, 1, 9), DFF_OK); /* versión 9 que admite lectores de la 1 */
    {
        Dff d;
        memcpy(c, b.b, b.n);
        p32(c + 84, 1, 1000u);
        CHECK(dff_leer(&d, c, b.n) == DFF_OK && d.tmem_tam == DFF_TMEM_TAM && d.cab.tmem_tam == 1000u);
        CHECK(d.tmem != NULL && memcmp(d.tmem, tmem_prueba, DFF_TMEM_TAM) == 0);
        dff_cerrar(&d);
        p32(c + 84, 1, 0u);
        CHECK(dff_leer(&d, c, b.n) == DFF_OK && d.tmem_tam == DFF_TMEM_TAM);
        dff_cerrar(&d);
    }
    /* cortes: los 2000 primeros y una muestra del resto */
    for (n = 0; n < b.n; n += n < 2000u ? 1u : 4099u) CHECK(leer_y_cerrar(b.b, n) != DFF_OK);
    for (n = b.n - 300u; n < b.n; n++) CHECK(leer_y_cerrar(b.b, n) != DFF_OK);
    free(c);
    free(b.b);
    {
        Dff d;
        CHECK(dff_abrir(&d, "/nonexistent/dff/prueba.dff") == DFF_ERR_ES && d.error[0] != '\0');
        CHECK(strcmp(dff_error_nombre(DFF_ERR_FIRMA), "?") != 0 && strcmp(dff_error_nombre(-99), "?") == 0);
    }
#undef ESTROPEAR
}

/* ---- 3. reproductor ---- */
static void prueba_repro(void) {
    Sint s;
    Buf b;
    Dff d;
    DffRepro r;
    GxDec* dec = (GxDec*)malloc(sizeof *dec);
    Visto v;
    const uint8_t* p;
    uint32_t n, total, trozos, ini[8], i;
    uint8_t cat[4096];

    sint_base(&s, 1, 6);
    memset(s.bp, 0, sizeof s.bp), memset(s.cp, 0, sizeof s.cp), memset(s.xf, 0, sizeof s.xf);
    s.bp[0xFE] = 0xFFFFFFu;
    s.n_frames = 3, s.frames = frames;
    b = escribir(&s, NULL);
    CHECK(dff_leer(&d, b.b, b.n) == DFF_OK);
    CHECK(dff_repro_iniciar(&r, &d, 0) == DFF_OK);
    CHECK(r.mem.size == DFF_RAM_TAM && r.mem.base == r.ram);
    CHECK(dff_repro_frame(&r, 3) == DFF_ERR_ARG);
    CHECK(dff_repro_trozo(&r, &p, &n) == 0); /* sin frame en curso */

    /* frame 0 a trozos: [0, pos_dib0) y [pos_dib0, fin); la de MEM2 y la de después del fin no se aplican */
    gxdec_iniciar(dec, &r.mem);
    memset(&v, 0, sizeof v);
    v.mem = &r.mem;
    CHECK(dff_repro_frame(&r, 0) == DFF_OK);
    total = trozos = 0;
    while (dff_repro_trozo(&r, &p, &n)) {
        CHECK(n > 0 && trozos < 8);
        if (trozos < 8) ini[trozos] = total;
        if (total + n <= sizeof cat) memcpy(cat + total, p, n);
        total += n;
        if (++trozos > 64) break; /* un reproductor roto que no avanza no cuelga la prueba */
        if (trozos == 1) CHECK(r.ram[0x1000] == 0); /* antes del dibujo, los vértices aún no están */
        CHECK(gxdec_run(dec, p, n, vis, &v) == GXDEC_OK);
    }
    CHECK(trozos == 2 && ini[1] == pos_dib0 && total == fifo0.n && memcmp(cat, fifo0.b, fifo0.n) == 0);
    CHECK(v.n_dib == 1 && v.pos_x[0] == be32(vtxA));
    CHECK(memcmp(r.ram + 0x2000, tex, 64) == 0 && r.ram[0x3000] == 0 && r.ram[0x5000] == 0);
    CHECK(r.aplicadas == 2 && r.fuera == 1);
    CHECK(dff_repro_trozo(&r, &p, &n) == 0);

    /* frame 1 a trozos: cada LOAD_INDX ve su versión de la RAM; el dibujo, los vértices nuevos */
    CHECK(dff_repro_frame(&r, 1) == DFF_OK);
    total = trozos = 0;
    while (dff_repro_trozo(&r, &p, &n)) {
        if (trozos < 8) ini[trozos] = total;
        total += n;
        if (++trozos > 64) break;
        CHECK(gxdec_run(dec, p, n, vis, &v) == GXDEC_OK);
    }
    CHECK(trozos == 4 && ini[1] == pos_indx1a && ini[2] == pos_indx1b && ini[3] == act1[2].pos && total == fifo1.n);
    CHECK(v.n_xfidx == 2 && v.xfidx[0][0] == be32(xfA) && v.xfidx[1][0] == be32(xfB) && v.xfidx[1][3] == be32(xfB + 12));
    CHECK(v.n_dib == 2 && v.pos_x[1] == be32(vtxB)); /* índice mínimo 0: el vértice 0 de vtxB */
    /* RKO (23/10/26 18:47) — T7.6 (R): la de MEM1 − 4 + 8 se escribe recortada (sus 4 primeros bytes; Dolphin la escribe entera
     * en su RAM de 32 MiB) y cuenta en aplicadas y en fuera; la de tamaño 0 se aplica */
    CHECK(r.fuera == 2 && r.aplicadas == 2 + 5);
    CHECK(r.ram[DFF_RAM_TAM - 4u] == 0x99 && r.ram[DFF_RAM_TAM - 1u] == 0x99);
    CHECK(dec->n_dibujos == 2);

    /* lo mismo de golpe: los dos LOAD_INDX ven la última versión */
    {
        GxDec* d2 = (GxDec*)malloc(sizeof *d2);
        Visto v2;
        gxdec_iniciar(d2, &r.mem);
        d2->r = dec->r;
        memset(&v2, 0, sizeof v2);
        v2.mem = &r.mem;
        CHECK(dff_repro_frame_entero(&r, 1, &p, &n) == DFF_OK && n == fifo1.n && p == d.frames[1].fifo);
        CHECK(gxdec_run(d2, p, n, vis, &v2) == GXDEC_OK);
        CHECK(v2.n_xfidx == 2 && v2.xfidx[0][0] == be32(xfB) && v2.xfidx[1][0] == be32(xfB));
        CHECK(dff_repro_trozo(&r, &p, &n) == 0);
        free(d2);
    }

    /* saltos: al frame 2 (siguiente) y otra vez al 0, que rehace la RAM desde cero */
    CHECK(dff_repro_frame(&r, 2) == DFF_OK);
    CHECK(dff_repro_trozo(&r, &p, &n) == 1 && n == 1);
    CHECK(memcmp(r.ram + 0x7000, xfA, 16) == 0 && memcmp(r.ram + 0x1000, vtxB, 36) == 0);
    CHECK(dff_repro_frame(&r, 0) == DFF_OK);
    CHECK(r.ram[0x7000] == 0 && r.ram[0x4000] == 0 && r.ram[0x1000] == 0 && r.ram[0x2000] == 0);
    CHECK(dff_repro_frame(&r, 2) == DFF_OK); /* rehace 0 y 1 enteras */
    CHECK(memcmp(r.ram + 0x1000, vtxB, 36) == 0 && memcmp(r.ram + 0x4000, xfB, 16) == 0 && memcmp(r.ram + 0x2000, tex, 64) == 0);
    CHECK(r.ram[0x7000] == 0); /* la del frame 2 aún no: va con su primer trozo */
    for (i = 0; i < 16; i++) CHECK(r.ram[0x5000 + i] == 0);
    dff_repro_cerrar(&r);
    CHECK(r.ram == NULL && dff_repro_frame(&r, 0) == DFF_ERR_ARG);
    CHECK(dff_repro_iniciar(&r, NULL, 0) == DFF_ERR_ARG);
    dff_cerrar(&d);
    free(b.b);
    free(dec);
}

/* RKO (23/10/26 18:57) — T7.6 (R): texturas_antes. Frame 0 como lo graba Dolphin: la textura llega en la orden de estado
 * SIGUIENTE al dibujo que la usa (al vaciar el lote), y una actualización de vértices en el dibujo pisa 8 bytes de la textura.
 * Con texturas_antes: la textura está en la RAM antes del primer trozo, no parte trozos, y seguir, saltar y frame_entero dejan la
 * misma RAM (primero la textura y luego lo demás) y cuentan cada actualización una vez. Sin ella: tres trozos y la textura llega
 * después del dibujo. */
static void prueba_texturas_antes(void) {
    static Fifo fa, fb;
    static ActS aa[3];
    static FrameS fr[2];
    static uint8_t ram1[0x3000];
    Sint s;
    Buf b;
    Dff d;
    DffRepro r;
    const uint8_t* p;
    uint32_t n, trozos, pos_d, pos_s, i;
    int modo;

    fa.n = 0;
    cp(&fa, 0x50, 2u << 9), cp(&fa, 0x70, 1u | (4u << 1)), cp(&fa, 0xA0, 0x1000u), cp(&fa, 0xB0, 12u);
    bp(&fa, 0x94, 0x2000u >> 5);
    pos_d = fa.n;
    f8(&fa, 0x90), f16(&fa, 3), f8(&fa, 0), f8(&fa, 1), f8(&fa, 2);
    pos_s = fa.n;
    bp(&fa, 0x41, 0x123u);       /* la orden de estado que vacía el lote: ahí graba Dolphin la textura */
    bp(&fa, 0x52, 1u << 14);
    aa[0].pos = pos_d, aa[0].dir = 0x1000u, aa[0].tam = 36, aa[0].tipo = DFF_ACT_VERTICES, aa[0].datos = vtxA;
    aa[1].pos = pos_d, aa[1].dir = 0x2008u, aa[1].tam = 8, aa[1].tipo = DFF_ACT_VERTICES, aa[1].datos = fuera1;
    aa[2].pos = pos_s, aa[2].dir = 0x2000u, aa[2].tam = 64, aa[2].tipo = DFF_ACT_TEXTURA, aa[2].datos = tex;
    fb.n = 0;
    f8(&fb, 0x00);
    fr[0].fifo = fa.b, fr[0].tam = fa.n, fr[0].n = 3, fr[0].act = aa;
    fr[1].fifo = fb.b, fr[1].tam = fb.n, fr[1].n = 0, fr[1].act = aa;
    sint_base(&s, 1, 6);
    s.n_frames = 2, s.frames = fr;
    b = escribir(&s, NULL);
    CHECK(dff_leer(&d, b.b, b.n) == DFF_OK);

    for (modo = 0; modo < 2; modo++) {
        CHECK(dff_repro_iniciar(&r, &d, 0) == DFF_OK);
        r.texturas_antes = modo;
        CHECK(dff_repro_frame(&r, 0) == DFF_OK);
        trozos = 0;
        while (dff_repro_trozo(&r, &p, &n)) {
            if (trozos == 0) /* antes del dibujo: con texturas_antes, la textura ya está; sin ella, no */
                CHECK(modo ? memcmp(r.ram + 0x2000, tex, 64) == 0 : r.ram[0x2000] == 0);
            if (++trozos > 8) break;
        }
        CHECK(trozos == (modo ? 2u : 3u));
        CHECK(dff_repro_frame(&r, 1) == DFF_OK && r.aplicadas == 3);
        /* seguir: con texturas_antes, los vértices del dibujo quedan encima de la textura; sin ella, al revés */
        CHECK(modo ? r.ram[0x2008] == 0x99 && r.ram[0x200F] == 0x99 : memcmp(r.ram + 0x2000, tex, 64) == 0);
        CHECK(r.ram[0x2000] == tex[0] && r.ram[0x2010] == tex[0x10]);
        memcpy(ram1, r.ram, sizeof ram1);
        /* el 1 otra vez: rehace la RAM desde cero con el frame 0 entero (sin trozos), que debe dejarla igual */
        CHECK(dff_repro_frame(&r, 1) == DFF_OK);
        CHECK(memcmp(r.ram, ram1, sizeof ram1) == 0);
        dff_repro_cerrar(&r);
        /* de golpe: misma RAM y cada actualización una vez */
        CHECK(dff_repro_iniciar(&r, &d, 0) == DFF_OK);
        r.texturas_antes = modo;
        CHECK(dff_repro_frame_entero(&r, 0, &p, &n) == DFF_OK && n == fa.n && r.aplicadas == 3);
        for (i = 0; i < 0x3000u && r.ram[i] == ram1[i]; i++) {
        }
        CHECK(i == 0x3000u);
        dff_repro_cerrar(&r);
    }
    dff_cerrar(&d);
    free(b.b);
}

/* ---- 4. estado inicial ---- */
static void comparar_registro(const GxRegFile* a, const GxRegFile* ref, int con_disparadores, uint32_t* dif_disp) {
    unsigned i;
    *dif_disp = 0;
    for (i = 0; i < 256; i++) {
        if (dff_bp_disparador(i)) {
            *dif_disp += a->bp[i] != ref->bp[i];
            if (con_disparadores) CHECK(a->bp[i] == 0);
        } else {
            CHECK(a->bp[i] == ref->bp[i]);
            if (a->bp[i] != ref->bp[i]) fprintf(stderr, "  BP %02x: %06x frente a %06x\n", i, a->bp[i], ref->bp[i]);
        }
    }
    CHECK(a->bp_mascara == 0xFFFFFFu);
    for (i = 0; i < 256; i++) {
        int esta = i == 0x30 || i == 0x40 || i == 0x50 || i == 0x60 || (i >= 0x70 && i < 0x98 && (i & 0xF) < 8) ||
                   (i >= 0xA0 && i < 0xC0);
        CHECK(a->cp[i] == (esta ? ref->cp[i] : 0u));
    }
    for (i = 0; i < GXDEC_XF_MEM; i++) CHECK(a->xf_mem[i] == ref->xf_mem[i]);
    for (i = 0; i < GXDEC_XF_REG; i++) CHECK(a->xf_reg[i] == (dff_xf_desconocido(0x1000u + i) ? 0u : ref->xf_reg[i]));
}

typedef struct VisEstado {
    uint32_t bp52, tlut, n_dib;
    uint32_t tlut_dir[4], tlut_campo[4];
} VisEstado;
static int vis_estado(void* ud, const GxRegFile* r, const GxCmd* c) {
    VisEstado* v = (VisEstado*)ud;
    if (c->tipo == GXDEC_BP && c->reg == 0x52) v->bp52++;
    if (c->tipo == GXDEC_BP && c->reg == 0x65 && v->tlut < 4) {
        v->tlut_dir[v->tlut] = (r->bp[0x64] & 0x1FFFFFu) << 5;
        v->tlut_campo[v->tlut] = c->valor;
        v->tlut++;
    }
    if (c->tipo == GXDEC_DIBUJO) v->n_dib++;
    return 0;
}

static void prueba_estado(void) {
    Sint s;
    Buf b;
    Dff d;
    DffRepro r;
    GxDec* dec = (GxDec*)malloc(sizeof *dec);
    GxRegFile* ref = (GxRegFile*)malloc(sizeof *ref);
    uint8_t *est, *corto;
    uint32_t n, n2, dif, i, campo, lineas;
    VisEstado ve;

    sint_base(&s, 0, 6); /* big-endian, para variar */
    s.n_frames = 1, s.frames = frames;
    b = escribir(&s, NULL);
    CHECK(dff_leer(&d, b.b, b.n) == DFF_OK);
    dff_estado_regfile(&d, ref);
    for (i = 0; i < 256; i++) CHECK(ref->bp[i] == (s.bp[i] & 0xFFFFFFu) && ref->cp[i] == s.cp[i]);
    CHECK(ref->bp_mascara == 0xFFFFFFu && ref->xf_mem[0x67F] == s.xf[0x67F] && ref->xf_reg[0x57] == s.xf_reg[0x57]);

    /* las listas de excepciones, escritas aquí a mano (no desde dff.c) */
    for (i = 0, n = 0; i < 256; i++) n += dff_bp_disparador(i) != 0;
    CHECK(n == 7 && dff_bp_disparador(0x45) && dff_bp_disparador(0x47) && dff_bp_disparador(0x48) && dff_bp_disparador(0x52));
    CHECK(dff_bp_disparador(0x63) && dff_bp_disparador(0x65) && dff_bp_disparador(0x67) && !dff_bp_disparador(0x64));
    CHECK(!dff_bp_disparador(0x46) && !dff_bp_disparador(0x66) && !dff_bp_disparador(0xFE));
    for (i = 0x1000, n = 0; i < 0x1058; i++) n += dff_xf_desconocido(i) != 0;
    CHECK(n == 38 && dff_xf_desconocido(0x1007) && dff_xf_desconocido(0x1013) && dff_xf_desconocido(0x1017));
    CHECK(dff_xf_desconocido(0x1027) && dff_xf_desconocido(0x103E) && dff_xf_desconocido(0x1048) && dff_xf_desconocido(0x104F));
    CHECK(!dff_xf_desconocido(0x1012) && !dff_xf_desconocido(0x1018) && !dff_xf_desconocido(0x103F) &&
          !dff_xf_desconocido(0x1047) && !dff_xf_desconocido(0x1050) && !dff_xf_desconocido(0x1006));

    /* sin opciones: registro igual salvo disparadores y XF desconocidos; y con una máscara pendiente al empezar */
    n = dff_estado_fifo(&d, 0, NULL, 0);
    /* BP 5·(1 + 249) + CP 6·60 + XF de memoria 7251 (20 bloques de 12, 49 de 16, 10 de 9, 10 de 16 y uno de 6, 20 de 12, uno de
     * 16 y 8 luces) + registros de XF 7·5 + 50·4 */
    CHECK(n == 1250u + 360u + 7251u + 235u);
    est = (uint8_t*)malloc(n + 16u);
    memset(est, 0xA5, n + 16u);
    CHECK(dff_estado_fifo(&d, 0, est, n) == n);
    for (i = 0; i < 16; i++) CHECK(est[n + i] == 0xA5);
    corto = (uint8_t*)malloc(100);
    memset(corto, 0xA5, 100);
    CHECK(dff_estado_fifo(&d, 0, corto, 50) == n && corto[50] == 0xA5 && memcmp(corto, est, 50) == 0);
    free(corto);
    gxdec_iniciar(dec, NULL);
    CHECK(gxdec_run(dec, est, n, NULL, NULL) == GXDEC_OK);
    comparar_registro(&dec->r, ref, 1, &dif);
    CHECK(dif == 7); /* los 7 disparadores grabados al azar (≠ 0) no se reponen */
    gxdec_iniciar(dec, NULL);
    dec->r.bp_mascara = 0x000000u; /* máscara pendiente de otro frame */
    CHECK(gxdec_run(dec, est, n, NULL, NULL) == GXDEC_OK);
    comparar_registro(&dec->r, ref, 1, &dif);

    /* con el borrado del EFB: una copia con borrado (sin XFB) y 0x49/0x4A/0x4B/0x4D repuestos */
    n2 = dff_estado_fifo(&d, DFF_ESTADO_BORRAR_EFB, NULL, 0);
    CHECK(n2 == n + 9u * 5u);
    est = (uint8_t*)realloc(est, n2);
    dff_estado_fifo(&d, DFF_ESTADO_BORRAR_EFB, est, n2);
    gxdec_iniciar(dec, NULL);
    memset(&ve, 0, sizeof ve);
    CHECK(gxdec_run(dec, est, n2, vis_estado, &ve) == GXDEC_OK);
    CHECK(ve.bp52 == 1 && (dec->r.bp[0x52] & 0x1FFFFu) == 0x860u);
    comparar_registro(&dec->r, ref, 0, &dif);

    /* TLUT: dos regiones con datos en la TMEM (GX_TLUT3 y GX_BIGTLUT1); la del medio (TLUT5) con un solo byte */
    dff_tlut_region(3, &campo, &lineas);
    CHECK(campo == 0x230u && lineas == 16u);
    dff_tlut_region(17, &campo, &lineas);
    CHECK(campo == 0x340u && lineas == 64u);
    n2 = dff_estado_fifo(&d, DFF_ESTADO_TLUT, NULL, 0);
    CHECK(n2 == n + 5u * (2u * 3u + 1u)); /* TLUT3, TLUT5 y BIGTLUT1 (el resto de la TMEM de prueba, a cero) + BP 0x64 */
    est = (uint8_t*)realloc(est, n2);
    dff_estado_fifo(&d, DFF_ESTADO_TLUT, est, n2);
    CHECK(dff_repro_iniciar(&r, &d, 1) == DFF_OK);
    CHECK(r.mem.size == DFF_RAM_TAM + DFF_TMEM_TAM);
    gxdec_iniciar(dec, &r.mem);
    memset(&ve, 0, sizeof ve);
    CHECK(gxdec_run(dec, est, n2, vis_estado, &ve) == GXDEC_OK);
    CHECK(ve.tlut == 3);
    CHECK(ve.tlut_dir[0] == DFF_RAM_TMEM + (0x230u << 9) && ve.tlut_campo[0] == (0x230u | (16u << 10)));
    CHECK(ve.tlut_dir[2] == DFF_RAM_TMEM + (0x340u << 9) && ve.tlut_campo[2] == (0x340u | (64u << 10)));
    {
        const uint8_t* t3 = gxdec_host(&r.mem, ve.tlut_dir[0], 512);
        const uint8_t* g1 = gxdec_host(&r.mem, ve.tlut_dir[2], 2048);
        CHECK(t3 != NULL && memcmp(t3, tmem_prueba + (0x230u << 9), 512) == 0);
        CHECK(g1 != NULL && memcmp(g1, tmem_prueba + (0x340u << 9), 2048) == 0);
    }
    CHECK(dec->r.bp[0x64] == ref->bp[0x64]);
    comparar_registro(&dec->r, ref, 0, &dif);
    dff_repro_cerrar(&r);

    /* máscara grabada distinta de 0xFFFFFF: como el FifoPlayer, BP 0xFF sale enmascarado (documentado en dff.h) */
    dff_cerrar(&d);
    free(b.b);
    s.bp[0xFE] = 0x00FF00u;
    b = escribir(&s, NULL);
    CHECK(dff_leer(&d, b.b, b.n) == DFF_OK);
    n = dff_estado_fifo(&d, 0, NULL, 0);
    est = (uint8_t*)realloc(est, n);
    dff_estado_fifo(&d, 0, est, n);
    gxdec_iniciar(dec, NULL);
    CHECK(gxdec_run(dec, est, n, NULL, NULL) == GXDEC_OK);
    CHECK(dec->r.bp[0xFE] == 0x00FF00u && dec->r.bp[0xFF] == (s.bp[0xFF] & 0x00FF00u) && dec->r.bp_mascara == 0xFFFFFFu);
    dff_cerrar(&d);
    free(b.b);
    free(est);
    free(dec);
    free(ref);
}

/* ---- 5. fuzz: mutaciones de un fichero válido; abrir y reproducir todo sin leer fuera ---- */
static void prueba_fuzz(int vueltas) {
    Sint s;
    Buf b;
    uint8_t* c;
    int it, aceptados = 0;
    GxDec* dec = (GxDec*)malloc(sizeof *dec);
    sint_base(&s, 1, 3);
    s.n_frames = 3, s.frames = frames;
    b = escribir(&s, NULL);
    c = (uint8_t*)malloc(b.n);
    for (it = 0; it < vueltas; it++) {
        Dff d;
        uint32_t k, nm = 1u + azar() % 8u;
        size_t n = b.n;
        memcpy(c, b.b, b.n);
        for (k = 0; k < nm; k++) {
            uint32_t a = azar() % (uint32_t)b.n;
            switch (azar() % 4u) {
            case 0: c[a] ^= (uint8_t)(1u << (azar() % 8u)); break;
            case 1: c[a] = (uint8_t)azar(); break;
            case 2: if (a + 4u <= b.n) p32(c + a, 1, azar() % (uint32_t)(b.n + 64u)); break;
            default: n = a; break;
            }
        }
        if (dff_leer(&d, c, n) == DFF_OK) {
            DffRepro r;
            uint32_t f;
            aceptados++;
            if (dff_repro_iniciar(&r, &d, (it & 1) != 0) == DFF_OK) {
                gxdec_iniciar(dec, &r.mem);
                for (f = 0; f < d.n_frames; f++) {
                    const uint8_t* p;
                    uint32_t len;
                    dff_repro_frame(&r, f);
                    uint32_t vueltas_trozo = 0;
                    while (dff_repro_trozo(&r, &p, &len) && ++vueltas_trozo < 100000u)
                        if (gxdec_run(dec, p, len, NULL, NULL) != GXDEC_OK) break;
                }
                if (d.n_frames > 0 && it % 64 == 0) dff_repro_frame(&r, 0); /* rehacer la RAM: 24 MiB a cero, de vez en cuando */
                dff_repro_cerrar(&r);
            }
        }
        dff_cerrar(&d);
    }
    printf("fuzz: %d mutaciones, %d aceptadas y reproducidas\n", vueltas, aceptados);
    free(c);
    free(b.b);
    free(dec);
}

int main(int argc, char** argv) {
    unsigned i;
    int le;
    uint32_t v;
    (void)argv;
    tmem_prueba = (uint8_t*)calloc(DFF_TMEM_TAM, 1);
    for (i = 0; i < 512; i++) tmem_prueba[(0x230u << 9) + i] = (uint8_t)(i * 7 + 1);
    for (i = 0; i < 2048; i++) tmem_prueba[(0x340u << 9) + i] = (uint8_t)(i * 13 + 5);
    tmem_prueba[(0x250u << 9) + 511] = 1;
    tmem_prueba[0x1234] = 0x55; /* fuera de las regiones de TLUT: no se recarga */
    preparar_frames();
    for (le = 0; le < 2; le++)
        for (v = 1; v <= 6; v++) prueba_campos(le, v);
    prueba_errores();
    prueba_repro();
    prueba_texturas_antes();
    prueba_estado();
    prueba_fuzz(argc > 1 ? 20000 : 3000);
    free(tmem_prueba);
    if (fallos) {
        printf("test_dff: %d FALLOS\n", fallos);
        return 1;
    }
    printf("test_dff: OK\n");
    return 0;
}
