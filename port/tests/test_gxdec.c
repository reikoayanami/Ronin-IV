/* RKO (23/10/26 16:55) — T7.5: pruebas de gxdec (port/src/gfx/gxdec.h) y del backend nulo. FIFO hechas a mano con su RAM (un
 * búfer de 64 KiB como GxMemView): cada orden, la máscara BP, XF de varias palabras, LOAD_INDX A-D, CALL_DL con dibujos dentro,
 * DL anidada, órdenes cortadas, opcode desconocido, direcciones fuera de la vista, los 8 prims y los 8 VAT, NBT3 y todos los
 * formatos de color, con el texto canónico esperado escrito a mano; el tamaño de vértice frente a una codificación hecha como
 * GXSetVtxDesc/GXSetVtxAttrFmt del SDK (libs/dolphin/src/gx/GXAttr.c); y un fuzz determinista (semillas fijas) de búferes al
 * azar y mutaciones de FIFO válidas que comprueba que nada se lee fuera (compilado también con ASan+UBSan en T7.5).
 * Argumento: carpeta para los ficheros de volcado (dentro de build/). */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gfx_backend.h"
#include "gxdec.h"

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

static const char* carpeta = ".";

/* ---- RAM de consola de prueba (64 KiB, reservada justa: ASan ve cualquier lectura de más) ---- */
#define RAM_TAM 0x10000u
static uint8_t* ram;
static GxMemView vista;

static void ram32(uint32_t dir, uint32_t v) {
    ram[dir] = (uint8_t)(v >> 24), ram[dir + 1] = (uint8_t)(v >> 16), ram[dir + 2] = (uint8_t)(v >> 8), ram[dir + 3] = (uint8_t)v;
}

/* ---- escritor de FIFO ---- */
typedef struct Fifo {
    uint8_t b[16384];
    uint32_t n;
} Fifo;
static void f8(Fifo* f, uint32_t v) { f->b[f->n++] = (uint8_t)v; }
static void f16(Fifo* f, uint32_t v) { f8(f, v >> 8), f8(f, v & 0xFF); }
static void f32(Fifo* f, uint32_t v) { f16(f, v >> 16), f16(f, v & 0xFFFF); }
static void cp(Fifo* f, uint32_t reg, uint32_t v) { f8(f, 0x08), f8(f, reg), f32(f, v); }
static void bp(Fifo* f, uint32_t reg, uint32_t v) { f8(f, 0x61), f32(f, (reg << 24) | (v & 0xFFFFFFu)); }
static void xf(Fifo* f, uint32_t dir, uint32_t n, const uint32_t* w) {
    uint32_t i;
    f8(f, 0x10), f32(f, ((n - 1) << 16) | dir);
    for (i = 0; i < n; i++) f32(f, w[i]);
}
static void indx(Fifo* f, uint32_t k, uint32_t idx, uint32_t n, uint32_t dir) {
    f8(f, 0x20 + 8 * k), f32(f, (idx << 16) | ((n - 1) << 12) | dir);
}
static void calldl(Fifo* f, uint32_t dir, uint32_t tam) { f8(f, 0x40), f32(f, dir), f32(f, tam); }
static void dib(Fifo* f, uint32_t prim, uint32_t vat, uint32_t n) { f8(f, prim | vat), f16(f, n); }

/* ---- volcado a texto (gxdec_volcar a un fichero de la carpeta de pruebas y de vuelta) ---- */
static char* leer_fichero(const char* ruta) {
    FILE* f = fopen(ruta, "rb");
    long n;
    char* s;
    if (f == NULL) return NULL;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    s = (char*)malloc((size_t)n + 1);
    if (fread(s, 1, (size_t)n, f) != (size_t)n) n = 0;
    s[n] = '\0';
    fclose(f);
    return s;
}

static char* volcar(const uint8_t* fifo, uint32_t len, const GxRegFile* inicial, int* rc) {
    char ruta[1024];
    FILE* f;
    snprintf(ruta, sizeof ruta, "%s/prueba_gxdec.txt", carpeta);
    f = fopen(ruta, "w");
    if (f == NULL) {
        fprintf(stderr, "no se puede escribir %s\n", ruta);
        exit(2);
    }
    *rc = gxdec_volcar(&vista, inicial, fifo, len, f);
    fclose(f);
    return leer_fichero(ruta);
}

static void esperar(const char* nombre, const Fifo* f, const GxRegFile* inicial, int rc_esp, const char* esp) {
    int rc;
    char* s = volcar(f->b, f->n, inicial, &rc);
    if (s == NULL || strcmp(s, esp) != 0 || rc != rc_esp) {
        fprintf(stderr, "FALLO texto «%s» (rc %d, esperado %d)\n--- sale:\n%s--- esperado:\n%s---\n", nombre, rc, rc_esp,
                s ? s : "(nada)", esp);
        fallos++;
    }
    free(s);
}

/* RKO (23/10/26 17:16) — T7.5 (R1): texto esperado con n líneas «  NOP» (dentro de una DL) entre pre y post */
static const char* nops(const char* pre, int n, const char* post) {
    static char b[4096];
    int i;
    snprintf(b, sizeof b, "%s", pre);
    for (i = 0; i < n; i++) strcat(b, "  NOP\n");
    strcat(b, post);
    return b;
}

/* ---- FNV-1a de 64 bits, hecho aparte ---- */
static uint64_t fnv(uint64_t h, const uint8_t* p, uint32_t n) {
    uint32_t i;
    for (i = 0; i < n; i++) h = (h ^ p[i]) * UINT64_C(0x100000001b3);
    return h;
}
#define FNV0 UINT64_C(0xcbf29ce484222325)

/* =========================================================================================================== */
static void prueba_host(void) {
    GxMemView nada = {NULL, 0};
    CHECK(gxdec_host(&vista, 0x1000, 4) == ram + 0x1000);
    CHECK(gxdec_host(&vista, 0x80001000, 4) == ram + 0x1000);
    CHECK(gxdec_host(&vista, 0xC0001000, 4) == ram + 0x1000);
    CHECK(gxdec_host(&vista, RAM_TAM - 4, 4) == ram + RAM_TAM - 4);
    CHECK(gxdec_host(&vista, RAM_TAM - 4, 5) == NULL);
    CHECK(gxdec_host(&vista, RAM_TAM, 0) == ram + RAM_TAM);
    CHECK(gxdec_host(&vista, RAM_TAM, 1) == NULL);
    CHECK(gxdec_host(&vista, 0x10, 0xFFFFFFF8u) == NULL); /* sin desbordar dir + len */
    CHECK(gxdec_host(&vista, 0x01000000, 4) == NULL);
    /* RKO (23/10/26 17:19) — T7.5 (R1): la máscara es de 30 bits (gxdec.h): el bit 29 no se tira */
    CHECK(gxdec_host(&vista, 0x20001000, 4) == NULL && gxdec_host(&vista, 0x60001000, 4) == NULL);
    CHECK(gxdec_host(&vista, 0x40001000, 4) == ram + 0x1000);
    CHECK(gxdec_host(&nada, 0, 0) == NULL);
    CHECK(gxdec_host(NULL, 0, 0) == NULL);
}

/* ---- tamaño de vértice frente a una codificación como la del SDK ---- */
static void campo(uint32_t* r, unsigned tam, unsigned bit, uint32_t v) {
    uint32_t m = ((1u << tam) - 1u) << bit;
    *r = (*r & ~m) | ((v << bit) & m);
}
/* GXSetVtxDesc (SETVCDATTR); NRM con tipo en los bits 11-12 */
static void sdk_vcd(GxRegFile* r, unsigned attr, unsigned tipo) {
    if (attr <= 8)
        campo(&r->cp[0x50], 1, attr, tipo);
    else if (attr == GXDEC_ATTR_POS)
        campo(&r->cp[0x50], 2, 9, tipo);
    else if (attr == GXDEC_ATTR_NRM)
        campo(&r->cp[0x50], 2, 11, tipo);
    else if (attr == GXDEC_ATTR_CLR0)
        campo(&r->cp[0x50], 2, 13, tipo);
    else if (attr == GXDEC_ATTR_CLR1)
        campo(&r->cp[0x50], 2, 15, tipo);
    else
        campo(&r->cp[0x60], 2, 2 * (attr - GXDEC_ATTR_TEX0), tipo);
}
/* GXSetVtxAttrFmt (SETVAT); cnt de NRM: 0 NRM, 1 NBT, 2 NBT3 */
static void sdk_vat(GxRegFile* r, unsigned v, unsigned attr, unsigned cnt, unsigned fmt, unsigned frac) {
    uint32_t *va = &r->cp[0x70 + v], *vb = &r->cp[0x80 + v], *vc = &r->cp[0x90 + v];
    switch (attr) {
    case GXDEC_ATTR_POS: campo(va, 1, 0, cnt), campo(va, 3, 1, fmt), campo(va, 5, 4, frac); break;
    case GXDEC_ATTR_NRM:
        campo(va, 3, 10, fmt);
        if (cnt == 2)
            campo(va, 1, 9, 1), campo(va, 1, 31, 1);
        else
            campo(va, 1, 9, cnt), campo(va, 1, 31, 0);
        break;
    case GXDEC_ATTR_CLR0: campo(va, 1, 13, cnt), campo(va, 3, 14, fmt); break;
    case GXDEC_ATTR_CLR1: campo(va, 1, 17, cnt), campo(va, 3, 18, fmt); break;
    case GXDEC_ATTR_TEX0: campo(va, 1, 21, cnt), campo(va, 3, 22, fmt), campo(va, 5, 25, frac); break;
    case GXDEC_ATTR_TEX0 + 1: campo(vb, 1, 0, cnt), campo(vb, 3, 1, fmt), campo(vb, 5, 4, frac); break;
    case GXDEC_ATTR_TEX0 + 2: campo(vb, 1, 9, cnt), campo(vb, 3, 10, fmt), campo(vb, 5, 13, frac); break;
    case GXDEC_ATTR_TEX0 + 3: campo(vb, 1, 18, cnt), campo(vb, 3, 19, fmt), campo(vb, 5, 22, frac); break;
    case GXDEC_ATTR_TEX0 + 4: campo(vb, 1, 27, cnt), campo(vb, 3, 28, fmt), campo(vc, 5, 0, frac); break;
    case GXDEC_ATTR_TEX0 + 5: campo(vc, 1, 5, cnt), campo(vc, 3, 6, fmt), campo(vc, 5, 9, frac); break;
    case GXDEC_ATTR_TEX0 + 6: campo(vc, 1, 14, cnt), campo(vc, 3, 15, fmt), campo(vc, 5, 18, frac); break;
    case GXDEC_ATTR_TEX0 + 7: campo(vc, 1, 23, cnt), campo(vc, 3, 24, fmt), campo(vc, 5, 27, frac); break;
    }
}
/* el tamaño, del texto del contrato */
static unsigned tam_esperado(unsigned attr, unsigned tipo, unsigned cnt, unsigned fmt) {
    static const unsigned color[8] = {2, 3, 4, 2, 3, 4, 4, 4}; /* 6-7 (inválidos) como RGBA8 */
    unsigned comp = fmt <= 1 ? 1 : fmt <= 3 ? 2 : 4;
    if (tipo == 0) return 0;
    if (attr <= 8) return 1;
    if (tipo >= 2) return (tipo == 2 ? 1u : 2u) * (attr == GXDEC_ATTR_NRM && cnt == 2 ? 3u : 1u);
    if (attr == GXDEC_ATTR_POS) return (cnt ? 3u : 2u) * comp;
    if (attr == GXDEC_ATTR_NRM) return (cnt ? 9u : 3u) * comp;
    if (attr == GXDEC_ATTR_CLR0 || attr == GXDEC_ATTR_CLR1) return color[fmt];
    return (cnt ? 2u : 1u) * comp;
}

static uint64_t semilla;
static uint32_t azar(void) {
    semilla ^= semilla >> 12;
    semilla ^= semilla << 25;
    semilla ^= semilla >> 27;
    return (uint32_t)((semilla * UINT64_C(2685821657736338717)) >> 32);
}

typedef struct Conf {
    unsigned tipo[GXDEC_NATTR], cnt[GXDEC_NATTR], fmt[GXDEC_NATTR], frac[GXDEC_NATTR];
} Conf;

static void conf_azar(Conf* c) {
    unsigned i;
    for (i = 0; i < GXDEC_NATTR; i++) {
        c->tipo[i] = i <= 8 ? azar() % 2 : azar() % 4;
        c->cnt[i] = i == GXDEC_ATTR_NRM ? azar() % 3 : azar() % 2;
        c->fmt[i] = (i == GXDEC_ATTR_CLR0 || i == GXDEC_ATTR_CLR1) ? azar() % 6 : azar() % 5;
        c->frac[i] = azar() % 32;
    }
}
static void conf_poner(GxRegFile* r, unsigned v, const Conf* c) {
    unsigned i;
    for (i = 0; i < GXDEC_NATTR; i++) {
        sdk_vcd(r, i, c->tipo[i]);
        if (i >= GXDEC_ATTR_POS) sdk_vat(r, v, i, c->cnt[i], c->fmt[i], c->frac[i]);
    }
}
static unsigned conf_tam(const Conf* c) {
    unsigned i, t = 0;
    for (i = 0; i < GXDEC_NATTR; i++) t += tam_esperado(i, c->tipo[i], c->cnt[i], c->fmt[i]);
    return t;
}

static void prueba_vtx(void) {
    GxRegFile* r = (GxRegFile*)calloc(1, sizeof *r);
    GxVtxAttr a[GXDEC_NATTR];
    unsigned it, v, i, malos = 0;
    semilla = UINT64_C(0x75A1);
    for (it = 0; it < 4000; it++) {
        Conf c;
        unsigned off = 0, tam;
        v = it % 8;
        conf_azar(&c);
        conf_poner(r, v, &c);
        tam = gxdec_vtx(r, v, a);
        if (tam != conf_tam(&c)) malos++;
        CHECK(gxdec_vtx(r, v, NULL) == tam);
        for (i = 0; i < GXDEC_NATTR; i++) {
            unsigned t = tam_esperado(i, c.tipo[i], c.cnt[i], c.fmt[i]);
            int ok = a[i].tipo == c.tipo[i] && a[i].tam == t && a[i].desp == off;
            if (i >= GXDEC_ATTR_POS) {
                ok = ok && a[i].fmt == c.fmt[i] && a[i].array == i - GXDEC_ATTR_POS;
                ok = ok && a[i].cnt == (c.cnt[i] ? 1u : 0u);
                if (i == GXDEC_ATTR_POS || i >= GXDEC_ATTR_TEX0) ok = ok && a[i].frac == c.frac[i];
                if (i == GXDEC_ATTR_NRM) ok = ok && a[i].nbt3 == (c.cnt[i] == 2 && c.tipo[i] >= 2);
            }
            if (!ok) malos++;
            off += t;
        }
    }
    if (malos) fprintf(stderr, "FALLO gxdec_vtx: %u discrepancias con la codificación del SDK\n", malos), fallos++;
    /* casos concretos */
    memset(r, 0, sizeof *r);
    CHECK(gxdec_vtx(r, 0, NULL) == 0);
    r->cp[0x50] = 0x1FF; /* los nueve MTXIDX */
    CHECK(gxdec_vtx(r, 0, a) == 9 && a[8].desp == 8 && a[8].tam == 1); /* TEX7MTXIDX, el último */
    r->cp[0x50] = 0x200;             /* POS directa */
    r->cp[0x75] = 0x9;               /* XYZ f32 */
    CHECK(gxdec_vtx(r, 5, NULL) == 12);
    CHECK(gxdec_vtx(r, 13, NULL) == 12); /* el VAT se toma & 7 */
    r->cp[0x75] = 0x7 << 1;              /* XY, formato 7 (inválido): como f32 */
    CHECK(gxdec_vtx(r, 5, NULL) == 8);
    r->cp[0x50] = 0x2000; /* CLR0 directa */
    r->cp[0x75] = 6u << 14; /* color 6 (inválido): 4 bytes */
    CHECK(gxdec_vtx(r, 5, NULL) == 4);
    /* NBT3 solo con índice y NBT */
    r->cp[0x50] = 3u << 11;
    r->cp[0x70] = 0x80000000u | (1u << 9);
    CHECK(gxdec_vtx(r, 0, a) == 6 && a[GXDEC_ATTR_NRM].nbt3 == 1);
    r->cp[0x70] = 0x80000000u; /* bit 31 sin NBT: un índice */
    CHECK(gxdec_vtx(r, 0, a) == 2 && a[GXDEC_ATTR_NRM].nbt3 == 0);
    r->cp[0x50] = 1u << 11; /* NBT3 directa = NBT: 9 componentes */
    r->cp[0x70] = 0x80000000u | (1u << 9) | (3u << 10);
    CHECK(gxdec_vtx(r, 0, a) == 18 && a[GXDEC_ATTR_NRM].nbt3 == 0);
    free(r);
}

/* ---- órdenes básicas ---- */
static void prueba_basicas(void) {
    static const uint32_t ident[12] = {0x3f800000, 0, 0, 0, 0, 0x3f800000, 0, 0, 0, 0, 0x3f800000, 0};
    static const uint32_t dos[2] = {1, 0};
    Fifo f = {{0}, 0};
    GxDec d;
    uint32_t i;
    f8(&f, 0x00);
    cp(&f, 0x50, 0x2200);    /* POS y CLR0 directas */
    cp(&f, 0x60, 0x1);       /* TEX0 directa */
    cp(&f, 0x70, 0x1216009); /* POS XYZ f32, CLR0 RGBA8, TEX0 ST f32: 24 bytes */
    xf(&f, 0x1008, 2, dos);
    xf(&f, 0x0000, 12, ident);
    bp(&f, 0x41, 0x00100a);
    bp(&f, 0xfe, 0x00ff00);
    bp(&f, 0x41, 0x123456); /* (00100a & ff00ff) | (123456 & 00ff00) */
    bp(&f, 0x41, 0xabcdef); /* la máscara ya volvió a ffffff */
    f8(&f, 0x44);
    f8(&f, 0x48);
    dib(&f, 0x90, 0, 3);
    for (i = 0; i < 72; i++) f8(&f, i);
    esperar("básicas", &f, NULL, GXDEC_OK,
            "NOP\n"
            "CP 50 00002200\n"
            "CP 60 00000001\n"
            "CP 70 01216009\n"
            "XF 1008 2 : 00000001 00000000\n"
            "XF 0000 12 : 3f800000 00000000 00000000 00000000 00000000 3f800000 00000000 00000000 00000000 00000000 "
            "3f800000 00000000\n"
            "BP 41 00100a\n"
            "BP fe 00ff00\n"
            "BP 41 00340a\n"
            "BP 41 abcdef\n"
            "METRICS\n"
            "INVAL\n"
            "DIBUJO TRIANGLES vat=0 n=3 vsz=24\n");
    /* registro, contadores y hash */
    gxdec_iniciar(&d, &vista);
    CHECK(d.hash == FNV0 && d.r.bp_mascara == 0xFFFFFF);
    CHECK(gxdec_run(&d, f.b, f.n, NULL, NULL) == GXDEC_OK);
    CHECK(d.r.cp[0x50] == 0x2200 && d.r.cp[0x70] == 0x1216009);
    CHECK(d.r.xf_reg[8] == 1 && d.r.xf_reg[9] == 0 && d.r.xf_mem[0] == 0x3f800000 && d.r.xf_mem[5] == 0x3f800000);
    CHECK(d.r.bp[0x41] == 0xabcdef && d.r.bp[0xfe] == 0x00ff00 && d.r.bp_mascara == 0xFFFFFF);
    CHECK(d.n_ordenes == 13 && d.n_dibujos == 1 && d.n_vertices == 3);
    CHECK(d.hash == fnv(FNV0, f.b, f.n));
    /* el hash se acumula entre llamadas */
    CHECK(gxdec_run(&d, f.b, f.n, NULL, NULL) == GXDEC_OK);
    CHECK(d.hash == fnv(fnv(FNV0, f.b, f.n), f.b, f.n) && d.n_ordenes == 26);
    /* dos 0xFE seguidas: la segunda va con la máscara de la primera (como Dolphin) */
    f.n = 0;
    bp(&f, 0xfe, 0x0000ff);
    bp(&f, 0xfe, 0xffffff);
    bp(&f, 0x20, 0x123456);
    esperar("máscara doble", &f, NULL, GXDEC_OK, "BP fe 0000ff\nBP fe 0000ff\nBP 20 000056\n");
}

/* ---- indexados, LOAD_INDX A-D y CALL_DL ---- */
static Fifo fifo_indexada;
static void ram_indexada(void) {
    uint32_t i;
    memset(ram, 0, RAM_TAM);
    for (i = 0; i < 512; i++) ram32(0x3000 + 4 * i, 0x01000000 + i);
    /* DL en 0x4000 (32 bytes con el relleno a cero): BP, un dibujo y 21 NOP */
    {
        static const uint8_t dl[16] = {0x61, 0x41, 0x00, 0x00, 0x01, 0x99, 0x00, 0x01, 0x09, 0x00, 0x01, 0, 0, 0, 0, 0};
        memcpy(ram + 0x4000, dl, sizeof dl);
    }
}
static void construir_indexada(Fifo* f) {
    f->n = 0;
    cp(f, 0x50, 0x400);       /* POS índice de 8 bits */
    cp(f, 0x60, 0x3);         /* TEX0 índice de 16 bits */
    cp(f, 0x71, 0x1200009);   /* VAT 1: POS XYZ f32, TEX0 ST f32 */
    cp(f, 0xa0, 0x80001000);  /* virtual: gxdec la pasa a física */
    cp(f, 0xb0, 12);
    cp(f, 0xa4, 0x2000);
    cp(f, 0xb4, 8);
    cp(f, 0xac, 0x3000), cp(f, 0xbc, 48);
    cp(f, 0xad, 0x3000), cp(f, 0xbd, 36);
    cp(f, 0xae, 0x3400), cp(f, 0xbe, 4);
    cp(f, 0xaf, 0x3500), cp(f, 0xbf, 16);
    indx(f, 0, 2, 12, 0x000);
    indx(f, 1, 1, 9, 0x400);
    indx(f, 2, 3, 4, 0x600);
    indx(f, 3, 0, 1, 0x67f);
    dib(f, 0x98, 1, 4);
    f8(f, 5), f16(f, 10);
    f8(f, 2), f16(f, 0);
    f8(f, 7), f16(f, 300);
    f8(f, 3), f16(f, 4);
    calldl(f, 0x80004000, 32);
    f8(f, 0x00);
    dib(f, 0xb8, 1, 0);
}

static void prueba_indexada(void) {
    Fifo* f = &fifo_indexada;
    GxDec d;
    ram_indexada();
    construir_indexada(f);
    esperar("indexada", f, NULL, GXDEC_OK,
            "CP 50 00000400\n"
            "CP 60 00000003\n"
            "CP 71 01200009\n"
            "CP a0 80001000\n"
            "CP b0 0000000c\n"
            "CP a4 00002000\n"
            "CP b4 00000008\n"
            "CP ac 00003000\n"
            "CP bc 00000030\n"
            "CP ad 00003000\n"
            "CP bd 00000024\n"
            "CP ae 00003400\n"
            "CP be 00000004\n"
            "CP af 00003500\n"
            "CP bf 00000010\n"
            "XFIDX A 0000 12 i=2 : 01000018 01000019 0100001a 0100001b 0100001c 0100001d 0100001e 0100001f 01000020 "
            "01000021 01000022 01000023\n"
            "XFIDX B 0400 9 i=1 : 01000009 0100000a 0100000b 0100000c 0100000d 0100000e 0100000f 01000010 01000011\n"
            "XFIDX C 0600 4 i=3 : 01000103 01000104 01000105 01000106\n"
            "XFIDX D 067f 1 i=0 : 01000140\n"
            "DIBUJO TRISTRIP vat=1 n=4 vsz=3 idx=POS:2-7,TEX0:0-300\n"
            "CALLDL 80004000 32\n"
            "  BP 41 000001\n"
            "  DIBUJO TRISTRIP vat=1 n=1 vsz=3 idx=POS:9-9,TEX0:1-1\n"
            /* RKO (23/10/26 17:16) — T7.5 (R1): la DL va a 32 bytes (el CP alinea el tamaño): 5 + 16 NOP */
            "  NOP\n  NOP\n  NOP\n  NOP\n  NOP\n  NOP\n  NOP\n  NOP\n  NOP\n  NOP\n  NOP\n  NOP\n  NOP\n  NOP\n  NOP\n  NOP\n"
            "  NOP\n  NOP\n  NOP\n  NOP\n  NOP\n"
            "FINDL\n"
            "NOP\n"
            "DIBUJO POINTS vat=1 n=0 vsz=3\n");
    gxdec_iniciar(&d, &vista);
    CHECK(gxdec_run(&d, f->b, f->n, NULL, NULL) == GXDEC_OK);
    CHECK(d.r.xf_mem[0] == 0x01000018 && d.r.xf_mem[11] == 0x01000023);
    CHECK(d.r.xf_mem[0x400] == 0x01000009 && d.r.xf_mem[0x408] == 0x01000011);
    CHECK(d.r.xf_mem[0x600] == 0x01000103 && d.r.xf_mem[0x603] == 0x01000106 && d.r.xf_mem[0x67f] == 0x01000140);
    CHECK(d.r.bp[0x41] == 1);
    /* el hash recorre la DL en línea: FIFO hasta el CALL_DL incluido, la DL y el resto */
    {
        uint32_t corte = f->n - 1 - 3; /* NOP + DIBUJO de 3 */
        uint64_t h = fnv(FNV0, f->b, corte);
        h = fnv(h, ram + 0x4000, 32);
        h = fnv(h, f->b + corte, f->n - corte);
        CHECK(d.hash == h);
    }
    CHECK(d.n_dibujos == 3 && d.n_vertices == 5);
}

/* ---- errores ---- */
static void prueba_errores(void) {
    Fifo f;
    GxRegFile* r = (GxRegFile*)calloc(1, sizeof *r);
    GxDec d;
    uint32_t i;
    ram_indexada();
    r->bp_mascara = 0xFFFFFF;

    f.n = 0, f8(&f, 0), f8(&f, 0), f8(&f, 0x07);
    esperar("opcode", &f, NULL, GXDEC_ERR_OPCODE, "NOP\nNOP\nERROR -1 @2\n");
    f.n = 0, f8(&f, 0xC0);
    esperar("opcode C0", &f, NULL, GXDEC_ERR_OPCODE, "ERROR -1 @0\n");
    f.n = 0, f8(&f, 0x09), f8(&f, 0x50);
    esperar("opcode 09", &f, NULL, GXDEC_ERR_OPCODE, "ERROR -1 @0\n");
    f.n = 0, f8(&f, 0), f8(&f, 0x08), f8(&f, 0x50), f8(&f, 0), f8(&f, 0);
    esperar("CP cortado", &f, NULL, GXDEC_ERR_CORTA, "NOP\nERROR -2 @1\n");
    f.n = 0, f8(&f, 0x10), f32(&f, 0x00011000), f32(&f, 1);
    esperar("XF cortado", &f, NULL, GXDEC_ERR_CORTA, "ERROR -2 @0\n");
    f.n = 0, f8(&f, 0x10), f8(&f, 0);
    esperar("XF sin cabecera", &f, NULL, GXDEC_ERR_CORTA, "ERROR -2 @0\n");
    f.n = 0, f8(&f, 0x61), f8(&f, 0x41), f8(&f, 0);
    esperar("BP cortado", &f, NULL, GXDEC_ERR_CORTA, "ERROR -2 @0\n");
    f.n = 0, f8(&f, 0x20), f16(&f, 0);
    esperar("INDX cortado", &f, NULL, GXDEC_ERR_CORTA, "ERROR -2 @0\n");
    f.n = 0, f8(&f, 0x40), f32(&f, 0x4000);
    esperar("CALLDL cortado", &f, NULL, GXDEC_ERR_CORTA, "ERROR -2 @0\n");
    f.n = 0, f8(&f, 0x90), f8(&f, 0);
    esperar("dibujo sin n", &f, NULL, GXDEC_ERR_CORTA, "ERROR -2 @0\n");
    f.n = 0, cp(&f, 0x50, 0x200), cp(&f, 0x70, 0x9), dib(&f, 0x90, 0, 2);
    for (i = 0; i < 20; i++) f8(&f, 0);
    esperar("dibujo cortado", &f, NULL, GXDEC_ERR_CORTA, "CP 50 00000200\nCP 70 00000009\nERROR -2 @c\n");

    f.n = 0, calldl(&f, 0x00100000, 32);
    esperar("DL fuera", &f, NULL, GXDEC_ERR_MEMORIA, "ERROR -3 @0\n");
    /* RKO (23/10/26 17:16) — T7.5 (R1): el CP no mira los 5 bits bajos de dirección y tamaño (Dolphin: & ~31). Las DL de
     * estas pruebas son de 32 bytes y la orden cortada va pegada al final del bloque */
    f.n = 0, calldl(&f, RAM_TAM - 32, 64);
    esperar("DL fuera por 32", &f, NULL, GXDEC_ERR_MEMORIA, "ERROR -3 @0\n");
    f.n = 0, calldl(&f, RAM_TAM - 8, 9);
    esperar("DL de menos de 32", &f, NULL, GXDEC_OK, "CALLDL 0000ffe0 0\nFINDL\n");
    f.n = 0, calldl(&f, RAM_TAM - 31, 63);
    esperar("DL desalineada al final", &f, NULL, GXDEC_OK, nops("CALLDL 0000ffe0 32\n", 32, "FINDL\n"));
    f.n = 0, calldl(&f, RAM_TAM, 0);
    esperar("DL vacía al final", &f, NULL, GXDEC_OK, "CALLDL 00010000 0\nFINDL\n");
    memset(ram + 0x4400, 0, 64);
    ram[0x4400] = 0x61, ram[0x4401] = 0x41, ram[0x4404] = 0x07, ram[0x4420] = 0x48;
    f.n = 0, calldl(&f, 0x4410, 0x3f), calldl(&f, 0x80004400, 0x1f);
    esperar("DL desalineada", &f, NULL, GXDEC_OK,
            nops("CALLDL 00004400 32\n  BP 41 000007\n", 27, "FINDL\nCALLDL 80004400 0\nFINDL\n"));
    gxdec_iniciar(&d, &vista);
    CHECK(gxdec_run(&d, f.b, f.n, NULL, NULL) == GXDEC_OK && d.r.bp[0x41] == 7);
    CHECK(d.hash == fnv(fnv(fnv(FNV0, f.b, 9), ram + 0x4400, 32), f.b + 9, 9) && d.n_ordenes == 1 + 28 + 1);
    /* DL anidada: NOP y CALL_DL dentro de la lista */
    {
        static const uint8_t dl[10] = {0x00, 0x40, 0x00, 0x00, 0x41, 0x00, 0x00, 0x00, 0x00, 0x10};
        memset(ram + 0x4100, 0, 32);
        memcpy(ram + 0x4100, dl, sizeof dl);
    }
    f.n = 0, calldl(&f, 0x4100, 32);
    esperar("DL anidada", &f, NULL, GXDEC_ERR_DL_ANIDADA, "CALLDL 00004100 32\n  NOP\n  ERROR -4 @1\n");
    gxdec_iniciar(&d, &vista);
    CHECK(gxdec_run(&d, f.b, f.n, NULL, NULL) == GXDEC_ERR_DL_ANIDADA && d.err_pos == 1 && d.err_prof == 1);
    /* orden cortada dentro de la DL (CP en el byte 30 de 32) */
    memset(ram + 0x4200, 0, 32);
    ram[0x4200 + 30] = 0x08, ram[0x4200 + 31] = 0x50;
    f.n = 0, calldl(&f, 0x4200, 32), f8(&f, 0);
    esperar("cortada en la DL", &f, NULL, GXDEC_ERR_CORTA, nops("CALLDL 00004200 32\n", 30, "  ERROR -2 @1e\n"));
    /* CALL_DL cortado dentro de una DL: primero se mira que quepa */
    memset(ram + 0x4300, 0, 32);
    ram[0x4300 + 29] = 0x40;
    f.n = 0, calldl(&f, 0x4300, 32);
    esperar("CALLDL cortado en la DL", &f, NULL, GXDEC_ERR_CORTA, nops("CALLDL 00004300 32\n", 29, "  ERROR -2 @1d\n"));
    /* LOAD_INDX fuera de la vista */
    f.n = 0, cp(&f, 0xac, 0xfff0), cp(&f, 0xbc, 4), indx(&f, 0, 2, 4, 0);
    esperar("INDX fuera", &f, NULL, GXDEC_ERR_MEMORIA, "CP ac 0000fff0\nCP bc 00000004\nERROR -3 @c\n");
    f.n = 0, cp(&f, 0xac, 0xfff0), cp(&f, 0xbc, 4), indx(&f, 0, 2, 2, 0);
    esperar("INDX justo", &f, NULL, GXDEC_OK,
            "CP ac 0000fff0\nCP bc 00000004\nXFIDX A 0000 2 i=2 : 00000000 00000000\n");
    /* array de un dibujo fuera de la vista: [física(mín), física(máx) + elemento); POS XYZ f32 = 12 bytes */
    f.n = 0, cp(&f, 0x50, 0x400), cp(&f, 0x70, 0x9), cp(&f, 0xa0, 0xfff0), cp(&f, 0xb0, 12);
    dib(&f, 0x90, 0, 3), f8(&f, 0), f8(&f, 1), f8(&f, 0);
    esperar("array fuera", &f, NULL, GXDEC_ERR_MEMORIA,
            "CP 50 00000400\nCP 70 00000009\nCP a0 0000fff0\nCP b0 0000000c\nERROR -3 @18\n");
    f.b[f.n - 2] = 0;
    esperar("array justo", &f, NULL, GXDEC_OK,
            "CP 50 00000400\nCP 70 00000009\nCP a0 0000fff0\nCP b0 0000000c\n"
            "DIBUJO TRIANGLES vat=0 n=3 vsz=1 idx=POS:0-0\n");
    /* RKO (23/10/26 17:19) — T7.5 (R1): el elemento acaba 1 byte después de la vista (0xfff5 + 12 = 0x10001) y justo en ella */
    f.n = 0, cp(&f, 0x50, 0x400), cp(&f, 0x70, 0x9), cp(&f, 0xa0, 0xfff5), cp(&f, 0xb0, 12);
    dib(&f, 0x90, 0, 1), f8(&f, 0);
    esperar("array fuera por 1", &f, NULL, GXDEC_ERR_MEMORIA,
            "CP 50 00000400\nCP 70 00000009\nCP a0 0000fff5\nCP b0 0000000c\nERROR -3 @18\n");
    f.b[17] = 0xf4;
    esperar("array justo por 1", &f, NULL, GXDEC_OK,
            "CP 50 00000400\nCP 70 00000009\nCP a0 0000fff4\nCP b0 0000000c\n"
            "DIBUJO TRIANGLES vat=0 n=1 vsz=1 idx=POS:0-0\n");
    /* el paso es de 8 bits: 0x10c = 12; el elemento de NBT3 es el de NBT (9 · 2 bytes) */
    f.n = 0, cp(&f, 0x50, 0x1000), cp(&f, 0x70, 0x80000E00), cp(&f, 0xa1, 0x8000ffd0), cp(&f, 0xb1, 0x10c);
    dib(&f, 0x90, 0, 1), f8(&f, 1), f8(&f, 0), f8(&f, 2);
    esperar("paso de 8 bits", &f, NULL, GXDEC_OK,
            "CP 50 00001000\nCP 70 80000e00\nCP a1 8000ffd0\nCP b1 0000010c\n"
            "DIBUJO TRIANGLES vat=0 n=1 vsz=3 idx=NRM:0-2\n");
    f.b[f.n - 1] = 3; /* 0xffd0 + 3 · 12 + 18 = 0x10006 */
    esperar("NBT3 fuera", &f, NULL, GXDEC_ERR_MEMORIA,
            "CP 50 00001000\nCP 70 80000e00\nCP a1 8000ffd0\nCP b1 0000010c\nERROR -3 @18\n");
    f.n = 0, cp(&f, 0xad, 0xfff0), cp(&f, 0xbd, 0x304), indx(&f, 1, 2, 2, 0x400);
    esperar("INDX paso de 8 bits", &f, NULL, GXDEC_OK,
            "CP ad 0000fff0\nCP bd 00000304\nXFIDX B 0400 2 i=2 : 00000000 00000000\n");
    f.n = 0, cp(&f, 0xad, 0x3ffffff0), cp(&f, 0xbd, 0x20), indx(&f, 1, 1, 1, 0);
    esperar("INDX sin dar la vuelta", &f, NULL, GXDEC_ERR_MEMORIA, "CP ad 3ffffff0\nCP bd 00000020\nERROR -3 @c\n");
    /* con registro inicial: el dibujo usa el VCD de antes */
    r->cp[0x50] = 0x200, r->cp[0x77] = 0x9;
    f.n = 0, dib(&f, 0xa8, 7, 1);
    for (i = 0; i < 12; i++) f8(&f, 0);
    esperar("registro inicial", &f, r, GXDEC_OK, "DIBUJO LINES vat=7 n=1 vsz=12\n");
    free(r);
}

/* ---- NBT3, colores, prims y VAT ---- */
static void prueba_nbt3(void) {
    Fifo f = {{0}, 0};
    cp(&f, 0x50, 0x1A00);      /* POS directa, NRM índice de 16 bits */
    cp(&f, 0x72, 0x80000E06);  /* VAT 2: POS XY s16, NRM NBT3 s16 */
    cp(&f, 0xa1, 0x5000), cp(&f, 0xb1, 6);
    dib(&f, 0x80, 2, 2);
    f16(&f, 1), f16(&f, 2), f16(&f, 1), f16(&f, 2), f16(&f, 3);
    f16(&f, 3), f16(&f, 4), f16(&f, 0), f16(&f, 5), f16(&f, 4);
    cp(&f, 0x72, 0x00000E06); /* sin el bit 31: un índice */
    dib(&f, 0x88, 2, 1), f32(&f, 0), f16(&f, 7);
    cp(&f, 0x50, 0x1200);     /* NRM índice de 8 bits */
    cp(&f, 0x72, 0x80000E06);
    dib(&f, 0x90, 2, 1), f32(&f, 0), f8(&f, 8), f8(&f, 1), f8(&f, 3);
    cp(&f, 0x50, 0x0A00);     /* NRM directa NBT f32 (el bit 31 no cuenta) */
    cp(&f, 0x73, 0x80001206);
    dib(&f, 0x98, 3, 1), f32(&f, 0);
    {
        int i;
        for (i = 0; i < 9; i++) f32(&f, 0x3f800000);
    }
    esperar("NBT3", &f, NULL, GXDEC_OK,
            "CP 50 00001a00\nCP 72 80000e06\nCP a1 00005000\nCP b1 00000006\n"
            "DIBUJO QUADS vat=2 n=2 vsz=10 idx=NRM:0-5\n"
            "CP 72 00000e06\n"
            "DIBUJO QUADS2 vat=2 n=1 vsz=6 idx=NRM:7-7\n"
            "CP 50 00001200\nCP 72 80000e06\n"
            "DIBUJO TRIANGLES vat=2 n=1 vsz=7 idx=NRM:1-8\n"
            "CP 50 00000a00\nCP 73 80001206\n"
            "DIBUJO TRISTRIP vat=3 n=1 vsz=40\n");
}

static void prueba_colores(void) {
    Fifo f = {{0}, 0};
    unsigned fm, k;
    for (fm = 0; fm < 6; fm++) {
        cp(&f, 0x50, 0x2000), cp(&f, 0x74, (fm << 14) | ((fm & 1u) << 13)); /* CLR0, con y sin alfa */
        dib(&f, 0xa8, 4, 1);
        for (k = 0; k < (unsigned[]){2, 3, 4, 2, 3, 4}[fm]; k++) f8(&f, 0xff);
        cp(&f, 0x50, 0x8000), cp(&f, 0x74, fm << 18); /* CLR1 */
        dib(&f, 0xb0, 4, 1);
        for (k = 0; k < (unsigned[]){2, 3, 4, 2, 3, 4}[fm]; k++) f8(&f, 0xee);
    }
    esperar("colores", &f, NULL, GXDEC_OK,
            "CP 50 00002000\nCP 74 00000000\nDIBUJO LINES vat=4 n=1 vsz=2\n"
            "CP 50 00008000\nCP 74 00000000\nDIBUJO LINESTRIP vat=4 n=1 vsz=2\n"
            "CP 50 00002000\nCP 74 00006000\nDIBUJO LINES vat=4 n=1 vsz=3\n"
            "CP 50 00008000\nCP 74 00040000\nDIBUJO LINESTRIP vat=4 n=1 vsz=3\n"
            "CP 50 00002000\nCP 74 00008000\nDIBUJO LINES vat=4 n=1 vsz=4\n"
            "CP 50 00008000\nCP 74 00080000\nDIBUJO LINESTRIP vat=4 n=1 vsz=4\n"
            "CP 50 00002000\nCP 74 0000e000\nDIBUJO LINES vat=4 n=1 vsz=2\n"
            "CP 50 00008000\nCP 74 000c0000\nDIBUJO LINESTRIP vat=4 n=1 vsz=2\n"
            "CP 50 00002000\nCP 74 00010000\nDIBUJO LINES vat=4 n=1 vsz=3\n"
            "CP 50 00008000\nCP 74 00100000\nDIBUJO LINESTRIP vat=4 n=1 vsz=3\n"
            "CP 50 00002000\nCP 74 00016000\nDIBUJO LINES vat=4 n=1 vsz=4\n"
            "CP 50 00008000\nCP 74 00140000\nDIBUJO LINESTRIP vat=4 n=1 vsz=4\n");
}

static void prueba_prims_vat(void) {
    static const char* const prim[8] = {"QUADS", "QUADS2", "TRIANGLES", "TRISTRIP", "TRIFAN", "LINES", "LINESTRIP", "POINTS"};
    GxRegFile* r = (GxRegFile*)calloc(1, sizeof *r);
    Conf c[8];
    Fifo f = {{0}, 0};
    char esp[8192], *e = esp;
    unsigned v, p, k;
    semilla = UINT64_C(0x5CA4);
    /* todos los atributos directos; cada VAT con sus formatos */
    for (v = 0; v < 8; v++) {
        unsigned i;
        conf_azar(&c[v]);
        for (i = 0; i < GXDEC_NATTR; i++) c[v].tipo[i] = 1;
        if (c[v].cnt[GXDEC_ATTR_NRM] == 2) c[v].cnt[GXDEC_ATTR_NRM] = 1;
        conf_poner(r, v, &c[v]);
    }
    r->bp_mascara = 0xFFFFFF;
    for (v = 0; v < 8; v++)
        for (p = 0; p < 8; p++) {
            unsigned t = conf_tam(&c[v]);
            dib(&f, 0x80 + 8 * p, v, 1);
            for (k = 0; k < t; k++) f8(&f, k);
            e += sprintf(e, "DIBUJO %s vat=%u n=1 vsz=%u\n", prim[p], v, t);
        }
    esperar("8 prims × 8 VAT", &f, r, GXDEC_OK, esp);
    free(r);
}

/* ---- XF largos y en los bordes ---- */
static void prueba_xf(void) {
    static uint32_t w[16];
    Fifo f = {{0}, 0};
    GxDec d;
    unsigned i;
    for (i = 0; i < 16; i++) w[i] = 0x100 + i;
    xf(&f, 0x1000, 16, w);
    xf(&f, 0x1050, 16, w); /* 0x1058-0x105F no existen */
    xf(&f, 0x067e, 4, w);  /* 0x680-0x681 tampoco */
    xf(&f, 0x0500, 3, w);
    xf(&f, 0x2000, 1, w);
    gxdec_iniciar(&d, &vista);
    CHECK(gxdec_run(&d, f.b, f.n, NULL, NULL) == GXDEC_OK);
    CHECK(d.r.xf_reg[0] == 0x100 && d.r.xf_reg[15] == 0x10f && d.r.xf_reg[0x50] == 0x100 && d.r.xf_reg[0x57] == 0x107);
    CHECK(d.r.xf_mem[0x67e] == 0x100 && d.r.xf_mem[0x67f] == 0x101);
    CHECK(d.r.xf_mem[0x500] == 0x100 && d.r.xf_mem[0x502] == 0x102);
    /* RKO (23/10/26 17:21) — T7.5 (R1): XF 0x1058 no escribe tras xf_reg (el último campo del registro: ni ASan ni UBSan lo
     * ven, porque cae en el relleno de GxDec antes de mem): ese relleno sigue a cero tras gxdec_iniciar */
    {
        const unsigned char* q = (const unsigned char*)&d + offsetof(GxDec, r) + sizeof(GxRegFile);
        size_t k, hueco = offsetof(GxDec, mem) - (offsetof(GxDec, r) + sizeof(GxRegFile));
        for (k = 0; k < hueco; k++) CHECK(q[k] == 0);
        CHECK(d.mem.base == ram && d.mem.size == RAM_TAM);
    }
    /* la cuenta es de 4 bits: cabecera FFFF0010 = 16 palabras en 0x0010 */
    f.n = 0, f32(&f, 0x10ffff00), f8(&f, 0x10);
    for (i = 0; i < 16; i++) f32(&f, i);
    {
        int rc;
        char* s = volcar(f.b, f.n, NULL, &rc);
        CHECK(rc == GXDEC_OK && s != NULL &&
              strcmp(s, "XF 0010 16 : 00000000 00000001 00000002 00000003 00000004 00000005 00000006 00000007 00000008 "
                        "00000009 0000000a 0000000b 0000000c 0000000d 0000000e 0000000f\n") == 0);
        free(s);
        s = volcar(f.b, f.n - 1, NULL, &rc);
        CHECK(rc == GXDEC_ERR_CORTA && s != NULL && strcmp(s, "ERROR -2 @0\n") == 0);
        free(s);
    }
}

/* ---- gxdec_texto: truncado como snprintf ---- */
static void prueba_texto(void) {
    GxCmd c;
    char b[8];
    memset(&c, 0, sizeof c);
    c.tipo = GXDEC_BP, c.reg = 0x41, c.valor = 0x10;
    CHECK(gxdec_texto(&c, NULL, 0) == 12);
    CHECK(gxdec_texto(&c, b, 5) == 12 && strcmp(b, "BP 4") == 0);
    CHECK(gxdec_texto(&c, b, 1) == 12 && b[0] == '\0');
    c.prof = 1;
    CHECK(gxdec_texto(&c, b, sizeof b) == 14 && strcmp(b, "  BP 41") == 0);
    c.tipo = GXDEC_FIN_DL, c.prof = 0;
    CHECK(gxdec_texto(&c, b, sizeof b) == 5 && strcmp(b, "FINDL") == 0);
}

/* ---- el visitante: parar y ver el registro ya actualizado ---- */
static int vis_parar(void* ud, const GxRegFile* r, const GxCmd* c) {
    int* n = (int*)ud;
    if (c->tipo == GXDEC_CP && r->cp[c->reg] != c->valor) return 99; /* el registro ya incluye la orden */
    if (c->tipo == GXDEC_BP && r->bp[c->reg] != c->valor) return 98;
    return ++*n == 3 ? 7 : 0;
}
static void prueba_visitante(void) {
    Fifo f = {{0}, 0};
    GxDec d;
    int n = 0;
    cp(&f, 0x50, 1), bp(&f, 0x41, 2), cp(&f, 0x60, 3), cp(&f, 0x70, 4);
    gxdec_iniciar(&d, &vista);
    CHECK(gxdec_run(&d, f.b, f.n, vis_parar, &n) == 7 && n == 3);
    CHECK(d.r.cp[0x60] == 3 && d.r.cp[0x70] == 0); /* parado tras la tercera */
    /* parar en el CALL_DL no entra en la lista */
    ram_indexada();
    f.n = 0, f8(&f, 0), f8(&f, 0), calldl(&f, 0x4000, 16);
    n = 0;
    gxdec_iniciar(&d, &vista);
    CHECK(gxdec_run(&d, f.b, f.n, vis_parar, &n) == 7 && d.r.bp[0x41] == 0);
    CHECK(gxdec_run(&d, NULL, 5, NULL, NULL) == GXDEC_OK);
}

/* ---- backend nulo ---- */
static void prueba_backend(void) {
    char ruta[1024];
    GxBackendConfig cfg = {NULL, NULL};
    GxRegFile* cero = (GxRegFile*)calloc(1, sizeof *cero);
    Fifo f1 = {{0}, 0}, f2 = {{0}, 0}, f3 = {{0}, 0};
    char* s;
    unsigned i;
    cero->bp_mascara = 0xFFFFFF;
    snprintf(ruta, sizeof ruta, "%s/prueba_gxdec_nulo.txt", carpeta);
    cfg.volcado = ruta;
    CHECK(strcmp(gx_backend_nulo.nombre, "nulo") == 0);
    CHECK(gx_backend_nulo.iniciar(&cfg) == 0);
    cp(&f1, 0x50, 0x200), cp(&f1, 0x70, 0x9), dib(&f1, 0x90, 0, 1);
    for (i = 0; i < 12; i++) f8(&f1, i);
    dib(&f2, 0x90, 0, 1); /* el VCD y el VAT siguen del frame anterior */
    for (i = 0; i < 12; i++) f8(&f2, i);
    dib(&f3, 0x90, 0, 1); /* tras restaurar un registro a cero: vsz 0 */
    CHECK(gx_backend_nulo.enviar(f1.b, f1.n, &vista) == GXDEC_OK);
    CHECK(gx_backend_nulo.hash_frame() == fnv(FNV0, f1.b, f1.n));
    gx_backend_nulo.presentar();
    CHECK(gx_backend_nulo.enviar(f2.b, f2.n, &vista) == GXDEC_OK);
    CHECK(gx_backend_nulo.hash_frame() == fnv(FNV0, f2.b, f2.n));
    gx_backend_nulo.restaurar(cero);
    CHECK(gx_backend_nulo.enviar(f3.b, f3.n, &vista) == GXDEC_OK);
    CHECK(gx_backend_nulo.enviar(f1.b, 5, NULL) == GXDEC_ERR_CORTA);
    gx_backend_nulo.cerrar();
    s = leer_fichero(ruta);
    CHECK(s != NULL && strcmp(s,
                              "FRAME 0\nCP 50 00000200\nCP 70 00000009\nDIBUJO TRIANGLES vat=0 n=1 vsz=12\n"
                              "FRAME 1\nDIBUJO TRIANGLES vat=0 n=1 vsz=12\n"
                              "FRAME 2\nDIBUJO TRIANGLES vat=0 n=1 vsz=0\n"
                              "FRAME 3\nERROR -2 @0\n") == 0);
    if (s != NULL && fallos) fprintf(stderr, "volcado del backend nulo:\n%s", s);
    free(s);
    /* RKO (23/10/26 17:19) — T7.5 (R1): el backend usa la vista que se le pasa en cada frame y sangra el ERROR de dentro de
     * una DL (CP cortado en el byte 30 de una DL de 32) */
    memset(ram + 0x4600, 0, 64);
    ram[0x4600] = 0x48, ram[0x4620 + 30] = 0x08, ram[0x4620 + 31] = 0x50;
    f1.n = 0, calldl(&f1, 0x80004600, 32);
    f2.n = 0, calldl(&f2, 0x80004620, 32);
    CHECK(gx_backend_nulo.iniciar(&cfg) == 0);
    CHECK(gx_backend_nulo.enviar(f1.b, f1.n, &vista) == GXDEC_OK);
    CHECK(gx_backend_nulo.hash_frame() == fnv(fnv(FNV0, f1.b, f1.n), ram + 0x4600, 32));
    CHECK(gx_backend_nulo.enviar(f2.b, f2.n, &vista) == GXDEC_ERR_CORTA);
    gx_backend_nulo.cerrar();
    s = leer_fichero(ruta);
    {
        static char esp[4096];
        snprintf(esp, sizeof esp, "FRAME 0\n%sFRAME 1\n%s", nops("CALLDL 80004600 32\n  INVAL\n", 31, "FINDL\n"),
                 "CALLDL 80004620 32\n");
        strcat(esp, nops("", 30, "  ERROR -2 @1e\n"));
        CHECK(s != NULL && strcmp(s, esp) == 0);
        if (s != NULL && strcmp(s, esp) != 0) fprintf(stderr, "volcado del backend nulo (DL):\n%s", s);
    }
    free(s);
    /* sin volcado */
    CHECK(gx_backend_nulo.iniciar(NULL) == 0);
    CHECK(gx_backend_nulo.enviar(f1.b, f1.n, &vista) == GXDEC_OK);
    gx_backend_nulo.cerrar();
    free(cero);
}

/* =========================================================================================================== */
/* fuzz: nada se lee fuera de la FIFO ni de la vista; el hash es el de las órdenes vistas; mismo resultado dos veces */
typedef struct Fz {
    const uint8_t* fifo;
    uint32_t len;
    const GxMemView* m;
    uint64_t hash;
    uint32_t ordenes;
    int malo;
    const uint8_t* dl;
    uint32_t dl_tam;
} Fz;

static int dentro(const uint8_t* p, uint64_t n, const uint8_t* ini, uint64_t tam) {
    return p >= ini && (uint64_t)(p - ini) <= tam && n <= tam - (uint64_t)(p - ini);
}

static int vis_fuzz(void* ud, const GxRegFile* r, const GxCmd* c) {
    Fz* z = (Fz*)ud;
    const uint8_t* ini = c->prof ? z->dl : z->fifo;
    uint32_t tam = c->prof ? z->dl_tam : z->len;
    if (c->tipo == GXDEC_FIN_DL) return 0;
    if (c->prof > 1) z->malo |= 1;
    if (!dentro(c->bytes, c->len, ini, tam) || c->bytes != ini + c->pos) z->malo |= 2;
    z->hash = fnv(z->hash, c->bytes, c->len);
    z->ordenes++;
    switch (c->tipo) {
    case GXDEC_XF:
        if (!dentro(c->xf_datos, 4u * c->xf_n, c->bytes, c->len) || c->xf_n < 1 || c->xf_n > 16) z->malo |= 4;
        break;
    case GXDEC_XF_INDX:
        if (!dentro(c->xf_datos, 4u * c->xf_n, z->m->base, z->m->size) || c->xf_n < 1 || c->xf_n > 16) z->malo |= 8;
        break;
    case GXDEC_CALL_DL:
        z->dl = gxdec_host(z->m, c->dl_dir, c->dl_tam);
        z->dl_tam = c->dl_tam;
        if (z->dl == NULL) z->malo |= 16;
        break;
    case GXDEC_DIBUJO: {
        unsigned i;
        GxVtxAttr a[GXDEC_NATTR];
        if (gxdec_vtx(r, c->vat, a) != c->vsz || c->len != 3u + (uint32_t)c->nvtx * c->vsz) z->malo |= 32;
        if (!dentro(c->vtx, (uint64_t)c->nvtx * c->vsz, c->bytes, c->len)) z->malo |= 64;
        for (i = GXDEC_ATTR_POS; i < GXDEC_NATTR; i++) {
            int indexado = a[i].tipo >= 2 && c->nvtx > 0;
            if (indexado != (c->idx_min[i] <= c->idx_max[i])) z->malo |= 128;
            if (indexado) { /* lo que lee el hardware cabe en la vista */
                uint64_t base = r->cp[0xA0 + a[i].array] & 0x3FFFFFFFu, paso = r->cp[0xB0 + a[i].array] & 0xFFu;
                uint64_t ini = base + c->idx_min[i] * paso;
                uint64_t fin = base + c->idx_max[i] * paso + tam_esperado(i, 1, a[i].cnt, a[i].fmt);
                if (fin > z->m->size || ini > fin) z->malo |= 256;
            }
        }
        break;
    }
    default: break;
    }
    {
        char linea[256];
        int k = gxdec_texto(c, linea, sizeof linea);
        if (k <= 0 || (k < (int)sizeof linea && (int)strlen(linea) != k)) z->malo |= 512;
    }
    return 0;
}

/* una orden plausible al azar (para llegar más hondo que con bytes sueltos) */
static void orden_azar(Fifo* f, uint32_t max) {
    uint32_t k = azar() % 16, i, n;
    if (f->n + 64 > max) return;
    switch (k) {
    case 0: f8(f, azar()); break;
    case 1: f8(f, 0); break;
    case 2:
    case 3: {
        static const uint8_t regs[] = {0x50, 0x60, 0x70, 0x71, 0x80, 0x90, 0xA0, 0xA1, 0xA2, 0xA4, 0xAC, 0xAD,
                                       0xB0, 0xB1, 0xB2, 0xB4, 0xBC, 0xBD, 0x30, 0x40};
        cp(f, regs[azar() % sizeof regs], azar() % 4 ? azar() & 0xFFFF : azar());
        break;
    }
    case 4:
        n = 1 + azar() % 6;
        f8(f, 0x10), f32(f, azar() % 8 ? ((n - 1) << 16) | (azar() & 0x10FF) : azar());
        for (i = 0; i < n; i++) f32(f, azar());
        break;
    case 5:
    case 6: bp(f, azar() % 3 ? 0xFE : azar() & 0xFF, azar()); break;
    case 7: f8(f, 0x20 + 8 * (azar() % 4)), f32(f, azar() % 2 ? azar() & 0x000FFFFF : azar()); break;
    case 8: calldl(f, azar() % 4 ? azar() & 0xFFF : azar(), azar() % 4 ? azar() % 64 : azar()); break;
    case 9: f8(f, 0x44 + 4 * (azar() % 2)); break;
    default:
        n = azar() % 4;
        f8(f, 0x80 | (azar() & 0x3F)), f16(f, n);
        n = azar() % 40;
        for (i = 0; i < n; i++) f8(f, azar() % 3 ? azar() & 0x7 : azar());
        break;
    }
}

static int fuzz_uno(const uint8_t* fifo, uint32_t len, const GxMemView* m, const GxRegFile* ini, int* rc_out) {
    GxDec* d = (GxDec*)malloc(sizeof *d);
    Fz z;
    int rc, rc2, malo;
    uint64_t h;
    memset(&z, 0, sizeof z);
    z.fifo = fifo, z.len = len, z.m = m, z.hash = FNV0;
    gxdec_iniciar(d, m);
    if (ini) d->r = *ini;
    rc = gxdec_run(d, fifo, len, vis_fuzz, &z);
    malo = z.malo;
    if (rc > 0 || rc < GXDEC_ERR_DL_ANIDADA) malo |= 1024;
    if (z.hash != d->hash || z.ordenes != d->n_ordenes) malo |= 2048;
    if (rc != GXDEC_OK && d->err_pos >= (d->err_prof ? z.dl_tam : len)) malo |= 4096;
    h = d->hash;
    gxdec_iniciar(d, m);
    if (ini) d->r = *ini;
    rc2 = gxdec_run(d, fifo, len, NULL, NULL);
    if (rc2 != rc || d->hash != h) malo |= 8192;
    free(d);
    *rc_out = rc;
    return malo;
}

static void prueba_fuzz(void) {
    enum { VISTA = 4096 };
    GxMemView m;
    uint8_t* mv = (uint8_t*)malloc(VISTA);
    GxRegFile* ini = (GxRegFile*)calloc(1, sizeof *ini);
    unsigned it, i, cuenta[6] = {0}, malos = 0, primer = 0;
    m.base = mv, m.size = VISTA;
    semilla = UINT64_C(0x00F1F0F1F0);
    /* RAM: órdenes al azar (las DL decodifican más hondo) */
    for (it = 0; it < 20000; it++) {
        Fifo f;
        uint8_t* b;
        int rc, malo;
        uint32_t len;
        if (it % 500 == 0) {
            Fifo r;
            r.n = 0;
            while (r.n < VISTA - 64) orden_azar(&r, VISTA);
            memcpy(mv, r.b, r.n);
            for (i = r.n; i < VISTA; i++) mv[i] = (uint8_t)azar();
        }
        /* registro inicial: a veces a cero, a veces con VCD/VAT/arrays al azar */
        memset(ini, 0, sizeof *ini);
        ini->bp_mascara = 0xFFFFFF;
        if (it % 3) {
            ini->cp[0x50] = azar() & 0x1FFFF, ini->cp[0x60] = azar() & 0xFFFF;
            for (i = 0; i < 8; i++)
                ini->cp[0x70 + i] = azar(), ini->cp[0x80 + i] = azar(), ini->cp[0x90 + i] = azar();
            for (i = 0; i < 16; i++) ini->cp[0xA0 + i] = azar() & 0xFFF, ini->cp[0xB0 + i] = azar() % 32;
        }
        f.n = 0;
        if (it % 2) {
            len = azar() % 257;
            for (i = 0; i < len; i++) f8(&f, azar());
        } else {
            uint32_t tope = 32 + azar() % 400;
            while (f.n + 64 <= tope) orden_azar(&f, sizeof f.b);
            if (azar() % 4 == 0 && f.n) f.n = azar() % f.n; /* cortada en cualquier sitio */
        }
        len = f.n;
        b = (uint8_t*)malloc(len ? len : 1);
        memcpy(b, f.b, len);
        malo = fuzz_uno(len ? b : NULL, len, &m, ini, &rc);
        free(b);
        cuenta[-rc <= 4 && rc <= 0 ? -rc : 5]++;
        if (malo) {
            if (!malos) primer = it;
            malos++;
        }
    }
    /* mutaciones de la FIFO indexada (con su RAM de 64 KiB y la DL en 0x4000) */
    ram_indexada();
    construir_indexada(&fifo_indexada);
    semilla = UINT64_C(0x3A7E);
    for (it = 0; it < 10000; it++) {
        Fifo f = fifo_indexada;
        uint8_t* b;
        uint8_t dl[16];
        int rc, malo;
        unsigned k = 1 + azar() % 4;
        memcpy(dl, ram + 0x4000, 16);
        for (i = 0; i < k; i++) {
            switch (azar() % 5) {
            case 0: f.b[azar() % f.n] = (uint8_t)azar(); break;
            case 1: f.b[azar() % f.n] ^= (uint8_t)(1u << (azar() % 8)); break;
            case 2: f.n = azar() % (f.n + 1); if (f.n == 0) f.n = 1; break;
            case 3: ram[0x4000 + azar() % 16] = (uint8_t)azar(); break;
            default: { /* inserta de 1 a 8 bytes al azar */
                uint32_t p = azar() % f.n, q = 1 + azar() % 8, j;
                if (f.n + q <= sizeof f.b) {
                    memmove(f.b + p + q, f.b + p, f.n - p);
                    for (j = 0; j < q; j++) f.b[p + j] = (uint8_t)azar();
                    f.n += q;
                }
            }
            }
        }
        b = (uint8_t*)malloc(f.n);
        memcpy(b, f.b, f.n);
        malo = fuzz_uno(b, f.n, &vista, NULL, &rc);
        free(b);
        memcpy(ram + 0x4000, dl, 16);
        cuenta[-rc <= 4 && rc <= 0 ? -rc : 5]++;
        if (malo) {
            if (!malos) primer = 20000 + it;
            malos++;
        }
    }
    printf("fuzz: 30000 búferes; OK %u, OPCODE %u, CORTA %u, MEMORIA %u, DL_ANIDADA %u, otros %u\n", cuenta[0], cuenta[1],
           cuenta[2], cuenta[3], cuenta[4], cuenta[5]);
    if (malos) fprintf(stderr, "FALLO fuzz: %u búferes con invariantes rotos (el primero, %u)\n", malos, primer), fallos++;
    CHECK(cuenta[5] == 0);
    for (i = 0; i < 5; i++) CHECK(cuenta[i] > 0); /* el fuzz llega a cada resultado */
    free(mv);
    free(ini);
}

int main(int argc, char** argv) {
    if (argc > 1) carpeta = argv[1];
    ram = (uint8_t*)calloc(1, RAM_TAM);
    vista.base = ram, vista.size = RAM_TAM;
    prueba_host();
    prueba_vtx();
    prueba_basicas();
    prueba_indexada();
    prueba_errores();
    prueba_nbt3();
    prueba_colores();
    prueba_prims_vat();
    prueba_xf();
    prueba_texto();
    prueba_visitante();
    prueba_backend();
    prueba_fuzz();
    free(ram);
    if (fallos) {
        fprintf(stderr, "test_gxdec: %d fallos\n", fallos);
        return 1;
    }
    printf("test_gxdec: OK\n");
    return 0;
}
