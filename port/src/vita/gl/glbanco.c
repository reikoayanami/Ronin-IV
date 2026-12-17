/* RKO (26/11/26 08:07) — T9.2 (B): SCON40004 «SCON4 vitaGL banco», el microbanco de la imagen en la Vita (ADR 008, T9.2: decidir vitaGL o
 * GXM directo en el camino caliente del backend). No corre el juego ni lee datos suyos: dibuja cargas SINTÉTICAS con la forma del censo de
 * T9.0 (docs/f9/imagen.md: 2071-6389 dibujos y 50-95 k vértices por frame, 3-30 vértices por dibujo, 113-264 lotes de estado) y mide en µs
 * (sceKernelGetProcessTimeWide) lo que cuesta cada cosa en la CPU y, con sincronía explícita (glFinish = sceGxmFinish, gxm.c de vitaGL), en
 * la GPU. Un pase por proceso: vitaGL se inicia una vez por proceso (vglInitExtended fija resolución y MSAA), así que el menú y la cadena se
 * relanzan con sceAppMgrLoadExec como el banco (port/src/vita/banco.c).
 *
 * Pases (una línea por pase en ux0:data/scon4/gl/pases.txt: «nombre TIPO clave=valor…»; sin fichero, la lista de serie de abajo):
 *   S  sombreadores CG compilados en la consola y caché GXP. fase=compilar: arranca el compilador (libshacccg vía vitaShaRK), compila K
 *      pares vértice+fragmento (TEV sintéticos de 1-3 etapas), enlaza, guarda en ux0:data/scon4/gxp/ el binario de programa de vitaGL
 *      (glGetProgramBinary) y los GXP crudos (vglGetShaderBinary sin su prefijo), y pinta cada programa en un cuadro y lee su píxel.
 *      fase=cargar (OTRO proceso): los vuelve a leer por los dos caminos (glProgramBinary; vglShaderGxpBinary + glLinkProgram), mide cada
 *      uno, comprueba que el compilador NO llegó a arrancar (is_shark_online de vitaGL) y que el píxel de cada programa es el mismo.
 *   D  dibujos: N dibujos por frame en M lotes de estado (programa, textura, mezcla, profundidad), un uniforme de matriz por dibujo, por
 *      cuatro caminos: cli (arrays de cliente: vitaGL copia cada dibujo a su pool temporal), vbo (un VBO con glBufferData por frame),
 *      map (bloques propios de memoria de la GPU colgados del VBO con vglBufferData: sin copias) y gxm (sceGxm directo con los mismos
 *      bloques, sombreadores y texturas: SetVertexProgram/FragmentProgram/Texture/uniformes/sceGxmDraw sobre el contexto de vitaGL).
 *      fin=1: glFinish antes de presentar (separa CPU y GPU); fin=0: sin sincronía ni vsync (el periodo = el máximo de los dos).
 *   E  copias del EFB: la escena en un FBO de 960×544 o 720×408, k copias por frame (glCopyTexSubImage2D, que en vitaGL es glReadPixels
 *      + glTexSubImage2D con sceGxmFinish; o glBlitFramebuffer a otro FBO, un dibujo en la GPU) y 50 dibujos que leen la copia.
 *   A  MSAA (msaa=0|2|4, por proceso): la carga de D (map) + capas de relleno a pantalla completa, y la prueba del borde: un triángulo
 *      blanco girado sobre negro, glReadPixels y cuántos píxeles intermedios hay (0 sin MSAA; > 0 = MSAA de verdad activo).
 *   T  texturas: DXT1 (CMPR transcodificado), P8 y P4 (paletas de GL_PALETTE*_OES) y RGBA8: residentes frente a subidas en cada frame.
 * Comunes: w= h= (resolución de vglInitExtended, 960×544 por defecto), msaa=, fr= (frames medidos), cal= (de calentamiento).
 * Resultados (ux0:data/scon4/res/): gl.<NN><TIPO>.<variante>.tsv (una fila por combinación: p50/p95/p99/media de cada medida),
 * .txt (el resumen legible) y gl.resumen.<variante>.txt (una línea por pase, se añade). En pantalla: lo mismo, con la fuente 8×8 de
 * debugScreen de los ejemplos de VitaSDK pintada por la CPU en el framebuffer desde la callback de presentación de vitaGL
 * (vglSetDisplayCallback; debugScreen no vale con vitaGL: tiene su propio framebuffer).
 * Uso: sin argumentos = menú (arriba/abajo, X ejecuta, TRIÁNGULO ejecuta desde ahí en cadena, START sale); «-e N» = el pase N; «-c» =
 * encadenar con el siguiente (cuenta de 5 s; CÍRCULO para); «-s» = salir al acabar (Vita3K). Arranque sin botones (vita-agent-use «app
 * launch» no pasa argumentos): si existe ux0:data/scon4/gl/auto.txt con un número N, el menú lo BORRA (una sola vez) y encadena desde N.
 * vitaGL (Rinnegatamante, LGPL-3) se enlaza desde ~/vitasdk (vdpm, «make NO_DEBUG=1»; su cabecera = el commit df63ce8 del 18/07/26);
 * lo que se dice de su comportamiento está leído en ese commit (build/t92/b/ext/vitaGL, clon citado en el informe de B). Nada copiado. */
/* Solo para la Vita: fuera de ella (tools/protoxtu.py preprocesa todo port/src con el gcc del PC, sin vitaGL) es una TU vacía. */
#if defined(__vita__)
#include <vitaGL.h>
#include <psp2/appmgr.h>
#include <psp2/ctrl.h>
#include <psp2/gxm.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/power.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "debugScreen.h" /* el tipo de la fuente; y la fuente 8×8 (debugScreenFont.c de los ejemplos de VitaSDK: PSPSDK, BSD), que se
                           * incluye como la incluye debugScreen.c: se compila desde $VITASDK, no se copia */
#include "debugScreenFont.c"

#ifndef VGLB_VARIANTE
#define VGLB_VARIANTE "vdpm"
#endif
#define DIR "ux0:data/scon4"
#define DIR_RES DIR "/res"
#define DIR_GXP DIR "/gxp"
/* VGLB_FINO: la variante enlazada con un vitaGL propio compilado con los «speedhacks» de dibujo (construir_gl.sh fino; ver el informe):
 * con DRAW_SPEEDHACK vitaGL pasa los punteros tal cual (sin copiar los arrays de cliente: la RAM normal no está mapeada para la GPU) y
 * glDrawArrays IGNORA «first» (custom_shaders.c, handle_speedhack_attrib): solo corre D sin cli, y los caminos vbo/map fijan los 3 punteros
 * de atributo en cada dibujo. Lista y fichero de pases propios. */
#ifdef VGLB_FINO
#define FICH_PASES DIR "/gl/pases_fino.txt"
#else
#define FICH_PASES DIR "/gl/pases.txt"
#endif

/* Globales de vitaGL (públicos en libvitaGL.a: nm) que el camino gxm y las comprobaciones necesitan. */
extern SceGxmContext* gxm_context;
extern SceGxmShaderPatcher* gxm_shader_patcher;
extern SceGxmMultisampleMode msaa_mode;
extern GLboolean is_shark_online;
extern int DISPLAY_WIDTH, DISPLAY_HEIGHT;

/* La presentación de arranque de vitaGL (splashscreen.c: un hilo con un 2.º contexto de GXM hasta el primer scene_reset) se anula con
 * -Wl,--wrap=invoke_splashscreen: cuelga Vita3K (memoria vita3k-setup) y en el aparato solo añadiría segundos a cada proceso. */
void __wrap_invoke_splashscreen(void) {}

/* Cuántas veces compila de verdad el compilador de la consola en este proceso (vitaShaRK → libshacccg; vitaGL lo llama desde
 * vgl_compile_shader y, en el GL fijo, desde ffp.c), y cuánto tarda: -Wl,--wrap=shark_compile_shader_extended. vitaGL arranca libshacccg
 * siempre en vglInit* (init_gxm → start_shader_compiler), así que «el compilador cargado» no prueba nada; «0 compilaciones» sí. */
static unsigned g_compilaciones;
static uint64_t g_compila_us, g_init_us;
SceGxmProgram* __real_shark_compile_shader_extended(const char* src, uint32_t* size, shark_type type, shark_opt opt, int32_t fm, int32_t fp, int32_t fi);
SceGxmProgram* __wrap_shark_compile_shader_extended(const char* src, uint32_t* size, shark_type type, shark_opt opt, int32_t fm, int32_t fp, int32_t fi) {
    uint64_t t0 = sceKernelGetProcessTimeWide();
    SceGxmProgram* r = __real_shark_compile_shader_extended(src, size, type, opt, fm, fp, fi);
    g_compila_us += sceKernelGetProcessTimeWide() - t0;
    g_compilaciones++;
    return r;
}

/* El montón de newlib, fijo (32 MiB: el banco usa unos pocos): el resto de la memoria de usuario se la queda vitaGL en vglInitExtended. */
unsigned int _newlib_heap_size_user = 32 * 1024 * 1024;

/* ---------------------------------------------------------------- utilidades */
static uint64_t us(void) { return sceKernelGetProcessTimeWide(); }

static FILE* g_log;  /* .txt del pase */
static FILE* g_tsv;  /* .tsv del pase */
static char g_base[160];

/* Texto en pantalla: 40 líneas de 118 columnas a 8×8 en 960×544 (la callback lo pinta en cada framebuffer que se presenta). */
#define TX_LIN 64
#define TX_COL 118
static char g_tx[TX_LIN][TX_COL + 1];
static volatile int g_tx_n;
static volatile int g_tx_on = 1;
static char g_estado[TX_COL + 1]; /* la línea de estado (abajo) */

static void tx_linea(const char* s) {
    int n = g_tx_n;
    if (n >= TX_LIN) { memmove(g_tx[0], g_tx[1], sizeof g_tx[0] * (TX_LIN - 1)); n = TX_LIN - 1; }
    snprintf(g_tx[n], sizeof g_tx[n], "%s", s);
    g_tx_n = n + 1;
}
static void LOG(const char* fmt, ...) {
    char b[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(b, sizeof b, fmt, ap);
    va_end(ap);
    if (g_log) { fputs(b, g_log); fflush(g_log); }
    char* p = b;
    while (*p) { /* a pantalla, línea a línea */
        char* q = strchr(p, '\n');
        if (q) *q = 0;
        if (*p || q) tx_linea(p);
        if (!q) break;
        p = q + 1;
    }
}
static void estado(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(g_estado, sizeof g_estado, fmt, ap);
    va_end(ap);
}

static void pinta_cad(uint32_t* fb, int stride, int w, int h, int x0, int y0, const char* s, uint32_t col) {
    const PsvDebugScreenFont* f = &psvDebugScreenFont;
    for (; *s && x0 + 8 <= w; s++, x0 += 8) {
        const unsigned char* g = f->glyphs + (unsigned char)*s * 8;
        for (int y = 0; y < 8 && y0 + y < h; y++) {
            uint32_t* l = fb + (y0 + y) * stride + x0;
            unsigned char bits = g[y];
            for (int x = 0; x < 8; x++) l[x] = (bits & (0x80 >> x)) ? col : 0xFF000000u;
        }
    }
}
/* Callback de presentación (hilo de la cola de display de vitaGL): pinta el texto encima del frame ya terminado por la GPU. Durante la
 * medida (g_tx_on = 0) solo la línea de estado: el resto costaría tiempo en otro hilo mientras se mide. */
static void al_presentar(void* framebuf) {
    uint32_t* fb = framebuf;
    int w = DISPLAY_WIDTH, h = DISPLAY_HEIGHT, stride = (w + 63) & ~63;
    if (g_tx_on) {
        int n = g_tx_n, max = h / 9 - 2, desde = n > max ? n - max : 0;
        for (int i = desde; i < n; i++) pinta_cad(fb, stride, w, h, 4, 4 + (i - desde) * 9, g_tx[i], 0xFFFFFFFFu);
    }
    pinta_cad(fb, stride, w, h, 4, h - 12, g_estado, 0xFF40FF40u);
}

/* estadísticos: p50/p95/p99/media de un vector de µs */
typedef struct { double p50, p95, p99, media, max; } Est;
static int cmp_u32(const void* a, const void* b) { uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b; return x < y ? -1 : x > y; }
static Est est(const uint32_t* v, int n) {
    Est e = {0};
    if (n <= 0) return e;
    uint32_t* c = malloc(n * sizeof *c);
    memcpy(c, v, n * sizeof *c);
    qsort(c, n, sizeof *c, cmp_u32);
    double s = 0;
    for (int i = 0; i < n; i++) s += c[i];
    e.media = s / n / 1000.0;
    e.p50 = c[(n - 1) * 50 / 100] / 1000.0;
    e.p95 = c[(n - 1) * 95 / 100] / 1000.0;
    e.p99 = c[(n - 1) * 99 / 100] / 1000.0;
    e.max = c[n - 1] / 1000.0;
    free(c);
    return e;
}

/* parámetros «clave=valor» de la línea del pase */
typedef struct { char nombre[32]; char tipo[4]; char kv[16][64]; int nkv; } Pase;
static const char* par(const Pase* p, const char* k, const char* def) {
    size_t n = strlen(k);
    for (int i = 0; i < p->nkv; i++)
        if (!strncmp(p->kv[i], k, n) && p->kv[i][n] == '=') return p->kv[i] + n + 1;
    return def;
}
static int par_i(const Pase* p, const char* k, int def) { const char* v = par(p, k, NULL); return v ? atoi(v) : def; }
/* lista «a,b,c» de enteros */
static int lista_i(const char* s, int* out, int max) {
    int n = 0;
    while (s && *s && n < max) { out[n++] = atoi(s); s = strchr(s, ','); if (s) s++; }
    return n;
}

/* La lista de serie (la misma que build/t92/orq/vita/scon4/gl/pases.txt del kit) */
#ifdef VGLB_FINO
static const char* PASES_SERIE[] = {
    "dibujos_sinc D fin=1 modos=vbo,map,gxm n=1000,2000,3000,6000 m=100,200,300 fr=90 cal=10",
    "dibujos_libre D fin=0 modos=vbo,map,gxm n=3000,6000 m=200 fr=120 cal=10",
    NULL};
#else
static const char* PASES_SERIE[] = {
    "sombra_compilar S fase=compilar k=24",
    "sombra_cargar S fase=cargar k=24",
    "dibujos_sinc D fin=1 modos=cli,vbo,map,gxm n=1000,2000,3000,6000 m=100,200,300 fr=90 cal=10",
    "dibujos_libre D fin=0 modos=cli,vbo,map,gxm n=3000,6000 m=200 fr=120 cal=10",
    "msaa0 A msaa=0 fr=150",
    "msaa2 A msaa=2 fr=150",
    "msaa4 A msaa=4 fr=150",
    "efb E n=2000 m=100 fr=100",
    "texturas T fr=100",
    "msaa4_720 A msaa=4 w=720 h=408 fr=150",
    "dibujos_vram D fin=1 modos=map,gxm n=3000,6000 m=200 fr=90 cal=10 mem=vram",
    NULL};
#endif

static Pase g_pases[40];
static int g_npases;
static void pases_cargar(void) {
    char lin[512];
    FILE* f = fopen(FICH_PASES, "r");
    int i = 0;
    for (;;) {
        const char* s;
        if (f) { if (!fgets(lin, sizeof lin, f)) break; s = lin; }
        else { if (!PASES_SERIE[i]) break; s = PASES_SERIE[i++]; }
        if (*s == '#' || *s == '\n' || *s == '\r' || !*s) continue;
        Pase* p = &g_pases[g_npases];
        memset(p, 0, sizeof *p);
        char tmp[512];
        snprintf(tmp, sizeof tmp, "%s", s);
        char* t = strtok(tmp, " \t\r\n");
        if (!t) continue;
        snprintf(p->nombre, sizeof p->nombre, "%s", t);
        t = strtok(NULL, " \t\r\n");
        if (!t) continue;
        snprintf(p->tipo, sizeof p->tipo, "%s", t);
        while ((t = strtok(NULL, " \t\r\n")) && p->nkv < 16) snprintf(p->kv[p->nkv++], sizeof p->kv[0], "%s", t);
        if (++g_npases == 40) break;
    }
    if (f) fclose(f);
}

/* mando */
static uint32_t g_ant;
static uint32_t boton(void) {
    SceCtrlData c;
    sceCtrlPeekBufferPositive(0, &c, 1);
    uint32_t nuevos = c.buttons & ~g_ant;
    g_ant = c.buttons;
    return nuevos;
}

/* presentar un frame vacío (para el texto) */
static void frame_vacio(void) {
    glClearColor(0.f, 0.f, 0.f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    vglSwapBuffers(GL_FALSE);
}

/* ---------------------------------------------------------------- sombreadores */
/* Vértice común: posición float3, color u8×4 normalizado, uv float2 (24 bytes, como los vértices LE des-indexados del backend); la matriz
 * de posición de GX (3×4) por dibujo en el uniforme mtx[3]. */
static const char* VS_CG =
    "void main(float3 pos, float4 col, float2 uv, uniform float4 mtx[3],\n"
    "          float4 out vPos : POSITION, float4 out vCol : COLOR0, float2 out vUv : TEXCOORD0)\n"
    "{\n"
    "  float4 p = float4(pos, 1.0f);\n"
    "  vPos = float4(dot(mtx[0], p), dot(mtx[1], p), dot(mtx[2], p), 1.0f);\n"
    "  vCol = col;\n"
    "  vUv = uv;\n"
    "}\n";
/* Fragmento «TEV» sintético de 1-3 etapas: las operaciones típicas de las combinaciones del censo (modular, mezclar con una constante,
 * sumar con sesgo, konst por textura + color, alfa de la textura, escala ×2) y la comparación de alfa (discard) en la mitad. */
static const char* OPS[6] = {
    "c = c * t;",
    "c = lerp(c, t, kon[0].a);",
    "c = saturate(c + t - 0.5f);",
    "c = t * kon[0] + c * kon[1];",
    "c = float4(c.rgb * t.a, c.a);",
    "c = saturate(c * 2.0f);",
};
static void fs_cg(int k, char* out, size_t n) {
    int etapas = 1 + k % 3, alfa = (k / 3) % 2;
    int o = snprintf(out, n,
                     "float4 main(float4 vCol : COLOR0, float2 vUv : TEXCOORD0, uniform sampler2D tex, uniform float4 kon[2]) : COLOR\n"
                     "{\n  float4 t = tex2D(tex, vUv);\n  float4 c = vCol;\n");
    for (int s = 0; s < etapas; s++) o += snprintf(out + o, n - o, "  %s\n", OPS[(k / 6 + s * 5 + s * k) % 6]);
    o += snprintf(out + o, n - o, "  c.rgb = c.rgb * %.4ff;\n", 1.0f - k * 0.001f); /* cada k, un programa distinto */
    if (alfa) o += snprintf(out + o, n - o, "  if (c.a <= kon[1].a) discard;\n");
    snprintf(out + o, n - o, "  return c;\n}\n");
}
/* Programa liso (sin textura) para la prueba del borde de MSAA. */
static const char* FS_LISO = "float4 main(float4 vCol : COLOR0) : COLOR\n{\n  return vCol;\n}\n";

static uint32_t fnv(const void* p, size_t n) {
    const uint8_t* b = p;
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; i++) h = (h ^ b[i]) * 16777619u;
    return h;
}
static int escribir(const char* ruta, const void* d, size_t n) {
    FILE* f = fopen(ruta, "wb");
    if (!f) return -1;
    size_t w = fwrite(d, 1, n, f);
    fclose(f);
    return w == n ? 0 : -1;
}
static void* leer(const char* ruta, size_t* n) {
    FILE* f = fopen(ruta, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long l = ftell(f);
    fseek(f, 0, SEEK_SET);
    void* d = malloc(l > 0 ? l : 1);
    *n = fread(d, 1, l, f);
    fclose(f);
    return d;
}

/* GXP crudo de un sombreador ya compilado: vglGetShaderBinary da el formato serializado de vitaGL (custom_shaders.c, serialize_shader:
 * u32 nº de uniformes de matriz + sus índices + el GXP); el GXP empieza por «GXP\0». Devuelve su tamaño (0 = no se pudo). */
static GLsizei gxp_crudo(GLuint sh, uint8_t* buf, GLsizei cap, const uint8_t** gxp) {
    GLsizei len = 0;
    vglGetShaderBinary(sh, cap, &len, buf);
    if (len < 8) return 0;
    uint32_t nmat;
    memcpy(&nmat, buf, 4);
    size_t off = 4 * (1 + (size_t)nmat);
    if (off + 4 > (size_t)len || memcmp(buf + off, "GXP", 4)) return 0;
    *gxp = buf + off;
    return len - (GLsizei)off;
}

static int compila(GLenum tipo, const char* src, GLuint* out, uint32_t* t_us) {
    GLuint s = glCreateShader(tipo);
    GLint len = (GLint)strlen(src);
    glShaderSource(s, 1, &src, &len);
    uint64_t t0 = us();
    glCompileShader(s);
    *t_us = (uint32_t)(us() - t0);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char b[512];
        GLsizei n = 0;
        glGetShaderInfoLog(s, sizeof b, &n, b);
        LOG("compilar FALLO: %.*s\n", (int)n, b);
        return -1;
    }
    *out = s;
    return 0;
}
static void atributos(GLuint p) {
    glBindAttribLocation(p, 0, "pos");
    glBindAttribLocation(p, 1, "col");
    glBindAttribLocation(p, 2, "uv");
}
static int enlaza(GLuint p, uint32_t* t_us) {
    uint64_t t0 = us();
    glLinkProgram(p);
    if (t_us) *t_us = (uint32_t)(us() - t0);
    GLint ok = 0;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    return ok ? 0 : -1;
}

#define KMAX 160
typedef struct {
    GLuint prog;
    GLint u_mtx, u_kon;
    /* para el camino gxm */
    const uint8_t* fgxp;
    GLsizei fgxp_n;
    SceGxmShaderPatcherId fid;
    SceGxmFragmentProgram* fp[3]; /* por modo de mezcla */
    const SceGxmProgramParameter* par_kon; /* NULL si el compilador lo quitó (no se usa) */
} Prog;
static Prog g_prog[KMAX];
static int g_nprog;
static uint8_t* g_vgxp; /* GXP crudo del vértice (copia propia) */
static GLsizei g_vgxp_n;

static void prog_ubicar(Prog* p) {
    p->u_mtx = glGetUniformLocation(p->prog, "mtx");
    p->u_kon = glGetUniformLocation(p->prog, "kon");
    glUseProgram(p->prog);
    GLint ut = glGetUniformLocation(p->prog, "tex");
    if (ut != -1) glUniform1i(ut, 0);
}

/* Obtiene los programas 0..k-1 para los pases D/E/A/T: de la caché de S si está (glProgramBinary), si no, compilando (y lo dice). Además
 * guarda los GXP crudos del vértice y de cada fragmento para el camino gxm. */
static int programas(int k) {
    static uint8_t buf[256 * 1024];
    if (k > KMAX) k = KMAX;
    int de_cache = 0, compilados = 0;
    uint64_t t0 = us();
    for (int i = 0; i < k; i++) {
        char ruta[96], fs[1024];
        size_t n = 0;
        Prog* p = &g_prog[i];
        memset(p, 0, sizeof *p);
        snprintf(ruta, sizeof ruta, DIR_GXP "/p%03d.vglb", i);
        void* b = leer(ruta, &n);
        snprintf(ruta, sizeof ruta, DIR_GXP "/f%03d.gxp", i);
        size_t nf = 0;
        void* f = leer(ruta, &nf);
        if (b && f) {
            p->prog = glCreateProgram();
            glProgramBinary(p->prog, 0, b, (GLsizei)n);
            GLint ok = 0;
            glGetProgramiv(p->prog, GL_LINK_STATUS, &ok);
            if (ok) {
                p->fgxp = f;
                p->fgxp_n = (GLsizei)nf;
                de_cache++;
                free(b);
                if (!g_vgxp) { g_vgxp = leer(DIR_GXP "/v.gxp", &n); g_vgxp_n = (GLsizei)n; }
                prog_ubicar(p);
                continue;
            }
        }
        free(b);
        free(f);
        GLuint vs, fsh;
        uint32_t t;
        fs_cg(i, fs, sizeof fs);
        if (compila(GL_CG_VERTEX_SHADER_EXT, VS_CG, &vs, &t) || compila(GL_CG_FRAGMENT_SHADER_EXT, fs, &fsh, &t)) return -1;
        p->prog = glCreateProgram();
        glAttachShader(p->prog, vs);
        glAttachShader(p->prog, fsh);
        atributos(p->prog);
        if (enlaza(p->prog, NULL)) { LOG("enlazar FALLO (programa %d)\n", i); return -1; }
        const uint8_t* g;
        GLsizei gn = gxp_crudo(fsh, buf, sizeof buf, &g);
        if (gn) { p->fgxp = malloc(gn); memcpy((void*)p->fgxp, g, gn); p->fgxp_n = gn; }
        if (!g_vgxp && (gn = gxp_crudo(vs, buf, sizeof buf, &g))) { g_vgxp = malloc(gn); memcpy(g_vgxp, g, gn); g_vgxp_n = gn; }
        compilados++;
        prog_ubicar(p);
    }
    g_nprog = k;
    LOG("programas: %d de la caché GXP, %d compilados (%.1f ms)\n", de_cache, compilados, (us() - t0) / 1000.0);
    return 0;
}

/* ---------------------------------------------------------------- geometría sintética */
typedef struct { float x, y, z; uint8_t r, g, b, a; float u, v; } Vtx; /* 24 bytes */
static uint32_t lcg(uint32_t* s) { *s = *s * 1664525u + 1013904223u; return *s >> 8; }

typedef struct {
    int n, m, v;        /* dibujos, lotes, vértices objetivo */
    int* cnt;           /* vértices de cada dibujo (múltiplo de 3) */
    int* first;         /* primer vértice de cada dibujo */
    int total;          /* vértices del frame */
} Carga;
static void carga_hacer(Carga* c, int n, int m, int v) {
    c->n = n; c->m = m < 1 ? 1 : (m > n ? n : m); c->v = v;
    c->cnt = realloc(c->cnt, n * sizeof(int));
    c->first = realloc(c->first, n * sizeof(int));
    int media = v / n; /* vértices por dibujo: 3..2·media-3, múltiplo de 3; la media, entre 3 y 30 (censo T9.0: 3-30 por dibujo) */
    if (media < 3) media = 3;
    if (media > 30) media = 30;
    int kk = (2 * media) / 3 - 1;
    if (kk < 1) kk = 1;
    uint32_t s = 12345;
    c->total = 0;
    for (int i = 0; i < n; i++) {
        int k = 3 * (1 + (int)(lcg(&s) % kk));
        c->first[i] = c->total;
        c->cnt[i] = k;
        c->total += k;
    }
}
/* Escribe los vértices del frame f (cambian de frame a frame: el backend los genera de la FIFO cada vez). Triángulos pequeños (≈ 20-60
 * píxeles) repartidos por la pantalla, con su z, color y uv. */
static void carga_vertices(const Carga* c, Vtx* out, int f) {
    for (int i = 0; i < c->n; i++) {
        uint32_t s = (uint32_t)i * 2654435761u;
        float cx = (lcg(&s) % 2000) / 1000.f - 1.f, cy = (lcg(&s) % 2000) / 1000.f - 1.f;
        float z = 0.1f + (lcg(&s) % 800) / 1000.f, tam = 0.03f + (lcg(&s) % 80) / 1000.f;
        float dx = ((f * 7 + i) % 16) * 0.001f;
        uint8_t r = lcg(&s), g = lcg(&s), b = lcg(&s);
        Vtx* o = out + c->first[i];
        for (int j = 0; j < c->cnt[i]; j++) {
            float a = (float)(j % 3) * 2.0944f + (float)(j / 3) * 0.37f;
            float ca = 1.f - a * a * 0.5f + a * a * a * a / 24.f; /* sin/cos baratos: bastan para la forma */
            float sa = a - a * a * a / 6.f + a * a * a * a * a / 120.f;
            o[j].x = cx + dx + tam * ca;
            o[j].y = cy + tam * sa;
            o[j].z = z;
            o[j].r = r; o[j].g = g; o[j].b = b; o[j].a = 200;
            o[j].u = (j % 3) * 0.5f;
            o[j].v = (j % 3 == 1) ? 1.f : 0.f;
        }
    }
}

/* texturas residentes de los pases D/E/A: DXT1 128×128 (bloques pseudoaleatorios: cualquier bit vale en DXT1) */
#define NTEX 16
static GLuint g_tex[NTEX];
static const SceGxmTexture* g_gtex[NTEX];
static void texturas_residentes(void) {
    static uint8_t d[128 * 128 / 2];
    glGenTextures(NTEX, g_tex);
    for (int i = 0; i < NTEX; i++) {
        uint32_t s = 777 + i;
        for (size_t j = 0; j < sizeof d; j++) d[j] = lcg(&s);
        glBindTexture(GL_TEXTURE_2D, g_tex[i]);
        glCompressedTexImage2D(GL_TEXTURE_2D, 0, GL_COMPRESSED_RGBA_S3TC_DXT1_EXT, 128, 128, 0, sizeof d, d);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        g_gtex[i] = vglGetGxmTexture(GL_TEXTURE_2D);
    }
}

/* Estado de un lote: programa, textura, mezcla (0 sin, 1 alfa, 2 suma), profundidad (0 LEQUAL+escritura, 1 ALWAYS sin escritura). */
typedef struct { int prog, tex, mezcla, prof; float kon[8]; } Lote;
static void lote_de(int s, int nprog, Lote* l) {
    l->prog = s % nprog;
    l->tex = (s * 7) % NTEX;
    l->mezcla = (s / 3) % 3;
    l->prof = (s / 2) % 2;
    for (int i = 0; i < 8; i++) l->kon[i] = ((s * 13 + i * 29) % 100) / 100.f;
}
static void matriz_de(int i, float* m) {
    float t = (i % 64) * 0.002f;
    m[0] = 1; m[1] = 0; m[2] = 0; m[3] = t;
    m[4] = 0; m[5] = 1; m[6] = 0; m[7] = -t;
    m[8] = 0; m[9] = 0; m[10] = 1; m[11] = 0;
}

/* --- caminos de vitaGL */
enum { CLI, VBO, MAP, GXM, NMODOS };
static const char* MODOS[NMODOS] = {"cli", "vbo", "map", "gxm"};
static GLuint g_vbo, g_vbo_map; /* uno para glBufferData (vbo) y otro para los bloques propios (map): glBufferData liberaría el bloque */
/* Bloques propios mapeados para la GPU: vglAlloc del pool RAM (USER_RW_UNCACHE mapeado) o VRAM (CDRAM) de vitaGL. OJO: vglMalloc/vglMemalign
 * prueban PRIMERO la memoria de newlib (vgl.c: vglMemalign → VGL_MEM_EXTERNAL), que la GPU no ve: no valen para vértices ni índices. */
static int g_mem = VGL_MEM_RAM;
static void* g_bloque[3];
static size_t g_bloque_n;
static Vtx* g_ram;        /* vértices en la RAM normal (cli y vbo) */
static size_t g_ram_n;

static void gl_lote(const Lote* l, const Lote* ant) {
    const Prog* p = &g_prog[l->prog];
    if (!ant || ant->prog != l->prog) glUseProgram(p->prog);
    if (!ant || ant->tex != l->tex) glBindTexture(GL_TEXTURE_2D, g_tex[l->tex]);
    if (!ant || ant->mezcla != l->mezcla) {
        if (l->mezcla == 0) glDisable(GL_BLEND);
        else {
            glEnable(GL_BLEND);
            if (l->mezcla == 1) glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            else glBlendFunc(GL_ONE, GL_ONE);
        }
    }
    if (!ant || ant->prof != l->prof) {
        glDepthFunc(l->prof ? GL_ALWAYS : GL_LEQUAL);
        glDepthMask(l->prof ? GL_FALSE : GL_TRUE);
    }
    glUniform4fv(p->u_kon, 2, l->kon);
}
static void gl_atributos(const void* base) {
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vtx), (const uint8_t*)base + 0);
    glVertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(Vtx), (const uint8_t*)base + 12);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vtx), (const uint8_t*)base + 16);
}

/* --- camino gxm (sceGxm directo sobre el contexto y el shader patcher de vitaGL) */
static SceGxmShaderPatcherId g_vid;
static SceGxmVertexProgram* g_vp;
static const SceGxmProgramParameter* g_par_mtx;
static uint16_t* g_idx; /* 0..N-1 en memoria de la GPU */
static int g_gxm_ok = -1;
static int gxm_preparar(void) {
    if (g_gxm_ok >= 0) return g_gxm_ok;
    g_gxm_ok = 0;
    if (!g_vgxp || sceGxmProgramCheck((const SceGxmProgram*)g_vgxp)) { LOG("gxm: sin GXP del vértice\n"); return 0; }
    if (sceGxmShaderPatcherRegisterProgram(gxm_shader_patcher, (const SceGxmProgram*)g_vgxp, &g_vid)) { LOG("gxm: registrar vértice falla\n"); return 0; }
    const SceGxmProgram* vg = (const SceGxmProgram*)g_vgxp;
    SceGxmVertexAttribute at[3];
    const char* nom[3] = {"pos", "col", "uv"};
    const uint8_t fmt[3] = {SCE_GXM_ATTRIBUTE_FORMAT_F32, SCE_GXM_ATTRIBUTE_FORMAT_U8N, SCE_GXM_ATTRIBUTE_FORMAT_F32};
    const uint8_t cc[3] = {3, 4, 2}, off[3] = {0, 12, 16};
    for (int i = 0; i < 3; i++) {
        const SceGxmProgramParameter* pp = sceGxmProgramFindParameterByName(vg, nom[i]);
        if (!pp) { LOG("gxm: falta el atributo %s\n", nom[i]); return 0; }
        at[i].streamIndex = 0; at[i].offset = off[i]; at[i].format = fmt[i]; at[i].componentCount = cc[i];
        at[i].regIndex = sceGxmProgramParameterGetResourceIndex(pp);
    }
    SceGxmVertexStream st = {sizeof(Vtx), SCE_GXM_INDEX_SOURCE_INDEX_16BIT};
    if (sceGxmShaderPatcherCreateVertexProgram(gxm_shader_patcher, g_vid, at, 3, &st, 1, &g_vp)) { LOG("gxm: crear vértice falla\n"); return 0; }
    g_par_mtx = sceGxmProgramFindParameterByName(vg, "mtx");
    static const SceGxmBlendInfo bl[3] = {
        {SCE_GXM_COLOR_MASK_ALL, SCE_GXM_BLEND_FUNC_NONE, SCE_GXM_BLEND_FUNC_NONE, SCE_GXM_BLEND_FACTOR_ONE, SCE_GXM_BLEND_FACTOR_ZERO,
         SCE_GXM_BLEND_FACTOR_ONE, SCE_GXM_BLEND_FACTOR_ZERO},
        {SCE_GXM_COLOR_MASK_ALL, SCE_GXM_BLEND_FUNC_ADD, SCE_GXM_BLEND_FUNC_ADD, SCE_GXM_BLEND_FACTOR_SRC_ALPHA,
         SCE_GXM_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA, SCE_GXM_BLEND_FACTOR_SRC_ALPHA, SCE_GXM_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA},
        {SCE_GXM_COLOR_MASK_ALL, SCE_GXM_BLEND_FUNC_ADD, SCE_GXM_BLEND_FUNC_ADD, SCE_GXM_BLEND_FACTOR_ONE, SCE_GXM_BLEND_FACTOR_ONE,
         SCE_GXM_BLEND_FACTOR_ONE, SCE_GXM_BLEND_FACTOR_ONE}};
    for (int i = 0; i < g_nprog; i++) {
        Prog* p = &g_prog[i];
        if (!p->fgxp || sceGxmShaderPatcherRegisterProgram(gxm_shader_patcher, (const SceGxmProgram*)p->fgxp, &p->fid)) {
            LOG("gxm: registrar fragmento %d falla\n", i);
            return 0;
        }
        p->par_kon = sceGxmProgramFindParameterByName((const SceGxmProgram*)p->fgxp, "kon");
        for (int b = 0; b < 3; b++)
            if (sceGxmShaderPatcherCreateFragmentProgram(gxm_shader_patcher, p->fid, SCE_GXM_OUTPUT_REGISTER_FORMAT_UCHAR4, msaa_mode,
                                                        b ? &bl[b] : NULL, vg, &p->fp[b])) {
                LOG("gxm: crear fragmento %d/%d falla\n", i, b);
                return 0;
            }
    }
    g_idx = vglAlloc(0x10000 * sizeof(uint16_t), VGL_MEM_RAM);
    if (!g_idx) { LOG("gxm: sin memoria para los índices\n"); return 0; }
    for (int i = 0; i < 0x10000; i++) g_idx[i] = (uint16_t)i;
    g_gxm_ok = 1;
    LOG("gxm: listo (vértice %d B, %d fragmentos × 3 mezclas)\n", (int)g_vgxp_n, g_nprog);
    return 1;
}
static void gxm_lote(const Lote* l, const Lote* ant) {
    const Prog* p = &g_prog[l->prog];
    if (!ant) sceGxmSetVertexProgram(gxm_context, g_vp);
    if (!ant || ant->prog != l->prog || ant->mezcla != l->mezcla) sceGxmSetFragmentProgram(gxm_context, p->fp[l->mezcla]);
    if (!ant || ant->tex != l->tex) sceGxmSetFragmentTexture(gxm_context, 0, g_gtex[l->tex]);
    if (!ant || ant->prof != l->prof) {
        sceGxmSetFrontDepthFunc(gxm_context, l->prof ? SCE_GXM_DEPTH_FUNC_ALWAYS : SCE_GXM_DEPTH_FUNC_LESS_EQUAL);
        sceGxmSetFrontDepthWriteEnable(gxm_context, l->prof ? SCE_GXM_DEPTH_WRITE_DISABLED : SCE_GXM_DEPTH_WRITE_ENABLED);
        /* sin descarte de caras: los triángulos de espaldas usan la función de atrás */
        sceGxmSetBackDepthFunc(gxm_context, l->prof ? SCE_GXM_DEPTH_FUNC_ALWAYS : SCE_GXM_DEPTH_FUNC_LESS_EQUAL);
        sceGxmSetBackDepthWriteEnable(gxm_context, l->prof ? SCE_GXM_DEPTH_WRITE_DISABLED : SCE_GXM_DEPTH_WRITE_ENABLED);
    }
    /* el búfer de uniformes por defecto reservado sirve para los dibujos siguientes hasta otra reserva (vitaGL hace lo mismo: upload_uniforms
     * solo reserva si hay uniformes sucios) */
    if (p->par_kon) {
        void* ub;
        sceGxmReserveFragmentDefaultUniformBuffer(gxm_context, &ub);
        sceGxmSetUniformDataF(ub, p->par_kon, 0, 8, l->kon);
    }
}

/* Dibuja la carga c con el camino modo; vtx = los vértices del frame (ya escritos donde ese camino los quiere). */
static void dibuja_carga(int modo, const Carga* c, const void* vtx) {
    Lote l, ant;
    int por_lote = c->n / c->m, resto = c->n % c->m, i = 0;
    float m[12];
    if (modo == VBO) { glBindBuffer(GL_ARRAY_BUFFER, g_vbo); glBufferData(GL_ARRAY_BUFFER, c->total * sizeof(Vtx), vtx, GL_STREAM_DRAW); gl_atributos(0); }
    else if (modo == MAP) { glBindBuffer(GL_ARRAY_BUFFER, g_vbo_map); vglBufferData(GL_ARRAY_BUFFER, vtx); gl_atributos(0); }
    else if (modo == CLI) { glBindBuffer(GL_ARRAY_BUFFER, 0); gl_atributos(vtx); }
    for (int s = 0; s < c->m; s++) {
        lote_de(s, g_nprog, &l);
        int k = por_lote + (s < resto);
        if (modo == GXM) gxm_lote(&l, s ? &ant : NULL);
        else gl_lote(&l, s ? &ant : NULL);
        for (int j = 0; j < k; j++, i++) {
            matriz_de(i, m);
            if (modo == GXM) {
                void* ub;
                sceGxmReserveVertexDefaultUniformBuffer(gxm_context, &ub);
                if (g_par_mtx) sceGxmSetUniformDataF(ub, g_par_mtx, 0, 12, m);
                sceGxmSetVertexStream(gxm_context, 0, (const Vtx*)vtx + c->first[i]);
                sceGxmDraw(gxm_context, SCE_GXM_PRIMITIVE_TRIANGLES, SCE_GXM_INDEX_FORMAT_U16, g_idx, c->cnt[i]);
            } else {
                glUniform4fv(g_prog[l.prog].u_mtx, 3, m);
#ifdef VGLB_FINO
                gl_atributos((const Vtx*)0 + c->first[i]); /* desplazamiento dentro del VBO: con DRAW_SPEEDHACK, first no cuenta */
                glDrawArrays(GL_TRIANGLES, 0, c->cnt[i]);
#else
                glDrawArrays(GL_TRIANGLES, c->first[i], c->cnt[i]);
#endif
            }
        }
        ant = l;
    }
}
/* dónde escribe los vértices cada camino (frame f): cli/vbo en la RAM normal; map/gxm en el bloque propio del frame (3 bloques: vitaGL va
 * con triple búfer, vglUseTripleBuffering por defecto) */
static void* destino(int modo, int f) { return (modo == MAP || modo == GXM) ? g_bloque[f % 3] : (void*)g_ram; }
static int reservar(size_t vtx) {
    size_t n = vtx * sizeof(Vtx);
    if (n > g_ram_n) { free(g_ram); g_ram = malloc(n); g_ram_n = g_ram ? n : 0; }
    if (n > g_bloque_n) {
        for (int i = 0; i < 3; i++) { if (g_bloque[i]) vglFree(g_bloque[i]); g_bloque[i] = vglAlloc(n, g_mem); }
        g_bloque_n = (g_bloque[0] && g_bloque[1] && g_bloque[2]) ? n : 0;
    }
    return g_ram && g_bloque_n ? 0 : -1;
}

/* ---------------------------------------------------------------- medidas por frame */
enum { M_GEN, M_SUB, M_FIN, M_SWAP, M_FRAME, NMED };
static const char* MED[NMED] = {"gen", "sub", "fin", "swap", "frame"};
typedef struct { uint32_t* v[NMED]; int n, cap; } Serie;
static void serie_ini(Serie* s, int cap) {
    for (int i = 0; i < NMED; i++) s->v[i] = realloc(s->v[i], cap * sizeof(uint32_t));
    s->n = 0; s->cap = cap;
}
static void tsv_cab(const char* extra) {
    fprintf(g_tsv, "pase\tcombinacion\t%sframes", extra);
    for (int i = 0; i < NMED; i++) fprintf(g_tsv, "\t%s_p50\t%s_p95\t%s_p99\t%s_media", MED[i], MED[i], MED[i], MED[i]);
    fprintf(g_tsv, "\n");
}
static Est tsv_fila(const char* pase, const char* comb, const char* extra, const Serie* s) {
    Est e[NMED];
    fprintf(g_tsv, "%s\t%s\t%s%d", pase, comb, extra, s->n);
    for (int i = 0; i < NMED; i++) {
        e[i] = est(s->v[i], s->n);
        fprintf(g_tsv, "\t%.3f\t%.3f\t%.3f\t%.3f", e[i].p50, e[i].p95, e[i].p99, e[i].media);
    }
    fprintf(g_tsv, "\n");
    fflush(g_tsv);
    return e[M_SUB];
}
static int g_parar;
static void mirar_mando(void) {
    if (boton() & SCE_CTRL_CIRCLE) g_parar = 1;
    sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DEFAULT); /* la pantalla no se apaga en un pase largo */
}

/* ---------------------------------------------------------------- pase D (y la carga de A) */
static void frame_carga(int modo, const Carga* c, int f, int fin, Serie* s, int capas) {
    uint64_t t0 = us();
    void* vtx = destino(modo, f);
    carga_vertices(c, vtx, f);
    uint64_t t1 = us();
    glViewport(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT);
    glClearColor(0.05f, 0.05f, 0.1f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    dibuja_carga(modo, c, vtx);
    for (int k = 0; k < capas; k++) { /* relleno: cuadros a pantalla completa con mezcla (la GPU, no la CPU) */
        static Vtx q[6];
        static int listo;
        if (!listo) {
            const float xy[6][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, -1}, {1, 1}, {-1, 1}};
            for (int i = 0; i < 6; i++) { q[i].x = xy[i][0]; q[i].y = xy[i][1]; q[i].z = 0.f; q[i].r = q[i].g = q[i].b = 128; q[i].a = 40; q[i].u = (xy[i][0] + 1) / 2; q[i].v = (xy[i][1] + 1) / 2; }
            listo = 1;
        }
        Lote l;
        lote_de(3, g_nprog, &l); /* mezcla alfa, sin profundidad */
        l.mezcla = 1; l.prof = 1;
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        gl_atributos(q);
        gl_lote(&l, NULL);
        float m[12];
        matriz_de(0, m);
        glUniform4fv(g_prog[l.prog].u_mtx, 3, m);
        glDrawArrays(GL_TRIANGLES, 0, 6);
    }
    uint64_t t2 = us();
    if (fin) glFinish();
    uint64_t t3 = us();
    vglSwapBuffers(GL_FALSE);
    uint64_t t4 = us();
    static uint64_t t_ant;
    if (s && s->n < s->cap) {
        s->v[M_GEN][s->n] = (uint32_t)(t1 - t0);
        s->v[M_SUB][s->n] = (uint32_t)(t2 - t1);
        s->v[M_FIN][s->n] = (uint32_t)(t3 - t2);
        s->v[M_SWAP][s->n] = (uint32_t)(t4 - t3);
        s->v[M_FRAME][s->n] = (uint32_t)(t_ant ? t4 - t_ant : t4 - t0);
        s->n++;
    }
    t_ant = t4;
}

static int pase_D(const Pase* p) {
    int ns[8], ms[8], nn, nm, modos[NMODOS], nmod = 0;
    nn = lista_i(par(p, "n", "1000,2000,3000,6000"), ns, 8);
    nm = lista_i(par(p, "m", "100,200,300"), ms, 8);
    char lm[64];
    snprintf(lm, sizeof lm, "%s", par(p, "modos", "cli,vbo,map,gxm"));
    for (char* t = strtok(lm, ","); t; t = strtok(NULL, ","))
        for (int i = 0; i < NMODOS; i++)
            if (!strcmp(t, MODOS[i])) modos[nmod++] = i;
    int fin = par_i(p, "fin", 1), fr = par_i(p, "fr", 120), cal = par_i(p, "cal", 20), vfijo = par_i(p, "v", 0);
    g_mem = !strcmp(par(p, "mem", "ram"), "vram") ? VGL_MEM_VRAM : VGL_MEM_RAM; /* dónde viven los bloques de map/gxm */
    if (programas(par_i(p, "k", 8))) return -1;
    texturas_residentes();
    glGenBuffers(1, &g_vbo);
    glGenBuffers(1, &g_vbo_map);
    vglWaitVblankStart(GL_FALSE); /* sin vsync: el periodo es el coste */
    tsv_cab("modo\tn\tm\tvertices\t");
    LOG("D: bloques de map/gxm en %s; fin=%d (%s), %d frames medidos + %d de calentamiento por combinación\n",
        g_mem == VGL_MEM_VRAM ? "VRAM (CDRAM)" : "RAM sin caché mapeada", fin,
        fin ? "glFinish antes de presentar: sub = CPU de enviar, fin = la cola de la GPU" : "sin sincronía: frame = periodo", fr, cal);
    LOG("%-4s %5s %4s %6s | %7s %7s %7s | %7s %7s | %7s %7s | us/dib\n", "modo", "n", "m", "vert", "sub50", "sub95", "sub99", "fin50",
        "fin99", "frm50", "frm99");
    Serie s = {0};
    serie_ini(&s, fr);
    Carga c = {0};
    for (int a = 0; a < nmod && !g_parar; a++) {
        int modo = modos[a];
        if (modo == GXM && !gxm_preparar()) { LOG("gxm: no disponible, se salta\n"); continue; }
#ifdef VGLB_FINO
        if (modo == CLI) { LOG("cli: no en la variante fino (DRAW_SPEEDHACK no copia los arrays de cliente)\n"); continue; }
#endif
        for (int i = 0; i < nn && !g_parar; i++)
            for (int j = 0; j < nm && !g_parar; j++) {
                int v = vfijo ? vfijo : (ns[i] <= 3000 ? 63000 : 95000);
                carga_hacer(&c, ns[i], ms[j], v);
                if (reservar(c.total)) { LOG("sin memoria para %d vértices\n", c.total); return -1; }
                estado("D %s n=%d m=%d", MODOS[modo], ns[i], ms[j]);
                g_tx_on = 0;
                for (int f = 0; f < cal; f++) frame_carga(modo, &c, f, fin, NULL, 0);
                s.n = 0;
                for (int f = 0; f < fr; f++) { frame_carga(modo, &c, cal + f, fin, &s, 0); if (!(f & 15)) mirar_mando(); }
                g_tx_on = 1;
                char comb[64], ex[96];
                snprintf(comb, sizeof comb, "%s_n%d_m%d", MODOS[modo], ns[i], ms[j]);
                snprintf(ex, sizeof ex, "%s\t%d\t%d\t%d\t", MODOS[modo], ns[i], c.m, c.total);
                Est e[NMED];
                tsv_fila(p->nombre, comb, ex, &s);
                for (int k = 0; k < NMED; k++) e[k] = est(s.v[k], s.n);
                LOG("%-4s %5d %4d %6d | %7.2f %7.2f %7.2f | %7.2f %7.2f | %7.2f %7.2f | %.2f\n", MODOS[modo], ns[i], c.m, c.total, e[M_SUB].p50,
                    e[M_SUB].p95, e[M_SUB].p99, e[M_FIN].p50, e[M_FIN].p99, e[M_FRAME].p50, e[M_FRAME].p99, e[M_SUB].p50 * 1000.0 / ns[i]);
            }
    }
    LOG("gen (escribir los vértices, fuera de vitaGL): ver la columna gen_* del .tsv\n");
    return 0;
}

/* ---------------------------------------------------------------- pase S */
static int pase_S(const Pase* p) {
    static uint8_t bin[256 * 1024], raw[256 * 1024];
    int k = par_i(p, "k", 24);
    if (k > KMAX) k = KMAX;
    const char* fase = par(p, "fase", "compilar");
    sceIoMkdir(DIR_GXP, 0777);
    int cargar = !strcmp(fase, "cargar");
    LOG("S %s: %d programas (vértice común + fragmento TEV de 1-3 etapas)\n", fase, k);
    LOG("compilador de la consola cargado por vglInit*: %s; compilaciones hasta ahora: %u\n", is_shark_online ? "sí" : "no", g_compilaciones);
    tsv_cab("prog\tfs_etapas\t");
    fprintf(g_tsv, "# columnas propias de S: prog camino t_us bytes fnv pixel igual\n");
    texturas_residentes();
    uint32_t tot_c = 0, tot_l = 0, tot_r1 = 0, tot_r2 = 0, tot_leer = 0, primero = 0;
    int iguales = 0, distintos = 0, sin_lectura = 0, fallos = 0;
    char ruta[96];
    FILE* ind = NULL;
    uint32_t pix_ref[KMAX] = {0};
    uint32_t fnv_ref[KMAX] = {0};
    if (cargar) { /* el índice que dejó compilar */
        FILE* f = fopen(DIR_GXP "/indice.txt", "r");
        char lin[160];
        while (f && fgets(lin, sizeof lin, f)) {
            unsigned i, b, h, px;
            if (sscanf(lin, "%u %u %x %x", &i, &b, &h, &px) == 4 && i < KMAX) { fnv_ref[i] = h; pix_ref[i] = px; }
        }
        if (f) fclose(f); else LOG("FALTA %s/indice.txt: ¿se corrió S fase=compilar antes?\n", DIR_GXP);
    } else ind = fopen(DIR_GXP "/indice.txt", "w");
    for (int i = 0; i < k && !g_parar; i++) {
        estado("S %s %d/%d", fase, i + 1, k);
        if (!(i & 3)) frame_vacio();
        mirar_mando();
        GLuint prog = glCreateProgram();
        uint32_t tv = 0, tf = 0, tl = 0, t1 = 0, t2 = 0, tleer = 0;
        size_t nb = 0;
        if (!cargar) {
            char fs[1024];
            GLuint vs, fsh;
            fs_cg(i, fs, sizeof fs);
            if (compila(GL_CG_VERTEX_SHADER_EXT, VS_CG, &vs, &tv) || compila(GL_CG_FRAGMENT_SHADER_EXT, fs, &fsh, &tf)) { fallos++; continue; }
            if (i == 0) primero = tv; /* el primero de todos (libshacccg ya lo cargó vglInit*: ver g_init_us) */
            glAttachShader(prog, vs);
            glAttachShader(prog, fsh);
            atributos(prog);
            if (enlaza(prog, &tl)) { LOG("enlazar FALLO %d\n", i); fallos++; continue; }
            GLsizei len = 0;
            GLenum formato = 0;
            uint64_t t0 = us();
            glGetProgramBinary(prog, sizeof bin, &len, &formato, bin);
            snprintf(ruta, sizeof ruta, DIR_GXP "/p%03d.vglb", i);
            int e1 = escribir(ruta, bin, len);
            const uint8_t* g;
            GLsizei gn = gxp_crudo(fsh, raw, sizeof raw, &g);
            snprintf(ruta, sizeof ruta, DIR_GXP "/f%03d.gxp", i);
            int e2 = gn ? escribir(ruta, g, gn) : -1;
            if (i == 0 && (gn = gxp_crudo(vs, raw, sizeof raw, &g))) escribir(DIR_GXP "/v.gxp", g, gn);
            t1 = (uint32_t)(us() - t0);
            nb = len;
            fnv_ref[i] = fnv(bin, len);
            if (e1 || e2) { LOG("guardar FALLO %d (%d %d)\n", i, e1, e2); fallos++; }
            tot_c += tv + tf;
            tot_l += tl;
            tot_leer += t1;
        } else {
            /* camino 1: glProgramBinary (formato de vitaGL: atributos + los dos sombreadores serializados; enlaza dentro) */
            snprintf(ruta, sizeof ruta, DIR_GXP "/p%03d.vglb", i);
            uint64_t t0 = us();
            void* b = leer(ruta, &nb);
            tleer = (uint32_t)(us() - t0);
            if (!b) { LOG("falta %s\n", ruta); fallos++; continue; }
            uint32_t h = fnv(b, nb);
            if (h != fnv_ref[i]) LOG("p%03d: el fichero no es el que se guardó (fnv %08x frente a %08x)\n", i, h, fnv_ref[i]);
            t0 = us();
            glProgramBinary(prog, 0, b, (GLsizei)nb);
            t1 = (uint32_t)(us() - t0);
            free(b);
            GLint ok = 0;
            glGetProgramiv(prog, GL_LINK_STATUS, &ok);
            if (!ok) { LOG("glProgramBinary FALLO %d\n", i); fallos++; continue; }
            /* camino 2: GXP crudos (vglShaderGxpBinary) + glLinkProgram */
            size_t nv = 0, nf = 0;
            t0 = us();
            void* v = leer(DIR_GXP "/v.gxp", &nv);
            snprintf(ruta, sizeof ruta, DIR_GXP "/f%03d.gxp", i);
            void* f = leer(ruta, &nf);
            tleer += (uint32_t)(us() - t0);
            if (v && f) {
                t0 = us();
                GLuint p2 = glCreateProgram(), vs = glCreateShader(GL_CG_VERTEX_SHADER_EXT), fsh = glCreateShader(GL_CG_FRAGMENT_SHADER_EXT);
                vglShaderGxpBinary(1, &vs, v, (GLsizei)nv);
                vglShaderGxpBinary(1, &fsh, f, (GLsizei)nf);
                glAttachShader(p2, vs);
                glAttachShader(p2, fsh);
                atributos(p2);
                int e = enlaza(p2, NULL);
                t2 = (uint32_t)(us() - t0);
                if (e) { LOG("GXP crudo + enlazar FALLO %d\n", i); fallos++; }
            } else { LOG("faltan los GXP crudos de %d\n", i); fallos++; }
            free(v);
            free(f);
            tot_r1 += t1;
            tot_r2 += t2;
            tot_leer += tleer;
        }
        /* el píxel del programa: un cuadro de 32×32 con la textura 0 en la esquina, glFinish y glReadPixels (Vita3K da ceros) */
        Prog pr = {.prog = prog};
        prog_ubicar(&pr);
        static Vtx q[6];
        const float xy[6][2] = {{-1, -1}, {-0.9f, -1}, {-0.9f, -0.85f}, {-1, -1}, {-0.9f, -0.85f}, {-1, -0.85f}};
        for (int j = 0; j < 6; j++) { q[j].x = xy[j][0]; q[j].y = xy[j][1]; q[j].z = 0.5f; q[j].r = 200; q[j].g = 100; q[j].b = 50; q[j].a = 255; q[j].u = j & 1 ? 1 : 0; q[j].v = j & 2 ? 1 : 0; }
        glViewport(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT);
        glClearColor(0, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_BLEND);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        gl_atributos(q);
        glBindTexture(GL_TEXTURE_2D, g_tex[0]);
        float m[12], kon[8] = {0.5f, 0.6f, 0.7f, 0.5f, 0.3f, 0.2f, 0.1f, 0.0f};
        matriz_de(0, m);
        m[3] = 0;
        m[7] = 0;
        uint64_t t0 = us();
        glUniform4fv(pr.u_mtx, 3, m);
        glUniform4fv(pr.u_kon, 2, kon);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glFinish();
        uint32_t tdib = (uint32_t)(us() - t0); /* el primer dibujo: parchea el fragmento (sceGxmShaderPatcherCreateFragmentProgram) */
        uint8_t px[4] = {0};
        glReadPixels(12, 12, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
        uint32_t pix = px[0] | px[1] << 8 | px[2] << 16 | (uint32_t)px[3] << 24;
        vglSwapBuffers(GL_FALSE);
        const char* igual = "-";
        if (cargar) {
            if (!pix && !pix_ref[i]) { igual = "sin_lectura"; sin_lectura++; }
            else if (pix == pix_ref[i]) { igual = "si"; iguales++; }
            else { igual = "NO"; distintos++; }
        } else if (ind) fprintf(ind, "%d %u %08x %08x\n", i, (unsigned)nb, fnv_ref[i], pix);
        fprintf(g_tsv, "%d\tvs=%u fs=%u enlazar=%u guardar=%u | leer=%u progbin=%u gxpcrudo=%u | primer_dibujo=%u\t%u\t%08x\t%08x\t%s\n", i, tv, tf,
                tl, cargar ? 0 : t1, tleer, cargar ? t1 : 0, t2, tdib, (unsigned)nb, fnv_ref[i], pix, igual);
        fflush(g_tsv);
    }
    if (ind) fclose(ind);
    if (!cargar) {
        LOG("compilar: %d programas, CG %.1f ms en total (%.1f ms por par; el 1.º vértice, el primero de todos, %.1f ms)\n", k,
            tot_c / 1000.0, tot_c / 1000.0 / (k ? k : 1), primero / 1000.0);
        LOG("enlazar %.2f ms/prog; guardar en %s %.2f ms/prog\n", tot_l / 1000.0 / (k ? k : 1), DIR_GXP, tot_leer / 1000.0 / (k ? k : 1));
        LOG("extrapolado a 125 pipelines (sg4_vscom entero, censo T9.0): %.1f s\n", (tot_c + tot_l) / 1e6 / (k ? k : 1) * 125);
    } else {
        LOG("cargar: leer ficheros %.2f ms/prog; glProgramBinary %.2f ms/prog; GXP crudo + enlazar %.2f ms/prog\n", tot_leer / 1000.0 / (k ? k : 1),
            tot_r1 / 1000.0 / (k ? k : 1), tot_r2 / 1000.0 / (k ? k : 1));
        LOG("extrapolado a 125 pipelines: %.2f s (glProgramBinary)\n", (tot_r1 + tot_leer) / 1e6 / (k ? k : 1) * 125);
        LOG("compilaciones con libshacccg en este proceso: %u (0 = todo salió de la caché GXP)\n", g_compilaciones);
        LOG("píxeles frente a los compilados: %d iguales, %d DISTINTOS, %d sin lectura (Vita3K)\n", iguales, distintos, sin_lectura);
    }
    LOG("compilador (dentro de shark_compile_shader_extended): %u compilaciones, %.1f ms\n", g_compilaciones, g_compila_us / 1000.0);
    LOG("fallos: %d\n", fallos);
    return fallos ? -1 : 0;
}

/* ---------------------------------------------------------------- pase E */
static int pase_E(const Pase* p) {
    int n = par_i(p, "n", 2000), m = par_i(p, "m", 100), fr = par_i(p, "fr", 120), cal = par_i(p, "cal", 10);
    if (programas(8)) return -1;
    texturas_residentes();
    glGenBuffers(1, &g_vbo);
    glGenBuffers(1, &g_vbo_map);
    vglWaitVblankStart(GL_FALSE);
    static const int RES[2][2] = {{960, 544}, {720, 408}};
    static const int KS[3] = {0, 1, 3};
    static const char* VIA[2] = {"copytex", "blit"};
    Carga c = {0}, c2 = {0};
    carga_hacer(&c, n, m, 50000);
    carga_hacer(&c2, 50, 5, 1500); /* los dibujos que leen la copia */
    if (reservar(c.total)) return -1;
    tsv_cab("res\tvia\tcopias\t");
    LOG("E: escena de %d dibujos en un FBO, k copias del EFB por frame y %d dibujos que leen la copia; fin=1\n", n, c2.n);
    LOG("%-8s %-7s %2s | %7s %7s | %7s %7s | ms/copia(sub+fin)\n", "res", "via", "k", "sub50", "sub99", "fin50", "fin99");
    Serie s = {0};
    serie_ini(&s, fr);
    for (int r = 0; r < 2 && !g_parar; r++) {
        int w = RES[r][0], h = RES[r][1];
        GLuint fb[2], tx[2];
        glGenFramebuffers(2, fb);
        glGenTextures(2, tx);
        for (int i = 0; i < 2; i++) {
            glBindTexture(GL_TEXTURE_2D, tx[i]);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glBindFramebuffer(GL_FRAMEBUFFER, fb[i]);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tx[i], 0);
        }
        double base_sub = 0, base_fin = 0;
        for (int v = 0; v < 2 && !g_parar; v++)
            for (int ki = 0; ki < 3 && !g_parar; ki++) {
                int k = KS[ki];
                if (k == 0 && v == 1) continue;
                estado("E %dx%d %s k=%d", w, h, VIA[v], k);
                g_tx_on = 0;
                s.n = 0;
                for (int f = 0; f < cal + fr; f++) {
                    uint64_t t0 = us();
                    void* vtx = destino(MAP, f);
                    carga_vertices(&c, vtx, f);
                    uint64_t t1 = us();
                    glBindFramebuffer(GL_FRAMEBUFFER, fb[0]);
                    glViewport(0, 0, w, h);
                    glClearColor(0.1f, 0.1f, 0.2f, 1.f);
                    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                    glEnable(GL_DEPTH_TEST);
                    dibuja_carga(MAP, &c, vtx);
                    for (int j = 0; j < k; j++) {
                        if (v == 0) {
                            glBindTexture(GL_TEXTURE_2D, tx[1]);
                            glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, w, h);
                        } else {
                            glBindFramebuffer(GL_READ_FRAMEBUFFER, fb[0]);
                            glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fb[1]);
                            glBlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
                            glBindFramebuffer(GL_FRAMEBUFFER, fb[0]);
                        }
                        /* dibujos que leen la copia (tx[1]) en el mismo FBO: los primeros vértices del bloque del frame, programa 0 */
                        glUseProgram(g_prog[0].prog);
                        glBindTexture(GL_TEXTURE_2D, tx[1]);
                        glBindBuffer(GL_ARRAY_BUFFER, g_vbo_map);
                        for (int d = 0; d < c2.n; d++) {
                            float mm[12];
                            matriz_de(d, mm);
                            glUniform4fv(g_prog[0].u_mtx, 3, mm);
                            glDrawArrays(GL_TRIANGLES, c.first[d], c.cnt[d]);
                        }
                    }
                    /* a la pantalla: el FBO escalado */
                    glBindFramebuffer(GL_FRAMEBUFFER, 0);
                    glViewport(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT);
                    glDisable(GL_DEPTH_TEST);
                    glBindFramebuffer(GL_READ_FRAMEBUFFER, fb[0]);
                    glBlitFramebuffer(0, 0, w, h, 0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT, GL_COLOR_BUFFER_BIT, GL_LINEAR);
                    glBindFramebuffer(GL_FRAMEBUFFER, 0);
                    uint64_t t2 = us();
                    glFinish();
                    uint64_t t3 = us();
                    vglSwapBuffers(GL_FALSE);
                    uint64_t t4 = us();
                    if (f >= cal) {
                        s.v[M_GEN][s.n] = t1 - t0; s.v[M_SUB][s.n] = t2 - t1; s.v[M_FIN][s.n] = t3 - t2; s.v[M_SWAP][s.n] = t4 - t3;
                        s.v[M_FRAME][s.n] = t4 - t0; s.n++;
                    }
                    if (!(f & 15)) mirar_mando();
                }
                g_tx_on = 1;
                char comb[64], ex[64];
                snprintf(comb, sizeof comb, "%dx%d_%s_k%d", w, h, VIA[v], k);
                snprintf(ex, sizeof ex, "%dx%d\t%s\t%d\t", w, h, k ? VIA[v] : "-", k);
                tsv_fila(p->nombre, comb, ex, &s);
                Est es = est(s.v[M_SUB], s.n), ef = est(s.v[M_FIN], s.n);
                if (k == 0) { base_sub = es.p50; base_fin = ef.p50; }
                LOG("%dx%-4d %-7s %2d | %7.2f %7.2f | %7.2f %7.2f | %s%.2f\n", w, h, k ? VIA[v] : "-", k, es.p50, es.p99, ef.p50, ef.p99,
                    k ? "" : "(base) ", k ? (es.p50 + ef.p50 - base_sub - base_fin) / k : 0.0);
            }
    }
    return 0;
}

/* ---------------------------------------------------------------- pase A */
static int pase_A(const Pase* p) {
    int fr = par_i(p, "fr", 180), cal = par_i(p, "cal", 20), n = par_i(p, "n", 3000), m = par_i(p, "m", 200), capas = par_i(p, "capas", 4);
    LOG("A: MSAA pedido %s, en vitaGL msaa_mode=%d (0 = NONE, 1 = 2X, 2 = 4X), pantalla %dx%d\n", par(p, "msaa", "0"), (int)msaa_mode,
        DISPLAY_WIDTH, DISPLAY_HEIGHT);
    if (programas(8)) return -1;
    texturas_residentes();
    glGenBuffers(1, &g_vbo);
    glGenBuffers(1, &g_vbo_map);
    vglWaitVblankStart(GL_FALSE);
    /* 1) la prueba del borde: un triángulo blanco girado, sin textura, sobre negro */
    GLuint vs, fsl, pl = glCreateProgram();
    uint32_t t;
    int borde = -1, blancos = 0;
    if (!compila(GL_CG_VERTEX_SHADER_EXT, VS_CG, &vs, &t) && !compila(GL_CG_FRAGMENT_SHADER_EXT, FS_LISO, &fsl, &t)) {
        glAttachShader(pl, vs);
        glAttachShader(pl, fsl);
        atributos(pl);
        if (!enlaza(pl, NULL)) {
            static Vtx tri[3];
            const float xy[3][2] = {{-0.6f, -0.7f}, {0.7f, -0.4f}, {-0.2f, 0.8f}};
            for (int i = 0; i < 3; i++) { tri[i].x = xy[i][0]; tri[i].y = xy[i][1]; tri[i].z = 0.5f; tri[i].r = tri[i].g = tri[i].b = tri[i].a = 255; }
            float mm[12];
            matriz_de(0, mm);
            mm[3] = mm[7] = 0;
            int w = DISPLAY_WIDTH, h = DISPLAY_HEIGHT;
            uint8_t* px = malloc((size_t)w * h * 4);
            for (int rep = 0; rep < 3; rep++) { /* 3 frames: el último es el que se lee */
                glViewport(0, 0, w, h);
                glClearColor(0, 0, 0, 1);
                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                glDisable(GL_DEPTH_TEST);
                glDisable(GL_BLEND);
                glUseProgram(pl);
                glUniform4fv(glGetUniformLocation(pl, "mtx"), 3, mm);
                glBindBuffer(GL_ARRAY_BUFFER, 0);
                gl_atributos(tri);
                glDrawArrays(GL_TRIANGLES, 0, 3);
                if (rep == 2 && px) {
                    glFinish();
                    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px);
                    borde = 0;
                    for (int i = 0; i < w * h; i++) {
                        uint8_t r = px[i * 4];
                        if (r > 8 && r < 247) borde++;
                        else if (r >= 247) blancos++;
                    }
                }
                vglSwapBuffers(GL_FALSE);
            }
            free(px);
        }
    }
    if (borde < 0) LOG("borde: no se pudo hacer la prueba\n");
    else if (!blancos) LOG("borde: sin lectura (glReadPixels da ceros: Vita3K)\n");
    else LOG("borde: %d píxeles blancos y %d INTERMEDIOS → MSAA %s\n", blancos, borde, borde ? "ACTIVO de verdad" : "apagado (bordes duros)");
    fprintf(g_tsv, "# borde\tmsaa_mode=%d\tblancos=%d\tintermedios=%d\n", (int)msaa_mode, blancos, borde);
    /* 2) la carga: D (map) + capas de relleno */
    tsv_cab("modo\tn\tm\tcapas\t");
    Carga c = {0};
    carga_hacer(&c, n, m, n <= 3000 ? 63000 : 95000);
    if (reservar(c.total)) return -1;
    Serie s = {0};
    serie_ini(&s, fr);
    for (int modo = MAP; modo <= GXM && !g_parar; modo++)
        for (int cp = 0; cp <= capas; cp += capas ? capas : 1) {
            if (modo == GXM && (cp || !gxm_preparar())) continue;
            estado("A msaa=%d %s capas=%d", (int)msaa_mode, MODOS[modo], cp);
            g_tx_on = 0;
            for (int f = 0; f < cal; f++) frame_carga(modo, &c, f, 1, NULL, cp);
            s.n = 0;
            for (int f = 0; f < fr; f++) { frame_carga(modo, &c, cal + f, 1, &s, cp); if (!(f & 15)) mirar_mando(); }
            g_tx_on = 1;
            char comb[64], ex[64];
            snprintf(comb, sizeof comb, "msaa%d_%s_c%d_%dx%d", (int)msaa_mode, MODOS[modo], cp, DISPLAY_WIDTH, DISPLAY_HEIGHT);
            snprintf(ex, sizeof ex, "%s\t%d\t%d\t%d\t", MODOS[modo], n, c.m, cp);
            tsv_fila(p->nombre, comb, ex, &s);
            Est es = est(s.v[M_SUB], s.n), ef = est(s.v[M_FIN], s.n), ew = est(s.v[M_SWAP], s.n);
            LOG("msaa_mode=%d %s capas=%d: sub p50 %.2f · fin p50 %.2f p99 %.2f · swap p50 %.2f ms\n", (int)msaa_mode, MODOS[modo], cp, es.p50,
                ef.p50, ef.p99, ew.p50);
            if (!capas) break;
        }
    return 0;
}

/* ---------------------------------------------------------------- pase T */
static int pase_T(const Pase* p) {
    int fr = par_i(p, "fr", 120), cal = par_i(p, "cal", 10);
    int ndxt = par_i(p, "dxt", 40), np8 = par_i(p, "p8", 40), np4 = par_i(p, "p4", 8), nrgba = par_i(p, "rgba", 8);
    if (programas(1)) return -1;
    vglWaitVblankStart(GL_FALSE);
    int nt = ndxt + np8 + np4 + nrgba;
    GLuint* tx = malloc(nt * sizeof *tx);
    glGenTextures(nt, tx);
    /* datos: DXT1 128×128 (8 KiB), P8 128×128 (paleta 256×RGBA + índices: 17 KiB), P4 64×64 (16×RGBA + 2 KiB), RGBA8 64×64 (16 KiB) */
    static uint8_t dxt[8192], p8[1024 + 16384], p4[64 + 2048], rgba[64 * 64 * 4];
    uint32_t sd = 99;
    for (size_t i = 0; i < sizeof dxt; i++) dxt[i] = lcg(&sd);
    for (size_t i = 0; i < sizeof p8; i++) p8[i] = lcg(&sd);
    for (size_t i = 0; i < sizeof p4; i++) p4[i] = lcg(&sd);
    for (size_t i = 0; i < sizeof rgba; i++) rgba[i] = lcg(&sd);
    size_t bytes = (size_t)ndxt * sizeof dxt + (size_t)np8 * sizeof p8 + (size_t)np4 * sizeof p4 + (size_t)nrgba * sizeof rgba;
    LOG("T: %d DXT1 128², %d P8 128², %d P4 64², %d RGBA8 64² = %.2f MiB por frame si se suben todas (censo 1v1: 54-88 texturas, 0,68-0,74 MiB)\n",
        ndxt, np8, np4, nrgba, bytes / 1048576.0);
#define SUBE(i)                                                                                                                       \
    do {                                                                                                                              \
        glBindTexture(GL_TEXTURE_2D, tx[i]);                                                                                          \
        if (i < ndxt) glCompressedTexImage2D(GL_TEXTURE_2D, 0, GL_COMPRESSED_RGBA_S3TC_DXT1_EXT, 128, 128, 0, sizeof dxt, dxt);        \
        else if (i < ndxt + np8) glCompressedTexImage2D(GL_TEXTURE_2D, 0, GL_PALETTE8_RGBA8_OES, 128, 128, 0, sizeof p8, p8);         \
        else if (i < ndxt + np8 + np4) glCompressedTexImage2D(GL_TEXTURE_2D, 0, GL_PALETTE4_RGBA8_OES, 64, 64, 0, sizeof p4, p4);     \
        else glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 64, 64, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);                                     \
    } while (0)
    uint64_t t0 = us();
    for (int i = 0; i < nt; i++) SUBE(i);
    LOG("primera subida de las %d: %.2f ms\n", nt, (us() - t0) / 1000.0);
    tsv_cab("modo\ttexturas\t");
    Serie s = {0};
    serie_ini(&s, fr);
    static Vtx q[6];
    static const char* TM[3] = {"residentes", "subidas", "subidas_sin_dxt"};
    for (int modo = 0; modo < 3 && !g_parar; modo++) {
        estado("T %s", TM[modo]);
        g_tx_on = 0;
        s.n = 0;
        for (int f = 0; f < cal + fr; f++) {
            uint64_t a = us();
            glViewport(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            glDisable(GL_DEPTH_TEST);
            glUseProgram(g_prog[0].prog);
            glBindBuffer(GL_ARRAY_BUFFER, 0);
            for (int i = 0; i < nt; i++) {
                if (modo == 1 || (modo == 2 && i >= ndxt)) SUBE(i);
                else glBindTexture(GL_TEXTURE_2D, tx[i]);
                float x0 = -1.f + (i % 12) * 0.16f, y0 = -1.f + (i / 12) * 0.25f;
                const float xy[6][2] = {{0, 0}, {1, 0}, {1, 1}, {0, 0}, {1, 1}, {0, 1}};
                for (int j = 0; j < 6; j++) { q[j].x = x0 + xy[j][0] * 0.15f; q[j].y = y0 + xy[j][1] * 0.24f; q[j].z = 0.5f; q[j].r = q[j].g = q[j].b = q[j].a = 255; q[j].u = xy[j][0]; q[j].v = xy[j][1]; }
                gl_atributos(q);
                float mm[12];
                matriz_de(0, mm);
                mm[3] = mm[7] = 0;
                glUniform4fv(g_prog[0].u_mtx, 3, mm);
                glDrawArrays(GL_TRIANGLES, 0, 6);
            }
            uint64_t b = us();
            glFinish();
            uint64_t c = us();
            vglSwapBuffers(GL_FALSE);
            uint64_t d = us();
            if (f >= cal) { s.v[M_GEN][s.n] = 0; s.v[M_SUB][s.n] = b - a; s.v[M_FIN][s.n] = c - b; s.v[M_SWAP][s.n] = d - c; s.v[M_FRAME][s.n] = d - a; s.n++; }
            if (!(f & 15)) mirar_mando();
        }
        g_tx_on = 1;
        char ex[64];
        snprintf(ex, sizeof ex, "%s\t%d\t", TM[modo], nt);
        tsv_fila(p->nombre, TM[modo], ex, &s);
        Est es = est(s.v[M_SUB], s.n), ef = est(s.v[M_FIN], s.n);
        LOG("%-16s sub p50 %.2f p99 %.2f · fin p50 %.2f ms\n", TM[modo], es.p50, es.p99, ef.p50);
    }
    free(tx);
    return 0;
}

/* ---------------------------------------------------------------- main */
static void relanzar(int n, int cadena) {
    char a[8];
    snprintf(a, sizeof a, "%d", n);
    char* argv[] = {"-e", a, cadena ? "-c" : NULL, NULL};
    sceAppMgrLoadExec("app0:eboot.bin", argv, NULL);
}

static int pase(int idx) {
    const Pase* p = &g_pases[idx];
    snprintf(g_base, sizeof g_base, DIR_RES "/gl.%02d%s.%s", idx + 1, p->tipo, VGLB_VARIANTE);
    char ruta[192];
    snprintf(ruta, sizeof ruta, "%s.txt", g_base);
    g_log = fopen(ruta, "w");
    snprintf(ruta, sizeof ruta, "%s.tsv", g_base);
    g_tsv = fopen(ruta, "w");
    if (!g_tsv) g_tsv = fopen("ux0:data/scon4_gl_nulo.tsv", "w");
    LOG("SCON4 vitaGL banco (%s) · pase %d «%s» %s", VGLB_VARIANTE, idx + 1, p->nombre, p->tipo);
    for (int i = 0; i < p->nkv; i++) LOG(" %s", p->kv[i]);
    LOG("\n");
    LOG("CPU %d MHz, bus %d, GPU %d, xbar %d · pantalla %dx%d · msaa_mode %d · gcc %s\n", scePowerGetArmClockFrequency(),
        scePowerGetBusClockFrequency(), scePowerGetGpuClockFrequency(), scePowerGetGpuXbarClockFrequency(), DISPLAY_WIDTH, DISPLAY_HEIGHT,
        (int)msaa_mode, __VERSION__);
    LOG("vglInitExtended: %.1f ms (con la carga de libshacccg) · pools de vitaGL: RAM %u/%u KiB, VRAM %u/%u KiB (libre/total)\n", g_init_us / 1000.0,
        (unsigned)(vglMemFree(VGL_MEM_RAM) / 1024), (unsigned)(vglMemTotal(VGL_MEM_RAM) / 1024), (unsigned)(vglMemFree(VGL_MEM_VRAM) / 1024),
        (unsigned)(vglMemTotal(VGL_MEM_VRAM) / 1024));
    uint64_t t0 = us();
    int r = -1;
#ifdef VGLB_FINO
    if (p->tipo[0] != 'D') { LOG("la variante fino solo corre pases D\n"); p = NULL; }
    switch (p ? p->tipo[0] : 0) {
#else
    switch (p->tipo[0]) {
#endif
    case 'S': r = pase_S(p); break;
    case 'D': r = pase_D(p); break;
    case 'E': r = pase_E(p); break;
    case 'A': r = pase_A(p); break;
    case 'T': r = pase_T(p); break;
    default: LOG("tipo de pase desconocido o no disponible\n");
    }
    p = &g_pases[idx];
    LOG("pase %d %s en %.1f s%s\n", idx + 1, r ? "con FALLOS" : "bien", (us() - t0) / 1e6, g_parar ? " (parado con CÍRCULO)" : "");
    if (g_log) fclose(g_log);
    if (g_tsv) fclose(g_tsv);
    g_log = g_tsv = NULL;
    FILE* f = fopen(DIR_RES "/gl.resumen." VGLB_VARIANTE ".txt", "a");
    if (f) {
        fprintf(f, "%02d %s %s %s %.1f s\n", idx + 1, p->nombre, p->tipo, r ? "FALLOS" : "bien", (us() - t0) / 1e6);
        fclose(f);
    }
    return r;
}

int main(int argc, char* argv[]) {
    int e = -1, cadena = 0, salir = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-e") && i + 1 < argc) e = atoi(argv[++i]) - 1;
        else if (!strcmp(argv[i], "-c")) cadena = 1;
        else if (!strcmp(argv[i], "-s")) salir = 1;
    }
    /* relojes como un juego: CPU 444, bus 222, GPU 222, xbar 166 (los de serie: 333/222/111/111) */
    scePowerSetArmClockFrequency(444);
    scePowerSetBusClockFrequency(222);
    scePowerSetGpuClockFrequency(222);
    scePowerSetGpuXbarClockFrequency(166);
    sceIoMkdir(DIR, 0777);
    sceIoMkdir(DIR_RES, 0777);
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_DIGITAL);
    pases_cargar();
    int w = 960, h = 544, ms = 0;
    if (e >= 0 && e < g_npases) {
        w = par_i(&g_pases[e], "w", 960);
        h = par_i(&g_pases[e], "h", 544);
        ms = par_i(&g_pases[e], "msaa", 0);
    }
    SceGxmMultisampleMode mm = ms == 4 ? SCE_GXM_MULTISAMPLE_4X : ms == 2 ? SCE_GXM_MULTISAMPLE_2X : SCE_GXM_MULTISAMPLE_NONE;
    /* vglInitExtended: 0 de pool «legacy» (no hay modo inmediato), resolución, 12 MiB de RAM para el resto del proceso y el MSAA */
    uint64_t ti = us();
    GLboolean rebajada = vglInitExtended(0, w, h, 12 * 1024 * 1024, mm);
    g_init_us = us() - ti; /* OJO: GL_TRUE = tuvo que REBAJAR la resolución, no «éxito» */
    vglSetDisplayCallback(al_presentar);
    if (rebajada) tx_linea("AVISO: vitaGL rebajo la resolucion pedida");
    if (e >= 0 && e < g_npases) {
        sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DISABLE_AUTO_SUSPEND);
        int r = pase(e);
        (void)r;
        if (cadena && !g_parar && e + 1 < g_npases) {
            for (int s = 5; s > 0; s--) {
                estado("siguiente: pase %d «%s» en %d s (CIRCULO para)", e + 2, g_pases[e + 1].nombre, s);
                for (int k = 0; k < 60; k++) {
                    frame_vacio();
                    if (boton() & SCE_CTRL_CIRCLE) { cadena = 0; break; }
                }
                if (!cadena) break;
            }
            if (cadena) relanzar(e + 2, 1);
        }
        if (salir) { sceKernelExitProcess(0); return 0; }
        estado("pase %d hecho. START sale, X vuelve al menu", e + 1);
        for (;;) {
            frame_vacio();
            uint32_t b = boton();
            if (b & SCE_CTRL_START) break;
            if (b & SCE_CTRL_CROSS) { char* a0[] = {NULL}; sceAppMgrLoadExec("app0:eboot.bin", a0, NULL); }
            sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DISABLE_AUTO_SUSPEND);
        }
        sceKernelExitProcess(0);
        return 0;
    }
    /* arranque sin botones: gl/auto.txt = «N» (se borra antes de empezar: un relanzamiento posterior vuelve al menú) */
    FILE* fa = fopen(DIR "/gl/auto.txt", "r");
    if (fa) {
        int n = 0;
        if (fscanf(fa, "%d", &n) != 1) n = 0;
        fclose(fa);
        sceIoRemove(DIR "/gl/auto.txt");
        if (n >= 1 && n <= g_npases) relanzar(n, 1);
    }
    /* menú */
    int sel = 0;
    for (;;) {
        g_tx_n = 0;
        tx_linea("SCON4 vitaGL banco (T9.2) - arriba/abajo, X ejecuta, TRIANGULO en cadena desde ahi, START sale");
        tx_linea(g_npases ? "pases (" FICH_PASES " o la lista de serie):" : "no hay pases");
        for (int i = 0; i < g_npases; i++) {
            char l[TX_COL + 1];
            int o = snprintf(l, sizeof l, "%s %2d %-16s %s", i == sel ? ">" : " ", i + 1, g_pases[i].nombre, g_pases[i].tipo);
            for (int j = 0; j < g_pases[i].nkv && o < TX_COL - 2; j++) o += snprintf(l + o, sizeof l - o, " %s", g_pases[i].kv[j]);
            tx_linea(l);
        }
        estado("CPU %d MHz, GPU %d MHz, variante %s", scePowerGetArmClockFrequency(), scePowerGetGpuClockFrequency(), VGLB_VARIANTE);
        frame_vacio();
        uint32_t b = boton();
        if (b & SCE_CTRL_UP) sel = sel ? sel - 1 : g_npases - 1;
        if (b & SCE_CTRL_DOWN) sel = g_npases ? (sel + 1) % g_npases : 0;
        if (b & (SCE_CTRL_CROSS | SCE_CTRL_TRIANGLE) && g_npases) relanzar(sel + 1, !!(b & SCE_CTRL_TRIANGLE));
        if (b & SCE_CTRL_START) break;
    }
    sceKernelExitProcess(0);
    return 0;
}
#else
typedef int glbanco_solo_vita; /* (una TU vacía no es C estándar) */
#endif
