/* RKO (08/12/26 16:01) — T9.16a (B): ctest «gxgl_tam_gl», EL TAMAÑO DEL EFB EN CALIENTE (gxgl_cambiar_tam, gxgl.h; el menú de la Vita: resolución, aspecto y ss) en el PC
 * con gxgl.c compilado con -DGXGL_SS (como en la Vita) y EGL sin superficie (llvmpipe; 77 sin EGL, como gxcopia_gl). Un GxGl VIVO recorre 48 cambios por las
 * 6 combinaciones de la Vita (960×544 / 725×544 / 847×480 / 640×480 / 480×272 / 363×272) × ss 1/2 y, tras cada uno:
 *   1. hace dos copias (RGB565 de 640×480 lógicos con caja y la del XFB) con gxgl_copia_probar sobre el mismo EFB al azar, y la presentación a 960×544,
 *      y las compara BYTE A BYTE con un GxGl RECIÉN INICIADO con ese tamaño (destinos, EFB de después y pantalla);
 *   2. CUENTA los objetos de GL vivos (texturas, FBO, renderbuffers y programas, con -Wl,--wrap de glGen…, glDelete…, glCreateProgram y glDeleteProgram):
 *      en la 3.ª y la 4.ª vuelta, los mismos que en la 2.ª en esa combinación (sin fugas; la 1.ª aún crea los programas de copia de cada ss, que se quedan), y tras cerrar todo, 0 (salvo los programas de copia, que viven
 *      con su GxGl y se cierran con él).
 * MUTANTE (argumento «mutante»; ctest «gxgl_tam_gl_mutante»): antes de cada cambio se pierden las copias sin borrarlas (n_ctex = 0 a mano, como haría un
 * cambio que solo las olvidara): tiene que salir con FUGA (objetos que crecen de una vuelta a otra). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES2/gl2.h>

#include "gxcopia_ref.h"
#include "gxestado.h"
#include "gxgl.h"

#ifndef GXGL_SS
#error "gxgl_tam_gl: gxgl.c y la prueba con -DGXGL_SS"
#endif

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

/* ---- las cuentas de objetos de GL (--wrap) ---- */
static long v_tex, v_fbo, v_rb, v_prog;
static long contar(GLsizei n, const GLuint* x) { long k = 0; GLsizei i; for (i = 0; i < n; i++) k += x[i] != 0; return k; }
void __real_glGenTextures(GLsizei n, GLuint* t);
void __real_glDeleteTextures(GLsizei n, const GLuint* t);
void __real_glGenFramebuffers(GLsizei n, GLuint* t);
void __real_glDeleteFramebuffers(GLsizei n, const GLuint* t);
void __real_glGenRenderbuffers(GLsizei n, GLuint* t);
void __real_glDeleteRenderbuffers(GLsizei n, const GLuint* t);
GLuint __real_glCreateProgram(void);
void __real_glDeleteProgram(GLuint p);
void __wrap_glGenTextures(GLsizei n, GLuint* t);
void __wrap_glDeleteTextures(GLsizei n, const GLuint* t);
void __wrap_glGenFramebuffers(GLsizei n, GLuint* t);
void __wrap_glDeleteFramebuffers(GLsizei n, const GLuint* t);
void __wrap_glGenRenderbuffers(GLsizei n, GLuint* t);
void __wrap_glDeleteRenderbuffers(GLsizei n, const GLuint* t);
GLuint __wrap_glCreateProgram(void);
void __wrap_glDeleteProgram(GLuint p);
void __wrap_glGenTextures(GLsizei n, GLuint* t) { __real_glGenTextures(n, t), v_tex += contar(n, t); }
void __wrap_glDeleteTextures(GLsizei n, const GLuint* t) { v_tex -= contar(n, t), __real_glDeleteTextures(n, t); }
void __wrap_glGenFramebuffers(GLsizei n, GLuint* t) { __real_glGenFramebuffers(n, t), v_fbo += contar(n, t); }
void __wrap_glDeleteFramebuffers(GLsizei n, const GLuint* t) { v_fbo -= contar(n, t), __real_glDeleteFramebuffers(n, t); }
void __wrap_glGenRenderbuffers(GLsizei n, GLuint* t) { __real_glGenRenderbuffers(n, t), v_rb += contar(n, t); }
void __wrap_glDeleteRenderbuffers(GLsizei n, const GLuint* t) { v_rb -= contar(n, t), __real_glDeleteRenderbuffers(n, t); }
GLuint __wrap_glCreateProgram(void) { GLuint p = __real_glCreateProgram(); v_prog += p != 0; return p; }
void __wrap_glDeleteProgram(GLuint p) { v_prog -= p != 0, __real_glDeleteProgram(p); }

static int egl_iniciar(void) { /* como gxcopia_red.c / gxgl_render.c: EGL_MESA_platform_surfaceless, sin superficie */
    PFNEGLGETPLATFORMDISPLAYEXTPROC gpd = (PFNEGLGETPLATFORMDISPLAYEXTPROC)eglGetProcAddress("eglGetPlatformDisplayEXT");
    EGLDisplay dpy = gpd ? gpd(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, NULL) : EGL_NO_DISPLAY;
    const EGLint at[] = {EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT, EGL_NONE};
    const EGLint ca[] = {EGL_CONTEXT_MAJOR_VERSION, 2, EGL_NONE};
    EGLConfig cfg;
    EGLContext ctx;
    EGLint n = 0;
    if (dpy == EGL_NO_DISPLAY || !eglInitialize(dpy, NULL, NULL)) return 0;
    if (!eglChooseConfig(dpy, at, &cfg, 1, &n) || n < 1) return 0;
    if (!eglBindAPI(EGL_OPENGL_ES_API)) return 0;
    ctx = eglCreateContext(dpy, cfg, EGL_NO_CONTEXT, ca);
    return ctx != EGL_NO_CONTEXT && eglMakeCurrent(dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, ctx);
}

static uint32_t lcg = 2026;
static uint32_t az(void) { return lcg = lcg * 1664525u + 1013904223u, lcg >> 8; }

typedef struct Combo { uint32_t alto; int a169; unsigned ss; } Combo;
static void tam(const Combo* c, uint32_t* w, uint32_t* h, float* ex, float* ey) {
    gxgl_tam((float)c->alto / 480.0f, c->a169 ? 960.0f / 544.0f : 0.0f, w, h);
    *ex = (float)*w / 640.0f, *ey = (float)*h / 480.0f;
}

/* las dos copias y la pantalla de un GxGl, en o (destino de la copia | XFB | pantalla 960×544 | EFB de después); devuelve los bytes escritos o 0 */
static size_t probar(GxGl* g, const uint8_t* efb, uint8_t* o) {
    const uint32_t W = g->cfg.ancho, H = g->cfg.alto;
    uint32_t bp[256], DW = 0, DH = 0;
    size_t n = 0;
    GxCopiaRef c;
    /* 1. RGB565 de los 640×480 lógicos con caja (mip) a una física de la RAM */
    memset(bp, 0, sizeof bp);
    bp[0x40] = 1u | (7u << 1), bp[0x49] = 0, bp[0x4A] = 639u | 479u << 10, bp[0x4B] = 0x00C00000u >> 5;
    bp[0x52] = 3u | ((4u & 7u) << 4) | (1u << 9) | (2u << 15);
    if (gxcopia_ref_describir(bp, g->ss_ancho, g->ss_alto, 640, 480, 1, 0, &c) != 0) return 0;
    bp[0x4D] = c.paso_esperado;
    if (gxgl_copia_probar(g, bp, efb, NULL, W, H, o, &DW, &DH, NULL, NULL) != 0) return 0;
    n += (size_t)DW * DH * 4u;
    /* 2. la del XFB (bit 14) */
    bp[0x52] = 3u | (1u << 14);
    if (gxgl_copia_probar(g, bp, efb, NULL, W, H, o + n, &DW, &DH, NULL, NULL) != 0) return 0;
    n += (size_t)DW * DH * 4u;
    /* el EFB de después (sin ss: la muestra de cada bloque) */
    if (gxgl_leer(g, g->ss_ancho, g->ss_alto, o + n) != 0) return 0;
    n += (size_t)g->ss_ancho * g->ss_alto * 4u;
    /* 3. la pantalla de la Vita (la presentación lee el XFB) */
    if (gxgl_presentar(g, 960, 544, 0, o + n) != 0) return 0;
    n += 960u * 544u * 4u;
    return n;
}

int main(int argc, char** argv) {
    static const Combo C[] = {{544, 1, 1}, {544, 0, 1}, {480, 1, 2}, {480, 0, 1}, {272, 1, 1}, {272, 0, 2},
                              {544, 1, 2}, {544, 0, 2}, {480, 1, 1}, {480, 0, 2}, {272, 1, 2}, {272, 0, 1}};
    const unsigned NC = sizeof C / sizeof C[0], VUELTAS = 4;
    const int mutante = argc > 1 && strcmp(argv[1], "mutante") == 0;
    long vivos1[sizeof C / sizeof C[0]][4];
    size_t TAM = (size_t)1920 * 1088 * 4u;
    uint8_t *efb = malloc(TAM), *oa = malloc(TAM * 6), *ob = malloc(TAM * 6);
    unsigned v, k, distintos = 0, fugas = 0, pasos = 0;
    GxEstado es, es2;
    GxGl g, f;
    GxGlCfg cfg;
    if (!egl_iniciar()) return fprintf(stderr, "gxgl_tam_gl: sin EGL sin superficie / GLES 2 (salta)\n"), 77;
    if (!efb || !oa || !ob) return 1;
    memset(&cfg, 0, sizeof cfg);
    tam(&C[0], &cfg.ancho, &cfg.alto, &cfg.esc_x, &cfg.esc_y);
    cfg.ancho169 = 1, cfg.ss = 1, cfg.copias = 1, cfg.xfb = 1;
    gxestado_iniciar(&es), gxestado_iniciar(&es2);
    if (gxgl_iniciar(&g, &cfg, &es) != 0) return fprintf(stderr, "gxgl_tam_gl: gxgl_iniciar: %s\n", g.error_txt), 1;
    for (v = 0; v < VUELTAS; v++)
        for (k = 0; k < NC; k++) {
            GxGlCfg cf = cfg;
            size_t na, nb, i;
            int rc;
            tam(&C[k], &cf.ancho, &cf.alto, &cf.esc_x, &cf.esc_y);
            cf.ancho169 = (uint8_t)C[k].a169, cf.ss = (uint8_t)C[k].ss;
            if (mutante) { /* el MUTANTE: las copias olvidadas en vez de borradas (n_ctex a 0 a mano: sus texturas se pierden) */
                g.n_ctex = 0;
            }
            rc = gxgl_cambiar_tam(&g, cf.ancho, cf.alto, cf.esc_x, cf.esc_y, C[k].a169, C[k].ss);
            CHECK(rc == 0);
            CHECK(g.ss == C[k].ss && g.ss_ancho == cf.ancho && g.ss_alto == cf.alto && g.cfg.ancho == cf.ancho * C[k].ss);
            for (i = 0; i < (size_t)g.cfg.ancho * g.cfg.alto * 4u; i++) efb[i] = (uint8_t)az();
            for (i = 3; i < (size_t)g.cfg.ancho * g.cfg.alto * 4u; i += 4) efb[i] = 255;
            na = probar(&g, efb, oa);
            /* el recién iniciado con ese tamaño, la misma prueba, y fuera */
            if (gxgl_iniciar(&f, &cf, &es2) != 0) return fprintf(stderr, "gxgl_tam_gl: gxgl_iniciar (nuevo): %s\n", f.error_txt), 1;
            nb = probar(&f, efb, ob);
            gxgl_cerrar(&f);
            CHECK(na != 0 && na == nb);
            if (na == 0 || na != nb || memcmp(oa, ob, na) != 0) distintos++;
            pasos++;
            if (v == 1) vivos1[k][0] = v_tex, vivos1[k][1] = v_fbo, vivos1[k][2] = v_rb, vivos1[k][3] = v_prog;
            else if (v > 1 && (vivos1[k][0] != v_tex || vivos1[k][1] != v_fbo || vivos1[k][2] != v_rb || vivos1[k][3] != v_prog)) fugas++;
            if (v == VUELTAS - 1 && (k == 0 || k == NC - 1))
                printf("  vuelta %u, %ux%u %s ss=%u: vivos tex %ld fbo %ld rb %ld prog %ld (2.ª vuelta: %ld %ld %ld %ld); %zu bytes comparados\n", v, cf.ancho,
                       cf.alto, C[k].a169 ? "16:9" : "4:3", C[k].ss, v_tex, v_fbo, v_rb, v_prog, vivos1[k][0], vivos1[k][1], vivos1[k][2], vivos1[k][3], na);
        }
    gxgl_cerrar(&g);
    printf("gxgl_tam_gl%s: %u cambios en caliente (%u combinaciones × %u vueltas): %u con algo distinto de un GxGl recién iniciado; %u con objetos de GL "
           "distintos de la 2.ª vuelta en la misma combinación (fugas); tras cerrar: tex %ld fbo %ld rb %ld prog %ld\n",
           mutante ? " (MUTANTE: copias perdidas sin borrar)" : "", pasos, NC, VUELTAS, distintos, fugas, v_tex, v_fbo, v_rb, v_prog);
    if (mutante) {
        CHECK(fugas > 0);
    } else {
        CHECK(distintos == 0 && fugas == 0);
        CHECK(v_tex == 0 && v_fbo == 0 && v_rb == 0 && v_prog == 0);
    }
    free(efb), free(oa), free(ob);
    if (fallos) fprintf(stderr, "gxgl_tam_gl: %d fallos\n", fallos);
    else printf("gxgl_tam_gl: OK\n");
    return fallos != 0;
}
