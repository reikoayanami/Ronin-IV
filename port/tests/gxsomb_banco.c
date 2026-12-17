/* RKO (02/12/26 19:03) — T9.10b (B): gxsomb_banco, el BANCO GLES2 SIN VENTANA de los sombreadores de gxsomb (build/t910b/REGLAS.md, punto 2): los textos
 * GLSL ES 1.00 de A (port/src/gfx/gxsomb.h, con el prólogo de BANCO) compilados en Mesa sobre EGL sin superficie (EGL_MESA_platform_surfaceless:
 * radeonsi o, con LIBGL_ALWAYS_SOFTWARE=1, llvmpipe), frente a la referencia en C de gxtev (gxtev_pixel / gxtev_vertice, el contrato de gxtev.h).
 * Nunca abre ventana ni pantalla: un FBO RGBA8 para el píxel y transform feedback para el vértice.
 *
 *   gxsomb_banco [--semilla S] [--n N] [--bancos M] [--vmax V] [--rep K] [--difs K] [--lista FICH] FICHERO.dff…
 *   gxsomb_banco --sintetico N [--semilla S] [--difs K]
 *
 * PÍXEL. Cada dibujo (o caso sintético) es una FILA del FBO de W = 32 píxeles (un caso por píxel): sus entradas (texel de cada etapa ANTES del
 *   swap, ras0, ras1, z de 24 bits, x) van a la textura de datos de 20 × H (fila = caso; disposición de AVISOS 18:59 y gxsomb.h) y sus valores a
 *   u_f (gxsomb_unif_frag). Casos: N al azar + 8 de borde (0/255, z 0/0xFFFFFF/den = 0, x 0/639) y, por cada uno de M bancos MUTADOS (registros
 *   s11 con −1024/1023/−1/0 y konst al azar), otra fila. Tres pasadas por lote de filas: modo 0 (rgba sin descartar), modo 1 (descartado,
 *   alfa_efb) y modo 2 (rgba con el discard de producción sobre un color de borrado centinela: lo descartado tiene que quedar centinela).
 *   Todo bit a bit frente a gxtev_pixel. Única excepción del criterio: la niebla (±1 en rgb, y solo si la niebla actúa: el mismo píxel sin
 *   niebla en la referencia da otro rgb) — se cuenta aparte (pix_niebla1) y no es fallo.
 * VÉRTICE. Los vértices reales de cada dibujo (hasta V; como gxtev_red: VAT, NBT, colores, matrices por valor desde XF con PNMTXIDX/TEXnMTXIDX
 *   o CP 0x30/0x40) con sus matrices en la paleta (u_pal, por valor) y los atributos de gxsomb.h; el sombreador de vértices de banco escribe
 *   v_b_* y el transform feedback los recoge sin rasterizar. Frente a gxtev_vertice se mide, por campo, la diferencia en ULP y su EFECTO: los
 *   colores cuantizados a 8 bits (floor(sat(c)·255 + 0.5), lo que verá el TEV), las coordenadas de textura en fracción de TEXEL de la textura
 *   que muestrea la etapa que las usa (BP 0x88/0xA8 + m: ancho y alto) y la posición en píxeles de pantalla (proyección XF 0x1020-0x1026 y
 *   escala del viewport XF 0x101A/0x101B).
 * CLAVE. Misma clave (gxtev_clave) ⇒ el mismo texto en los 6 (GLSL vértice y fragmento, de producción y de banco, CG vértice y fragmento): se
 *   regeneran en cada acierto de la caché y se comparan; se cuentan los textos distintos. Se compila una vez por clave.
 * --sintetico N: registros al azar con TODO (los de gxtev_red: 1-16 etapas, todos los op/COMP/bias/escala/clamp/destino, ksel, swaps, alpha
 *   compare, niebla de todos los tipos con y sin rango, alfa de destino, canales con todas las difusas/atenuaciones y 8 luces, texgens de todos
 *   los tipos y filas con y sin dual tex/normalizar, emboss) con entradas y vértices al azar.
 * Salida (stdout, TSV): una línea por .dff y el total; luego el bloque de ULP/efecto del vértice. Primeras diferencias por stderr.
 * Código: 0 todo igual (vértice: ver criterio en el bloque); 1 alguna diferencia; 77 sin EGL/GLES o sin .dff. */
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "dff.h"
#include "gxdec.h"
#include "gxestado.h"
#include "gxpaq_oraculo.h"
#include "gxsomb.h"
#include "gxtev.h"

#define W_FILA 32u      /* casos por fila del FBO */
#define NBORDE 10u      /* casos de borde por fila (pix_borde) */
#define MAX_FILAS 512u  /* filas por lote (20 × W·MAX_FILAS = 20 × 16384 en la textura de datos) */
#define MAX_VLOTE 65536u
#define NVARY 12u       /* v_b_pos, v_b_nrm, v_b_clr0, v_b_clr1, v_b_tg0-7 */
#define MAX_PAL GXSOMB_PALETA_DEF /* paleta del banco (matrices distintas por trozo de dibujo): la de producción */

/* ---- azar (semilla fija; el de gxtev_red) ---- */
static uint64_t g_s = 0x9E3779B97F4A7C15ull;
static uint32_t az(void) {
    g_s = g_s * 6364136223846793005ull + 1442695040888963407ull;
    return (uint32_t)(g_s >> 33);
}
static uint32_t azn(uint32_t n) { return n ? az() % n : 0; }
static uint8_t azb(void) {
    const uint32_t q = azn(16);
    return q == 0 ? 0 : q == 1 ? 255 : q == 2 ? 128 : q == 3 ? 1 : (uint8_t)az();
}

/* ---- cuentas ---- */
typedef struct Cuentas {
    uint64_t frames, dibujos, filas, pix, pix_dif, pix_niebla1, desc_dif, efb_dif, centinela_dif, pix_con_niebla;
    uint64_t vtx, vtx_bit, claves, texto_dif, cuerpo_dif, mut_bancos, pix_saltados;
} Cuentas;
static Cuentas C, T;
static const char* g_dff = "";
static int g_primera, g_max_difs = 1;
static unsigned g_n = 16, g_bancos = 2, g_vmax = 64, g_rep = 0;

/* ULP y efecto del vértice (acumulado en todo el pase) */
enum { F_POS, F_NRM, F_CLR, F_TEX, F_N };
static const char* const g_fnom[F_N] = {"pos", "nrm", "clr", "tex"};
#define NB 8
static const char* const g_bnom[NB] = {"0", "1", "2", "3-4", "5-16", "17-256", ">256", "nan/inf"};
typedef struct Ulp {
    uint64_t hist[F_N][NB];
    uint64_t max[F_N];
    uint64_t q8[3];            /* colores usados cuantizados: Δ 0, 1, > 1 */
    uint64_t q8_usados;
    double tex_texel_max;      /* máx. |Δ| en texeles (s/q·ancho, t/q·alto) */
    uint64_t tex_n, tex_hist[5]; /* < 1/4096, < 1/1024, < 1/256, < 1/16, ≥ 1/16 texel */
    uint64_t tex_lejos;          /* |s/q| o |t/q| > 16: sin juzgar */
    double pos_px_max;         /* máx. |Δ| en píxeles de pantalla */
    uint64_t pos_n, pos_hist[4]; /* < 1/1024, < 1/256, < 1/16, ≥ 1/16 px */
    uint64_t pos_fuera;          /* fuera de la pantalla: sin juzgar */
} Ulp;
static Ulp U;

/* ============================================================ EGL / GLES ============================================================ */
static GLuint g_fbo, g_rb, g_dat, g_vs_pix, g_tfb, g_vbo, g_qbo;
static int egl_iniciar(void) {
    PFNEGLGETPLATFORMDISPLAYEXTPROC gpd = (PFNEGLGETPLATFORMDISPLAYEXTPROC)eglGetProcAddress("eglGetPlatformDisplayEXT");
    EGLDisplay dpy = gpd ? gpd(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, NULL) : EGL_NO_DISPLAY;
    const EGLint at[] = {EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT, EGL_NONE};
    const EGLint ca[] = {EGL_CONTEXT_MAJOR_VERSION, 3, EGL_NONE};
    EGLConfig cfg;
    EGLContext ctx;
    EGLint n = 0;
    if (dpy == EGL_NO_DISPLAY || !eglInitialize(dpy, NULL, NULL)) return 0;
    if (!eglChooseConfig(dpy, at, &cfg, 1, &n) || n < 1) return 0;
    if (!eglBindAPI(EGL_OPENGL_ES_API)) return 0;
    ctx = eglCreateContext(dpy, cfg, EGL_NO_CONTEXT, ca);
    if (ctx == EGL_NO_CONTEXT || !eglMakeCurrent(dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, ctx)) return 0;
    fprintf(stderr, "gxsomb_banco: %s (%s)\n", (const char*)glGetString(GL_RENDERER), (const char*)glGetString(GL_VERSION));
    /* FBO RGBA8 de W_FILA × MAX_FILAS */
    glGenFramebuffers(1, &g_fbo), glBindFramebuffer(GL_FRAMEBUFFER, g_fbo);
    glGenRenderbuffers(1, &g_rb), glBindRenderbuffer(GL_RENDERBUFFER, g_rb);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, W_FILA, MAX_FILAS);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, g_rb);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) return 0;
    /* textura de datos (RGBA8, NEAREST, sin mipmaps) */
    glGenTextures(1, &g_dat), glActiveTexture(GL_TEXTURE0), glBindTexture(GL_TEXTURE_2D, g_dat);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1), glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glGenBuffers(1, &g_tfb), glGenBuffers(1, &g_vbo), glGenBuffers(1, &g_qbo);
    {   /* el cuadrado que cubre la fila (pasada del píxel) */
        static const float q[6] = {-1, -1, 3, -1, -1, 3};
        glBindBuffer(GL_ARRAY_BUFFER, g_qbo), glBufferData(GL_ARRAY_BUFFER, sizeof q, q, GL_STATIC_DRAW);
    }
    glDisable(GL_DITHER), glDisable(GL_BLEND), glDisable(GL_DEPTH_TEST);
    return glGetError() == GL_NO_ERROR;
}

static GLuint compilar(GLenum t, const char* s, const char* que) {
    GLuint h = glCreateShader(t);
    GLint ok = 0;
    glShaderSource(h, 1, &s, NULL), glCompileShader(h), glGetShaderiv(h, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        static char log[8192];
        glGetShaderInfoLog(h, sizeof log, NULL, log);
        fprintf(stderr, "gxsomb_banco: no compila (%s):\n%s\n---- texto:\n%s\n", que, log, s);
        return 0;
    }
    return h;
}
static GLuint enlazar(GLuint vs, GLuint fs, int tf) {
    static const char* const vn[NVARY] = {"v_b_pos", "v_b_nrm", "v_b_clr0", "v_b_clr1", "v_b_tg0", "v_b_tg1",
                                          "v_b_tg2", "v_b_tg3", "v_b_tg4", "v_b_tg5", "v_b_tg6", "v_b_tg7"};
    GLuint p = glCreateProgram();
    GLint ok = 0;
    glAttachShader(p, vs), glAttachShader(p, fs);
    if (!tf) glBindAttribLocation(p, 0, "a_q");
    else glTransformFeedbackVaryings(p, NVARY, vn, GL_INTERLEAVED_ATTRIBS);
    glLinkProgram(p), glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        static char log[8192];
        glGetProgramInfoLog(p, sizeof log, NULL, log);
        fprintf(stderr, "gxsomb_banco: no enlaza: %s\n", log);
        return 0;
    }
    return p;
}

/* ============================================================ LA CACHÉ DE PROGRAMAS ============================================================ */
#define TXT_MAX (1u << 17)
enum { T_GV, T_GF, T_BV, T_BF, T_CV, T_CF, T_N }; /* GLSL prod. vért./frag., GLSL banco vért./frag., CG vért./frag. */
typedef struct Prog {
    uint64_t h;
    GxTevForma forma;
    uint64_t th[T_N];       /* hash de cada texto */
    GLuint pix, vtx;        /* programas de banco */
    GLint u_f, u_banco, u_dat, u_v, u_pal, at[16];
    GxSombDisp disp;
} Prog;
static Prog** g_prog; /* uno a uno (las filas y los trozos guardan punteros: nada de realloc del bloque) */
static uint32_t g_nprog, g_capprog;
static uint64_t fnv(uint64_t h, const void* p, size_t n) {
    size_t i;
    for (i = 0; i < n; i++) h = (h ^ ((const uint8_t*)p)[i]) * 0x100000001b3ull;
    return h;
}
/* textos distintos por tipo: conjunto de hashes */
static uint64_t* g_tset[T_N];
static uint32_t g_tset_n[T_N], g_tset_cap[T_N];
static void tset_meter(unsigned t, uint64_t h) {
    uint32_t i;
    for (i = 0; i < g_tset_n[t]; i++) if (g_tset[t][i] == h) return;
    if (g_tset_n[t] == g_tset_cap[t]) g_tset[t] = (uint64_t*)realloc(g_tset[t], (g_tset_cap[t] = g_tset_cap[t] ? 2u * g_tset_cap[t] : 256u) * 8u);
    g_tset[t][g_tset_n[t]++] = h;
}
static char g_txt[T_N][TXT_MAX];
static int generar(const GxTevForma* f) {
    GxSombOpc o;
    unsigned t;
    for (t = 0; t < T_N; t++) {
        int n;
        memset(&o, 0, sizeof o);
        o.lenguaje = (t >= T_CV) ? GXSOMB_CG : GXSOMB_GLSL;
        o.banco = (t == T_BV || t == T_BF);
        o.max_paleta = MAX_PAL;
        n = gxsomb_texto(f, &o, (t & 1) ? GXSOMB_FRAG : GXSOMB_VERT, g_txt[t], TXT_MAX);
        if (n < 0 || (unsigned)n >= TXT_MAX) return fprintf(stderr, "gxsomb_banco: texto %u demasiado largo (%d)\n", t, n), 0;
    }
    return 1;
}
static const char* const g_vs_pix_txt = "#version 100\nattribute highp vec2 a_q;\nvoid main() { gl_Position = vec4(a_q, 0.0, 1.0); }\n";
static const char* const g_atnom[16] = {"a_pos", "a_nrm", "a_bin", "a_tan", "a_clr0", "a_clr1", "a_tex0", "a_tex1",
                                         "a_tex2", "a_tex3", "a_tex4", "a_tex5", "a_tex6", "a_tex7", "a_mpn", "a_mtg0"};
static Prog* programa(const GxTevDesc* d) {
    const uint64_t h = gxtev_clave(d);
    uint32_t i;
    unsigned t;
    for (i = 0; i < g_nprog; i++)
        if (g_prog[i]->h == h && memcmp(&g_prog[i]->forma, &d->forma, sizeof d->forma) == 0) {
            /* acierto: los 6 textos tienen que salir iguales (misma forma ⇒ mismo texto) */
            if (!generar(&d->forma)) return NULL;
            for (t = 0; t < T_N; t++)
                if (fnv(0xcbf29ce484222325ull, g_txt[t], strlen(g_txt[t])) != g_prog[i]->th[t]) C.texto_dif++;
            return g_prog[i];
        }
    if (!generar(&d->forma)) return NULL;
    if (g_nprog == g_capprog) g_prog = (Prog**)realloc(g_prog, (g_capprog = g_capprog ? 2u * g_capprog : 64u) * sizeof *g_prog);
    {
        Prog* p = g_prog[g_nprog] = (Prog*)malloc(sizeof *p);
        GLuint fs, vs, fs2;
        memset(p, 0, sizeof *p);
        p->h = h, p->forma = d->forma;
        for (t = 0; t < T_N; t++) p->th[t] = fnv(0xcbf29ce484222325ull, g_txt[t], strlen(g_txt[t])), tset_meter(t, p->th[t]);
        {
            GxSombOpc o;
            memset(&o, 0, sizeof o), o.lenguaje = GXSOMB_GLSL, o.banco = 1, o.max_paleta = MAX_PAL;
            gxsomb_disposicion(&d->forma, &o, &p->disp);
        }
        /* el CUERPO es el mismo texto en producción y en banco (fragmento y vértice) */
        {
            static const unsigned par[2][2] = {{T_GF, T_BF}, {T_GV, T_BV}};
            unsigned q;
            for (q = 0; q < 2; q++) {
                size_t i0, l0, i1, l1;
                if (gxsomb_cuerpo(g_txt[par[q][0]], &i0, &l0) < 0 || gxsomb_cuerpo(g_txt[par[q][1]], &i1, &l1) < 0 || l0 != l1 ||
                    memcmp(g_txt[par[q][0]] + i0, g_txt[par[q][1]] + i1, l0) != 0)
                    C.cuerpo_dif++;
            }
        }
        if (!g_vs_pix && !(g_vs_pix = compilar(GL_VERTEX_SHADER, g_vs_pix_txt, "vs del píxel"))) return NULL;
        if (!(fs = compilar(GL_FRAGMENT_SHADER, g_txt[T_BF], "fragmento de banco"))) return NULL;
        if (!(p->pix = enlazar(g_vs_pix, fs, 0))) return NULL;
        if (!(vs = compilar(GL_VERTEX_SHADER, g_txt[T_BV], "vértice de banco"))) return NULL;
        {
            static char ftriv[4096];
            gxsomb_texto_banco_vtx_frag(ftriv, sizeof ftriv);
            if (!(fs2 = compilar(GL_FRAGMENT_SHADER, ftriv, "fragmento trivial del vértice"))) return NULL;
        }
        if (!(p->vtx = enlazar(vs, fs2, 1))) return NULL;
        /* los de producción también tienen que compilar (no se ejecutan aquí: sus entradas son del backend, 10c)
         * RKO (02/12/26 20:08) — T9.10b (R): y ENLAZAR juntos (los varyings v_t* / v_c* del vértice y del fragmento tienen que casar en nombre y
         * tipo, y el total de atributos y varyings caber); compilar cada uno por separado no lo ve */
        {
            GLuint a = compilar(GL_VERTEX_SHADER, g_txt[T_GV], "vértice de producción"), b = compilar(GL_FRAGMENT_SHADER, g_txt[T_GF], "fragmento de producción");
            GLuint pp;
            if (!a || !b) return NULL;
            pp = enlazar(a, b, 0);
            glDeleteShader(a), glDeleteShader(b);
            if (!pp) return NULL;
            glDeleteProgram(pp);
        }
        glDeleteShader(fs), glDeleteShader(vs), glDeleteShader(fs2);
        p->u_f = glGetUniformLocation(p->pix, "u_f");
        p->u_banco = glGetUniformLocation(p->pix, "u_banco");
        p->u_dat = glGetUniformLocation(p->pix, "u_banco_dat");
        p->u_v = glGetUniformLocation(p->vtx, "u_v");
        p->u_pal = glGetUniformLocation(p->vtx, "u_pal");
        for (t = 0; t < 16; t++) p->at[t] = glGetAttribLocation(p->vtx, g_atnom[t]);
        C.claves++;
        g_nprog++;
        return p;
    }
}
static GLint at_mtg1(const Prog* p) { return glGetAttribLocation(p->vtx, "a_mtg1"); }
/* el sintético apenas repite claves: se sueltan los programas cada pocos cientos (llvmpipe guarda el código de cada uno; con miles, el tope
 * de 4G de aislar.sh). Solo con las filas y los trozos ya vaciados (nadie apunta a ellos). */
static void progs_soltar(void) {
    uint32_t i;
    for (i = 0; i < g_nprog; i++) glDeleteProgram(g_prog[i]->pix), glDeleteProgram(g_prog[i]->vtx), free(g_prog[i]);
    g_nprog = 0;
}

/* ============================================================ EL PÍXEL ============================================================ */
typedef struct Fila {
    const Prog* p;
    GxTevDesc d;
    GxTevPixEnt e[W_FILA];
    GxTevPixSal s[W_FILA];
    unsigned n;
    uint64_t dib;          /* número de dibujo (o caso sintético) de esta fila */
    float uf[4 * GXSOMB_NF];
} Fila;
static Fila* g_fila;
static unsigned g_nfila;
static uint8_t g_datos[20u * 4u * W_FILA * MAX_FILAS], g_lect[3][4u * W_FILA * MAX_FILAS];

static void pix_azar(GxTevPixEnt* e) {
    unsigned i, j;
    memset(e, 0, sizeof *e);
    for (i = 0; i < GXTEV_NETAPAS; i++)
        for (j = 0; j < 4; j++) e->tex[i][j] = azb();
    for (i = 0; i < 2; i++)
        for (j = 0; j < 4; j++) e->ras[i][j] = azb();
    switch (azn(8)) {
    case 0: e->z = 0; break;
    case 1: e->z = 0xFFFFFFu; break;
    default: e->z = az() & 0xFFFFFFu; break;
    }
    e->x = (int32_t)azn(700) - 30;
}
static void pix_borde(uint32_t bm, uint32_t bs, unsigned b, GxTevPixEnt* e) {
    const unsigned v0 = (b & 1) ? 255 : 0, v1 = (b & 2) ? 255 : 0;
    unsigned i, j;
    memset(e, 0, sizeof *e);
    for (i = 0; i < GXTEV_NETAPAS; i++)
        for (j = 0; j < 4; j++) e->tex[i][j] = (uint8_t)v0;
    for (i = 0; i < 2; i++)
        for (j = 0; j < 4; j++) e->ras[i][j] = (uint8_t)v1;
    e->z = (b & 4) ? 0xFFFFFFu : 0;
    e->x = (b & 4) ? 639 : 0;
    if (b == 7 && bs < 24 && ((uint64_t)bm << bs) <= 0xFFFFFFu) e->z = bm << bs; /* den = 0 en la niebla en perspectiva */
    /* junto al plano lejano de la niebla: den = 1 (z >> bs = bm − 1, con los bits bajos a 1) y z justo por encima de den = 0 (el floor de z >> bs
     * importa: sin él den sería fraccionario) */
    if (b == 8 && bs < 24 && bm >= 1u && ((uint64_t)bm << bs) - 1u <= 0xFFFFFFu) e->z = (bm << bs) - 1u, e->x = 320;
    if (b == 9 && bs < 24 && (((uint64_t)bm << bs) | ((1u << bs) - 1u)) <= 0xFFFFFFu) e->z = (bm << bs) | ((1u << bs) - 1u), e->x = 17;
}

static void volcar_pix(const Fila* f, unsigned i, const char* que, const uint8_t* gpu) {
    static char txt[16384];
    unsigned k;
    if (g_primera >= g_max_difs) return;
    g_primera++;
    gxtev_texto(&f->d, txt, sizeof txt);
    fprintf(stderr, "== %s: diferencia (%s), dibujo %llu, caso %u, clave %016llx\n-- desc:\n%s-- entrada: tex", g_dff, que,
            (unsigned long long)f->dib, i, (unsigned long long)f->p->h, txt);
    for (k = 0; k < f->d.forma.n_etapas; k++) fprintf(stderr, " %02x%02x%02x%02x", f->e[i].tex[k][0], f->e[i].tex[k][1], f->e[i].tex[k][2], f->e[i].tex[k][3]);
    fprintf(stderr, " ras %02x%02x%02x%02x %02x%02x%02x%02x z %06x x %d\n", f->e[i].ras[0][0], f->e[i].ras[0][1], f->e[i].ras[0][2],
            f->e[i].ras[0][3], f->e[i].ras[1][0], f->e[i].ras[1][1], f->e[i].ras[1][2], f->e[i].ras[1][3], (unsigned)f->e[i].z, (int)f->e[i].x);
    fprintf(stderr, "-- ref: rgba %02x%02x%02x%02x desc %u efb %02x\n-- gpu: modo0 %02x%02x%02x%02x modo1 %02x%02x modo2 %02x%02x%02x%02x\n",
            f->s[i].rgba[0], f->s[i].rgba[1], f->s[i].rgba[2], f->s[i].rgba[3], f->s[i].descartado, f->s[i].alfa_efb, gpu[0], gpu[1], gpu[2],
            gpu[3], gpu[4], gpu[5], gpu[8], gpu[9], gpu[10], gpu[11]);
}

/* La excepción de la niebla (REGLAS, «Criterio»): la GPU solo puede discrepar en q (exp2 y la división de §P9 en f32 de la GPU), así que la
 * salida de la GPU tiene que ser la mezcla de §P9 del MISMO rgb de antes de la niebla (la referencia con la niebla apagada) con un q' a
 * distancia ≤ 1 de algún q que reproduce la referencia. Cualquier otro ±1 es un fallo. */
static int niebla_q1(const GxTevDesc* d, const GxTevPixEnt* e, const uint8_t* ref, const uint8_t* gpu) {
    static GxTevDesc dn;
    GxTevPixSal sn;
    int q, qr[257], ng = 0, k;
    unsigned char es_gpu[257];
    dn = *d, dn.forma.niebla = 0;
    gxtev_pixel(&dn, e, &sn);
    for (q = 0; q <= 256; q++) {
        int ok_r = 1, ok_g = 1;
        for (k = 0; k < 3; k++) {
            const int m = ((int)sn.rgba[k] * (256 - q) + (int)d->val.niebla_color[k] * q) >> 8;
            ok_r &= m == ref[k], ok_g &= m == gpu[k];
        }
        qr[q] = ok_r, es_gpu[q] = (unsigned char)ok_g, ng += ok_g;
    }
    if (ng == 0) return 0;
    for (q = 0; q <= 256; q++)
        if (qr[q] && ((q > 0 && es_gpu[q - 1]) || es_gpu[q] || (q < 256 && es_gpu[q + 1]))) return 1;
    return 0;
}

static const uint8_t g_centinela[4] = {0x5A, 0xA5, 0x3C, 0xC3};
static void pix_vaciar(void) {
    unsigned m, j, i, ncasos = g_nfila * W_FILA;
    const Prog* act = NULL;
    if (g_nfila == 0) return;
    /* la textura de datos: 20 × ncasos */
    memset(g_datos, 0, 20u * 4u * ncasos);
    for (j = 0; j < g_nfila; j++)
        for (i = 0; i < W_FILA; i++) {
            const GxTevPixEnt* e = &g_fila[j].e[i < g_fila[j].n ? i : 0];
            uint8_t* q = &g_datos[(size_t)(j * W_FILA + i) * 80u];
            const uint32_t xx = (uint32_t)(e->x + 32768) & 0xFFFFu;
            unsigned s;
            for (s = 0; s < 16; s++) memcpy(q + 4 * s, e->tex[s], 4);
            memcpy(q + 64, e->ras[0], 4), memcpy(q + 68, e->ras[1], 4);
            q[72] = (uint8_t)e->z, q[73] = (uint8_t)(e->z >> 8), q[74] = (uint8_t)(e->z >> 16), q[75] = 0;
            q[76] = (uint8_t)xx, q[77] = (uint8_t)(xx >> 8), q[78] = 0, q[79] = 0;
        }
    glBindFramebuffer(GL_FRAMEBUFFER, g_fbo);
    glActiveTexture(GL_TEXTURE0), glBindTexture(GL_TEXTURE_2D, g_dat);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 20, (GLsizei)ncasos, 0, GL_RGBA, GL_UNSIGNED_BYTE, g_datos);
    glBindBuffer(GL_ARRAY_BUFFER, g_qbo);
    glEnableVertexAttribArray(0), glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (const void*)0);
    for (m = 0; m < 3; m++) {
        glViewport(0, 0, W_FILA, MAX_FILAS);
        if (m == 2) glClearColor(g_centinela[0] / 255.0f, g_centinela[1] / 255.0f, g_centinela[2] / 255.0f, g_centinela[3] / 255.0f);
        else glClearColor(0, 0, 0, 0);
        glClear(GL_COLOR_BUFFER_BIT);
        act = NULL;
        for (j = 0; j < g_nfila; j++) {
            const Fila* f = &g_fila[j];
            if (f->p != act) {
                act = f->p;
                glUseProgram(act->pix);
                glUniform1i(act->u_dat, 0);
            }
            glUniform4f(act->u_banco, (float)W_FILA, (float)ncasos, (float)m, 0.0f);
            glUniform4fv(act->u_f, GXSOMB_NF, f->uf);
            glViewport(0, (GLint)j, W_FILA, 1);
            glDrawArrays(GL_TRIANGLES, 0, 3);
        }
        glReadPixels(0, 0, W_FILA, (GLsizei)g_nfila, GL_RGBA, GL_UNSIGNED_BYTE, g_lect[m]);
    }
    glDisableVertexAttribArray(0);
    for (j = 0; j < g_nfila; j++) {
        const Fila* f = &g_fila[j];
        for (i = 0; i < f->n; i++) {
            const size_t o = (size_t)(j * W_FILA + i) * 4u;
            const uint8_t* g0 = &g_lect[0][o], *g1 = &g_lect[1][o], *g2 = &g_lect[2][o];
            const GxTevPixSal* s = &f->s[i];
            uint8_t todo[12];
            int mal = 0, niebla1 = 0;
            memcpy(todo, g0, 4), memcpy(todo + 4, g1, 4), memcpy(todo + 8, g2, 4);
            C.pix++;
            if (f->d.forma.niebla != 0) C.pix_con_niebla++;
            if (memcmp(g0, s->rgba, 4) != 0) {
                /* ¿la excepción de la niebla? ±1 en rgb, alfa igual, y la niebla actúa en ese píxel */
                int k, d1 = g0[3] == s->rgba[3];
                for (k = 0; k < 3; k++) d1 &= abs((int)g0[k] - (int)s->rgba[k]) <= 1;
                if (d1 && f->d.forma.niebla != 0) niebla1 = niebla_q1(&f->d, &f->e[i], s->rgba, g0);
                if (niebla1 && C.pix_niebla1 < 20) /* localizar: dónde y con qué niebla */
                    fprintf(stderr, "niebla±1\t%s\tdibujo %llu\tcaso %u\ttipo %u orto %u rango %u\tz %06x x %d\tref %02x%02x%02x gpu %02x%02x%02x\n", g_dff,
                            (unsigned long long)f->dib, i, f->d.forma.niebla, f->d.forma.niebla_orto, f->d.forma.niebla_rango, (unsigned)f->e[i].z,
                            (int)f->e[i].x, s->rgba[0], s->rgba[1], s->rgba[2], g0[0], g0[1], g0[2]);
                if (niebla1) C.pix_niebla1++;
                else mal = 1, C.pix_dif++;
            }
            if ((g1[0] != 0) != (s->descartado != 0) || (g1[0] != 0 && g1[0] != 255)) mal = 1, C.desc_dif++;
            if (g1[1] != s->alfa_efb) mal = 1, C.efb_dif++;
            if (s->descartado ? memcmp(g2, g_centinela, 4) != 0 : memcmp(g2, g0, 4) != 0) mal = 1, C.centinela_dif++;
            if (mal) volcar_pix(f, i, "pixel", todo);
        }
    }
    g_nfila = 0;
}
static Fila* fila_nueva(const Prog* p, const GxTevDesc* d) {
    Fila* f;
    if (g_nfila == MAX_FILAS) pix_vaciar();
    f = &g_fila[g_nfila++];
    f->p = p, f->d = *d, f->n = 0, f->dib = C.dibujos;
    gxsomb_unif_frag(&d->val, f->uf);
    C.filas++;
    return f;
}
static void fila_caso(Fila* f, const GxTevPixEnt* e) {
    memset(&f->s[f->n], 0, sizeof f->s[f->n]);
    f->e[f->n] = *e;
    gxtev_pixel(&f->d, e, &f->s[f->n]);
    f->n++;
}

/* ============================================================ EL VÉRTICE ============================================================ */
typedef struct VAtr { /* lo que recibe el sombreador de vértices (atributos de gxsomb.h) */
    float pos[3], nrm[3], bin[3], tan[3];
    uint8_t clr[2][4];
    float tex[8][2];
    float mpn[2], mtg[8];
} VAtr;
typedef struct VDib {   /* un trozo de dibujo con su paleta */
    const Prog* p;
    uint32_t v0, n;
    float uv[4 * 256];
    int nv;
    float pal[MAX_PAL][12];
    unsigned npal;
    /* efecto: tamaño de la textura que muestrea cada texgen (0: ninguna etapa) y la proyección */
    float tw[8], th[8];
    int proy_ok, orto;
    float pp[6], vpx, vpy;
    uint8_t clr_usado[2][4];
    GxTevDesc* d;
} VDib;
static VAtr g_vatr[MAX_VLOTE];
static GxTevVtxSal g_vref[MAX_VLOTE];
static GxTevVtxEnt g_vent[MAX_VLOTE];
static float g_vsal[MAX_VLOTE * NVARY * 4];
static uint32_t g_nv;
static VDib* g_vd;
static unsigned g_nvd, g_capvd;
static GxTevDesc g_vdesc[4096];
static unsigned g_nvdesc;

static int64_t ordenado(float f) {
    int32_t b;
    memcpy(&b, &f, 4);
    return b < 0 ? (int64_t)INT32_MIN - (int64_t)b : (int64_t)b;
}
static void ulp_anotar(unsigned campo, float gpu, float ref) {
    uint64_t d;
    unsigned b;
    if (isnan(gpu) || isinf(gpu) || isnan(ref) || isinf(ref)) {
        b = (isnan(gpu) && isnan(ref)) || (isinf(gpu) && gpu == ref) ? 0u : 7u;
        U.hist[campo][b]++;
        return;
    }
    d = (uint64_t)llabs(ordenado(gpu) - ordenado(ref));
    b = d == 0 ? 0 : d == 1 ? 1 : d == 2 ? 2 : d <= 4 ? 3 : d <= 16 ? 4 : d <= 256 ? 5 : 6;
    U.hist[campo][b]++;
    if (d > U.max[campo]) U.max[campo] = d;
}
static int q8(float c) {
    float x = c;
    if (!(x > 0.0f)) x = 0.0f;
    if (x > 1.0f) x = 1.0f;
    return (int)floorf(x * 255.0f + 0.5f);
}
static void volcar_vtx(const VDib* vd, uint32_t i, const float* g, const GxTevVtxSal* r, const char* que) {
    static char txt[16384];
    unsigned k;
    if (g_primera >= g_max_difs) return;
    g_primera++;
    gxtev_texto(vd->d, txt, sizeof txt);
    fprintf(stderr, "== %s: vértice (%s), clave %016llx\n-- desc:\n%s-- gpu / ref:\n", g_dff, que, (unsigned long long)vd->p->h, txt);
    for (k = 0; k < NVARY * 4; k++) {
        const float rv = k < 4 ? (k < 3 ? r->pos[k] : 0.0f) : k < 8 ? (k < 7 ? r->nrm[k - 4] : 0.0f) : k < 16 ? r->clr[(k - 8) / 4][k % 4]
                       : ((k % 4) < 3 ? r->tex[(k - 16) / 4][k % 4] : 0.0f);
        fprintf(stderr, "   %2u %.9g %.9g%s\n", k, g[k], rv, memcmp(&g[k], &rv, 4) ? "  ≠" : "");
    }
    /* diagnóstico: texgens de tipo 0 sin post: la fila de §V3 con fmaf encadenado (m0·x; fma(m1, y, ·); fma(m2, z, ·); fma(m3, w, ·)) */
    for (k = 0; k < 8; k++) {
        const GxTevTexgen* t = &vd->d->forma.tg[k];
        const GxTevVtxEnt* e = &g_vent[i];
        float v[4] = {0, 0, 0, 1}, f[3];
        unsigned q;
        if (!t->usado || t->tipo != 0 || t->post) continue;
        if (t->fila == 0) memcpy(v, e->pos, 12);
        else if (t->fila == 1) memcpy(v, e->nrm, 12);
        else if (t->fila == 3) memcpy(v, e->bin, 12);
        else if (t->fila == 4) memcpy(v, e->tan, 12);
        else if (t->fila >= 5 && t->fila <= 12) v[0] = e->tex[t->fila - 5][0], v[1] = e->tex[t->fila - 5][1], v[2] = 1.0f;
        else continue;
        if (!(t->fila >= 5 && t->fila <= 12) && !t->forma) v[2] = 1.0f;
        for (q = 0; q < 3; q++) {
            const float* m = &e->m_tex[k][4 * q];
            float a = m[0] * v[0];
            a = fmaf(m[1], v[1], a), a = fmaf(m[2], v[2], a), a = fmaf(m[3], v[3], a);
            f[q] = a;
        }
        fprintf(stderr, "   tg%u con fma: %.9g %.9g %.9g  gpu %.9g %.9g %.9g  (fila %u, forma %u, proy %u)\n", k, f[0], f[1], f[2], g[16 + 4 * k],
                g[17 + 4 * k], g[18 + 4 * k], t->fila, t->forma, t->proy);
        fprintf(stderr, "      v %a %a %a %a | m %a %a %a %a | %a %a %a %a | %a %a %a %a\n", v[0], v[1], v[2], v[3], e->m_tex[k][0], e->m_tex[k][1],
                e->m_tex[k][2], e->m_tex[k][3], e->m_tex[k][4], e->m_tex[k][5], e->m_tex[k][6], e->m_tex[k][7], e->m_tex[k][8], e->m_tex[k][9],
                e->m_tex[k][10], e->m_tex[k][11]);
    }
}
static int g_vtx_estricto; /* 1: el vértice también bit a bit (llvmpipe) */
/* el criterio de las texcoords (REGLAS.md, punto 2): < 1/256 de texel en el corpus; en el sintético (matrices y post-matrices de ±4 al azar,
 * normalizar antes de la post-matriz, q casi 0) la misma diferencia de pocos ULP se amplifica: allí se juzga con 1/16 de texel y el
 * histograma dice cuántos pasan de 1/256 */
static double g_tex_umbral = 1.0 / 256;
static uint64_t g_vtx_fallo;
static void vtx_vaciar(void) {
    unsigned j;
    if (g_nvd == 0) return;
    glBindFramebuffer(GL_FRAMEBUFFER, g_fbo);
    glBindBuffer(GL_ARRAY_BUFFER, g_vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(g_nv * sizeof(VAtr)), g_vatr, GL_STREAM_DRAW);
    glBindBuffer(GL_TRANSFORM_FEEDBACK_BUFFER, g_tfb);
    glBufferData(GL_TRANSFORM_FEEDBACK_BUFFER, (GLsizeiptr)((size_t)g_nv * NVARY * 16u), NULL, GL_STREAM_READ);
    glEnable(GL_RASTERIZER_DISCARD);
    for (j = 0; j < g_nvd; j++) {
        const VDib* vd = &g_vd[j];
        const Prog* p = vd->p;
        unsigned a;
        GLint m1 = at_mtg1(p);
        static const unsigned nc[16] = {3, 3, 3, 3, 4, 4, 2, 2, 2, 2, 2, 2, 2, 2, 2, 4};
        static const size_t of[16] = {offsetof(VAtr, pos), offsetof(VAtr, nrm), offsetof(VAtr, bin), offsetof(VAtr, tan), offsetof(VAtr, clr),
                                      offsetof(VAtr, clr) + 4, offsetof(VAtr, tex), offsetof(VAtr, tex) + 8, offsetof(VAtr, tex) + 16,
                                      offsetof(VAtr, tex) + 24, offsetof(VAtr, tex) + 32, offsetof(VAtr, tex) + 40, offsetof(VAtr, tex) + 48,
                                      offsetof(VAtr, tex) + 56, offsetof(VAtr, mpn), offsetof(VAtr, mtg)};
        glUseProgram(p->vtx);
        for (a = 0; a < 16; a++)
            if (p->at[a] >= 0) {
                glEnableVertexAttribArray((GLuint)p->at[a]);
                if (a == 4 || a == 5) glVertexAttribPointer((GLuint)p->at[a], 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(VAtr), (const void*)(of[a] + vd->v0 * sizeof(VAtr)));
                else glVertexAttribPointer((GLuint)p->at[a], (GLint)nc[a], GL_FLOAT, GL_FALSE, sizeof(VAtr), (const void*)(of[a] + vd->v0 * sizeof(VAtr)));
            }
        if (m1 >= 0) {
            glEnableVertexAttribArray((GLuint)m1);
            glVertexAttribPointer((GLuint)m1, 4, GL_FLOAT, GL_FALSE, sizeof(VAtr), (const void*)(offsetof(VAtr, mtg) + 16 + vd->v0 * sizeof(VAtr)));
        }
        if (p->u_v >= 0 && vd->nv > 0) glUniform4fv(p->u_v, vd->nv, vd->uv);
        if (p->u_pal >= 0) glUniform4fv(p->u_pal, (GLsizei)(3u * MAX_PAL), &vd->pal[0][0]);
        glBindBufferRange(GL_TRANSFORM_FEEDBACK_BUFFER, 0, g_tfb, (GLintptr)((size_t)vd->v0 * NVARY * 16u), (GLsizeiptr)((size_t)vd->n * NVARY * 16u));
        glBeginTransformFeedback(GL_POINTS);
        glDrawArrays(GL_POINTS, 0, (GLsizei)vd->n);
        glEndTransformFeedback();
        for (a = 0; a < 16; a++) if (p->at[a] >= 0) glDisableVertexAttribArray((GLuint)p->at[a]);
        if (m1 >= 0) glDisableVertexAttribArray((GLuint)m1);
    }
    glDisable(GL_RASTERIZER_DISCARD);
    glBindBuffer(GL_TRANSFORM_FEEDBACK_BUFFER, g_tfb);
    {
        const void* m = glMapBufferRange(GL_TRANSFORM_FEEDBACK_BUFFER, 0, (GLsizeiptr)((size_t)g_nv * NVARY * 16u), GL_MAP_READ_BIT);
        if (m == NULL) { fprintf(stderr, "gxsomb_banco: glMapBufferRange falla (%x)\n", glGetError()); exit(1); }
        memcpy(g_vsal, m, (size_t)g_nv * NVARY * 16u);
        glUnmapBuffer(GL_TRANSFORM_FEEDBACK_BUFFER);
    }
    for (j = 0; j < g_nvd; j++) {
        const VDib* vd = &g_vd[j];
        uint32_t i;
        for (i = 0; i < vd->n; i++) {
            const uint32_t v = vd->v0 + i;
            const float* g = &g_vsal[(size_t)v * NVARY * 4u];
            const GxTevVtxSal* r = &g_vref[v];
            int bit = 1, malo = 0;
            unsigned k, c;
            C.vtx++;
            for (k = 0; k < 3; k++) ulp_anotar(F_POS, g[k], r->pos[k]), bit &= memcmp(&g[k], &r->pos[k], 4) == 0;
            for (k = 0; k < 3; k++) ulp_anotar(F_NRM, g[4 + k], r->nrm[k]), bit &= memcmp(&g[4 + k], &r->nrm[k], 4) == 0;
            for (c = 0; c < 2; c++)
                for (k = 0; k < 4; k++) {
                    const float gv = g[8 + 4 * c + k], rv = r->clr[c][k];
                    ulp_anotar(F_CLR, gv, rv), bit &= memcmp(&gv, &rv, 4) == 0;
                    if (vd->clr_usado[c][k]) {
                        const int dq = abs(q8(gv) - q8(rv));
                        U.q8_usados++, U.q8[dq == 0 ? 0 : dq == 1 ? 1 : 2]++;
                        if (dq > 1) malo = 1;
                    } else if (memcmp(&gv, &rv, 4) != 0) malo = 1; /* lo no usado: 0 en los dos */
                }
            for (c = 0; c < 8; c++) {
                for (k = 0; k < 3; k++) ulp_anotar(F_TEX, g[16 + 4 * c + k], r->tex[c][k]), bit &= memcmp(&g[16 + 4 * c + k], &r->tex[c][k], 4) == 0;
                if (vd->tw[c] > 0.0f) {
                    const double qg = g[16 + 4 * c + 2], qr = r->tex[c][2];
                    double ds, dt, e;
                    if (qg == 0.0 || qr == 0.0) { if (qg != qr) malo = 1; continue; }
                    /* lejos del origen (|s/q| o |t/q| > 16 repeticiones: q casi 0 con la post-matriz al azar del sintético) la fracción de
                     * texel no dice nada (el propio f32 de s/q ya no la resuelve): se cuenta aparte, sin juzgar */
                    if (fabs((double)r->tex[c][0] / qr) > 16.0 || fabs((double)r->tex[c][1] / qr) > 16.0) { U.tex_lejos++; continue; }
                    ds = fabs((double)g[16 + 4 * c] / qg - (double)r->tex[c][0] / qr) * vd->tw[c];
                    dt = fabs((double)g[16 + 4 * c + 1] / qg - (double)r->tex[c][1] / qr) * vd->th[c];
                    e = ds > dt ? ds : dt;
                    if (e != e) { if (!(isnan(g[16 + 4 * c]) && isnan(r->tex[c][0]))) malo = 1; continue; }
                    U.tex_n++;
                    U.tex_hist[e < 1.0 / 4096 ? 0 : e < 1.0 / 1024 ? 1 : e < 1.0 / 256 ? 2 : e < 1.0 / 16 ? 3 : 4]++;
                    if (e > U.tex_texel_max) U.tex_texel_max = e;
                    if (e >= g_tex_umbral) malo = 1;
                }
            }
            if (vd->proy_ok) {
                double xg, yg, xr, yr, e;
                if (vd->orto) {
                    xg = vd->pp[0] * g[0] + vd->pp[1], yg = vd->pp[2] * g[1] + vd->pp[3];
                    xr = vd->pp[0] * r->pos[0] + vd->pp[1], yr = vd->pp[2] * r->pos[1] + vd->pp[3];
                } else if (g[2] != 0.0f && r->pos[2] != 0.0f) {
                    xg = (vd->pp[0] * g[0] + vd->pp[1] * g[2]) / -g[2], yg = (vd->pp[2] * g[1] + vd->pp[3] * g[2]) / -g[2];
                    xr = (vd->pp[0] * r->pos[0] + vd->pp[1] * r->pos[2]) / -r->pos[2], yr = (vd->pp[2] * r->pos[1] + vd->pp[3] * r->pos[2]) / -r->pos[2];
                } else xg = yg = xr = yr = 0.0;
                e = fabs(xg - xr) * vd->vpx;
                if (fabs(yg - yr) * vd->vpy > e) e = fabs(yg - yr) * vd->vpy;
                /* fuera de la pantalla (|ndc| > 2, o detrás de la cámara) el vértice no se ve tal cual: el recorte lo mueve en el espacio de
                 * recorte, donde el error es el relativo de P; se cuenta aparte, sin juzgar */
                if (!vd->orto && !(r->pos[2] < 0.0f)) { U.pos_fuera++; e = -1.0; }
                else if (fabs(xr) > 2.0 || fabs(yr) > 2.0) { U.pos_fuera++; e = -1.0; }
                if (e >= 0.0) {
                    U.pos_n++, U.pos_hist[e < 1.0 / 1024 ? 0 : e < 1.0 / 256 ? 1 : e < 1.0 / 16 ? 2 : 3]++;
                    if (e > U.pos_px_max) U.pos_px_max = e;
                    if (e >= 1.0 / 16) malo = 1;
                }
            }
            if (bit) C.vtx_bit++;
            if ((g_vtx_estricto && !bit) || malo) {
                g_vtx_fallo++;
                volcar_vtx(vd, v, g, r, malo ? "fuera del criterio" : "no es bit a bit");
            }
        }
    }
    g_nv = 0, g_nvd = 0, g_nvdesc = 0;
}

/* tamaño de la textura de un mapa (BP 0x88 + m / 0xA8 + m − 4: ancho − 1 en 0-9, alto − 1 en 10-19) */
static void tex_tam(const GxRegFile* r, const GxTevDesc* d, VDib* vd) {
    unsigned s;
    memset(vd->tw, 0, sizeof vd->tw), memset(vd->th, 0, sizeof vd->th);
    if (r == NULL) {
        for (s = 0; s < d->forma.n_etapas; s++)
            if (d->forma.etapa[s].tex) vd->tw[d->forma.etapa[s].texcoord] = 1024.0f, vd->th[d->forma.etapa[s].texcoord] = 1024.0f;
        return;
    }
    for (s = 0; s < d->forma.n_etapas; s++) {
        const GxTevEtapa* e = &d->forma.etapa[s];
        if (e->tex) {
            const unsigned m = e->texmap & 7u, w = m < 4 ? r->bp[0x88 + m] : r->bp[0xA8 + m - 4];
            const float tw = (float)((w & 0x3FFu) + 1u), th = (float)(((w >> 10) & 0x3FFu) + 1u);
            if (tw > vd->tw[e->texcoord]) vd->tw[e->texcoord] = tw;
            if (th > vd->th[e->texcoord]) vd->th[e->texcoord] = th;
        }
    }
}
static void clr_usados(const GxTevDesc* d, VDib* vd) {
    unsigned c, k;
    for (c = 0; c < 2; c++)
        for (k = 0; k < 4; k++) vd->clr_usado[c][k] = (k < 3 ? d->forma.canal[c].usado : d->forma.canal[2 + c].usado) != 0;
}
static float bf(uint32_t w) { float f; memcpy(&f, &w, 4); return f; }

/* mete un vértice (ya con sus matrices por valor) en el trozo abierto; abre otro si la paleta no da */
static int pal_ranura(VDib* vd, const float* m, unsigned n) {
    unsigned i;
    float x[12];
    memset(x, 0, sizeof x), memcpy(x, m, n * 4u);
    for (i = 0; i < vd->npal; i++) if (memcmp(vd->pal[i], x, sizeof x) == 0) return (int)i;
    if (vd->npal == MAX_PAL) return -1;
    memcpy(vd->pal[vd->npal], x, sizeof x);
    return (int)vd->npal++;
}
static VDib* vd_abrir(const Prog* p, const GxTevDesc* d, const GxRegFile* r) {
    VDib* vd;
    if (g_nvdesc == sizeof g_vdesc / sizeof g_vdesc[0]) vtx_vaciar();
    if (g_nvd == g_capvd) g_vd = (VDib*)realloc(g_vd, (g_capvd = g_capvd ? 2u * g_capvd : 256u) * sizeof *g_vd);
    vd = &g_vd[g_nvd++];
    memset(vd, 0, sizeof *vd);
    vd->p = p, vd->v0 = g_nv, vd->n = 0;
    g_vdesc[g_nvdesc] = *d, vd->d = &g_vdesc[g_nvdesc++];
    vd->nv = gxsomb_unif_vert(&d->forma, &d->val, vd->uv);
    tex_tam(r, d, vd);
    clr_usados(d, vd);
    if (r != NULL) {
        unsigned k;
        for (k = 0; k < 6; k++) vd->pp[k] = bf(r->xf_reg[0x20 + k]);
        vd->orto = (r->xf_reg[0x26] & 1u) != 0;
        vd->vpx = fabsf(bf(r->xf_reg[0x1A])), vd->vpy = fabsf(bf(r->xf_reg[0x1B]));
        vd->proy_ok = 1;
    }
    return vd;
}
/* --clr-exacto (diagnóstico): los bytes de color del vértice se cambian por el más cercano con (float)b/255.0f == (float)b·(1.0f/255.0f), para
 * separar lo que pone la normalización u8 → float del hardware (atributo normalizado) del resto del vértice */
static int g_clr_exacto, g_sin_post;
static uint8_t clr_exacto(uint8_t b) {
    int d;
    for (d = 0; d < 256; d++) {
        const int c[2] = {b - d, b + d};
        unsigned k;
        for (k = 0; k < 2; k++)
            if (c[k] >= 0 && c[k] <= 255) {
                volatile float x = (float)c[k] / 255.0f, y = (float)c[k] * (1.0f / 255.0f);
                if (x == y) return (uint8_t)c[k];
            }
    }
    return b;
}
static void vtx_meter(const Prog* p, const GxTevDesc* d, const GxRegFile* r, VDib** pvd, const GxTevVtxEnt* e0) {
    VDib* vd = *pvd;
    unsigned intento;
    GxTevVtxEnt ec;
    const GxTevVtxEnt* e = e0;
    if (g_clr_exacto) {
        unsigned c, k;
        ec = *e0;
        for (c = 0; c < 2; c++)
            for (k = 0; k < 4; k++) ec.clr[c][k] = clr_exacto(ec.clr[c][k]);
        e = &ec;
    }
    for (intento = 0; intento < 2; intento++) {
        int ok = 1, rp, rn, rt[8];
        unsigned t;
        if (vd == NULL || g_nv == MAX_VLOTE) {
            if (g_nv == MAX_VLOTE) vtx_vaciar();
            vd = *pvd = vd_abrir(p, d, r);
        }
        {   /* las ranuras de este vértice; si no caben, otro trozo con la paleta vacía */
            const unsigned np0 = vd->npal;
            rp = pal_ranura(vd, e->m_pos, 12), rn = pal_ranura(vd, e->m_nrm, 9);
            ok = rp >= 0 && rn >= 0;
            for (t = 0; t < 8 && ok; t++) rt[t] = pal_ranura(vd, e->m_tex[t], 12), ok = rt[t] >= 0;
            if (!ok) {
                vd->npal = np0;
                if (vd->n == 0) { fprintf(stderr, "gxsomb_banco: un vértice no cabe en la paleta\n"); exit(1); }
                vd = *pvd = NULL;
                continue;
            }
        }
        {
            VAtr* a = &g_vatr[g_nv];
            memcpy(a->pos, e->pos, 12), memcpy(a->nrm, e->nrm, 12), memcpy(a->bin, e->bin, 12), memcpy(a->tan, e->tan, 12);
            memcpy(a->clr, e->clr, 8), memcpy(a->tex, e->tex, sizeof a->tex);
            a->mpn[0] = (float)rp, a->mpn[1] = (float)rn;
            for (t = 0; t < 8; t++) a->mtg[t] = (float)rt[t];
            g_vent[g_nv] = *e;
            memset(&g_vref[g_nv], 0, sizeof g_vref[g_nv]);
            gxtev_vertice(d, e, &g_vref[g_nv]);
            g_nv++, vd->n++;
        }
        return;
    }
}

/* ============================================================ EL CORPUS (.dff) ============================================================ */
/* el vértice real (como gxtev_red: VAT, NBT, colores, texcoords y matrices por valor desde XF) */
static unsigned tam_comp(unsigned fmt) { return fmt <= 1 ? 1u : fmt <= 3 ? 2u : 4u; }
static unsigned tam_color(unsigned fmt) { return (fmt == 0 || fmt == 3) ? 2u : (fmt == 1 || fmt == 4) ? 3u : 4u; }
static const uint8_t* elem(const GxMemView* m, const GxRegFile* r, const uint8_t* vtx, const GxVtxAttr* a, unsigned parte, uint32_t extra, uint32_t tam) {
    uint32_t idx;
    if (a->tipo == 1) return vtx + a->desp;
    idx = a->tipo == 2 ? vtx[a->desp + parte] : ((uint32_t)vtx[a->desp + 2 * parte] << 8 | vtx[a->desp + 2 * parte + 1]);
    return gxdec_host(m, (r->cp[0xA0 + a->array] & 0x3FFFFFFFu) + idx * (r->cp[0xB0 + a->array] & 0xFFu) + extra, tam);
}
static void vtx_real(const GxMemView* m, const GxRegFile* r, const GxCmd* c, const GxEstOrden* o, uint32_t i, GxTevVtxEnt* v) {
    const uint8_t* vtx = c->vtx + (size_t)i * c->vsz;
    const GxVtxAttr* a = o->at;
    unsigned j, q, pn = r->cp[0x30] & 63u, tm[8];
    memset(v, 0, sizeof *v);
    v->nrm[0] = 1.0f; /* sin normal: (1, 0, 0), como gxtev_red y aurora */
    if (a[9].tipo) {
        const unsigned nc = a[9].cnt ? 3u : 2u, cs = tam_comp(a[9].fmt);
        const uint8_t* p = elem(m, r, vtx, &a[9], 0, 0, nc * cs);
        if (p) for (q = 0; q < nc; q++) v->pos[q] = bf(gxor_comp(p + q * cs, a[9].fmt, a[9].frac));
    }
    if (a[10].tipo) {
        const unsigned nc = a[10].cnt ? 9u : 3u, cs = tam_comp(a[10].fmt);
        float n9[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
        if (a[10].nbt3) {
            for (j = 0; j < 3; j++) {
                const uint8_t* p = elem(m, r, vtx, &a[10], j, j * 3u * cs, 3u * cs);
                if (p) for (q = 0; q < 3; q++) n9[3 * j + q] = bf(gxor_comp(p + q * cs, a[10].fmt, a[10].frac));
            }
        } else {
            const uint8_t* p = elem(m, r, vtx, &a[10], 0, 0, nc * cs);
            if (p) for (q = 0; q < nc; q++) n9[q] = bf(gxor_comp(p + q * cs, a[10].fmt, a[10].frac));
        }
        memcpy(v->nrm, n9, 12), memcpy(v->bin, n9 + 3, 12), memcpy(v->tan, n9 + 6, 12);
    }
    for (j = 0; j < 2; j++)
        if (a[11 + j].tipo) {
            const uint8_t* p = elem(m, r, vtx, &a[11 + j], 0, 0, tam_color(a[11 + j].fmt));
            if (p) gxor_color(p, a[11 + j].fmt, v->clr[j]);
        }
    for (j = 0; j < 8; j++)
        if (a[13 + j].tipo) {
            const unsigned nc = a[13 + j].cnt ? 2u : 1u, cs = tam_comp(a[13 + j].fmt);
            const uint8_t* p = elem(m, r, vtx, &a[13 + j], 0, 0, nc * cs);
            if (p) for (q = 0; q < nc; q++) v->tex[j][q] = bf(gxor_comp(p + q * cs, a[13 + j].fmt, a[13 + j].frac));
        }
    for (j = 0; j < 8; j++) tm[j] = j < 4 ? (r->cp[0x30] >> (6 + 6 * j)) & 63u : (r->cp[0x40] >> (6 * (j - 4))) & 63u;
    if (a[0].tipo) pn = vtx[a[0].desp] & 63u;
    for (j = 0; j < 8; j++)
        if (a[1 + j].tipo) tm[j] = vtx[a[1 + j].desp] & 63u;
    for (q = 0; q < 12; q++) v->m_pos[q] = bf(r->xf_mem[4 * pn + q]);
    for (q = 0; q < 9; q++) v->m_nrm[q] = bf(r->xf_mem[0x400 + 3 * (pn & 31u) + q]);
    for (j = 0; j < 8; j++)
        for (q = 0; q < 12; q++) v->m_tex[j][q] = bf(r->xf_mem[(4 * tm[j] + q) % GXDEC_XF_MEM]);
}

static void banco_mutar(GxTevBanco* k) {
    unsigned i;
    for (i = 0; i < 4; i++) {
        uint32_t c[4], q;
        for (q = 0; q < 4; q++) {
            const uint32_t t = azn(8);
            c[q] = (t == 0 ? 0x400u : t == 1 ? 0x3FFu : t == 2 ? 0x7FFu : t == 3 ? 0u : az()) & 0x7FFu;
        }
        k->ra[i] = c[0] | c[1] << 12, k->bg[i] = c[2] | c[3] << 12;
        k->kra[i] = (az() & 0x0FF0FFu) | 0x800000u, k->kbg[i] = (az() & 0x0FF0FFu) | 0x800000u;
    }
}

/* --rep K: cuántas veces se prueba cada (forma, val) por .dff (0 = todas) */
#define REP_BITS 20u
static uint64_t* g_rep_h;
static uint32_t* g_rep_n;
static int rep_pasa(const GxTevDesc* d) {
    uint64_t h;
    uint32_t i;
    if (g_rep == 0) return 1;
    if (g_rep_h == NULL) g_rep_h = (uint64_t*)calloc(1u << REP_BITS, 8), g_rep_n = (uint32_t*)calloc(1u << REP_BITS, 4);
    h = fnv(fnv(0xcbf29ce484222325ull, &d->forma, sizeof d->forma), &d->val, sizeof d->val) | 1u;
    for (i = (uint32_t)h & ((1u << REP_BITS) - 1u);; i = (i + 1u) & ((1u << REP_BITS) - 1u)) {
        if (g_rep_h[i] == 0) { g_rep_h[i] = h, g_rep_n[i] = 1; return 1; }
        if (g_rep_h[i] == h) return ++g_rep_n[i] <= g_rep;
    }
}
static void rep_vaciar(void) {
    if (g_rep_h) memset(g_rep_h, 0, (size_t)8 << REP_BITS);
}

static GxTevBanco g_ka;
static const GxMemView* g_mem;
static int g_error_gl;
static void dibujo(const GxRegFile* r, const GxCmd* c, const GxEstOrden* o) {
    static GxTevDesc d, dm;
    static GxTevPixEnt pe[W_FILA];
    const Prog* p;
    unsigned i, np = 0;
    C.dibujos++;
    memset(&d, 0, sizeof d);
    gxtev_describir(r, &g_ka, &d);
    if (!rep_pasa(&d)) { C.pix_saltados++; return; }
    if ((p = programa(&d)) == NULL) { g_error_gl = 1; return; }
    /* el píxel */
    for (i = 0; i < g_n && np < W_FILA - NBORDE; i++) pix_azar(&pe[np++]);
    for (i = 0; i < NBORDE; i++) pix_borde(r->bp[0xEF] & 0xFFFFFFu, r->bp[0xF0] & 31u, i, &pe[np++]);
    {
        Fila* f = fila_nueva(p, &d);
        for (i = 0; i < np; i++) fila_caso(f, &pe[i]);
    }
    for (i = 0; i < g_bancos; i++) {
        GxTevBanco km = g_ka;
        const Prog* pm;
        Fila* f;
        unsigned j;
        banco_mutar(&km);
        memset(&dm, 0, sizeof dm);
        gxtev_describir(r, &km, &dm);
        if ((pm = programa(&dm)) == NULL) { g_error_gl = 1; return; }
        f = fila_nueva(pm, &dm);
        for (j = 0; j < np; j++) fila_caso(f, &pe[j]);
        C.mut_bancos++;
    }
    /* el vértice */
    {
        VDib* vd = NULL;
        GxTevVtxEnt ve;
        const uint32_t n = o->ne < g_vmax ? o->ne : g_vmax;
        for (i = 0; i < n; i++) vtx_real(g_mem, r, c, o, i, &ve), vtx_meter(p, &d, r, &vd, &ve);
    }
}
static int visitar(void* ud, GxEstado* es, const GxRegFile* r, const GxCmd* c, const GxEstOrden* o) {
    (void)ud, (void)es;
    if (c->tipo == GXDEC_BP && c->reg >= 0xE0 && c->reg <= 0xE7) gxtev_banco_bp(&g_ka, c->reg, c->valor);
    if (c->tipo == GXDEC_DIBUJO && o->ne > 0 && !g_error_gl) dibujo(r, c, o);
    return 0;
}

static void sumar(Cuentas* t, const Cuentas* c) {
    const uint64_t* a = (const uint64_t*)c;
    uint64_t* b = (uint64_t*)t;
    size_t i;
    for (i = 0; i < sizeof *c / 8; i++) b[i] += a[i];
}
static uint64_t g_vfallo_ini;
static int escribir(const char* nombre, const Cuentas* c, uint64_t vfallo) {
    printf("%s\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\n", nombre,
           (unsigned long long)c->frames, (unsigned long long)c->dibujos, (unsigned long long)c->filas, (unsigned long long)c->pix,
           (unsigned long long)c->pix_dif, (unsigned long long)c->pix_niebla1, (unsigned long long)c->desc_dif, (unsigned long long)c->efb_dif,
           (unsigned long long)c->centinela_dif, (unsigned long long)c->vtx, (unsigned long long)c->vtx_bit, (unsigned long long)vfallo,
           (unsigned long long)c->claves, (unsigned long long)c->texto_dif, (unsigned long long)c->cuerpo_dif, (unsigned long long)c->mut_bancos,
           (unsigned long long)c->pix_saltados, (unsigned long long)c->pix_con_niebla);
    fflush(stdout);
    /* el tope de la excepción de la niebla: como mucho 1 de cada 100 000 píxeles con niebla (y 2 si hay menos de 200 000): en las dos GPU
     * se mide ~5e-8 (red1); un ±1 sistemático de la niebla (p. ej. q con ·255) lo pasa con mucho */
    {
        const uint64_t tope = c->pix_con_niebla / 100000u > 2u ? c->pix_con_niebla / 100000u : 2u;
        if (c->pix_niebla1 > tope) fprintf(stderr, "gxsomb_banco: %s: niebla ±1 en %llu píxeles de %llu con niebla (tope %llu)\n", nombre,
                                           (unsigned long long)c->pix_niebla1, (unsigned long long)c->pix_con_niebla, (unsigned long long)tope);
        return (c->pix_dif | c->desc_dif | c->efb_dif | c->centinela_dif | c->texto_dif | c->cuerpo_dif | vfallo) != 0 || c->pix_niebla1 > tope;
    }
}
static int pasar_dff(const char* ruta, const Dff* d) {
    static GxRegFile ref;
    static GxEstado es;
    DffRepro rp;
    uint32_t n_est, f;
    uint8_t* est;
    memset(&C, 0, sizeof C);
    g_dff = ruta, g_primera = 0, g_vfallo_ini = g_vtx_fallo;
    rep_vaciar();
    if (dff_repro_iniciar(&rp, d, 1) != DFF_OK) return 1;
    n_est = dff_estado_fifo(d, DFF_ESTADO_TLUT, NULL, 0);
    est = (uint8_t*)malloc(n_est ? n_est : 1u);
    if (est == NULL) return 1;
    dff_estado_fifo(d, DFF_ESTADO_TLUT, est, n_est);
    dff_estado_regfile(d, &ref);
    gxestado_iniciar(&es);
    gxestado_restaurar_registro(&es, &ref);
    gxtev_banco_iniciar(&g_ka, &ref);
    g_mem = &rp.mem;
    gxestado_frame(&es, est, n_est, &rp.mem, visitar, NULL);
    for (f = 0; f < d->n_frames && !g_error_gl; f++) {
        const uint8_t* p;
        uint32_t n;
        dff_repro_frame_entero(&rp, f, &p, &n);
        gxestado_frame(&es, p, n, &rp.mem, visitar, NULL);
        C.frames++;
    }
    pix_vaciar(), vtx_vaciar();
    gxestado_cerrar(&es);
    free(est);
    dff_repro_cerrar(&rp);
    sumar(&T, &C);
    return escribir(ruta, &C, g_vtx_fallo - g_vfallo_ini);
}

/* ============================================================ --sintetico ============================================================ */
static float fz(void) {
    switch (azn(16)) {
    case 0: return 0.0f;
    case 1: return 1.0f;
    case 2: return -1.0f;
    case 3: return -0.0f;
    case 4: return 0.5f;
    default: return ((float)(int32_t)(az() % 20001u) - 10000.0f) / 2500.0f;
    }
}
static uint32_t fwz(void) { float f = fz(); uint32_t w; memcpy(&w, &f, 4); return w; }
static uint32_t f20de(float f) { uint32_t w; memcpy(&w, &f, 4); return ((w >> 31) & 1u) << 19 | ((w >> 23) & 0xFFu) << 11 | ((w >> 12) & 0x7FFu); }
/* registros al azar con TODO (los de gxtev_red, T9.10a) */
static void reg_azar(GxRegFile* r, GxTevBanco* k) {
    unsigned i;
    memset(r, 0, sizeof *r), memset(k, 0, sizeof *k);
    {
        const unsigned ntev = azn(4) == 0 ? 16u : 1u + azn(16);
        r->bp[0x00] = azn(9) | azn(3) << 4 | (ntev - 1u) << 10 | (azn(6) == 0 ? azn(5) : 0u) << 16;
    }
    for (i = 0; i < 16; i++) {
        r->bp[0xC0 + 2 * i] = az() & 0xFFFFFFu;
        r->bp[0xC1 + 2 * i] = az() & 0xFFFFFFu;
        if (azn(3) == 0) r->bp[0xC0 + 2 * i] &= ~(3u << 16);
        if (azn(3) == 0) r->bp[0xC1 + 2 * i] &= ~(3u << 16);
        r->bp[0x10 + i] = azn(8) == 0 ? (az() & 0x1FFFFFu) : 0u;
    }
    for (i = 0; i < 8; i++) {
        r->bp[0x28 + i] = az() & 0xFFFFFFu;
        r->bp[0xF6 + i] = az() & 0xFFFFFFu;
    }
    for (i = 0; i < 4; i++) {
        k->ra[i] = az() & 0x7FF7FFu, k->bg[i] = az() & 0x7FF7FFu;
        k->kra[i] = (az() & 0x0FF0FFu) | 0x800000u, k->kbg[i] = (az() & 0x0FF0FFu) | 0x800000u;
    }
    r->bp[0xF3] = az() & 0xFFFFFFu;
    r->bp[0xF5] = azn(8) == 0 ? (az() & 0xF) : 0u;
    r->bp[0x42] = az() & 0x1FFu;
    {
        const unsigned t = azn(8), orto = azn(2);
        float a = (float)(azn(1000) + 1) / 997.0f, c = (float)azn(1000) / 1999.0f;
        if (azn(6) == 0) a = -a;
        r->bp[0xEE] = f20de(a);
        r->bp[0xEF] = (azn(4) == 0) ? (az() & 0xFFFFFFu) : 0x400000u + (az() & 0x3FFFFFu);
        r->bp[0xF0] = azn(32);
        r->bp[0xF1] = f20de(c) | orto << 20 | t << 21;
        r->bp[0xF2] = az() & 0xFFFFFFu;
        r->bp[0xE8] = (az() & 0x3FFu) | azn(2) << 10;
        for (i = 0; i < 5; i++) r->bp[0xE9 + i] = (256u + azn(3000)) | (256u + azn(3000)) << 12;
    }
    r->xf_reg[0x09] = azn(3);
    for (i = 0; i < 4; i++) r->xf_reg[0x0A + i] = az();
    for (i = 0; i < 4; i++) r->xf_reg[0x0E + i] = az() & 0x7FFFu;
    r->xf_reg[0x12] = azn(2);
    r->xf_reg[0x3F] = azn(9);
    for (i = 0; i < 8; i++) {
        uint32_t tg = az() & 0x3FFFEu;
        if (azn(3) != 0) tg = (tg & ~(7u << 4)) | azn(4) << 4;
        if (azn(2)) tg = (tg & ~(31u << 7)) | azn(13) << 7;
        r->xf_reg[0x40 + i] = tg;
        r->xf_reg[0x50 + i] = (azn(4) == 0 ? 61u : azn(64)) | azn(2) << 8;
    }
    for (i = 0; i < GXDEC_XF_MEM; i++) r->xf_mem[i] = fwz();
    for (i = 0; i < 8; i++) r->xf_mem[0x600 + 16 * i + 3] = az();
    /* RKO (02/12/26 19:36) — T9.10b (B): a veces las luces muy cerca del origen (con vértices cerca: d2 < 1, la rama de §V2 «L/d si d2 > 0») */
    if (azn(3) == 0)
        for (i = 0; i < 8; i++) {
            unsigned q;
            for (q = 10; q < 13; q++) {
                float f;
                memcpy(&f, &r->xf_mem[0x600 + 16 * i + q], 4), f *= 0.0625f, memcpy(&r->xf_mem[0x600 + 16 * i + q], &f, 4);
            }
        }
}
static void vtx_azar(GxTevVtxEnt* v) {
    unsigned i, j;
    memset(v, 0, sizeof *v);
    for (i = 0; i < 3; i++) v->pos[i] = fz(), v->nrm[i] = fz(), v->bin[i] = fz(), v->tan[i] = fz();
    if (azn(4) == 0) for (i = 0; i < 3; i++) v->nrm[i] = v->nrm[i] * 0.001f;
    else if (azn(16) == 0) v->nrm[0] = v->nrm[1] = v->nrm[2] = 0.0f;
    for (i = 0; i < 2; i++)
        for (j = 0; j < 4; j++) v->clr[i][j] = azb();
    for (i = 0; i < 8; i++) v->tex[i][0] = fz(), v->tex[i][1] = fz();
    for (i = 0; i < 12; i++) v->m_pos[i] = fz();
    if (azn(3) == 0) for (i = 0; i < 12; i++) v->m_pos[i] *= 0.0625f; /* vértices cerca del origen (y de las luces cercanas) */
    for (i = 0; i < 9; i++) v->m_nrm[i] = fz();
    for (i = 0; i < 8; i++)
        for (j = 0; j < 12; j++) v->m_tex[i][j] = fz();
}
static int sintetico(uint32_t n_iter) {
    static GxRegFile r;
    static GxTevDesc d;
    GxTevBanco k;
    uint32_t it;
    unsigned i;
    memset(&C, 0, sizeof C);
    g_dff = "sintetico", g_primera = 0;
    for (it = 0; it < n_iter && !g_error_gl; it++) {
        const Prog* p;
        Fila* f;
        VDib* vd = NULL;
        reg_azar(&r, &k);
        if (g_sin_post) r.xf_reg[0x12] = 0; /* diagnóstico: sin dual tex (ni normalizar ni post-matriz) */
        memset(&d, 0, sizeof d);
        gxtev_describir(&r, &k, &d);
        C.dibujos++;
        if ((p = programa(&d)) == NULL) { g_error_gl = 1; break; }
        f = fila_nueva(p, &d);
        for (i = 0; i < W_FILA; i++) {
            GxTevPixEnt e;
            if (i < W_FILA - NBORDE) pix_azar(&e); else pix_borde(r.bp[0xEF] & 0xFFFFFFu, r.bp[0xF0] & 31u, i - (W_FILA - NBORDE), &e);
            fila_caso(f, &e);
        }
        for (i = 0; i < 4; i++) {
            GxTevVtxEnt ve;
            vtx_azar(&ve);
            vtx_meter(p, &d, NULL, &vd, &ve);
        }
        if (g_nprog >= 256) pix_vaciar(), vtx_vaciar(), progs_soltar();
    }
    pix_vaciar(), vtx_vaciar();
    return escribir("sintetico", &C, g_vtx_fallo);
}

static void escribir_ulp(void) {
    unsigned f, b;
    printf("#ULP del vértice (GPU − gxtev_vertice, por float)\tcampo");
    for (b = 0; b < NB; b++) printf("\t%s", g_bnom[b]);
    printf("\tmáx\n");
    for (f = 0; f < F_N; f++) {
        printf("ulp\t%s", g_fnom[f]);
        for (b = 0; b < NB; b++) printf("\t%llu", (unsigned long long)U.hist[f][b]);
        printf("\t%llu\n", (unsigned long long)U.max[f]);
    }
    printf("efecto\tclr_q8 (colores usados, floor(sat·255+0.5))\tΔ0 %llu\tΔ1 %llu\tΔ>1 %llu\tde %llu\n", (unsigned long long)U.q8[0],
           (unsigned long long)U.q8[1], (unsigned long long)U.q8[2], (unsigned long long)U.q8_usados);
    printf("efecto\ttex (texeles de la textura que muestrea)\t<1/4096 %llu\t<1/1024 %llu\t<1/256 %llu\t<1/16 %llu\t>=1/16 %llu\tmáx %.3g texel\n",
           (unsigned long long)U.tex_hist[0], (unsigned long long)U.tex_hist[1], (unsigned long long)U.tex_hist[2], (unsigned long long)U.tex_hist[3],
           (unsigned long long)U.tex_hist[4], U.tex_texel_max);
    printf("efecto\ttex lejos (|s/q| o |t/q| > 16, sin juzgar)\t%llu\n", (unsigned long long)U.tex_lejos);
    printf("efecto\tpos (píxeles de pantalla)\t<1/1024 %llu\t<1/256 %llu\t<1/16 %llu\t>=1/16 %llu\tmáx %.3g px\n", (unsigned long long)U.pos_hist[0],
           (unsigned long long)U.pos_hist[1], (unsigned long long)U.pos_hist[2], (unsigned long long)U.pos_hist[3], U.pos_px_max);
    printf("efecto\tpos fuera de la pantalla (|ndc| > 2 o z >= 0, sin juzgar)\t%llu\n", (unsigned long long)U.pos_fuera);
    printf("textos\tclaves %u\tdistintos: glsl_v %u glsl_f %u banco_v %u banco_f %u cg_v %u cg_f %u\n", (unsigned)(T.claves ? T.claves : C.claves), (unsigned)g_tset_n[T_GV],
           (unsigned)g_tset_n[T_GF], (unsigned)g_tset_n[T_BV], (unsigned)g_tset_n[T_BF], (unsigned)g_tset_n[T_CV], (unsigned)g_tset_n[T_CF]);
}

int main(int argc, char** argv) {
    static Dff d;
    unsigned i, n_rutas = 0, cap = 0, abiertos = 0;
    char** rutas = NULL;
    long sint = -1;
    int a, mal = 0;
    for (a = 1; a < argc; a++) {
        if (strcmp(argv[a], "--semilla") == 0 && a + 1 < argc) g_s = strtoull(argv[++a], NULL, 0);
        else if (strcmp(argv[a], "--sintetico") == 0 && a + 1 < argc) sint = atol(argv[++a]);
        else if (strcmp(argv[a], "--n") == 0 && a + 1 < argc) g_n = (unsigned)atoi(argv[++a]);
        else if (strcmp(argv[a], "--bancos") == 0 && a + 1 < argc) g_bancos = (unsigned)atoi(argv[++a]);
        else if (strcmp(argv[a], "--vmax") == 0 && a + 1 < argc) g_vmax = (unsigned)atoi(argv[++a]);
        else if (strcmp(argv[a], "--rep") == 0 && a + 1 < argc) g_rep = (unsigned)atoi(argv[++a]);
        else if (strcmp(argv[a], "--difs") == 0 && a + 1 < argc) g_max_difs = atoi(argv[++a]);
        else if (strcmp(argv[a], "--vtx-estricto") == 0) g_vtx_estricto = 1;
        else if (strcmp(argv[a], "--clr-exacto") == 0) g_clr_exacto = 1;
        else if (strcmp(argv[a], "--sin-post") == 0) g_sin_post = 1;
        else if (strcmp(argv[a], "--lista") == 0 && a + 1 < argc) {
            FILE* l = fopen(argv[++a], "r");
            char linea[4096];
            if (l == NULL) return fprintf(stderr, "gxsomb_banco: no puedo leer %s\n", argv[a]), 2;
            while (fgets(linea, sizeof linea, l) != NULL) {
                size_t n = strcspn(linea, "\r\n");
                linea[n] = '\0';
                if (n == 0 || linea[0] == '#') continue;
                if (n_rutas == cap) rutas = (char**)realloc(rutas, (cap = cap ? 2u * cap : 64u) * sizeof *rutas);
                rutas[n_rutas] = (char*)malloc(n + 1);
                memcpy(rutas[n_rutas++], linea, n + 1);
            }
            fclose(l);
        } else if (argv[a][0] == '-') {
            fprintf(stderr, "uso: %s [--semilla S] [--n N] [--bancos M] [--vmax V] [--rep K] [--difs K] [--vtx-estricto] [--lista F] FICHERO.dff… | --sintetico N\n", argv[0]);
            return 2;
        } else {
            const size_t n = strlen(argv[a]);
            if (n_rutas == cap) rutas = (char**)realloc(rutas, (cap = cap ? 2u * cap : 64u) * sizeof *rutas);
            rutas[n_rutas] = (char*)malloc(n + 1);
            memcpy(rutas[n_rutas++], argv[a], n + 1);
        }
    }
    if (g_n > W_FILA - NBORDE) g_n = W_FILA - NBORDE;
    if (sint < 0 && n_rutas == 0) return fprintf(stderr, "gxsomb_banco: ningún .dff (son datos del juego: no se versionan)\n"), 77;
    if (!egl_iniciar()) return fprintf(stderr, "gxsomb_banco: sin EGL sin superficie / GLES 3 (salta)\n"), 77;
    g_fila = (Fila*)malloc(MAX_FILAS * sizeof *g_fila);
    printf("#dff\tframes\tdibujos\tfilas\tpixeles\tpix_dif\tpix_niebla±1\tdescarte_dif\talfa_efb_dif\tcentinela_dif\tvertices\tvtx_bit_a_bit\tvtx_fuera\tclaves\ttexto_dif\tcuerpo_dif\tbancos_mutados\tsaltados(--rep)\tpix_con_niebla\n");
    if (sint >= 0) {
        g_tex_umbral = 1.0 / 16;
        mal = sintetico((uint32_t)sint);
    } else {
        for (i = 0; i < n_rutas && !g_error_gl; i++) {
            if (dff_abrir(&d, rutas[i]) != DFF_OK) {
                fprintf(stderr, "gxsomb_banco: %s: %s\n", rutas[i], d.error);
                mal = 1;
                continue;
            }
            abiertos++;
            mal |= pasar_dff(rutas[i], &d);
            dff_cerrar(&d);
        }
        if (abiertos == 0) return fprintf(stderr, "gxsomb_banco: ningún .dff abierto\n"), 77;
        T.claves = g_nprog;
        mal |= escribir("TOTAL", &T, g_vtx_fallo);
    }
    escribir_ulp();
    if (g_error_gl) fprintf(stderr, "gxsomb_banco: error de GL/compilación (arriba)\n"), mal = 1;
    if (glGetError() != GL_NO_ERROR) fprintf(stderr, "gxsomb_banco: glGetError ≠ 0 al final\n"), mal = 1;
    for (i = 0; i < n_rutas; i++) free(rutas[i]);
    free(rutas), free(g_fila);
    return mal;
}
