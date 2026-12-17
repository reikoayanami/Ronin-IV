/* RKO (02/12/26 21:54) — T9.10c (A): gxgl, el RENDER DE UN FRAME DE GX SOBRE LA API GLES2 A SECAS (ADR 008, fila T9.10c y «Imagen: backend propio sobre
 * vitaGL»): la base del backend de la Vita (T9.13), probada en el PC con Mesa sin ventana frente a aurora (SSIM, build/t910c/REGLAS.md).
 * Consume gxpaq (lotes, vértices canónicos, listas u16, paleta), gxtex (texturas y su caché), gxsomb (sombreadores GLSL ES 1.00 con el prólogo de
 * PRODUCCIÓN) y gxestado (el registro). Solo API de GLES2 (y lo que vitaGL.h también declara, citado donde se usa); nada de ES3.
 *
 * DOS PIEZAS:
 *  - gxgl_estado.c (C99 puro, sin GL: va en scon4_gx y lo usa el oráculo de B): gxgl_traducir, del registro de GX al estado de GLES2 de un dibujo
 *    (mezcla, operación lógica, Z, cull, scissor, viewport y proyección), y la tabla de la operación lógica (gxgl_logicop, con el porqué de cada
 *    fila en gxgl_estado.c). Los GLenum van como números (los de la especificación de GLES2, que son los de gl2.h y vitaGL.h).
 *  - gxgl.c (GL): el render. Un FBO RGBA8 + Z de 24 bits del tamaño del EFB; por frame, gxpaq_frame con sus ganchos (cb_lote: texturas y TEV
 *    de cada lote con el registro de ese momento; cb_suceso: las copias del EFB) y luego un glDrawElements por lote.
 *
 * CONVENCIONES (acordadas con B en build/t910c/AVISOS.md, 21:49-21:53):
 *  - El EFB tiene la y hacia abajo y GL hacia arriba: la fila 0 del FBO es la línea alto−1 del EFB (gxgl_leer devuelve las filas en el orden del
 *    EFB). La imagen NO se da la vuelta (la línea 0 del EFB queda arriba también en GL), así que el giro que se VE es el mismo: la cara
 *    delantera de GX es la que se ve en sentido horario (aurora, gx.cpp to_primitive_state: frontFace CW de WebGPU, el sentido en pantalla)
 *    y en GL es glFrontFace(GL_CW) fijo (RKO (02/12/26 22:15) — T9.10c (A): antes GL_CCW, MAL: confundí el cambio de ejes con dar la vuelta a
 *    la imagen; se veía en vscom: el contorno de los personajes —casco invertido con cull de la cara delantera— tapaba al personaje).
 *    GX «cull back» (genMode bits 14-15 = 1: el SDK, GXSetCullMode, los guarda cambiados; aurora regs.cpp bp_gen_mode igual) → GL_BACK,
 *    «cull front» (2) → GL_FRONT, «todo» (3) → GL_FRONT_AND_BACK.
 *  - glViewport(0, 0, ancho, alto) FIJO: el viewport de GX va dentro de u_proy (los viewports de GX son de coma flotante; glViewport, entero).
 *    Con la proyección de GX (XF 0x1020-0x1026: perspectiva X = (p0, 0, p1, 0), Y = (0, p2, p3, 0), Z = (0, 0, p4, p5), W = (0, 0, −1, 0);
 *    ortográfica X = (p0, 0, 0, p1), Y = (0, p2, 0, p3), Z = (0, 0, p4, p5), W = (0, 0, 0, 1); SDK GXSetProjection) y el viewport (XF 0x101A-
 *    0x101F: sx, sy, sz, ox, oy, oz, con ox/oy + 342; SDK GXSetViewport): cx = ox − 342, cy = oy − 342 y
 *      X' = (2/ancho)·(cx·W + sx·X) − W     Y' = W − (2/alto)·(cy·W + sy·Y)     Z' = 2·Z + W     W' = W
 *    (el clip de GX en z es −w ≤ zc ≤ 0, el de GL −w ≤ z' ≤ w); con glDepthRangef(z_cerca, z_lejos) = ((oz − sz)/16777215, oz/16777215) la z de
 *    ventana × 16777215 es la z de 24 bits de GX (aurora: regs.cpp xf_load_viewport, znear/zfar), que es lo que lee gx_z() de gxsomb.
 *  - glScissor siempre encendido con el scissor de GX (gxestado_scissor: BP 0x20/0x21 − 342 − 2·BP 0x59) en coordenadas de GL.
 *  - Números de dibujo: los de gxdec en el frame (GxPaqDibujo.num: todas las órdenes de dibujo, también las vacías).
 *
 * LO QUE NO HACE (T9.11 o marcado): copias del EFB a textura (lo copiado no se muestrea: los dibujos que leen la física de un destino de copia
 * se marcan), 16:9, GXPeekZ, presentación; TEV indirecto y texturas Z (marcas de gxtev); líneas y puntos (se cuentan y no se dibujan); el
 * dither; la cuantización del EFB RGBA6/RGB565 (aurora tampoco); la Z antes de la textura con descarte (GL no escribe Z de un fragmento
 * descartado).
 *
 * RKO (03/12/26 01:23) — T9.11 (A): YA HACE (acordado con B en build/t911/AVISOS.md, 01:20-01:23; con cfg a 0, todo como en T9.10c):
 *  - ESCALA INTERNA Y ASPECTO, como aurora (aurora-src lib/gx/gx.cpp map_logical_viewport / map_logical_scissor, lib/gx/gx_shared.cpp
 *    map_logical_copy_rect / scale_copy_dst; port/src/gfx/aurora_comun.cpp tam_efb). El EFB LÓGICO es el del juego, 640×480 (lo que aurora
 *    llama logical_fb_size); el FBO FÍSICO es ancho × alto y cada píxel lógico mide esc_x × esc_y físicos (en 16:9, no uniforme). Así se
 *    mapea: viewport con el origen 1/12 de píxel LÓGICO antes y luego × esc; scissor con los bordes × esc, floor/ceil hacia fuera; copias
 *    con map_logical_copy_rect (ceil(v − 0,5) del borde movido 1/12) y su destino a lround(tamaño × esc) (la «interna» de aurora, la que
 *    pone dffview). gxgl_tam da los tamaños: alto = lround(480·escala), ancho = lround(alto·aspecto) (4:3: lround(640·escala)). En la Vita
 *    (ADR 008, «Menú gráfico»): 4:3 = 544×408 y 725×544; 16:9 = el aspecto de la pantalla (960:544 = 30:17: 720×408 y 960×544 enteros), como
 *    aurora con una ventana de ese aspecto (T8.27). 16:9: el llamador pone gxestado_ancho(es, 1, k = (640/480)·(alto/ancho)) y cfg.ancho169;
 *    cada lote usa la proyección, el viewport y el scissor de su clase (gxestado_ancho_proy/vp/sc con GxPaqLote.clase_ancho), como gxtrad.
 *  - COPIAS DEL EFB A TEXTURA (cfg.copias): el color del EFB es una textura RGBA8; cada destino (física de BP 0x4B) tiene su textura RGBA8 y
 *    su FBO; la copia es UN CUADRO con el sombreador de copia (nunca glCopyTexSubImage2D: decisión de T9.2; GLES2 no tiene glBlitFramebuffer;
 *    vitaGL sí tiene su blit, glBlitFramebuffer, para T9.13). El texel (i, j) del destino (fila 0 = la de arriba de la copia, como una textura
 *    subida) vale, como aurora (tex_copy_conv.cpp sample_efb, parches 0005-0007 de SCON4): huella f = rect físico / destino por eje,
 *    n = clamp(ceil(f − 0,001), 1, 8) tomas por eje en los centros de las n subceldas (LINEAR si el destino no mide lo mismo que el rect
 *    físico, NEAREST si sí), media y floor(media·255 + 0,001); RKO (03/12/26 01:47) — T9.11 (A): el LINEAR, por defecto A MANO (cfg.bilineal_gpu
 *    a 0: 4 texeles NEAREST y pesos en float de 32 con el orden de operaciones de B; con bytes enteros, floor(suma·(1/(n_x·n_y)) + 0,001));
 *    cfg.bilineal_gpu = 1, el filtro de la GPU como aurora; con el filtro vertical (cfg.antiparpadeo, BP 0x53/0x54) tres filas (−1, 0, +1
 *    lógicas = ±esc_y físicos) recortadas por los bits 0-1 de BP 0x52, ((c0+c1)·arriba + (c2+c3+c4)·centro + (c5+c6)·abajo) >> 6, mín. 255,
 *    alfa de la del centro; EFB sin alfa → alfa 255. Luego el FORMATO COMO GX (los bytes que dejaría en la RAM) EXPANDIDO como gxtex lee esa
 *    textura: R4/I4 (n·17)×4; R8/G8/B8/A8/I8 (v,v,v,v); RA4/IA4 (i,i,i,a) con 4 bits n·17; RA8/IA8/RG8/GB8 (x,x,x,y); RGB565 con réplica de
 *    bits y a = 255; RGB5A3: a ≥ 0xE0 → 555, si no 4443 (a de 3 bits replicada); RGBA8 tal cual; intensidad Y = floor((257R + 504G + 98B +
 *    16500)/1000) (los coeficientes de aurora). cfg.copia_aurora (diagnóstico): como aurora (565 sin cuantizar, 5A3 y RGBA8 tal cual, I4 =
 *    floor(16·y/255) con y sin redondear). Gamma y escala Y: solo la copia al XFB. Copias de Z: no salen en el juego (censo de T7.17): se
 *    cuentan y no se hacen. El borrado tras copiar, en el rect físico. gxtex sirve la copia POR DIRECCIÓN (aurora copyTextures[dest]): un mapa
 *    cuya física es el destino de una copia ya hecha lee esa textura (la última copia en ese instante del frame); si no la hubo, la RAM.
 *  - XFB Y PRESENTACIÓN (cfg.xfb): la copia al XFB (bit 14) se hace a su textura (rect + gamma de los bits 7-8 + filtro vertical si
 *    antiparpadeo; la escala Y de BP 0x4E se cuenta) SIN borrar el EFB (aurora no la hace y el borrado es el del frame siguiente);
 *    gxgl_presentar la lleva a la pantalla con barras (o 1:1). Ninguna copia al XFB en el frame: la de antes; dos: la última.
 *  - Z LEGIBLE (cfg.z_legible, GL_OES_depth_texture): gxgl_leer_z y GXPeekZ (gxgl_peekz). */
#ifndef SCON4_GFX_GXGL_H
#define SCON4_GFX_GXGL_H

#include <stdint.h>

#include "gxestado.h"
#include "gxpaq.h"
#include "gxsomb.h"
#include "gxtev.h"
#include "gxtex.h"

#ifdef __cplusplus
extern "C" {
#endif

/* GLenum de GLES2 (especificación OpenGL ES 2.0, tabla de valores; los mismos en GLES2/gl2.h y en vitaGL.h) */
#define GXGL_ZERO 0x0000u
#define GXGL_ONE 0x0001u
#define GXGL_SRC_COLOR 0x0300u
#define GXGL_ONE_MINUS_SRC_COLOR 0x0301u
#define GXGL_SRC_ALPHA 0x0302u
#define GXGL_ONE_MINUS_SRC_ALPHA 0x0303u
#define GXGL_DST_ALPHA 0x0304u
#define GXGL_ONE_MINUS_DST_ALPHA 0x0305u
#define GXGL_DST_COLOR 0x0306u
#define GXGL_ONE_MINUS_DST_COLOR 0x0307u
#define GXGL_FUNC_ADD 0x8006u
#define GXGL_MIN 0x8007u /* GL_EXT_blend_minmax; vitaGL.h l. 285 (GXM: SCE_GXM_BLEND_FUNC_MIN) */
#define GXGL_MAX 0x8008u /* l. 286 */
#define GXGL_FUNC_SUBTRACT 0x800Au
#define GXGL_FUNC_REVERSE_SUBTRACT 0x800Bu
#define GXGL_NEVER 0x0200u /* … + 1 LESS, + 2 EQUAL, + 3 LEQUAL, + 4 GREATER, + 5 NOTEQUAL, + 6 GEQUAL, + 7 ALWAYS: el orden de GXCompare */
#define GXGL_FRONT 0x0404u
#define GXGL_BACK 0x0405u
#define GXGL_FRONT_AND_BACK 0x0408u
#define GXGL_CW 0x0900u
#define GXGL_CCW 0x0901u

/* lo que escribe el fragmento (GxSombOpc.salida de gxsomb.h): la parte de la operación lógica que no es mezcla y el alfa de destino */
enum { GXGL_SAL_TEV = 0, GXGL_SAL_INV = 1, GXGL_SAL_CERO = 2, GXGL_SAL_UNO = 3, GXGL_SAL_ID = 4, GXGL_SAL_Z = 5, GXGL_SAL_ALFA_EFB = 0x10 };

/* marcas (GxGlEstado.marcas y por dibujo en la herramienta) */
enum {
    GXGL_M_DITHER = 1u << 0,          /* cmode0 bit 2: el dither de GX no se hace */
    GXGL_M_ZTEMPRANA = 1u << 1,       /* peCtrl bit 6 (Z antes de la textura) con escritura de Z y un alpha compare que puede descartar */
    GXGL_M_RGBA6 = 1u << 2,           /* EFB RGBA6_Z24: se guarda en 8 bits (aurora igual) */
    GXGL_M_RGB565 = 1u << 3,          /* EFB RGB565_Z16 (antialias): ídem, y la Z en 24 */
    GXGL_M_FMT_RARO = 1u << 4,        /* peCtrl & 7 ≥ 3 (Z24 solo, YUV): como RGB8 */
    GXGL_M_ZESC_SIN_TEST = 1u << 5,   /* zmode con compare 0 y update 1: sin escritura (como aurora) */
    GXGL_M_DSTALFA_MEZCLA = 1u << 6,  /* alfa de destino con un factor de alfa de origen en la mezcla de color: el factor sale de alfa_efb */
    GXGL_M_LOGIC_APROX = 1u << 7,     /* operación lógica aproximada (no exacta: gxgl_logicop.exacta = 0) */
    GXGL_M_LINEA = 1u << 8,           /* lote de líneas o puntos: no se dibuja */
    GXGL_M_COPIA = 1u << 9,           /* muestrea la física de un destino de copia del EFB (T9.11) */
    GXGL_M_IND = 1u << 10,            /* marcas de gxtev (indirecto, textura Z, alfa de bump, rarezas) */
    GXGL_M_SIN_TEX = 1u << 11,        /* un mapa que se muestrea no se pudo resolver (gxtex NULL): textura negra */
    GXGL_M_CULL_TODO = 1u << 12,      /* cull de las dos caras (los triángulos no dibujan) */
    GXGL_M_CLR_AUSENTE = 1u << 13,    /* el sombreador lee un color de vértice que el VCD no trae (vale 0: contrato de gxtev y aurora) */
    GXGL_M_MIPS_CORTOS = 1u << 14     /* una textura con mips sin la cadena entera hasta 1×1: en GL se completa en RGBA8 (gxgl.c, subir_completando) */
};

/* el estado de GLES2 de un dibujo (gxgl_traducir) */
typedef struct GxGlEstado {
    uint8_t blend;                       /* glEnable(GL_BLEND) */
    uint32_t eq_rgb, eq_a;               /* glBlendEquationSeparate */
    uint32_t src_rgb, dst_rgb, src_a, dst_a; /* glBlendFuncSeparate */
    uint8_t mask[4];                     /* glColorMask */
    uint8_t salida;                      /* GXGL_SAL_* (sin ID: ese lo pone el render de --ids) */
    uint8_t logic, op;                   /* cmode0 en modo lógico y la operación (0-15) */
    uint8_t z_test;                      /* glEnable(GL_DEPTH_TEST) */
    uint32_t z_func;                     /* glDepthFunc */
    uint8_t z_escribe;                   /* glDepthMask */
    float z_cerca, z_lejos;              /* glDepthRangef */
    uint8_t cull;                        /* glEnable(GL_CULL_FACE) */
    uint32_t cara;                       /* glCullFace (glFrontFace(GL_CW) siempre) */
    int32_t sc_x, sc_y, sc_w, sc_h;      /* glScissor (GL: y desde abajo) */
    float vp_x, vp_y, vp_w, vp_h;        /* el viewport de GX en el EFB (y hacia abajo), sin los 342 */
    float proy[16];                      /* u_proy (4 filas de 4) */
    float zr[2];                         /* u_zr del fragmento con niebla: (sz/2, oz − sz/2) (gxsomb.h, gx_z) */
    uint8_t fmt_pix;                     /* BP 0x43 & 7 */
    uint8_t alfa_efb;                    /* el EFB tiene alfa (RGBA6) */
    uint32_t marcas;                     /* GXGL_M_* que salen del registro */
} GxGlEstado;

/* del registro r (solo bp[] y xf_reg[]) al estado de GLES2, con un EFB de ancho × alto */
void gxgl_traducir(const GxRegFile* r, uint32_t ancho, uint32_t alto, GxGlEstado* e);

/* la operación lógica op (0-15) con mezcla de GLES2 + lo que hace el fragmento (gxgl_estado.c, el porqué de cada fila) */
typedef struct GxGlLogic {
    uint8_t salida;          /* GXGL_SAL_TEV / INV / CERO / UNO */
    uint8_t blend;           /* 0: sin mezcla (lo que sale del fragmento, tal cual) */
    uint32_t eq, src, dst;   /* GLenum */
    uint8_t exacta;          /* 1: exacta en 8 bits; 0: aproximada (error medio en err_medio/100 niveles sobre los 65 536 pares) */
    uint16_t err_medio;      /* × 100 */
    uint8_t err_max;
    uint8_t extremos;        /* 1: exacta cuando s y d son 0 o 255 */
} GxGlLogic;
const GxGlLogic* gxgl_logicop(unsigned op);
/* la misma derivación SOLO con lo que la mezcla de GX puede expresar (sin tocar el fragmento: lo que gxtrad manda a aurora por el BP 0x41):
 * {mezcla, resta, factor de origen, factor de destino} con los códigos GX_BL_*. Decisión del usuario (02/12/26, opción b): es
 * gxestado_logicop_aprox (una sola tabla para aurora, el PC y la Vita) */
const uint8_t* gxgl_logicop_gx(unsigned op);

/* ---------------------------------------------------------------- RKO (03/12/26 01:23) — T9.11 (A): escala, aspecto, copias y ritmo (puro) */
#define GXGL_LOG_ANCHO 640u /* el EFB lógico de aurora (vi::configured_fb_size): 640×480 */
#define GXGL_LOG_ALTO 480u
/* tamaño físico del EFB: alto = lround(480·escala), ancho = lround(alto·aspecto); aspecto ≤ 0 = 4:3 (lround(640·escala)) (aurora_comun.cpp tam_efb) */
void gxgl_tam(float escala, float aspecto, uint32_t* ancho, uint32_t* alto);
/* gxgl_traducir con un FBO físico de ancho × alto y ex × ey píxeles físicos por píxel lógico; proy7 (XF 0x1020-0x1026), vp6 (XF 0x101A-0x101F) y
 * sc2 (BP 0x20, 0x21) reemplazan a los del registro si no son NULL (los valores de la clase del 16:9). Con ex = ey = 1 y NULL = gxgl_traducir */
void gxgl_traducir_esc(const GxRegFile* r, uint32_t ancho, uint32_t alto, float ex, float ey, const uint32_t* proy7, const uint32_t* vp6,
                       const uint32_t* sc2, GxGlEstado* e);
/* el rect físico de una copia (origen x, y y tamaño w, h lógicos) en un EFB físico ancho × alto: out = x0, y0, ancho, alto (map_logical_copy_rect) */
void gxgl_copia_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t ancho, uint32_t alto, float ex, float ey, int32_t out[4]);
/* el tamaño físico del destino de una copia (dw × dh lógicos): lround(d·esc), mín. 1 (scale_copy_dst con la «interna») */
void gxgl_copia_dst(uint32_t dw, uint32_t dh, float ex, float ey, uint32_t* w, uint32_t* h);
/* el filtro vertical de copia de BP 0x53/0x54 combinado (arriba, centro, abajo; 64 = 1) */
void gxgl_filtro_v(uint32_t bp53, uint32_t bp54, uint32_t out[3]);
/* el ritmo (simulado): el frame del juego que muestra el vblank m de una pantalla de hz_pant con el juego a hz_juego (el último acabado, con
 * fase de medio frame: floor((m + 0,5)·hz_juego/hz_pant)); con hz_juego = hz_pant, m */
uint32_t gxgl_ritmo(uint32_t m, double hz_juego, double hz_pant);

/* ---------------------------------------------------------------- el render (gxgl.c, GLES2) */
/* RKO (02/12/26 23:07) — T9.10c (R): el centro de muestreo de la GC (7/12 del píxel) frente al de GL (1/2): u_proy mueve la geometría esto (en px del EFB)
 * arriba y a la izquierda (gxgl_estado.c; T7.16, aurora kPixelCenterOffset) */
#define GXGL_CENTRO_PX (1.0 / 12.0)
#define GXGL_PALETA_PEQ 8u /* el segundo tamaño de paleta (decisión del usuario, 02/12/26): bit de la clave del programa */

typedef struct GxGl GxGl;
/* RKO (03/12/26 01:23) — T9.11 (A): una copia del EFB para el oráculo de B (cfg.cb_copia): se llama en tres fases. fase 0: antes de copiar (el EFB
 * tal cual: gxgl_leer / gxgl_leer_z); 1: copiada, antes del borrado (gxgl_copia_leer del destino); 2: tras el borrado (si borra) */
typedef struct GxGlCopiaInfo {
    uint32_t frame, n;          /* frame de gxgl (como GxGl.frame) y n.º de copia en el frame (las de pantalla incluidas) */
    uint8_t fase;
    uint8_t hecha;              /* 1: la copia se hizo (0: de Z, de pantalla sin cfg.xfb o formato que no se hace) */
    GxEstCopia c;               /* descrita por gxestado */
    uint32_t bp[12];            /* crudos: 0x43, 0x49, 0x4A, 0x4B, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54 */
    uint32_t bp40, bp41;        /* zmode y cmode0 (las máscaras del borrado) */
    float ex, ey;
    int32_t rect[4];            /* rect físico x0, y0, ancho, alto (gxgl_copia_rect) */
    uint32_t dst_w, dst_h;      /* la textura de destino (física) */
    uint8_t lineal, n_x, n_y;   /* muestreo del EFB y tomas por eje */
} GxGlCopiaInfo;
typedef void (*GxGlCopiaCb)(void* ud, GxGl* g, const GxGlCopiaInfo* c);

/* RKO (06/12/26 10:46) — T9.13c (A): EL SUPERMUESTREO DE UNA MUESTRA COMO OPCIÓN (cfg.ss; decisión del usuario del 06/12/26: ss = 1 por defecto o 2,
 * elegible en ejecución; el menú de T9.16 lo leerá de aquí; el defecto definitivo, en T9.19). Siempre en la Vita; en el PC SOLO si se compila con
 * -DGXGL_SS (la emulación de B: el gxgl del PC de siempre no cambia ni un byte; con la macro, cfg.ss = 0 lee la variable GXGL_SS=K). Con K = cfg.ss > 1:
 *  - gxgl pinta POR DENTRO a K× (FBO de cfg.ancho·K × cfg.alto·K, esc ×K): el llamador da el tamaño de siempre (640×528, 960×544, 725×544…) y g->cfg
 *    queda con el interno tras gxgl_iniciar (g->ss_ancho/ss_alto guardan el pedido);
 *  - u_proy se mueve para que la muestra (K/2, K/2) de cada bloque K×K (en el ORDEN DEL EFB: fila K/2 contando desde ARRIBA) vea el k + 7/12 de la GC
 *    (el desplazamiento va en píxeles físicos de 1×, también a escala ≠ 1) y el LOD de todos los mapas sube log2(K) (y, a escala ≠ 1, la regla de aurora
 *    con la escala de 1×);
 *  - gxgl_leer devuelve el tamaño SIN ss: esa muestra de cada bloque (nada de glBlitFramebuffer: con K par, el NEAREST de GL coge la fila K/2 desde
 *    ABAJO, ½ píxel lógico en «y» — latente (a) de R en 2a2);
 *  - LAS COPIAS DEL EFB Y LA DEL XFB VUELVEN A 1× (latente b): rect, destino, tomas y filtro como sin ss (el tamaño de destino de GX a la escala física),
 *    y cada texel de 1× que lee el sombreador de copia es esa muestra (K·x + K/2, K·y + K/2) del EFB interno; el borrado tras copiar, en el rect ×K. Así
 *    la copia mide lo mismo que a 1× y el +log2(K) del LOD también vale para los mapas que la leen. Con ss, el bilineal de la GPU no se usa (cfg.bilineal_gpu
 *    se ignora: el de a mano, el de serie);
 *  - CONTROL DE MEMORIA (latente c): K ∈ {2, 3, 4}; en la Vita el FBO interno (color RGBA8 + Z de 32 bits: 8 bytes por píxel, ×K²) tiene que caber en la
 *    VRAM libre de vitaGL dejando GXGL_SS_RESERVA_KIB; si no cabe, o K > 2 (3-4 rechazados en la Vita y en el PC: decisión del usuario 06/12/26): K = 1 y el porqué en g->ss_aviso («» si nada). */
#if defined(__vita__) && !defined(GXGL_SS)
#define GXGL_SS 1
#endif
#define GXGL_SS_RESERVA_KIB (16u * 1024u) /* VRAM de vitaGL que el FBO a K× tiene que dejar libre (texturas, copias, búferes de la escena) */

typedef struct GxGlCfg {
    uint32_t ancho, alto;  /* EFB: 640 × 528 por defecto */
    uint8_t pal_peq;       /* matrices de la paleta pequeña (0: solo la de GXPAQ_PALETA_DEF) */
    uint8_t memo;          /* 0: describir en cada lote; 1: gxtev_describir_memo; 2: memo + tev_cambia de gxpaq (sin describir si no cambió) */
    uint8_t comprobar_memo; /* 1: además describe siempre y compara (cuenta st.memo_mal) */
    uint8_t ids;           /* 1: render de --ids (salida = n.º de dibujo + 1, sin mezcla); 2: render de la Z (salida = z de 24 bits, sin mezcla);
                            * RKO (03/12/26 02:11) — T9.11 (A): 3 = como 2 pero el color solo se escribe donde se escribe la Z (= el búfer de Z, para GXPeekZ) */
    uint8_t sin_gl;        /* 1: todo menos las llamadas de dibujo y de estado de GL (medir la CPU) */
    uint8_t clr_blanco;    /* diagnóstico: el color de vértice ausente = (1, 1, 1, 1) en vez de 0 (lo que hace Dolphin) */
    uint8_t cmpr_gx;       /* diagnóstico (solo para medir frente a aurora): los BC1 se decodifican en la CPU con las mezclas de GX (3/8-5/8; aurora
                            * decodifica CMPR como GX) en vez de subirlos comprimidos (el BC1 de la GPU: 1/3-2/3, lo de la Vita) */
    uint8_t copia_blanca;  /* diagnóstico: los mapas que leen el destino de una copia del EFB se muestrean como blanco opaco (T9.11 aún no copia) */
    uint8_t z_aurora;      /* diagnóstico (solo para medir frente a aurora; NO es GLES2): Z en GL_DEPTH_COMPONENT32F de ES3 e invertida, como aurora
                            * (lib/webgpu/gpu.cpp, Depth32Float y gx::UseReversedZ); el hardware tiene Z entera de 24 bits, que es lo de por defecto */
    int32_t volcar_lote;   /* diagnóstico: ≥ 0, gxtev_texto de ese lote de cada frame a stderr con volcar_frame (1 = sí) */
    uint8_t volcar_frame;
    /* RKO (03/12/26 01:23) — T9.11 (A): todo a 0 = T9.10c */
    float esc_x, esc_y;    /* píxeles físicos por píxel lógico del EFB (0 = 1; con ancho × alto de gxgl_tam: ancho/640 y alto/480) */
    uint8_t ancho169;      /* 1: 16:9 (el llamador hizo gxestado_ancho(es, 1, k)): cada lote con los valores de su clase */
    uint8_t copias;        /* 1: las copias del EFB a textura (y gxtex las sirve por dirección) */
    uint8_t copia_aurora;  /* diagnóstico: los formatos como aurora (565 sin cuantizar, 5A3 y RGBA8 tal cual, I4 de y sin redondear) */
    uint8_t antiparpadeo;  /* el filtro vertical de las copias (BP 0x53/0x54), como SCON4_VENTANA_ANTIPARPADEO / dffview --antiparpadeo */
    uint8_t xfb;           /* 1: la copia al XFB a su textura (gxgl_presentar) */
    uint8_t z_legible;     /* 1: la Z del EFB como textura de profundidad (GL_OES_depth_texture): gxgl_leer_z y gxgl_peekz */
    uint8_t bilineal_gpu;  /* RKO (03/12/26 01:47) — T9.11 (A): 1 = las tomas de la caja con el filtro LINEAR de la GPU (como aurora); 0 (por defecto) = bilineal A
                            * MANO en float de 32 (4 lecturas NEAREST por toma, el orden de operaciones acordado con B: AVISOS 01:46-01:47): PC = Vita */
    GxGlCopiaCb cb_copia;  /* NULL = nada */
    void* ud_copia;
#ifdef GXGL_SS
    uint8_t ss;            /* RKO (06/12/26 10:46) — T9.13c (A): supermuestreo de una muestra (arriba): 0/1 = apagado, 2 (3-4 se rechazan: K = 1 con aviso) */
#endif
} GxGlCfg;

typedef struct GxGlStats {
    uint32_t lotes, dibujos, llamadas, cambios_prog, cambios_estado, cambios_tex, prog_nuevos, prog_vivos, quitados;
    uint32_t clr_ausente;             /* dibujos cuyo sombreador lee un color de vértice que el VCD no trae (= 0, contrato; Dolphin: blanco) */
    uint32_t lotes_pal[2];            /* lotes con la paleta pequeña / grande */
    uint32_t lotes_linea, lotes_copia, lotes_sin_tex, lotes_ind;
    uint32_t describe, reutiliza, memo_mal, tev_igual; /* tev_igual: lotes con tev_cambia = 0 de gxpaq (memo 2: ni siquiera la foto) */
    uint32_t logic[16];               /* lotes en modo lógico, por operación */
    uint32_t copias, copias_borran, copias_pantalla;
    uint32_t marcas_or;
    uint64_t ns_paq, ns_lotes, ns_dibujo; /* gxpaq_frame (con los ganchos), de ellos los ganchos (texturas + TEV + uniformes), el bucle de GL */
    /* RKO (03/12/26 01:23) — T9.11 (A) */
    uint32_t copias_hechas, copias_z, copias_fmt_raro, copias_caja, copias_filtro, copias_nuevas; /* nuevas: textura creada o rehecha */
    uint32_t lee_copia, lee_copia_fmt, lee_copia_tam; /* mapas de lotes servidos con una copia; con otro formato de lectura; con otro tamaño */
    uint32_t xfb_copias, xfb_gamma, xfb_escala_y;     /* copias al XFB hechas (cfg.xfb); con gamma ≠ 1; con escala Y ≠ 1 */
    uint32_t copias_vivas, kb_copias;                 /* texturas de copia vivas (todas las del GxGl) y su memoria (RGBA8, KiB) */
    uint32_t llamadas_copia;                          /* llamadas de GL extra de las copias (dibujos + cambios) */
    uint64_t ns_copias;                               /* CPU de las copias (dentro de ns_dibujo) */
} GxGlStats;

/* un programa de la caché: (clave de gxtev, paleta, salida) */
typedef struct GxGlProg GxGlProg;
typedef struct GxGlLote GxGlLote; /* interno: lo que el gancho prepara para cada lote */

struct GxGl {
    GxGlCfg cfg;
    GxGlStats st;
    GxPaq paq;
    GxTexCache tex;
    GxTevMemo memo;
    GxEstado* es;
    uint32_t fbo, rb_color, rb_z;   /* GLuint */
    uint32_t tex_blanca;            /* GLuint: 1×1 blanca (copia_blanca) */
    GxGlProg** prog;                /* uno a uno (los lotes guardan punteros) */
    uint32_t n_prog, cap_prog;
    GxGlLote* lotes;
    uint32_t n_lotes, cap_lotes;
    GxTevDesc* desc;                /* el último descrito (memo por lote) */
    uint32_t copias_dst[64], n_copias_dst; /* físicas de los destinos de las copias del EFB vistas (para GXGL_M_COPIA) */
    void* sucesos;                  /* interno */
    uint32_t n_sucesos, cap_sucesos;
    uint32_t frame;
    char* txt[2];                   /* búferes de texto de gxsomb */
    const uint32_t* quitar;         /* gxgl_quitar: dibujos (n.º de gxdec, en orden creciente) que el siguiente frame no pinta */
    uint32_t n_quitar;
    int error;                      /* error de GL o de compilación (el primero) */
    char error_txt[256];
    /* RKO (03/12/26 01:23) — T9.11 (A): copias, XFB, presentación y Z legible (rb_color ya no se usa: el color del EFB es la textura efb_tex) */
    uint32_t efb_tex, z_tex;        /* GLuint: color del EFB (siempre textura) y Z como textura (cfg.z_legible; si no, rb_z) */
    void* ctex;                     /* interno: las texturas de las copias por física de destino */
    uint32_t n_ctex, cap_ctex;
    void* cprog;                    /* interno: los programas de copia (por formato y variante) */
    uint32_t n_cprog;
    uint32_t xfb_tex, xfb_fbo, xfb_w, xfb_h, xfb_frame; /* la última copia al XFB (cfg.xfb) y el frame en que se hizo */
    uint32_t pant_tex, pant_fbo, pant_w, pant_h;        /* la pantalla de gxgl_presentar */
    uint32_t pz_tex, pz_fbo, pz_n;  /* GXPeekZ: n×1 RGBA8 */
    uint32_t n_copia_frame;         /* copias del frame en curso (GxGlCopiaInfo.n) */
    /* RKO (03/12/26 02:06) — T9.11 (A): GXPeekZ en un punto del frame (gxgl_peekz_pedir) */
    uint32_t pz_dib, pz_pedidos, pz_hechos;
    uint16_t pz_xy[2u * 64u];
    uint32_t pz_z[64];
#ifdef GXGL_SS
    /* RKO (06/12/26 10:46) — T9.13c (A): el supermuestreo (arriba): K en uso (1 = apagado), el tamaño pedido (sin ss) y por qué se apagó si se pidió */
    uint32_t ss, ss_ancho, ss_alto;
    char ss_aviso[160];
#endif
};

/* RKO (03/12/26 01:23) — T9.11 (A): la textura de la copia a la física fis tal como está (fila 0 = la de arriba de la copia): w, h y, si rgba no es
 * NULL, w·h·4 bytes (cap = bytes de rgba). 0 = bien; −1 = no hay copia a esa física o no cabe. fis = GXGL_FIS_XFB: la última copia al XFB */
#define GXGL_FIS_XFB 0xFFFFFFFFu
int gxgl_copia_leer(GxGl* g, uint32_t fis, uint32_t* w, uint32_t* h, uint8_t* rgba, uint32_t cap);
/* la Z del EFB desde 0,0 (cfg.z_legible): w·h·4 bytes con la z de 24 bits en r (bits 16-23), g (8-15) y b (0-7), a = 255; filas en el orden del
 * EFB. −1 sin Z legible */
int gxgl_leer_z(GxGl* g, uint32_t w, uint32_t h, uint8_t* rgba);
/* GXPeekZ: la z de 24 bits del EFB en n puntos LÓGICOS (xy[2i], xy[2i+1]; el centro del píxel físico que contiene el centro del lógico) en este
 * momento (tras el último gxgl_frame). −1 sin Z legible. Coste: un cuadro de n×1 y glReadPixels de n píxeles (espera a la GPU) */
int gxgl_peekz(GxGl* g, uint32_t n, const uint16_t* xy, uint32_t* z);
/* RKO (03/12/26 02:06) — T9.11 (A): GXPeekZ EN SU PUNTO DEL FRAME (lo que hace la consola: la Z del EFB cuando la CPU la pide). Pide n ≤ 64 puntos
 * para el SIGUIENTE gxgl_frame, justo antes del lote que contiene el dibujo n.º `dibujo` (n.º de gxdec; si cae a mitad de un lote, antes de
 * ese lote: los dibujos anteriores del lote aún no están). gxgl_peekz_resultado: los n valores tras ese frame (NULL si no se llegó al dibujo).
 * Es lo que necesita el backend con la petición del juego en la FIFO (un frame tarde, como AuroraReadbackCapturePeeks); cfg.z_legible */
int gxgl_peekz_pedir(GxGl* g, uint32_t dibujo, uint32_t n, const uint16_t* xy);
const uint32_t* gxgl_peekz_resultado(const GxGl* g, uint32_t* n);
/* la presentación: la última copia al XFB (cfg.xfb; sin ella, el EFB entero 640×480 lógico) en una pantalla de ancho × alto, centrada con barras
 * negras si su aspecto no llena (4:3 en 960×544: 725×544) o 1:1 si ya mide eso; lineal = filtro de escalado (0 = NEAREST). rgba (ancho·alto·4,
 * filas de arriba abajo) o NULL. 0 = bien */
int gxgl_presentar(GxGl* g, uint32_t ancho, uint32_t alto, int lineal, uint8_t* rgba);
/* RKO (03/12/26 01:41) — T9.11 (A): diagnóstico para medir frente a las referencias de aurora: la CAPTURA NATIVA de aurora (port/src/gfx/aurora_comun.cpp
 * pedir_captura: copia de los 640×480 lógicos con mipmap a un destino del tamaño físico y readback por punto). A escala ≥ 1 es el EFB tal cual
 * (gxgl_leer); a escala < 1 (544×408, 720×408) la copia REDUCE y la «interna» la escala otra vez (462×347 a 0,85) y el readback la vuelve a
 * ampliar: la referencia sale más borrosa que el EFB de aurora, y esto hace lo mismo con el de gxgl. rgba: w·h·4 (w × h = el rect físico) */
int gxgl_captura_aurora(GxGl* g, uint8_t* rgba, uint32_t* w, uint32_t* h);
#ifdef GXGL_SS
/* RKO (06/12/26 11:11) — T9.13c (A): olvida las copias del EFB hechas (como un GxGl recién iniciado; gxgl.c) */
void gxgl_copias_olvidar(GxGl* g);
/* RKO (08/12/26 15:55) — T9.16a (B): EL TAMAÑO DEL EFB EN CALIENTE (el menú de la Vita, port/src/vita/vita_opciones.h): el tamaño pedido (sin ss, como cfg.ancho/
 * alto de gxgl_iniciar), su escala, el 16:9 (cfg.ancho169; el llamador pone gxestado_ancho) y el ss (cfg.ss, con su control de memoria). Rehace el EFB y su Z
 * en el mismo FBO y BORRA las copias del EFB y el XFB (el frame siguiente las rehace: queda como un GxGl recién iniciado con ese tamaño); programas, texturas
 * de gxtex y caché de DL se quedan. Entre dos frames, en el hilo del contexto y con gxgl_frame_cpu quieto (lee g->cfg). 0 = bien; −1 = tamaño que no vale;
 * −2 = en la Vita no cabe en la VRAM (EFB nuevo + copias + GXGL_SS_RESERVA_KIB; vitaGL libera en diferido): no cambia NADA; −3/−4 = FBO incompleto / error de GL */
int gxgl_cambiar_tam(GxGl* g, uint32_t ancho, uint32_t alto, float esc_x, float esc_y, int ancho169, unsigned ss);
#endif
/* para el oráculo de B (sintético y mutantes, sin .dff; AVISOS 01:27): sube un EFB de W×H (= cfg.ancho × cfg.alto; rgba con las filas del EFB de
 * arriba abajo; z24 opcional, necesita cfg.z_legible), hace la copia de bp[] (BP 0x52 y los suyos: 0x40 0x41 0x43 0x49 0x4A 0x4B 0x4D 0x4E
 * 0x4F 0x50 0x51 0x53 0x54) por el mismo camino que un frame (sombreador y borrado; con cfg.copias o cfg.xfb) y devuelve el destino (DW·DH·4,
 * fila 0 = la de arriba de la copia; DW × DH = gxgl_copia_dst, o el XFB) y, si no son NULL, el EFB y la Z de después. 0 = bien */
int gxgl_copia_probar(GxGl* g, const uint32_t bp[256], const uint8_t* rgba, const uint32_t* z24, uint32_t W, uint32_t H, uint8_t* dst, uint32_t* DW,
                      uint32_t* DH, uint8_t* rgba_tras, uint32_t* z_tras);

#ifdef __vita__
/* RKO (04/12/26 18:17) — T9.13b-2a (A): solo en la Vita (vitaGL; gxgl.c, la cabecera de la parte __vita__): las cuentas acumuladas del proceso (el llamador
 * las pone a cero o resta) y la carpeta de la caché GXP (NULL = sin caché). ns_tex: gxtex_mapa y gxtex_cache_validar (dentro de ns_lotes/ns_paq);
 * ns_prog: crear programas nuevos (compilar y enlazar o leer de la caché; dentro de ns_dibujo); compilados: pares compilados en la consola; de_cache:
 * leídos de la caché; cache_mal: ficheros con otra clave o rotos; cache_escritos / cache_fallos: guardados / no; fallos: no compila o no enlaza */
typedef struct GxGlVita {
    uint64_t ns_tex, ns_prog;
    uint32_t compilados, de_cache, cache_mal, cache_escritos, cache_fallos, fallos;
    uint32_t err_tex; /* RKO (04/12/26 18:39) — T9.13b-2a (A): errores de GL al subir texturas */
    uint32_t atr_mal; /* RKO (04/12/26 20:52) — T9.13b-2a (A): atributos cuya posición según glGetAttribLocation no es la de glBindAttribLocation */
    uint32_t reenlazados; /* RKO (04/12/26 21:47) — T9.13b-2a (A): programas reenlazados para quitar huecos en las posiciones de los atributos */
    uint32_t copias_comp, copias_cache; /* RKO (06/12/26 10:46) — T9.13c (A): programas de copia/presentación compilados en la consola / leídos de la caché GXP */
    /* RKO (11/12/26 11:08) — T9.19 (B): el censo de las texturas subidas (acumulado; no las vivas): 0 BC1 comprimida, 1 BC1 → RGBA8, 2 mips completados en RGBA8, 3 las demás
     * (RGBA8 expandidas); número y KiB del nivel 0 ×4/3 si tiene mips */
    uint32_t tex_n[4], tex_kib[4];
} GxGlVita;
extern GxGlVita gxgl_vita;
/* RKO (04/12/26 18:39) — T9.13b-2a (A): traza de los pasos con riesgo (antes de glProgramBinary, de compilar, errores de textura); NULL = nada. El llamador
 * la escribe y la sincroniza con el disco antes de volver (si la consola se cuelga, la última línea dice dónde) */
extern void (*gxgl_vita_traza)(const char* txt);
extern const char* gxgl_vita_gxp_dir;
/* RKO (04/12/26 22:06) — T9.13b-2a (A): pruebas de la entrega 10: bit 1 = vértices, matrices e índices de cada lote en VBO/IBO (glBufferData);
 * bit 2 = la paleta de cada lote en su propio sitio del frame (no un búfer reutilizado) */
extern unsigned gxgl_vita_modo;
/* RKO (05/12/26 09:37) — T9.13b-2a2 (A): las 5 escenas que tiran la app en el 1.er frame suben texturas BC1 que ninguna de las buenas sube (censo del PC:
 * 32×32 con 6 niveles, 32×144, 96×96). gxgl_vita_bc1: qué BC1 van como RGBA8 (bc1_gx, las mezclas de GX) en vez de glCompressedTexImage2D: bit 1 = las de
 * lado no potencia de 2, bit 2 = las de más de un nivel, bit 4 = todas (0 = todas comprimidas, lo de 2a). gxgl_vita_traza_tex: una línea de traza
 * antes de subir cada textura (formato, tamaño, niveles y cómo va). RKO (05/12/26 10:14): medido en la PSTV (entrega 1b): con bc1=1 la app cae subiendo la BC1 32×32 de
 * 6 niveles comprimida (la 128×128×8 y la 128×256×9 suben bien); con bc1=2 y bc1=4 las 6 escenas corren. Por defecto 2 */
/* RKO (11/12/26 11:08) — T9.19 (B): bit 8 = las BC1 con un lado < 64 como RGBA8 y las demás COMPRIMIDAS aunque tengan mips (manda sobre el bit 2): para medir el ancho de banda de las
 * texturas (la caída de 2a2 fue con una 32×32 de 6 niveles; las de 128×128×8 y 128×256×9 subían bien). La app: pruebas/app_gpu_bc1.txt con el número */
extern unsigned gxgl_vita_bc1;
extern int gxgl_vita_traza_tex;
/* RKO (11/12/26 10:53) — T9.19 (B): DIAGNÓSTICOS DE LA GPU POR PARTES (la app: pruebas/app_gpu_*.txt; 0 = nada). GXGL_DIAG_TIJERA: cada lote con la tijera a 8×8 píxeles (la
 * geometría, los estados y los sombreadores enteros, sin relleno: separa el coste por píxel del de por vértice/llamada). GXGL_DIAG_SIN_LOTES: sin
 * las llamadas de dibujo de los lotes (el estado, los uniformes, los atributos y las copias, el borrado y la presentación, sí). Lo pone el hilo del
 * render entre dos frames; la imagen sale mal a propósito */
#define GXGL_DIAG_TIJERA 1u
#define GXGL_DIAG_SIN_LOTES 2u
/* RKO (11/12/26 11:05) — T9.19 (B): para la cuña negra del suelo a 480×272: GXGL_DIAG_COPIA_BLANCA = los mapas que leen una copia del EFB, blanco opaco (como --copia-blanca del PC);
 * GXGL_DIAG_SIN_CULL = ningún lote descarta caras */
#define GXGL_DIAG_COPIA_BLANCA 4u
#define GXGL_DIAG_SIN_CULL 8u
extern unsigned gxgl_vita_diag;
/* RKO (11/12/26 11:00) — T9.19 (B): las opciones del compilador de sombreadores de vitaGL con las que se compila (opt 0-4 = SHARK_OPT_SLOW…UNSAFE, fastmath, fastprecision,
 * fastint): entran en la clave de la caché GXP. Quien las cambia llama también a vglSetupRuntimeShaderCompiler con las mismas ANTES del primer programa.
 * De serie {2, 0, 0, 0} (la clave de siempre) */
extern int gxgl_vita_shark[4];
/* RKO (11/12/26 11:37) — T9.19 (B): 1 = la Z del EFB en un renderbuffer GL_DEPTH_COMPONENT16 en vez de 24 bits (diagnóstico de la app: pruebas/app_gpu_z16.txt al arrancar;
 * menos memoria que guardar y cargar en cada copia del EFB; puede haber peleas de Z en lo lejano). 0 = como siempre */
extern int gxgl_vita_z16;
/* RKO (11/12/26 13:08) — T9.19 (B2): DIAGNÓSTICO: λ (log2) que se suma al LOD de TODOS los mapas sin ss (app: pruebas/app_gpu_lod.txt «x», en marcha). Con ss×2
 * sobre 480 (EFB 960×544) la GPU de la PSTV va 30 ms por debajo del 960 nativo y la diferencia más grande es el λ (+1 con ss: los mips de 480): esto lo mide.
 * 0 = como siempre (cambia la imagen: texturas más borrosas) */
extern float gxgl_vita_lod_mas;
/* RKO (05/12/26 09:44) — T9.13b-2a2 (A): SUPERMUESTREO DE UNA MUESTRA. GXM redondea las posiciones de pantalla a 1/16 de píxel (B: la firma de la PSTV en los
 * 8 frames de personajes; radeonsi, 1/256), y a 1/16 ni un rasterizador perfecto pasa la puerta frente a aurora; a 1/32 sí. Con gxgl_vita_ss = K > 1 el
 * llamador pinta a escala interna K (cfg.ancho/alto ×K, esc_x = esc_y = K) y se queda, de cada bloque K×K, con la muestra (K/2, K/2) sin filtrar
 * (glBlitFramebuffer NEAREST de K× a 1× elige justo esa): u_proy se mueve para que esa muestra vea el k + 7/12 lógico de la GC y el LOD de todos los
 * mapas sube log2(K) (las derivadas a K× son 1/K). Equivale a rasterizar a 1× con 1/(16K) de píxel. 1 = apagado (lo de 2a)
 * RKO (06/12/26 10:46) — T9.13c (A): YA NO ES UNA GLOBAL: es cfg.ss (GXGL_SS, arriba), con las copias, el XFB, la lectura y el control de memoria dentro de gxgl */
/* RKO (06/12/26 10:46) — T9.13c (A): LOS SOMBREADORES DE COPIA Y PRESENTACIÓN, EN LA PREPARACIÓN (0 compilaciones en el frame). En la Vita son GLSL (los traduce
 * vitaGL) y pasan por la MISMA caché GXP que los de gxsomb (clave entera: versión, los dos textos —con el #define de la variante y el de ss— y los
 * atributos). gxgl_vita_preparar_copias crea en g (con su cfg: ss, copia_aurora, z_legible) los programas de copia que puede pedir un frame: todas = 0,
 * los del corpus (XFB, presentación y las copias RGB565 y R4; con y sin el filtro vertical si cfg.antiparpadeo); todas = 1, además todos los formatos
 * que se hacen (fmt_hecho). Devuelve cuántos compiló (los demás venían de la caché o ya vivían); −1 sin caché o si alguno no compila. Las cuentas,
 * en gxgl_vita (copias_comp, copias_cache: también las de los que se crean dentro de un frame, que así se ven) */
int gxgl_vita_preparar_copias(GxGl* g, int todas);
/* RKO (04/12/26 22:02) — T9.13b-2a (A): cada programa de gxgl pinta un cuadrado conocido con u_proy/u_pal identidad (gxgl.c); al .gl.txt */
#include <stdio.h>
void gxgl_vita_prueba_progs(GxGl* g, FILE* txt);
/* RKO (05/12/26 21:08) — T9.13b-2b (B, pedido a A): la preparación de los CG (B1): crea el programa de (forma, clave de gxtev, paleta 0 = la pequeña / 1 = la de
 * 64, salida) como si lo pidiera un lote, con la caché GXP de gxgl_vita_gxp_dir (obligatoria). 0 = estaba en la caché (leído y cargado), 1 = compilado y
 * escrito en la caché, 2 = ya vivo en este GxGl, −1 = sin caché, −2 = no compila / no enlaza, −3 = compilado pero no se pudo escribir */
int gxgl_vita_preparar(GxGl* g, const GxTevForma* forma, uint64_t clave, unsigned pal, unsigned salida);
#endif
#if defined(__vita__) || defined(GXGL_VOLCADO)
/* RKO (04/12/26 21:43) — T9.13b-2a (A): VOLCADO de los primeros lotes (atributos tal como van a glVertexAttribPointer, índices, CRC de los vértices,
 * 3 vértices decodificados y los uniformes u_proy, u_pal, u_v tal como van a glUniform*) para comparar la Vita con el PC. gxgl_volcar_lotes = cuántos
 * lotes quedan por volcar (−1 = leer GXGL_VOLCAR del entorno la 1.ª vez); cada línea va a gxgl_volcar_fn (NULL = stderr). En el PC solo con
 * -DGXGL_VOLCADO (el gxgl de siempre no cambia) */
extern int gxgl_volcar_lotes;
extern void (*gxgl_volcar_fn)(const char* txt);
#endif

/* el contexto GLES2 lo hace el llamador; crea el FBO. 0 = bien */
int gxgl_iniciar(GxGl* g, const GxGlCfg* cfg, GxEstado* es);
void gxgl_cerrar(GxGl* g);
/* un frame: borra el EFB (BP 0x4F/0x50/0x51 vigentes), gxpaq_frame con los ganchos y dibuja. Devuelve el código de gxpaq_frame */
int gxgl_frame(GxGl* g, const uint8_t* fifo, uint32_t len, const GxMemView* mem);
/* RKO (05/12/26 21:16) — T9.13b-2b (A): EL FRAME PARTIDO EN DOS, para el render en su propio hilo/núcleo (gxcola.h, contratos pendientes). Siempre en la Vita; en el PC
 * SOLO si se compila gxgl.c con -DGXGL_PARTIDO (el oráculo de B: el objeto de gxgl.c del PC de siempre no cambia ni un byte). Entonces gxgl_frame =
 * gxgl_frame_gl(g, gxgl_frame_cpu(g, …)) (la serie, el mismo camino de código).
 *   gxgl_frame_cpu: el lado del TRABAJADOR (el de gxcola), SIN UNA SOLA LLAMADA DE GL: pone g->st a 0, avanza g->frame, guarda los registros del borrado
 *     del EFB (BP 0x43, 0x4F-0x51 vigentes al empezar), gxtex_cache_frame (+ gxtex_cache_validar en la Vita) y gxpaq_frame con los ganchos (g->lotes, las
 *     arenas, los sucesos, la caché de texturas). Las SUBIDAS de texturas no se hacen: el nombre de GL sale de una RESERVA de glGenTextures (la rellena
 *     el render; L->tex lleva ya el nombre definitivo) y la textura va a una COLA; las expulsiones van a la misma cola como «borrar» (una subida aún
 *     en la cola de una textura expulsada se anula). Devuelve el código de gxpaq_frame.
 *   gxgl_frame_gl: el lado del RENDER (el hilo del contexto de GL): vacía la cola en orden (sube con el mismo código de siempre, borra), rellena la
 *     reserva, borra el EFB con los registros guardados y hace el bucle de GL. Devuelve rc_cpu. Al volver YA NO LEE nada de lo que escribe el
 *     trabajador (arenas, g->lotes, sucesos, caché de texturas, la cola, la reserva): es el punto del «liberado por el render» (contrato 2 de
 *     gxcola.h); vglSwapBuffers / glFinish / gxgl_leer pueden ir después, a la vez que el gxgl_frame_cpu del frame siguiente.
 * CONTRATO: frame_cpu y frame_gl del MISMO GxGl nunca a la vez (y frame_cpu(N+1) solo tras frame_gl(N)); el que los encadena pone el orden de memoria
 * (semáforos o atómicas seq_cst, como gxcola). g->st: frame_cpu lo pone a 0 y frame_gl lo completa: cópiese tras frame_gl y antes de soltar al trabajador.
 * Si la reserva se agota a mitad de un frame_cpu (más de GXGL_RESERVA_TEX texturas nuevas en un frame), la textura sale como no subida (gxtex la
 * cuenta como error; gxgl_partido.sin_nombre) */
#if defined(__vita__) && !defined(GXGL_PARTIDO)
#define GXGL_PARTIDO 1
#endif
#ifdef GXGL_PARTIDO
#define GXGL_RESERVA_TEX 1024u
int gxgl_frame_cpu(GxGl* g, const uint8_t* fifo, uint32_t len, const GxMemView* mem);
int gxgl_frame_gl(GxGl* g, int rc_cpu);
typedef struct GxGlPartido {
    uint32_t subidas, borrados, anuladas, sin_nombre, cola_max; /* acumulados desde el arranque */
    uint64_t ns_subir;                                           /* acumulado: lo que tarda gxgl_frame_gl en vaciar la cola (convertir a RGBA8 + glTexImage2D) */
    uint32_t fallos, pendientes; /* RKO (05/12/26 22:19) — T9.13b-2b (A, R M2): subidas que fallaron en el render (acumulado; se quedan en la cola y se reintentan
                                  * en el gxgl_frame_gl siguiente: gxtex no se entera) y las que siguen pendientes tras el último vaciado */
    /* RKO (06/12/26 10:46) — T9.13c (A): GXPAQ_ERR_MEMORIA (rc −100: el montón agotado a mitad de gxpaq_frame) YA NO CORTA EL FRAME EN SILENCIO. gxgl_frame_cpu
     * guarda al empezar el estado de GX (el GxEstado entero salvo sus tablas de ids, que solo crecen) y, si gxpaq devuelve −100: lo cuenta (mem_cortes),
     * lo traza (gxgl_vita_traza en la Vita, stderr en el PC), suelta la caché de DL de gxpaq (gxpaq_cache_vaciar: lo grueso del montón), vuelve al
     * estado del principio y REPITE el frame entero una vez. Si sale bien, mem_recuperados (devuelve 0: el frame va entero); si vuelve a dar −100,
     * mem_perdidos: el frame va CORTADO (los lotes hechos hasta ahí), el estado de GX queda en el del corte y devuelve −100 (el llamador lo ve; el frame
     * siguiente arranca con la caché vacía). gxgl_partido_forzar_mem = N > 0 (oráculo de B): el N-ésimo gxgl_frame_cpu desde que se pone hace como si
     * gxpaq hubiera dado −100 en el 1.er intento (sin quitar memoria: prueba la vuelta atrás y la repetición; luego vuelve a 0) */
    uint32_t mem_cortes, mem_recuperados, mem_perdidos;
} GxGlPartido;
extern uint32_t gxgl_partido_forzar_mem;
extern GxGlPartido gxgl_partido;
/* RKO (11/12/26 12:20) — T9.19 (A): EL AYUDANTE de gxgl_frame_cpu. Si lanzar y esperar no son NULL, gxgl_frame_cpu hace gxpaq_frame en sus tres trozos
 * (gxpaq.h): empezar; lanzar(fn, arg) (fn = el barrido de la validación de gxpaq, en el hilo del ayudante); la validación en lote de gxtex (Vita) en
 * este hilo; esperar() (vuelve cuando fn acabó, con la sincronización de memoria hecha); seguir. NULL (PC y por defecto) = gxpaq_frame de siempre.
 * Los pone el llamador (la app de la Vita) entre frames, nunca mientras corre gxgl_frame_cpu. Mismo resultado por construcción */
typedef struct {
    void (*lanzar)(void (*fn)(void*), void* arg);
    void (*esperar)(void);
} GxGlAyudante;
extern GxGlAyudante gxgl_ayudante;
#endif
/* los dibujos (n.º de gxdec del frame, en orden creciente; el puntero vive hasta gxgl_frame) que el SIGUIENTE gxgl_frame no pinta ni en color ni
 * en Z (el estado sí se aplica: como el NOP de dffview --quitar-dibujos); para excluir los que leen una copia del EFB a la vez en aurora */
void gxgl_quitar(GxGl* g, const uint32_t* dib, uint32_t n);
/* el EFB desde 0,0: rgba (w·h·4, filas en el orden del EFB). (La Z no: GLES2 no lee la Z de un FBO.) */
int gxgl_leer(GxGl* g, uint32_t w, uint32_t h, uint8_t* rgba);

/* por dibujo del último frame (para --estado, --dibujos e --ids): recorre los lotes */
typedef struct GxGlDibInfo {
    uint32_t dibujo, lote, vtx, prim;
    uint64_t clave;
    uint8_t pal_peq, clase;
    uint32_t marcas;
    uint8_t mapas;
    uint32_t tex_fis[8], tex_fmt[8], tex_w[8], tex_h[8], tex_mode0[8], tex_niv[8];
    const GxGlEstado* est;
} GxGlDibInfo;
typedef void (*GxGlDibCb)(void* ud, const GxGlDibInfo* d);
void gxgl_dibujos(const GxGl* g, GxGlDibCb cb, void* ud);
/* las claves (gxtev_clave + paleta + salida) usadas en el último frame, para la lista de precalentado */
typedef void (*GxGlClaveCb)(void* ud, uint64_t clave, unsigned pal, unsigned salida, unsigned lotes);
void gxgl_claves(const GxGl* g, GxGlClaveCb cb, void* ud);

/* RKO (11/12/26 12:35) — T9.19 (B2): LAS PASADAS APARTE (la GPU de la Vita: cada vez que el EFB deja de ser el destino —una copia a textura— GXM cierra
 * su escena y la vuelve a abrir: guarda y carga el EFB entero, ≈ 7 ms por copia a 960×544 en la PSTV; app_gpu_sin_copias −22 ms con 3). Las copias del
 * PRINCIPIO del frame que borran (las sombras proyectadas de SCON4: 2 por frame, rect de 256×256 de GX arriba a la izquierda) se pintan en un FBO PROPIO
 * (de x = 0 a la derecha del rect y de su fila de arriba al fondo: el viewport del EFB tal cual, los mismos píxeles; 13:00) en vez de en el EFB; el EFB empieza su escena después (borrado del frame + el borrado
 * del rect de la última copia). Solo si es EXACTO: cada lote de ese tramo con su tijera dentro del rect, las copias 1:1 sin filtro ni Z, el mismo rect,
 * y lo que la última copia no borra (color / alfa / Z) no lo escribe nadie del tramo ni lo borra otra copia. Si algo no cuadra, el frame va como siempre.
 * 0 = apagado (el PC de siempre: ni una llamada de GL distinta); 1 = encendido. La app de la Vita lo enciende; gxgl_render con GXGL_APARTE=1.
 * Cuentas (acumuladas): frames con pasadas aparte y copias hechas así */
extern int gxgl_aparte;
extern uint32_t gxgl_aparte_frames, gxgl_aparte_copias;
/* RKO (11/12/26 12:46) — T9.19 (B2): LAS FASES DE LA CPU DEL RENDER (diagnóstico de la Vita; en el PC no mide nada): con gxgl_vita_fases = 1, gxgl_frame_gl
 * acumula los µs de su bucle por fase: 0 lo demás (bucle, estadísticas, el final), 1 las copias (hacer_copia), 2 programa + glUseProgram, 3 el estado
 * (aplicar_estado), 4 las texturas, 5 los uniformes (u_f, u_v, proy, zr, lod), 6 la paleta (gxsomb_paleta + glUniform) y el IBO, 7 los atributos
 * (VBO), 8 la llamada de dibujo. gxgl_fases_leer copia los µs, los pone a 0 y devuelve los frames contados (el mismo hilo que el render) */
#define GXGL_FASES 9
extern int gxgl_vita_fases;
/* RKO (11/12/26 13:32) — T9.19 (B2): UN VBO Y UN IBO POR FRAME. Con gxgl_vbo_frame = 1, gxgl_frame_gl junta antes del bucle los vértices, las matrices y
 * los índices de todos los lotes y los sube con DOS glBufferData (en la Vita, en vez de dos o tres por lote: ≈ 570 reservas de vitaGL por frame a 960);
 * cada lote dibuja con sus desplazamientos. Mismos bytes y mismos dibujos (en el PC: GXGL_VBO_FRAME=1 en gxgl_render, que lo compara). 0 = lo de siempre.
 * gxgl_vbo_frame_frames: frames hechos así; gxgl_vbo_frame_kib: lo que subió el último.
 * RKO (11/12/26 14:04) — T9.19 (B2): NO USAR EN LA VITA. En la vuelta 7 (480) la imagen se rompió entera (triángulos estirados), la GPU subió de 30 a
 * 62 ms y la CPU NO bajó: los ≈ 11 ms solo se movieron a la copia del frame. Lo caro es copiar ≈ 1,3 MiB a la memoria de vitaGL, no el n.º de llamadas.
 * Se queda de diagnóstico en el PC (0 distintas en las 55 escenas) */
extern int gxgl_vbo_frame;
extern uint32_t gxgl_vbo_frame_frames, gxgl_vbo_frame_kib;
uint32_t gxgl_fases_leer(uint32_t us[GXGL_FASES]);

#ifdef __cplusplus
}
#endif
#endif
