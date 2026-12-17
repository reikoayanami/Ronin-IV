/* RKO (02/12/26 22:00) — T9.10c (A): gxgl, el render de un frame de GX sobre GLES2 (gxgl.h). Solo llamadas de GLES2 (y las que vitaGL.h declara, citadas):
 * en el PC con EGL sin superficie (port/tests/gxgl_render.c), en la Vita será la base del backend de T9.13. */
#include <math.h> /* RKO (03/12/26 01:34) — T9.11 (A): pow (gamma del XFB) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef __vita__
#include <vitaGL.h>
#include <psp2/kernel/processmgr.h> /* RKO (04/12/26 18:17) — T9.13b-2a (A): sceKernelGetProcessTimeWide (ahora_ns) */
/* RKO (04/12/26 18:17) — T9.13b-2a (A): EN LA VITA (vitaGL), lo que cambia frente al PC; el PC compila exactamente lo de antes (todo va bajo __vita__):
 *  - los sombreadores son el CG de gxsomb (GXSOMB_CG; GL_CG_VERTEX_SHADER_EXT / GL_CG_FRAGMENT_SHADER_EXT de vitaGL, compilados en la consola con
 *    libshacccg) en vez del GLSL ES 1.00; mismo cuerpo (gxsomb_cuerpo), mismos nombres de atributos y uniformes;
 *  - la CACHÉ GXP (gxgl_vita_gxp_dir; NULL = sin caché): cada programa enlazado se guarda con glGetProgramBinary (el formato de vitaGL: atributos y los
 *    dos GXP) en <dir>/<fnv64>.vglb junto con la CLAVE ENTERA (la versión de vitaGL y del compilador, los dos textos y la máscara de atributos), que se
 *    compara byte a byte al leer (nada de fiarse del nombre); si no cuadra, se compila y se reescribe;
 *  - un uniforme que el compilador de la consola quitó (glGetUniformLocation = −1) no se toca (vitaGL no promete ignorar −1);
 *  - gxtex en el modo de la Vita (GXTEX_VER_DEF = la suma en lote): gxtex_cache_validar al empezar cada gxgl_frame, con la RAM del frame ya puesta;
 *  - las cuentas de gxgl_vita (gxgl.h): µs de gxtex dentro de los ganchos y de compilar/enlazar/leer la caché dentro del bucle de GL. */
/* RKO (04/12/26 21:38) — T9.13b-2a (A): en vitaGL la posición de un uniforme es una DIRECCIÓN de memoria: por encima de 0x80000000 sale NEGATIVA como
 * GLint, y «>= 0» se saltaba u_pal, u_proy, u_v y los muestreadores (entrega 4: geometría explotada y sin texturas). Ausente = exactamente −1 (UOK) */
#define UOK(l) ((l) != -1)
#define glUniform4fv(l, n, v) do { if (UOK(l)) (glUniform4fv)((l), (n), (v)); } while (0)
#define glUniform4f(l, a, b, c, d) do { if (UOK(l)) (glUniform4f)((l), (a), (b), (c), (d)); } while (0)
#define glUniform2f(l, a, b) do { if (UOK(l)) (glUniform2f)((l), (a), (b)); } while (0)
#define glUniform1f(l, a) do { if (UOK(l)) (glUniform1f)((l), (a)); } while (0)
#define glUniform1i(l, a) do { if (UOK(l)) (glUniform1i)((l), (a)); } while (0)
#ifndef SCON4_VITAGL_MD5
#define SCON4_VITAGL_MD5 "?"
#endif
#else
#include <GLES2/gl2.h>
#define UOK(l) ((l) >= 0) /* RKO (04/12/26 21:38) — T9.13b-2a (A): en el PC, lo de siempre */
#define GXGL_IDX(PL, k) ((PL)->idx + (k)) /* RKO (04/12/26 22:06) — T9.13b-2a (A): en el PC, lo de siempre */
#include <GLES2/gl2ext.h>
#endif

#include "gxgl.h"
#if defined(__vita__) || defined(GXGL_VOLCADO)
#include <stdarg.h> /* RKO (04/12/26 21:43) — T9.13b-2a (A): el volcado */
#endif

#ifdef __vita__ /* RKO (04/12/26 18:17) — T9.13b-2a (A) */
GxGlVita gxgl_vita;
unsigned gxgl_vita_modo = 1u; /* RKO (04/12/26 22:06) — T9.13b-2a (A): gxgl.h (bit 1 VBO/IBO por lote, bit 2 uniformes de cada lote en su sitio) */
unsigned gxgl_vita_bc1 = 2u; /* RKO (05/12/26 09:37) — T9.13b-2a2 (A): gxgl.h (qué BC1 van como RGBA8); RKO (05/12/26 10:14): 2 por defecto (la BC1 32×32 de 6 niveles comprimida tira la app) */
int gxgl_vita_traza_tex;     /* RKO (05/12/26 09:37) — T9.13b-2a2 (A): gxgl.h (una línea de traza por textura subida) */
int gxgl_vita_shark[4] = {2, 0, 0, 0}; /* RKO (11/12/26 11:00) — T9.19 (B): gxgl.h (las opciones del compilador de vitaGL que entran en la clave de la caché GXP) */
int gxgl_vita_z16; /* RKO (11/12/26 11:37) — T9.19 (B): gxgl.h */
float gxgl_vita_lod_mas; /* RKO (11/12/26 13:08) — T9.19 (B2): gxgl.h (diagnóstico: λ de más en todos los mapas, sin ss) */
unsigned gxgl_vita_diag;      /* RKO (11/12/26 10:53) — T9.19 (B): gxgl.h (diagnósticos de la GPU por partes: tijera, sin lotes) */
/* RKO (06/12/26 10:46) — T9.13c (A): gxgl_vita_ss (2a2) ya no existe: es cfg.ss (gxgl.h, GXGL_SS) */
#define GXGL_IDX(PL, k) ((gxgl_vita_modo & 1u) ? (const void*)(uintptr_t)((uint32_t)(k) * 2u) : (const void*)((PL)->idx + (k)))
const char* gxgl_vita_gxp_dir;
void (*gxgl_vita_traza)(const char* txt);
/* RKO (04/12/26 18:39) — T9.13b-2a (A): la entrega 1 dio GL_INVALID_ENUM «en leer» (la lectura SÍ llegaba bien: el texel (0,0) rojo) y «en subir
 * textura». glPixelStorei: todas las filas de gxgl son RGBA8 (múltiplo de 4 bytes: la alineación 4 de serie da lo mismo que 1), así que en la Vita no se
 * llama; y cada glTexImage2D / glCompressedTexImage2D mira su error, lo cuenta (gxgl_vita.err_tex) y, por gxgl_vita_traza, dice cuál */
#define glPixelStorei(p, v) ((void)(p), (void)(v))
static void gxgl_vita_chk(const char* qu, GLint niv, GLenum fmt, GLsizei w, GLsizei h) {
    const GLenum e = glGetError();
    if (e != GL_NO_ERROR) {
        gxgl_vita.err_tex++;
        if (gxgl_vita_traza && gxgl_vita.err_tex <= 30u) {
            char b[160];
            snprintf(b, sizeof b, "gxgl: 0x%04X en %s nivel %d fmt 0x%04X %dx%d", (unsigned)e, qu, (int)niv, (unsigned)fmt, (int)w, (int)h);
            gxgl_vita_traza(b);
        }
    }
}
#define glTexImage2D(t, l, fi, w, h, b, f, ty, p)                                                                                                     \
    do {                                                                                                                                              \
        (glTexImage2D)((t), (l), (fi), (w), (h), (b), (f), (ty), (p));                                                                                \
        gxgl_vita_chk("glTexImage2D", (l), (fi), (w), (h));                                                                                           \
    } while (0)
#define glCompressedTexImage2D(t, l, fi, w, h, b, n, p)                                                                                               \
    do {                                                                                                                                              \
        (glCompressedTexImage2D)((t), (l), (fi), (w), (h), (b), (n), (p));                                                                            \
        gxgl_vita_chk("glCompressedTexImage2D", (l), (fi), (w), (h));                                                                                 \
    } while (0)
#endif

#ifndef GL_DEPTH_COMPONENT24_OES
#define GL_DEPTH_COMPONENT24_OES 0x81A6 /* = GL_DEPTH_COMPONENT24 de vitaGL.h l. 333 */
#endif
#ifndef GL_DEPTH_STENCIL_OES /* RKO (03/12/26 01:34) — T9.11 (A): GL_OES_packed_depth_stencil (solo con cfg.z_legible, en la herramienta) */
#define GL_DEPTH_STENCIL_OES 0x84F9
#endif
#ifndef GL_UNSIGNED_INT_24_8_OES
#define GL_UNSIGNED_INT_24_8_OES 0x84FA
#endif
#ifndef GL_COMPRESSED_RGBA_S3TC_DXT1_EXT
#define GL_COMPRESSED_RGBA_S3TC_DXT1_EXT 0x83F1 /* vitaGL.h l. 348 */
#endif

/* RKO (06/12/26 12:04) — T9.13c (A): EL VIEWPORT DE ANCHO IMPAR EN vitaGL. En la PSTV (entrega 4, pres=43: 725×544) un viewport de ancho impar w pinta w − 1
 * columnas (el XFB de 725 salía con 724 de contenido, la columna del medio saltada y la última negra; la pantalla 4:3 a 723): vitaGL parte el ancho por la mitad
 * en entero (escala y centro). Remedio, solo en la Vita: viewport de ancho PAR (w + 1) y la geometría encogida w/(w + 1) en x desde la izquierda (VP_SX), que
 * deja cada centro de píxel donde lo pondría un viewport de w exacto. Con anchos pares (todo lo de 2b: 1280, 640, 1920, 960, 1450) no cambia nada. */
#ifdef __vita__
#define VPW(w) ((GLsizei)(w) + ((GLsizei)(w) & 1))
#define VP_X1(w) (2.0f * VP_SX(w) - 1.0f) /* el borde derecho del cuadro en NDC */
/* RKO (11/12/26 11:30) — T9.19 (B): LO MISMO CON EL ALTO (la cuña negra del suelo a 480×272): vitaGL también parte el alto por la mitad en entero. A 480×272 la copia de 256×256
 * de GX (la de la sombra proyectada; en 847×480 y 960×544 sale de 256 y 290 filas) sale de 192×145: con viewport de 145 filas pinta 144 y la última
 * fila del destino queda sin escribir; el borde que estira CLAMP_TO_EDGE al proyectarla en el suelo es esa fila → la cuña. Viewport de alto PAR (h + 1)
 * y el cuadro hasta h/(h + 1) (VP_Y1): solo en los cuadros de copia y de presentación (el EFB tiene alto par en todas las resoluciones de la app) */
#define VPH(h) ((GLsizei)(h) + ((GLsizei)(h) & 1))
#define VP_Y1(h) (2.0f * ((float)(h) / (float)VPH(h)) - 1.0f) /* el borde de arriba del cuadro en NDC */
#else
#define VPW(w) ((GLsizei)(w))
#define VP_X1(w) 1.0f
#define VPH(h) ((GLsizei)(h))
#define VP_Y1(h) 1.0f
#endif
#define VP_SX(w) ((float)(w) / (float)VPW(w))
#define GXGL_CT_OLVIDADA 0xFFFFFFFEu /* física de una CopiaTex olvidada (ninguna física de verdad vale esto) */
#ifdef GXGL_PARTIDO
/* RKO (05/12/26 21:16) — T9.13b-2b (A): EL FRAME PARTIDO (gxgl.h): la cola de texturas (la escribe gxgl_frame_cpu en el trabajador, la vacía gxgl_frame_gl en el
 * render; nunca a la vez: contrato de gxgl.h), la reserva de nombres de GL y los registros del borrado guardados por GxGl */
GxGlPartido gxgl_partido;
uint32_t gxgl_partido_forzar_mem; /* RKO (06/12/26 10:46) — T9.13c (A): gxgl.h (GXPAQ_ERR_MEMORIA) */
GxGlAyudante gxgl_ayudante; /* RKO (11/12/26 12:20) — T9.19 (A): gxgl.h (NULL = gxpaq_frame de siempre) */
static void barrer_paq(void* p) { gxpaq_barrer_trabajar((GxPaq*)p); } /* RKO (11/12/26 12:46) — T9.19 (A): el ayudante compara trozos del barrido */
typedef struct TexOp {
    GxGl* g;      /* el GxGl de la textura (su cfg al subir) */
    GxTexVita* t; /* subir: la textura (NULL = anulada); borrar: NULL */
    GLuint h;     /* el nombre (ya sacado de la reserva) */
    uint8_t op;   /* 1 subir, 2 borrar, 0 anulada */
} TexOp;
static TexOp* g_tops;
static uint32_t g_ntops, g_captops;
static GLuint g_reserva[GXGL_RESERVA_TEX];
static uint32_t g_nreserva;
static uint32_t g_gxgl_vivos; /* RKO (05/12/26 21:56) — T9.13b-2b (A): GxGl con GL vivos; al cerrar el último se borra la reserva (B, AVISOS 21:48: otro contexto
                               * después no debe heredar nombres del anterior). La cola y la reserva son del proceso: dos GxGl a la vez (ids=1) solo en un hilo */
static void reserva_llenar(void) { /* solo el render */
    if (g_nreserva < GXGL_RESERVA_TEX) glGenTextures((GLsizei)(GXGL_RESERVA_TEX - g_nreserva), g_reserva + g_nreserva), g_nreserva = GXGL_RESERVA_TEX;
}
static int top_meter(GxGl* g, GxTexVita* t, GLuint h, uint8_t op) { /* solo el trabajador */
    if (g_ntops == g_captops) {
        const uint32_t n = g_captops ? 2u * g_captops : 256u;
        TexOp* nb = (TexOp*)realloc(g_tops, n * sizeof *nb);
        if (nb == NULL) return -1;
        g_tops = nb, g_captops = n;
    }
    g_tops[g_ntops].g = g, g_tops[g_ntops].t = t, g_tops[g_ntops].h = h, g_tops[g_ntops].op = op;
    if (++g_ntops > gxgl_partido.cola_max) gxgl_partido.cola_max = g_ntops;
    return 0;
}
typedef struct Borrado { const GxGl* g; uint32_t bp43, bp4f, bp50, bp51; int err_cpu; GxEstado* foto; } Borrado; /* foto: RKO (06/12/26 10:46) — T9.13c (A): el estado de GX al empezar el frame (rc −100, gxgl.h) */ /* err_cpu: RKO (05/12/26 22:19) — T9.13b-2b (A, R B1): el error
 * que vea el trabajador (cb_lote), que gxgl_frame_gl pasa a g->error: así g->error solo lo escribe y lee el hilo del render */
static Borrado g_borr[8];
static Borrado* borrado_de(const GxGl* g) { /* los registros del borrado de este GxGl (uno por GxGl vivo; 8 a la vez como mucho) */
    unsigned i;
    for (i = 0; i < 8u; i++)
        if (g_borr[i].g == g) return &g_borr[i];
    for (i = 0; i < 8u; i++)
        if (g_borr[i].g == NULL) return g_borr[i].g = g, &g_borr[i];
    return g_borr[0].g = g, &g_borr[0];
}
static int subir_gl(GxGl* g, GxTexVita* t, GLuint h);
static void cola_vaciar(void);
#endif
#define TXT_MAX (1u << 17)
#define NATR 17u /* a_pos … a_mtg1 (gxsomb.h, GXSOMB_A_*) */
static const char* const ATR_NOM[NATR] = {"a_pos", "a_nrm", "a_bin", "a_tan", "a_clr0", "a_clr1", "a_tex0", "a_tex1", "a_tex2",
                                          "a_tex3", "a_tex4", "a_tex5", "a_tex6", "a_tex7", "a_mpn", "a_mtg0", "a_mtg1"};

/* RKO (11/12/26 11:51) — T9.19 (B): la variante de los textos de gxsomb que vale ahora (gxsomb.h); los programas se buscan con ella, así que cambiarla en marcha (la
 * app, entre frames, en el hilo del render) hace que los lotes compilen (o lean de la caché GXP) la otra variante */
#define SOMB_VARIANTE() ((uint8_t)((gxsomb_rapido ? 1u : 0u) | (gxsomb_descarte_trivial ? 0u : 2u)))
struct GxGlProg {
    uint64_t clave;
    GxTevForma forma;
    uint8_t pal, salida;  /* pal: 0 pequeña, 1 grande */
    uint8_t somb;         /* RKO (11/12/26 11:51) — T9.19 (B): SOMB_VARIANTE() al generarlo (gxsomb_rapido / sin el discard trivial): con otra, es otro programa */
    GLuint prog;
    GLint u_f, u_v, u_pal, u_proy, u_id, u_zr, u_lod;
    GLint loc[NATR];      /* posición de cada atributo (−1: no lo declara) */
    uint32_t mask_loc;    /* posiciones usadas */
    uint32_t lotes;       /* lotes del último frame */
    uint32_t frame;
};

struct GxGlLote {
    GxGlEstado est;
    GxTevForma forma;
    uint64_t clave;
    float uf[4 * GXSOMB_NF];
    float uv[240];
    int nv;
    uint8_t mapas;
    GLuint tex[8];
    uint32_t mode0[8], mode1[8], niv[8];
    uint32_t tex_fis[8], tex_fmt[8], tex_w[8], tex_h[8];
    uint32_t marcas;
    uint8_t pal, salida;
    GxGlProg* p;
    uint8_t copia_mapas;   /* RKO (03/12/26 01:34) — T9.11 (A): mapas cuya física es el destino de una copia del EFB (se resuelven al dibujar) */
};

typedef struct Suceso {
    uint32_t lote_sig;
    GxEstCopia c;
    uint32_t bp40, bp41, bp43, bp4f, bp50, bp51;
    uint32_t bpc[12]; /* RKO (03/12/26 01:34) — T9.11 (A): los de GxGlCopiaInfo.bp (0x43 0x49 0x4A 0x4B 0x4D 0x4E 0x4F 0x50 0x51 0x52 0x53 0x54) */
} Suceso;

/* RKO (03/12/26 01:34) — T9.11 (A): la textura de las copias a una física (como aurora copyTextures[dest]: la última copia manda) */
typedef struct CopiaTex {
    uint32_t fis;
    GLuint tex, fbo;
    uint32_t w, h;          /* físicos */
    uint32_t fmt;           /* GXTexFmt de la copia (gxestado_copia) */
    uint32_t log_w, log_h;  /* tamaño lógico del destino */
    uint32_t frame;         /* frame de gxgl de la última copia */
} CopiaTex;
/* un programa de copia (clave = formato | variante): las copias a textura, la del XFB y la presentación */
static CopiaTex* buscar_ctex(const GxGl* g, uint32_t fis);
typedef struct CopiaProg {
    uint32_t clave;
    GLuint prog;
    GLint u_efb, u_rect, u_tam, u_fil, u_cly, u_alfa, u_gamma, u_inv, u_lin;
} CopiaProg;
#define CPROG_MAX 64u
static const uint32_t BPC[12] = {0x43, 0x49, 0x4A, 0x4B, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54};

static uint64_t ahora_ns(void) {
#ifdef __vita__
    return (uint64_t)sceKernelGetProcessTimeWide() * 1000ull; /* RKO (04/12/26 18:17) — T9.13b-2a (A): µs del proceso (antes 0) */
#else
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000000000ull + (uint64_t)t.tv_nsec;
#endif
}

static void gl_err(GxGl* g, const char* donde) {
    GLenum e = glGetError();
    if (e != GL_NO_ERROR && !g->error) {
        g->error = 1;
        snprintf(g->error_txt, sizeof g->error_txt, "glGetError 0x%04X en %s", (unsigned)e, donde);
    }
}

/* ============================================================ TEXTURAS ============================================================
 * La caché de gxtex convierte a los formatos de la Vita (gxtex.h). En el PC, GLES2 de Mesa no tiene U8_RRRR, U8U8_GRRR ni paletas P4/P8 (en la
 * Vita, vglGetGxmTexture + sceGxmTextureSetFormat, T9.13): aquí se expanden a RGBA8 con los mismos valores (I → IIII, IA → IIIA, P → la
 * entrada de la paleta: el filtro de GX actúa tras la TLUT, como el de GXM tras la paleta); BC1 va comprimido (GL_COMPRESSED_RGBA_S3TC_DXT1_EXT,
 * que vitaGL.h declara, l. 348), igual que en la Vita. Filas con el paso de gxtex (múltiplo de 8 texeles) → compactas. */
typedef struct TexParam { uint32_t mode0, mips; } TexParam;
static TexParam* g_tp;
static uint32_t g_tp_n;
static uint8_t* g_exp;
static size_t g_exp_cap;
static uint8_t* expandir(const GxTexVita* t, unsigned n) {
    const GxTexNivel* L = &t->nivel[n];
    const size_t need = (size_t)L->ancho * L->alto * 4u;
    uint32_t x, y;
    if (need > g_exp_cap) {
        free(g_exp);
        g_exp = (uint8_t*)malloc(need);
        g_exp_cap = g_exp ? need : 0;
        if (!g_exp) return NULL;
    }
    for (y = 0; y < L->alto; y++) {
        const uint8_t* f = t->datos + L->desp + (size_t)y * L->paso;
        uint8_t* o = g_exp + (size_t)y * L->ancho * 4u;
        for (x = 0; x < L->ancho; x++, o += 4) {
            switch (t->fmt) {
            case GXTEX_I8: o[0] = o[1] = o[2] = o[3] = f[x]; break;
            case GXTEX_IA8: o[0] = o[1] = o[2] = f[2 * x], o[3] = f[2 * x + 1]; break;
            case GXTEX_RGBA8: memcpy(o, f + 4u * x, 4); break;
            case GXTEX_P8: memcpy(o, t->paleta + 4u * f[x], 4); break;
            case GXTEX_P4: { /* gxtex.h: texel par en el nibble bajo (por defecto) */
                const uint8_t b = f[x >> 1];
                memcpy(o, t->paleta + 4u * ((x & 1u) ? (b >> 4) : (b & 15u)), 4);
                break;
            }
            default: o[0] = o[1] = o[2] = 0, o[3] = 255; break;
            }
        }
    }
    return g_exp;
}
/* diagnóstico cmpr_gx: un nivel BC1 (el transcodificado de gxtex.h: color0/color1 u16 LE, índices u32 LE con el texel (x, y) en los bits
 * 2·(4y + x)) → RGBA8 con las mezclas de GX (gxtex.c, nivel_cmpr_rgba8: 3/8-5/8 con c0 > c1, la media con c0 ≤ c1) */
static uint8_t x5(uint32_t v) { return (uint8_t)((v << 3) | (v >> 2)); }
static uint8_t x6(uint32_t v) { return (uint8_t)((v << 2) | (v >> 4)); }
static uint8_t* bc1_gx(const GxTexVita* t, unsigned n) {
    const GxTexNivel* L = &t->nivel[n];
    const uint32_t nbx = (L->ancho + 3u) / 4u, nby = (L->alto + 3u) / 4u;
    const size_t need = (size_t)L->ancho * L->alto * 4u;
    uint32_t bx, by, x, y, k;
    if (need > g_exp_cap) {
        free(g_exp);
        g_exp = (uint8_t*)malloc(need);
        g_exp_cap = g_exp ? need : 0;
        if (!g_exp) return NULL;
    }
    for (by = 0; by < nby; by++)
        for (bx = 0; bx < nbx; bx++) {
            const uint8_t* b = t->datos + L->desp + (size_t)by * L->paso + 8u * bx;
            const uint32_t c0 = (uint32_t)b[0] | ((uint32_t)b[1] << 8), c1 = (uint32_t)b[2] | ((uint32_t)b[3] << 8);
            const uint32_t ix = (uint32_t)b[4] | ((uint32_t)b[5] << 8) | ((uint32_t)b[6] << 16) | ((uint32_t)b[7] << 24);
            uint8_t c[4][4];
            c[0][0] = x5((c0 >> 11) & 31u), c[0][1] = x6((c0 >> 5) & 63u), c[0][2] = x5(c0 & 31u), c[0][3] = 255;
            c[1][0] = x5((c1 >> 11) & 31u), c[1][1] = x6((c1 >> 5) & 63u), c[1][2] = x5(c1 & 31u), c[1][3] = 255;
            for (k = 0; k < 3u; k++) {
                if (c0 > c1) {
                    c[2][k] = (uint8_t)((3u * c[1][k] + 5u * c[0][k]) >> 3);
                    c[3][k] = (uint8_t)((3u * c[0][k] + 5u * c[1][k]) >> 3);
                } else {
                    c[2][k] = c[3][k] = (uint8_t)((c[0][k] + c[1][k]) >> 1);
                }
            }
            c[2][3] = 255, c[3][3] = (uint8_t)(c0 > c1 ? 255 : 0);
            for (y = 0; y < 4u && by * 4u + y < L->alto; y++)
                for (x = 0; x < 4u && bx * 4u + x < L->ancho; x++)
                    memcpy(g_exp + ((size_t)(by * 4u + y) * L->ancho + bx * 4u + x) * 4u, c[(ix >> (2u * (4u * y + x))) & 3u], 4);
        }
    return g_exp;
}

static int mips_completos(const GxTexVita* t);
/* RKO (02/12/26 22:38) — T9.10c (A): la cadena de mips de GLES2 tiene que llegar a 1×1 (no hay GL_TEXTURE_MAX_LEVEL en GLES2; vitaGL.h tampoco lo declara,
 * pero en GXM el n.º de mips va en la propia textura). Si GX trae menos niveles (max_lod de mode1), se completa aquí: todos los niveles en RGBA8
 * (BC1 decodificado con las mezclas de GX) y los que faltan, por caja 2×2 desde el último. GX nunca baja de su último nivel (lo recorta
 * max_lod); GL puede usar los de relleno en lo muy lejano: algo más borroso que GX solo ahí. Sin esto (solo el nivel 0) el suelo de
 * modo_entreno salía con más detalle que aurora en rasante (B, AVISOS 22:36). */
static uint8_t* g_caja;
static size_t g_caja_cap;
static int subir_completando(GxGl* g, GxTexVita* t) {
    uint32_t w, h, n;
    uint8_t* q;
    (void)g;
    for (n = 0; n < t->niveles; n++) {
        const GxTexNivel* L = &t->nivel[n];
        const uint8_t* p = t->fmt == GXTEX_BC1 ? bc1_gx(t, n) : expandir(t, n);
        if (p == NULL) return -1;
        glTexImage2D(GL_TEXTURE_2D, (GLint)n, GL_RGBA, (GLsizei)L->ancho, (GLsizei)L->alto, 0, GL_RGBA, GL_UNSIGNED_BYTE, p);
    }
    w = t->nivel[t->niveles - 1u].ancho, h = t->nivel[t->niveles - 1u].alto;
    if ((size_t)w * h * 4u > g_caja_cap) {
        free(g_caja);
        g_caja_cap = (size_t)w * h * 4u;
        if ((g_caja = (uint8_t*)malloc(g_caja_cap)) == NULL) return g_caja_cap = 0, -1;
    }
    memcpy(g_caja, g_exp, (size_t)w * h * 4u); /* el último nivel, en RGBA8 (expandir/bc1_gx dejan g_exp) */
    q = g_caja;
    while (w > 1u || h > 1u) {
        const uint32_t w2 = w > 1u ? w / 2u : 1u, h2 = h > 1u ? h / 2u : 1u;
        uint32_t x, y, k;
        for (y = 0; y < h2; y++)
            for (x = 0; x < w2; x++)
                for (k = 0; k < 4u; k++) {
                    const uint32_t x1 = w > 1u ? 2u * x + 1u : x, y1 = h > 1u ? 2u * y + 1u : y, x0 = w > 1u ? 2u * x : x, y0 = h > 1u ? 2u * y : y;
                    const uint32_t s = q[(y0 * w + x0) * 4u + k] + q[(y0 * w + x1) * 4u + k] + q[(y1 * w + x0) * 4u + k] + q[(y1 * w + x1) * 4u + k];
                    q[(y * w2 + x) * 4u + k] = (uint8_t)((s + 2u) / 4u); /* en el sitio: la fila y del nivel nuevo no pisa las 2y, 2y+1 aún por leer */
                }
        w = w2, h = h2;
        glTexImage2D(GL_TEXTURE_2D, (GLint)n++, GL_RGBA, (GLsizei)w, (GLsizei)h, 0, GL_RGBA, GL_UNSIGNED_BYTE, q);
    }
    return 0;
}
/* RKO (03/12/26 02:49) — T9.11 (R): MIPS «ARBITRARIOS» (hechos a mano, distintos de la caja de su nivel anterior: efectos por distancia). aurora
 * (aurora-src lib/gfx/texture_convert.cpp arb_mip_check, MIT; citado, escrito aquí) los marca en toda textura no de paleta con más de un nivel:
 * cadena de cajas 2×2 (redondeo (s + 2)/4) desde el nivel 0, RMS por byte frente a cada nivel real / 2,56, media de los niveles > 15; y
 * lib/gx/shader_info.cpp texture_size_bias les suma log2(K) al LOD a escala interna K (como a las de un nivel con filtros distintos). Aquí,
 * lo mismo: g_arb[nombre de GL] y el sesgo en gxgl_frame. A escala 1 no cambia nada. GXGL_ARBMIP=1: una línea por textura marcada (stderr). */
static uint8_t* g_arb;
static uint32_t g_arb_n;
static uint32_t g_arb_cuenta;
static int mips_arbitrarios(GxTexVita* t) {
    uint8_t *cad = NULL, *niv = NULL;
    uint32_t w = t->ancho, h = t->alto, n;
    double media = 0.0;
    if (t->niveles < 2 || t->fmt == GXTEX_P4 || t->fmt == GXTEX_P8) return 0;
    for (n = 0; n < t->niveles; n++) {
        const GxTexNivel* L = &t->nivel[n];
        const uint8_t* p = t->fmt == GXTEX_BC1 ? bc1_gx(t, n) : expandir(t, n);
        const size_t tam = (size_t)L->ancho * L->alto * 4u;
        if (p == NULL || (niv = (uint8_t*)malloc(tam)) == NULL) return free(cad), 0;
        memcpy(niv, p, tam);
        if (n > 0) { /* cad = la caja del anterior de la cadena (w × h), al tamaño de este nivel */
            const uint32_t w2 = L->ancho, h2 = L->alto;
            uint8_t* d = (uint8_t*)malloc(tam);
            double s2 = 0.0;
            uint32_t x, y, k;
            if (d == NULL) return free(cad), free(niv), 0;
            for (y = 0; y < h2; y++)
                for (x = 0; x < w2; x++) {
                    const uint32_t y0 = 2u * y < h - 1u ? 2u * y : h - 1u, y1 = y0 + 1u < h - 1u ? y0 + 1u : h - 1u;
                    const uint32_t x0 = 2u * x < w - 1u ? 2u * x : w - 1u, x1 = x0 + 1u < w - 1u ? x0 + 1u : w - 1u;
                    for (k = 0; k < 4u; k++) {
                        const uint32_t s = cad[(y0 * w + x0) * 4u + k] + cad[(y0 * w + x1) * 4u + k] + cad[(y1 * w + x0) * 4u + k] + cad[(y1 * w + x1) * 4u + k];
                        const int dd = (int)niv[(y * w2 + x) * 4u + k] - (int)(d[(y * w2 + x) * 4u + k] = (uint8_t)((s + 2u) / 4u));
                        s2 += (double)(dd * dd);
                    }
                }
            media += sqrt(s2 / ((double)w2 * h2 * 4.0)) / 2.56;
            free(cad), free(niv), niv = NULL;
            cad = d, w = w2, h = h2;
        } else {
            cad = niv, niv = NULL;
        }
    }
    free(cad);
    if (getenv("GXGL_ARBMIP") && getenv("GXGL_ARBMIP")[0] == '2') fprintf(stderr, "gxgl: mips: %ux%u fmt %u niveles %u media %.2f\n", t->ancho, t->alto, (unsigned)t->fmt, t->niveles, media / (double)(t->niveles - 1u));
    return media / (double)(t->niveles - 1u) > 15.0;
}
#ifdef GXGL_PARTIDO
/* RKO (05/12/26 21:16) — T9.13b-2b (A): con el frame partido (gxgl.h), el gancho de gxtex (en el trabajador) solo da el nombre de la reserva y encola la subida */
static int subir(void* ud, GxTexVita* t) {
    GxGl* g = (GxGl*)ud;
    GLuint h;
    if (g_nreserva == 0u) {
        gxgl_partido.sin_nombre++;
        return -1;
    }
    h = g_reserva[--g_nreserva];
    if (top_meter(g, t, h, 1u) != 0) {
        g_reserva[g_nreserva++] = h;
        return -1;
    }
    t->gpu = (void*)(uintptr_t)h;
    return 0;
}
static int subir_gl(GxGl* g, GxTexVita* t, GLuint h) {
    unsigned n;
    int arb = mips_arbitrarios(t); /* RKO (03/12/26 02:49) — T9.11 (R) */
#ifdef __vita__
    int bc1_rgba = 0; /* RKO (05/12/26 09:37) — T9.13b-2a2 (A): esta BC1 va como RGBA8 (gxgl_vita_bc1) */
#endif
#else
static int subir(void* ud, GxTexVita* t) {
    GxGl* g = (GxGl*)ud;
    GLuint h = 0;
    unsigned n;
    int arb = mips_arbitrarios(t); /* RKO (03/12/26 02:49) — T9.11 (R) */
#ifdef __vita__
    int bc1_rgba = 0; /* RKO (05/12/26 09:37) — T9.13b-2a2 (A): esta BC1 va como RGBA8 (gxgl_vita_bc1) */
#endif
    glGenTextures(1, &h);
#endif
    if (h >= g_arb_n) {
        const uint32_t nn = h + 256u;
        uint8_t* nb = (uint8_t*)realloc(g_arb, nn);
        if (nb != NULL) memset(nb + g_arb_n, 0, nn - g_arb_n), g_arb = nb, g_arb_n = nn;
    }
    if (h < g_arb_n) g_arb[h] = (uint8_t)arb;
    if (arb) {
        g_arb_cuenta++;
        if (getenv("GXGL_ARBMIP")) fprintf(stderr, "gxgl: mips arbitrarios: textura %ux%u fmt %u niveles %u (n.º %u)\n", t->ancho, t->alto, (unsigned)t->fmt, t->niveles, g_arb_cuenta);
    }
    glBindTexture(GL_TEXTURE_2D, h);
    if (h < g_tp_n) g_tp[h].mode0 = 0xFFFFFFFFu; /* un nombre reutilizado: sus parámetros son los de por defecto */
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
#ifndef __vita__
    if (getenv("GXGL_CENSO_TEX")) /* RKO (11/12/26 13:09) — T9.19 (B2): diagnóstico del PC: el formato de gxtex de cada textura subida (¿cuánto RGBA8 podría ir en 8/16 bits?) */
        fprintf(stderr, "gxgl censo_tex: fmt %u %ux%u niveles %u completos %d\n", (unsigned)t->fmt, (unsigned)t->ancho, (unsigned)t->alto, (unsigned)t->niveles,
                t->niveles > 1 ? mips_completos(t) : 1);
#endif
#ifdef __vita__
    { /* RKO (05/12/26 09:37) — T9.13b-2a2 (A): gxgl_vita_bc1 y la traza por textura (gxgl.h) */
        const int npot = (t->ancho & (t->ancho - 1u)) != 0 || (t->alto & (t->alto - 1u)) != 0;
        const int peq = t->ancho < 64u || t->alto < 64u; /* RKO (11/12/26 11:08) — T9.19 (B): gxgl_vita_bc1 bit 8 */
        bc1_rgba = t->fmt == GXTEX_BC1 && ((gxgl_vita_bc1 & 4u) || ((gxgl_vita_bc1 & 1u) && npot) ||
                                           ((gxgl_vita_bc1 & 2u) && t->niveles > 1 && (!(gxgl_vita_bc1 & 8u) || peq)) || ((gxgl_vita_bc1 & 8u) && peq));
        { /* RKO (11/12/26 11:08) — T9.19 (B): el censo (gxgl_vita.tex_n/tex_kib) */
            const unsigned c = t->niveles > 1 && !mips_completos(t) ? 2u : t->fmt != GXTEX_BC1 ? 3u : bc1_rgba ? 1u : 0u;
            uint64_t b = (uint64_t)t->ancho * t->alto * (c == 0u ? 1u : 8u) / 2u; /* BC1: 4 bits por texel; RGBA8: 32 */
            if (t->niveles > 1) b = b * 4u / 3u;
            gxgl_vita.tex_n[c]++, gxgl_vita.tex_kib[c] += (uint32_t)((b + 1023u) / 1024u);
        }
        if (gxgl_vita_traza && gxgl_vita_traza_tex) {
            char b[200];
            snprintf(b, sizeof b, "gxgl: subir textura %u: fmt %u %ux%u niveles %u (%s)", (unsigned)h, (unsigned)t->fmt, (unsigned)t->ancho, (unsigned)t->alto,
                     (unsigned)t->niveles, t->niveles > 1 && !mips_completos(t) ? "completando mips, RGBA8" : t->fmt != GXTEX_BC1 ? "RGBA8" : bc1_rgba ? "BC1 → RGBA8" : "BC1 comprimida");
            gxgl_vita_traza(b);
        }
    }
#endif
    if (t->niveles > 1 && !mips_completos(t)) {
        if (subir_completando(g, t) != 0) return -1;
        t->gpu = (void*)(uintptr_t)h;
        gl_err(g, "subir textura (completando mips)");
        return 0;
    }
    for (n = 0; n < t->niveles; n++) {
        const GxTexNivel* L = &t->nivel[n];
#ifdef __vita__
        if (t->fmt == GXTEX_BC1 && (g->cfg.cmpr_gx || bc1_rgba)) { /* RKO (05/12/26 09:37) — T9.13b-2a2 (A) */
#else
        if (t->fmt == GXTEX_BC1 && g->cfg.cmpr_gx) {
#endif
            const uint8_t* p = bc1_gx(t, n);
            if (p == NULL) return -1;
            glTexImage2D(GL_TEXTURE_2D, (GLint)n, GL_RGBA, (GLsizei)L->ancho, (GLsizei)L->alto, 0, GL_RGBA, GL_UNSIGNED_BYTE, p);
        } else if (t->fmt == GXTEX_BC1) {
            glCompressedTexImage2D(GL_TEXTURE_2D, (GLint)n, GL_COMPRESSED_RGBA_S3TC_DXT1_EXT, (GLsizei)L->ancho, (GLsizei)L->alto, 0, (GLsizei)L->bytes,
                                   t->datos + L->desp);
        } else {
            const uint8_t* p = expandir(t, n);
            if (p == NULL) return -1;
            glTexImage2D(GL_TEXTURE_2D, (GLint)n, GL_RGBA, (GLsizei)L->ancho, (GLsizei)L->alto, 0, GL_RGBA, GL_UNSIGNED_BYTE, p);
        }
    }
    t->gpu = (void*)(uintptr_t)h;
    gl_err(g, "subir textura");
    return 0;
}
static void liberar(void* ud, GxTexVita* t) {
    GLuint h = (GLuint)(uintptr_t)t->gpu;
#ifdef GXGL_PARTIDO
    /* RKO (05/12/26 21:16) — T9.13b-2b (A): con el frame partido (en el trabajador): se anula su subida si sigue en la cola y se encola el borrado del nombre */
    if (h) {
        uint32_t i;
        for (i = 0; i < g_ntops; i++)
            if (g_tops[i].op == 1u && g_tops[i].t == t && g_tops[i].h == h) g_tops[i].op = 0, g_tops[i].t = NULL, gxgl_partido.anuladas++;
        (void)top_meter((GxGl*)ud, NULL, h, 2u); /* sin memoria: el nombre se pierde (no se borra) */
    }
#else
    (void)ud;
    if (h) glDeleteTextures(1, &h);
#endif
    t->gpu = NULL;
}
#ifdef GXGL_PARTIDO
/* RKO (05/12/26 21:16) — T9.13b-2b (A): el render vacía la cola EN ORDEN (una subida y luego el borrado del mismo nombre, o al revés tras reutilizarlo, quedan bien)
 * y rellena la reserva */
static void cola_vaciar(void) {
    const uint64_t t0 = ahora_ns();
    uint32_t i;
    uint32_t quedan = 0; /* RKO (05/12/26 22:19) — T9.13b-2b (A, R M2): las subidas que fallan (sin memoria al convertir) se quedan al principio de la cola y se
                          * reintentan en el vaciado siguiente (en serie, gxtex soltaba la entrada y la reintentaba; aquí no se entera). Siguen en g_tops, así
                          * que liberar las anula igual si gxtex la expulsa entretanto */
    for (i = 0; i < g_ntops; i++) {
        TexOp* o = &g_tops[i];
        if (o->op == 1u && o->t != NULL) {
            glBindTexture(GL_TEXTURE_2D, o->h);
            if (subir_gl(o->g, o->t, o->h) == 0) gxgl_partido.subidas++;
            else gxgl_partido.fallos++, g_tops[quedan++] = *o;
        } else if (o->op == 2u) {
            glDeleteTextures(1, &o->h);
            gxgl_partido.borrados++;
        }
    }
    g_ntops = quedan, gxgl_partido.pendientes = quedan;
    reserva_llenar();
    gxgl_partido.ns_subir += ahora_ns() - t0;
}
#endif
/* la cadena de mips de GLES2 tiene que llegar a 1×1 (sin GL_TEXTURE_MAX_LEVEL en GLES2): ¿la tiene? */
static int mips_completos(const GxTexVita* t) {
    uint32_t w = t->ancho, h = t->alto, n = 1;
    while (w > 1 || h > 1) w = w > 1 ? w >> 1 : 1, h = h > 1 ? h >> 1 : 1, n++;
    return t->niveles >= n;
}

/* los parámetros de muestreo de GX (mode0: bits 0-1 wrap s, 2-3 wrap t —0 CLAMP, 1 REPEAT, 2 MIRROR—, 4 mag lineal, 5-7 min —0 NEAR, 1
 * NEAR_MIP_NEAR, 2 NEAR_MIP_LIN, 4 LINEAR, 5 LIN_MIP_NEAR, 6 LIN_MIP_LIN—, 9-16 LOD bias; mode1 min/max LOD) → GL. El LOD bias y min/max LOD no
 * existen en GLES2 (vitaGL tiene GL_TEXTURE_LOD_BIAS, l. 375: T9.13); se cuentan. Por textura de GL (GLES2 no tiene objetos de muestreo): se
 * ponen solo si cambian */
static GLenum wrap(uint32_t w) { return w == 1 ? GL_REPEAT : w == 2 ? GL_MIRRORED_REPEAT : GL_CLAMP_TO_EDGE; }
static void tex_params(GLuint h, uint32_t mode0, int mips) {
    /* RKO (02/12/26 23:07) — T9.10c (R): el código del hardware es bit 2 = reducción lineal, bits 0-1 = mips (0 no, 1 el más cercano, 2 lineal): 2 es
     * NEAR_MIP_LIN y 5 LIN_MIP_NEAR (SDK GXTexture.c GX2HWFiltConv = {0, 4, 1, 5, 2, 6} y HW2GXFiltConv, que da NEAR para 3 y 7). Estaban
     * cambiados 2 y 5 (y 7 salía lineal); en el corpus solo salen 0, 4 y 6 (R: 883 240 mapas), así que ninguna imagen cambia */
    static const GLenum MIN[8] = {GL_NEAREST, GL_NEAREST_MIPMAP_NEAREST, GL_NEAREST_MIPMAP_LINEAR, GL_NEAREST, GL_LINEAR,
                                  GL_LINEAR_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_LINEAR, GL_NEAREST};
    static const GLenum MIN1[8] = {GL_NEAREST, GL_NEAREST, GL_NEAREST, GL_NEAREST, GL_LINEAR, GL_LINEAR, GL_LINEAR, GL_NEAREST};
    const uint32_t clave = mode0 & 0xFFu;
    if (h >= g_tp_n) {
        uint32_t n = h + 256u;
        TexParam* nb = (TexParam*)realloc(g_tp, n * sizeof *nb);
        if (nb == NULL) return;
        memset(nb + g_tp_n, 0xFF, (n - g_tp_n) * sizeof *nb);
        g_tp = nb, g_tp_n = n;
    }
    if (g_tp[h].mode0 == clave && g_tp[h].mips == (uint32_t)mips) return;
    g_tp[h].mode0 = clave, g_tp[h].mips = (uint32_t)mips;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, (GLint)wrap(mode0 & 3u));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, (GLint)wrap((mode0 >> 2) & 3u));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, (mode0 & 0x10u) ? GL_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, (GLint)(mips ? MIN[(mode0 >> 5) & 7u] : MIN1[(mode0 >> 5) & 7u]));
}

/* ============================================================ PROGRAMAS ============================================================ */
static uint64_t mezcla(uint64_t h) {
    h ^= h >> 33, h *= 0xff51afd7ed558ccdull, h ^= h >> 33;
    return h;
}
static GLuint compilar(GxGl* g, GLenum t, const char* s) {
    GLuint h = glCreateShader(t);
    GLint ok = 0;
    glShaderSource(h, 1, &s, NULL), glCompileShader(h), glGetShaderiv(h, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[2048];
        glGetShaderInfoLog(h, sizeof log, NULL, log);
        if (!g->error) g->error = 2, snprintf(g->error_txt, sizeof g->error_txt, "no compila: %.200s", log);
        fprintf(stderr, "gxgl: no compila:\n%s\n---- texto:\n%s\n", log, s);
        glDeleteShader(h);
        return 0;
    }
    return h;
}
#ifdef __vita__
/* RKO (04/12/26 18:17) — T9.13b-2a (A): un programa en la Vita: el CG de gxsomb, compilado por vitaGL con libshacccg (o leído de la caché GXP, arriba) */
static uint64_t fnv64(uint64_t h, const void* p, size_t n) {
    const uint8_t* b = (const uint8_t*)p;
    size_t i;
    for (i = 0; i < n; i++) h = (h ^ b[i]) * 0x100000001b3ull;
    return h;
}
/* el fichero de la caché: «SC4G», u32 n.º de trozos (4) y por trozo u32 largo + bytes: versión, vértice, fragmento, máscara de atributos (4 bytes);
 * luego u32 formato y u32 largo + el binario de glGetProgramBinary */
static uint8_t* g_gxp_buf;
#define GXP_BUF (512u * 1024u)
static int gxp_leer(const char* ruta, const char* const tro[4], const uint32_t lar[4], uint32_t* fmt, const uint8_t** bin, uint32_t* nbin) {
    FILE* f = fopen(ruta, "rb");
    size_t n, pos = 8;
    unsigned k;
    if (f == NULL) return -1;
    n = fread(g_gxp_buf, 1, GXP_BUF, f);
    fclose(f);
    if (n < 8 || memcmp(g_gxp_buf, "SC4G", 4) != 0) return -2;
    for (k = 0; k < 4u; k++) {
        uint32_t l;
        if (pos + 4u > n) return -2;
        memcpy(&l, g_gxp_buf + pos, 4), pos += 4;
        if (l != lar[k] || pos + l > n || memcmp(g_gxp_buf + pos, tro[k], l) != 0) return -3; /* otra clave: no vale */
        pos += l;
    }
    if (pos + 8u > n) return -2;
    memcpy(fmt, g_gxp_buf + pos, 4), memcpy(nbin, g_gxp_buf + pos + 4, 4), pos += 8;
    if (pos + *nbin > n) return -2;
    *bin = g_gxp_buf + pos;
    return 0;
}
static void gxp_escribir(const char* ruta, const char* const tro[4], const uint32_t lar[4], GLuint prog) {
    GLsizei len = 0;
    GLenum fmt = 0;
    FILE* f;
    unsigned k;
    uint32_t u;
    /* RKO (05/12/26 22:19) — T9.13b-2b (A, R M1): ESCRITURA ATÓMICA: a <ruta>.tmp, con cada fwrite comprobado, fflush y fclose; solo si todo fue bien se
     * renombra al nombre final (antes, remove del viejo: sceIoRename no pisa). Un corte o la SD llena dejan, como mucho, un .tmp que nadie lee;
     * si algo falla se cuenta en cache_fallos («sin escribir») y no en cache_escritos (gxgl_vita_preparar devuelve entonces −3) */
    char tmp[340];
    int bien = 1;
    glGetProgramBinary(prog, (GLsizei)GXP_BUF, &len, &fmt, g_gxp_buf);
    snprintf(tmp, sizeof tmp, "%s.tmp", ruta);
    if (len <= 0 || (f = fopen(tmp, "wb")) == NULL) {
        gxgl_vita.cache_fallos++;
        return;
    }
    bien &= fwrite("SC4G", 1, 4, f) == 4u, u = 4u, bien &= fwrite(&u, 4, 1, f) == 1u;
    for (k = 0; k < 4u; k++) bien &= fwrite(&lar[k], 4, 1, f) == 1u, bien &= fwrite(tro[k], 1, lar[k], f) == lar[k];
    u = (uint32_t)fmt, bien &= fwrite(&u, 4, 1, f) == 1u, u = (uint32_t)len, bien &= fwrite(&u, 4, 1, f) == 1u;
    bien &= fwrite(g_gxp_buf, 1, (size_t)len, f) == (size_t)len;
    bien &= fflush(f) == 0;
    bien &= fclose(f) == 0;
    if (bien) {
        remove(ruta);
        bien = rename(tmp, ruta) == 0;
    }
    if (bien) gxgl_vita.cache_escritos++;
    else gxgl_vita.cache_fallos++, remove(tmp);
}
static GLuint compilar(GxGl* g, GLenum t, const char* s);
static GxGlProg* programa_vita(GxGl* g, const GxGlLote* L, unsigned pal, unsigned salida) {
    const uint64_t t0 = ahora_ns();
    GxGlProg* p;
    GxSombOpc o;
    GxSombDisp d;
    GLint ok = 0;
    unsigned a, j = 0;
    char ver[160], ruta[320];
    const char* tro[4];
    uint32_t lar[4];
    int de_cache = 0;
    memset(&o, 0, sizeof o);
    o.lenguaje = GXSOMB_CG, o.banco = 0, o.max_paleta = (uint16_t)(pal ? GXPAQ_PALETA_DEF : g->cfg.pal_peq), o.salida = (uint8_t)salida;
    if (gxsomb_texto(&L->forma, &o, GXSOMB_VERT, g->txt[0], TXT_MAX) >= (int)TXT_MAX ||
        gxsomb_texto(&L->forma, &o, GXSOMB_FRAG, g->txt[1], TXT_MAX) >= (int)TXT_MAX)
        return NULL;
    gxsomb_disposicion(&L->forma, &o, &d);
    if (g->n_prog == g->cap_prog) {
        uint32_t c = g->cap_prog ? 2u * g->cap_prog : 64u;
        GxGlProg** nb = (GxGlProg**)realloc(g->prog, c * sizeof *nb);
        if (nb == NULL) return NULL;
        g->prog = nb, g->cap_prog = c;
    }
    if (g_gxp_buf == NULL && (g_gxp_buf = (uint8_t*)malloc(GXP_BUF)) == NULL) return NULL;
    p = (GxGlProg*)calloc(1, sizeof *p);
    if (p == NULL) return NULL;
    p->clave = L->clave, p->forma = L->forma, p->pal = (uint8_t)pal, p->salida = (uint8_t)salida, p->somb = SOMB_VARIANTE(); /* T9.19 (B) */
    for (a = 0; a < NATR; a++) {
        p->loc[a] = -1;
        if (d.atrib & (1u << a)) p->loc[a] = (GLint)j, p->mask_loc |= 1u << j, j++;
    }
    /* la clave entera: la versión de vitaGL (MD5 de la libvitaGL.a enlazada) y las opciones del compilador, los dos textos y los atributos */
    /* RKO (11/12/26 11:00) — T9.19 (B): las opciones del compilador, de gxgl_vita_shark (con las de serie, la MISMA clave de antes: la caché de la consola sigue valiendo) */
    if (gxgl_vita_shark[0] == 2 && !gxgl_vita_shark[1] && !gxgl_vita_shark[2] && !gxgl_vita_shark[3])
        snprintf(ver, sizeof ver, "vitaGL md5 %s; shark SHARK_OPT_DEFAULT fastmath 0 fastprecision 0 fastint 0; gxgl CG 3", SCON4_VITAGL_MD5);
    else
        snprintf(ver, sizeof ver, "vitaGL md5 %s; shark opt %d fastmath %d fastprecision %d fastint %d; gxgl CG 3", SCON4_VITAGL_MD5, gxgl_vita_shark[0],
                 gxgl_vita_shark[1], gxgl_vita_shark[2], gxgl_vita_shark[3]);
    tro[0] = ver, tro[1] = g->txt[0], tro[2] = g->txt[1], tro[3] = (const char*)&d.atrib;
    lar[0] = (uint32_t)strlen(ver), lar[1] = (uint32_t)strlen(g->txt[0]), lar[2] = (uint32_t)strlen(g->txt[1]), lar[3] = (uint32_t)sizeof d.atrib;
    p->prog = glCreateProgram();
    if (gxgl_vita_gxp_dir) {
        uint64_t h = 0xcbf29ce484222325ull;
        unsigned k;
        uint32_t fmt = 0, nbin = 0;
        const uint8_t* bin = NULL;
        int rc;
        for (k = 0; k < 4u; k++) h = fnv64(h, tro[k], lar[k]);
        snprintf(ruta, sizeof ruta, "%s/%016llx.vglb", gxgl_vita_gxp_dir, (unsigned long long)h);
        rc = gxp_leer(ruta, tro, lar, &fmt, &bin, &nbin);
        if (rc == 0) {
            if (gxgl_vita_traza) { /* RKO (04/12/26 18:39) — T9.13b-2a (A) */
                char b[400];
                snprintf(b, sizeof b, "gxgl: glProgramBinary %s (formato 0x%X, %u bytes)", ruta, (unsigned)fmt, (unsigned)nbin);
                gxgl_vita_traza(b);
            }
            glProgramBinary(p->prog, (GLenum)fmt, bin, (GLsizei)nbin);
            glGetProgramiv(p->prog, GL_LINK_STATUS, &ok);
            if (ok) de_cache = 1, gxgl_vita.de_cache++;
            else gxgl_vita.cache_mal++, glDeleteProgram(p->prog), p->prog = glCreateProgram();
        } else if (rc != -1) {
            gxgl_vita.cache_mal++;
        }
    }
    if (!de_cache) {
        GLuint vs, fs;
        if (gxgl_vita_traza) { /* RKO (04/12/26 18:39) — T9.13b-2a (A) */
            char b[200];
            snprintf(b, sizeof b, "gxgl: compilar el programa %u (clave %016llx, paleta %u, salida %u; %u + %u bytes de CG)", g->n_prog,
                     (unsigned long long)L->clave, pal, salida, lar[1], lar[2]);
            gxgl_vita_traza(b);
        }
        if (!(vs = compilar(g, GL_CG_VERTEX_SHADER_EXT, g->txt[0])) || !(fs = compilar(g, GL_CG_FRAGMENT_SHADER_EXT, g->txt[1]))) {
            gxgl_vita.fallos++;
            glDeleteProgram(p->prog), free(p);
            return NULL;
        }
        glAttachShader(p->prog, vs), glAttachShader(p->prog, fs);
        for (a = 0; a < NATR; a++)
            if (p->loc[a] >= 0) glBindAttribLocation(p->prog, (GLuint)p->loc[a], ATR_NOM[a]);
        glLinkProgram(p->prog), glGetProgramiv(p->prog, GL_LINK_STATUS, &ok);
        if (!ok) {
            char log[2048];
            glGetProgramInfoLog(p->prog, sizeof log, NULL, log);
            if (!g->error) g->error = 3, snprintf(g->error_txt, sizeof g->error_txt, "no enlaza: %.200s", log);
            fprintf(stderr, "gxgl: no enlaza: %s\n", log);
            gxgl_vita.fallos++;
            glDeleteProgram(p->prog), free(p);
            return NULL;
        }
        { /* RKO (04/12/26 21:47) — T9.13b-2a (A): SIN HUECOS en las posiciones de los atributos. El volcado de la entrega 6 da los MISMOS vértices,
           * índices y uniformes que el PC (FNV iguales), y la diferencia con la autoprueba (que sale bien) es que libshacccg quita a_nrm cuando no se
           * usa y deja posiciones con hueco (a_pos@0 a_mpn@2): vitaGL arma mal los flujos con huecos. Se reenlaza con las que quedan, seguidas */
            GLint nueva[NATR];
            unsigned jj = 0;
            int hueco = 0;
            for (a = 0; a < NATR; a++) {
                nueva[a] = -1;
                if (p->loc[a] < 0) continue;
                if (glGetAttribLocation(p->prog, ATR_NOM[a]) < 0) continue;
                nueva[a] = (GLint)jj;
                if (p->loc[a] != (GLint)jj) hueco = 1;
                jj++;
            }
            if (hueco) {
                /* RKO (04/12/26 21:58) — T9.13b-2a (A): la entrega 7 reenlazaba el MISMO programa y la app se colgó en el primer dibujo: ahora un
                 * programa NUEVO con los mismos sombreadores ya compilados (enlazar no compila), las posiciones seguidas ANTES de su único enlace.
                 * El viejo no se borra (vitaGL podría soltar con él los sombreadores compartidos: unos bytes por programa) */
                const GLuint nuevo = glCreateProgram();
                if (gxgl_vita_traza) gxgl_vita_traza("gxgl: hueco en los atributos: programa nuevo con las posiciones seguidas");
                glAttachShader(nuevo, vs), glAttachShader(nuevo, fs);
                for (a = 0; a < NATR; a++)
                    if (nueva[a] >= 0) glBindAttribLocation(nuevo, (GLuint)nueva[a], ATR_NOM[a]);
                glLinkProgram(nuevo), glGetProgramiv(nuevo, GL_LINK_STATUS, &ok);
                p->prog = nuevo;
                gxgl_vita.reenlazados++;
                if (!ok) {
                    gxgl_vita.fallos++;
                    if (!g->error) g->error = 3, snprintf(g->error_txt, sizeof g->error_txt, "no reenlaza sin huecos");
                    glDeleteProgram(p->prog), free(p);
                    return NULL;
                }
                for (a = 0; a < NATR; a++) p->loc[a] = nueva[a]; /* los quitados, −1 */
            }
        }
        gxgl_vita.compilados++;
        if (gxgl_vita_gxp_dir) gxp_escribir(ruta, tro, lar, p->prog);
    }
    glUseProgram(p->prog);
    for (a = 0; a < NATR; a++) { /* RKO (04/12/26 20:52) — T9.13b-2a (A): ¿hizo caso vitaGL de glBindAttribLocation? (la geometría explota en la PSTV) */
        const GLint l = p->loc[a] >= 0 ? glGetAttribLocation(p->prog, ATR_NOM[a]) : -1;
        if (l != p->loc[a]) {
            gxgl_vita.atr_mal++;
            if (gxgl_vita_traza && gxgl_vita.atr_mal <= 40u) {
                char b[160];
                snprintf(b, sizeof b, "gxgl: programa %u: %s enlazado a %d y vitaGL dice %d", g->n_prog, ATR_NOM[a], (int)p->loc[a], (int)l);
                gxgl_vita_traza(b);
            }
        }
    }
    /* RKO (04/12/26 21:32) — T9.13b-2a (A): la posición de verdad tras enlazar (entrega 3: «a_nrm enlazado a 1 y vitaGL dice -1» en 20 de 22 programas:
     * libshacccg quita los atributos que el sombreador no usa, y un array activo sin atributo en el programa le descuadra a vitaGL los flujos de
     * vértices): solo se activan y apuntan los que el programa tiene */
    p->mask_loc = 0;
    for (a = 0; a < NATR; a++) {
        if (p->loc[a] < 0) continue;
        p->loc[a] = glGetAttribLocation(p->prog, ATR_NOM[a]);
        if (p->loc[a] >= 0) p->mask_loc |= 1u << p->loc[a];
    }
    p->u_f = glGetUniformLocation(p->prog, "u_f");
    p->u_v = glGetUniformLocation(p->prog, "u_v");
    p->u_pal = glGetUniformLocation(p->prog, "u_pal");
    p->u_proy = glGetUniformLocation(p->prog, "u_proy");
    p->u_id = glGetUniformLocation(p->prog, "u_id");
    p->u_zr = glGetUniformLocation(p->prog, "u_zr");
    p->u_lod = glGetUniformLocation(p->prog, "u_lod");
    for (a = 0; a < 8; a++) {
        char nom[16];
        GLint u;
        snprintf(nom, sizeof nom, "u_mapa%u", a);
        if (UOK(u = glGetUniformLocation(p->prog, nom))) glUniform1i(u, (GLint)a);
    }
    g->prog[g->n_prog++] = p;
    g->st.prog_nuevos++;
    gl_err(g, "programa (vita)");
    gxgl_vita.ns_prog += ahora_ns() - t0;
    return p;
}
#endif

static GxGlProg* programa(GxGl* g, const GxGlLote* L, unsigned pal, unsigned salida) {
    const uint64_t k = mezcla(L->clave ^ ((uint64_t)pal << 56) ^ ((uint64_t)salida << 48));
    uint32_t i;
    GxGlProg* p;
    GxSombOpc o;
    GxSombDisp d;
    GLuint vs, fs;
    GLint ok = 0;
    unsigned a, j = 0;
    (void)k;
    for (i = 0; i < g->n_prog; i++) { /* pocos (≈ 100 por partida): una búsqueda lineal por clave y luego la forma */
        p = g->prog[i];
        if (p->clave == L->clave && p->pal == pal && p->salida == salida && p->somb == SOMB_VARIANTE() && memcmp(&p->forma, &L->forma, sizeof p->forma) == 0)
            return p; /* T9.19 (B): + la variante */
    }
#ifdef __vita__
    return programa_vita(g, L, pal, salida); /* RKO (04/12/26 18:17) — T9.13b-2a (A) */
#endif
    memset(&o, 0, sizeof o);
    o.lenguaje = GXSOMB_GLSL, o.banco = 0, o.max_paleta = (uint16_t)(pal ? GXPAQ_PALETA_DEF : g->cfg.pal_peq), o.salida = (uint8_t)salida;
    if (gxsomb_texto(&L->forma, &o, GXSOMB_VERT, g->txt[0], TXT_MAX) >= (int)TXT_MAX ||
        gxsomb_texto(&L->forma, &o, GXSOMB_FRAG, g->txt[1], TXT_MAX) >= (int)TXT_MAX)
        return NULL;
    if (!(vs = compilar(g, GL_VERTEX_SHADER, g->txt[0]))) return NULL;
    if (!(fs = compilar(g, GL_FRAGMENT_SHADER, g->txt[1]))) return NULL;
    if (g->n_prog == g->cap_prog) {
        uint32_t c = g->cap_prog ? 2u * g->cap_prog : 64u;
        GxGlProg** nb = (GxGlProg**)realloc(g->prog, c * sizeof *nb);
        if (nb == NULL) return NULL;
        g->prog = nb, g->cap_prog = c;
    }
    p = (GxGlProg*)calloc(1, sizeof *p);
    if (p == NULL) return NULL;
    p->clave = L->clave, p->forma = L->forma, p->pal = (uint8_t)pal, p->salida = (uint8_t)salida, p->somb = SOMB_VARIANTE(); /* T9.19 (B) */
    p->prog = glCreateProgram();
    glAttachShader(p->prog, vs), glAttachShader(p->prog, fs);
    gxsomb_disposicion(&L->forma, &o, &d);
    for (a = 0; a < NATR; a++) {
        p->loc[a] = -1;
        if (d.atrib & (1u << a)) glBindAttribLocation(p->prog, j, ATR_NOM[a]), p->loc[a] = (GLint)j, p->mask_loc |= 1u << j, j++;
    }
    glLinkProgram(p->prog), glGetProgramiv(p->prog, GL_LINK_STATUS, &ok);
    glDeleteShader(vs), glDeleteShader(fs);
    if (!ok) {
        char log[2048];
        glGetProgramInfoLog(p->prog, sizeof log, NULL, log);
        if (!g->error) g->error = 3, snprintf(g->error_txt, sizeof g->error_txt, "no enlaza: %.200s", log);
        fprintf(stderr, "gxgl: no enlaza: %s\n", log);
        free(p);
        return NULL;
    }
    glUseProgram(p->prog);
    p->u_f = glGetUniformLocation(p->prog, "u_f");
    p->u_v = glGetUniformLocation(p->prog, "u_v");
    p->u_pal = glGetUniformLocation(p->prog, "u_pal");
    p->u_proy = glGetUniformLocation(p->prog, "u_proy");
    p->u_id = glGetUniformLocation(p->prog, "u_id");
    p->u_zr = glGetUniformLocation(p->prog, "u_zr");
    p->u_lod = glGetUniformLocation(p->prog, "u_lod");
    for (a = 0; a < 8; a++) {
        char nom[16];
        GLint u;
        snprintf(nom, sizeof nom, "u_mapa%u", a);
        if (UOK(u = glGetUniformLocation(p->prog, nom))) glUniform1i(u, (GLint)a); /* el mapa m en la unidad m */
    }
    g->prog[g->n_prog++] = p;
    g->st.prog_nuevos++;
    gl_err(g, "programa");
    return p;
}

/* ============================================================ LOS GANCHOS DE gxpaq ============================================================ */
static void cb_suceso(void* ud, GxEstado* es, const GxRegFile* r, const GxCmd* c, uint32_t lote_sig) {
    GxGl* g = (GxGl*)ud;
    Suceso* s;
    (void)es;
    if (g->n_sucesos == g->cap_sucesos) {
        uint32_t n = g->cap_sucesos ? 2u * g->cap_sucesos : 32u;
        void* nb = realloc(g->sucesos, n * sizeof(Suceso));
        if (nb == NULL) {
#ifdef GXGL_PARTIDO
            borrado_de(g)->err_cpu = 4; /* RKO (06/12/26 11:33) — T9.13c (A): una copia perdida por memoria = −100 del frame (se repite), no en silencio */
#endif
            return;
        }
        g->sucesos = nb, g->cap_sucesos = n;
    }
    s = (Suceso*)g->sucesos + g->n_sucesos++;
    s->lote_sig = lote_sig;
    gxestado_copia(r, c->valor, &s->c);
    s->bp40 = r->bp[0x40], s->bp41 = r->bp[0x41], s->bp43 = r->bp[0x43], s->bp4f = r->bp[0x4F], s->bp50 = r->bp[0x50], s->bp51 = r->bp[0x51];
    {
        unsigned k;
        for (k = 0; k < 12u; k++) s->bpc[k] = BPC[k] == 0x52u ? c->valor : r->bp[BPC[k]];
    }
    if (g->cfg.volcar_frame)
        fprintf(stderr, "gxgl: copia antes del lote %u: %u,%u %ux%u → %ux%u fmt %u fis %08X borra %u pantalla %u z %u\n", lote_sig, s->c.x, s->c.y,
                s->c.ancho, s->c.alto, s->c.dst_ancho, s->c.dst_alto, s->c.fmt, s->c.fis, (s->c.cpv >> 11) & 1u, s->c.pantalla, s->c.z);
    if (!s->c.pantalla) { /* destino de una copia a textura: los dibujos que lo muestreen, marcados (T9.11) */
        uint32_t i;
        for (i = 0; i < g->n_copias_dst && g->copias_dst[i] != s->c.fis; i++) {}
        if (i == g->n_copias_dst) g->copias_dst[g->n_copias_dst < 64u ? g->n_copias_dst++ : (g->frame + g->n_sucesos) % 64u] = s->c.fis;
    }
}

static void cb_lote(void* ud, GxEstado* es, const GxRegFile* r, uint32_t lote) {
    GxGl* g = (GxGl*)ud;
    const uint64_t t0 = ahora_ns();
    GxGlLote* L;
    const GxTevDesc* d;
    unsigned s, m;
#ifdef GXGL_PARTIDO
    if (borrado_de(g)->err_cpu) return; /* RKO (06/12/26 11:33) — T9.13c (A, B F1): tras un realloc fallido, ningún lote más (n_lotes = los descritos) */
#endif
    if (lote >= g->cap_lotes) {
        uint32_t n = lote + 256u;
        GxGlLote* nb = (GxGlLote*)realloc(g->lotes, n * sizeof *nb);
        if (nb == NULL) {
#ifdef GXGL_PARTIDO
            borrado_de(g)->err_cpu = 4; /* RKO (05/12/26 22:19) — T9.13b-2b (A, R B1): en el trabajador; gxgl_frame_gl lo pasa a g->error */
#else
            g->error = 4;
#endif
            return;
        }
        g->lotes = nb, g->cap_lotes = n;
    }
    g->n_lotes = lote + 1u;
    L = &g->lotes[lote];
    memset(L, 0, sizeof *L);
    /* RKO (03/12/26 01:34) — T9.11 (A): con escala y con el 16:9 (los valores de la clase del lote, como gxtrad); a escala 1 y en 4:3, lo de 10c */
    if (g->cfg.ancho169) {
        const unsigned cl = g->paq.lotes[lote].clase_ancho;
        uint32_t P[7], V[6], S[2];
        gxestado_ancho_proy(es, r, cl, P), gxestado_ancho_vp(es, r, cl, V), gxestado_ancho_sc(es, r, cl, &S[0], &S[1]);
        gxgl_traducir_esc(r, g->cfg.ancho, g->cfg.alto, g->cfg.esc_x, g->cfg.esc_y, P, V, S, &L->est);
    } else {
        gxgl_traducir_esc(r, g->cfg.ancho, g->cfg.alto, g->cfg.esc_x, g->cfg.esc_y, NULL, NULL, NULL, &L->est);
    }
    L->marcas = L->est.marcas;
    /* el TEV: describir, la memo de gxtev o la memo por lote de gxpaq (tev_cambia) */
    if (g->cfg.memo == 2 && g->desc != NULL && !g->paq.lotes[lote].tev_cambia) {
        d = g->desc;
        g->st.reutiliza++, g->st.tev_igual++;
    } else {
        int nueva = 1;
        if (g->cfg.memo >= 1) d = gxtev_describir_memo(&g->memo, r, &g->paq.banco, &nueva);
        else {
            static GxTevDesc dd;
            gxtev_describir(r, &g->paq.banco, &dd);
            d = &dd;
        }
        if (nueva) g->st.describe++;
        else g->st.reutiliza++;
        if (g->desc == NULL) g->desc = (GxTevDesc*)malloc(sizeof *g->desc);
        if (g->desc != NULL) memcpy(g->desc, d, sizeof *d), d = g->desc;
    }
    if (g->cfg.comprobar_memo) {
        static GxTevDesc dd;
        gxtev_describir(r, &g->paq.banco, &dd);
        if (memcmp(&dd, d, sizeof dd) != 0) g->st.memo_mal++;
    }
    L->forma = d->forma;
    L->clave = gxtev_clave(d);
    if (g->cfg.volcar_frame && g->cfg.volcar_lote == (int32_t)lote) {
        static char txt[16384];
        gxtev_texto(d, txt, sizeof txt);
        fprintf(stderr, "gxgl: lote %u (frame %u):\n%s", lote, g->frame, txt);
    }
    if (d->marcas || d->ind_etapas || d->n_ind) L->marcas |= GXGL_M_IND;
    { /* ¿lee el sombreador un color de vértice que el VCD no trae? (gxpaq ya puso el formato del lote) */
        GxSombDisp ds;
        const unsigned hay = g->paq.lotes[lote].fmt.hay_clr;
        gxsomb_disposicion(&d->forma, NULL, &ds);
        if (((ds.atrib & GXSOMB_A_CLR0) && !(hay & 1u)) || ((ds.atrib & GXSOMB_A_CLR1) && !(hay & 2u))) L->marcas |= GXGL_M_CLR_AUSENTE;
    }
    gxsomb_unif_frag(&d->val, L->uf);
    L->nv = gxsomb_unif_vert(&d->forma, &d->val, L->uv);
    /* las texturas, con la TLUT de este momento */
    for (s = 0; s < d->forma.n_etapas && s < GXTEV_NETAPAS; s++)
        if (d->forma.etapa[s].tex) L->mapas |= (uint8_t)(1u << d->forma.etapa[s].texmap);
    for (m = 0; m < 8; m++) {
        const GxTexVita* t;
        uint32_t b, i;
        if (!(L->mapas & (1u << m))) continue;
        b = gxestado_bp_mapa(m);
        L->mode0[m] = r->bp[b], L->mode1[m] = r->bp[b + 4];
        L->tex_fis[m] = (r->bp[b + 0x14] & 0x1FFFFFu) << 5, L->tex_fmt[m] = (r->bp[b + 8] >> 20) & 0xFu;
        L->tex_w[m] = (r->bp[b + 8] & 0x3FFu) + 1u, L->tex_h[m] = ((r->bp[b + 8] >> 10) & 0x3FFu) + 1u;
        for (i = 0; i < g->n_copias_dst && g->copias_dst[i] != L->tex_fis[m]; i++) {}
        if (i < g->n_copias_dst) L->marcas |= GXGL_M_COPIA;
        /* RKO (03/12/26 01:34) — T9.11 (A): con cfg.copias, también una copia hecha en otro frame (la lista de 64 se recicla); se resuelve al dibujar */
        if (g->cfg.copias && (i < g->n_copias_dst || buscar_ctex(g, L->tex_fis[m]) != NULL))
            L->marcas |= GXGL_M_COPIA, L->copia_mapas |= (uint8_t)(1u << m);
        if (i < g->n_copias_dst && g->cfg.copia_blanca && g->tex_blanca) { /* diagnóstico */
            L->tex[m] = g->tex_blanca, L->niv[m] = 1;
            continue;
        }
#ifdef __vita__
        {
            const uint64_t tt = ahora_ns(); /* RKO (04/12/26 18:17) — T9.13b-2a (A): el µs de gxtex (us_tex del pase R) */
            t = gxtex_mapa(&g->tex, es, r, m);
            gxgl_vita.ns_tex += ahora_ns() - tt;
        }
#else
        t = gxtex_mapa(&g->tex, es, r, m);
#endif
        if (t == NULL) {
            L->marcas |= GXGL_M_SIN_TEX;
            continue;
        }
        L->tex[m] = (GLuint)(uintptr_t)t->gpu;
        L->niv[m] = t->niveles; /* > 1: la cadena está entera en GL (subir_completando) */
        if (t->niveles > 1 && !mips_completos(t)) L->marcas |= GXGL_M_MIPS_CORTOS;
    }
    g->st.ns_lotes += ahora_ns() - t0;
}

/* ============================================================ API ============================================================ */
#ifdef GXGL_SS
/* RKO (06/12/26 10:46) — T9.13c (A): el supermuestreo pedido (cfg.ss; en el PC con la macro, o la variable GXGL_SS) con su control de memoria (gxgl.h) */
static void ss_preparar(GxGl* g) {
    unsigned k = g->cfg.ss;
#ifndef __vita__
    if (k == 0u) {
        const char* e = getenv("GXGL_SS");
        if (e != NULL) k = (unsigned)atoi(e);
    }
#endif
    g->ss = 1u, g->ss_ancho = g->cfg.ancho, g->ss_alto = g->cfg.alto, g->ss_aviso[0] = 0;
    if (k <= 1u) return;
    if (k > 4u) {
        snprintf(g->ss_aviso, sizeof g->ss_aviso, "ss=%u no existe (2; 3-4 solo si caben): ss=1", k);
        return;
    }
#ifdef __vita__
    {
        const uint64_t nec = (uint64_t)g->cfg.ancho * g->cfg.alto * k * k * 8u, res = (uint64_t)GXGL_SS_RESERVA_KIB * 1024u;
        const uint64_t libre = (uint64_t)vglMemFree(VGL_MEM_VRAM);
        if (nec + res > libre) {
            snprintf(g->ss_aviso, sizeof g->ss_aviso, "ss=%u no cabe: el EFB a %ux%u pide %u KiB y la VRAM libre es %u KiB (reserva %u): ss=1", k, g->cfg.ancho * k,
                     g->cfg.alto * k, (unsigned)(nec / 1024u), (unsigned)(libre / 1024u), GXGL_SS_RESERVA_KIB);
            return;
        }
    }
    if (k > 2u) { /* RKO (06/12/26 15:20) — T9.13c (orq, decisión del usuario 06/12/26): en la Vita ss=3/4 se RECHAZAN siempre (como en el PC). El control de
                   * memoria de 11:49 (montón para la lectura + FBO de prueba a K×) daba por buena K = 4 y el frame salía negro (la PSTV, entrega 5 L11: el FBO de
                   * prueba se libera en diferido y gxgl_leer da −1); si en T9.19 interesa un ss mayor, se estudia allí */
        snprintf(g->ss_aviso, sizeof g->ss_aviso, "ss=%u no se admite en la Vita (solo 1 o 2): ss=1", k);
        return;
    }
#else
    if (k > 2u) { /* en el PC no hay control de memoria: 3-4 rechazados (gxgl.h) */
        snprintf(g->ss_aviso, sizeof g->ss_aviso, "ss=%u sin control de memoria en el PC: ss=1", k);
        return;
    }
#endif
    g->ss = k;
    g->cfg.ancho *= k, g->cfg.alto *= k, g->cfg.esc_x *= (float)k, g->cfg.esc_y *= (float)k;
}
#endif

int gxgl_iniciar(GxGl* g, const GxGlCfg* cfg, GxEstado* es) {
    GxPaqConfig pc;
    GxTexCacheCfg tc;
    memset(g, 0, sizeof *g);
    if (cfg) g->cfg = *cfg;
    if (!g->cfg.ancho) g->cfg.ancho = 640;
    if (!g->cfg.alto) g->cfg.alto = 528;
    if (!(g->cfg.esc_x > 0.0f)) g->cfg.esc_x = 1.0f; /* RKO (03/12/26 01:34) — T9.11 (A) */
    if (!(g->cfg.esc_y > 0.0f)) g->cfg.esc_y = 1.0f;
#ifdef GXGL_SS
    ss_preparar(g); /* RKO (06/12/26 10:46) — T9.13c (A): de aquí en adelante g->cfg tiene el tamaño INTERNO (×ss) */
#endif
    g->es = es;
    memset(&pc, 0, sizeof pc);
    pc.max_paleta = GXPAQ_PALETA_DEF, pc.cache_kb = GXPAQ_CACHE_KB_DEF, pc.cache_dl = 1, pc.hash_dec = 0;
    pc.cb_lote = cb_lote, pc.cb_suceso = cb_suceso, pc.ud = g;
    gxpaq_iniciar(&g->paq, &pc);
    memset(&tc, 0, sizeof tc);
    if (!g->cfg.sin_gl) tc.cb_subir = subir, tc.cb_liberar = liberar;
    tc.ud = g;
    tc.ver_modo = GXTEX_VER_DEF; /* RKO (04/12/26 11:19) — T9.13a (B): el defecto de gxtex según la plataforma (fuera de la Vita, la memo exacta en el dibujo:
                                  * gxgl no llama a gxtex_cache_validar) */
    gxtex_cache_iniciar(&g->tex, &tc);
    gxtev_memo_iniciar(&g->memo);
    g->txt[0] = (char*)malloc(TXT_MAX), g->txt[1] = (char*)malloc(TXT_MAX);
    if (!g->txt[0] || !g->txt[1]) return -1;
    if (g->cfg.sin_gl) return 0;
#ifdef GXGL_PARTIDO
    g_gxgl_vivos++;
    reserva_llenar(); /* RKO (05/12/26 21:16) — T9.13b-2b (A): la reserva de nombres (gxgl.h), en el hilo del contexto */
#endif
    glGenFramebuffers(1, &g->fbo), glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
    /* RKO (03/12/26 01:34) — T9.11 (A): el color del EFB, una TEXTURA RGBA8 (la lee el sombreador de copia; antes un renderbuffer RGBA8: mismos bytes) */
    glGenTextures(1, &g->efb_tex), glBindTexture(GL_TEXTURE_2D, g->efb_tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, (GLsizei)g->cfg.ancho, (GLsizei)g->cfg.alto, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g->efb_tex, 0);
    if (g->efb_tex < g_tp_n) g_tp[g->efb_tex].mode0 = 0xFFFFFFFFu;
    if (g->cfg.z_legible && !g->cfg.z_aurora) {
        /* Z legible: textura de profundidad y plantilla de 24 + 8 bits (GL_OES_depth_texture + GL_OES_packed_depth_stencil: los 24 bits de GX, como el
         * renderbuffer DEPTH_COMPONENT24). En la Vita (T9.13) GXM lee la Z de memoria (sceGxmDepthStencilSurface en memoria visible) */
        glGenTextures(1, &g->z_tex), glBindTexture(GL_TEXTURE_2D, g->z_tex);
        if (getenv("GXGL_ZTEX_PRUEBA")) /* RKO (03/12/26 01:50) — T9.11 (A): diagnóstico de la precisión al leer la Z (DEPTH_COMPONENT + UNSIGNED_INT) */
            glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, (GLsizei)g->cfg.ancho, (GLsizei)g->cfg.alto, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, NULL);
        else
            glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_STENCIL_OES, (GLsizei)g->cfg.ancho, (GLsizei)g->cfg.alto, 0, GL_DEPTH_STENCIL_OES,
                         GL_UNSIGNED_INT_24_8_OES, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, g->z_tex, 0);
        if (!getenv("GXGL_ZTEX_PRUEBA")) glFramebufferTexture2D(GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, GL_TEXTURE_2D, g->z_tex, 0);
        if (g->z_tex < g_tp_n) g_tp[g->z_tex].mode0 = 0xFFFFFFFFu;
    } else {
        glGenRenderbuffers(1, &g->rb_z), glBindRenderbuffer(GL_RENDERBUFFER, g->rb_z);
#ifdef __vita__
        if (gxgl_vita_z16) /* RKO (11/12/26 11:37) — T9.19 (B): la Z del EFB de 16 bits (diagnóstico: la mitad de memoria que mover en cada cambio de escena de GXM) */
            glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, (GLsizei)g->cfg.ancho, (GLsizei)g->cfg.alto);
        else
#endif
        glRenderbufferStorage(GL_RENDERBUFFER, g->cfg.z_aurora ? 0x8CACu /* GL_DEPTH_COMPONENT32F de ES3 */ : GL_DEPTH_COMPONENT24_OES,
                              (GLsizei)g->cfg.ancho, (GLsizei)g->cfg.alto);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, g->rb_z);
    }
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) return -2;
    glViewport(0, 0, VPW(g->cfg.ancho), (GLsizei)g->cfg.alto);
    if (g->cfg.copia_blanca) {
        static const uint8_t blanco[4] = {255, 255, 255, 255};
        glGenTextures(1, &g->tex_blanca), glBindTexture(GL_TEXTURE_2D, g->tex_blanca);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, blanco);
    }
    glFrontFace(GL_CW); /* gxgl.h, CONVENCIONES */
#ifdef GL_DITHER /* RKO (03/12/26 01:42) — T9.11 (A): vitaGL.h no lo declara (gxgl.c ya compila con arm-vita-eabi-gcc: T9.13) */
    glDisable(GL_DITHER);
#endif
    glEnable(GL_SCISSOR_TEST);
    gl_err(g, "iniciar");
    return g->error ? -3 : 0;
}

#ifdef __vita__
/* RKO (05/12/26 21:08) — T9.13b-2b (B, pedido a A en AVISOS): LA PREPARACIÓN DE LOS CG (gxgl.h, «compilar al instalar»): el programa de (forma, clave, paleta,
 * salida) por el MISMO camino que el de un lote (programa → programa_vita: mismo texto de gxsomb, misma clave entera, misma caché GXP), sin dibujar */
int gxgl_vita_preparar(GxGl* g, const GxTevForma* forma, uint64_t clave, unsigned pal, unsigned salida) {
    static GxGlLote L; /* solo forma y clave cuentan (programa); estático: ≈ 2 KiB fuera de la pila */
    const uint32_t n0 = g->n_prog, dc0 = gxgl_vita.de_cache, cp0 = gxgl_vita.compilados, ce0 = gxgl_vita.cache_escritos;
    if (gxgl_vita_gxp_dir == NULL) return -1;
    memset(&L, 0, sizeof L);
    L.forma = *forma, L.clave = clave;
    if (programa(g, &L, pal ? 1u : 0u, salida) == NULL) return -2;
    if (g->n_prog == n0) return 2;            /* ya vivo en este GxGl */
    if (gxgl_vita.de_cache != dc0) return 0;  /* estaba en la caché (clave entera igual) */
    if (gxgl_vita.compilados != cp0 && gxgl_vita.cache_escritos != ce0) return 1; /* compilado y escrito */
    return -3;                                /* compilado pero sin escribir */
}
#endif

#ifdef __vita__
/* RKO (04/12/26 22:02) — T9.13b-2a (A): AUTOPRUEBA CON LOS PROGRAMAS DE VERDAD (gxgl.h). Cada programa de gxgl (el CG de gxsomb tal cual, ya enlazado)
 * pinta un cuadrado de posición conocida ([-0.5, 0.5]² en el espacio de recorte) con u_proy y u_pal = identidad, a_pos float3 de paso 12, a_mpn
 * u8 a 0 (y a_mtg0 u8×2 del mismo búfer, paso 3) y el resto de atributos constantes a 0, sin profundidad ni mezcla, sobre un borrado de color raro: cuenta los píxeles cambiados dentro y
 * fuera del cuadrado. Bien = casi todo el centro cambiado y nada fuera (si el color del TEV coincide con el del borrado, sale «centro 0»: dudoso) */
void gxgl_vita_prueba_progs(GxGl* g, FILE* txt) {
    const uint32_t W = g->cfg.ancho, H = g->cfg.alto;
    static const float q[4][3] = {{-0.5f, -0.5f, 0.0f}, {0.5f, -0.5f, 0.0f}, {-0.5f, 0.5f, 0.0f}, {0.5f, 0.5f, 0.0f}};
    static const uint8_t m0[4][4] = {{0}}; /* las matrices: paso 3 (a_mpn en +0, a_mtg0 en +1 del mismo búfer, como lote 5 de vscom) */
    static const uint16_t ix[6] = {0, 1, 2, 2, 1, 3};
    static float id[12u * 96u];
    static const float proy[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    uint8_t* b = (uint8_t*)malloc((size_t)W * H * 4u);
    uint32_t i, x, y;
    unsigned a;
    if (b == NULL) return;
    for (i = 0; i < 96u; i++) {
        float* r = id + 12u * i;
        memset(r, 0, 12u * sizeof(float));
        r[0] = r[5] = r[10] = 1.0f;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
    glViewport(0, 0, (GLsizei)W, (GLsizei)H);
    glDisable(GL_SCISSOR_TEST), glDisable(GL_DEPTH_TEST), glDisable(GL_BLEND), glDisable(GL_CULL_FACE), glDisable(GL_STENCIL_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    for (a = 0; a < 32u; a++) glDisableVertexAttribArray(a);
    for (i = 0; i < g->n_prog; i++) {
        const GxGlProg* p = g->prog[i];
        uint32_t dentro = 0, fuera = 0, nd = 0, nf = 0;
        glUseProgram(p->prog);
        if (UOK(p->u_proy)) (glUniform4fv)(p->u_proy, 4, proy);
        if (UOK(p->u_pal)) (glUniform4fv)(p->u_pal, (GLsizei)(3u * (p->pal ? (unsigned)GXPAQ_PALETA_DEF : (unsigned)g->cfg.pal_peq)), id);
        for (a = 0; a < NATR; a++) {
            const GLint l = p->loc[a];
            if (l < 0) continue;
            if (a == 0) glEnableVertexAttribArray((GLuint)l), (glVertexAttribPointer)((GLuint)l, 3, GL_FLOAT, GL_FALSE, 12, q);
            else if (a == 14) glEnableVertexAttribArray((GLuint)l), (glVertexAttribPointer)((GLuint)l, 1, GL_UNSIGNED_BYTE, GL_FALSE, 3, m0); /* como gxgl: */
            else if (a == 15) glEnableVertexAttribArray((GLuint)l), (glVertexAttribPointer)((GLuint)l, 2, GL_UNSIGNED_BYTE, GL_FALSE, 3, &m0[0][1]); /* paso 3, +1 */
            else glDisableVertexAttribArray((GLuint)l), glVertexAttrib4f((GLuint)l, 0.0f, 0.0f, 0.0f, 1.0f);
        }
        glClearColor(0.2f, 0.4f, 0.6f, 1.0f), glClear(GL_COLOR_BUFFER_BIT);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, ix);
        vglSwapBuffers(GL_FALSE), glFinish();
        (glReadPixels)(0, 0, (GLsizei)W, (GLsizei)H, GL_RGBA, GL_UNSIGNED_BYTE, b);
        for (y = 0; y < H; y++)
            for (x = 0; x < W; x++) {
                const uint8_t* px = b + ((size_t)y * W + x) * 4u;
                const int cambia = !(px[0] >= 50 && px[0] <= 52 && px[1] >= 101 && px[1] <= 103 && px[2] >= 152 && px[2] <= 154);
                const int in = x >= W / 4u + 2u && x < 3u * W / 4u - 2u && y >= H / 4u + 2u && y < 3u * H / 4u - 2u;
                const int out = x < W / 4u - 2u || x >= 3u * W / 4u + 2u || y < H / 4u - 2u || y >= 3u * H / 4u + 2u;
                if (in) nd++, dentro += (uint32_t)cambia;
                else if (out) nf++, fuera += (uint32_t)cambia;
            }
        fprintf(txt, "programa real %u (paleta %u, salida %u; atributos", i, p->pal, p->salida);
        for (a = 0; a < NATR; a++)
            if (p->loc[a] >= 0) fprintf(txt, " %s@%d", ATR_NOM[a], (int)p->loc[a]);
        fprintf(txt, "): centro cambiado %u/%u, fuera cambiado %u/%u; glGetError 0x%04x → %s\n", dentro, nd, fuera, nf, (unsigned)glGetError(),
                fuera > nf / 100u ? "MAL (pinta fuera)" : dentro * 10u < nd * 9u ? (dentro == 0 ? "dudoso (centro sin cambiar)" : "MAL (centro a medias)") : "BIEN");
        for (a = 0; a < 32u; a++) glDisableVertexAttribArray(a);
    }
    glUseProgram(0);
    free(b);
}
#endif

void gxgl_cerrar(GxGl* g) {
    uint32_t i;
    gxtex_cache_cerrar(&g->tex);
#ifdef GXGL_PARTIDO
    if (!g->cfg.sin_gl) cola_vaciar(); /* RKO (05/12/26 21:16) — T9.13b-2b (A): los borrados que acaba de encolar gxtex_cache_cerrar (sus subidas pendientes, anuladas) */
    borrado_de(g)->g = NULL;
    if (!g->cfg.sin_gl && g_gxgl_vivos > 0u && --g_gxgl_vivos == 0u && g_nreserva) /* RKO (05/12/26 21:56) — T9.13b-2b (A) */
        glDeleteTextures((GLsizei)g_nreserva, g_reserva), g_nreserva = 0;
#endif
    gxpaq_cerrar(&g->paq);
    for (i = 0; i < g->n_prog; i++) {
        if (!g->cfg.sin_gl) glDeleteProgram(g->prog[i]->prog);
        free(g->prog[i]);
    }
    if (!g->cfg.sin_gl && g->fbo) glDeleteFramebuffers(1, &g->fbo), glDeleteRenderbuffers(1, &g->rb_color), glDeleteRenderbuffers(1, &g->rb_z);
    if (!g->cfg.sin_gl) { /* RKO (03/12/26 01:34) — T9.11 (A) */
        CopiaTex* ct = (CopiaTex*)g->ctex;
        CopiaProg* cp = (CopiaProg*)g->cprog;
        for (i = 0; i < g->n_ctex; i++) glDeleteFramebuffers(1, &ct[i].fbo), glDeleteTextures(1, &ct[i].tex);
        for (i = 0; i < g->n_cprog; i++) glDeleteProgram(cp[i].prog);
        if (g->efb_tex) glDeleteTextures(1, &g->efb_tex);
        if (g->z_tex) glDeleteTextures(1, &g->z_tex);
        if (g->xfb_fbo) glDeleteFramebuffers(1, &g->xfb_fbo), glDeleteTextures(1, &g->xfb_tex);
        if (g->pant_fbo) glDeleteFramebuffers(1, &g->pant_fbo), glDeleteTextures(1, &g->pant_tex);
        if (g->pz_fbo) glDeleteFramebuffers(1, &g->pz_fbo), glDeleteTextures(1, &g->pz_tex);
    }
    free(g->ctex), free(g->cprog);
    free(g->prog), free(g->lotes), free(g->desc), free(g->sucesos), free(g->txt[0]), free(g->txt[1]);
    memset(g, 0, sizeof *g);
}

/* el estado aplicado (para no repetir llamadas) */
typedef struct Aplicado {
    int valido;
    GxGlEstado e;
    GxGlProg* p;
    uint32_t atr_on;
    GLuint tex[8];
} Aplicado;

/* RKO (11/12/26 12:35) — T9.19 (B2): borrar_h = borrar en un destino de `alto` filas (el EFB o el FBO de las pasadas aparte); borrar = la de siempre */
static void borrar_h(GxGl* g, int alto, int x, int y, int w, int h, int color, int alfa, int z, uint32_t bp4f, uint32_t bp50, uint32_t bp51, int con_alfa);
static void borrar(GxGl* g, int x, int y, int w, int h, int color, int alfa, int z, uint32_t bp4f, uint32_t bp50, uint32_t bp51, int con_alfa) {
    borrar_h(g, (int)g->cfg.alto, x, y, w, h, color, alfa, z, bp4f, bp50, bp51, con_alfa);
}
static void borrar_h(GxGl* g, int alto, int x, int y, int w, int h, int color, int alfa, int z, uint32_t bp4f, uint32_t bp50, uint32_t bp51, int con_alfa) {
    GLbitfield b = 0;
    if (!color && !alfa && !z) return;
    glScissor(x, (GLint)alto - y - h, w, h);
    glColorMask(color, color, color, alfa);
    glDepthMask(z ? GL_TRUE : GL_FALSE);
    if (g->cfg.ids == 2) /* el render de la Z: el color de borrado es la z de borrado */
        glClearColor((float)((bp51 >> 16) & 0xFFu) / 255.0f, (float)((bp51 >> 8) & 0xFFu) / 255.0f, (float)(bp51 & 0xFFu) / 255.0f, 1.0f);
    else
        glClearColor((float)(bp4f & 0xFFu) / 255.0f, (float)((bp50 >> 8) & 0xFFu) / 255.0f, (float)(bp50 & 0xFFu) / 255.0f,
                     con_alfa ? (float)((bp4f >> 8) & 0xFFu) / 255.0f : 1.0f);
    glClearDepthf((float)(g->cfg.z_aurora ? 1.0 - (double)(bp51 & 0xFFFFFFu) / 16777215.0 : (double)(bp51 & 0xFFFFFFu) / 16777215.0));
    if (color || alfa) b |= GL_COLOR_BUFFER_BIT;
    if (z) b |= GL_DEPTH_BUFFER_BIT;
    glClear(b);
}

static void aplicar_estado(const GxGlEstado* e0, Aplicado* A, uint32_t* cambios, int z_inv) {
    GxGlEstado ei;
    const GxGlEstado* e = e0;
    const GxGlEstado* o = A->valido ? &A->e : NULL;
    int c = 0;
    if (z_inv) { /* diagnóstico z_aurora: z de ventana = 1 − z, funciones al revés */
        static const uint8_t INV[8] = {0, 4, 2, 6, 1, 5, 3, 7};
        ei = *e0;
        ei.z_cerca = 1.0f - e0->z_cerca, ei.z_lejos = 1.0f - e0->z_lejos;
        ei.z_func = GXGL_NEVER + INV[(e0->z_func - GXGL_NEVER) & 7u];
        e = &ei;
    }
    if (!o || o->blend != e->blend) c = 1, e->blend ? glEnable(GL_BLEND) : glDisable(GL_BLEND);
    if (e->blend && (!o || !o->blend || o->eq_rgb != e->eq_rgb || o->eq_a != e->eq_a || o->src_rgb != e->src_rgb || o->dst_rgb != e->dst_rgb ||
                     o->src_a != e->src_a || o->dst_a != e->dst_a)) {
        c = 1;
        glBlendEquationSeparate(e->eq_rgb, e->eq_a);
        glBlendFuncSeparate(e->src_rgb, e->dst_rgb, e->src_a, e->dst_a);
    }
    if (!o || memcmp(o->mask, e->mask, 4) != 0) c = 1, glColorMask(e->mask[0], e->mask[1], e->mask[2], e->mask[3]);
    if (!o || o->z_test != e->z_test) c = 1, e->z_test ? glEnable(GL_DEPTH_TEST) : glDisable(GL_DEPTH_TEST);
    if (!o || o->z_func != e->z_func) c = 1, glDepthFunc(e->z_func);
    if (!o || o->z_escribe != e->z_escribe) c = 1, glDepthMask(e->z_escribe ? GL_TRUE : GL_FALSE);
    if (!o || o->z_cerca != e->z_cerca || o->z_lejos != e->z_lejos) c = 1, glDepthRangef(e->z_cerca, e->z_lejos);
    if (!o || o->cull != e->cull) c = 1, e->cull ? glEnable(GL_CULL_FACE) : glDisable(GL_CULL_FACE);
    if (!o || o->cara != e->cara) c = 1, glCullFace(e->cara);
    if (!o || o->sc_x != e->sc_x || o->sc_y != e->sc_y || o->sc_w != e->sc_w || o->sc_h != e->sc_h) c = 1, glScissor(e->sc_x, e->sc_y, e->sc_w, e->sc_h);
    A->e = *e, A->valido = 1;
    if (c) (*cambios)++;
}

/* RKO (11/12/26 13:32) — T9.19 (B2): UN VBO Y UN IBO POR FRAME (gxgl.h, gxgl_vbo_frame). Las fases de la v6 (960, 190 lotes): «atributos+VBO» 9,5 ms
 * y «paleta+IBO» 3,9 de los ≈ 22 de CPU de gxgl_frame_gl, con DOS glBufferData por lote (vértices y matrices) y uno del IBO: ≈ 570 reservas de
 * vitaGL por frame. Con esto, antes del bucle se juntan los vértices, las matrices y los índices de TODOS los lotes en un búfer de la CPU y van
 * en dos glBufferData; cada lote usa su desplazamiento. Mismos bytes, mismos dibujos */
int gxgl_vbo_frame;
uint32_t gxgl_vbo_frame_frames, gxgl_vbo_frame_kib;
static struct {
    GLuint vb, ib;
    uint32_t *ov, *om, *oi, cap; /* desplazamientos por lote: vértices, matrices (en vb) e índices (en ib); UINT32_MAX = sin datos */
    uint8_t* tmp;                /* el búfer de la CPU donde se juntan */
    uint32_t cap_tmp;
    int activo;
    uint32_t cv, cm, ci;         /* los del lote en curso */
} s_vf;
#define VF_ALIN(x) (((x) + 15u) & ~15u)
static int vf_crecer(uint32_t nec) {
    if (nec <= s_vf.cap_tmp) return 0;
    {
        uint8_t* nb = (uint8_t*)realloc(s_vf.tmp, nec + (nec >> 2));
        if (nb == NULL) return -1;
        s_vf.tmp = nb, s_vf.cap_tmp = nec + (nec >> 2);
    }
    return 0;
}
static void vf_preparar(GxGl* g) {
    const uint32_t n = g->paq.n_lotes;
    uint32_t i, tv = 0, ti = 0;
    s_vf.activo = 0;
    if (!n) return;
    if (n > s_vf.cap) {
        uint32_t* a = (uint32_t*)realloc(s_vf.ov, (size_t)(n + 64u) * 3u * sizeof(uint32_t));
        if (a == NULL) return;
        s_vf.ov = a, s_vf.om = a + n + 64u, s_vf.oi = a + 2u * (n + 64u), s_vf.cap = n + 64u;
    }
    for (i = 0; i < n; i++) {
        const GxPaqLote* PL = &g->paq.lotes[i];
        s_vf.ov[i] = s_vf.om[i] = s_vf.oi[i] = UINT32_MAX;
        if (!PL->n_vtx || !PL->n_idx) continue;
        s_vf.ov[i] = tv, tv += VF_ALIN(PL->n_vtx * PL->fmt.tam);
        if (PL->mtx) s_vf.om[i] = tv, tv += VF_ALIN(PL->n_vtx * PL->fmt.nmtx);
        s_vf.oi[i] = ti, ti += VF_ALIN(PL->n_idx * 2u);
    }
    if (!tv || !ti || vf_crecer(tv > ti ? tv : ti) != 0) return;
    if (!s_vf.vb) glGenBuffers(1, &s_vf.vb), glGenBuffers(1, &s_vf.ib);
    for (i = 0; i < n; i++) {
        const GxPaqLote* PL = &g->paq.lotes[i];
        if (s_vf.ov[i] == UINT32_MAX) continue;
        memcpy(s_vf.tmp + s_vf.ov[i], PL->vtx, (size_t)PL->n_vtx * PL->fmt.tam);
        if (s_vf.om[i] != UINT32_MAX) memcpy(s_vf.tmp + s_vf.om[i], PL->mtx, (size_t)PL->n_vtx * PL->fmt.nmtx);
    }
    glBindBuffer(GL_ARRAY_BUFFER, s_vf.vb), glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)tv, s_vf.tmp, GL_STREAM_DRAW), glBindBuffer(GL_ARRAY_BUFFER, 0);
    for (i = 0; i < n; i++) {
        const GxPaqLote* PL = &g->paq.lotes[i];
        if (s_vf.oi[i] != UINT32_MAX) memcpy(s_vf.tmp + s_vf.oi[i], PL->idx, (size_t)PL->n_idx * 2u);
    }
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, s_vf.ib), glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)ti, s_vf.tmp, GL_STREAM_DRAW),
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    s_vf.activo = 1;
    gxgl_vbo_frame_frames++, gxgl_vbo_frame_kib = (tv + ti + 1023u) / 1024u;
}
/* el índice k del lote en curso: con el VBO por frame, desplazamiento en el IBO del frame; si no, lo de siempre */
#define GXGL_IDX_VF(PL, k) (s_vf.activo ? (const void*)(uintptr_t)(s_vf.ci + (uint32_t)(k) * 2u) : (const void*)GXGL_IDX(PL, k))

static int atributos(const GxGlProg* p, const GxPaqLote* PL, Aplicado* A, int blanco) {
    const GxPaqFormato* f = &PL->fmt;
    const uint8_t* v = PL->vtx;
    unsigned a;
    uint32_t on = 0;
    int ausente = 0;
#ifdef __vita__
    static GLuint vb[2]; /* RKO (04/12/26 22:06) — T9.13b-2a (A): gxgl_vita_modo bit 1: los vértices y las matrices del lote en VBO (vitaGL los copia) */
    if ((gxgl_vita_modo & 1u) && !s_vf.activo) { /* T9.19 (B2): con el VBO por frame, ya están */
        if (!vb[0]) glGenBuffers(2, vb);
        if (PL->n_vtx) glBindBuffer(GL_ARRAY_BUFFER, vb[0]), glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)PL->n_vtx * f->tam, PL->vtx, GL_STREAM_DRAW); /* 22:24: nunca 0 bytes */
        if (PL->n_vtx && PL->mtx) glBindBuffer(GL_ARRAY_BUFFER, vb[1]), glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)PL->n_vtx * f->nmtx, PL->mtx, GL_STREAM_DRAW);
    }
#endif
    for (a = 0; a < NATR; a++) {
        const GLint l = p->loc[a];
        GLint n = 0;
        GLenum tipo = GL_FLOAT;
        GLboolean norm = GL_FALSE;
        const uint8_t* ptr = NULL;
        GLsizei paso = f->tam;
        if (l < 0) continue;
        switch (a) {
        case 0: n = f->npos, ptr = v + f->d_pos; break;
        case 1: if (f->nnrm) n = 3, ptr = v + f->d_nrm; break;
        case 2: if (f->nnrm == 9) n = 3, ptr = v + f->d_nrm + 12; break;
        case 3: if (f->nnrm == 9) n = 3, ptr = v + f->d_nrm + 24; break;
        case 4: case 5:
            if (f->hay_clr & (1u << (a - 4))) n = 4, ptr = v + f->d_clr[a - 4], tipo = GL_UNSIGNED_BYTE, norm = GL_TRUE;
            break;
        case 14: n = f->nnrm ? 2 : 1, ptr = PL->mtx, tipo = GL_UNSIGNED_BYTE, paso = f->nmtx; break;
        case 15: if (f->ntexgen) n = f->ntexgen < 4 ? f->ntexgen : 4, ptr = PL->mtx + f->m_tex, tipo = GL_UNSIGNED_BYTE, paso = f->nmtx; break;
        case 16: if (f->ntexgen > 4) n = f->ntexgen - 4, ptr = PL->mtx + f->m_tex + 4, tipo = GL_UNSIGNED_BYTE, paso = f->nmtx; break;
        default: if (f->ntex[a - 6]) n = f->ntex[a - 6], ptr = v + f->d_tex[a - 6]; break;
        }
        if (n > 0) {
            if (s_vf.activo) { /* RKO (11/12/26 13:32) — T9.19 (B2): el VBO del frame, con el desplazamiento del lote */
                const int de_mtx = a >= 14u;
                glBindBuffer(GL_ARRAY_BUFFER, s_vf.vb);
                ptr = (const uint8_t*)(uintptr_t)((de_mtx ? s_vf.cm : s_vf.cv) + (uint32_t)(ptr - (de_mtx ? PL->mtx : v)));
            }
#ifdef __vita__
            else if (gxgl_vita_modo & 1u) {
                const int de_mtx = a >= 14u;
                glBindBuffer(GL_ARRAY_BUFFER, vb[de_mtx]);
                ptr = (const uint8_t*)(uintptr_t)(ptr - (de_mtx ? PL->mtx : v));
            }
#endif
            glVertexAttribPointer((GLuint)l, n, tipo, norm, paso, ptr);
            on |= 1u << l;
        } else if (a == 4 || a == 5) {
            const float c = blanco ? 1.0f : 0.0f;
            glVertexAttrib4f((GLuint)l, c, c, c, c); /* color ausente = 0 (contrato de gxtev §V y aurora; Dolphin, blanco) */
            ausente = 1;
        } else {
            glVertexAttrib4f((GLuint)l, 0.0f, 0.0f, 0.0f, 1.0f);
        }
    }
    for (a = 0; a < 32; a++) {
        const uint32_t b = 1u << a;
        if ((on & b) && !(A->atr_on & b)) glEnableVertexAttribArray(a);
        else if (!(on & b) && (A->atr_on & b)) glDisableVertexAttribArray(a);
    }
    A->atr_on = on;
#ifdef __vita__
    if ((gxgl_vita_modo & 1u) || s_vf.activo) glBindBuffer(GL_ARRAY_BUFFER, 0);
#else
    if (s_vf.activo) glBindBuffer(GL_ARRAY_BUFFER, 0); /* T9.19 (B2) */
#endif
    return ausente;
}

#if defined(__vita__) || defined(GXGL_VOLCADO)
/* RKO (04/12/26 21:43) — T9.13b-2a (A): el volcado de gxgl.h (gxgl_volcar_lotes) */
int gxgl_volcar_lotes = -1;
void (*gxgl_volcar_fn)(const char* txt);
static void vl(const char* fmt, ...) {
    char b[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(b, sizeof b, fmt, ap);
    va_end(ap);
    if (gxgl_volcar_fn) gxgl_volcar_fn(b);
    else fprintf(stderr, "%s\n", b);
}
static uint32_t vl_fnv(const uint8_t* b, size_t n) {
    uint32_t h = 2166136261u;
    size_t i;
    for (i = 0; i < n; i++) h = (h ^ b[i]) * 16777619u;
    return h;
}
static void volcar_lote(uint32_t i, const GxGlProg* p, const GxPaqLote* PL, const GxGlLote* L, const float* pal_f) {
    const GxPaqFormato* f = &PL->fmt;
    uint32_t k, mn = 0xFFFFu, mx = 0;
    unsigned a;
    char t[900];
    int n;
    if (gxgl_volcar_lotes < 0) {
        const char* e = getenv("GXGL_VOLCAR");
        gxgl_volcar_lotes = e ? atoi(e) : 0;
    }
    if (gxgl_volcar_lotes <= 0) return;
    gxgl_volcar_lotes--;
    for (k = 0; k < PL->n_idx; k++) {
        if (PL->idx[k] < mn) mn = PL->idx[k];
        if (PL->idx[k] > mx) mx = PL->idx[k];
    }
    vl("VOLC lote %u: clase %u n_vtx %u n_idx %u n_dib %u n_paleta %u; fmt tam %u npos %u nnrm %u nmtx %u m_tex %u ntexgen %u hay_clr %u d_pos %u "
       "d_nrm %u d_clr %u,%u; idx %u..%u (primeros %u %u %u); fnv vtx %08x mtx %08x idx %08x",
       i, PL->clase, PL->n_vtx, PL->n_idx, PL->n_dib, PL->n_paleta, f->tam, f->npos, f->nnrm, f->nmtx, f->m_tex, f->ntexgen, f->hay_clr, f->d_pos,
       f->d_nrm, f->d_clr[0], f->d_clr[1], mn, mx, PL->n_idx > 0 ? PL->idx[0] : 0u, PL->n_idx > 1 ? PL->idx[1] : 0u, PL->n_idx > 2 ? PL->idx[2] : 0u,
       vl_fnv(PL->vtx, (size_t)PL->n_vtx * f->tam), vl_fnv(PL->mtx, (size_t)PL->n_vtx * f->nmtx),
       vl_fnv((const uint8_t*)PL->idx, (size_t)PL->n_idx * 2u));
    n = 0;
    for (a = 0; a < NATR; a++)
        if (p->loc[a] >= 0) n += snprintf(t + n, sizeof t - (size_t)n, " %s@%d", ATR_NOM[a], (int)p->loc[a]);
    vl("VOLC lote %u: atributos del programa (nombre@posición):%s; ntex %u %u %u %u %u %u %u %u", i, t, f->ntex[0], f->ntex[1], f->ntex[2], f->ntex[3],
       f->ntex[4], f->ntex[5], f->ntex[6], f->ntex[7]);
    for (k = 0; k < 3u && k < PL->n_vtx; k++) {
        const uint8_t* v = PL->vtx + (size_t)k * f->tam;
        float x[3] = {0, 0, 0};
        unsigned c;
        memcpy(x, v + f->d_pos, (size_t)(f->npos < 3u ? f->npos : 3u) * 4u);
        n = snprintf(t, sizeof t, "pos %.6g %.6g %.6g; mtx", (double)x[0], (double)x[1], (double)x[2]);
        for (c = 0; c < f->nmtx; c++) n += snprintf(t + n, sizeof t - (size_t)n, " %u", PL->mtx[(size_t)k * f->nmtx + c]);
        if (f->ntex[0]) {
            float u[2] = {0, 0};
            memcpy(u, v + f->d_tex[0], (size_t)(f->ntex[0] < 2u ? f->ntex[0] : 2u) * 4u);
            n += snprintf(t + n, sizeof t - (size_t)n, "; tex0 %.6g %.6g", (double)u[0], (double)u[1]);
        }
        if (f->hay_clr & 1u) n += snprintf(t + n, sizeof t - (size_t)n, "; clr0 %u %u %u %u", v[f->d_clr[0]], v[f->d_clr[0] + 1], v[f->d_clr[0] + 2], v[f->d_clr[0] + 3]);
        vl("VOLC lote %u: vértice %u: %s", i, k, t);
    }
    vl("VOLC lote %u: u_proy (loc %ld) %.6g %.6g %.6g %.6g | %.6g %.6g %.6g %.6g | %.6g %.6g %.6g %.6g | %.6g %.6g %.6g %.6g", i, (long)p->u_proy,
       (double)L->est.proy[0], (double)L->est.proy[1], (double)L->est.proy[2], (double)L->est.proy[3], (double)L->est.proy[4], (double)L->est.proy[5],
       (double)L->est.proy[6], (double)L->est.proy[7], (double)L->est.proy[8], (double)L->est.proy[9], (double)L->est.proy[10], (double)L->est.proy[11],
       (double)L->est.proy[12], (double)L->est.proy[13], (double)L->est.proy[14], (double)L->est.proy[15]);
    vl("VOLC lote %u: u_pal (loc %ld, %u vec4) %.6g %.6g %.6g %.6g | %.6g %.6g %.6g %.6g | %.6g %.6g %.6g %.6g", i, (long)p->u_pal, 3u * PL->n_paleta,
       (double)pal_f[0], (double)pal_f[1], (double)pal_f[2], (double)pal_f[3], (double)pal_f[4], (double)pal_f[5], (double)pal_f[6], (double)pal_f[7],
       (double)pal_f[8], (double)pal_f[9], (double)pal_f[10], (double)pal_f[11]);
    vl("VOLC lote %u: u_v (loc %ld, %u vec4) %.6g %.6g %.6g %.6g | %.6g %.6g %.6g %.6g; u_f loc %ld", i, (long)p->u_v, L->nv, (double)L->uv[0],
       (double)L->uv[1], (double)L->uv[2], (double)L->uv[3], (double)L->uv[4], (double)L->uv[5], (double)L->uv[6], (double)L->uv[7], (long)p->u_f);
}
#endif

/* ============================================================ RKO (03/12/26 01:34) — T9.11 (A): COPIAS DEL EFB, XFB, PRESENTACIÓN Y Z ============================================================
 * Todo con un cuadro y un sombreador (gxgl.h, «YA HACE»); nunca glCopyTexSubImage2D (decisión de T9.2: en vitaGL copia por la CPU y bloquea). Los
 * programas: MODO 0 = copia a textura (F = GXTexFmt de la copia), 1 = copia al XFB (RGBA8 + gamma), 2 = presentación (muestreo con el filtro de
 * GL), 3 = la Z de una textura de profundidad a RGB (z de 24 bits). El sombreador de copia sigue a aurora (aurora-src lib/gfx/tex_copy_conv.cpp,
 * sample_efb y box_efb_rows con los parches 0005-0007 de SCON4, MIT; citado, escrito aquí en GLSL ES 1.00). */
static const char* const CP_VS = "attribute vec2 a_p;\nattribute vec2 a_t;\nvarying vec2 v_t;\n"
                                 "void main() { v_t = a_t; gl_PointSize = 1.0; gl_Position = vec4(a_p, 0.0, 1.0); }\n";
static const char* const CP_FS =
    "#ifdef GL_FRAGMENT_PRECISION_HIGH\nprecision highp float;\nprecision highp sampler2D;\n#else\nprecision mediump float;\n#endif\n"
    "uniform sampler2D u_efb; /* RKO (03/12/26 01:42) — T9.11 (A): en highp (el de por defecto del fragmento es lowp: Mesa lo hace en fp16 y k/255·255 caía a k − 1; B, AVISOS 01:40) */\n"
    "uniform vec4 u_rect;   /* x0, y0 del rect físico del EFB (y hacia abajo) y la huella fx, fy de un texel (px físicos) */\n"
    "uniform vec4 u_tam;    /* ancho y alto del EFB físico, tomas n_x y n_y */\n"
    "uniform vec4 u_fil;    /* filtro vertical: arriba, centro, abajo (64 = 1) y el paso de fila (px físicos) */\n"
    "uniform vec2 u_cly;    /* centros de fila mínimo y máximo con el filtro (bits 0-1 de BP 0x52) */\n"
    "uniform float u_alfa;  /* 1: el EFB tiene alfa */\n"
    "uniform float u_gamma; /* XFB: exponente (1 = nada) */\n"
    "varying vec2 v_t;\n"
    "uniform float u_inv;   /* 1/(n_x·n_y), calculado en C */\n"
    "uniform float u_lin;   /* 1: el destino no mide lo mismo que el rect (LINEAR); 0: NEAREST */\n"
    "#if BGPU\n"
    "/* con el filtro LINEAR de la GPU, como aurora (los pesos de la GPU: radeonsi, 1/256 redondeados) */\n"
    "vec4 caja(vec2 ij, float dy, float recorta) {\n"
    "    vec2 o = u_rect.xy + ij * u_rect.zw;\n"
    "    vec2 paso = u_rect.zw / u_tam.zw;\n"
    "    vec4 acc = vec4(0.0);\n"
    "    for (int j = 0; j < 8; j++) {\n"
    "        if (float(j) >= u_tam.w) break;\n"
    "        for (int i = 0; i < 8; i++) {\n"
    "            if (float(i) >= u_tam.z) break;\n"
    "            vec2 p = o + (vec2(float(i), float(j)) + 0.5) * paso;\n"
    "            p.y += dy;\n"
    "            if (recorta > 0.5) p.y = clamp(p.y, u_cly.x, u_cly.y);\n"
    "            acc += texture2D(u_efb, vec2(p.x / u_tam.x, 1.0 - p.y / u_tam.y));\n"
    "        }\n"
    "    }\n"
    "    return floor(acc / (u_tam.z * u_tam.w) * 255.0 + 0.001);\n"
    "}\n"
    "#else\n"
    "/* RKO (03/12/26 01:47) — T9.11 (A): el BILINEAL A MANO (acordado con B, AVISOS 01:45-01:47): cuatro lecturas NEAREST de bytes enteros y pesos en float de 32,\n"
    " * en el mismo orden que el oráculo de B; no depende del filtro de la GPU (PC = Vita). A 1:1 el peso es 0: el texel tal cual */\n"
    "vec4 T(float x, float y) { return floor(texture2D(u_efb, vec2((x + 0.5) / u_tam.x, 1.0 - (y + 0.5) / u_tam.y)) * 255.0 + 0.5); }\n"
    "vec4 caja(vec2 ij, float dy, float recorta) {\n"
    "    vec4 acc = vec4(0.0);\n"
    "    for (int j = 0; j < 8; j++) {\n"
    "        if (float(j) >= u_tam.w) break;\n"
    "        float py = u_rect.y + (ij.y + 0.5) * u_rect.w + ((float(j) + 0.5) / u_tam.w - 0.5) * u_rect.w + dy;\n"
    "        if (recorta > 0.5) py = clamp(py, u_cly.x, u_cly.y);\n"
    "        float ty = py - 0.5, y0 = floor(ty), wy = ty - y0;\n"
    "        float ya = clamp(y0, 0.0, u_tam.y - 1.0), yb = clamp(y0 + 1.0, 0.0, u_tam.y - 1.0);\n"
    "        for (int i = 0; i < 8; i++) {\n"
    "            if (float(i) >= u_tam.z) break;\n"
    "            float px = u_rect.x + (ij.x + 0.5) * u_rect.z + ((float(i) + 0.5) / u_tam.z - 0.5) * u_rect.z;\n"
    "            float tx = px - 0.5, x0 = floor(tx), wx = tx - x0;\n"
    "            float xa = clamp(x0, 0.0, u_tam.x - 1.0), xb = clamp(x0 + 1.0, 0.0, u_tam.x - 1.0);\n"
    "            if (u_lin < 0.5) /* destino = rect: el muestreador NEAREST de aurora, también en las filas ±paso del filtro (B, AVISOS 01:52) */\n"
    "                acc += T(clamp(floor(px), 0.0, u_tam.x - 1.0), clamp(floor(py), 0.0, u_tam.y - 1.0));\n"
    "            else\n"
    "                acc += (1.0 - wy) * ((1.0 - wx) * T(xa, ya) + wx * T(xb, ya)) + wy * ((1.0 - wx) * T(xa, yb) + wx * T(xb, yb));\n"
    "        }\n"
    "    }\n"
    "    return floor(acc * u_inv + 0.001);\n"
    "}\n"
    "#endif\n"
    "vec4 muestra(vec2 ij) {\n"
    "#if FIL\n"
    "    vec4 a = caja(ij, -u_fil.w, 1.0), m = caja(ij, 0.0, 1.0), b = caja(ij, u_fil.w, 1.0);\n"
    "    return vec4(min(floor((a.rgb * u_fil.x + m.rgb * u_fil.y + b.rgb * u_fil.z) / 64.0), vec3(255.0)), m.a);\n"
    "#else\n"
    "    return caja(ij, 0.0, 0.0);\n"
    "#endif\n"
    "}\n"
    "float inten(vec3 c) { return floor((257.0 * c.r + 504.0 * c.g + 98.0 * c.b + 16500.5) / 1000.0); }\n"
    "float inten4_aur(vec3 c) { return min(floor((257.0 * c.r + 504.0 * c.g + 98.0 * c.b + 16000.0) * 16.0 / 255000.0), 15.0) * 17.0; }\n"
    "float q4(float v) { return floor(v / 16.0) * 17.0; }\n"
    "float r5(float v) { float n = floor(v / 8.0); return n * 8.0 + floor(n / 4.0); }\n"
    "float r6(float v) { float n = floor(v / 4.0); return n * 4.0 + floor(n / 16.0); }\n"
    "float r3(float n) { return n * 36.0 + floor(n / 2.0); }\n"
    "void main() {\n"
    "#if MODO == 2\n"
    "    gl_FragColor = texture2D(u_efb, v_t);\n"
    "#elif MODO == 3\n"
    "    float d = texture2D(u_efb, v_t).r;\n"
    "    /* RKO (03/12/26 01:50) — T9.11 (A): con d > 0,5, desde 1 − d (exacto: Sterbenz) para no redondear por encima de 2^23 (d = 1 daba 2^24 y se salía) */\n"
    "    float k = d > 0.5 ? 16777215.0 - floor((1.0 - d) * 16777215.0 + 0.5) : floor(d * 16777215.0 + 0.5);\n"
    "    float r = floor(k / 65536.0), g = floor((k - r * 65536.0) / 256.0);\n"
    "    gl_FragColor = vec4(r, g, k - r * 65536.0 - g * 256.0, 255.0) / 255.0;\n"
    "#else\n"
    "    vec4 c = muestra(floor(v_t));\n"
    "    if (u_alfa < 0.5) c.a = 255.0;\n"
    "    vec4 o = c;\n"
    "#if MODO == 1\n"
    "    if (u_gamma != 1.0) o.rgb = floor(255.0 * pow(c.rgb / 255.0, vec3(u_gamma)) + 0.5);\n"
    "#elif F == 0\n"
    "#if AUR\n"
    "    o = vec4(inten4_aur(c.rgb));\n"
    "#else\n"
    "    o = vec4(q4(inten(c.rgb)));\n"
    "#endif\n"
    "#elif F == 1\n"
    "    o = vec4(inten(c.rgb));\n"
    "#elif F == 2 && AUR\n"
    "    o = vec4(vec3(inten4_aur(c.rgb)), q4(c.a));\n"
    "#elif F == 2\n"
    "    o = vec4(vec3(q4(inten(c.rgb))), q4(c.a));\n"
    "#elif F == 3\n"
    "    o = vec4(vec3(inten(c.rgb)), c.a);\n"
    "#elif F == 4 && !AUR\n"
    "    o = vec4(r5(c.r), r6(c.g), r5(c.b), 255.0);\n"
    "#elif F == 4\n"
    "    o = vec4(c.rgb, 255.0);\n"
    "#elif F == 5 && !AUR\n"
    "    o = c.a >= 224.0 ? vec4(r5(c.r), r5(c.g), r5(c.b), 255.0) : vec4(q4(c.r), q4(c.g), q4(c.b), r3(floor(c.a / 32.0)));\n"
    "#elif F == 32\n"
    "    o = vec4(q4(c.r));\n"
    "#elif F == 34\n"
    "    o = vec4(vec3(q4(c.r)), q4(c.a));\n"
    "#elif F == 35\n"
    "    o = vec4(vec3(c.r), c.a);\n"
    "#elif F == 39\n"
    "    o = vec4(c.a);\n"
    "#elif F == 40\n"
    "    o = vec4(c.r);\n"
    "#elif F == 41\n"
    "    o = vec4(c.g);\n"
    "#elif F == 42\n"
    "    o = vec4(c.b);\n"
    "#elif F == 43\n"
    "    o = vec4(vec3(c.r), c.g);\n"
    "#elif F == 44\n"
    "    o = vec4(vec3(c.g), c.b);\n"
    "#endif\n"
    "    gl_FragColor = o / 255.0;\n"
    "#endif\n"
    "}\n";

/* el formato de lectura equivalente (el GXTexFmt de textura con la misma disposición en la RAM): para contar lecturas con otro formato */
static uint32_t fmt_base(uint32_t f) {
    switch (f) {
    case 0x20: return 0;                                     /* R4 → I4 */
    case 0x27: case 0x28: case 0x29: case 0x2A: return 1;    /* A8, R8, G8, B8 → I8 */
    case 0x22: return 2;                                     /* RA4 → IA4 */
    case 0x23: case 0x2B: case 0x2C: return 3;               /* RA8, RG8, GB8 → IA8 */
    default: return f;
    }
}
static int fmt_hecho(uint32_t f) { return f <= 6u || f == 0x20u || f == 0x22u || f == 0x23u || (f >= 0x27u && f <= 0x2Cu); }

#ifdef GXGL_SS
/* RKO (06/12/26 10:46) — T9.13c (A): con ss, el texel de 1× (x, y) del sombreador de copia es la muestra (K·x + K/2, K·y + K/2) del EFB interno (gxgl.h): la línea de T()
 * de CP_FS se cambia por esta (el texto del PC de siempre no cambia); SSK = K y SSM = K/2 van en los #define de la variante */
static const char* const CP_T1 = "vec4 T(float x, float y) { return floor(texture2D(u_efb, vec2((x + 0.5) / u_tam.x, 1.0 - (y + 0.5) / u_tam.y)) * 255.0 + 0.5); }\n";
static const char* const CP_TK = "vec4 T(float x, float y) { return floor(texture2D(u_efb, vec2((x * SSK + SSM + 0.5) / (u_tam.x * SSK), 1.0 - (y * SSK + SSM + 0.5) / (u_tam.y * SSK))) * 255.0 + 0.5); }\n";
#define BGPU_COPIA(g) ((g)->cfg.bilineal_gpu && (g)->ss <= 1u)
#define SS_CLAVE(g) ((uint32_t)(((g)->ss > 1u ? (g)->ss : 1u) - 1u) << 17)
#else
#define BGPU_COPIA(g) ((g)->cfg.bilineal_gpu)
#define SS_CLAVE(g) 0u
#endif
#ifdef __vita__
/* RKO (06/12/26 10:46) — T9.13c (A): un programa de copia en la Vita, por la caché GXP (gxgl.h, gxgl_vita_preparar_copias): la misma lectura/escritura que programa_vita
 * con su propia clave entera (versión, los dos GLSL, los atributos a_p@0 y a_t@1); nombre c<fnv64>.vglb. 0 = no compila / no enlaza */
static GLuint cprog_vita(GxGl* g, const char* fs) {
    const uint64_t t0 = ahora_ns();
    static const uint32_t atr = 3u;
    char ver[160], ruta[320];
    const char* tro[4];
    uint32_t lar[4];
    GLuint p, vs, f;
    GLint ok = 0;
    if (g_gxp_buf == NULL && (g_gxp_buf = (uint8_t*)malloc(GXP_BUF)) == NULL) return 0;
    snprintf(ver, sizeof ver, "vitaGL md5 %s; shark SHARK_OPT_DEFAULT fastmath 0 fastprecision 0 fastint 0; gxgl copia GLSL 1", SCON4_VITAGL_MD5);
    tro[0] = ver, tro[1] = CP_VS, tro[2] = fs, tro[3] = (const char*)&atr;
    lar[0] = (uint32_t)strlen(ver), lar[1] = (uint32_t)strlen(CP_VS), lar[2] = (uint32_t)strlen(fs), lar[3] = (uint32_t)sizeof atr;
    p = glCreateProgram();
    ruta[0] = 0;
    if (gxgl_vita_gxp_dir) {
        uint64_t h = 0xcbf29ce484222325ull;
        unsigned k;
        uint32_t fmt = 0, nbin = 0;
        const uint8_t* bin = NULL;
        int rc;
        for (k = 0; k < 4u; k++) h = fnv64(h, tro[k], lar[k]);
        snprintf(ruta, sizeof ruta, "%s/c%016llx.vglb", gxgl_vita_gxp_dir, (unsigned long long)h);
        rc = gxp_leer(ruta, tro, lar, &fmt, &bin, &nbin);
        if (rc == 0) {
            glProgramBinary(p, (GLenum)fmt, bin, (GLsizei)nbin);
            glGetProgramiv(p, GL_LINK_STATUS, &ok);
            if (ok) {
                gxgl_vita.copias_cache++, gxgl_vita.ns_prog += ahora_ns() - t0;
                return p;
            }
            gxgl_vita.cache_mal++, glDeleteProgram(p), p = glCreateProgram();
        } else if (rc != -1) {
            gxgl_vita.cache_mal++;
        }
    }
    if (gxgl_vita_traza) {
        char b[200];
        snprintf(b, sizeof b, "gxgl: compilar un programa de copia (GLSL, %u bytes; caché %s)", lar[2], ruta[0] ? ruta : "apagada");
        gxgl_vita_traza(b);
    }
    vs = compilar(g, GL_VERTEX_SHADER, CP_VS);
    f = compilar(g, GL_FRAGMENT_SHADER, fs);
    if (!vs || !f) {
        gxgl_vita.fallos++;
        glDeleteProgram(p);
        return 0;
    }
    glAttachShader(p, vs), glAttachShader(p, f);
    glBindAttribLocation(p, 0, "a_p"), glBindAttribLocation(p, 1, "a_t");
    glLinkProgram(p), glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(p, sizeof log, NULL, log);
        if (!g->error) g->error = 3, snprintf(g->error_txt, sizeof g->error_txt, "copia: no enlaza: %.200s", log);
        gxgl_vita.fallos++;
        glDeleteProgram(p);
        return 0;
    }
    gxgl_vita.copias_comp++;
    if (ruta[0]) gxp_escribir(ruta, tro, lar, p);
    gxgl_vita.ns_prog += ahora_ns() - t0;
    return p;
}
#endif
static CopiaProg* cprog(GxGl* g, unsigned modo, uint32_t fmt, int fil) {
    const unsigned aur = modo == 0 && g->cfg.copia_aurora;
    const unsigned bgpu = BGPU_COPIA(g) != 0; /* RKO (03/12/26 01:47) — T9.11 (A) */
    const uint32_t clave = (uint32_t)modo << 24 | (uint32_t)bgpu << 21 | (uint32_t)aur << 20 | (uint32_t)(fil != 0) << 16 | (fmt & 0xFFu) | SS_CLAVE(g);
    CopiaProg* cp = (CopiaProg*)g->cprog;
    char def[160], *fs;
    GLuint vs, f, p;
    GLint ok = 0;
    uint32_t i;
    for (i = 0; i < g->n_cprog; i++)
        if (cp[i].clave == clave) return &cp[i];
    if (cp == NULL && (cp = (CopiaProg*)calloc(CPROG_MAX, sizeof *cp)) == NULL) return NULL;
    g->cprog = cp;
    if (g->n_cprog == CPROG_MAX) return NULL;
    snprintf(def, sizeof def, "#define MODO %u\n#define F %u\n#define FIL %d\n#define AUR %u\n#define BGPU %u\n", modo, (unsigned)(fmt & 0xFFu), fil != 0, aur,
             bgpu);
    fs = (char*)malloc(strlen(def) + strlen(CP_FS) + 1);
    if (fs == NULL) return NULL;
    /* las líneas #define antes de todo (GLSL ES 1.00 admite el preprocesador antes de la precisión) */
    strcpy(fs, def), strcat(fs, CP_FS);
#ifdef GXGL_SS
    if (g->ss > 1u) { /* RKO (06/12/26 10:46) — T9.13c (A): la T() de ss (arriba) en lugar de la de 1× */
        const char* t = strstr(CP_FS, CP_T1);
        char* fk;
        if (t == NULL || (fk = (char*)malloc(strlen(def) + strlen(CP_FS) + strlen(CP_TK) + 64u)) == NULL) return free(fs), NULL;
        size_t n;
        snprintf(fk, 64u, "#define SSK %u.0\n#define SSM %u.0\n", g->ss, g->ss / 2u);
        strcat(fk, def), n = strlen(fk);
        memcpy(fk + n, CP_FS, (size_t)(t - CP_FS)), fk[n + (size_t)(t - CP_FS)] = 0;
        strcat(fk, CP_TK), strcat(fk, t + strlen(CP_T1));
        free(fs), fs = fk;
    }
#endif
#ifdef __vita__
    p = cprog_vita(g, fs); /* RKO (06/12/26 10:46) — T9.13c (A): por la caché GXP */
    free(fs);
    if (!p) return NULL;
    (void)vs, (void)f, (void)ok;
#else
    vs = compilar(g, GL_VERTEX_SHADER, CP_VS);
    f = compilar(g, GL_FRAGMENT_SHADER, fs);
    free(fs);
    if (!vs || !f) return NULL;
    p = glCreateProgram();
    glAttachShader(p, vs), glAttachShader(p, f);
    glBindAttribLocation(p, 0, "a_p"), glBindAttribLocation(p, 1, "a_t");
    glLinkProgram(p), glGetProgramiv(p, GL_LINK_STATUS, &ok);
    glDeleteShader(vs), glDeleteShader(f);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(p, sizeof log, NULL, log);
        if (!g->error) g->error = 3, snprintf(g->error_txt, sizeof g->error_txt, "copia: no enlaza: %.200s", log);
        glDeleteProgram(p);
        return NULL;
    }
#endif
    cp = &cp[g->n_cprog++];
    cp->clave = clave, cp->prog = p;
    cp->u_efb = glGetUniformLocation(p, "u_efb"), cp->u_rect = glGetUniformLocation(p, "u_rect"), cp->u_tam = glGetUniformLocation(p, "u_tam");
    cp->u_fil = glGetUniformLocation(p, "u_fil"), cp->u_cly = glGetUniformLocation(p, "u_cly"), cp->u_alfa = glGetUniformLocation(p, "u_alfa");
    cp->u_gamma = glGetUniformLocation(p, "u_gamma");
    cp->u_inv = glGetUniformLocation(p, "u_inv"), cp->u_lin = glGetUniformLocation(p, "u_lin");
    return cp;
}

#ifdef __vita__
/* RKO (06/12/26 10:46) — T9.13c (A): los programas de copia y presentación en la preparación (gxgl.h) */
int gxgl_vita_preparar_copias(GxGl* g, int todas) {
    static const uint8_t TODOS[] = {0u, 1u, 2u, 3u, 4u, 5u, 6u, 0x20u, 0x22u, 0x23u, 0x27u, 0x28u, 0x29u, 0x2Au, 0x2Bu, 0x2Cu};
    static const uint8_t CORPUS[] = {4u, 0x20u}; /* RGB565 (la copia de pantalla 320×240) y R4 (las sombras 256×256): censo de T9.11 */
    const uint8_t* lista = todas ? TODOS : CORPUS;
    const unsigned n = todas ? (unsigned)sizeof TODOS : (unsigned)sizeof CORPUS;
    const uint32_t c0 = gxgl_vita.copias_comp;
    const int nfil = g->cfg.antiparpadeo ? 2 : 1;
    int fil, mal = 0;
    unsigned i;
    if (gxgl_vita_gxp_dir == NULL || g->cfg.sin_gl) return -1;
    for (fil = 0; fil < nfil; fil++) {
        if (cprog(g, 1u, 6u, fil) == NULL) mal = 1; /* la del XFB */
        for (i = 0; i < n; i++)
            if (cprog(g, 0u, lista[i], fil) == NULL) mal = 1;
    }
    if (cprog(g, 2u, 0u, 0) == NULL) mal = 1; /* la presentación */
    if (g->z_tex && cprog(g, 3u, 0u, 0) == NULL) mal = 1; /* la Z (GXPeekZ, z_legible) */
    gl_err(g, "preparar copias");
    return mal ? -1 : (int)(gxgl_vita.copias_comp - c0);
}
#endif

/* un cuadro (tira de 4) en NDC con sus coordenadas v_t; client arrays en las posiciones 0 y 1 (los lotes de después las reponen) */
static void cuadro(float x0, float y0, float x1, float y1, float s0, float t0, float s1, float t1) {
    const float v[16] = {x0, y0, s0, t0, x1, y0, s1, t0, x0, y1, s0, t1, x1, y1, s1, t1};
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 16, v);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 16, v + 2);
    glEnableVertexAttribArray(0), glEnableVertexAttribArray(1);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glDisableVertexAttribArray(0), glDisableVertexAttribArray(1);
}

/* RKO (11/12/26 12:35) — T9.19 (B2): LAS PASADAS APARTE (gxgl.h, gxgl_aparte). s_ap.activo = 1 mientras el destino de los lotes es el FBO aparte (del
 * tamaño del rect r de las copias del principio del frame): su viewport es el del EFB desplazado (−rx, −ry_gl), así que cada píxel cae en el mismo sitio
 * que en el EFB menos el desplazamiento (entero); la tijera de cada lote se desplaza igual */
int gxgl_aparte;
uint32_t gxgl_aparte_frames, gxgl_aparte_copias;
static struct {
    GLuint tex, fbo, rb;
    uint32_t w, h;               /* tamaño del FBO aparte (el del rect) */
    int z16;                     /* la Z del FBO aparte en 16 bits (como el EFB, gxgl_vita_z16) */
    int activo;                  /* 1: el destino es el FBO aparte */
    uint32_t n, hechas;          /* copias del principio del frame que van aparte / ya hechas en este frame */
    int32_t rx, ry, ry_gl;       /* del EFB al FBO aparte: x y y (hacia abajo) que se restan, y el desplazamiento del viewport en y de GL */
    int32_t r[4];                /* el rect de las copias en el EFB (x, y hacia abajo, ancho, alto) */
    uint32_t b43, b4f, b50, b51; /* el borrado del frame (los registros al empezarlo) */
} s_ap;
/* RKO (11/12/26 12:47) — T9.19 (B2): el FBO aparte va de x = 0 a la derecha del rect y de la fila de arriba del rect al FONDO del EFB (en GL: desde y = 0):
 * así el viewport es EXACTAMENTE el del EFB (origen 0,0) y la rasterización no cambia ni en el redondeo (con el viewport desplazado, llvmpipe daba 2 píxeles
 * distintos en 1 de 238 imágenes a 960×544: el desplazamiento en coma flotante). Para las sombras de SCON4 (rect arriba a la izquierda): 384×544 a 960×544 */

/* RKO (11/12/26 12:46) — T9.19 (B2): LAS FASES DE LA CPU DEL RENDER (gxgl.h, gxgl_vita_fases): µs acumulados por fase del bucle de gxgl_frame_gl */
int gxgl_vita_fases;
static uint32_t s_fz[GXGL_FASES], s_fn, s_tf;
#ifdef __vita__
#define FASE_EMPEZAR() do { if (gxgl_vita_fases) s_tf = sceKernelGetProcessTimeLow(); } while (0)
#define FASE(k) do { if (gxgl_vita_fases) { const uint32_t t_ = sceKernelGetProcessTimeLow(); s_fz[k] += t_ - s_tf; s_tf = t_; } } while (0)
#else
#define FASE_EMPEZAR() do { } while (0)
#define FASE(k) do { (void)s_tf; } while (0)
#endif
uint32_t gxgl_fases_leer(uint32_t us[GXGL_FASES]) {
    const uint32_t n = s_fn;
    memcpy(us, s_fz, sizeof s_fz);
    memset(s_fz, 0, sizeof s_fz), s_fn = 0;
    return n;
}

static void ap_ligar(GxGl* g) {
    glBindFramebuffer(GL_FRAMEBUFFER, s_ap.fbo);
    glViewport(-s_ap.rx, -s_ap.ry_gl, VPW(g->cfg.ancho), (GLsizei)g->cfg.alto);
    glEnable(GL_SCISSOR_TEST);
}

/* el estado de GL que una copia toca: lo de Aplicado deja de valer y los atributos quedan apagados */
static void tras_copia(GxGl* g, Aplicado* A) {
    uint32_t a;
    for (a = 0; a < 32u; a++)
        if (A->atr_on & (1u << a)) glDisableVertexAttribArray(a), g->st.llamadas_copia++;
    g->st.llamadas_copia += 3u;
    A->atr_on = 0, A->valido = 0, A->p = NULL;
    for (a = 0; a < 8u; a++) A->tex[a] = 0xFFFFFFFFu;
    if (s_ap.activo) { /* T9.19 (B2): de vuelta al FBO aparte */
        ap_ligar(g);
        return;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
    glViewport(0, 0, VPW(g->cfg.ancho), (GLsizei)g->cfg.alto);
    glEnable(GL_SCISSOR_TEST);
}

/* T9.19 (B2): cuántas copias del principio del frame van aparte (0 = ninguna: el frame como siempre). Ver gxgl.h */
static int fmt_hecho(uint32_t f);
static uint32_t ap_decidir(GxGl* g) {
    const Suceso* S = (const Suceso*)g->sucesos;
    const uint32_t W = g->cfg.ancho, H = g->cfg.alto;
    int32_t r0[4] = {0, 0, 0, 0};
    uint32_t n = 0, k, i, desde = 0;
    int esc_col = 0, esc_alf = 0, esc_z = 0; /* algún lote del tramo escribe color / alfa / Z */
    int bor_col = 0, bor_alf = 0, bor_z = 0; /* alguna copia anterior del tramo borra color / alfa / Z */
#ifndef __vita__
#define AP_TRAZA(...) do { if (getenv("GXGL_APARTE_TRAZA")) fprintf(stderr, __VA_ARGS__); } while (0)
#else
#define AP_TRAZA(...) do { } while (0)
#endif
    AP_TRAZA("aparte f%u: ids %d sin_gl %d pz %u zleg %d zaur %d copias %d cb %d sucesos %u\n", g->frame, g->cfg.ids, g->cfg.sin_gl, g->pz_pedidos,
             g->cfg.z_legible, g->cfg.z_aurora, g->cfg.copias, g->cfg.cb_copia != NULL, g->n_sucesos);
    if (g->cfg.ids || g->cfg.sin_gl || g->pz_pedidos || g->cfg.z_legible || g->cfg.z_aurora || !g->cfg.copias || g->cfg.cb_copia) return 0;
#ifdef GXGL_SS
    if (g->ss > 1u) return 0;
#endif
    for (k = 0; k < g->n_sucesos; k++) {
        const Suceso* s = S + k;
        const GxEstCopia* c = &s->c;
        const int alfa = (s->bp43 & 7u) == 1u;
        int c_col, c_alf, c_z;
        int32_t r[4], ry_gl;
        uint32_t dw = 0, dh = 0;
        AP_TRAZA("  copia %u: pantalla %u z %u fmt 0x%x hecho %d borra %u lote_sig %u/%u\n", k, (unsigned)c->pantalla, (unsigned)c->z, (unsigned)c->fmt,
                 fmt_hecho(c->fmt), (unsigned)((c->cpv >> 11) & 1u), s->lote_sig, g->paq.n_lotes);
        if (c->pantalla || c->z || !fmt_hecho(c->fmt) || !((c->cpv >> 11) & 1u) || s->lote_sig > g->paq.n_lotes) break;
        gxgl_copia_rect(c->x, c->y, c->ancho, c->alto, W, H, g->cfg.esc_x, g->cfg.esc_y, r);
        gxgl_copia_dst(c->dst_ancho, c->dst_alto, g->cfg.esc_x, g->cfg.esc_y, &dw, &dh);
        AP_TRAZA("    rect %d %d %d %d dst %u %u\n", r[0], r[1], r[2], r[3], dw, dh);
        if (r[2] <= 0 || r[3] <= 0 || r[0] < 0 || r[1] < 0 || r[0] + r[2] > (int32_t)W || r[1] + r[3] > (int32_t)H) break;
        if (dw != (uint32_t)r[2] || dh != (uint32_t)r[3]) break; /* 1:1 (sin caja ni lineal) */
        if (g->cfg.antiparpadeo) {
            uint32_t fv[3] = {0, 0, 0};
            gxgl_filtro_v(s->bpc[10], s->bpc[11], fv);
            AP_TRAZA("    filtro %u %u %u\n", fv[0], fv[1], fv[2]);
            if (fv[0] | fv[1] | fv[2]) break;
        }
        if (k > 0 && memcmp(r, r0, sizeof r) != 0) break;
        memcpy(r0, r, sizeof r);
        ry_gl = (int32_t)H - r[1] - r[3];
        for (i = desde; i < s->lote_sig; i++) { /* los lotes del tramo: la tijera dentro del rect */
            const GxGlEstado* e = &g->lotes[i].est;
            if (g->paq.lotes[i].clase != GXPAQ_TRI) continue; /* no se pintan */
            /* hasta 1 píxel de más por lado: el redondeo de la escala (la tijera de GX de 256 filas sale de 291 a 960×544 con floor/ceil, el rect de la
             * copia de 290); en GX son las mismas filas. El FBO aparte solo tiene el rect: lo de fuera no se pinta (ver gxgl.h) */
            if (e->sc_w > 0 && e->sc_h > 0 &&
                (e->sc_x < r[0] - 1 || e->sc_x + e->sc_w > r[0] + r[2] + 1 || e->sc_y < ry_gl - 1 || e->sc_y + e->sc_h > ry_gl + r[3] + 1)) {
                AP_TRAZA("    lote %u tijera %d %d %d %d fuera (rect gl y %d)\n", i, e->sc_x, e->sc_y, e->sc_w, e->sc_h, ry_gl);
                return n;
            }
            esc_col |= e->mask[0] | e->mask[1] | e->mask[2];
            esc_alf |= e->mask[3];
            esc_z |= e->z_test && e->z_escribe;
        }
        desde = s->lote_sig;
        c_col = (int)((s->bp41 >> 3) & 1u), c_alf = alfa && ((s->bp41 >> 4) & 1u), c_z = (int)((s->bp40 >> 4) & 1u);
        /* lo que esta copia (la última del tramo) no borra: nadie del tramo lo escribe ni otra copia lo borra (así vale el borrado del frame) */
        AP_TRAZA("    borra col %d alf %d z %d; escriben col %d alf %d z %d; borraron antes %d %d %d\n", c_col, c_alf, c_z, esc_col, esc_alf, esc_z, bor_col, bor_alf, bor_z);
        if ((c_col || (!esc_col && !bor_col)) && (c_alf || (!esc_alf && !bor_alf)) && (c_z || (!esc_z && !bor_z))) n = k + 1u;
        bor_col |= c_col, bor_alf |= c_alf, bor_z |= c_z;
    }
    return n;
}

/* T9.19 (B2): el FBO aparte del rect de la copia 0 (creado o redimensionado), ligado y borrado como el EFB al empezar el frame */
static void ap_empezar(GxGl* g, uint32_t b43, uint32_t b4f, uint32_t b50, uint32_t b51) {
    const Suceso* s = (const Suceso*)g->sucesos;
    int32_t r[4];
    int z16 = 0;
#ifdef __vita__
    z16 = gxgl_vita_z16 != 0;
#endif
    gxgl_copia_rect(s->c.x, s->c.y, s->c.ancho, s->c.alto, g->cfg.ancho, g->cfg.alto, g->cfg.esc_x, g->cfg.esc_y, r);
    if (!s_ap.fbo) glGenFramebuffers(1, &s_ap.fbo), glGenTextures(1, &s_ap.tex), glGenRenderbuffers(1, &s_ap.rb);
    if (s_ap.w != (uint32_t)(r[0] + r[2]) || s_ap.h != g->cfg.alto - (uint32_t)r[1] || s_ap.z16 != z16) { /* 12:47: de 0 a la derecha del rect, del rect al fondo */
        s_ap.w = (uint32_t)(r[0] + r[2]), s_ap.h = g->cfg.alto - (uint32_t)r[1], s_ap.z16 = z16;
        glBindTexture(GL_TEXTURE_2D, s_ap.tex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, (GLsizei)s_ap.w, (GLsizei)s_ap.h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        if (s_ap.tex < g_tp_n) g_tp[s_ap.tex].mode0 = 0xFFFFFFFFu;
        glBindRenderbuffer(GL_RENDERBUFFER, s_ap.rb);
        glRenderbufferStorage(GL_RENDERBUFFER, z16 ? GL_DEPTH_COMPONENT16 : GL_DEPTH_COMPONENT24_OES, (GLsizei)s_ap.w, (GLsizei)s_ap.h);
        glBindFramebuffer(GL_FRAMEBUFFER, s_ap.fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, s_ap.tex, 0);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, s_ap.rb);
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) { /* sin FBO aparte: el frame como siempre */
            s_ap.w = s_ap.h = 0, s_ap.n = 0;
            glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
            borrar(g, 0, 0, (int)g->cfg.ancho, (int)g->cfg.alto, 1, 1, 1, b4f, b50, b51, (b43 & 7u) == 1u);
            return;
        }
    }
    s_ap.rx = 0, s_ap.ry = r[1], s_ap.ry_gl = 0; /* 12:47: viewport sin desplazar (ver s_ap) */
    memcpy(s_ap.r, r, sizeof s_ap.r);
    s_ap.b43 = b43, s_ap.b4f = b4f, s_ap.b50 = b50, s_ap.b51 = b51;
    s_ap.activo = 1, s_ap.hechas = 0;
    gxgl_aparte_frames++;
    ap_ligar(g);
    borrar_h(g, (int)s_ap.h, 0, 0, (int)s_ap.w, (int)s_ap.h, 1, 1, 1, b4f, b50, b51, (b43 & 7u) == 1u);
}

/* T9.19 (B2): tras la última copia aparte (la del suceso s), el EFB: el borrado del frame y el del rect de esa copia (lo que ella borra) */
static void ap_terminar(GxGl* g, const Suceso* s, Aplicado* A) {
    const int alfa = (s->bp43 & 7u) == 1u;
    s_ap.activo = 0;
    tras_copia(g, A); /* el EFB, su viewport y la tijera */
    borrar(g, 0, 0, (int)g->cfg.ancho, (int)g->cfg.alto, 1, 1, 1, s_ap.b4f, s_ap.b50, s_ap.b51, (s_ap.b43 & 7u) == 1u);
    borrar(g, s_ap.r[0], s_ap.r[1], s_ap.r[2], s_ap.r[3], (s->bp41 >> 3) & 1u, alfa && ((s->bp41 >> 4) & 1u), (s->bp40 >> 4) & 1u, s->bp4f, s->bp50, s->bp51, alfa);
    A->valido = 0;
}

static CopiaTex* buscar_ctex(const GxGl* g, uint32_t fis) {
    CopiaTex* ct = (CopiaTex*)g->ctex;
    uint32_t i;
    for (i = 0; i < g->n_ctex; i++)
        if (ct[i].fis == fis) return &ct[i];
    return NULL;
}

/* una textura RGBA8 w×h con su FBO (tex y fbo a 0: nuevos; si ya existen, se redimensiona) */
static void destino(GxGl* g, GLuint* tex, GLuint* fbo, uint32_t w, uint32_t h) {
    if (!*tex) glGenTextures(1, tex);
    glBindTexture(GL_TEXTURE_2D, *tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, (GLsizei)w, (GLsizei)h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    if (*tex < g_tp_n) g_tp[*tex].mode0 = 0xFFFFFFFFu; /* sus parámetros, los de por defecto */
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    if (!*fbo) glGenFramebuffers(1, fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, *fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, *tex, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE && !g->error)
        g->error = 5, snprintf(g->error_txt, sizeof g->error_txt, "FBO de copia %ux%u incompleto", w, h);
}

/* la copia (o la del XFB) del suceso s: fases del oráculo, el cuadro y el borrado (gxgl.h) */
static void hacer_copia(GxGl* g, const Suceso* s, Aplicado* A) {
    const uint64_t t0 = ahora_ns();
#ifdef GXGL_SS
    /* RKO (06/12/26 10:46) — T9.13c (A): con ss la copia se hace A 1× (gxgl.h, latente b): W, H, ex, ey de 1× (el tamaño pedido), el sombreador lee la muestra
     * (K/2, K/2) de cada texel de 1× y el borrado va en el rect ×K del EFB interno (SSR) */
    const uint32_t K = g->ss > 1u ? g->ss : 1u;
    const uint32_t W = g->cfg.ancho / K, H = g->cfg.alto / K;
    const float ex = g->cfg.esc_x / (float)K, ey = g->cfg.esc_y / (float)K;
#define SSR(v) ((v) * (int32_t)K)
#else
    const uint32_t W = g->cfg.ancho, H = g->cfg.alto;
    const float ex = g->cfg.esc_x, ey = g->cfg.esc_y;
#define SSR(v) (v)
#endif
    const GxEstCopia* c = &s->c;
    const uint32_t cpv = c->cpv;
    const int alfa = (s->bp43 & 7u) == 1u;
    GxGlCopiaInfo ci;
    GLuint fbo = 0;
    uint32_t k;
    memset(&ci, 0, sizeof ci);
    ci.frame = g->frame, ci.n = g->n_copia_frame++, ci.c = *c, ci.ex = ex, ci.ey = ey, ci.bp40 = s->bp40, ci.bp41 = s->bp41;
    for (k = 0; k < 12u; k++) ci.bp[k] = s->bpc[k];
    gxgl_copia_rect(c->x, c->y, c->ancho, c->alto, W, H, ex, ey, ci.rect);
    if (c->pantalla) ci.dst_w = (uint32_t)ci.rect[2], ci.dst_h = (uint32_t)ci.rect[3];
    else gxgl_copia_dst(c->dst_ancho, c->dst_alto, ex, ey, &ci.dst_w, &ci.dst_h);
    ci.hecha = (uint8_t)(!g->cfg.sin_gl && (c->pantalla ? g->cfg.xfb && ci.rect[2] > 0 && ci.rect[3] > 0 : g->cfg.copias && !c->z && fmt_hecho(c->fmt)));
    if (!c->pantalla && c->z) g->st.copias_z++;
    else if (!c->pantalla && !fmt_hecho(c->fmt)) g->st.copias_fmt_raro++;
    ci.lineal = (uint8_t)(ci.dst_w != (uint32_t)ci.rect[2] || ci.dst_h != (uint32_t)ci.rect[3]);
    {
        const float fx = ci.dst_w ? (float)ci.rect[2] / (float)ci.dst_w : 1.0f, fy = ci.dst_h ? (float)ci.rect[3] / (float)ci.dst_h : 1.0f;
        float nx = ceilf(fx - 0.001f), ny = ceilf(fy - 0.001f);
        nx = nx < 1.0f ? 1.0f : nx > 8.0f ? 8.0f : nx, ny = ny < 1.0f ? 1.0f : ny > 8.0f ? 8.0f : ny;
        ci.n_x = (uint8_t)nx, ci.n_y = (uint8_t)ny;
    }
    if (g->cfg.cb_copia) ci.fase = 0, g->cfg.cb_copia(g->cfg.ud_copia, g, &ci);
    if (ci.hecha) {
        uint32_t fv[3] = {0, 0, 0};
        int fil = 0;
        CopiaProg* cp;
        if (g->cfg.antiparpadeo) { /* aurora (recording.cpp resolve_pass_into): todo a 0 = sin filtro */
            gxgl_filtro_v(s->bpc[10], s->bpc[11], fv);
            fil = (fv[0] | fv[1] | fv[2]) != 0;
        }
        if (c->pantalla) {
            if (g->xfb_w != ci.dst_w || g->xfb_h != ci.dst_h || !g->xfb_tex) destino(g, &g->xfb_tex, &g->xfb_fbo, ci.dst_w, ci.dst_h), g->st.copias_nuevas++;
            fbo = g->xfb_fbo, g->xfb_w = ci.dst_w, g->xfb_h = ci.dst_h, g->xfb_frame = g->frame;
            g->st.xfb_copias++;
            if ((cpv >> 7) & 3u) g->st.xfb_gamma++;
            if ((cpv >> 10) & 1u) g->st.xfb_escala_y++;
        } else {
            CopiaTex* ct = buscar_ctex(g, c->fis);
#ifdef GXGL_SS
            if (ct == NULL) { /* RKO (06/12/26 12:12) — T9.13c (A): una textura olvidada (gxgl_copias_olvidar) del mismo tamaño, sin pedir memoria nueva */
                CopiaTex* c0 = (CopiaTex*)g->ctex;
                uint32_t j;
                for (j = 0; j < g->n_ctex && ct == NULL; j++)
                    if (c0[j].fis == GXGL_CT_OLVIDADA && c0[j].tex && c0[j].w == ci.dst_w && c0[j].h == ci.dst_h) ct = c0 + j, ct->fis = c->fis;
            }
#endif
            if (ct == NULL) {
                if (g->n_ctex == g->cap_ctex) {
                    const uint32_t n = g->cap_ctex ? 2u * g->cap_ctex : 16u;
                    void* nb = realloc(g->ctex, n * sizeof(CopiaTex));
                    if (nb == NULL) return;
                    g->ctex = nb, g->cap_ctex = n;
                }
                ct = (CopiaTex*)g->ctex + g->n_ctex++;
                memset(ct, 0, sizeof *ct);
                ct->fis = c->fis;
            }
            if (!ct->tex || ct->w != ci.dst_w || ct->h != ci.dst_h) destino(g, &ct->tex, &ct->fbo, ci.dst_w, ci.dst_h), g->st.copias_nuevas++;
            ct->w = ci.dst_w, ct->h = ci.dst_h, ct->fmt = c->fmt, ct->log_w = c->dst_ancho, ct->log_h = c->dst_alto, ct->frame = g->frame;
            fbo = ct->fbo;
            g->st.copias_hechas++;
            if (c->mip) g->st.copias_caja++;
        }
        if (fil) g->st.copias_filtro++;
        cp = cprog(g, c->pantalla ? 1u : 0u, c->pantalla ? 6u : c->fmt, fil);
        if (cp != NULL) {
            static const float GAMMA[4] = {1.0f, 1.0f / 1.7f, 1.0f / 2.2f, 1.0f}; /* bits 7-8 (GXGamma 1,0 / 1,7 / 2,2): solo el XFB */
            const float paso = ey; /* una fila lógica = alto físico / 480 (aurora: hostRow) */
            const float top = (cpv & 1u) ? (float)ci.rect[1] : 0.0f;
            const float bot = (cpv & 2u) ? (float)((uint32_t)(ci.rect[1] + ci.rect[3]) < H ? (uint32_t)(ci.rect[1] + ci.rect[3]) : H) : (float)H;
            glBindFramebuffer(GL_FRAMEBUFFER, fbo);
            glViewport(0, 0, VPW(ci.dst_w), VPH(ci.dst_h)); /* T9.19 (B): VPH */
            glDisable(GL_BLEND), glDisable(GL_DEPTH_TEST), glDisable(GL_CULL_FACE), glDisable(GL_SCISSOR_TEST);
            glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
            glUseProgram(cp->prog);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, s_ap.activo ? s_ap.tex : g->efb_tex); /* T9.19 (B2): de una pasada aparte, su FBO (el rect, desde 0,0) */
            /* el filtro de GL solo con el bilineal de la GPU (cfg.bilineal_gpu); el de a mano lee texeles con NEAREST */
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, ci.lineal && BGPU_COPIA(g) ? GL_LINEAR : GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, ci.lineal && BGPU_COPIA(g) ? GL_LINEAR : GL_NEAREST);
            glUniform1i(cp->u_efb, 0);
            glUniform1f(cp->u_inv, 1.0f / ((float)ci.n_x * (float)ci.n_y));
            glUniform1f(cp->u_lin, ci.lineal ? 1.0f : 0.0f);
            if (s_ap.activo) { /* T9.19 (B2): el rect en el FBO aparte (desplazado por el rect; 1:1 y sin filtro: ap_decidir) */
                glUniform4f(cp->u_rect, (float)(ci.rect[0] - s_ap.rx), (float)(ci.rect[1] - s_ap.ry), 1.0f, 1.0f);
                glUniform4f(cp->u_tam, (float)s_ap.w, (float)s_ap.h, (float)ci.n_x, (float)ci.n_y);
                glUniform4f(cp->u_fil, (float)fv[0], (float)fv[1], (float)fv[2], paso);
                glUniform2f(cp->u_cly, top + 0.5f - (float)s_ap.ry, bot - 0.5f - (float)s_ap.ry);
            } else {
            glUniform4f(cp->u_rect, (float)ci.rect[0], (float)ci.rect[1], ci.dst_w ? (float)ci.rect[2] / (float)ci.dst_w : 1.0f,
                        ci.dst_h ? (float)ci.rect[3] / (float)ci.dst_h : 1.0f);
            glUniform4f(cp->u_tam, (float)W, (float)H, (float)ci.n_x, (float)ci.n_y);
            glUniform4f(cp->u_fil, (float)fv[0], (float)fv[1], (float)fv[2], paso);
            glUniform2f(cp->u_cly, top + 0.5f, bot - 0.5f);
            }
            glUniform1f(cp->u_alfa, alfa ? 1.0f : 0.0f);
            glUniform1f(cp->u_gamma, GAMMA[(cpv >> 7) & 3u]);
            cuadro(-1.0f, -1.0f, VP_X1(ci.dst_w), VP_Y1(ci.dst_h), 0.0f, 0.0f, (float)ci.dst_w, (float)ci.dst_h); /* T9.19 (B): VP_Y1 */
            g->st.llamadas_copia += 26u; /* las de arriba, una a una (el cuadro: 7); tras_copia suma las suyas; el lote siguiente repone su estado entero */
        }
        tras_copia(g, A);
    }
    if (g->cfg.cb_copia) ci.fase = 1, g->cfg.cb_copia(g->cfg.ud_copia, g, &ci);
    /* el borrado tras copiar (bit 11; la del XFB no borra: el EFB se borra al empezar el frame siguiente, como aurora), en el rect físico */
    if (((cpv >> 11) & 1u) && !c->pantalla) {
        g->st.copias_borran++;
        if (!g->cfg.sin_gl && s_ap.activo) { /* T9.19 (B2): el borrado en el FBO aparte (ya ligado por tras_copia); tras la última, el EFB (el borrado del
                                               * FBO aparte tras la última no se hace: nadie lo lee y sería otra escena de GXM; lo que borra va al EFB) */
            gxgl_aparte_copias++;
            if (++s_ap.hechas >= s_ap.n) {
                ap_terminar(g, s, A);
            } else {
                borrar_h(g, (int)s_ap.h, ci.rect[0] - s_ap.rx, ci.rect[1] - s_ap.ry, ci.rect[2], ci.rect[3], (s->bp41 >> 3) & 1u, alfa && ((s->bp41 >> 4) & 1u),
                         (s->bp40 >> 4) & 1u, s->bp4f, s->bp50, s->bp51, alfa);
                A->valido = 0;
            }
        } else if (!g->cfg.sin_gl) {
            glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
            borrar(g, SSR(ci.rect[0]), SSR(ci.rect[1]), SSR(ci.rect[2]), SSR(ci.rect[3]), (s->bp41 >> 3) & 1u, alfa && ((s->bp41 >> 4) & 1u), (s->bp40 >> 4) & 1u,
                   s->bp4f, s->bp50, s->bp51, alfa);
            A->valido = 0; /* borrar tocó scissor y máscaras */
        }
        if (g->cfg.cb_copia) ci.fase = 2, g->cfg.cb_copia(g->cfg.ud_copia, g, &ci);
    }
    g->st.ns_copias += ahora_ns() - t0;
}
#undef SSR

void gxgl_quitar(GxGl* g, const uint32_t* dib, uint32_t n) { g->quitar = dib, g->n_quitar = n; }
static int quitado(const GxGl* g, uint32_t num) { /* búsqueda binaria en la lista ordenada */
    uint32_t a = 0, b = g->n_quitar;
    while (a < b) {
        const uint32_t m = (a + b) / 2u;
        if (g->quitar[m] < num) a = m + 1u;
        else b = m;
    }
    return a < g->n_quitar && g->quitar[a] == num;
}

#ifdef GXGL_PARTIDO
/* RKO (06/12/26 10:46) — T9.13c (A): GXPAQ_ERR_MEMORIA (gxgl.h, GxGlPartido): contar, trazar, soltar la caché de DL, volver a la foto y repetir una vez */
static void traza_mem(const char* t) {
#ifdef __vita__
    if (gxgl_vita_traza) gxgl_vita_traza(t);
#else
    fprintf(stderr, "%s\n", t);
#endif
}
static int repetir_sin_memoria(GxGl* g, const uint8_t* fifo, uint32_t len, const GxMemView* mem, int forzado, int rc0) {
    Borrado* b = borrado_de(g);
    char t[240];
    int rc;
    gxgl_partido.mem_cortes++;
    snprintf(t, sizeof t, "gxgl: frame %u: gxpaq_frame rc %d (sin memoria%s) con %u lotes; caché de DL %u KiB: la suelto y repito el frame", g->frame, rc0,
             forzado ? ", FORZADO" : "", g->paq.n_lotes, g->paq.st.cache_kb);
    traza_mem(t);
    if (b->foto == NULL) {
        gxgl_partido.mem_perdidos++;
        traza_mem("gxgl: sin foto del estado (no hubo memoria ni para ella): el frame va cortado");
        if (g->paq.n_lotes > g->n_lotes) g->paq.n_lotes = g->n_lotes; /* RKO (06/12/26 11:33) — T9.13c (A, B F1) */
        b->err_cpu = 0;
        return rc0 != 0 ? rc0 : GXPAQ_ERR_MEMORIA;
    }
    { /* el estado de GX al empezar el frame, salvo sus tablas (los ids solo crecen y sus números no se pueden repetir) */
        GxEstado* es = g->es;
        GxEstId* ids = es->ids;
        const uint32_t n_ids = es->n_ids, cap_ids = es->cap_ids, sti = es->sig_id_tex, stl = es->sig_id_tlut, vcap = es->vcap;
        uint8_t* vbuf = es->vbuf;
        memcpy(es, b->foto, sizeof *es);
        es->ids = ids, es->n_ids = n_ids, es->cap_ids = cap_ids, es->sig_id_tex = sti, es->sig_id_tlut = stl, es->vbuf = vbuf, es->vcap = vcap;
    }
    gxpaq_cache_vaciar(&g->paq);
    memset(&g->st, 0, sizeof g->st);
    g->n_lotes = 0, g->n_sucesos = 0, g->n_copia_frame = 0;
    b->err_cpu = 0;
    rc = gxpaq_frame(&g->paq, g->es, fifo, len, mem);
    if (rc == 0 && b->err_cpu) rc = GXPAQ_ERR_MEMORIA; /* RKO (06/12/26 11:33) — T9.13c (A, B F1): los lotes de gxgl sin memoria otra vez */
    if (rc == 0) gxgl_partido.mem_recuperados++;
    else gxgl_partido.mem_perdidos++;
    snprintf(t, sizeof t, "gxgl: frame %u repetido: rc %d con %u lotes%s", g->frame, rc, g->paq.n_lotes,
             rc == 0 ? " (recuperado)" : rc == GXPAQ_ERR_MEMORIA ? ": OTRA VEZ sin memoria, el frame va CORTADO (el estado de GX sí avanza por el frame entero)" : "");
    traza_mem(t);
    if (rc == GXPAQ_ERR_MEMORIA) {
        /* RKO (06/12/26 11:33) — T9.13c (A, B F2): el frame va cortado (se pinta lo que hay), pero el estado de GX tiene que quedar como tras el frame ENTERO
         * (lo que el corte no llegó a cargar —registros, TLUT, matrices de una vez— falta si no en los siguientes): otra vez la foto y la FIFO entera por
         * gxestado_frame sin visitante (lo mismo que deja gxpaq en el estado, sin lotes ni arenas). Los lotes que gxgl no pudo describir no se pintan. */
        GxEstado* es = g->es;
        GxEstId* ids = es->ids;
        const uint32_t n_ids = es->n_ids, cap_ids = es->cap_ids, sti = es->sig_id_tex, stl = es->sig_id_tlut, vcap = es->vcap;
        uint8_t* vbuf = es->vbuf;
        int rce;
        memcpy(es, b->foto, sizeof *es);
        es->ids = ids, es->n_ids = n_ids, es->cap_ids = cap_ids, es->sig_id_tex = sti, es->sig_id_tlut = stl, es->vbuf = vbuf, es->vcap = vcap;
        rce = gxestado_frame(es, fifo, len, mem, NULL, NULL);
        if (g->paq.n_lotes > g->n_lotes) g->paq.n_lotes = g->n_lotes;
        b->err_cpu = 0;
        snprintf(t, sizeof t, "gxgl: frame %u cortado: estado de GX avanzado por la FIFO entera (gxdec rc %d); se pintan %u lotes", g->frame, rce, g->paq.n_lotes);
        traza_mem(t);
    }
    return rc;
}
#endif

int gxgl_frame(GxGl* g, const uint8_t* fifo, uint32_t len, const GxMemView* mem) {
#ifdef GXGL_PARTIDO
    /* RKO (05/12/26 21:16) — T9.13b-2b (A): el frame partido (gxgl.h): la serie = las dos mitades seguidas, en el mismo hilo */
    return gxgl_frame_gl(g, gxgl_frame_cpu(g, fifo, len, mem));
}
int gxgl_frame_cpu(GxGl* g, const uint8_t* fifo, uint32_t len, const GxMemView* mem) {
    const GxRegFile* r0 = &g->es->dec.r;
    uint64_t t0, t1;
    int rc;
    memset(&g->st, 0, sizeof g->st);
    g->frame++;
    g->n_lotes = 0, g->n_sucesos = 0;
    g->n_copia_frame = 0;
    { /* el borrado del EFB lo hace gxgl_frame_gl con los valores vigentes AHORA (al empezar el frame, como gxgl_frame) */
        Borrado* b = borrado_de(g);
        b->bp43 = r0->bp[0x43], b->bp4f = r0->bp[0x4F], b->bp50 = r0->bp[0x50], b->bp51 = r0->bp[0x51];
    }
    gxtex_cache_frame(&g->tex);
    { /* RKO (06/12/26 10:46) — T9.13c (A): la FOTO del estado de GX antes de gxpaq (para repetir el frame si da −100: gxgl.h). RKO (11/12/26 12:20) —
       * T9.19 (A): antes de la validación de gxtex (que no toca g->es): la misma foto */
        Borrado* b = borrado_de(g);
        if (b->foto == NULL) b->foto = (GxEstado*)malloc(sizeof(GxEstado));
        if (b->foto != NULL) memcpy(b->foto, g->es, sizeof(GxEstado));
    }
    t0 = ahora_ns();
    { /* RKO (11/12/26 12:20) — T9.19 (A): con el AYUDANTE (gxgl.h), el barrido de gxpaq en su hilo a la vez que la validación de gxtex en este */
        const GxGlAyudante ay = gxgl_ayudante;
        /* RKO (11/12/26 12:46) — T9.19 (A): el barrido en tres pasos (gxpaq.h): preparar aquí, comparar en el ayudante y, al acabar gxtex, también aquí
         * (se reparten los trozos), aplicar aquí tras esperarle */
        if (ay.lanzar != NULL && ay.esperar != NULL)
            gxpaq_frame_empezar(&g->paq, g->es, fifo, len, mem), gxpaq_barrer_preparar(&g->paq), ay.lanzar(barrer_paq, &g->paq);
#ifdef __vita__
        { /* el modo de gxtex de la Vita (suma en lote), como en gxgl_frame */
            const uint64_t tt = ahora_ns();
            gxtex_cache_validar(&g->tex);
            gxgl_vita.ns_tex += ahora_ns() - tt;
        }
#endif
        if (ay.lanzar != NULL && ay.esperar != NULL)
            gxpaq_barrer_trabajar(&g->paq), ay.esperar(), gxpaq_barrer_aplicar(&g->paq), rc = gxpaq_frame_seguir(&g->paq);
        else rc = gxpaq_frame(&g->paq, g->es, fifo, len, mem);
    }
    {
        int forzado = 0;
        if (gxgl_partido_forzar_mem > 0u && --gxgl_partido_forzar_mem == 0u) forzado = 1;
        if (rc == 0 && borrado_de(g)->err_cpu) rc = GXPAQ_ERR_MEMORIA; /* RKO (06/12/26 11:33) — T9.13c (A, B F1): los lotes de gxgl sin memoria = −100 (se repite) */
        if (rc == GXPAQ_ERR_MEMORIA || forzado) rc = repetir_sin_memoria(g, fifo, len, mem, forzado, rc);
    }
    t1 = ahora_ns();
    g->st.ns_paq = t1 - t0;
    return rc;
}
int gxgl_frame_gl(GxGl* g, int rc) {
    const int gl = !g->cfg.sin_gl;
    uint64_t t1;
    uint32_t i, sc = 0, pal_n[2] = {0, 0};
    float esc_tex[8];
    uint8_t un_nivel[8];
    Aplicado A;
    static float pal_f[12u * 96u];
    { /* RKO (05/12/26 22:19) — T9.13b-2b (A, R B1): el error del trabajador, al hilo del render */
        Borrado* b = borrado_de(g);
        if (b->err_cpu && !g->error) g->error = b->err_cpu, snprintf(g->error_txt, sizeof g->error_txt, "sin memoria para los lotes (gxgl_frame_cpu)");
        b->err_cpu = 0;
    }
    if (gl) {
        const Borrado* b = borrado_de(g);
        const int alfa = (b->bp43 & 7u) == 1u;
        cola_vaciar();
        s_ap.n = gxgl_aparte ? ap_decidir(g) : 0u; /* RKO (11/12/26 12:35) — T9.19 (B2): las pasadas aparte (gxgl.h); 0 = como siempre */
        if (s_ap.n) {
            ap_empezar(g, b->bp43, b->bp4f, b->bp50, b->bp51);
        } else {
        glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
        borrar(g, 0, 0, (int)g->cfg.ancho, (int)g->cfg.alto, 1, 1, 1, b->bp4f, b->bp50, b->bp51, alfa);
        }
    }
    t1 = ahora_ns();
#else
    const GxRegFile* r0 = &g->es->dec.r;
    const int gl = !g->cfg.sin_gl;
    uint64_t t0, t1;
    uint32_t i, sc = 0, pal_n[2] = {0, 0};
    float esc_tex[8];   /* RKO (03/12/26 01:57) — T9.11 (A): tamaño de la textura de GL / el de GX por mapa (las copias, K) */
    uint8_t un_nivel[8];
    int rc;
    Aplicado A;
    static float pal_f[12u * 96u];
    memset(&g->st, 0, sizeof g->st);
    g->frame++;
    g->n_lotes = 0, g->n_sucesos = 0;
    g->n_copia_frame = 0; /* RKO (03/12/26 01:34) — T9.11 (A) */
    /* el borrado del EFB al empezar el frame, con los valores vigentes (como aurora, recording.cpp begin_recording: lo que haría la copia al XFB
     * con borrado del frame anterior) */
    if (gl && gxgl_aparte) { /* RKO (11/12/26 12:35) — T9.19 (B2): con las pasadas aparte el borrado va tras gxpaq_frame (hacen falta los lotes y las copias) */
        s_ap.b43 = r0->bp[0x43], s_ap.b4f = r0->bp[0x4F], s_ap.b50 = r0->bp[0x50], s_ap.b51 = r0->bp[0x51];
    } else if (gl) {
        const int alfa = (r0->bp[0x43] & 7u) == 1u;
        glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
        borrar(g, 0, 0, (int)g->cfg.ancho, (int)g->cfg.alto, 1, 1, 1, r0->bp[0x4F], r0->bp[0x50], r0->bp[0x51], alfa);
    }
    gxtex_cache_frame(&g->tex);
    t0 = ahora_ns();
#ifdef __vita__
    { /* RKO (04/12/26 18:17) — T9.13b-2a (A): el modo de gxtex de la Vita (suma en lote): validar con la RAM del frame ya puesta (dentro de ns_paq y de ns_tex) */
        const uint64_t tt = ahora_ns();
        gxtex_cache_validar(&g->tex);
        gxgl_vita.ns_tex += ahora_ns() - tt;
    }
#endif
    rc = gxpaq_frame(&g->paq, g->es, fifo, len, mem);
    t1 = ahora_ns();
    g->st.ns_paq = t1 - t0;
    if (gl && gxgl_aparte) { /* T9.19 (B2): el borrado aplazado (arriba) o las pasadas aparte */
        const uint32_t b43 = s_ap.b43, b4f = s_ap.b4f, b50 = s_ap.b50, b51 = s_ap.b51;
        s_ap.n = ap_decidir(g);
        if (s_ap.n) {
            ap_empezar(g, b43, b4f, b50, b51);
        } else {
            glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
            borrar(g, 0, 0, (int)g->cfg.ancho, (int)g->cfg.alto, 1, 1, 1, b4f, b50, b51, (b43 & 7u) == 1u);
        }
    }
#endif
    memset(&A, 0, sizeof A);
    if (gl) { /* el estado de GL que no se sigue de un frame a otro (otro GxGl en el mismo contexto puede haberlo cambiado) */
        GLint na = 8;
        unsigned k;
        glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &na);
        for (k = 0; k < (unsigned)na && k < 32u; k++) glDisableVertexAttribArray(k);
    }
    FASE_EMPEZAR(); /* RKO (11/12/26 12:46) — T9.19 (B2): las fases de la CPU del render (gxgl_vita_fases) */
    s_vf.activo = 0;
    if (gl && gxgl_vbo_frame) vf_preparar(g); /* RKO (11/12/26 13:32) — T9.19 (B2): el VBO y el IBO del frame (gxgl.h; su tiempo, en «lo demás») */
    for (i = 0; i <= g->paq.n_lotes; i++) {
        const GxPaqLote* PL;
        GxGlLote* L;
        unsigned pal, salida, m;
        GxGlProg* p;
        FASE(0);
        /* las copias del EFB antes de este lote: borran su rectángulo (bit 11) con los update de ese momento (aurora gx_shared.cpp) */
        while (sc < g->n_sucesos && ((Suceso*)g->sucesos)[sc].lote_sig <= i) {
            const Suceso* s = (Suceso*)g->sucesos + sc++;
            g->st.copias++;
            if (s->c.pantalla) g->st.copias_pantalla++;
            /* la copia al XFB (bit 14) no borra aquí: es el final del frame (gxtrad la quita) y el borrado es el del frame siguiente.
             * RKO (03/12/26 01:34) — T9.11 (A): la copia (cfg.copias / cfg.xfb) y el borrado en el rect físico, en hacer_copia */
            hacer_copia(g, s, &A);
        }
        FASE(1);
        if (i == g->paq.n_lotes) break;
        /* RKO (03/12/26 02:06) — T9.11 (A): GXPeekZ pedido en este punto del frame (gxgl_peekz_pedir): antes del lote que contiene el dibujo */
        if (gl && g->pz_pedidos && !g->pz_hechos && g->paq.lotes[i].n_dib && g->paq.lotes[i].dib[g->paq.lotes[i].n_dib - 1u].num >= g->pz_dib) {
            if (gxgl_peekz(g, g->pz_pedidos, g->pz_xy, g->pz_z) == 0) g->pz_hechos = g->pz_pedidos;
            tras_copia(g, &A);
        }
        PL = &g->paq.lotes[i];
        L = &g->lotes[i];
        g->st.lotes++;
        g->st.dibujos += PL->n_dib;
        g->st.marcas_or |= L->marcas;
        if (L->est.logic) g->st.logic[L->est.op]++;
        if (L->marcas & GXGL_M_COPIA) g->st.lotes_copia++;
        if (L->marcas & GXGL_M_SIN_TEX) g->st.lotes_sin_tex++;
        if (L->marcas & GXGL_M_IND) g->st.lotes_ind++;
        if (L->marcas & GXGL_M_CLR_AUSENTE) g->st.clr_ausente += PL->n_dib;
        if (PL->clase != GXPAQ_TRI) {
            L->marcas |= GXGL_M_LINEA;
            g->st.lotes_linea++;
            continue;
        }
        pal = (g->cfg.pal_peq && PL->n_paleta <= g->cfg.pal_peq) ? 0u : 1u;
        g->st.lotes_pal[pal]++;
        salida = g->cfg.ids == 1 ? (unsigned)GXGL_SAL_ID : g->cfg.ids >= 2 ? (unsigned)GXGL_SAL_Z : L->est.salida;
        L->pal = (uint8_t)pal, L->salida = (uint8_t)salida;
        if (!gl) continue;
        p = programa(g, L, pal, salida);
        L->p = p;
        if (p == NULL) continue;
        if (p->frame != g->frame) p->frame = g->frame, p->lotes = 0;
        p->lotes++;
        pal_n[pal]++;
        if (A.p != p) glUseProgram(p->prog), A.p = p, g->st.cambios_prog++;
        FASE(2);
        {
            GxGlEstado e = L->est;
            /* --ids / --z: sin mezcla, con la máscara de color del dibujo; los dibujos CON mezcla no pintan (B, AVISOS 21:48 y 22:10: un velo
             * transparente no se queda con los píxeles de debajo), pero escriben Z igual */
            if (g->cfg.ids) {
                if (e.blend) e.mask[0] = e.mask[1] = e.mask[2] = 0;
                if (g->cfg.ids == 3) e.mask[0] = e.mask[1] = e.mask[2] = e.z_escribe; /* RKO (03/12/26 02:11) — T9.11 (A): solo donde se escribe la Z */
                e.blend = 0, e.mask[3] = e.mask[0];
            }
            if (s_ap.activo) { /* RKO (11/12/26 12:35) — T9.19 (B2): la tijera en el FBO aparte (una vacía, en 0,0: no pinta nada igual) */
                if (e.sc_w > 0 && e.sc_h > 0) { /* desplazada y recortada al FBO aparte (lo de fuera tampoco se pintaría: no hay píxeles) */
                    int32_t x0 = e.sc_x - s_ap.rx, y0 = e.sc_y - s_ap.ry_gl, x1 = x0 + e.sc_w, y1 = y0 + e.sc_h;
                    x0 = x0 < 0 ? 0 : x0, y0 = y0 < 0 ? 0 : y0;
                    x1 = x1 > (int32_t)s_ap.w ? (int32_t)s_ap.w : x1, y1 = y1 > (int32_t)s_ap.h ? (int32_t)s_ap.h : y1;
                    e.sc_x = x0, e.sc_y = y0, e.sc_w = x1 > x0 ? x1 - x0 : 0, e.sc_h = y1 > y0 ? y1 - y0 : 0;
                    if (!e.sc_w || !e.sc_h) e.sc_x = e.sc_y = e.sc_w = e.sc_h = 0;
                } else {
                    e.sc_x = 0, e.sc_y = 0;
                }
            }
            aplicar_estado(&e, &A, &g->st.cambios_estado, g->cfg.z_aurora);
#ifdef __vita__
            if (gxgl_vita_diag & GXGL_DIAG_SIN_CULL) glDisable(GL_CULL_FACE), A.valido = 0; /* RKO (11/12/26 11:05) — T9.19 (B): diagnóstico: sin descarte de caras */
            if (gxgl_vita_diag & GXGL_DIAG_TIJERA) /* RKO (11/12/26 10:53) — T9.19 (B): la geometría entera con un relleno de 8×8 píxeles (y el lote siguiente repone su tijera) */
                glScissor(0, 0, 8, 8), A.e.sc_w = -1;
#endif
        }
        FASE(3);
        for (m = 0; m < 8; m++) esc_tex[m] = 1.0f, un_nivel[m] = 0;
        for (m = 0; m < 8; m++)
            if (L->mapas & (1u << m)) {
                GLuint t = L->tex[m];
                int mips = L->niv[m] > 1;
                un_nivel[m] = (uint8_t)!mips;
                if (L->copia_mapas & (1u << m)) { /* RKO (03/12/26 01:34) — T9.11 (A): la copia del EFB a esa física, si ya la hubo (por dirección, como aurora) */
                    const CopiaTex* ct = buscar_ctex(g, L->tex_fis[m]);
                    if (ct != NULL) {
                        t = ct->tex, mips = 0, un_nivel[m] = 1;
#ifdef __vita__
                        if (gxgl_vita_diag & GXGL_DIAG_COPIA_BLANCA) { /* RKO (11/12/26 11:05) — T9.19 (B): diagnóstico: lo que lee una copia del EFB, blanco opaco */
                            static GLuint blanca;
                            if (!blanca) {
                                unsigned q;
                                static const uint8_t px[4] = {255, 255, 255, 255};
                                glGenTextures(1, &blanca), glBindTexture(GL_TEXTURE_2D, blanca);
                                glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
                                for (q = 0; q < 8u; q++) A.tex[q] = 0xFFFFFFFFu; /* (la unidad activa era otra) */
                            }
                            t = blanca;
                        }
#endif
                        esc_tex[m] = (float)ct->w / (float)(L->tex_w[m] ? L->tex_w[m] : 1u); /* la copia ya mide K veces lo lógico */
                        g->st.lee_copia++;
                        if (fmt_base(ct->fmt) != L->tex_fmt[m]) g->st.lee_copia_fmt++;
                        if (ct->log_w != L->tex_w[m] || ct->log_h != L->tex_h[m]) g->st.lee_copia_tam++;
                    }
                }
                glActiveTexture(GL_TEXTURE0 + m);
                if (A.tex[m] != t) glBindTexture(GL_TEXTURE_2D, t), A.tex[m] = t, g->st.cambios_tex++;
                if (t) tex_params(t, L->mode0[m], mips);
            }
        FASE(4);
        glUniform4fv(p->u_f, GXSOMB_NF, L->uf);
        if (UOK(p->u_v)) glUniform4fv(p->u_v, L->nv, L->uv);
#ifdef GXGL_SS
        if (g->ss > 1u) { /* RKO (05/12/26 09:43) — T9.13b-2a2 (A): SUPERMUESTREO DE UNA MUESTRA (gxgl.h, gxgl_vita_ss = K): el centro de GL del
                                  * píxel físico K·k + K/2 cae en k + (K/2 + 1/2)/K lógico; la geometría se mueve para que esa muestra vea el k + 7/12 de
                                  * la GC: centro total C = 7/12 − (K/2 + 1/2)/K (K = 1: el 1/12 de siempre), así que dC = C − GXGL_CENTRO_PX más.
                                  * RKO (06/12/26 10:46) — T9.13c (A): cfg.ss (g->ss, GXGL_SS); dC en PÍXELES FÍSICOS DE 1× (K internos: 2K/ancho en NDC), no
                                  * lógicos: a escala ≠ 1 (960×544) el píxel de 1× mide 1/esc lógicos. A escala 1 es el mismo número que en 2a2 (esc_x = K) */
            const double K = (double)g->ss, dC = 7.0 / 12.0 - ((double)(g->ss / 2u) + 0.5) / K - GXGL_CENTRO_PX;
            const double kx = 2.0 * K / (double)g->cfg.ancho, ky = 2.0 * K / (double)g->cfg.alto;
            float pr[16];
            unsigned q;
            memcpy(pr, L->est.proy, sizeof pr);
            for (q = 0; q < 4u; q++) pr[0 + q] = (float)((double)pr[0 + q] - kx * dC * (double)pr[12 + q]), pr[4 + q] = (float)((double)pr[4 + q] + ky * dC * (double)pr[12 + q]);
            if (VPW(g->cfg.ancho) != (GLsizei)g->cfg.ancho) /* RKO (06/12/26 12:04) — T9.13c (A): ancho impar (VPW): x' = s·x + (s − 1)·w */
                for (q = 0; q < 4u; q++) pr[0 + q] = (float)((double)VP_SX(g->cfg.ancho) * (double)pr[0 + q] + ((double)VP_SX(g->cfg.ancho) - 1.0) * (double)pr[12 + q]);
            glUniform4fv(p->u_proy, 4, pr);
        } else if (VPW(g->cfg.ancho) != (GLsizei)g->cfg.ancho) { /* RKO (06/12/26 12:04) — T9.13c (A): ancho impar en la Vita (VPW) */
            float pr[16];
            unsigned q;
            memcpy(pr, L->est.proy, sizeof pr);
            for (q = 0; q < 4u; q++) pr[0 + q] = (float)((double)VP_SX(g->cfg.ancho) * (double)pr[0 + q] + ((double)VP_SX(g->cfg.ancho) - 1.0) * (double)pr[12 + q]);
            glUniform4fv(p->u_proy, 4, pr);
        } else {
            glUniform4fv(p->u_proy, 4, L->est.proy);
        }
#else
        glUniform4fv(p->u_proy, 4, L->est.proy);
#endif
        if (UOK(p->u_zr)) glUniform4f(p->u_zr, L->est.zr[0], L->est.zr[1], 0.0f, 0.0f);
        if (UOK(p->u_lod)) { /* el LOD bias de GX por mapa (mode0 bits 9-16: s8 en 1/32; SDK GXInitTexObjLOD) */
            float lod[8];
            for (m = 0; m < 8; m++) {
                lod[m] = (float)(int8_t)((L->mode0[m] >> 9) & 0xFFu) / 32.0f;
#ifdef GXGL_SS
                if (g->ss > 1u) { /* RKO (05/12/26 09:43) — T9.13b-2a2 (A): a K× las derivadas son 1/K: + log2(K) en TODOS los mapas da el λ de 1× (no la regla de aurora) */
                    /* RKO (06/12/26 10:46) — T9.13c (A): y DESPUÉS la regla de aurora con la escala de 1× (esc/K): a escala física 1 no hace nada (= 2a2); a 960×544
                     * suma lo mismo que a 1× (las copias ya miden 1×: esc_tex ≈ esc/K → ≈ 0) */
                    const float ex1 = g->cfg.esc_x / (float)g->ss, ey1 = g->cfg.esc_y / (float)g->ss;
                    lod[m] += (float)(log((double)g->ss) / log(2.0));
                    if ((ex1 != 1.0f || ey1 != 1.0f) &&
                        ((un_nivel[m] && (((L->mode0[m] >> 5) & 4u) != 0) != ((L->mode0[m] & 0x10u) != 0)) ||
                         (!un_nivel[m] && L->tex[m] < g_arb_n && g_arb[L->tex[m]]))) {
                        const float k = ex1 < ey1 ? ex1 : ey1;
                        lod[m] += (float)(log((double)k / (double)(esc_tex[m] > 0.001f ? esc_tex[m] : 0.001f)) / log(2.0));
                    }
                    continue;
                }
#endif
#ifdef __vita__
                lod[m] += gxgl_vita_lod_mas; /* RKO (11/12/26 13:08) — T9.19 (B2): diagnóstico (gxgl.h); 0 de serie */
#endif
                /* RKO (03/12/26 01:57) — T9.11 (A): a escala interna K el λ baja log2(K) y una textura de UN nivel con filtros de reducción y
                 * ampliación distintos (lineal uno, el otro no) elegiría el de ampliación donde a 1× (y en la consola) va el de reducción: se suma
                 * log2(K / escala de la textura), K = mín(esc_x, esc_y), como aurora (aurora-src lib/gx/shader_info.cpp texture_size_bias, SCON4
                 * T7.16: los cerezos, CMPR con mag NEAR, min LINEAR y alpha test). Las copias del EFB ya miden K × lo lógico: ≈ 0. A escala 1, 0 */
                /* RKO (03/12/26 02:49) — T9.11 (R): y las de mips arbitrarios (aurora hasArbitraryMips; g_arb), con su escala de textura (1) */
                if ((g->cfg.esc_x != 1.0f || g->cfg.esc_y != 1.0f) &&
                    ((un_nivel[m] && (((L->mode0[m] >> 5) & 4u) != 0) != ((L->mode0[m] & 0x10u) != 0)) ||
                     (!un_nivel[m] && L->tex[m] < g_arb_n && g_arb[L->tex[m]] && getenv("GXGL_SIN_ARBMIP") == NULL))) {
                    const float k = g->cfg.esc_x < g->cfg.esc_y ? g->cfg.esc_x : g->cfg.esc_y;
                    lod[m] += (float)(log((double)k / (double)(esc_tex[m] > 0.001f ? esc_tex[m] : 0.001f)) / log(2.0));
                }
            }
            glUniform4fv(p->u_lod, 2, lod);
        }
#ifdef __vita__
        FASE(5);
        if ((gxgl_vita_modo & 1u) && (PL->n_idx == 0u || PL->n_vtx == 0u)) continue; /* RKO (04/12/26 22:24) — T9.13b-2a (A): la puerta cayó en un
                                                                                     * frame con un lote vacío: sin IBO ligado el desplazamiento 0 sería NULL */
        { /* RKO (04/12/26 22:06) — T9.13b-2a (A): gxgl_vita_modo bit 2: la paleta de cada lote en su propio sitio hasta el swap (por si vitaGL lee los
           * uniformes por referencia al cerrar la escena); bit 1: los índices en un IBO */
            static float* anillo;
            static uint32_t cap_anillo;
            float* pf = pal_f;
            if (gxgl_vita_modo & 2u) {
                const uint32_t nec = (g->paq.n_lotes + 1u) * 12u * 96u;
                if (nec > cap_anillo) {
                    float* nb = (float*)realloc(anillo, (size_t)nec * sizeof(float));
                    if (nb) anillo = nb, cap_anillo = nec;
                }
                if (anillo && (i + 1u) * 12u * 96u <= cap_anillo) pf = anillo + (size_t)i * 12u * 96u;
            }
            gxsomb_paleta(&PL->paleta[0].w[0], PL->n_paleta, pf);
            glUniform4fv(p->u_pal, (GLsizei)(3u * PL->n_paleta), pf);
            if ((gxgl_vita_modo & 1u) && !s_vf.activo) { /* T9.19 (B2): con el VBO por frame, el IBO del frame (abajo) */
                static GLuint ib;
                if (!ib) glGenBuffers(1, &ib);
                if (PL->n_idx) glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ib), glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)PL->n_idx * 2, PL->idx, GL_STREAM_DRAW);
            }
        }
#else
        gxsomb_paleta(&PL->paleta[0].w[0], PL->n_paleta, pal_f);
        glUniform4fv(p->u_pal, (GLsizei)(3u * PL->n_paleta), pal_f);
#endif
        if (s_vf.activo) { /* RKO (11/12/26 13:32) — T9.19 (B2): el VBO y el IBO del frame: los desplazamientos de este lote (sin datos: nada que dibujar) */
            if (s_vf.ov[i] == UINT32_MAX) continue;
            s_vf.cv = s_vf.ov[i], s_vf.cm = s_vf.om[i] != UINT32_MAX ? s_vf.om[i] : 0u, s_vf.ci = s_vf.oi[i];
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, s_vf.ib);
        }
        FASE(6);
        atributos(p, PL, &A, g->cfg.clr_blanco);
        FASE(7);
#if defined(__vita__) || defined(GXGL_VOLCADO)
        if (gxgl_volcar_lotes != 0) volcar_lote(i, p, PL, L, pal_f); /* RKO (04/12/26 21:43) — T9.13b-2a (A) */
#endif
#ifndef __vita__ /* RKO (03/12/26 01:42) — T9.11 (A): vitaGL.h no declara glGetUniformfv (diagnóstico del PC) */
        if (g->cfg.volcar_frame && g->cfg.volcar_lote == (int32_t)i) { /* diagnóstico */
            GLfloat dr[2], up[16];
            GLint l2 = glGetUniformLocation(p->prog, "u_proy[2]");
            glGetFloatv(GL_DEPTH_RANGE, dr);
            glGetUniformfv(p->prog, l2, up);
            fprintf(stderr, "gxgl: lote %u: depth range %g %g, u_proy[2] = %g %g %g %g (loc %d / %d), z_test %u\n", i, dr[0], dr[1], up[0], up[1], up[2], up[3],
                    l2, p->u_proy, L->est.z_test);
        }
#endif
#ifdef __vita__
        if (gxgl_vita_diag & GXGL_DIAG_SIN_LOTES) { /* RKO (11/12/26 10:53) — T9.19 (B): todo menos la llamada de dibujo (los borrados, las copias y la presentación, sí) */
            if (gxgl_vita_modo & 1u) glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
            continue;
        }
#endif
        if (g->n_quitar) { /* dibujo a dibujo, sin los quitados */
            uint32_t d;
            for (d = 0; d < PL->n_dib; d++) {
                const GxPaqDibujo* D = &PL->dib[d];
                if (quitado(g, D->num)) {
                    g->st.quitados++;
                    continue;
                }
                if (g->cfg.ids == 1) {
                    const uint32_t id = D->num + 1u;
                    glUniform4f(p->u_id, (float)((id >> 16) & 0xFFu) / 255.0f, (float)((id >> 8) & 0xFFu) / 255.0f, (float)(id & 0xFFu) / 255.0f, 1.0f);
                }
                glDrawElements(GL_TRIANGLES, (GLsizei)D->idx_n, GL_UNSIGNED_SHORT, GXGL_IDX_VF(PL, D->idx_ini));
                g->st.llamadas++;
            }
        } else if (g->cfg.ids == 1) {
            uint32_t d;
            for (d = 0; d < PL->n_dib; d++) {
                const GxPaqDibujo* D = &PL->dib[d];
                const uint32_t id = D->num + 1u;
                glUniform4f(p->u_id, (float)((id >> 16) & 0xFFu) / 255.0f, (float)((id >> 8) & 0xFFu) / 255.0f, (float)(id & 0xFFu) / 255.0f, 1.0f);
                glDrawElements(GL_TRIANGLES, (GLsizei)D->idx_n, GL_UNSIGNED_SHORT, GXGL_IDX_VF(PL, D->idx_ini));
                g->st.llamadas++;
            }
        } else {
            glDrawElements(GL_TRIANGLES, (GLsizei)PL->n_idx, GL_UNSIGNED_SHORT, GXGL_IDX_VF(PL, 0u));
            g->st.llamadas++;
        }
#ifdef __vita__
        if ((gxgl_vita_modo & 1u) || s_vf.activo) glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); /* RKO (04/12/26 22:06) — T9.13b-2a (A); T9.19 (B2) */
#else
        if (s_vf.activo) glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); /* T9.19 (B2) */
#endif
        FASE(8);
        if (g->cfg.volcar_frame && g->cfg.volcar_lote == (int32_t)i) { /* diagnóstico */
            uint8_t px[4];
            GLfloat cc[4];
            glReadPixels(300, (GLint)g->cfg.alto - 1 - 460, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
            glGetFloatv(GL_COLOR_CLEAR_VALUE, cc);
            fprintf(stderr, "gxgl: tras el lote %u: (300,460) = %u %u %u %u; n_idx %u n_vtx %u; borrado %g %g %g\n", i, px[0], px[1], px[2], px[3], PL->n_idx,
                    PL->n_vtx, cc[0], cc[1], cc[2]);
        }
    }
    FASE(0);
    if (gxgl_vita_fases) s_fn++;
    s_vf.activo = 0; /* T9.19 (B2): el VBO del frame, solo en el bucle de los lotes */
    if (s_ap.activo) { /* RKO (11/12/26 12:35) — T9.19 (B2): no debería pasar (una copia aparte que no llegó a hacerse: sin memoria); el EFB, borrado */
        s_ap.activo = 0;
        tras_copia(g, &A);
        borrar(g, 0, 0, (int)g->cfg.ancho, (int)g->cfg.alto, 1, 1, 1, s_ap.b4f, s_ap.b50, s_ap.b51, (s_ap.b43 & 7u) == 1u);
    }
    if (gl) gl_err(g, "frame");
    g->quitar = NULL, g->n_quitar = 0;
    g->st.ns_dibujo = ahora_ns() - t1;
    g->st.prog_vivos = g->n_prog;
    { /* RKO (03/12/26 01:34) — T9.11 (A): la memoria de las copias vivas (RGBA8) */
        const CopiaTex* ct = (const CopiaTex*)g->ctex;
        uint64_t b = (uint64_t)g->xfb_w * g->xfb_h * 4u;
        for (i = 0; i < g->n_ctex; i++) b += (uint64_t)ct[i].w * ct[i].h * 4u;
        g->st.copias_vivas = g->n_ctex, g->st.kb_copias = (uint32_t)((b + 1023u) / 1024u);
    }
    (void)pal_n;
    return rc;
}

#ifdef GXGL_SS
/* RKO (06/12/26 10:46) — T9.13c (A): la lectura con ss (gxgl.h): el FBO interno entero (un búfer propio que crece y se queda) y, de cada bloque K×K, la muestra
 * (K/2, K/2) en el ORDEN DEL EFB (fila K·y + K/2 desde arriba = la alto−1−(K·y + K/2) de GL), ya en las filas del EFB (sin dar la vuelta después) */
static uint8_t* g_ss_buf;
static size_t g_ss_cap;
static int leer_ss(GxGl* g, uint32_t w, uint32_t h, uint8_t* rgba) {
    const uint32_t K = g->ss, W = w * K, H = g->cfg.alto, m = K / 2u;
    const size_t n = (size_t)W * H * 4u;
    uint32_t x, y;
    if (w > g->ss_ancho || h > g->ss_alto) return -1;
    if (n > g_ss_cap) {
        uint8_t* nb = (uint8_t*)realloc(g_ss_buf, n);
        if (nb == NULL) return -1;
        g_ss_buf = nb, g_ss_cap = n;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, (GLsizei)W, (GLsizei)H, GL_RGBA, GL_UNSIGNED_BYTE, g_ss_buf); /* entero: el de vitaGL no respeta la «y» de origen (2a) */
    for (y = 0; y < h; y++) {
        const uint8_t* fila = g_ss_buf + (size_t)(H - 1u - (K * y + m)) * W * 4u;
        for (x = 0; x < w; x++) memcpy(rgba + ((size_t)y * w + x) * 4u, fila + (size_t)(K * x + m) * 4u, 4);
    }
    gl_err(g, "leer (ss)");
    return g->error ? -2 : 0;
}
#endif

int gxgl_leer(GxGl* g, uint32_t w, uint32_t h, uint8_t* rgba) {
    uint32_t y;
    uint8_t* fila;
#ifdef GXGL_SS
    if (g->ss > 1u && !g->cfg.sin_gl) return leer_ss(g, w, h, rgba);
#endif
    if (g->cfg.sin_gl || w > g->cfg.ancho || h > g->cfg.alto) return -1;
    glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
#ifdef __vita__
    /* RKO (04/12/26 22:11) — T9.13b-2a (A): el glReadPixels de vitaGL no respeta la «y» de origen de GL (entrega 10: la imagen salía 48 = 528 − 480
     * filas desplazada; la lectura entera, la de la autoprueba de orientación, sí va bien): se lee el FBO ENTERO (rgba tiene que medir w × alto × 4) y
     * se suben las h filas de arriba (en GL, las alto − h … alto − 1) al principio */
    glReadPixels(0, 0, (GLsizei)w, (GLsizei)g->cfg.alto, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    if (g->cfg.alto > h) memmove(rgba, rgba + (size_t)(g->cfg.alto - h) * w * 4u, (size_t)h * w * 4u);
#else
    glReadPixels(0, (GLint)(g->cfg.alto - h), (GLsizei)w, (GLsizei)h, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
#endif
    fila = (uint8_t*)malloc((size_t)w * 4u);
    if (fila == NULL) return -1;
    for (y = 0; y < h / 2u; y++) { /* la fila 0 de GL es la de abajo */
        uint8_t* a = rgba + (size_t)y * w * 4u;
        uint8_t* b = rgba + (size_t)(h - 1u - y) * w * 4u;
        memcpy(fila, a, (size_t)w * 4u), memcpy(a, b, (size_t)w * 4u), memcpy(b, fila, (size_t)w * 4u);
    }
    free(fila);
    gl_err(g, "leer");
    return g->error ? -2 : 0;
}

void gxgl_dibujos(const GxGl* g, GxGlDibCb cb, void* ud) {
    uint32_t i, d, m;
    for (i = 0; i < g->paq.n_lotes; i++) {
        const GxPaqLote* PL = &g->paq.lotes[i];
        const GxGlLote* L = &g->lotes[i];
        for (d = 0; d < PL->n_dib; d++) {
            GxGlDibInfo x;
            memset(&x, 0, sizeof x);
            x.dibujo = PL->dib[d].num, x.lote = i, x.vtx = PL->dib[d].vtx_n, x.prim = PL->dib[d].prim;
            x.clave = L->clave, x.pal_peq = (uint8_t)(L->pal == 0), x.clase = PL->clase, x.marcas = L->marcas, x.mapas = L->mapas;
            for (m = 0; m < 8; m++) {
                x.tex_fis[m] = L->tex_fis[m], x.tex_fmt[m] = L->tex_fmt[m], x.tex_w[m] = L->tex_w[m], x.tex_h[m] = L->tex_h[m];
                x.tex_mode0[m] = L->mode0[m], x.tex_niv[m] = L->niv[m];
            }
            x.est = &L->est;
            cb(ud, &x);
        }
    }
}

void gxgl_claves(const GxGl* g, GxGlClaveCb cb, void* ud) {
    uint32_t i, j;
    for (i = 0; i < g->paq.n_lotes; i++) {
        const GxGlLote* L = &g->lotes[i];
        unsigned n = 0;
        if (g->paq.lotes[i].clase != GXPAQ_TRI) continue;
        for (j = 0; j < i; j++) /* la primera vez que sale en el frame */
            if (g->paq.lotes[j].clase == GXPAQ_TRI && g->lotes[j].clave == L->clave && g->lotes[j].pal == L->pal && g->lotes[j].salida == L->salida &&
                memcmp(&g->lotes[j].forma, &L->forma, sizeof L->forma) == 0)
                break;
        if (j < i) continue;
        for (j = i; j < g->paq.n_lotes; j++)
            if (g->lotes[j].clave == L->clave && g->lotes[j].pal == L->pal && g->lotes[j].salida == L->salida) n++;
        cb(ud, L->clave, L->pal, L->salida, n);
    }
}

/* ============================================================ RKO (03/12/26 01:34) — T9.11 (A): LECTURAS, GXPeekZ, PRESENTACIÓN Y LA PRUEBA DE B ============================================================ */
/* lee w×h del FBO fbo (GL: fila 0 abajo); voltear = 1 para dar las filas de arriba abajo */
static int leer_fbo(GxGl* g, GLuint fbo, uint32_t w, uint32_t h, uint8_t* rgba, int voltear) {
    uint32_t y;
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, (GLsizei)w, (GLsizei)h, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    if (voltear) {
        uint8_t* fila = (uint8_t*)malloc((size_t)w * 4u);
        if (fila == NULL) return -1;
        for (y = 0; y < h / 2u; y++) {
            uint8_t* a = rgba + (size_t)y * w * 4u;
            uint8_t* b = rgba + (size_t)(h - 1u - y) * w * 4u;
            memcpy(fila, a, (size_t)w * 4u), memcpy(a, b, (size_t)w * 4u), memcpy(b, fila, (size_t)w * 4u);
        }
        free(fila);
    }
    glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
    gl_err(g, "leer fbo");
    return g->error ? -2 : 0;
}

int gxgl_copia_leer(GxGl* g, uint32_t fis, uint32_t* w, uint32_t* h, uint8_t* rgba, uint32_t cap) {
    const CopiaTex* ct = buscar_ctex(g, fis);
    if (fis == GXGL_FIS_XFB && g->xfb_fbo && !g->cfg.sin_gl) { /* RKO (03/12/26 01:53) — T9.11 (A): la última copia al XFB (B, AVISOS 01:53) */
        if (w) *w = g->xfb_w;
        if (h) *h = g->xfb_h;
        if (rgba == NULL) return 0;
        if ((uint64_t)g->xfb_w * g->xfb_h * 4u > cap) return -1;
        return leer_fbo(g, g->xfb_fbo, g->xfb_w, g->xfb_h, rgba, 0);
    }
    if (ct == NULL || g->cfg.sin_gl) return -1;
    if (w) *w = ct->w;
    if (h) *h = ct->h;
    if (rgba == NULL) return 0;
    if ((uint64_t)ct->w * ct->h * 4u > cap) return -1;
    return leer_fbo(g, ct->fbo, ct->w, ct->h, rgba, 0); /* la fila 0 de GL ya es la de arriba de la copia */
}

/* dibuja la Z (MODO 3) de la región de v_t (s0, t0)-(s1, t1) de z_tex en el FBO ligado, como GL_POINTS (n > 0) o un cuadro */
static int z_a_color(GxGl* g, uint32_t vw, uint32_t vh, const float* pts, uint32_t n, float s0, float t0, float s1, float t1) {
    CopiaProg* cp = cprog(g, 3u, 0u, 0);
    if (cp == NULL) return -1;
    glViewport(0, 0, (GLsizei)vw, (GLsizei)vh);
    glDisable(GL_BLEND), glDisable(GL_DEPTH_TEST), glDisable(GL_CULL_FACE), glDisable(GL_SCISSOR_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glUseProgram(cp->prog);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g->z_tex);
    glUniform1i(cp->u_efb, 0);
    if (n) {
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 16, pts);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 16, pts + 2);
        glEnableVertexAttribArray(0), glEnableVertexAttribArray(1);
        glDrawArrays(GL_POINTS, 0, (GLsizei)n);
        glDisableVertexAttribArray(0), glDisableVertexAttribArray(1);
    } else {
        cuadro(-1.0f, -1.0f, 1.0f, 1.0f, s0, t0, s1, t1);
    }
    glEnable(GL_SCISSOR_TEST);
    return 0;
}

int gxgl_leer_z(GxGl* g, uint32_t w, uint32_t h, uint8_t* rgba) {
    GLuint tex = 0, fbo = 0;
    int rc;
    if (g->cfg.sin_gl || !g->z_tex || w > g->cfg.ancho || h > g->cfg.alto) return -1;
    destino(g, &tex, &fbo, w, h);
    /* las filas 0..h−1 del EFB son las de GL alto−h..alto−1 */
    rc = z_a_color(g, w, h, NULL, 0, 0.0f, (float)(g->cfg.alto - h) / (float)g->cfg.alto, (float)w / (float)g->cfg.ancho, 1.0f);
    if (rc == 0) rc = leer_fbo(g, fbo, w, h, rgba, 1);
    glDeleteFramebuffers(1, &fbo), glDeleteTextures(1, &tex);
    glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
    glViewport(0, 0, VPW(g->cfg.ancho), (GLsizei)g->cfg.alto);
    return rc;
}

/* GXPeekZ (gxgl.h). En la GC lee la Z del EFB por la MMIO en el momento de la llamada (el SDK, GXPeekZ: 0xC8000000 | x << 2 | y << 12 | 1 << 22);
 * aquí, del EFB tras el último gxgl_frame (el backend decide qué frame: ver build/t911/orq/informe_a.md, GXPeekZ) */
int gxgl_peekz(GxGl* g, uint32_t n, const uint16_t* xy, uint32_t* z) {
    float* pts;
    uint8_t* px;
    uint32_t i;
    int rc;
    if (g->cfg.sin_gl || !g->z_tex || n == 0) return -1;
    if (g->pz_n < n) destino(g, &g->pz_tex, &g->pz_fbo, n, 1), g->pz_n = n;
    pts = (float*)malloc((size_t)n * 16u), px = (uint8_t*)malloc((size_t)n * 4u);
    if (pts == NULL || px == NULL) return free(pts), free(px), -1;
    for (i = 0; i < n; i++) {
        const float x = ((float)xy[2u * i] + 0.5f) * g->cfg.esc_x, y = ((float)xy[2u * i + 1u] + 0.5f) * g->cfg.esc_y;
        pts[4u * i] = (2.0f * (float)i + 1.0f) / (float)g->pz_n - 1.0f, pts[4u * i + 1u] = 0.0f;
        pts[4u * i + 2u] = x / (float)g->cfg.ancho, pts[4u * i + 3u] = 1.0f - y / (float)g->cfg.alto;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, g->pz_fbo);
    rc = z_a_color(g, g->pz_n, 1, pts, n, 0, 0, 0, 0);
    if (rc == 0) rc = leer_fbo(g, g->pz_fbo, n, 1, px, 0);
    for (i = 0; rc == 0 && i < n; i++) z[i] = (uint32_t)px[4u * i] << 16 | (uint32_t)px[4u * i + 1u] << 8 | px[4u * i + 2u];
    free(pts), free(px);
    glViewport(0, 0, VPW(g->cfg.ancho), (GLsizei)g->cfg.alto);
    return rc;
}

/* RKO (03/12/26 02:06) — T9.11 (A): GXPeekZ en su punto del frame (gxgl.h) */
int gxgl_peekz_pedir(GxGl* g, uint32_t dibujo, uint32_t n, const uint16_t* xy) {
    if (n == 0 || n > 64u || !g->z_tex) return -1;
    memcpy(g->pz_xy, xy, (size_t)n * 2u * sizeof *xy);
    g->pz_dib = dibujo, g->pz_pedidos = n, g->pz_hechos = 0;
    return 0;
}
const uint32_t* gxgl_peekz_resultado(const GxGl* g, uint32_t* n) {
    if (n) *n = g->pz_hechos;
    return g->pz_hechos ? g->pz_z : NULL;
}

int gxgl_presentar(GxGl* g, uint32_t ancho, uint32_t alto, int lineal, uint8_t* rgba) {
    GLuint src;
    uint32_t sw, sh, w, h;
    float s1, tt, tb;
    CopiaProg* cp;
    if (g->cfg.sin_gl || !ancho || !alto) return -1;
    if (g->cfg.xfb && g->xfb_tex) { /* la última copia al XFB: fila 0 de GL = la de arriba */
        src = g->xfb_tex, sw = g->xfb_w, sh = g->xfb_h, s1 = 1.0f, tt = 0.0f, tb = 1.0f;
    } else { /* sin XFB: los 640×480 lógicos del EFB (lo que aurora presenta) */
        int32_t rc[4];
        gxgl_copia_rect(0, 0, GXGL_LOG_ANCHO, GXGL_LOG_ALTO, g->cfg.ancho, g->cfg.alto, g->cfg.esc_x, g->cfg.esc_y, rc);
        src = g->efb_tex, sw = (uint32_t)rc[2], sh = (uint32_t)rc[3];
        s1 = (float)sw / (float)g->cfg.ancho, tt = 1.0f, tb = 1.0f - (float)sh / (float)g->cfg.alto;
    }
    if (!sw || !sh) return -1;
    /* el aspecto del EFB físico (4:3 a 725×544; el de la pantalla en 16:9 → 1:1): centrado con barras negras */
    if ((double)ancho * sh > (double)alto * sw) h = alto, w = (uint32_t)((double)alto * sw / sh + 0.5);
    else w = ancho, h = (uint32_t)((double)ancho * sh / sw + 0.5);
    if (g->pant_w != ancho || g->pant_h != alto || !g->pant_tex) destino(g, &g->pant_tex, &g->pant_fbo, ancho, alto), g->pant_w = ancho, g->pant_h = alto;
    if ((cp = cprog(g, 2u, 0u, 0)) == NULL) return -1;
    glBindFramebuffer(GL_FRAMEBUFFER, g->pant_fbo);
    glDisable(GL_SCISSOR_TEST), glDisable(GL_BLEND), glDisable(GL_DEPTH_TEST), glDisable(GL_CULL_FACE);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glViewport(0, 0, (GLsizei)ancho, (GLsizei)alto);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f), glClear(GL_COLOR_BUFFER_BIT);
    glViewport((GLint)((ancho - w) / 2u), (GLint)((alto - h) / 2u), VPW(w), VPH(h)); /* T9.19 (B): VPH */
    glUseProgram(cp->prog);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, src);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, lineal ? GL_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, lineal ? GL_LINEAR : GL_NEAREST);
    glUniform1i(cp->u_efb, 0);
    cuadro(-1.0f, -1.0f, VP_X1(w), VP_Y1(h), 0.0f, tb, s1, tt); /* T9.19 (B): VP_Y1 */
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glEnable(GL_SCISSOR_TEST);
    glViewport(0, 0, VPW(g->cfg.ancho), (GLsizei)g->cfg.alto);
    if (rgba) return leer_fbo(g, g->pant_fbo, ancho, alto, rgba, 1);
    glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
    return 0;
}

#ifdef GXGL_SS
/* RKO (06/12/26 11:11) — T9.13c (A): olvida las copias del EFB hechas (texturas por física y la lista de destinos vistos), como un GxGl recién
 * iniciado: para leer otra pasada de la misma .dff (banco_gl «doble=1») sin que el primer frame lea una copia del último de la pasada anterior */
void gxgl_copias_olvidar(GxGl* g) {
    /* RKO (06/12/26 12:12) — T9.13c (A): SIN borrar nada de GL (orq 12:08, la PSTV murió al pasar a la vuelta 1: vitaGL borra en diferido y el
     * glTexImage2D de la copia nueva no encontró memoria —gpu_alloc_texture NULL y write_rgba8888 a 0x80000, volcado orq/pstv_a3_crash—): las texturas se quedan,
     * marcadas como olvidadas (buscar_ctex no las ve) y hacer_copia las reutiliza para la primera copia nueva del mismo tamaño */
    CopiaTex* ct = (CopiaTex*)g->ctex;
    uint32_t i;
    for (i = 0; i < g->n_ctex; i++) ct[i].fis = GXGL_CT_OLVIDADA;
    g->n_copias_dst = 0;
}

/* RKO (08/12/26 15:55) — T9.16a (B): EL TAMAÑO DEL EFB EN CALIENTE (gxgl.h, gxgl_cambiar_tam; el menú de la Vita: resolución, aspecto y ss). Como un GxGl
 * recién iniciado con ese tamaño en lo que depende de él (EFB, Z, copias del EFB y XFB BORRADOS); lo demás (programas, texturas de gxtex, caché de DL,
 * pantalla de gxgl_presentar) se queda. Nada se borra antes de saber que cabe: vitaGL libera en diferido (T9.13c), la memoria vieja aún cuenta y el
 * control pide sitio para el EFB nuevo + las copias que se van a rehacer + GXGL_SS_RESERVA_KIB. Fuera de GXGL_SS (el PC de siempre) no existe: el
 * objeto de gxgl.c del PC no cambia. */
int gxgl_cambiar_tam(GxGl* g, uint32_t ancho, uint32_t alto, float esc_x, float esc_y, int ancho169, unsigned ss) {
    const GxGlCfg cfg0 = g->cfg;
    const uint32_t ss0 = g->ss, sa0 = g->ss_ancho, sh0 = g->ss_alto;
    CopiaTex* ct = (CopiaTex*)g->ctex;
    uint64_t b_copias = 0;
    uint32_t i;
    char av0[sizeof g->ss_aviso];
    if (!ancho || !alto || !(esc_x > 0.0f) || !(esc_y > 0.0f)) return -1;
    memcpy(av0, g->ss_aviso, sizeof av0);
    for (i = 0; i < g->n_ctex; i++) b_copias += (uint64_t)ct[i].w * ct[i].h * 4u;
    if (g->xfb_tex) b_copias += (uint64_t)g->xfb_w * g->xfb_h * 4u;
    g->cfg.ancho = ancho, g->cfg.alto = alto, g->cfg.esc_x = esc_x, g->cfg.esc_y = esc_y, g->cfg.ancho169 = (uint8_t)(ancho169 != 0), g->cfg.ss = (uint8_t)ss;
    ss_preparar(g); /* de aquí en adelante g->cfg tiene el tamaño INTERNO (×ss), con su control de memoria */
#ifdef __vita__
    {
        const uint64_t nec = (uint64_t)g->cfg.ancho * g->cfg.alto * 8u + b_copias + (uint64_t)GXGL_SS_RESERVA_KIB * 1024u;
        const uint64_t libre = (uint64_t)vglMemFree(VGL_MEM_VRAM);
        if (!g->cfg.sin_gl && nec > libre) { /* no cabe: todo como estaba */
            g->cfg = cfg0, g->ss = ss0, g->ss_ancho = sa0, g->ss_alto = sh0;
            memcpy(g->ss_aviso, av0, sizeof av0);
            return -2;
        }
    }
#else
    (void)cfg0, (void)ss0, (void)sa0, (void)sh0, (void)b_copias;
#endif
    if (g->cfg.sin_gl) return 0;
    /* lo que depende del tamaño, fuera */
    for (i = 0; i < g->n_ctex; i++) glDeleteFramebuffers(1, &ct[i].fbo), glDeleteTextures(1, &ct[i].tex);
    g->n_ctex = 0, g->n_copias_dst = 0;
    if (g->xfb_fbo) glDeleteFramebuffers(1, &g->xfb_fbo), glDeleteTextures(1, &g->xfb_tex);
    g->xfb_fbo = g->xfb_tex = 0, g->xfb_w = g->xfb_h = 0, g->xfb_frame = 0;
    if (g->efb_tex) glDeleteTextures(1, &g->efb_tex), g->efb_tex = 0;
    if (g->z_tex) glDeleteTextures(1, &g->z_tex), g->z_tex = 0;
    if (g->rb_z) glDeleteRenderbuffers(1, &g->rb_z), g->rb_z = 0;
    /* y otra vez, como gxgl_iniciar (el mismo FBO) */
    glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
    glGenTextures(1, &g->efb_tex), glBindTexture(GL_TEXTURE_2D, g->efb_tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, (GLsizei)g->cfg.ancho, (GLsizei)g->cfg.alto, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g->efb_tex, 0);
    if (g->efb_tex < g_tp_n) g_tp[g->efb_tex].mode0 = 0xFFFFFFFFu;
    if (g->cfg.z_legible && !g->cfg.z_aurora) {
        glGenTextures(1, &g->z_tex), glBindTexture(GL_TEXTURE_2D, g->z_tex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_STENCIL_OES, (GLsizei)g->cfg.ancho, (GLsizei)g->cfg.alto, 0, GL_DEPTH_STENCIL_OES, GL_UNSIGNED_INT_24_8_OES,
                     NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, g->z_tex, 0);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, GL_TEXTURE_2D, g->z_tex, 0);
        if (g->z_tex < g_tp_n) g_tp[g->z_tex].mode0 = 0xFFFFFFFFu;
    } else {
        glGenRenderbuffers(1, &g->rb_z), glBindRenderbuffer(GL_RENDERBUFFER, g->rb_z);
        glRenderbufferStorage(GL_RENDERBUFFER, g->cfg.z_aurora ? 0x8CACu : GL_DEPTH_COMPONENT24_OES, (GLsizei)g->cfg.ancho, (GLsizei)g->cfg.alto);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, g->rb_z);
    }
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) return -3;
    glViewport(0, 0, VPW(g->cfg.ancho), (GLsizei)g->cfg.alto);
    gl_err(g, "cambiar_tam");
    return g->error ? -4 : 0;
}
#endif

/* RKO (03/12/26 01:41) — T9.11 (A): la captura NATIVA de aurora (gxgl.h, gxgl_captura_aurora) */
int gxgl_captura_aurora(GxGl* g, uint8_t* rgba, uint32_t* w, uint32_t* h) {
    int32_t rc[4];
    uint32_t W, H, dw = 0, dh = 0, x, y;
    Suceso s;
    Aplicado A;
    uint8_t* d;
    GxGlCopiaCb cb = g->cfg.cb_copia;
    const uint8_t copias = g->cfg.copias;
    const uint32_t FIS = 0xFFFFFFE0u; /* un destino que no es de la RAM (como g_destino_nativa de aurora_comun.cpp) */
    if (g->cfg.sin_gl) return -1;
#ifdef GXGL_SS
    if (g->ss > 1u) return -1; /* RKO (06/12/26 10:46) — T9.13c (A): la captura de aurora (diagnóstico del PC, escala < 1) no va con ss */
#endif
    gxgl_copia_rect(0, 0, GXGL_LOG_ANCHO, GXGL_LOG_ALTO, g->cfg.ancho, g->cfg.alto, g->cfg.esc_x, g->cfg.esc_y, rc);
    W = (uint32_t)rc[2], H = (uint32_t)rc[3];
    if (w) *w = W;
    if (h) *h = H;
    if (W >= GXGL_LOG_ANCHO && H >= GXGL_LOG_ALTO) return gxgl_leer(g, W, H, rgba); /* sin reducción: la copia es 1:1 con el EFB */
    /* con reducción (escala < 1): copia de 640×480 lógicos con mipmap a un destino de W×H lógicos, que con la «interna» se escala otra vez
     * (aurora copy_tex + scale_copy_dst: lround(W·esc) × lround(H·esc)), y el readback lo lleva a W×H por punto (copy_pack.cpp source_coord) */
    memset(&s, 0, sizeof s);
    s.c.x = 0, s.c.y = 0, s.c.ancho = GXGL_LOG_ANCHO, s.c.alto = GXGL_LOG_ALTO, s.c.dst_ancho = W, s.c.dst_alto = H, s.c.mip = 1, s.c.fmt = 6, s.c.fis = FIS;
    s.c.cpv = (1u << 9) | 3u; /* mipmap, pinza arriba y abajo, sin borrar */
    memset(&A, 0, sizeof A);
    {
        const uint8_t bg = g->cfg.bilineal_gpu;
        g->cfg.cb_copia = NULL, g->cfg.copias = 1, g->cfg.bilineal_gpu = 1; /* la de aurora usa el filtro de la GPU */
        hacer_copia(g, &s, &A);
        g->cfg.cb_copia = cb, g->cfg.copias = copias, g->cfg.bilineal_gpu = bg;
    }
    if (gxgl_copia_leer(g, FIS, &dw, &dh, NULL, 0) != 0 || (d = (uint8_t*)malloc((size_t)dw * dh * 4u)) == NULL) return -1;
    if (gxgl_copia_leer(g, FIS, NULL, NULL, d, dw * dh * 4u) != 0) return free(d), -1;
    for (y = 0; y < H; y++) {
        const uint32_t sy = ((2u * y + 1u) * dh) / (2u * H) < dh - 1u ? ((2u * y + 1u) * dh) / (2u * H) : dh - 1u;
        for (x = 0; x < W; x++) {
            const uint32_t sx = ((2u * x + 1u) * dw) / (2u * W) < dw - 1u ? ((2u * x + 1u) * dw) / (2u * W) : dw - 1u;
            memcpy(rgba + ((size_t)y * W + x) * 4u, d + ((size_t)sy * dw + sx) * 4u, 4);
        }
    }
    free(d);
    return 0;
}

/* la prueba del oráculo de B (gxgl.h): sube el EFB, hace la copia de bp[] por hacer_copia y lee el resultado */
int gxgl_copia_probar(GxGl* g, const uint32_t bp[256], const uint8_t* rgba, const uint32_t* z24, uint32_t W, uint32_t H, uint8_t* dst, uint32_t* DW,
                      uint32_t* DH, uint8_t* rgba_tras, uint32_t* z_tras) {
    GxRegFile* rf;
    Suceso s;
    Aplicado A;
    uint8_t* tmp;
    uint32_t y, x, k;
    int rc = 0;
    if (g->cfg.sin_gl || W != g->cfg.ancho || H != g->cfg.alto || ((z24 || z_tras) && !g->z_tex)) return -1;
    if ((rf = (GxRegFile*)calloc(1, sizeof *rf)) == NULL || (tmp = (uint8_t*)malloc((size_t)W * H * 4u)) == NULL) return free(rf), -1;
    memcpy(rf->bp, bp, sizeof rf->bp);
    for (y = 0; y < H; y++) memcpy(tmp + (size_t)(H - 1u - y) * W * 4u, rgba + (size_t)y * W * 4u, (size_t)W * 4u);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g->efb_tex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, (GLsizei)W, (GLsizei)H, GL_RGBA, GL_UNSIGNED_BYTE, tmp);
    if (z24) {
        uint32_t* zt = (uint32_t*)(void*)tmp;
        for (y = 0; y < H; y++)
            for (x = 0; x < W; x++) zt[(size_t)(H - 1u - y) * W + x] = (z24[(size_t)y * W + x] & 0xFFFFFFu) << 8;
        glBindTexture(GL_TEXTURE_2D, g->z_tex);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, (GLsizei)W, (GLsizei)H, GL_DEPTH_STENCIL_OES, GL_UNSIGNED_INT_24_8_OES, zt);
    }
    gl_err(g, "copia_probar: subir el EFB");
    memset(&s, 0, sizeof s);
    gxestado_copia(rf, bp[0x52], &s.c);
    s.bp40 = bp[0x40], s.bp41 = bp[0x41], s.bp43 = bp[0x43], s.bp4f = bp[0x4F], s.bp50 = bp[0x50], s.bp51 = bp[0x51];
    for (k = 0; k < 12u; k++) s.bpc[k] = bp[BPC[k]];
    memset(&A, 0, sizeof A);
    glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
    hacer_copia(g, &s, &A);
    if (s.c.pantalla) {
        if (DW) *DW = g->xfb_w;
        if (DH) *DH = g->xfb_h;
        if (dst && g->xfb_fbo) rc = leer_fbo(g, g->xfb_fbo, g->xfb_w, g->xfb_h, dst, 0);
    } else {
        uint32_t w = 0, h = 0;
        gxgl_copia_dst(s.c.dst_ancho, s.c.dst_alto, g->cfg.esc_x, g->cfg.esc_y, &w, &h);
        if (DW) *DW = w;
        if (DH) *DH = h;
        if (dst && gxgl_copia_leer(g, s.c.fis, NULL, NULL, dst, w * h * 4u) != 0) rc = -3;
    }
    if (rc == 0 && rgba_tras) rc = gxgl_leer(g, W, H, rgba_tras);
    if (rc == 0 && z_tras) {
        rc = gxgl_leer_z(g, W, H, tmp);
        for (k = 0; rc == 0 && k < W * H; k++) z_tras[k] = (uint32_t)tmp[4u * k] << 16 | (uint32_t)tmp[4u * k + 1u] << 8 | tmp[4u * k + 2u];
    }
    free(tmp), free(rf);
    gl_err(g, "copia_probar");
    return rc ? rc : g->error ? -2 : 0;
}
