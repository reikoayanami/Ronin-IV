/* RKO (02/12/26 21:56) — T9.10c (B): la TRADUCCIÓN INDEPENDIENTE del estado de PE y del rasterizador de GX a GLES2 (build/t910c/REGLAS.md, «Qué es
 * T9.10c» punto 3, «Oráculo independiente de la traducción de estado») y la TABLA DE B DE LA OPERACIÓN LÓGICA (punto 2). Escrita SIN leer
 * port/src/gfx/gxgl.c ni la tabla nueva de A: desde los registros crudos (GxRegFile) con los campos y la semántica del SDK
 * (libs/dolphin/src/gx/GXPixel.c GXSetBlendMode/GXSetZMode/GXSetDstAlpha/GXSetPixelFmt/GXSetZCompLoc, GXGeometry.c GXSetCullMode,
 * GXTransform.c __GXSetViewport/GXSetScissor/GXSetScissorBoxOffset/GXSetProjection, GXFrameBuf.c GXCopyTex/GXCopyDisp, GXEnum.h) y las
 * convenciones de GL que A fijó en AVISOS (02/12/26 21:49: fila 0 del FBO = última línea del EFB, glFrontFace(GL_CW) desde las 22:12, glViewport(0,0,W,H) fijo,
 * z de ventana = z de 24 bits / 16777215). Nada de Dolphin. C99; solo para las pruebas y la red (port/tests/gxgl_red.c), no para la Vita. */
#ifndef SCON4_TESTS_GXGL_REF_H
#define SCON4_TESTS_GXGL_REF_H

#include <stdint.h>

#include "gxdec.h"

#ifdef __cplusplus
extern "C" {
#endif

/* los GLenum que usa (valores de GLES2; sin cabeceras de GL para que compile sin EGL) */
enum {
    GXGLR_ZERO = 0, GXGLR_ONE = 1, GXGLR_SRC_COLOR = 0x0300, GXGLR_ONE_MINUS_SRC_COLOR = 0x0301, GXGLR_SRC_ALPHA = 0x0302,
    GXGLR_ONE_MINUS_SRC_ALPHA = 0x0303, GXGLR_DST_ALPHA = 0x0304, GXGLR_ONE_MINUS_DST_ALPHA = 0x0305, GXGLR_DST_COLOR = 0x0306,
    GXGLR_ONE_MINUS_DST_COLOR = 0x0307,
    GXGLR_FUNC_ADD = 0x8006, GXGLR_MIN = 0x8007, GXGLR_MAX = 0x8008, GXGLR_FUNC_SUBTRACT = 0x800A, GXGLR_FUNC_REVERSE_SUBTRACT = 0x800B,
    GXGLR_NEVER = 0x0200, /* … GX_NEVER + i = 0x0200 + i (NEVER LESS EQUAL LEQUAL GREATER NOTEQUAL GEQUAL ALWAYS: el mismo orden) */
    GXGLR_ALWAYS = 0x0207,
    GXGLR_FRONT = 0x0404, GXGLR_BACK = 0x0405, GXGLR_FRONT_AND_BACK = 0x0408
};

/* lo que escribe el fragmento (salida del sombreador) para la operación lógica: el color del TEV, 255 − el color, 0 o 255 */
enum { GXGLR_SAL_TEV = 0, GXGLR_SAL_INV = 1, GXGLR_SAL_CERO = 2, GXGLR_SAL_UNO = 3, GXGLR_SAL_ALFA_CTE = 0x10 /* alfa ESCRITO = cmode1 & 0xFF (GX) */,
       GXGLR_SAL_ALFA_FRAG = 0x20 /* el FRAGMENTO sale con alfa = cmode1 & 0xFF (lo que hace GL con la salida alfa_efb de A) */ };

/* cull: el GIRO QUE SE DESCARTA, en el EFB (y hacia abajo) */
enum { GXGLR_CULL_NADA = 0, GXGLR_CULL_CW = 1, GXGLR_CULL_CCW = 2, GXGLR_CULL_TODO = 3 };

typedef struct GxGlRef {
    /* mezcla */
    uint8_t modo;              /* 0 copia, 1 mezcla, 2 resta, 3 lógica (precedencia: bit 0 → (bit 11 ? resta : mezcla); si no, bit 1 → lógica) */
    uint8_t op;                /* operación lógica (cmode0 12-15) si modo = 3 */
    uint8_t blend;             /* GL_BLEND */
    uint16_t eq_rgb, eq_a, src_rgb, dst_rgb, src_a, dst_a;
    uint8_t salida;            /* GXGLR_SAL_* (| GXGLR_SAL_ALFA_CTE) */
    uint8_t alfa_cte;          /* cmode1 & 0xFF */
    uint8_t mask[4];           /* glColorMask r g b a */
    /* Z */
    uint8_t z_test, z_esc;
    uint16_t z_func;
    uint8_t z_antes;           /* peCtrl bit 6: comparación antes de la textura */
    double z_cerca, z_lejos;   /* z de 24 bits / 16777215 en NDC de GX −1 (cerca) y 0 (lejos): (oz − sz) y oz */
    /* rasterizador */
    uint8_t cull;              /* GXGLR_CULL_* en el EFB */
    uint8_t cull_hw;           /* genMode 14-15 tal cual */
    int32_t sc_x0, sc_y0, sc_x1, sc_y1; /* scissor en px del EFB (y abajo), SEMIABIERTO [x0, x1) × [y0, y1), ya con el desplazamiento */
    int32_t off_x, off_y;      /* desplazamiento de BP 0x59 en px: 2·campo − 342 */
    double vp_x, vp_y, vp_w, vp_h; /* viewport en px del EFB (y abajo, origen arriba a la izquierda), con el desplazamiento */
    double sx, sy, sz, ox, oy, oz; /* XF 0x101A-0x101F tal cual */
    uint8_t ortho;             /* XF 0x1026 (1 = ortográfica) */
    float p[6];                /* XF 0x1020-0x1025 */
    uint8_t fmt_pix, fmt_z;    /* peCtrl 0-2, 3-5 */
    uint8_t dither;            /* cmode0 bit 2 */
} GxGlRef;

/* traducción desde los registros crudos, en coordenadas del EFB (y hacia abajo); el paso a las de GL (fila 0 abajo) lo hace quien compara */
void gxgl_ref_traducir(const GxRegFile* r, GxGlRef* e);

/* la TABLA DE B de la operación lógica (op 0-15): salida del sombreador, ecuación y factores (iguales en rgb y alfa). Cada fila con su porqué en
 * gxgl_ref.c. exacta: 2 = exacta en los 65 536 pares de 8 bits, 1 = exacta en las 4 esquinas binarias (0/255), 0 = ni eso (REVOR, NAND: imposible
 * con una pasada de mezcla; demostración en gxgl_ref.c). */
typedef struct GxGlRefLogica {
    uint8_t salida;
    uint16_t eq, src, dst;
    uint8_t exacta;
    const char* nombre;
} GxGlRefLogica;
const GxGlRefLogica* gxgl_ref_logica(unsigned op);

/* el valor GX exacto de la operación lógica op con 8 bits (s fragmento, d EFB) */
unsigned gxgl_ref_logica_exacta(unsigned op, unsigned s, unsigned d);

/* EVALUAR una configuración de mezcla de GLES2 como la haría la GPU en RGBA8: s = salida del TEV (rgba 0-255), d = EFB (rgba);
 * aplica la salida del sombreador (salida/alfa_cte), la ecuación y los factores separados y la máscara; redondeo al más cercano.
 * Sirve para comparar dos configuraciones por su EFECTO (la de A y la de B) aunque se escriban distinto. */
void gxgl_ref_mezclar(uint8_t blend, uint16_t eq_rgb, uint16_t eq_a, uint16_t src_rgb, uint16_t dst_rgb, uint16_t src_a, uint16_t dst_a,
                      uint8_t salida, uint8_t alfa_cte, const uint8_t mask[4], const uint8_t s[4], const uint8_t d[4], uint8_t out[4]);

/* la proyección + viewport de GX: de un punto de vista (x, y, z) a px del EFB (x, y hacia abajo) y z de 24 bits en [0, 1]; 0 si w ≤ 0 */
int gxgl_ref_proyectar(const GxGlRef* e, const double v[3], double out[3]);

/* texto corto de los campos crudos (para la primera diferencia) */
int gxgl_ref_texto(const GxRegFile* r, char* out, unsigned n);

#ifdef __cplusplus
}
#endif
#endif
