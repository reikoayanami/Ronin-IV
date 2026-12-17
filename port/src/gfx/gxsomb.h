/* RKO (02/12/26 19:03) — T9.10b (A): gxsomb, los GENERADORES DE SOMBREADORES del backend de la Vita (ADR 008, «Imagen: backend propio sobre vitaGL», punto
 * «Sombreadores»: un IR del TEV que genera CG para la Vita y GLSL ES para el PC). Desde la FORMA de un GxTevDesc (gxtev.h: la clave de la caché)
 * genera el TEXTO de cuatro sombreadores: vértice y fragmento en GLSL ES 1.00 (#version 100, lo que acepta GLES2; sin extensiones) y en el CG de
 * vitaGL (el dialecto de T9.2: port/src/vita/gl/glbanco.c, VS_CG/fs_cg). Los VALORES (GxTevValores) van como uniformes con la disposición fija
 * de abajo. C99 puro, solo libc (stdio/string: genera texto; ni GL ni aurora); compila con VitaSDK (-std=c99 -pedantic -Wall -Wextra) sin avisos;
 * nada de %zu.
 *
 * EL CONTRATO es gxtev.h: el fragmento hace §P y el vértice §V; gxtev_pixel y gxtev_vertice son la referencia (el banco GLES2 de B,
 * port/tests/gxsomb_banco.c, compara bit a bit en el píxel y en ULP en el vértice).
 *
 * MISMA FORMA ⇒ MISMO TEXTO: gxsomb_texto solo lee la forma y las opciones (nada de valores, nada de punteros). Formas distintas pueden dar el
 * mismo texto (p. ej. dos que solo difieren en algo que el sombreador no mira); se cuentan en gxsomb_medir.
 *
 * ============================================================ EL FRAGMENTO (§P) ============================================================
 * Aritmética ENTERA emulada con floats de 32 bits que solo llevan enteros pequeños (|v| < 2^24): suma, resta, producto (los productos del TEV
 * no pasan de 255·256·4 + 1024·4), floor y el producto por potencias de dos (2^-8, 2^-7, 2^-1) son EXACTOS en f32 sea cual sea el redondeo
 * de la GPU y aunque fusione a·b + c en fma (un resultado exacto es exacto en cualquier redondeo). Nada de mix/clamp en [0,1]: el «& 255» es
 * x − 256·floor(x·2^-8), el «>> 8» floor(x·2^-8) (hacia −∞, como el desplazamiento aritmético), el clamp min/max sobre enteros. Las
 * comparaciones son entre enteros exactos. La única coma flotante de verdad es la niebla (§P9): ze = (a·2^24)/den lleva una división y el fz,
 * exp2: la GPU puede dar ±1 en q (la excepción admitida en build/t910b/REGLAS.md, «Criterio»).
 * Precisión: «precision highp float;» en GLSL (GLES2: highp en el fragmento es opcional, GL_FRAGMENT_PRECISION_HIGH; Mesa la da en f32, lo midió
 * B el 02/12/26). En la Vita el CG «float» es f32 también en el fragmento salvo que se compile con useFastprecision (psp2/shacccg.h,
 * SceShaccCgCompileOptions; vitashark.h shark_compile_shader_extended y vitaGL.h vglSetupRuntimeShaderCompiler(…, use_fastprecision, …)) o
 * con vglUseLowPrecision (vitaGL.h: «float -> half»): T9.13 tiene que compilar con fastmath, fastprecision y fastint APAGADOS.
 *
 * La estructura del texto (los dos lenguajes):
 *   cabecera (GLSL: #version 100 y precision) · uniformes u_f · PRÓLOGO (las funciones de entrada) · CUERPO (gx_tev) · main
 *   El CUERPO es el mismo texto con banco = 0 y banco = 1 (gxsomb_cuerpo lo localiza): lo que prueba el banco es lo que va a la Vita.
 * Funciones de entrada (las llama el cuerpo; devuelven enteros como float; solo se emiten las que la forma lee):
 *   vec4 gx_tex<s>()  texel de la etapa s (0-255 por componente, ANTES del swap: el swap lo hace el cuerpo)
 *   vec4 gx_ras0(), gx_ras1()  COLOR0A0 y COLOR1A1 (0-255)
 *   float gx_z()  z de 24 bits;  float gx_x()  columna del EFB (con signo)
 * El cuerpo: void gx_tev(out vec4 rgba, out float descartado, out float alfa_efb) — rgba 0-255 (con la niebla), descartado 0/1, alfa_efb 0-255.
 * PRÓLOGO DE PRODUCCIÓN: gx_tex<s> = floor(texture2D(u_mapa<m>, tc.xy / tc.z)·255 + 0.5) con tc el (s, t, q) del texgen de la etapa
 *   (varyings v_t*), gx_ras<c> = floor(clamp(v_c<c>, 0, 1)·255 + 0.5), gx_z = floor(u_zr.x·(v_zw.x / v_zw.y) + u_zr.y + 0.5), gx_x =
 *   floor(gl_FragCoord.x·u_f[13].z + u_f[13].w). (Cómo cuadran z, x, el muestreo y la interpolación con GX es de T9.10c; aquí solo se fija el
 *   nombre y que el cuerpo no cambia.) main: si descartado, discard; gl_FragColor = rgba/255. (El alfa de destino y la mezcla son del PE: 10c.)
 *   RKO (02/12/26 22:15) — T9.10c (A): la z ya NO sale de gl_FragCoord.z (en GLSL ES 1.00 gl_FragCoord es mediump, §7.2, y Mesa lo baja a 16
 *   bits: daba 0): con niebla, el vértice de producción saca «varying vec2 v_zw» = (gl_Position.z, gl_Position.w) (CG: TEXCOORD8) y el
 *   fragmento «uniform vec4 u_zr» = (sz/2, oz − sz/2) del viewport de GX (la pone gxgl.c): v_zw.x/v_zw.y es la z de NDC, lineal en pantalla.
 * PRÓLOGO DE BANCO (banco = 1, acordado con B en build/t910b/AVISOS.md 18:59-19:00): uniform sampler2D u_banco_dat (RGBA8, NEAREST, sin mips) y
 *   uniform vec4 u_banco = (W, H, modo, 0). Caso i = floor(gl_FragCoord.y)·W + floor(gl_FragCoord.x); su FILA i de u_banco_dat tiene
 *   GXSOMB_BANCO_TEXELS = 20 texeles, cada uno leído en ((k + 0.5)/20, (i + 0.5)/H) como floor(t·255 + 0.5): 0-15 tex[s] RGBA, 16 ras[0], 17
 *   ras[1], 18 z (r bits 0-7, g 8-15, b 16-23), 19 x + 32768 en u16 (r byte bajo, g alto). main según modo: 0 gl_FragColor = rgba/255 (sin
 *   discard); 1 (descartado, alfa_efb/255, 0, 0); 2 como producción (discard real + rgba/255).
 *
 * UNIFORMES DEL FRAGMENTO: uniform vec4 u_f[GXSOMB_NF] (gxsomb_unif_frag; los mismos en los dos lenguajes y en los dos prólogos):
 *   0-3  registros PREV, C0, C1, C2 (r, g, b, a: s11 como float)      4-7  K0-K3 (r, g, b, a: 0-255)
 *   8    (ac_ref0, ac_ref1, dst_alfa, 0)                              9    (niebla_a, niebla_c, (float)niebla_bm, 2^-niebla_bs)
 *   10   (color de la niebla r, g, b, (float)centro)                 11   (k0, k1, k2, k3)   12 (k4, k5, k6, k7)
 *   13   (k8, k9, esc_x, desp_x)  [esc_x = 1, desp_x = 0 los pone gxsomb_unif_frag; los cambia el backend: solo producción]
 *   Producción: un sampler2D u_mapa<m> por cada mapa m que lea una etapa (GxSombDisp.mapas).
 *
 * ============================================================ EL VÉRTICE (§V) ============================================================
 * Atributos (nombres fijos; solo los que la forma usa: GxSombDisp.atrib; los ausentes en el VCD dan el valor por defecto de GL (0, 0, 0, 1)):
 *   a_pos vec3 · a_nrm vec3 (siempre declarado: la normal de §V1 sale siempre) · a_bin, a_tan vec3 · a_clr0, a_clr1 vec4 NORMALIZADOS (u8
 *   con normalized = GL_TRUE: el b/255 de §V lo hace el hardware; medido por B) · a_tex0..7 vec2 · a_mpn vec2 (ranura de la paleta de la
 *   posición y de la normal) · a_mtg0 vec4 (ranuras de los texgens 0-3), a_mtg1 vec4 (4-7). Las ranuras como float (u8 sin normalizar). Con
 *   gxpaq: el flujo mtx (fmt.nmtx bytes por vértice) se enlaza con su paso: a_mpn en el byte 0 (tamaño 1 + (nnrm ? 1 : 0)), a_mtg0 en
 *   fmt.m_tex (tamaño min(ntexgen, 4)), a_mtg1 en fmt.m_tex + 4.
 * Uniformes: uniform vec4 u_v[NV] (gxsomb_unif_vert; NV = GxSombDisp.nv):
 *   0-1 material de COLOR0A0/COLOR1A1 (r, g, b, a) y 2-3 ambiente, cada uno (float)b/255.0f HECHO EN LA CPU (igual que b2f de gxtev.c);
 *   desde GxSombDisp.v_luz, 4 por cada luz usada (GxSombDisp.luz[], en orden de índice): (pos.xyz, a0), (dir.xyz, a1), (k0, k1, k2, a2),
 *   color/255 (CPU);  desde GxSombDisp.v_post, 3 filas por cada texgen con post-matriz (GxSombDisp.post[]).
 *   uniform vec4 u_pal[3·max_paleta]: la paleta del lote, cada matriz sus 12 palabras de GxPaqMatriz como floats en 3 vec4 (posición y
 *   textura: 3×4 por filas; la normal 3×3 en w[0..8]: filas (w0 w1 w2), (w3 w4 w5), (w6 w7 w8)). gxsomb_paleta las copia.
 *   Producción: uniform vec4 u_proy[4] (las filas de la proyección: gl_Position = (u_proy[i]·(P, 1)); la rellena el backend en 10c).
 * El CUERPO: void gx_vtx(<atributos usados>, out vec3 P, out vec3 N, out vec4 c0, out vec4 c1, out vec3 t0, …, out vec3 t7) con el orden de
 * operaciones de §V escrito a mano (((m0·x + m1·y) + m2·z) + m3·w; dot = (u0·v0 + u1·v1) + u2·v2; norm(v) = v / sqrt(dot(v, v)) si dot > 0;
 * sat; las luces en orden de índice). La GPU puede fusionar fma y aproximar división y raíz (B lo midió en radeonsi): el criterio del vértice
 * es en ULP y en su efecto (REGLAS.md, punto 2).
 * main de PRODUCCIÓN: varyings v_c0, v_c1 (los canales que lee el fragmento) y los (s, t, q) de los texgens que lee el fragmento
 * empaquetados de 3 en 3 floats en v_t0..v_t5 (vec4; el texgen j-ésimo de GxSombDisp.ftg[] en los floats 3j..3j+2); en CG, TEXCOORD0-5 para
 * v_t* y TEXCOORD6-7 para v_c0/v_c1 (float4 de 32 bits; nada de la semántica COLOR, cuya precisión en GXM no está escrita).
 * main de BANCO (solo GLSL; para transform feedback, acordado con B): varying vec4 v_b_pos (P, 0), v_b_nrm (N, 0), v_b_clr0, v_b_clr1 (los
 * clr de gxtev_vertice), v_b_tg0..v_b_tg7 (s, t, q, 0): todos, siempre (lo no usado a 0, como el contrato); gl_Position = vec4(0).
 *
 * PRESUPUESTO (GxSombDisp; cifras del corpus en build/t910b/orq/informe_a.md): GLES2 garantiza 128 vec4 de uniformes en el vértice, 16 en el
 * fragmento, 8 varyings y 8 atributos (OpenGL ES 2.0, tabla 6.18; GLSL ES 1.00 §7.4: gl_MaxVertexUniformVectors 128, gl_MaxFragmentUniformVectors
 * 16, gl_MaxVaryingVectors 8, gl_MaxVertexAttribs 8). La Vita: 16 atributos (psp2/gxm.h SCE_GXM_MAX_VERTEX_ATTRIBUTES), 16 unidades de textura,
 * 14 búferes de uniformes + el de por defecto (SCE_GXM_MAX_UNIFORM_BUFFERS); el tope del de por defecto no está en las cabeceras (medir en T9.13).
 * Vértice: unif_vert = nv + 3·max_paleta (+ 4 de u_proy en producción) → caben (128 − 4 − nv)/3 matrices. Fragmento: 14. Varyings: ceil(3·n/4)
 * + canales ≤ 8 con 8 texgens y 2 colores. RKO (02/12/26 22:20) — T9.10c (A): + 1 (v_zw) con niebla: 9 en el peor caso (8 texgens leídos, 2 colores y
 * niebla), uno más que los 8 que garantiza GLES2 (Mesa da 32; la Vita, TEXCOORD0-9); en el corpus, 6 como mucho. Fragmento con niebla: 14 + u_zr.
 *
 * LO QUE NO SE DIBUJA (marcas de gxtev, decisión del usuario): TEV indirecto, textura Z y alfa de bump: el texto se genera sin ellos (la forma no
 * los lleva).
 */
#ifndef SCON4_GFX_GXSOMB_H
#define SCON4_GFX_GXSOMB_H

#include <stddef.h>
#include <stdint.h>

#include "gxtev.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { GXSOMB_GLSL = 0, GXSOMB_CG = 1 }; /* lenguaje */
enum { GXSOMB_VERT = 0, GXSOMB_FRAG = 1 }; /* qué sombreador */
#define GXSOMB_NF 14u                     /* vec4 de u_f */
#define GXSOMB_BANCO_TEXELS 20u           /* texeles por caso en u_banco_dat */
#define GXSOMB_PALETA_DEF 64u             /* max_paleta por defecto = GXPAQ_PALETA_DEF (gxpaq.h): lo que piden los lotes del corpus; NO cabe en
                                           * los 128 vec4 mínimos de GLES2 (PRESUPUESTO, arriba); sí en Mesa */
#define GXSOMB_ERR_OPC (-1)               /* gxsomb_texto: combinación no soportada (CG + banco en el vértice; max_paleta 0) */

typedef struct GxSombOpc {
    uint8_t lenguaje;    /* GXSOMB_GLSL / GXSOMB_CG */
    uint8_t banco;       /* 1: prólogo de banco (fragmento) / main de banco (vértice; solo GLSL) */
    uint16_t max_paleta; /* matrices de u_pal (≥ 1) */
    /* RKO (02/12/26 21:58) — T9.10c (A): lo que escribe el main del fragmento de PRODUCCIÓN (con banco = 1 no cuenta; gxgl.h GXGL_SAL_*): bits 0-3
     * 0 rgba/255 (lo de siempre: con 0 el texto es el de antes, byte a byte), 1 (255 − rgba)/255, 2 cero, 3 uno (partes de la operación lógica),
     * 4 «uniform vec4 u_id» (el render de --ids), 5 la z de 24 bits en r, g, b (diagnóstico, solo GLSL); bit 4 (0x10): el alfa = alfa_efb/255 (el
     * alfa de destino de GX). El descarte, igual. */
    uint8_t salida;
} GxSombOpc;

/* atributos del vértice (GxSombDisp.atrib) */
enum {
    GXSOMB_A_POS = 1u << 0, GXSOMB_A_NRM = 1u << 1, GXSOMB_A_BIN = 1u << 2, GXSOMB_A_TAN = 1u << 3, GXSOMB_A_CLR0 = 1u << 4, GXSOMB_A_CLR1 = 1u << 5,
    GXSOMB_A_TEX0 = 1u << 6, /* … GXSOMB_A_TEX0 << k para a_texk, k = 0-7 */
    GXSOMB_A_MPN = 1u << 14, GXSOMB_A_MTG0 = 1u << 15, GXSOMB_A_MTG1 = 1u << 16
};

/* la disposición que se deriva de la forma (y de las opciones) */
typedef struct GxSombDisp {
    uint32_t atrib;      /* GXSOMB_A_* que el sombreador de vértices declara */
    uint8_t n_atrib;     /* cuántos (el GLES2 mínimo es 8; GXM 16) */
    uint8_t n_luces, luz[8];   /* luces usadas (índices 0-7, en orden) */
    uint8_t n_post, post[8];   /* texgens con post-matriz (en orden) */
    uint8_t n_ftg, ftg[8];     /* texgens que lee el fragmento, en el orden del empaquetado de v_t* */
    uint8_t ras;               /* bit c: el fragmento lee COLORcAc (varying v_c<c>) */
    uint8_t mapas;             /* bit m: el fragmento de producción muestrea u_mapa<m> */
    uint8_t lee_z, lee_x;      /* el fragmento llama a gx_z / gx_x */
    uint16_t nv;               /* vec4 de u_v */
    uint16_t v_luz, v_post;    /* primer vec4 de cada bloque en u_v */
    uint16_t unif_vert;        /* vec4 de uniformes del vértice: nv + 3·max_paleta + (producción ? 4 : 0) */
    uint16_t unif_frag;        /* vec4 de uniformes del fragmento (GXSOMB_NF) */
    uint8_t varyings;          /* vec4 de varyings de producción: ceil(3·n_ftg/4) + popcount(ras) */
    uint16_t paleta_gles2;     /* matrices que caben en 128 vec4 con este nv: (128 − 4 − nv)/3 */
} GxSombDisp;

void gxsomb_disposicion(const GxTevForma* f, const GxSombOpc* o, GxSombDisp* d);

/* el texto (que = GXSOMB_VERT / GXSOMB_FRAG) en out (con su «\0» si cabe); devuelve lo que escribiría sin el «\0» (como snprintf) o
 * GXSOMB_ERR_OPC. Determinista: solo depende de *f (normalizada: la forma de gxtev_describir) y de *o. */
int gxsomb_texto(const GxTevForma* f, const GxSombOpc* o, unsigned que, char* out, size_t n);
/* RKO (11/12/26 11:16) — T9.19 (B): 0 = sin el «if (d > 0.5) discard;» del fragmento de producción cuando la comparación de alfa de GX pasa SIEMPRE (comp0/comp1 «siempre» o
 * «nunca» y su operación da «pasa»; banco aparte: lo lleva siempre). La imagen es la misma; en la Vita, un discard en el sombreador quita la eliminación de
 * superficies ocultas de la GPU (si el compilador no lo pliega). 1 (por defecto) = el texto de siempre (y la caché GXP de siempre). Lo cambia solo la app
 * de la Vita (diagnóstico); con 0 el texto (y lo de «determinista») depende también de esto */
extern int gxsomb_descarte_trivial;
/* RKO (11/12/26 11:19) — T9.19 (B): 1 = sombreadores RÁPIDOS (APROXIMADOS) en el fragmento de producción (banco aparte: exacto siempre): sin los redondeos de 8 bits de GX
 * (floor de las texturas, del color rasterizado, de la interpolación y de la escala ½) ni el & 255 de los registros. Cambia la imagen en ±1-2 de 255 (más si
 * algún efecto cuenta con el desbordamiento de un registro sin sujetar). 0 (por defecto) = exacto. Diagnóstico de la Vita: ¿cuánto cuesta la exactitud? */
extern int gxsomb_rapido;
/* dónde está el CUERPO (gx_tev / gx_vtx con sus funciones auxiliares) dentro de un texto de gxsomb_texto: desplazamiento y largo (−1 si no
 * está): el banco comprueba que es el mismo con banco = 0 y = 1 */
int gxsomb_cuerpo(const char* texto, size_t* ini, size_t* len);
/* el fragmento trivial que enlaza con el vértice de banco (GLSL): gl_FragColor = vec4(0) */
int gxsomb_texto_banco_vtx_frag(char* out, size_t n);

/* los uniformes: u_f (GXSOMB_NF·4 floats) y u_v (devuelve NV; out con sitio para 4·NV floats: como mucho 4·(4 + 4·8 + 3·8) = 240) */
void gxsomb_unif_frag(const GxTevValores* v, float* out);
int gxsomb_unif_vert(const GxTevForma* f, const GxTevValores* v, float* out);
/* la paleta: n matrices de 12 palabras (bits de f32, como GxPaqMatriz.w) → 12·n floats (memcpy de los bits) */
void gxsomb_paleta(const uint32_t* w, unsigned n, float* out);

#ifdef __cplusplus
}
#endif
#endif
