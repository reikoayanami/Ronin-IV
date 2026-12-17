/* RKO (27/11/26 22:53) — T9.9a (B): el ORÁCULO INDEPENDIENTE de triángulos de gxpaq (ADR 008, fila T9.9a y «Verificación»; reglas del tramo en
 * build/t99a/REGLAS.md, «El contrato entre A y B»). Escrito sin leer port/src/gfx/gxpaq.c: solo con gxdec.h (el decodificador común, que entrega
 * las órdenes y el registro), la semántica de GX citada en gxpaq_oraculo.c (YAGCD, el SDK de libs/dolphin, docs/f7/imagen.md) y el contrato.
 *
 * Por frame recorre la FIFO con su propio GxDec y saca la FORMA CANÓNICA: cada primitivo (triángulo, línea o punto) en orden de dibujo y, dentro
 * del dibujo, en el orden en que el hardware los rasteriza, con sus vértices ya convertidos (los f32 como sus bits, los colores RGBA8) y la
 * matriz efectiva de posición, normal y textura de cada vértice POR VALOR (FNV-1a de 64 bits de sus palabras de XF). El formato lo acordaron A
 * y B en build/t99a/AVISOS.md (27/11/26). Es lento a propósito (lectura byte a byte, sin cachés): es la referencia, no el camino caliente.
 * C99; para las pruebas y la red (port/tests/gxpaq_red.c), no para la Vita. */
#ifndef SCON4_TESTS_GXPAQ_ORACULO_H
#define SCON4_TESTS_GXPAQ_ORACULO_H

#include <stdint.h>

#include "gxdec.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { GXOR_TRI = 0, GXOR_LINEA = 1, GXOR_PUNTO = 2 };

/* el vértice canónico (todo lo ausente, a 0; la estructura entera se pone a 0 antes de rellenarla: se compara con memcmp) */
typedef struct GxCanVtx {
    uint32_t pos[3];
    uint32_t nrm[9];
    uint32_t tex[8][2];
    uint64_t m_pos, m_nrm, m_tex[8];
    uint8_t clr[2][4]; /* RGBA */
    uint8_t npos;      /* 2 | 3 */
    uint8_t nnrm;      /* 0 | 3 | 9 */
    uint8_t hay_clr;   /* bit 0 CLR0, bit 1 CLR1 */
    uint8_t ntex[8];   /* 0 | 1 | 2 */
    uint8_t relleno[5];
} GxCanVtx;

typedef struct GxOrPrim {
    uint32_t dibujo; /* índice entre TODOS los dibujos del frame (DL en línea), vacíos e incompletos incluidos */
    uint8_t clase, nv;
    uint32_t v[3];   /* índices en GxOraculo.vtx */
} GxOrPrim;

/* lo raro que ha visto el oráculo (para saber qué caminos pisa el corpus) */
typedef struct GxOrCenso {
    uint64_t dibujos, dibujos_vacios, prims[3], vertices, sobrantes; /* sobrantes: vértices de primitivos incompletos */
    uint64_t prim_op[8];                 /* dibujos por prim (QUADS, QUADS2, TRIANGLES, STRIP, FAN, LINES, LINESTRIP, POINTS) */
    uint64_t fmt_comp[4][8];             /* POS, NRM, TEX(todas), MTXIDX: veces por formato de componente */
    uint64_t fmt_clr[8];
    uint64_t directo[GXDEC_NATTR], idx8[GXDEC_NATTR], idx16[GXDEC_NATTR];
    uint64_t frac_no0[2];                /* POS y TEX con frac ≠ 0 en formato entero */
    uint64_t nbt, nbt3, nrm_sin_signo, pos_xy, tex_s, clr_cnt_raro; /* clr_cnt_raro: cnt RGB con formato con alfa o RGBA sin alfa */
    uint64_t pos_idx_unos;               /* índice de POS todo unos (Dolphin salta ese vértice; aquí se lee) */
    uint64_t mtxidx_alto;                /* PNMTXIDX/TEXnMTXIDX del vértice ≥ 64 (se toman los 6 bits bajos) */
    uint64_t cp_xf_matidx_distinto;      /* dibujos con CP 0x30/0x40 ≠ XF 0x1018/0x1019 (se usa CP) */
    uint64_t vsz_distinto;               /* el tamaño de vértice propio ≠ el de gxdec (no debería pasar nunca) */
    uint64_t sin_memoria;                /* lectura de array fuera de la vista (gxdec ya lo habría dado como error) */
} GxOrCenso;

typedef struct GxOraculo {
    GxDec dec;                 /* registro propio (persiste entre frames) */
    GxCanVtx* vtx;             /* vértices del frame (uno por vértice de GX dibujado) */
    uint32_t n_vtx, cap_vtx;
    GxOrPrim* prim;            /* primitivos del frame */
    uint32_t n_prim, cap_prim;
    uint32_t n_dibujos;        /* dibujos del frame (todos) */
    int rc;                    /* código de gxdec del último frame */
    GxOrCenso censo;           /* acumulado */
} GxOraculo;

/* registro inicial (NULL = a cero, como gxdec_iniciar) */
void gxor_iniciar(GxOraculo* o, const GxRegFile* inicial);
void gxor_cerrar(GxOraculo* o);
/* un frame: vacía las listas y recorre la FIFO; devuelve el código de gxdec (o -100 sin memoria del host) */
int gxor_frame(GxOraculo* o, const uint8_t* fifo, uint32_t len, const GxMemView* mem);

/* conversiones sueltas (las usa la prueba propia del oráculo) */
uint32_t gxor_comp(const uint8_t* p, unsigned fmt, unsigned frac); /* una componente BE → bits del f32 */
void gxor_color(const uint8_t* p, unsigned fmt, uint8_t out[4]);  /* un color BE → RGBA8 */
uint64_t gxor_mtx_hash(const uint32_t* w, unsigned n);              /* FNV-1a 64 de n palabras (cada una en BE) */
/* texto de un vértice (para los volcados de la primera diferencia) */
int gxor_vtx_texto(const GxCanVtx* v, char* out, unsigned n);

#ifdef __cplusplus
}
#endif
#endif
