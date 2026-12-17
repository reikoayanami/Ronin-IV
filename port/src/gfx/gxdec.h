/* RKO (23/10/26 16:41) — T7.5: gxdec, el decodificador común de la FIFO de GX (ADR 006 punto 1; docs/f7/imagen.md §3.2).
 *
 * Lee los bytes de GX de un frame tal como los ve el hardware (BE, direcciones físicas) junto con una vista de la RAM de
 * consola, lleva el registro de la GPU (BP, CP y XF) y entrega cada orden a un visitante. Lo usan el backend nulo (análisis,
 * hash y volcado), el traductor a aurora y, más adelante, el de la Vita. C99 puro: nada de x86, nada del host salvo
 * memcpy; no escribe en la RAM de consola. Este fichero es el CONTRATO de T7.5: el texto canónico de §«texto» lo
 * reproduce tal cual el oráculo independiente en Python (tools/gxfifo.py) y los dos se comparan línea a línea.
 *
 * Órdenes de la FIFO (opcode u8; todo BE):
 *   0x00 NOP · 0x08 CP: reg u8, valor u32 · 0x10 XF: u32 ((n-1) << 16 | dir), n palabras u32 · 0x20/0x28/0x30/0x38
 *   LOAD_INDX_A/B/C/D: u32 (índice << 16 | (n-1) << 12 | dir & 0xFFF), carga n palabras de XF desde el array 12/13/14/15
 *   (CP 0xA0+12.. base, 0xB0+12.. paso) · 0x40 CALL_DL: dirección u32, tamaño u32 · 0x44 (metrics) y 0x48 INVAL_VTX: solos ·
 *   0x61 BP: u32 (reg << 24 | valor de 24 bits); BP 0xFE es la máscara de la escritura BP siguiente ·
 *   0x80-0xBF dibujo: opcode = prim | vat (prim = op & 0xF8, vat = op & 7), n vértices u16 y n vértices de vsz bytes.
 *   Prims: 0x80 QUADS, 0x88 QUADS2 (hardware: igual que QUADS), 0x90 TRIANGLES, 0x98 TRISTRIP, 0xA0 TRIFAN, 0xA8 LINES,
 *   0xB0 LINESTRIP, 0xB8 POINTS.
 *   Registro CP: 0x30 MATINDEX_A, 0x40 MATINDEX_B, 0x50 VCD_LO, 0x60 VCD_HI, 0x70+v VAT_A, 0x80+v VAT_B, 0x90+v VAT_C,
 *   0xA0+i base del array i (física), 0xB0+i paso del array i. Array i: 0 POS, 1 NRM, 2-3 CLR0-1, 4-11 TEX0-7,
 *   12-15 los de LOAD_INDX_A-D.
 *   Memoria de XF: 0x000-0x0FF matrices de posición y textura, 0x400-0x45F normales, 0x500-0x5FF matrices de después de
 *   la transformación, 0x600-0x67F luces; registros 0x1000-0x1057.
 *
 * Direcciones: el juego escribe direcciones FÍSICAS (dir & 0x3FFFFFFF; MEM1 = 0x00000000-0x017FFFFF). La vista GxMemView da el
 * puntero del host de la física 0 (en el port de Linux, (const uint8_t*)GMEM_BASE; en la Vita, otra base: ADR 005). */
#ifndef SCON4_GFX_GXDEC_H
#define SCON4_GFX_GXDEC_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GxMemView {
    const uint8_t* base; /* host de la dirección física 0 */
    uint32_t size;       /* bytes válidos desde la física 0 (MEM1: 0x01800000) */
} GxMemView;

/* física o virtual (0x8…/0xC…) → puntero del host; NULL si [dir, dir+len) se sale de la vista */
const uint8_t* gxdec_host(const GxMemView* m, uint32_t dir, uint32_t len);

/* ---- el registro de la GPU (serializable con memcpy: va en los estados guardados del rollback, imagen.md §3.6) ---- */
#define GXDEC_XF_MEM 0x680u /* palabras de memoria de XF (0x000-0x67F) */
#define GXDEC_XF_REG 0x58u  /* registros de XF (0x1000-0x1057) */

typedef struct GxRegFile {
    uint32_t bp[256];               /* valor de 24 bits de cada BP ya con la máscara aplicada */
    uint32_t bp_mascara;            /* máscara pendiente (BP 0xFE); 0xFFFFFF tras cada escritura BP */
    uint32_t cp[256];               /* CP por número de registro */
    uint32_t xf_mem[GXDEC_XF_MEM];  /* XF 0x000-0x67F (los floats, como u32) */
    uint32_t xf_reg[GXDEC_XF_REG];  /* XF 0x1000-0x1057 */
} GxRegFile;

/* ---- formato de vértice ---- */
enum { GXDEC_ATTR_PNMTXIDX = 0, GXDEC_ATTR_TEX0MTXIDX = 1, /* … 8 = TEX7MTXIDX */ GXDEC_ATTR_POS = 9, GXDEC_ATTR_NRM = 10,
       GXDEC_ATTR_CLR0 = 11, GXDEC_ATTR_CLR1 = 12, GXDEC_ATTR_TEX0 = 13, /* … 20 = TEX7 */ GXDEC_NATTR = 21 };
/* tipo en el VCD: 0 ninguno, 1 directo, 2 índice de 8 bits, 3 índice de 16 bits (los MTXIDX solo 0/1, de 1 byte) */
typedef struct GxVtxAttr {
    uint8_t tipo;   /* 0-3 */
    uint8_t cnt;    /* bit de cnt del VAT (POS: 0 XY / 1 XYZ; NRM: 0 NRM / 1 NBT; CLR: 0 RGB / 1 RGBA; TEX: 0 S / 1 ST) */
    uint8_t fmt;    /* formato del VAT (componente: 0 u8 1 s8 2 u16 3 s16 4 f32; color: 0 RGB565 1 RGB8 2 RGBX8 3 RGBA4 4 RGBA6 5 RGBA8) */
    uint8_t frac;   /* bits de fracción (POS y TEX) */
    uint8_t nbt3;   /* NRM con NBT e índice: 1 si el VAT pide tres índices (NBT3) */
    uint8_t tam;    /* bytes de este atributo en el vértice */
    uint8_t desp;   /* desplazamiento dentro del vértice */
    uint8_t array;  /* número de array de CP si es indexado (0-11) */
} GxVtxAttr;
/* tamaño del vértice del VAT v (0-7) con el VCD actual, y la disposición de los 21 atributos (out puede ser NULL) */
uint32_t gxdec_vtx(const GxRegFile* r, unsigned vat, GxVtxAttr out[GXDEC_NATTR]);

/* ---- órdenes ---- */
typedef enum GxCmdTipo {
    GXDEC_NOP, GXDEC_BP, GXDEC_CP, GXDEC_XF, GXDEC_XF_INDX, GXDEC_CALL_DL, GXDEC_FIN_DL, GXDEC_INVAL_VTX, GXDEC_METRICS,
    GXDEC_DIBUJO
} GxCmdTipo;

typedef struct GxCmd {
    GxCmdTipo tipo;
    uint8_t op;            /* opcode leído */
    uint8_t prof;          /* 0 = FIFO del frame; 1 = dentro de una DL (CALL_DL en línea) */
    uint32_t pos;          /* desplazamiento del opcode en su búfer (la FIFO o la DL) */
    const uint8_t* bytes;  /* la orden entera en su búfer (opcode incluido) */
    uint32_t len;          /* sus bytes */
    /* BP / CP */
    uint8_t reg;
    uint32_t valor;        /* BP: el valor final del registro (máscara aplicada); CP: el u32 */
    uint32_t escrito;      /* BP: los 24 bits tal como venían en la FIFO */
    /* XF y LOAD_INDX: dirección, número de palabras y las palabras (BE, en la FIFO o en la RAM) */
    uint16_t xf_dir, xf_n;
    const uint8_t* xf_datos;
    uint8_t indx;          /* LOAD_INDX: 0-3 = A-D */
    uint16_t indice;       /* LOAD_INDX: índice en el array */
    /* CALL_DL */
    uint32_t dl_dir, dl_tam;
    /* dibujo */
    uint8_t prim, vat;
    uint16_t nvtx;
    uint32_t vsz;          /* bytes por vértice */
    const uint8_t* vtx;    /* los nvtx·vsz bytes */
    uint16_t idx_min[GXDEC_NATTR], idx_max[GXDEC_NATTR]; /* atributos indexados: índices mínimo y máximo usados */
} GxCmd;

/* El visitante ve cada orden DESPUÉS de aplicarla al registro (r ya incluye la orden). Devuelve 0 para seguir; otro valor
 * para parar (gxdec_run devuelve ese valor). Un CALL_DL se entrega, después su contenido con prof = 1 y al final un
 * GXDEC_FIN_DL. Una DL dentro de otra (el hardware no lo admite) es GXDEC_ERR_DL_ANIDADA. */
typedef int (*GxVisitante)(void* ud, const GxRegFile* r, const GxCmd* c);

enum {
    GXDEC_OK = 0,
    GXDEC_ERR_OPCODE = -1,     /* opcode desconocido */
    GXDEC_ERR_CORTA = -2,      /* la orden no cabe en lo que queda del búfer */
    GXDEC_ERR_MEMORIA = -3,    /* una DL, un LOAD_INDX o un array apunta fuera de la vista */
    GXDEC_ERR_DL_ANIDADA = -4  /* CALL_DL dentro de una DL */
};

typedef struct GxDec {
    GxRegFile r;
    GxMemView mem;
    uint32_t err_pos;          /* tras un error: desplazamiento en su búfer */
    uint8_t err_prof;          /*                y profundidad */
    uint64_t hash;             /* FNV-1a de 64 bits de todos los bytes recorridos (las DL en línea), acumulado */
    uint32_t n_ordenes, n_dibujos, n_vertices;
} GxDec;

/* RKO (26/11/26 13:02) — T9.3 (B): la PSEUDO-ORDEN DEL PORT (modo diferido de O1; formato en include/guest/gxfifo.h): 0xF8, subtipo u8,
 * longitud u16 BE y la carga (bytes del host). Si gxdec_expansor no es NULL, gxdec la EXPANDE: le pasa (subtipo, carga, longitud), recorre lo
 * que devuelve como si estuviera en su lugar (en la FIFO del frame) y sigue detrás. Es transparente: el visitante, el registro, el hash
 * y las cuentas ven exactamente las órdenes del modo inmediato; la pseudo-orden no se entrega ni entra en el hash. Solo en la FIFO del
 * frame (prof 0) y nunca dentro de una expansión; si no, si no hay expansor o si falla, GXDEC_ERR_OPCODE (lo de siempre con 0xF8);
 * cortada, GXDEC_ERR_CORTA. Un error dentro de lo expandido deja err_pos en la pseudo-orden. En scon4-core y el banco el gancho es
 * gxfifo_expandir (lo pone quien enlaza los dos; los de gxdec sin O1 —dffview, pruebas, el pase G— lo dejan a NULL). Global: lo ven
 * todos los GxDec del proceso (y la copia sin hash de banco_gx_sinhash.c, que comparte este). */
#define GXDEC_OP_PORT 0xF8u
typedef int (*GxDecExpansor)(unsigned sub, const uint8_t* carga, uint32_t n, const uint8_t** out, uint32_t* len);
extern GxDecExpansor gxdec_expansor;
/* RKO (11/12/26 13:30) — T9.19 (A): ≠ 0 = SIN el hash FNV de la FIFO (d->hash se queda en la base del frame): todo lo demás igual (registro, visitante,
 * cuentas, errores). Global, como gxdec_expansor. 0 (de serie) en el PC, el lockstep y las pruebas; la app de la Vita lo pone a 1 (nadie lee allí el
 * hash: ADR 008), salvo con pruebas/app_dec_hash.txt. gxpaq lo mira también para su recorrido propio */
extern int gxdec_sin_hash;

/* registro a cero, máscara BP 0xFFFFFF, hash = base de FNV-1a (0xcbf29ce484222325) */
void gxdec_iniciar(GxDec* d, const GxMemView* mem);
/* recorre la FIFO de un frame; v puede ser NULL (solo registro y hash). Devuelve GXDEC_OK, un GXDEC_ERR_* o lo que pare v */
int gxdec_run(GxDec* d, const uint8_t* fifo, uint32_t len, GxVisitante v, void* ud);

/* ---- texto canónico (una línea por orden, sin «\n»; la DL va sangrada con dos espacios por nivel) ----
 *   NOP                                  BP 41 00100a                (registro y valor final, hex de 2 y 6 cifras)
 *   CP 50 00000610                       XF 1008 2 : 00000001 00000000   (dirección de 4 cifras, n y las palabras)
 *   XFIDX A 0000 12 i=3 : <12 palabras>  CALLDL 00123400 160          FINDL
 *   INVAL                                METRICS
 *   DIBUJO TRIANGLES vat=0 n=3 vsz=12 idx=POS:0-2,TEX0:0-2   (solo atributos indexados, en orden de atributo; sin idx si no hay)
 *   ERROR <código> @<pos hex>            (la última línea si gxdec_run falla)
 * Nombres de prim: QUADS QUADS2 TRIANGLES TRISTRIP TRIFAN LINES LINESTRIP POINTS. Nombres de atributo: PNMTXIDX
 * TEX0MTXIDX-TEX7MTXIDX POS NRM CLR0 CLR1 TEX0-TEX7. Hex en minúsculas. Devuelve la longitud escrita (como snprintf).
 * RKO (23/10/26 17:58) — fijado en T7.5 por gxdec.c y el oráculo (tools/gxfifo.py), que coinciden en el corpus: las cuentas (n, i=, el
 * tamaño de CALLDL, vsz y los rangos de idx) van en DECIMAL; FINDL va sin sangría; ERROR lleva el código en decimal, la
 * posición en hex sin ceros y la sangría de la profundidad del error; un dibujo con n = 0 no lleva idx. En GxCmd, un atributo
 * no indexado (o cualquiera con n = 0) tiene idx_min = 0xFFFF > idx_max = 0.
 * Hardware (como Dolphin y el SDK; detalle en la cabecera de gxdec.c): XF con 4 bits de cuenta; paso de los arrays de 8 bits;
 * CALL_DL alineado a 32 (dirección y tamaño & ~31: dl_dir/dl_tam y el texto llevan los valores efectivos); la comprobación de un
 * array en un dibujo cubre lo que lee el hardware, [física(mín), física(máx) + elemento), no el (máx + 1)·paso que sube aurora
 * (eso lo comprueba gxtrad); NBT3 solo con NRM indexada y cnt = NBT; formatos de componente 5-7 como f32. Diferencias con
 * Dolphin que se dejan así (el juego no las produce): un error para el frame entero (Dolphin salta y sigue), los alias de CP
 * (0x31-0x3F, 0x51-0x5F…) no se pliegan y el índice 0xFF/0xFFFF de POS cuenta en idx (Dolphin salta ese vértice). */
int gxdec_texto(const GxCmd* c, char* out, size_t n);
/* volcado de un frame entero en texto canónico (backend nulo, pruebas, tools/gxfifo.py --comparar) */
int gxdec_volcar(const GxMemView* mem, const GxRegFile* inicial, const uint8_t* fifo, uint32_t len, FILE* f);

#ifdef __cplusplus
}
#endif
#endif
