/* RKO (28/11/26 02:06) — T9.9b (B): gxtex_ref, la REFERENCIA INDEPENDIENTE de las texturas (build/t99b/REGLAS.md, «El contrato entre A y B»),
 * escrita y probada ANTES de abrir port/src/gfx/gxtex.c. Dos mitades que no se tocan:
 *
 *  (a) GX → RGBA8, texel a texel, de cada formato y nivel, desde la semántica citada: YAGCD §17 («Texture formats»: teselas de 32 bytes,
 *      8×8 para 4 bits, 8×4 para 8 bits, 4×4 para 16 bits, RGBA8 en dos medias teselas AR y GB, CMPR en macroteselas de 8×8 con cuatro
 *      bloques S3TC de 4×4 en orden Z), el SDK (libs/dolphin/include/dolphin/gx/GXEnum.h: los GXTexFmt / GXCITexFmt / GXTlutFmt;
 *      libs/dolphin/src/gx/GXTexture.c: image0 = ancho-1 | alto-1 << 10 | fmt << 20, máx. 1024) y docs/f7/imagen.md §1.4. Contrastado (no
 *      copiado) con aurora 8e356df (MIT), lib/gfx/texture_convert.cpp: ExpandTo8, S3TCBlend (3/8 + 5/8: el redondeo de GX en CMPR),
 *      HalfBlend y «GX fills with an alpha 0 midway point» (el color 3 de CMPR en modo de 3 colores). El direccionamiento aquí es POR TEXEL
 *      (de (x, y) a byte), no por recorrido de teselas: otra forma de escribir lo mismo que el decodificador de A.
 *  (b) un MODELO DEL MUESTREO DE LA VITA: de una textura de GXM (formato SCE_GXM_TEXTURE_FORMAT_* = formato base | swizzle, con los valores
 *      de ~/vitasdk/arm-vita-eabi/include/psp2/gxm.h, copiados aquí como constantes propias) a RGBA8. Convención de gxm.h (la de sus alias
 *      L8 = U8_1RRR, A8 = U8_R000, A8L8 = U8U8_GRRR, R5G6B5 = U5U6U5_RGB, A1R5G5B5 = U1U5U5U5_ARGB, A8B8G8R8 = U8U8U8U8_ABGR): el nombre
 *      del formato da los componentes del bit más alto al más bajo de la palabra (little-endian) y el swizzle de 4 letras da la salida en
 *      el orden A, B, G, R. UNORM DE n BITS: el muestreo de GL ES/GXM da v/(2^n − 1) (OpenGL ES 2.0 §2.1.2, ecuación 2.1) y GX da la
 *      replicación de bits sobre 8 bits; son lo mismo para 4 bits (v·17) pero NO para 5 y 6: 4 códigos de 5 bits (3, 7, 24, 28) y 10 de
 *      6 bits (11-15, 48-52) redondean a otro entero, y la diferencia real es < 0,72/255 en todos (test_gxtex_ref imprime la tabla). Es
 *      una propiedad del FORMATO, la misma con cualquier transcodificación; por eso el modelo tiene dos conversiones: REPLICA (por
 *      defecto: la del transporte, con la que se pide la igualdad estricta, que ve cualquier bit mal puesto) y EXACTA (round(255·v/M),
 *      para MEDIR en la red cuántos texeles caen en esos 14 códigos; vref_conv_exacta = 1). UBC1 según la
 *      Khronos Data Format Specification 1.3, §20.1 «BC1»: c0 y c1 en RGB565 little-endian, índices de 2 bits del texel (x, y) en los bits
 *      2·(4y + x) de la palabra de 32 bits LE; c0 > c1 (sin signo): c2 = (2·c0 + c1)/3, c3 = (c0 + 2·c1)/3; si no, c2 = (c0 + c1)/2 y c3 =
 *      negro TRANSPARENTE (0, 0, 0, 0); la aritmética de la especificación es real sobre los valores normalizados (v/31, v/63), así que
 *      el modelo la hace exacta en enteros y redondea al más cercano (empates, que solo salen en (c0 + c1)/2 con suma 31 o 63, hacia arriba:
 *      ELECCIÓN del modelo, la especificación no la fija; el muestreo real de la SGX543 se mide en la Vita, no aquí).
 *
 * LA COMPARACIÓN (REGLAS): para cada textura y nivel, gxref_nivel (desde GX) = vref_nivel (sobre la salida de A), texel a texel. CMPR es la
 * excepción documentada: GX interpola con 3/8-5/8 (c0 > c1) y deja en el color 3 del modo de 3 colores el MEDIO con alfa 0, y BC1 interpola
 * con 1/3-2/3 y deja negro transparente; por eso hay dos modos de la mitad (a) para CMPR: GXREF_CMPR_GX (lo que muestrea la GameCube) y
 * GXREF_CMPR_BC1 (los mismos extremos e índices leídos de la memoria de GX, con la fórmula BC1 de arriba). La igualdad estricta se pide
 * con GXREF_CMPR_BC1 (comprueba la transcodificación: orden de bloques, bytes, índices) y la diferencia con GXREF_CMPR_GX se MIDE por
 * clase de texel (gxref_cmpr_clase) con su cota exacta.
 *
 * C99 puro, solo libc (stdint/stddef/string). No escribe en la entrada. */
#ifndef SCON4_TESTS_GXTEX_REF_H
#define SCON4_TESTS_GXTEX_REF_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- (a) GX ---- */
/* GXTexFmt / GXCITexFmt del SDK (GXEnum.h) y GXTlutFmt (GX_TL_IA8 = 0, GX_TL_RGB565 = 1, GX_TL_RGB5A3 = 2) */
enum {
    GXREF_I4 = 0x0, GXREF_I8 = 0x1, GXREF_IA4 = 0x2, GXREF_IA8 = 0x3, GXREF_RGB565 = 0x4, GXREF_RGB5A3 = 0x5, GXREF_RGBA8 = 0x6,
    GXREF_C4 = 0x8, GXREF_C8 = 0x9, GXREF_C14X2 = 0xA, GXREF_CMPR = 0xE
};
enum { GXREF_TL_IA8 = 0, GXREF_TL_RGB565 = 1, GXREF_TL_RGB5A3 = 2 };
enum { GXREF_CMPR_GX = 0, GXREF_CMPR_BC1 = 1 };

/* tesela del formato: ancho y alto en texeles y bytes (32; 64 para RGBA8); 0 si fmt no es de textura */
uint32_t gxref_tesela(uint32_t fmt, uint32_t* tw, uint32_t* th);
/* dimensión del nivel: max(d >> nivel, 1) */
uint32_t gxref_dim(uint32_t d, unsigned nivel);
/* bytes del nivel en la RAM (teselas enteras) y desplazamiento del nivel desde el nivel 0 (suma de los anteriores); 0 si fmt no vale */
uint64_t gxref_tam_nivel(uint32_t fmt, uint32_t w, uint32_t h, unsigned nivel);
uint64_t gxref_desp_nivel(uint32_t fmt, uint32_t w, uint32_t h, unsigned nivel);
int gxref_es_ci(uint32_t fmt); /* C4, C8, C14X2 */

/* una TLUT tal como está en la RAM: n entradas u16 big-endian desde p (la carga de BP 0x64/0x65) y su formato (BP 0x98.. bits 10-11) */
typedef struct GxRefTlut {
    uint32_t fmt;
    uint32_t n;
    const uint8_t* p;
} GxRefTlut;
/* una entrada de TLUT (u16 ya leído) → RGBA8 */
void gxref_tlut_rgba(uint32_t tlut_fmt, uint32_t e, uint8_t out[4]);

/* índice del texel (x, y) de un nivel C4/C8/C14X2 (datos = inicio del nivel); C14X2: los 14 bits bajos */
uint32_t gxref_indice(uint32_t fmt, uint32_t w, const uint8_t* datos, uint32_t x, uint32_t y);
/* RGBA8 del texel (x, y) de un nivel de w × h (datos = inicio del nivel). Con C4/C8/C14X2, un índice ≥ tlut->n no está definido en el
 * hardware (lee TMEM sin cargar): por CONVENIO con A (AVISOS 28/11/26 02:09-02:11) sale la entrada 0x0000 en el formato de la TLUT (IA8 y
 * RGB5A3 → (0, 0, 0, 0), RGB565 → (0, 0, 0, 255); sin TLUT, la de IA8) y devuelve 1; si no, 0 */
int gxref_texel(uint32_t fmt, uint32_t w, const uint8_t* datos, uint32_t x, uint32_t y, const GxRefTlut* tlut, int modo_cmpr,
                uint8_t out[4]);
/* el nivel entero: out = w_n · h_n · 4 bytes (filas de arriba abajo). datos = inicio del NIVEL 0 y tam = bytes legibles desde ahí (se
 * comprueba que el nivel cabe). fuera (puede ser NULL): w_n · h_n bytes, 1 = índice fuera de la TLUT. Devuelve los texeles fuera, o
 * −1 si el formato no vale, el nivel no cabe en tam o falta la TLUT */
long gxref_nivel(uint32_t fmt, uint32_t w, uint32_t h, unsigned nivel, const uint8_t* datos, uint64_t tam, const GxRefTlut* tlut,
                 int modo_cmpr, uint8_t* out, uint8_t* fuera);

/* clase del texel (x, y) de un nivel CMPR (para medir GX frente a BC1): 0 = índice 0 o 1 (extremo: debe ser igual), 1 = interpolado de
 * 4 colores (índice 2 o 3 con c0 > c1), 2 = medio del modo de 3 colores (índice 2 con c0 ≤ c1), 3 = transparente del modo de 3 colores
 * (índice 3 con c0 ≤ c1) */
unsigned gxref_cmpr_clase(uint32_t w, const uint8_t* datos, uint32_t x, uint32_t y);

/* los símbolos del texel (x, y) de un nivel CMPR: extremos c0, c1 (RGB565 tal como están) y su índice de 2 bits (igualdad simbólica con UBC1) */
void gxref_cmpr_simbolo(uint32_t w, const uint8_t* datos, uint32_t x, uint32_t y, uint32_t* c0, uint32_t* c1, uint32_t* idx);

/* ---- (b) el modelo de la Vita ---- */
/* formatos base y swizzles de gxm.h (valores copiados; los nombres, los de allí con VREF_ delante) */
#define VREF_BASE_U8 0x00000000u
#define VREF_BASE_U4U4U4U4 0x02000000u
#define VREF_BASE_U1U5U5U5 0x04000000u
#define VREF_BASE_U5U6U5 0x05000000u
#define VREF_BASE_U8U8 0x07000000u
#define VREF_BASE_U8U8U8U8 0x0C000000u
#define VREF_BASE_UBC1 0x85000000u
#define VREF_BASE_P4 0x94000000u
#define VREF_BASE_P8 0x95000000u
#define VREF_BASE_MASCARA 0x9F000000u /* SCE_GXM_TEXTURE_BASE_FORMAT_MASK */
#define VREF_SWIZZLE_MASCARA 0x0000F000u /* SCE_GXM_TEXTURE_SWIZZLE_MASK */
/* swizzles de 4 componentes (también UBC1 y las paletas de P4/P8) */
#define VREF_SW4_ABGR 0x0000u
#define VREF_SW4_ARGB 0x1000u
#define VREF_SW4_RGBA 0x2000u
#define VREF_SW4_BGRA 0x3000u
#define VREF_SW4_1BGR 0x4000u
#define VREF_SW4_1RGB 0x5000u
#define VREF_SW4_RGB1 0x6000u
#define VREF_SW4_BGR1 0x7000u
/* de 3 (U5U6U5) */
#define VREF_SW3_BGR 0x0000u
#define VREF_SW3_RGB 0x1000u
/* de 2 (U8U8): GR no está (no fija B ni A) */
#define VREF_SW2_00GR 0x1000u
#define VREF_SW2_GRRR 0x2000u
#define VREF_SW2_RGGG 0x3000u
#define VREF_SW2_GRGR 0x4000u
#define VREF_SW2_00RG 0x5000u
/* de 1 (U8): R no está (no fija G, B ni A) */
#define VREF_SW1_000R 0x1000u
#define VREF_SW1_111R 0x2000u
#define VREF_SW1_RRRR 0x3000u
#define VREF_SW1_0RRR 0x4000u
#define VREF_SW1_1RRR 0x5000u
#define VREF_SW1_R000 0x6000u
#define VREF_SW1_R111 0x7000u
/* los que salen en la ADR (alias de gxm.h) */
#define VREF_FMT_L8 (VREF_BASE_U8 | VREF_SW1_1RRR)
#define VREF_FMT_U8_RRRR (VREF_BASE_U8 | VREF_SW1_RRRR)
#define VREF_FMT_A8L8 (VREF_BASE_U8U8 | VREF_SW2_GRRR)
#define VREF_FMT_L8A8 (VREF_BASE_U8U8 | VREF_SW2_RGGG)
#define VREF_FMT_U5U6U5_RGB (VREF_BASE_U5U6U5 | VREF_SW3_RGB)
#define VREF_FMT_U5U6U5_BGR (VREF_BASE_U5U6U5 | VREF_SW3_BGR)
#define VREF_FMT_U1U5U5U5_ARGB (VREF_BASE_U1U5U5U5 | VREF_SW4_ARGB)
#define VREF_FMT_U1U5U5U5_ABGR (VREF_BASE_U1U5U5U5 | VREF_SW4_ABGR)
#define VREF_FMT_U4U4U4U4_ARGB (VREF_BASE_U4U4U4U4 | VREF_SW4_ARGB)
#define VREF_FMT_U8U8U8U8_ABGR (VREF_BASE_U8U8U8U8 | VREF_SW4_ABGR)
#define VREF_FMT_UBC1_ABGR (VREF_BASE_UBC1 | VREF_SW4_ABGR)
#define VREF_FMT_P4_ABGR (VREF_BASE_P4 | VREF_SW4_ABGR)
#define VREF_FMT_P8_ABGR (VREF_BASE_P8 | VREF_SW4_ABGR)

/* disposición en memoria (SceGxmTextureType): solo LINEAL por ahora (lineal y lineal con paso: filas de texeles, o de bloques de 4 filas
 * en UBC1, a `paso` bytes una de otra); el resto (swizzled, tiled) se añade si A lo elige */
enum { VREF_LINEAL = 0 };
/* orden de los dos texeles de un byte en P4: 0 = el texel par en el nibble BAJO, 1 = en el ALTO (pendiente de fijar con su fuente: AVISOS) */
typedef struct VRefTex {
    uint32_t fmt;          /* SCE_GXM_TEXTURE_FORMAT_* */
    uint32_t ancho, alto;  /* del nivel */
    uint32_t paso;         /* bytes de una fila (UBC1: de una fila de bloques) */
    uint32_t disposicion;  /* VREF_LINEAL */
    const uint8_t* datos;  /* el nivel */
    uint64_t tam;          /* bytes legibles desde datos */
    const uint8_t* paleta; /* P4: 16 entradas, P8: 256; u32 little-endian con el swizzle de fmt (U8U8U8U8) */
    uint8_t p4_alto_primero;
} VRefTex;
/* unorm de n bits (1-8) → 8 bits: replicación de bits (REPLICA, por defecto) o round(v·255/(2^n − 1)) (EXACTA, con vref_conv_exacta ≠ 0) */
extern int vref_conv_exacta;
uint8_t vref_unorm8(uint32_t v, unsigned n);
uint8_t vref_unorm8_exacta(uint32_t v, unsigned n);
uint8_t vref_unorm8_replica(uint32_t v, unsigned n);
/* el texel (x, y) → RGBA8; 0 bien, −1 formato/disposición que el modelo no tiene o fuera de tam */
int vref_texel(const VRefTex* t, uint32_t x, uint32_t y, uint8_t out[4]);
/* el nivel entero (out = ancho · alto · 4); 0 bien, −1 como vref_texel (err, si no es NULL, dice por qué) */
int vref_nivel(const VRefTex* t, uint8_t* out, char* err, size_t nerr);
/* la fórmula BC1 del modelo (también la usa gxref con GXREF_CMPR_BC1): los cuatro colores RGBA8 del bloque con extremos c0, c1 (RGB565) */
void vref_bc1_paleta(uint32_t c0, uint32_t c1, uint8_t pal[4][4]);

#ifdef __cplusplus
}
#endif
#endif
