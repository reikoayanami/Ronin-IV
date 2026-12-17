/* RKO (04/12/26 18:22) — T9.13b-2a (B): el pase S de scon4-banco (contrato port/src/vita/banco_ext.h; build/t913b2/REGLAS.md, «B (2)»): los SOMBREADORES de gxgl
 * compilados EN EL APARATO. Lee <dir>/somb/somb.bin (los 195 programas de build/t910c/orq/claves_precalentar.tsv —clave de gxtev, paleta 8/64,
 * salida— con su FORMA del TEV; la hace build/t913b2/b/formas/hacer_somb.py: «SC4S», u32 versión 1, u32 n, u32 tamaño de la forma = 540; por
 * programa u64 clave, u16 paleta, u8 salida, u8 0, forma) y, por programa: comprueba que la forma da la misma clave (gxtev_clave: los bytes
 * llegaron bien), genera con gxsomb_texto el VÉRTICE y el FRAGMENTO en CG (lo que hace gxgl en la Vita: GxSombOpc {CG, banco 0, paleta, salida}),
 * los compila con vitaGL (GL_CG_*_SHADER_EXT → vitaShaRK → libshacccg de ur0:data, con las opciones de banco_gl_iniciar: SHARK_OPT_DEFAULT y
 * fastmath/fastprecision/fastint apagados), enlaza, mira los límites en el GXP (uniformes, muestreadores, atributos, tamaño del búfer de
 * uniformes por defecto) y guarda la CACHÉ GXP. Un pase por proceso (vitaGL se inicia una vez: banco_gl_iniciar).
 *
 * escenarios.txt: «<nombre> - 0 S [opciones]» (la ISO no se usa). Opciones:
 *   fase=compilar   (por defecto) compila todo y ESCRIBE la caché: <dir>/gxp/somb/<clave>_<paleta>_<salida>.sgx
 *   fase=preparar   RKO (05/12/26 21:09) — T9.13b-2b (B): LOS CG COMPILADOS AL INSTALAR (B1). Los programas de somb.bin (o bin=) por el MISMO camino que un
 *                   lote de gxgl (gxgl_vita_preparar → programa_vita: mismo texto, misma clave entera con el md5 de vitaGL, mismo reenlace sin huecos)
 *                   a la caché GXP de gxgl, <dir>/gxp/<fnv64>.vglb, la que lee el pase R con gxp=1. Uno a uno, con PROGRESO (en pantalla y una fila
 *                   por programa en <base>.prep.tsv, escrita y vaciada al acabar cada uno), REANUDABLE (gxgl escribe cada .vglb nada más compilarlo; al
 *                   volver a lanzarlo, lo que ya está con la clave entera igual se lee y no se compila: rc 0) y sin recompilar lo hecho. Al acabar
 *                   escribe <dir>/gxp/preparado.txt (n.º de programas, compilados, de la caché, fallos, md5 de vitaGL). Opciones de esta fase:
 *                   aparta=1 ANTES de nada mueve (rename, no borra) una <dir>/gxp que exista a <dir>/gxp_aparte_N (la caché VACÍA para medir);
 *                   corta=N  para tras N programas compilados (prueba de reanudar: la 2.ª ejecución, sin corta, sigue donde iba)
 *                   RKO (06/12/26 10:52) — T9.13c (B): y luego los programas de COPIA y PRESENTACIÓN (gxgl_vita_preparar_copias) para cada ss de
 *                   ss_prep=1,2 (por defecto); copias_prep=0 los salta; copias_todas=1 = todos los formatos de copia (no solo los del corpus)
 *   fase=cargar     OTRO proceso, después: lee la caché, comprueba que el texto guardado es EXACTAMENTE el que genera gxsomb ahora (la clave de la
 *                   caché es el texto entero de los dos sombreadores + la versión del formato) y la carga con glProgramBinary; cuenta las
 *                   compilaciones de verdad del proceso (banco_gl_compilaciones: tiene que quedar en 0) y lo que se tarda
 *   k=N             solo los N primeros programas (0 = todos)
 *   bin=RUTA        otro somb.bin (por defecto <dir>/somb/somb.bin)
 * Fichero de la caché (.sgx): «SC4G», u32 versión (1), u32 largo del vértice, u32 largo del fragmento, u32 largo del binario de programa, u32
 *   formato (el GLenum de glGetProgramBinary), u64 clave, u32 paleta, u32 salida, el texto del vértice, el del fragmento y el binario de
 *   glGetProgramBinary de vitaGL (atributos + los dos sombreadores serializados, con sus GXP). Si el texto no es el mismo: «texto distinto» y se
 *   cuenta como fallo de la caché (no se usa). La versión de vitaGL NO está en la cabecera de vitaGL.h (no hay macro): si cambia vitaGL, se
 *   cambia de versión aquí o se borra la caché (dicho en el informe).
 * Salida: <base>.somb.tsv (una fila por programa) y <base>.somb.txt (el resumen: fallos con su mensaje, tiempos p50/p95/máx/total, límites, la
 *   caché); banco.c escribe <base>.resumen.txt y <base>.log. Tiempos en µs con plat_us (sceKernelGetProcessTimeWide): «gen» = los dos
 *   gxsomb_texto; «v»/«f» = glCompileShader (dentro de él, la compilación de libshacccg: banco_gl_compila_us lo da aparte); «enl» = glLinkProgram;
 *   «guardar» = glGetProgramBinary + escribir el .sgx; en cargar, «leer» = abrir y leer el .sgx + comparar el texto, «progbin» = glProgramBinary.
 * Límites que se leen del GXP (vglGetShaderBinary: formato de vitaGL = u32 n.º de uniformes de matriz + sus índices + el GXP que empieza por «GXP\0»):
 *   parámetros por categoría (atributo, uniforme, muestreador, búfer de uniformes), los vec4 de uniformes (Σ ceil(componentes/4)·tamaño del
 *   array) y sceGxmProgramGetDefaultUniformBufferSize; los varyings, contados en el texto (TEXCOORDn de la salida del vértice); del lado de
 *   gxsomb_disposicion, unif_vert / unif_frag / varyings / atributos (lo que gxsomb cree que hace falta).
 * Fuera de la Vita (Linux: tools/protoxtu.py y el banco del PC) solo la parte sin GL: lee somb.bin, comprueba las claves y genera los textos
 * (mide «gen» y cuenta los varyings), sin compilar. Nada de %zu. */
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h> /* RKO (05/12/26 21:10) — T9.13b-2b (B): stat (aparta=1) */

#include "banco_ext.h"
#include "gxestado.h" /* RKO (05/12/26 21:09) — T9.13b-2b (B): fase=preparar (un GxGl de verdad) */
#include "gxgl.h"
#include "gxsomb.h"
#include "gxtev.h"
#include "plataforma.h"

#if defined(__vita__)
#include <psp2/gxm.h>
#include <vitaGL.h>
#include <vitashark.h>
#endif

#define S_TXT 65536u /* gxsomb_texto: el vértice de paleta 64 ronda 10-20 KB */
#define S_BIN (512u * 1024u)
#define S_MAXP 512u

typedef struct {
    uint64_t clave;
    uint16_t pal;
    uint8_t sal;
    GxTevForma forma;
} SProg;

typedef struct { /* una fila del .somb.tsv */
    uint32_t us_gen, us_v, us_f, us_enl, us_guardar, us_leer, us_progbin;
    int ok_clave, ok_v, ok_f, ok_enl, ok_cache;
    int len_v, len_f;
    unsigned var_txt, u_vert, u_frag, var_disp, n_atrib;
    unsigned gxp_v, gxp_f, uv_gxp, uf_gxp, dub_v, dub_f, samp_f, atr_v;
    unsigned bin;
} SFila;

static const BancoCtx* g_ctx;
static FILE* g_txt;
static char g_msg[1024]; /* el último mensaje del compilador */

static void LOGS(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
static void LOGS(const char* fmt, ...) {
    char b[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(b, sizeof b, fmt, ap);
    va_end(ap);
    if (g_txt) fputs(b, g_txt), fflush(g_txt);
    g_ctx->pant("%s", b);
}

static const char* opcion(const char* arg, const char* k, char* out, unsigned n) {
    size_t l = strlen(k);
    const char* p = arg;
    while (p && *p) {
        while (*p == ' ') p++;
        if (!strncmp(p, k, l) && p[l] == '=') {
            unsigned i = 0;
            p += l + 1;
            while (*p && *p != ' ' && i + 1 < n) out[i++] = *p++;
            out[i] = 0;
            return out;
        }
        while (*p && *p != ' ') p++;
    }
    return NULL;
}

/* varyings que escribe el vértice CG: cuántos TEXCOORDn distintos aparecen en el texto (gxsomb: v_t* TEXCOORD0-5, v_c* 6-7, v_zw 8) */
static unsigned varyings_txt(const char* t) {
    unsigned m = 0, n = 0, i;
    const char* p = t;
    while ((p = strstr(p, "TEXCOORD")) != NULL) {
        p += 8;
        if (*p >= '0' && *p <= '9') {
            unsigned k = (unsigned)(*p - '0');
            if (p[1] >= '0' && p[1] <= '9') k = k * 10u + (unsigned)(p[1] - '0');
            if (k < 32) m |= 1u << k;
        }
    }
    for (i = 0; i < 32; i++) n += (m >> i) & 1u;
    return n;
}

static int cmp_u32(const void* a, const void* b) {
    uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;
    return x < y ? -1 : x > y;
}
static void percentiles(const char* nom, uint32_t* v, unsigned n) {
    uint64_t s = 0;
    unsigned i;
    if (!n) return;
    for (i = 0; i < n; i++) s += v[i];
    qsort(v, n, sizeof *v, cmp_u32);
    LOGS("  %-10s n=%u  p50 %.2f  p95 %.2f  máx %.2f  total %.1f ms\n", nom, n, v[n / 2] / 1000.0, v[(n * 95u) / 100u] / 1000.0, v[n - 1] / 1000.0, s / 1000.0);
}

#if defined(__vita__)
/* el mensaje del compilador si vitaGL no lo deja en el info log: se recompila UNA vez el que falló con un log propio de vitaShaRK instalado */
static void cb_shark(const char* msg, shark_log_level lv, int linea) {
    size_t l = strlen(g_msg);
    if (l + 8 < sizeof g_msg) snprintf(g_msg + l, sizeof g_msg - l, "[%d l%d] %s ", (int)lv, linea, msg ? msg : "");
}
static int compilar(GLenum tipo, const char* src, GLuint* out, uint32_t* t_us) {
    GLuint s = glCreateShader(tipo);
    GLint len = (GLint)strlen(src), ok = 0;
    uint64_t t0 = plat_us();
    glShaderSource(s, 1, &src, &len);
    glCompileShader(s);
    *t_us = (uint32_t)(plat_us() - t0);
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        GLsizei n = 0;
        g_msg[0] = 0;
        glGetShaderInfoLog(s, (GLsizei)sizeof g_msg, &n, g_msg);
        if (n <= 0) { /* sin info log: otra vez con nuestro log (y lo dejamos puesto: solo pasa tras un fallo) */
            GLuint s2 = glCreateShader(tipo);
            g_msg[0] = 0;
            shark_install_log_cb(cb_shark);
            glShaderSource(s2, 1, &src, &len);
            glCompileShader(s2);
            glDeleteShader(s2);
        }
        glDeleteShader(s);
        return -1;
    }
    *out = s;
    return 0;
}
/* GXP crudo de un sombreador compilado (como glbanco.c, T9.2: vglGetShaderBinary = u32 n.º de uniformes de matriz + índices + GXP) */
static const SceGxmProgram* gxp_de(GLuint sh, uint8_t* buf, unsigned cap, unsigned* n) {
    GLsizei len = 0;
    uint32_t nmat;
    size_t off;
    vglGetShaderBinary(sh, (GLsizei)cap, &len, buf);
    if (len < 8) return NULL;
    memcpy(&nmat, buf, 4);
    off = 4u * (1u + (size_t)nmat);
    if (off + 4u > (size_t)len || memcmp(buf + off, "GXP", 4)) return NULL;
    *n = (unsigned)((size_t)len - off);
    return (const SceGxmProgram*)(buf + off);
}
static void gxp_limites(const SceGxmProgram* p, unsigned* unif, unsigned* samp, unsigned* atr, unsigned* dub) {
    unsigned i, n = sceGxmProgramGetParameterCount(p);
    *unif = *samp = *atr = 0;
    for (i = 0; i < n; i++) {
        const SceGxmProgramParameter* q = sceGxmProgramGetParameter(p, i);
        unsigned c = sceGxmProgramParameterGetCategory(q), a = sceGxmProgramParameterGetArraySize(q);
        if (a == 0) a = 1;
        if (c == SCE_GXM_PARAMETER_CATEGORY_UNIFORM) *unif += ((sceGxmProgramParameterGetComponentCount(q) + 3u) / 4u) * a;
        else if (c == SCE_GXM_PARAMETER_CATEGORY_SAMPLER) (*samp)++;
        else if (c == SCE_GXM_PARAMETER_CATEGORY_ATTRIBUTE) (*atr)++;
    }
    *dub = sceGxmProgramGetDefaultUniformBufferSize(p);
}
#endif

static int escribir_todo(const char* ruta, const void* a, size_t na, const void* b, size_t nb, const void* c, size_t nc, const void* d, size_t nd) {
    FILE* f = fopen(ruta, "wb");
    int ok;
    if (!f) return -1;
    ok = fwrite(a, 1, na, f) == na && fwrite(b, 1, nb, f) == nb && fwrite(c, 1, nc, f) == nc && fwrite(d, 1, nd, f) == nd;
    return (fclose(f) == 0 && ok) ? 0 : -1;
}

#if defined(__vita__)
/* RKO (05/12/26 21:09) — T9.13b-2b (B): fase=preparar (la cabecera). Devuelve 0 = todos en la caché, 1 = alguno falló, 3 = cortado a propósito (corta=N) */
static int fase_preparar(const BancoCtx* ctx, const SProg* pr, unsigned n, uint64_t t_ini) {
    static GxGl g;
    static GxEstado es;
    static uint32_t m_c[S_MAXP], m_l[S_MAXP];
    char gxp[400], ruta[512], o[64];
    GxGlCfg cfg;
    FILE* tsv;
    struct stat st;
    unsigned i, n_c = 0, n_l = 0, comp = 0, cache = 0, vivos = 0, fallos = 0, corta = 0, hechos = 0;
    uint32_t comp_c = 0, cache_c = 0; /* RKO (06/12/26 10:52) — T9.13c (B): los programas de copia */
    int cortado = 0;
    uint64_t us_comp_total = 0;
    if (opcion(ctx->arg, "corta", o, sizeof o)) corta = (unsigned)atoi(o);
    snprintf(gxp, sizeof gxp, "%s/gxp", ctx->dir);
    if (opcion(ctx->arg, "aparta", o, sizeof o) && atoi(o)) { /* la caché VACÍA sin borrar nada: la que hubiera se aparta con otro nombre */
        if (stat(gxp, &st) != 0) LOGS("aparta=1: no hay %s (ya está vacía)\n", gxp);
        else {
            unsigned k;
            for (k = 1; k < 1000u; k++) {
                snprintf(ruta, sizeof ruta, "%s/gxp_aparte_%u", ctx->dir, k);
                if (stat(ruta, &st) == 0) continue; /* ocupado: el siguiente */
                if (rename(gxp, ruta) == 0) LOGS("aparta=1: %s → %s\n", gxp, ruta);
                else LOGS("aparta=1: rename %s → %s FALLA: la caché NO está vacía\n", gxp, ruta);
                break;
            }
        }
    }
    plat_mkdir(gxp);
    gxgl_vita_gxp_dir = gxp;
    if (banco_gl_iniciar(ctx->pant) != 0) return LOGS("banco_gl_iniciar falló\n"), 2;
    memset(&gxgl_vita, 0, sizeof gxgl_vita);
    gxestado_iniciar(&es);
    memset(&cfg, 0, sizeof cfg); /* lo de banco_gl (gxgl_render de T9.10c) a 1×: el EFB no entra en los textos ni en la clave (de cfg solo pal_peq) */
    cfg.ancho = 640, cfg.alto = 528, cfg.esc_x = cfg.esc_y = 1.0f, cfg.pal_peq = GXGL_PALETA_PEQ, cfg.memo = 2, cfg.volcar_lote = -1;
    if (gxgl_iniciar(&g, &cfg, &es) != 0) return LOGS("gxgl_iniciar falló: %s\n", g.error_txt), 2;
    LOGS("preparar: %u programas → %s (vitaGL md5 %s); %.1f ms hasta aquí; compilaciones del proceso hasta ahora %u\n", n, gxp, SCON4_VITAGL_MD5,
         (plat_us() - t_ini) / 1000.0, banco_gl_compilaciones);
    snprintf(ruta, sizeof ruta, "%s.prep.tsv", ctx->base);
    tsv = fopen(ruta, "w");
    if (tsv) fprintf(tsv, "#n\tclave\tpaleta\tsalida\tok_clave\trc\tus\tn_comp\tus_comp\tacumulado_s\n"), fflush(tsv);
    for (i = 0; i < n; i++) {
        const SProg* p = &pr[i];
        GxTevDesc d;
        int rc, okc;
        uint32_t us, nc;
        const uint32_t c0 = banco_gl_compilaciones;
        const uint64_t uc0 = banco_gl_compila_us;
        uint64_t t0;
        if (ctx->despierta) ctx->despierta();
        memset(&d, 0, sizeof d);
        d.forma = p->forma;
        okc = gxtev_clave(&d) == p->clave;
        t0 = plat_us();
        rc = okc ? gxgl_vita_preparar(&g, &p->forma, p->clave, p->pal == 64u, p->sal) : -9;
        us = (uint32_t)(plat_us() - t0);
        nc = banco_gl_compilaciones - c0;
        us_comp_total += banco_gl_compila_us - uc0;
        hechos++;
        if (rc == 1) comp++, m_c[n_c++] = us;
        else if (rc == 0) cache++, m_l[n_l++] = us;
        else if (rc == 2) vivos++;
        else fallos++;
        if (tsv)
            fprintf(tsv, "%u\t%016llx\t%u\t%u\t%d\t%d\t%u\t%u\t%u\t%.2f\n", i, (unsigned long long)p->clave, (unsigned)p->pal, (unsigned)p->sal, okc, rc, us, nc,
                    (unsigned)(banco_gl_compila_us - uc0), (plat_us() - t_ini) / 1e6),
                fflush(tsv);
        if (rc < 0)
            LOGS("programa %u (%016llx pal %u salida %u): rc %d%s %s\n", i, (unsigned long long)p->clave, (unsigned)p->pal, (unsigned)p->sal, rc,
                 okc ? "" : " (la forma no da su clave)", g.error_txt);
        ctx->pant("preparar %u/%u: compilados %u, ya estaban %u, fallos %u (%.0f s)\n", i + 1u, n, comp, cache, fallos, (plat_us() - t_ini) / 1e6);
        if (corta && comp >= corta && i + 1u < n) {
            cortado = 1;
            LOGS("corta=%u: paro tras el programa %u (prueba de reanudar)\n", corta, i);
            break;
        }
    }
    if (tsv) fclose(tsv);
    LOGS("== preparar: %u de %u programas en %.2f s: compilados %u, ya en la caché %u, ya vivos %u, fallos %u%s\n", hechos, n, (plat_us() - t_ini) / 1e6, comp,
         cache, vivos, fallos, cortado ? " (CORTADO a propósito)" : "");
    LOGS("gxgl_vita: compilados %u, de la caché %u, caché con otra clave %u, escritos %u, sin escribir %u, fallos %u, reenlazados %u; dentro de libshacccg %.1f s "
         "(compilaciones de verdad en todo el proceso %u)\n",
         (unsigned)gxgl_vita.compilados, (unsigned)gxgl_vita.de_cache, (unsigned)gxgl_vita.cache_mal, (unsigned)gxgl_vita.cache_escritos,
         (unsigned)gxgl_vita.cache_fallos, (unsigned)gxgl_vita.fallos, (unsigned)gxgl_vita.reenlazados, us_comp_total / 1e6, banco_gl_compilaciones);
    LOGS("tiempos (ms por programa; compilar = texto + 2 compilaciones + enlazar + escribir el .vglb; caché = leer + comparar la clave + glProgramBinary):\n");
    percentiles("compilar", m_c, n_c);
    percentiles("caché", m_l, n_l);
    gxgl_cerrar(&g);
    /* RKO (06/12/26 10:52) — T9.13c (B): LOS PROGRAMAS DE COPIA Y PRESENTACIÓN en la preparación (REGLAS de T9.13c, Hecho 2: 0 compilaciones en el frame). Son GLSL
     * (los traduce vitaGL) y van a la MISMA caché GXP (c<fnv64>.vglb) por gxgl_vita_preparar_copias de A, con un GxGl por cada ss de ss_prep (la clave
     * lleva el #define de ss): copias = xfb = 1, sin antiparpadeo ni copia_aurora ni z_legible (lo del pase R). copias_prep=0 lo salta; copias_todas=1
     * prepara todos los formatos (si no, los del corpus: XFB, presentación, RGB565 y R4) */
    if (!cortado && !(opcion(ctx->arg, "copias_prep", o, sizeof o) && !atoi(o))) {
        char lst[32] = "1,2";
        const char* q;
        const int todas = opcion(ctx->arg, "copias_todas", o, sizeof o) && atoi(o);
        const uint32_t cc0 = gxgl_vita.copias_comp, ch0 = gxgl_vita.copias_cache, bc0 = banco_gl_compilaciones;
        const uint64_t tc0 = plat_us();
        opcion(ctx->arg, "ss_prep", lst, sizeof lst);
        for (q = lst; *q;) {
            const int k = atoi(q);
            int rc;
            if (k >= 1 && k <= 4) {
                memset(&cfg, 0, sizeof cfg);
                cfg.ancho = 640, cfg.alto = 528, cfg.esc_x = cfg.esc_y = 1.0f, cfg.pal_peq = GXGL_PALETA_PEQ, cfg.memo = 2, cfg.volcar_lote = -1;
                cfg.copias = cfg.xfb = 1, cfg.ss = (uint8_t)k;
                gxestado_cerrar(&es), gxestado_iniciar(&es);
                if (gxgl_iniciar(&g, &cfg, &es) != 0) {
                    LOGS("copias (ss=%d): gxgl_iniciar falló: %s\n", k, g.error_txt);
                    fallos++;
                } else {
                    rc = gxgl_vita_preparar_copias(&g, todas);
                    LOGS("copias (ss=%d, en uso %u%s%s): gxgl_vita_preparar_copias rc %d (compilados en este paso; −1 = alguno no compila o sin caché)%s%s\n", k,
                         (unsigned)g.ss, g.ss_aviso[0] ? ", aviso: " : "", g.ss_aviso, rc, rc < 0 ? ": " : "", rc < 0 ? g.error_txt : "");
                    if (rc < 0) fallos++;
                    ctx->pant("preparar copias ss=%d: rc %d\n", k, rc);
                    gxgl_cerrar(&g);
                }
            }
            while (*q && *q != ',') q++;
            if (*q == ',') q++;
        }
        LOGS("== copias y presentación: compilados %u, de la caché %u en %.2f s (compilaciones de verdad %u)\n", (unsigned)(gxgl_vita.copias_comp - cc0),
             (unsigned)(gxgl_vita.copias_cache - ch0), (plat_us() - tc0) / 1e6, banco_gl_compilaciones - bc0);
        comp_c = gxgl_vita.copias_comp - cc0, cache_c = gxgl_vita.copias_cache - ch0;
    }
    if (!cortado) { /* la marca de «instalado» (para el juego: si está y cuadra, no hace falta ni repasar) */
        FILE* f;
        snprintf(ruta, sizeof ruta, "%s/preparado.txt", gxp);
        if ((f = fopen(ruta, "w")) != NULL) {
            fprintf(f, "SC4 caché GXP preparada: programas %u, compilados %u, de la caché %u, fallos %u; copias: compilados %u, de la caché %u; vitaGL md5 %s; variante %s\n",
                    n, comp, cache, fallos, (unsigned)comp_c, (unsigned)cache_c, SCON4_VITAGL_MD5, SCON4_BANCO_VARIANTE);
            fclose(f);
        }
    }
    gxgl_vita_gxp_dir = NULL;
    return cortado ? 3 : fallos ? 1 : 0;
}
#endif

int banco_somb(const BancoCtx* ctx) {
    static char tv[S_TXT], tf[S_TXT], tv2[S_TXT], tf2[S_TXT];
    static uint8_t bin[S_BIN], gbuf[S_BIN];
    static SProg pr[S_MAXP];
    static SFila fi[S_MAXP];
    static uint32_t m_gen[S_MAXP], m_v[S_MAXP], m_f[S_MAXP], m_enl[S_MAXP], m_g[S_MAXP], m_l[S_MAXP], m_pb[S_MAXP];
    char ruta[512], o[256], cache[384];
    unsigned n = 0, i, k = 0, nfallos = 0, ncache_mal = 0, f_v = 0, f_f = 0, f_enl = 0, f_clave = 0;
    unsigned max_uv = 0, max_uf = 0, max_var = 0, max_dub_v = 0, max_dub_f = 0, max_samp = 0, max_atr = 0, max_lv = 0, max_lf = 0;
    unsigned n_gen = 0, n_v = 0, n_f = 0, n_enl = 0, n_g = 0, n_l = 0, n_pb = 0;
    int cargar = 0, preparar = 0; /* RKO (05/12/26 21:10) — T9.13b-2b (B): fase=preparar */
    uint64_t t_ini = plat_us(), comp0 = 0, comp_us0 = 0;
    FILE *fb, *tsv;
    uint32_t cab[4];
    g_ctx = ctx;
    snprintf(ruta, sizeof ruta, "%s.somb.txt", ctx->base);
    g_txt = fopen(ruta, "w");
    if (opcion(ctx->arg, "fase", o, sizeof o)) cargar = !strcmp(o, "cargar"), preparar = !strcmp(o, "preparar");
    if (opcion(ctx->arg, "k", o, sizeof o)) k = (unsigned)atoi(o);
    if (opcion(ctx->arg, "bin", o, sizeof o)) snprintf(ruta, sizeof ruta, "%s", o);
    else snprintf(ruta, sizeof ruta, "%s/somb/somb.bin", ctx->dir);
    snprintf(cache, sizeof cache, "%s/gxp/somb", ctx->dir);
    if (!preparar) { /* RKO (05/12/26 21:10) — T9.13b-2b (B): preparar crea (o aparta) gxp/ él mismo */
        snprintf(cache, sizeof cache, "%s/gxp", ctx->dir), plat_mkdir(cache);
        snprintf(cache, sizeof cache, "%s/gxp/somb", ctx->dir), plat_mkdir(cache);
    }
    LOGS("S %s: %s; caché %s\n", preparar ? "preparar" : cargar ? "cargar" : "compilar", ruta, preparar ? "gxp/ de gxgl" : cache);
    /* somb.bin */
    if (!(fb = fopen(ruta, "rb"))) return LOGS("FALTA %s\n", ruta), 2;
    if (fread(cab, 4, 4, fb) != 4 || memcmp(cab, "SC4S", 4) || cab[1] != 1u || cab[3] != (uint32_t)sizeof(GxTevForma)) {
        fclose(fb);
        return LOGS("%s: cabecera mala (o la forma no mide %u bytes: gxtev.h cambió)\n", ruta, (unsigned)sizeof(GxTevForma)), 2;
    }
    for (i = 0; i < cab[2] && n < S_MAXP; i++) {
        uint8_t r[12];
        if (fread(r, 1, 12, fb) != 12 || fread(&pr[n].forma, sizeof(GxTevForma), 1, fb) != 1) break;
        memcpy(&pr[n].clave, r, 8), memcpy(&pr[n].pal, r + 8, 2), pr[n].sal = r[10];
        n++;
    }
    fclose(fb);
    if (k && k < n) n = k;
    LOGS("%u programas (de %u en el fichero)\n", n, (unsigned)cab[2]);
    if (preparar) { /* RKO (05/12/26 21:10) — T9.13b-2b (B) */
#if defined(__vita__)
        const int rc = fase_preparar(ctx, pr, n, t_ini);
        if (g_txt) fclose(g_txt), g_txt = NULL;
        return rc;
#else
        LOGS("fase=preparar: solo en la Vita (gxgl sobre vitaGL)\n");
        if (g_txt) fclose(g_txt), g_txt = NULL;
        return 2;
#endif
    }
#if defined(__vita__)
    if (banco_gl_iniciar(ctx->pant) != 0) return LOGS("banco_gl_iniciar falló\n"), 2;
    comp0 = banco_gl_compilaciones, comp_us0 = banco_gl_compila_us;
    LOGS("vitaGL listo en %.1f ms desde el principio del pase; compilaciones hasta ahora %u\n", (plat_us() - t_ini) / 1000.0, banco_gl_compilaciones);
#endif
    snprintf(ruta, sizeof ruta, "%s.somb.tsv", ctx->base);
    tsv = fopen(ruta, "w");
    if (tsv)
        fprintf(tsv, "#n\tclave\tpaleta\tsalida\tetapas\tok_clave\tlen_v\tlen_f\tus_gen\tvar_txt\tunif_vert_gxsomb\tunif_frag_gxsomb\tvar_gxsomb\tatrib_gxsomb\t"
                     "ok_v\tok_f\tok_enl\tus_v\tus_f\tus_enl\tgxp_v\tgxp_f\tunif_v_gxp\tunif_f_gxp\tdub_v\tdub_f\tsamp_f\tatr_v\tbin\tus_guardar\tok_cache\tus_leer\tus_progbin\tmensaje\n");
    for (i = 0; i < n; i++) {
        SProg* p = &pr[i];
        SFila* r = &fi[i];
        GxTevDesc d;
        GxSombOpc so;
        GxSombDisp ds;
        uint64_t t0;
        memset(r, 0, sizeof *r);
        g_msg[0] = 0;
        if (ctx->despierta && !(i & 7)) ctx->despierta();
        if (!(i % 20)) ctx->pant("S %u/%u\n", i, n);
        memset(&d, 0, sizeof d);
        d.forma = p->forma;
        r->ok_clave = gxtev_clave(&d) == p->clave;
        if (!r->ok_clave) f_clave++;
        memset(&so, 0, sizeof so);
        so.lenguaje = GXSOMB_CG, so.banco = 0, so.max_paleta = p->pal, so.salida = p->sal;
        t0 = plat_us();
        r->len_v = gxsomb_texto(&p->forma, &so, GXSOMB_VERT, tv, S_TXT);
        r->len_f = gxsomb_texto(&p->forma, &so, GXSOMB_FRAG, tf, S_TXT);
        r->us_gen = (uint32_t)(plat_us() - t0);
        m_gen[n_gen++] = r->us_gen;
        if (r->len_v < 0 || r->len_f < 0 || r->len_v >= (int)S_TXT || r->len_f >= (int)S_TXT) {
            snprintf(g_msg, sizeof g_msg, "gxsomb_texto: %d / %d", r->len_v, r->len_f);
            nfallos++;
            goto fila;
        }
        if ((unsigned)r->len_v > max_lv) max_lv = (unsigned)r->len_v;
        if ((unsigned)r->len_f > max_lf) max_lf = (unsigned)r->len_f;
        r->var_txt = varyings_txt(tv);
        if (r->var_txt > max_var) max_var = r->var_txt;
        gxsomb_disposicion(&p->forma, &so, &ds);
        r->u_vert = ds.unif_vert, r->u_frag = ds.unif_frag, r->var_disp = ds.varyings, r->n_atrib = ds.n_atrib;
        snprintf(ruta, sizeof ruta, "%s/%016llx_%u_%u.sgx", cache, (unsigned long long)p->clave, (unsigned)p->pal, (unsigned)p->sal);
#if defined(__vita__)
        if (!cargar) {
            GLuint vs = 0, fsh = 0, prog;
            GLint ok = 0;
            GLsizei bl = 0;
            GLenum fmt = 0;
            unsigned a;
            const SceGxmProgram* g;
            r->ok_v = compilar(GL_CG_VERTEX_SHADER_EXT, tv, &vs, &r->us_v) == 0;
            m_v[n_v++] = r->us_v;
            if (!r->ok_v) { f_v++, nfallos++; goto fila; }
            r->ok_f = compilar(GL_CG_FRAGMENT_SHADER_EXT, tf, &fsh, &r->us_f) == 0;
            m_f[n_f++] = r->us_f;
            if (!r->ok_f) { f_f++, nfallos++; glDeleteShader(vs); goto fila; }
            if ((g = gxp_de(vs, gbuf, S_BIN, &r->gxp_v)) != NULL) gxp_limites(g, &r->uv_gxp, &a, &r->atr_v, &r->dub_v);
            if ((g = gxp_de(fsh, gbuf, S_BIN, &r->gxp_f)) != NULL) gxp_limites(g, &r->uf_gxp, &r->samp_f, &a, &r->dub_f);
            prog = glCreateProgram();
            glAttachShader(prog, vs), glAttachShader(prog, fsh);
            /* sin glBindAttribLocation: vitaGL los pone en orden (lo que haga gxgl en la Vita es de A; aquí cuenta si compila, enlaza y cabe) */
            t0 = plat_us();
            glLinkProgram(prog);
            r->us_enl = (uint32_t)(plat_us() - t0);
            m_enl[n_enl++] = r->us_enl;
            glGetProgramiv(prog, GL_LINK_STATUS, &ok);
            r->ok_enl = ok != 0;
            if (!r->ok_enl) {
                GLsizei ln = 0;
                glGetProgramInfoLog(prog, (GLsizei)sizeof g_msg, &ln, g_msg);
                f_enl++, nfallos++;
            } else {
                uint32_t h[10];
                t0 = plat_us();
                glGetProgramBinary(prog, (GLsizei)S_BIN, &bl, &fmt, bin);
                memcpy(h, "SC4G", 4), h[1] = 1u, h[2] = (uint32_t)r->len_v, h[3] = (uint32_t)r->len_f, h[4] = (uint32_t)bl, h[5] = (uint32_t)fmt;
                memcpy(&h[6], &p->clave, 8), h[8] = p->pal, h[9] = p->sal;
                r->bin = (unsigned)bl;
                r->ok_cache = bl > 0 && escribir_todo(ruta, h, sizeof h, tv, (size_t)r->len_v, tf, (size_t)r->len_f, bin, (size_t)bl) == 0;
                r->us_guardar = (uint32_t)(plat_us() - t0);
                m_g[n_g++] = r->us_guardar;
                if (!r->ok_cache) ncache_mal++;
            }
            glDeleteProgram(prog), glDeleteShader(vs), glDeleteShader(fsh);
        } else {
            FILE* f;
            uint32_t h[10];
            GLuint prog;
            GLint ok = 0;
            t0 = plat_us();
            f = fopen(ruta, "rb");
            r->ok_cache = 0;
            if (!f) snprintf(g_msg, sizeof g_msg, "sin caché");
            else {
                if (fread(h, 4, 10, f) == 10 && !memcmp(h, "SC4G", 4) && h[1] == 1u && h[2] == (uint32_t)r->len_v && h[3] == (uint32_t)r->len_f && h[4] <= S_BIN &&
                    fread(tv2, 1, h[2], f) == h[2] && fread(tf2, 1, h[3], f) == h[3] && fread(bin, 1, h[4], f) == h[4] &&
                    !memcmp(tv2, tv, h[2]) && !memcmp(tf2, tf, h[3]))
                    r->ok_cache = 1;
                else snprintf(g_msg, sizeof g_msg, "caché mala o texto distinto");
                fclose(f);
            }
            r->us_leer = (uint32_t)(plat_us() - t0);
            m_l[n_l++] = r->us_leer;
            if (!r->ok_cache) { ncache_mal++, nfallos++; goto fila; }
            prog = glCreateProgram();
            t0 = plat_us();
            glProgramBinary(prog, (GLenum)h[5], bin, (GLsizei)h[4]);
            r->us_progbin = (uint32_t)(plat_us() - t0);
            m_pb[n_pb++] = r->us_progbin;
            glGetProgramiv(prog, GL_LINK_STATUS, &ok);
            r->ok_enl = ok != 0;
            r->bin = h[4];
            if (!r->ok_enl) snprintf(g_msg, sizeof g_msg, "glProgramBinary: sin enlazar"), f_enl++, nfallos++;
            glDeleteProgram(prog);
        }
#else
        (void)tv2, (void)tf2, (void)bin, (void)gbuf, (void)escribir_todo;
#endif
        if (r->uv_gxp > max_uv) max_uv = r->uv_gxp;
        if (r->uf_gxp > max_uf) max_uf = r->uf_gxp;
        if (r->dub_v > max_dub_v) max_dub_v = r->dub_v;
        if (r->dub_f > max_dub_f) max_dub_f = r->dub_f;
        if (r->samp_f > max_samp) max_samp = r->samp_f;
        if (r->atr_v > max_atr) max_atr = r->atr_v;
    fila:
        if (g_msg[0]) {
            char* c;
            for (c = g_msg; *c; c++) if (*c == '\t' || *c == '\n' || *c == '\r') *c = ' ';
            LOGS("programa %u (%016llx pal %u): %s\n", i, (unsigned long long)p->clave, (unsigned)p->pal, g_msg);
        }
        if (tsv) {
            fprintf(tsv, "%u\t%016llx\t%u\t%u\t%u\t%d\t%d\t%d\t%u\t%u\t%u\t%u\t%u\t%u\t%d\t%d\t%d\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%d\t%u\t%u\t%s\n", i,
                    (unsigned long long)p->clave, (unsigned)p->pal, (unsigned)p->sal, (unsigned)p->forma.n_etapas, r->ok_clave, r->len_v, r->len_f, r->us_gen,
                    r->var_txt, r->u_vert, r->u_frag, r->var_disp, r->n_atrib, r->ok_v, r->ok_f, r->ok_enl, r->us_v, r->us_f, r->us_enl, r->gxp_v, r->gxp_f,
                    r->uv_gxp, r->uf_gxp, r->dub_v, r->dub_f, r->samp_f, r->atr_v, r->bin, r->us_guardar, r->ok_cache, r->us_leer, r->us_progbin,
                    g_msg[0] ? g_msg : "-");
            fflush(tsv);
        }
    }
    if (tsv) fclose(tsv);
    LOGS("== S %s: %u programas en %.2f s; fallos %u (claves mal %u, vértice %u, fragmento %u, enlace %u, caché %u)\n", cargar ? "cargar" : "compilar", n,
         (plat_us() - t_ini) / 1e6, nfallos, f_clave, f_v, f_f, f_enl, ncache_mal);
    LOGS("tiempos (ms por programa):\n");
    percentiles("gen", m_gen, n_gen);
    percentiles("vértice", m_v, n_v);
    percentiles("fragmento", m_f, n_f);
    percentiles("enlazar", m_enl, n_enl);
    percentiles("guardar", m_g, n_g);
    percentiles("leer", m_l, n_l);
    percentiles("progbin", m_pb, n_pb);
#if defined(__vita__)
    LOGS("compilaciones de verdad (libshacccg) en el pase: %u, %.1f ms dentro del compilador%s\n", (unsigned)(banco_gl_compilaciones - comp0),
         (banco_gl_compila_us - comp_us0) / 1000.0, cargar ? " (cargar: tiene que ser 0)" : "");
#else
    (void)comp0, (void)comp_us0;
#endif
    LOGS("límites: texto máx %u (vértice) / %u (fragmento) bytes; varyings máx %u (TEXCOORD en el texto); GXP: uniformes máx %u vec4 en el vértice y %u en el "
         "fragmento; búfer de uniformes por defecto máx %u / %u; muestreadores máx %u; atributos máx %u\n",
         max_lv, max_lf, max_var, max_uv, max_uf, max_dub_v, max_dub_f, max_samp, max_atr);
    if (g_txt) fclose(g_txt), g_txt = NULL;
    return nfallos ? 1 : 0;
}
