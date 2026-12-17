/* RKO (04/12/26 18:19) — T9.13b-2a (A): el pase R de scon4-banco (banco_ext.h): gxgl SOBRE vitaGL en el aparato, en UN hilo (el principal del banco), frame a
 * frame de un .dff, con la LECTURA de la imagen para juzgarla con SSIM frente a aurora y a gxgl del PC (build/t913b2/REGLAS.md). Solo en el banco con
 * vitaGL (opción de CMake SCON4_BANCO_VITAGL; TITLEID SCON40008, variante gl).
 *
 * Por frame (lo mismo que port/tests/gxgl_render.c hace en el PC, función pasar: el estado inicial con DFF_ESTADO_TLUT, los frames con prólogo partidos
 * como dffview --entero, dff_repro_frame_entero para los demás; gxgl con la configuración de gxgl_render de T9.10c: 640×528, paleta pequeña 8, memo 2,
 * SIN copias del EFB ni XFB salvo «copias=1»): gxpaq (sin el hash de gxdec, como en la Vita) + gxtex (el modo de la Vita: suma en lote) + gxgl_frame
 * sobre vitaGL con el CG de gxsomb; luego vglSwapBuffers (cierra la escena de GXM y avanza el frame de vitaGL: sus pools circulares y su recolector)
 * y glFinish (sceGxmFinish: espera a la GPU). Si el frame se pide (lote=), gxgl_leer de los 640×480 lógicos (el mismo rect y el mismo orden que
 * gxgl_render --png: filas en el orden del EFB, RGBA) a <dir>/res/<id>_fNNNN.efb: cabecera de 16 bytes «SC4E», u32 ancho, u32 alto, u32 0 (RGBA8) y
 * ancho·alto·4 bytes (acordado con B, build/t913b2/AVISOS.md 18:14-18:15).
 *
 * escenarios.txt: «<id> <iso> 0 R [opciones]» (la ISO no se usa; frames = cuántos del .dff, 0 = todos). Lee <dir>/dff/<id>.dff. Opciones:
 *   lote=L        frames que se leen (sintaxis de dffview/gxgl_render: «0,15,30», «0-59/5»; sin lote, ninguno)
 *   quitar=1      los dibujos de <dir>/q/<id>.quitar («frame<TAB>dibujo», n.º de gxdec, o «id<TAB>frame<TAB>dibujo») no se pintan (gxgl_quitar), como
 *                 gxgl_render --quitar-dibujos (los de clase C de T9.10c)
 *   ids=1         además, un 2.º GxGl con la salida = n.º de dibujo + 1 (gxgl_render --ids) y <id>_fNNNN_ids.efb de los frames del lote
 *   vueltas=N     recorre el .dff N veces con el MISMO GxGl (cachés de DL, texturas y programas vivas: la 2.ª ya no compila); se lee en la última
 *   gxp=0         sin la caché GXP de disco (<dir>/gxp/, por defecto encendida: la 2.ª ejecución del pase no compila)
 *   copias=1      las copias del EFB y la del XFB (cfg.copias = cfg.xfb = 1; su sombreador es GLSL: lo traduce vitaGL)
 *   fin=0         sin glFinish por frame (entonces us_fin = 0). swap=0 se RECHAZA (colgó la PSTV: vitaGL solo libera sus búferes al presentar)
 *   geom=0        sin la autoprueba de geometría (autoprueba_geom)
 *   modo=M        gxgl en la Vita (gxgl_vita_modo; 1 por defecto): 1 = vértices/matrices/índices en VBO/IBO, 2 = paleta de cada lote en su sitio, 3 = las dos
 *   volcar=N      los N primeros lotes a la .traza.txt (atributos, índices, vértices y uniformes: gxgl.h, gxgl_volcar_lotes)
 *   bc1=M         RKO (05/12/26 09:38) — T9.13b-2a2 (A): BC1 como RGBA8 (gxgl_vita_bc1: 1 NPOT, 2 con mips, 4 todas); trtex=1 una línea de traza por textura;
 *                 texprueba=K la autoprueba de texturas BC1 (autoprueba_tex; 99 = todas) y fin del pase
 *   traza=N       <base>.traza.txt (sincronizada línea a línea): 1 = los pasos de arranque, compilaciones y lecturas; 2 (por defecto) = además una
 *                 línea por frame con la memoria libre; 0 = sin traza
 *   RKO (05/12/26 21:10) — T9.13b-2b (A): la MEDIDA de ss=1 frente a ss=2 (A1, build/t913b2b/REGLAS.md):
 *   carga=1       a la vez, el generador de carga de 13b-1 (banco_gx.c: un hilo «scon4-carga» que copia 2 × 4 MiB con memcpy sin parar) en el núcleo
 *                 cn=K (1 por defecto); el resumen da sus MB/s
 *   nr=K          fija el hilo del pase (el que llama a vitaGL) al núcleo K (sceKernelChangeThreadCpuAffinityMask); con carga=1 y sin nr, al 0
 *   hilos=3       el render en su núcleo (cabecera de Tubo, abajo): np=K productor (0), nt=K trabajador de gxcola (1), nr=K render (2), cola_j/cola_l=MS;
 *                 geom=2 la autoprueba de geometría desde otro hilo
 *   vmin=V        se miden (percentiles) las vueltas V..vueltas−1 (por defecto solo la última); así las .dff de 4 frames dan muestras
 *   RKO (06/12/26 10:52) — T9.13c (A): H3, LAS COPIAS Y LA PRESENTACIÓN EN EL APARATO (build/t913c/REGLAS.md):
 *   ss=K          ahora es cfg.ss de gxgl (gxgl.h, GXGL_SS): 1 por defecto, 2; 3-4 solo si caben en la VRAM (si no, 1 y el porqué en el .gl.txt). gxgl lee ya
 *                 la muestra (K/2, K/2) de cada bloque (el banco no diezma) y hace las copias y el XFB a 1×
 *   pres=169|43   EFB FÍSICO a 960×544 (16:9 de la pantalla: gxestado_ancho + cfg.ancho169, como gxgl_render --escala 1.1333 --aspecto 960:544) o a 725×544
 *                 (4:3), ×ss por dentro; el XFB siempre (cfg.xfb = 1) y gxgl_presentar a 960×544 (NEAREST) EN CADA FRAME antes del swap (us_pres); en los
 *                 frames del lote, <id>_fNNNN_p169.efb / _p43.efb = la pantalla de 960×544 entera (con las barras del 4:3), en vez del .efb (efb=1: también
 *                 el EFB físico como <id>_fNNNN_e169.efb / _e43.efb)
 *   prepcop=0     sin preparar los programas de copia/presentación antes de los frames (por defecto, con copias=1 o pres, gxgl_vita_preparar_copias:
 *                 los de la caché GXP o compilados ahí, nunca en un frame); prepcop=2: todos los formatos
 *   sindib=1      (hilos=3) tras meter cada frame, un frame LÓGICO SIN DIBUJO: gxcola_reserva (contrato (1): junta ella, la c1 del frame siguiente ya
 *                 no ve nada pendiente) + cola_l ms de «lógica»; el .gl.txt da gxcola.st.reservas
 *   doble=1       (con quitar=1) DOS LECTURAS en un pase: vueltas = 2 (al menos); la vuelta 0 con los dibujos quitados y se lee como siempre (<id>_fNNNN.efb,
 *                 = la (i) de la puerta, como 2b) y la 1 SIN quitar nada y se lee a <id>_fNNNN_c.efb (= la (ii), con copias); mismo GxGl (cachés vivas)
 *                 salvo las copias del EFB: gxgl_copias_olvidar entre las dos (si no, el 1.er frame de la 1 lee una copia del último de la 0: en el PC,
 *                 sg4_modo_1p_score daba hasta 0,33 % de píxeles distintos de una pasada nueva; con el olvido, 0)
 *   vcop=1        (con copias=1; diagnóstico) los destinos de las copias de los frames leídos: <id>_fNNNN<suf>[_c]_cKK.efb (RGBA8 tal cual)
 *   suf=S         sufijo del .efb: <id>_fNNNN<S>.efb (p. ej. suf=_c en las líneas con copias y quitar=0); con pres, <id>_fNNNN<S>_p169.efb / _e169
 *                 (RKO (06/12/26 11:12) — T9.13c (A): con doble=1, la vuelta 0 = <id>_fNNNN<S>.efb y la 1 = <id>_fNNNN<S>_c.efb)
 *   forzar=N      gxgl_partido_forzar_mem = N: el N-ésimo gxgl_frame_cpu hace como si gxpaq diera −100 (la foto, la caché de DL fuera y el frame repetido:
 *                 tiene que leer lo mismo que sin forzar); el resumen da mem_cortes / recuperados / perdidos (también los −100 de verdad)
 *                 Además, por frame: vram_kib (pool VRAM de vitaGL libre tras el glFinish) y monton_kib (montón de newlib en uso, mallinfo), fuera
 *                 de los tiempos, y en el resumen sus mín/máx de las vueltas medidas.
 * Salida: <base>.gl.tsv (una fila por vuelta y frame) y <base>.gl.txt (el resumen); banco.c escribe <base>.resumen.txt y <base>.log (stderr).
 * Columnas (µs; plat_us = sceKernelGetProcessTimeWide):
 *   us_frame  gxgl_frame entero (CPU): borrado + gxpaq_frame con los ganchos + el bucle de GL
 *   us_paq    gxpaq_frame con los ganchos (st.ns_paq): recorrer la FIFO, lotes, vértices; dentro, us_lotes (los ganchos de gxgl: TEV, uniformes y
 *             texturas) y dentro de este us_tex (gxtex_mapa; más gxtex_cache_validar, que va justo antes de gxpaq_frame)
 *   us_gl     el bucle de GL (st.ns_dibujo): ENVIAR (estado, uniformes, glDrawElements de vitaGL con arrays del cliente); dentro, us_prog (programas
 *             nuevos: compilar en la consola o leer la caché GXP): us_gl_neto = us_gl − us_prog
 *   us_swap   vglSwapBuffers;  us_fin  glFinish tras él (lo que la GPU aún tenía: no es su tiempo total, que se solapa con el envío)
 *   us_pared  el frame entero de reloj (prólogo, gxgl_frame, swap y glFinish; sin la lectura). Ojo: vitaGL cierra la escena de GXM en el swap, así
 *             que la GPU empieza a pintar ahí y us_fin ≈ su tiempo entero de pintar el frame
 *   us_leer   gxgl_leer (glReadPixels de vitaGL + dar la vuelta a las filas) y us_escr escribir el .efb (solo en los frames del lote)
 *   n_comp    compilaciones de verdad (envoltorio de shark_compile_shader_extended) en el frame, us_comp su tiempo; prog_nuevos, de_cache
 * Antes de los frames, una AUTOPRUEBA DE ORIENTACIÓN: borra el EFB a negro y el cuadrante de arriba a la izquierda (en GL: x < ancho/2, y ≥ alto/2) a
 * rojo con glScissor + glClear y lo lee con gxgl_leer: el texel (0, 0) tiene que salir rojo y (0, alto−1) y (ancho−1, 0) negros (si no, vitaGL lee o
 * pinta las filas al revés que Mesa y la imagen no se puede comparar tal cual): «orientación: BIEN / MAL …» en el .gl.txt.
 * Memoria: el .dff al montón de newlib (96 MiB en el banco con vitaGL; banco.c) + la RAM del reproductor; vitaGL se queda el resto de la memoria de usuario menos 12 MiB
 * (banco_gl_iniciar) y todo el CDRAM; el resumen da sus pools libres. */
#if defined(__vita__) /* RKO (04/12/26 22:23) — T9.13b-2a (A): solo la Vita (check.sh/protoxtu lo compila con el gcc del PC) */
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <malloc.h> /* RKO (05/12/26 20:42) — T9.13b-2a2 (A): mallinfo (el montón de newlib en la traza) */
#include <psp2/kernel/processmgr.h>
#include <psp2/io/fcntl.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h> /* RKO (05/12/26 21:10) — T9.13b-2b (A): sceKernelChangeThreadCpuAffinityMask, sceKernelDelayThread */
#include <vitaGL.h>
#include <vitashark.h>

#include "banco_ext.h"
#include "dff.h"
#include "gxdec.h"
#include "gxestado.h"
#include "gxcola.h" /* RKO (05/12/26 21:20) — T9.13b-2b (A): hilos=3 */
#include "gxgl.h"
#include "plataforma.h"

/* ---------------------------------------------------------------- vitaGL, una vez por proceso (también lo usa el pase S de B) */
unsigned banco_gl_compilaciones;
uint64_t banco_gl_compila_us;
/* la presentación de arranque de vitaGL (un hilo con otro contexto de GXM hasta el primer cambio de escena), fuera: -Wl,--wrap=invoke_splashscreen (como T9.2) */
void __wrap_invoke_splashscreen(void);
void __wrap_invoke_splashscreen(void) {}
/* cuántas compilaciones de verdad hace libshacccg (vitaGL → vitaShaRK): -Wl,--wrap=shark_compile_shader_extended (como glbanco.c de T9.2) */
SceGxmProgram* __real_shark_compile_shader_extended(const char* src, uint32_t* size, shark_type type, shark_opt opt, int32_t fm, int32_t fp, int32_t fi);
SceGxmProgram* __wrap_shark_compile_shader_extended(const char* src, uint32_t* size, shark_type type, shark_opt opt, int32_t fm, int32_t fp, int32_t fi);
SceGxmProgram* __wrap_shark_compile_shader_extended(const char* src, uint32_t* size, shark_type type, shark_opt opt, int32_t fm, int32_t fp, int32_t fi) {
    const uint64_t t0 = plat_us();
    SceGxmProgram* r = __real_shark_compile_shader_extended(src, size, type, opt, fm, fp, fi);
    banco_gl_compila_us += plat_us() - t0;
    banco_gl_compilaciones++;
    return r;
}
static int g_iniciado;
static uint64_t g_init_us;
int banco_gl_msaa; /* RKO (08/12/26 15:58) — T9.16a (A): banco_ext.h (0 = SCE_GXM_MULTISAMPLE_NONE, como siempre) */
int banco_gl_iniciar(void (*pant)(const char* fmt, ...)) {
    uint64_t t0;
    if (g_iniciado) return 0;
    t0 = plat_us();
    /* 0 de pool «legacy» (sin modo inmediato), 960×544, deja 12 MiB de RAM de usuario al resto del proceso (como glbanco.c), sin MSAA */
    /* RKO (04/12/26 22:22) — T9.13b-2a (A): el pool circular de 32 a 16 MiB (el montón de newlib sube de 96 a 112 MiB por las .dff grandes: banco.c) */
    vglSetCircularPoolSize(16u * 1024u * 1024u);
    vglInitExtended(0, 960, 544, 12 * 1024 * 1024, banco_gl_msaa == 2 ? SCE_GXM_MULTISAMPLE_4X : banco_gl_msaa == 1 ? SCE_GXM_MULTISAMPLE_2X : SCE_GXM_MULTISAMPLE_NONE); /* T9.16a (A): banco_gl_msaa */
    g_init_us = plat_us() - t0;
    /* el compilador de la consola SIN fastmath, fastprecision ni fastint (el TEV es aritmética entera exacta en f32: docs/f9/sombreadores.md §3) */
    vglSetupRuntimeShaderCompiler(SHARK_OPT_DEFAULT, 0, 0, 0);
    vglWaitVblankStart(GL_FALSE);
    g_iniciado = 1;
    if (pant)
        pant("vitaGL: vglInitExtended %.1f ms; pools libres/total KiB: RAM %u/%u VRAM %u/%u SLOW %u/%u BUDGET %u/%u\n", (double)g_init_us / 1000.0,
             (unsigned)(vglMemFree(VGL_MEM_RAM) / 1024u), (unsigned)(vglMemTotal(VGL_MEM_RAM) / 1024u), (unsigned)(vglMemFree(VGL_MEM_VRAM) / 1024u),
             (unsigned)(vglMemTotal(VGL_MEM_VRAM) / 1024u), (unsigned)(vglMemFree(VGL_MEM_SLOW) / 1024u), (unsigned)(vglMemTotal(VGL_MEM_SLOW) / 1024u),
             (unsigned)(vglMemFree(VGL_MEM_BUDGET) / 1024u), (unsigned)(vglMemTotal(VGL_MEM_BUDGET) / 1024u));
    return 0;
}

/* ---------------------------------------------------------------- RKO (04/12/26 18:39) — T9.13b-2a (A): la TRAZA (<base>.traza.txt): una línea antes de
 * cada paso con riesgo, escrita con sceIoWrite y sincronizada (sceIoSyncByFd) antes de seguir: si la consola se cuelga (la entrega 1 la colgó en la
 * 2.ª línea), la última línea dice dónde. «traza=0» la apaga; «traza=2» además una línea por frame (fuera de las medidas) */
extern unsigned int _newlib_heap_size_user; /* banco.c */
static SceUID g_traza = -1;
static void traza(const char* fmt, ...) {
    char b[512];
    va_list ap;
    int n;
    if (g_traza < 0) return;
    n = snprintf(b, sizeof b, "%.3f ", (double)plat_us() / 1e6);
    va_start(ap, fmt);
    n += vsnprintf(b + n, sizeof b - (size_t)n, fmt, ap);
    va_end(ap);
    if (n > (int)sizeof b - 2) n = (int)sizeof b - 2;
    b[n++] = '\n';
    sceIoWrite(g_traza, b, (SceSize)n);
    sceIoSyncByFd(g_traza, 0);
}
static void traza_gxgl(const char* txt) { traza("%s", txt); }

/* ---------------------------------------------------------------- opciones */
static int opcion(const char* arg, const char* clave, char* val, size_t n) {
    const size_t lc = strlen(clave);
    const char* a = arg;
    while (*a) {
        while (*a == ' ' || *a == '\t') a++;
        if (!strncmp(a, clave, lc) && a[lc] == '=') {
            size_t k = 0;
            a += lc + 1;
            while (*a && *a != ' ' && *a != '\t' && k + 1 < n) val[k++] = *a++;
            val[k] = 0;
            return 1;
        }
        while (*a && *a != ' ' && *a != '\t') a++;
    }
    return 0;
}
static int opcion_i(const char* arg, const char* clave, int def) {
    char v[32];
    return opcion(arg, clave, v, sizeof v) ? atoi(v) : def;
}
static void lote_leer(const char* s, uint8_t* m, uint32_t n) { /* la sintaxis de dffview --lote */
    while (*s) {
        char* e;
        long a = strtol(s, &e, 10), b, k = 1;
        if (e == s) break;
        s = e, b = a;
        if (*s == '-') b = strtol(s + 1, &e, 10), s = e;
        if (*s == '/') k = strtol(s + 1, &e, 10), s = e;
        if (k < 1) k = 1;
        for (; a <= b; a += k)
            if (a >= 0 && (uint32_t)a < n) m[a] = 1;
        if (*s == ',') s++;
        else if (*s) break;
    }
}

/* ---------------------------------------------------------------- quitar (frame, dibujo) */
typedef struct Q { uint32_t frame, dib; } Q;
static Q* g_q;
static uint32_t g_nq;
static int cmp_q(const void* a, const void* b) {
    const Q *x = (const Q*)a, *y = (const Q*)b;
    if (x->frame != y->frame) return x->frame < y->frame ? -1 : 1;
    return x->dib < y->dib ? -1 : x->dib > y->dib;
}
static int quitar_leer(const char* ruta, const char* id) {
    FILE* f = fopen(ruta, "r");
    char l[512];
    uint32_t cap = 0;
    g_nq = 0;
    if (f == NULL) return -1;
    while (fgets(l, sizeof l, f)) {
        char* c[3];
        int n = 0;
        char* t = strtok(l, "\t\r\n");
        if (!t || t[0] == '#') continue;
        while (t && n < 3) c[n++] = t, t = strtok(NULL, "\t\r\n");
        if (g_nq == cap) {
            Q* nb = (Q*)realloc(g_q, (cap = cap ? 2u * cap : 1024u) * sizeof *g_q);
            if (nb == NULL) break;
            g_q = nb;
        }
        if (n == 3) {
            if (strcmp(c[0], id) != 0) continue;
            g_q[g_nq].frame = (uint32_t)atol(c[1]), g_q[g_nq].dib = (uint32_t)atol(c[2]);
        } else if (n == 2) {
            g_q[g_nq].frame = (uint32_t)atol(c[0]), g_q[g_nq].dib = (uint32_t)atol(c[1]);
        } else {
            continue;
        }
        g_nq++;
    }
    fclose(f);
    qsort(g_q, g_nq, sizeof *g_q, cmp_q);
    return (int)g_nq;
}
static uint32_t* g_ql;
static uint32_t quitar_de(uint32_t frame) { /* la lista ordenada de los dibujos de ese frame (en g_ql) */
    uint32_t i, n = 0;
    for (i = 0; i < g_nq; i++)
        if (g_q[i].frame == frame) g_ql[n++] = g_q[i].dib;
    return n;
}

/* ---------------------------------------------------------------- los cortes de un prólogo (como prologo_visitar de gxgl_render.c y dffview.cpp) */
typedef struct Cortes { uint32_t n, pos[512]; } Cortes;
static int prologo_visitar(void* ud, const GxRegFile* r, const GxCmd* c) {
    Cortes* ct = (Cortes*)ud;
    (void)r;
    if (c->tipo == GXDEC_BP && c->prof == 0 && c->reg == 0x52 && (c->valor & DFF_BP52_PROLOGO) && c->len == 5 && ct->n < 512u) ct->pos[ct->n++] = c->pos;
    return 0;
}

static int efb_escribir(const char* ruta, const uint8_t* rgba, uint32_t w, uint32_t h) {
    FILE* f = fopen(ruta, "wb");
    uint32_t cab[4];
    size_t n;
    if (f == NULL) return -1;
    memcpy(&cab[0], "SC4E", 4), cab[1] = w, cab[2] = h, cab[3] = 0;
    n = fwrite(cab, 1, sizeof cab, f);
    n += fwrite(rgba, 1, (size_t)w * h * 4u, f);
    if (fclose(f) != 0) return -1;
    return n == sizeof cab + (size_t)w * h * 4u ? 0 : -1;
}
/* RKO (06/12/26 11:31) — T9.13c (A): «vcop=1» (diagnóstico de B, AVISOS 11:26): los DESTINOS de las copias de los frames leídos, tal cual (gxgl_copia_leer:
 * RGBA8, fila 0 = la de arriba de la copia) a <dir>/res/<id>_fNNNN<suf>[_c]_cKK.efb (KK = n.º de copia en el frame, como gxgl_render --copias) */
static int g_vc_sel;
static uint32_t g_vc_f, g_vc_n, g_vc_mal;
static const char *g_vc_dir, *g_vc_nombre, *g_vc_suf;
static int g_vc_c; /* doble=1 y vuelta > 0: + «_c» */
static void vcop_cb(void* ud, GxGl* g, const GxGlCopiaInfo* c) {
    static uint8_t* b;
    const uint32_t cap = 1024u * 1024u * 4u;
    uint32_t w = 0, h = 0;
    char r[512];
    (void)ud;
    if (c->fase != 1 || !c->hecha || !g_vc_sel) return;
    if (b == NULL && (b = (uint8_t*)malloc(cap)) == NULL) return;
    snprintf(r, sizeof r, "%s/res/%s_f%04u%s%s_c%02u.efb", g_vc_dir, g_vc_nombre, (unsigned)g_vc_f, g_vc_suf, g_vc_c ? "_c" : "", (unsigned)c->n);
    if (gxgl_copia_leer(g, c->c.pantalla ? GXGL_FIS_XFB : c->c.fis, &w, &h, b, cap) == 0 && efb_escribir(r, b, w, h) == 0) g_vc_n++;
    else g_vc_mal++;
}

/* ---------------------------------------------------------------- medidas */
/* RKO (05/12/26 21:20) — T9.13b-2b (A): + us_subir (gxgl_frame_gl vaciando la cola de texturas: convertir a RGBA8 y glTexImage2D; antes iba dentro de us_paq/us_tex),
 * us_espr (hilos=3: el render esperando el trozo del trabajador) y us_espt (hilos=3: el trabajador esperando el «liberado por el render») */
enum { M_FRAME, M_PAQ, M_LOTES, M_TEX, M_GL, M_PROG, M_GLNETO, M_SWAP, M_FIN, M_LEER, M_ESCR, M_COMP, M_PARED, M_SUBIR, M_ESPR, M_ESPT, M_PRES, M_COPIAS, NM };
static const char* const M_NOM[NM] = {"us_frame", "us_paq", "us_lotes", "us_tex", "us_gl", "us_prog", "us_gl_neto", "us_swap", "us_fin", "us_leer", "us_escr", "us_comp", "us_pared",
                                      "us_subir", "us_espr", "us_espt", "us_pres", "us_copias"}; /* RKO (06/12/26 10:52) — T9.13c (A): + us_pres (gxgl_presentar) y us_copias (CPU de las copias, dentro de us_gl) */
static int cmp_u32(const void* a, const void* b) {
    const uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;
    return x < y ? -1 : x > y;
}
static void percentiles(FILE* f, const char* nom, uint32_t* v, uint32_t n) {
    if (n == 0) return;
    qsort(v, n, sizeof *v, cmp_u32);
    fprintf(f, "  %-11s p50 %8.2f  p95 %8.2f  p99 %8.2f  máx %8.2f ms  (n = %u)\n", nom, v[n / 2] / 1000.0, v[(n * 95u) / 100u] / 1000.0,
            v[(n * 99u) / 100u >= n ? n - 1u : (n * 99u) / 100u] / 1000.0, v[n - 1u] / 1000.0, n);
}

/* autoprueba de orientación (cabecera) */
static int orientacion(GxGl* g, FILE* txt) {
    const uint32_t W = g->cfg.ancho, H = g->cfg.alto;
    uint8_t* b = (uint8_t*)malloc((size_t)W * H * 4u);
    int rc, bien;
    if (b == NULL) return -1;
    glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
    glEnable(GL_SCISSOR_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glScissor(0, 0, (GLsizei)W, (GLsizei)H);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f), glClear(GL_COLOR_BUFFER_BIT);
    glScissor(0, (GLint)(H / 2u), (GLsizei)(W / 2u), (GLsizei)(H - H / 2u));
    glClearColor(1.0f, 0.0f, 0.0f, 1.0f), glClear(GL_COLOR_BUFFER_BIT);
    rc = gxgl_leer(g, W, H, b);
    bien = rc == 0 && b[0] == 255 && b[1] == 0 && b[2] == 0 && b[((size_t)(H - 1u) * W) * 4u] == 0 && b[(size_t)(W - 1u) * 4u] == 0;
    fprintf(txt, "orientación: %s (gxgl_leer %d; (0,0) = %u %u %u %u; (0,%u) = %u %u %u; (%u,0) = %u %u %u; (%u,%u) = %u %u %u)\n", bien ? "BIEN" : "MAL",
            rc, b[0], b[1], b[2], b[3], H - 1u, b[((size_t)(H - 1u) * W) * 4u], b[((size_t)(H - 1u) * W) * 4u + 1u], b[((size_t)(H - 1u) * W) * 4u + 2u],
            W - 1u, b[(size_t)(W - 1u) * 4u], b[(size_t)(W - 1u) * 4u + 1u], b[(size_t)(W - 1u) * 4u + 2u], W - 1u, H - 1u,
            b[((size_t)(H - 1u) * W + W - 1u) * 4u], b[((size_t)(H - 1u) * W + W - 1u) * 4u + 1u], b[((size_t)(H - 1u) * W + W - 1u) * 4u + 2u]);
    free(b);
    return bien ? 0 : 1;
}

/* RKO (04/12/26 20:53) — T9.13b-2a (A): AUTOPRUEBA DE GEOMETRÍA (la entrega 2 sacó la geometría explotada: triángulos de borde a borde, y las 48
 * filas de abajo negras). En un FBO propio de 640×528 (como el de gxgl), un programa CG mínimo de posiciones conocidas, con lo mismo que usa gxgl:
 * atributos de arrays del cliente (pos float3 con paso 16; el índice de matriz en u8 SIN normalizar, con paso 1 y 3), glDrawArrays y glDrawElements
 * u16, y un uniforme vec4[] indexado con int(atributo). Cada caso pinta un cuadrado de un color en un cuadrante; se lee con glReadPixels (filas de GL,
 * abajo = 0). a_m va ANTES que a_pos en el CG y se enlaza a_pos = 0, a_m = 1: si vitaGL no hiciera caso de glBindAttribLocation, sale MAL. Esperado (GL, y hacia arriba): caso 1 rojo arriba-izq., 2 verde arriba-der., 3 azul abajo-izq., 4 blanco abajo-der. */
static const char* const AT_VS =
    "void main(float a_m, float3 a_pos, uniform float4 u_k[4], out float4 o_pos : POSITION) {\n"
    "  int i = int(a_m);\n"
    "  o_pos = float4(a_pos.xy + u_k[i].xy, 0.5, 1.0);\n"
    "}\n";
static const char* const AT_FS = "float4 main(uniform float4 u_c) : COLOR { return u_c; }\n";
static void autoprueba_geom(FILE* txt) {
    enum { W = 640, H = 528 };
    GLuint tex, fbo, vs, fs, pr;
    GLint ok = 0, l_k, l_c;
    uint8_t* b = (uint8_t*)malloc((size_t)W * H * 4u);
    /* pos (float3) + 4 bytes de relleno = 16 B por vértice: un cuadrado en [-0.9,-0.1]² (abajo-izq. en GL); u_k lo mueve */
    /* 8 vértices: 0-3 y 4-7 el mismo cuadrado; el caso 3 usa 4-7 con 6 índices (índice máx. 7 ≥ 6 = count: ¿copia vitaGL los vértices hasta el
     * índice máximo o solo «count»?) */
    static float v16[8][4] = {{-0.9f, -0.9f, 0, 0}, {-0.1f, -0.9f, 0, 0}, {-0.9f, -0.1f, 0, 0}, {-0.1f, -0.1f, 0, 0},
                              {-0.9f, -0.9f, 0, 0}, {-0.1f, -0.9f, 0, 0}, {-0.9f, -0.1f, 0, 0}, {-0.1f, -0.1f, 0, 0}};
    static const uint16_t idx[6] = {0, 1, 2, 2, 1, 3}, idx4[6] = {4, 5, 6, 6, 5, 7};
    static uint8_t m1[8], m3[24];
    static const float k[16] = {0, 1, 0, 0, /* 0: arriba-izq. */ 1, 1, 0, 0, /* 1: arriba-der. */ 0, 0, 0, 0, /* 2: abajo-izq. */ 1, 0, 0, 0 /* 3: abajo-der. */};
    static const float col[4][4] = {{1, 0, 0, 1}, {0, 1, 0, 1}, {0, 0, 1, 1}, {1, 1, 1, 1}};
    static const char* const NOMC[4] = {"rojo arriba-izq. (DrawArrays, a_m=0 u8 paso 1)", "verde arriba-der. (DrawElements u16, a_m=1 u8 paso 1)",
                                        "azul abajo-izq. (DrawElements u16 de los vértices 4-7, a_m=2 u8 paso 3)", "blanco abajo-der. (DrawArrays, a_m=3 u8 paso 3)"};
    int c;
    if (b == NULL) return;
    traza("autoprueba de geometría");
    glGenTextures(1, &tex), glBindTexture(GL_TEXTURE_2D, tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, W, H, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glGenFramebuffers(1, &fbo), glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
    vs = glCreateShader(GL_CG_VERTEX_SHADER_EXT), glShaderSource(vs, 1, &AT_VS, NULL), glCompileShader(vs);
    glGetShaderiv(vs, GL_COMPILE_STATUS, &ok);
    if (!ok) fprintf(txt, "geometría: el VS de la autoprueba no compila\n");
    fs = glCreateShader(GL_CG_FRAGMENT_SHADER_EXT), glShaderSource(fs, 1, &AT_FS, NULL), glCompileShader(fs);
    glGetShaderiv(fs, GL_COMPILE_STATUS, &ok);
    if (!ok) fprintf(txt, "geometría: el FS de la autoprueba no compila\n");
    pr = glCreateProgram(), glAttachShader(pr, vs), glAttachShader(pr, fs);
    glBindAttribLocation(pr, 0, "a_pos"), glBindAttribLocation(pr, 1, "a_m");
    glLinkProgram(pr), glGetProgramiv(pr, GL_LINK_STATUS, &ok);
    if (!ok) fprintf(txt, "geometría: la autoprueba no enlaza\n");
    glUseProgram(pr);
    l_k = glGetUniformLocation(pr, "u_k"), l_c = glGetUniformLocation(pr, "u_c");
    fprintf(txt, "geometría: posiciones de uniforme u_k %d u_c %d; atributos a_pos %d a_m %d\n", l_k, l_c, glGetAttribLocation(pr, "a_pos"),
            glGetAttribLocation(pr, "a_m"));
    glUniform4fv(l_k, 4, k);
    glViewport(0, 0, W, H);
    glDisable(GL_SCISSOR_TEST), glDisable(GL_DEPTH_TEST), glDisable(GL_BLEND), glDisable(GL_CULL_FACE), glDisable(GL_STENCIL_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glClearColor(0, 0, 0, 1), glClear(GL_COLOR_BUFFER_BIT);
    glEnableVertexAttribArray(0), glEnableVertexAttribArray(1);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 16, v16);
    for (c = 0; c < 4; c++) {
        int i;
        glUniform4fv(l_c, 1, col[c]);
        for (i = 0; i < 8; i++) m1[i] = (uint8_t)c, m3[3 * i] = 7, m3[3 * i + 1] = (uint8_t)c, m3[3 * i + 2] = 9;
        if (c < 2) glVertexAttribPointer(1, 1, GL_UNSIGNED_BYTE, GL_FALSE, 1, m1);
        else glVertexAttribPointer(1, 1, GL_UNSIGNED_BYTE, GL_FALSE, 3, m3 + 1);
        if (c == 0 || c == 3) glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        else glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, c == 2 ? idx4 : idx);
    }
    traza("autoprueba de geometría: swap + finish + leer");
    vglSwapBuffers(GL_FALSE), glFinish();
    glReadPixels(0, 0, W, H, GL_RGBA, GL_UNSIGNED_BYTE, b);
    fprintf(txt, "geometría: glGetError 0x%04x; centros de cuadrante (GL, y hacia arriba) R G B:", (unsigned)glGetError());
    {
        static const int px[4][2] = {{W / 4, 3 * H / 4}, {3 * W / 4, 3 * H / 4}, {W / 4, H / 4}, {3 * W / 4, H / 4}};
        int bien = 1;
        size_t i, n = 0;
        for (c = 0; c < 4; c++) {
            const uint8_t* p = b + ((size_t)px[c][1] * W + (size_t)px[c][0]) * 4u;
            const int e = p[0] == (uint8_t)(col[c][0] * 255) && p[1] == (uint8_t)(col[c][1] * 255) && p[2] == (uint8_t)(col[c][2] * 255);
            bien &= e;
            fprintf(txt, " [%s: %u %u %u %s]", NOMC[c], p[0], p[1], p[2], e ? "bien" : "MAL");
        }
        for (i = 0; i < (size_t)W * H; i++) n += (b[4 * i] | b[4 * i + 1] | b[4 * i + 2]) != 0;
        fprintf(txt, "; píxeles pintados %u (esperados ≈ %u) → %s\n", (unsigned)n, (unsigned)(0.64 * W * H), bien ? "BIEN" : "MAL");
    }
    glDisableVertexAttribArray(0), glDisableVertexAttribArray(1);
    glUseProgram(0), glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glDeleteProgram(pr), glDeleteShader(vs), glDeleteShader(fs), glDeleteFramebuffers(1, &fbo), glDeleteTextures(1, &tex);
    free(b);
}

/* RKO (05/12/26 09:38) — T9.13b-2a2 (A): AUTOPRUEBA DE TEXTURAS BC1 («texprueba=K»). Las 5 escenas que tiran la app en el 1.er frame (siempre antes del
 * 1.er programa) suben BC1 que ninguna buena sube (censo del PC con gdb en gxtex.c:528, build/t913b2a2/a/censo): 32×32 de 6 niveles, 32×144 y 96×96
 * (y otras NPOT: 178×64, 158×128, 8×16). Cada firma: glCompressedTexImage2D de todos sus niveles (datos de relleno), un cuadrado que la muestrea,
 * swap y glFinish, con una línea de traza antes de cada paso. K = 99 todas en orden (primero las de control, que suben las escenas buenas); K = i solo la i-ésima */
static const uint16_t TEXP[][3] = {{64, 64, 7}, {56, 56, 1}, {264, 138, 1}, {32, 32, 6}, {32, 144, 1}, {96, 96, 1}, {178, 64, 1}, {158, 128, 1}, {8, 16, 1}};
static const char* const TP_VS = "void main(float2 a_pos, float2 a_uv, out float4 o_pos : POSITION, out float2 o_uv : TEXCOORD0) {\n"
                                 "  o_pos = float4(a_pos, 0.5, 1.0);\n  o_uv = a_uv;\n}\n";
static const char* const TP_FS = "float4 main(float2 v_uv : TEXCOORD0, uniform sampler2D u_t) : COLOR { return tex2D(u_t, v_uv); }\n";
static void autoprueba_tex(FILE* txt, int k) {
    static const float q[16] = {-0.5f, -0.5f, 0, 0, 0.5f, -0.5f, 1, 0, -0.5f, 0.5f, 0, 1, 0.5f, 0.5f, 1, 1};
    static uint8_t datos[64 * 1024];
    const unsigned n = (unsigned)(sizeof TEXP / sizeof TEXP[0]);
    GLuint vs, fs, pr;
    GLint ok = 0;
    unsigned i, j;
    for (j = 0; j < sizeof datos; j++) datos[j] = (uint8_t)(j * 37u + (j >> 7));
    traza("texprueba: compilar el programa");
    vs = glCreateShader(GL_CG_VERTEX_SHADER_EXT), glShaderSource(vs, 1, &TP_VS, NULL), glCompileShader(vs);
    fs = glCreateShader(GL_CG_FRAGMENT_SHADER_EXT), glShaderSource(fs, 1, &TP_FS, NULL), glCompileShader(fs);
    pr = glCreateProgram(), glAttachShader(pr, vs), glAttachShader(pr, fs);
    glBindAttribLocation(pr, 0, "a_pos"), glBindAttribLocation(pr, 1, "a_uv");
    glLinkProgram(pr), glGetProgramiv(pr, GL_LINK_STATUS, &ok);
    fprintf(txt, "texprueba: programa %s\n", ok ? "enlazado" : "NO ENLAZA");
    fflush(txt);
    if (!ok) return;
    glUseProgram(pr);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, 960, 544);
    glDisable(GL_SCISSOR_TEST), glDisable(GL_DEPTH_TEST), glDisable(GL_BLEND), glDisable(GL_CULL_FACE);
    glEnableVertexAttribArray(0), glEnableVertexAttribArray(1);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 16, q), glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 16, q + 2);
    for (i = 0; i < n; i++) {
        const unsigned w = TEXP[i][0], h = TEXP[i][1], niv = TEXP[i][2];
        GLuint t;
        unsigned l;
        if (k != 99 && (unsigned)k != i + 1u) continue;
        traza("texprueba %u: BC1 %ux%u con %u niveles: subir", i + 1u, w, h, niv);
        glGenTextures(1, &t), glActiveTexture(GL_TEXTURE0), glBindTexture(GL_TEXTURE_2D, t);
        for (l = 0; l < niv; l++) {
            const unsigned wl = w >> l ? w >> l : 1u, hl = h >> l ? h >> l : 1u, by = ((wl + 3u) / 4u) * ((hl + 3u) / 4u) * 8u;
            traza("texprueba %u: nivel %u %ux%u %u bytes", i + 1u, l, wl, hl, by);
            glCompressedTexImage2D(GL_TEXTURE_2D, (GLint)l, GL_COMPRESSED_RGBA_S3TC_DXT1_EXT, (GLsizei)wl, (GLsizei)hl, 0, (GLsizei)by, datos);
        }
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, niv > 1 ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        fprintf(txt, "texprueba %u: BC1 %ux%u con %u niveles: glGetError 0x%04X tras subir", i + 1u, w, h, niv, (unsigned)glGetError());
        fflush(txt);
        traza("texprueba %u: dibujar, swap y glFinish", i + 1u);
        glClearColor(0, 0, 0, 1), glClear(GL_COLOR_BUFFER_BIT);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        vglSwapBuffers(GL_FALSE), glFinish();
        fprintf(txt, "; dibujada: glGetError 0x%04X → BIEN (no se cae)\n", (unsigned)glGetError());
        fflush(txt);
        traza("texprueba %u: bien", i + 1u);
        glDeleteTextures(1, &t);
    }
    glDisableVertexAttribArray(0), glDisableVertexAttribArray(1);
    glUseProgram(0);
    glDeleteProgram(pr), glDeleteShader(vs), glDeleteShader(fs);
}

/* RKO (05/12/26 21:10) — T9.13b-2b (A): EL GENERADOR DE CARGA de 13b-1 (como bg_carga_bucle de banco_gx.c: 2 × 4 MiB copiados con memcpy sin parar, el peor caso
 * de tráfico en el bus) en su hilo «scon4-carga» (plat_hilo_crear: trampolín por hilo) fijado a un núcleo */
static volatile int g_carga_parar;
static volatile uint64_t g_carga_bytes;
static volatile int g_carga_viva; /* RKO (05/12/26 22:19) — T9.13b-2b (A, R B6): el hilo de carga ha llegado a correr */
static int carga_hilo(void* p) {
    const size_t n = 4u << 20;
    uint8_t *a = (uint8_t*)malloc(n), *b = (uint8_t*)malloc(n);
    uint64_t hecho = 0;
    (void)p;
    g_carga_viva = 1; /* RKO (05/12/26 22:19) — T9.13b-2b (A, R B6) */
    if (a && b) {
        memset(a, 0x5A, n), memset(b, 0xA5, n);
        while (!g_carga_parar) {
            memcpy(b, a, n);
            memcpy(a, b, n);
            hecho += 2u * (uint64_t)n;
            g_carga_bytes = hecho;
        }
    }
    free(a), free(b);
    return 0;
}
/* RKO (05/12/26 21:55) — T9.13b-2b (A): prioridad (0 = la de serie). La entrega 2 (línea 4, hilos=3 carga=1) se quedó parada en «en marcha»: carga y productor
 * en el mismo núcleo con la MISMA prioridad, y el planificador de la Vita no reparte el tiempo entre iguales (sin turnos: el que corre sigue mientras
 * no se bloquee) → el memcpy sin fin dejaba al productor sin núcleo. Ahora: la carga a un núcleo libre (el 3 si CapUnlocker lo da) o, compartiendo, con
 * la prioridad más baja de usuario (191) */
static int carga_empezar(int nucleo, int prioridad) {
    int h;
    g_carga_parar = 0, g_carga_bytes = 0, g_carga_viva = 0;
    h = plat_hilo_crear("scon4-carga", carga_hilo, NULL, 0x10000, 1u << nucleo, prioridad);
    if (h >= 0) sceKernelDelayThread(200000); /* que la carga esté en marcha antes de medir (como banco_gx.c) */
    if (h >= 0 && !g_carga_viva) { /* RKO (05/12/26 22:19) — T9.13b-2b (A, R B6): creado pero sin correr (p. ej. el núcleo 3 sin CapUnlocker): fuera, y como si no se pudiera */
        g_carga_parar = 1;
        sceKernelChangeThreadCpuAffinityMask(h, 0x10000); /* que corra en el núcleo 0, vea «parar» y acabe (la API de usuario no deja matarlo) */
        if (plat_hilo_esperar(h, NULL, 3000000) == 1) return (int)0x805C4001; /* sigue sin correr: se queda (la línea sigue sin carga) */
        return (int)0x805C4000; /* negativo: «creado pero no corría» */
    }
    return h;
}
static void carga_parar(int h) {
    g_carga_parar = 1;
    if (plat_hilo_esperar(h, NULL, 3000000) == 1) { /* R B6: no esperar para siempre: al núcleo 0 y otra espera corta; si ni así, se abandona */
        sceKernelChangeThreadCpuAffinityMask(h, 0x10000);
        plat_hilo_esperar(h, NULL, 3000000);
    }
}

/* RKO (05/12/26 21:20) — T9.13b-2b (A): «hilos=3», EL RENDER EN SU NÚCLEO (A2, build/t913b2b/REGLAS.md; contratos pendientes de gxcola.h). Tres hilos en tres núcleos:
 *   el PRODUCTOR «scon4-prod» (núcleo np=K, 0 por defecto) hace de juego: pone la RAM de cada trozo (dff_repro_*) y lo mete en gxcola; antes de
 *     escribir la RAM, SIEMPRE gxcola_juntar (la barrera c1; en los frames sin dibujo también: es la «barrera de reserva», contrato 1, que aquí sale
 *     sola porque el productor junta antes de CADA escritura). Opcional: cola_j=MS de «juego» entre meter y juntar y cola_l=MS tras juntar (memcpy de
 *     256 KiB, como el pase G de 13b-1). La FIFO de cada frame se copia a uno de DOS búferes ANTES de juntar el frame anterior (contrato 3: el juego
 *     escribe la N+1 mientras el trabajador lee la N);
 *   el TRABAJADOR de gxcola («scon4-gxcola», núcleo nt=K, 1 por defecto): espera el «liberado por el render» del trozo anterior (contrato 2: el
 *     render ya no lee arenas, lotes, sucesos ni la caché de texturas), hace gxgl_frame_cpu (gxpaq + gxtex, SIN GL: gxgl.h), deja sus cuentas en un
 *     hueco y avisa al render;
 *   el RENDER = este hilo («scon4-juego», donde vive el contexto de vitaGL desde vglInitExtended; núcleo nr=K, 2 por defecto): espera el trozo,
 *     gxgl_frame_gl (sube las texturas de la cola, borra el EFB, el bucle de GL), copia g->st, LIBERA (semáforo) y, si es el último trozo del frame,
 *     vglSwapBuffers + glFinish (+ la lectura del lote), a la vez que el trabajador ya hace el trozo siguiente.
 * Orden de memoria: gxcola (seq_cst) entre productor y trabajador; los semáforos del núcleo (s_paq, s_lib) entre trabajador y render (lo escrito antes
 * de Signal se ve tras el Wait). Los cortes de un prólogo los saca el productor tras juntar con la copia del GxDec que deja el trabajador al acabar
 * cada trozo (la de la serie: es.dec al empezar el frame). Medidas por frame (último trozo): us_paq/us_lotes/us_tex del trabajador, us_gl/us_prog/us_subir
 * del render, us_frame = CPU de los dos (trabajador + gxgl_frame_gl), us_pared = PERIODO (del final del frame anterior al final de este en el render:
 * el coste por frame con la tubería llena), us_espr (el render esperando al trabajador), us_espt (el trabajador esperando el «liberado»); la espera
 * del productor en la barrera, aparte (resumen). */
typedef struct Pieza { uint32_t v, f, ini, len; uint8_t ult, mide, leer; } Pieza;
typedef struct Hueco { Pieza pz; int rc; uint32_t us_cpu, us_tex, us_espt; } Hueco;
typedef struct Tubo {
    const BancoCtx* ctx;
    Dff* d;
    DffRepro* rp;
    GxGl* g;
    uint32_t nf, vmin, vueltas, cola_j, cola_l;
    int np, nt;
    uint8_t* fifo[2];
    GxCola cola;
    SceUID s_paq, s_lib;
    Hueco hueco[2];
    Pieza pz[2];
    GxDec dec;          /* el GxDec al acabar el último trozo (lo escribe el trabajador; lo lee el productor tras juntar) */
    uint32_t n_hechos;  /* atómica: trozos hechos por el trabajador */
    uint32_t lat_prod, lat_trab_ini; /* RKO (05/12/26 21:55) — T9.13b-2b (A): LATIDOS (atómicas): trozos metidos por el productor, trozos empezados por el trabajador */
    int fin, err;       /* atómicas */
    char msg[200];
    uint32_t *barr, n_barr, cap_barr; /* µs del productor en cada barrera */
    uint8_t* juego;     /* 256 KiB para cola_j / cola_l */
    uint32_t fpscr, fpscr_prod; /* RKO (05/12/26 21:23) — T9.13b-2b (A): el FPSCR del render, que el productor copia al nacer (y gxcola lo pasa al trabajador) */
    uint64_t juego_bytes;
    uint32_t err_resv;  /* RKO (06/12/26 10:52) — T9.13c (A): veces que la reserva encontró algo pendiente tras la c1 (tiene que ser 0) */
    uint64_t us_resv;   /* RKO (06/12/26 10:52) — T9.13c (A): µs en gxcola_reserva al empezar cada frame lógico (con dibujo y sin él) */
    float k169;         /* RKO (06/12/26 10:52) — T9.13c (A): 16:9 (pres=169): gxestado_ancho antes de cada trozo, en el trabajador (el dueño de es) */
    int sindib;         /* RKO (06/12/26 10:52) — T9.13c (A): frames lógicos sin dibujo (contrato (1)) */
    int doble;          /* RKO (06/12/26 11:00) — T9.13c (A): «doble=1»: se lee también la vuelta 0 (cabecera) */
} Tubo;
static void t3_jugar(Tubo* T, uint32_t ms) { /* como bg_cola_jugar del pase G: memcpy de 256 KiB hasta que pasen ms */
    const uint64_t t0 = plat_us();
    if (ms == 0 || T->juego == NULL) return;
    while (plat_us() - t0 < (uint64_t)ms * 1000u) memcpy(T->juego + 128u * 1024u, T->juego, 128u * 1024u), memcpy(T->juego, T->juego + 128u * 1024u, 128u * 1024u), T->juego_bytes += 256u * 1024u;
}
static int t3_trabajo(void* ud, const GxColaFrame* f) {
    Tubo* T = (Tubo*)ud;
    Hueco* h = &T->hueco[f->n & 1u];
    const uint64_t t0 = plat_us();
    uint64_t t1, tex0;
    int rc;
    while (sceKernelWaitSema(T->s_lib, 1, NULL) < 0) {} /* el «liberado por el render» del trozo anterior (contrato 2) */
    __atomic_add_fetch(&T->lat_trab_ini, 1u, __ATOMIC_SEQ_CST);
    t1 = plat_us();
    tex0 = gxgl_vita.ns_tex;
    if (T->k169 > 0.0f) gxestado_ancho(T->g->es, 1, T->k169), gxestado_marcador(T->g->es, 0); /* RKO (06/12/26 10:52) — T9.13c (A): como gxgl_render --aspecto, antes de cada frame */
    rc = gxgl_frame_cpu(T->g, f->fifo, f->len, &T->rp->mem);
    h->pz = *(const Pieza*)f->extra, h->rc = rc;
    h->us_espt = (uint32_t)(t1 - t0), h->us_cpu = (uint32_t)(plat_us() - t1), h->us_tex = (uint32_t)((gxgl_vita.ns_tex - tex0) / 1000u);
    T->dec = T->g->es->dec; /* para los cortes del frame siguiente (el productor, tras juntar) */
    __atomic_add_fetch(&T->n_hechos, 1u, __ATOMIC_SEQ_CST);
    sceKernelSignalSema(T->s_paq, 1);
    return rc;
}
static void t3_barrera(Tubo* T) {
    const uint64_t t0 = plat_us();
    gxcola_juntar(&T->cola);
    if (T->n_barr == T->cap_barr) {
        const uint32_t n = T->cap_barr ? 2u * T->cap_barr : 1024u;
        uint32_t* nb = (uint32_t*)realloc(T->barr, n * sizeof *nb);
        if (nb == NULL) return;
        T->barr = nb, T->cap_barr = n;
    }
    T->barr[T->n_barr++] = (uint32_t)(plat_us() - t0);
}
static void t3_meter(Tubo* T, uint32_t* k, const uint8_t* buf, const Pieza* pz) {
    GxColaFrame cf;
    T->pz[*k & 1u] = *pz;
    cf.n = *k, cf.fifo = buf + pz->ini, cf.len = pz->len, cf.extra = &T->pz[*k & 1u];
    gxcola_meter(&T->cola, &cf);
    __atomic_add_fetch(&T->lat_prod, 1u, __ATOMIC_SEQ_CST);
    (*k)++;
}
static int t3_productor(void* p) {
    Tubo* T = (Tubo*)p;
    GxColaCfg cc;
    uint32_t v, f, k = 0, nfr = 0;
    static GxDec tmp;
    __asm__ volatile("vmsr fpscr, %0" : : "r"(T->fpscr)); /* RKO (05/12/26 21:23) — T9.13b-2b (A): la coma flotante de la serie (gxcola.h: el trabajador hereda la del productor) */
    __asm__ volatile("vmrs %0, fpscr" : "=r"(T->fpscr_prod));
    memset(&cc, 0, sizeof cc);
    cc.trabajo = t3_trabajo, cc.ud = T, cc.nucleo = T->nt, cc.pila = 1u << 20, cc.reloj = plat_us;
    if (gxcola_iniciar(&T->cola, &cc) != 0) {
        snprintf(T->msg, sizeof T->msg, "gxcola_iniciar no pudo (núcleo %d)", T->nt);
        __atomic_store_n(&T->err, 1, __ATOMIC_SEQ_CST);
        __atomic_store_n(&T->fin, 1, __ATOMIC_SEQ_CST);
        sceKernelSignalSema(T->s_paq, 1);
        return 1;
    }
    for (v = 0; v < T->vueltas && !__atomic_load_n(&T->err, __ATOMIC_SEQ_CST); v++)
        for (f = 0; f < T->nf && !__atomic_load_n(&T->err, __ATOMIC_SEQ_CST); f++) {
            const uint32_t tam = T->d->frames[f].fifo_tam;
            uint8_t* buf = T->fifo[nfr & 1u];
            Pieza pz;
            Cortes ct;
            T->ctx->despierta();
            memcpy(buf, T->d->frames[f].fifo, tam); /* contrato 3: la FIFO del frame en el otro búfer, ANTES de juntar el anterior */
            t3_jugar(T, T->cola_j);
            t3_barrera(T); /* la barrera c1 (y la de reserva): nada de RAM antes */
            { /* RKO (06/12/26 10:52) — T9.13c (A): el EMPIEZO DEL FRAME LÓGICO: la barrera de reserva (contrato (1), gxcola.h); tras la c1 no hay nada pendiente: vuelve en el acto */
                const uint64_t tr = plat_us();
                if (gxcola_pendiente(&T->cola)) T->err_resv++;
                gxcola_reserva(&T->cola);
                T->us_resv += plat_us() - tr;
            }
            t3_jugar(T, T->cola_l);
            if (v > 0 && f == 0) { /* otra vuelta: el reproductor desde el principio (como la serie) */
                dff_repro_cerrar(T->rp);
                if (dff_repro_iniciar(T->rp, T->d, 1) != DFF_OK) {
                    snprintf(T->msg, sizeof T->msg, "dff_repro_iniciar (vuelta %u)", v);
                    __atomic_store_n(&T->err, 1, __ATOMIC_SEQ_CST);
                    break;
                }
            }
            memset(&pz, 0, sizeof pz);
            pz.v = v, pz.f = f, pz.mide = v >= T->vmin, pz.leer = v + 1u == T->vueltas || (T->doble && v == 0u);
            ct.n = 0;
            tmp = T->dec;
            gxdec_run(&tmp, buf, tam, prologo_visitar, &ct);
            if (ct.n) { /* un frame con prólogo: un trozo por frame del juego, con su RAM (como la serie) */
                const int ta = T->rp->texturas_antes;
                uint32_t ini = 0, q;
                T->rp->texturas_antes = 0;
                dff_repro_frame(T->rp, f);
                for (q = 0; q < ct.n; q++) {
                    if (q > 0) t3_barrera(T);
                    dff_repro_hasta(T->rp, ct.pos[q]);
                    pz.ini = ini, pz.len = ct.pos[q] - ini, pz.ult = 0;
                    t3_meter(T, &k, buf, &pz);
                    ini = ct.pos[q] + 5u;
                }
                t3_barrera(T);
                dff_repro_hasta(T->rp, tam);
                T->rp->texturas_antes = ta;
                pz.ini = ini, pz.len = tam - ini, pz.ult = 1;
                t3_meter(T, &k, buf, &pz);
            } else {
                const uint8_t* pp;
                uint32_t n;
                dff_repro_frame_entero(T->rp, f, &pp, &n);
                if (pp != T->d->frames[f].fifo || n != tam) { /* la FIFO entera del frame (dff.h): si no, la copia no valdría */
                    snprintf(T->msg, sizeof T->msg, "dff_repro_frame_entero no dio la FIFO entera del frame %u", f);
                    __atomic_store_n(&T->err, 1, __ATOMIC_SEQ_CST);
                    break;
                }
                pz.ini = 0, pz.len = tam, pz.ult = 1;
                t3_meter(T, &k, buf, &pz);
            }
            if (T->sindib) { /* RKO (06/12/26 10:52) — T9.13c (A): un frame lógico SIN DIBUJO (sin c1): la reserva junta el frame recién metido antes de su «lógica» */
                const uint64_t tr = plat_us();
                T->ctx->despierta();
                gxcola_reserva(&T->cola);
                T->us_resv += plat_us() - tr;
                t3_jugar(T, T->cola_l);
            }
            nfr++;
        }
    t3_barrera(T);
    __atomic_store_n(&T->fin, 1, __ATOMIC_SEQ_CST);
    sceKernelSignalSema(T->s_paq, 1);
    gxcola_cerrar(&T->cola);
    return 0;
}

/* RKO (05/12/26 21:20) — T9.13b-2b (A): «geom=2»: la autoprueba de geometría desde OTRO hilo (creado ahora, en otro núcleo) que el que hizo vglInitExtended:
 * ¿deja vitaGL dibujar, presentar y leer desde un hilo que no es el suyo? */
static FILE* g_geom_txt;
static int geom_hilo(void* p) {
    (void)p;
    fprintf(g_geom_txt, "geometría: desde el hilo «scon4-glprueba» (no el de vglInitExtended):\n");
    autoprueba_geom(g_geom_txt);
    return 0;
}

int banco_gl(const BancoCtx* ctx) {
    static Dff d;
    static GxRegFile ref;
    static GxEstado es, es2;
    static GxGl g, g2;
    DffRepro rp;
    GxGlCfg cfg;
    char ruta[600], lote[256] = "", vtxt[32];
    const int quitar = opcion_i(ctx->arg, "quitar", 0), ids = opcion_i(ctx->arg, "ids", 0), gxp = opcion_i(ctx->arg, "gxp", 1);
    /* swap=0 colgó la PSTV (entrega 2, línea 2): vitaGL solo suelta sus búferes temporales al presentar; su pool de RAM se agota en ≈ 40 frames.
     * Se RECHAZA: el swap va siempre */
    const int copias = opcion_i(ctx->arg, "copias", 0), swap = 1, fin = opcion_i(ctx->arg, "fin", 1);
    const int traza_n = opcion_i(ctx->arg, "traza", 2);
    int vueltas = opcion_i(ctx->arg, "vueltas", 1);
    /* RKO (05/12/26 21:10) — T9.13b-2b (A): vmin, carga y nr (cabecera) */
    uint32_t vmin, vram_min = 0xFFFFFFFFu, vram_max = 0, monton_min = 0xFFFFFFFFu, monton_max = 0;
    const int hilos = opcion_i(ctx->arg, "hilos", 1); /* RKO (05/12/26 21:20) — T9.13b-2b (A): 3 = el render en su núcleo (Tubo) */
    const int pres = opcion_i(ctx->arg, "pres", 0), efb_pres = opcion_i(ctx->arg, "efb", 0); /* RKO (06/12/26 10:52) — T9.13c (A): 169 / 43 (cabecera) */
    const int prepcop = opcion_i(ctx->arg, "prepcop", 1), sindib = opcion_i(ctx->arg, "sindib", 0);
    const int doble = opcion_i(ctx->arg, "doble", 0); /* RKO (06/12/26 11:00) — T9.13c (A) */
    float k169 = 0.0f;
    char suf[16] = ""; /* RKO (06/12/26 10:58) — T9.13c (A): «suf=_c»: sufijo del .efb (B: las líneas con copias y quitar=0 no pisan las de quitar=1) */
    uint8_t* prgba = NULL;
    uint32_t n_pres = 0, n_rc_mal = 0;
    const int carga = opcion_i(ctx->arg, "carga", 0), cn = opcion_i(ctx->arg, "cn", hilos == 3 ? 0 : 1), nr = opcion_i(ctx->arg, "nr", hilos == 3 ? 2 : carga ? 0 : -1);
    int hc = -1;
    uint64_t t_carga = 0;
    uint8_t *sel = NULL, *rgba = NULL, *est = NULL;
    uint32_t *med[NM], n_med = 0, n_est = 0, nf, f, v, n_leidos = 0, n_mal_leer = 0, n_err = 0;
    int32_t sal[4];
    FILE *tsv = NULL, *txt = NULL;
    int mal = 0, rc;
    const uint64_t t_pase = plat_us();
    SceKernelFreeMemorySizeInfo mem = {.size = sizeof mem};
    memset(med, 0, sizeof med);
    /* RKO (05/12/26 09:53) — T9.13b-2a2 (A): la traza se abre LO PRIMERO (antes del .dff y de vitaGL): si la app cae al arrancar el pase, queda la 1.ª línea */
    if (traza_n > 0) {
        snprintf(ruta, sizeof ruta, "%s.traza.txt", ctx->base);
        g_traza = sceIoOpen(ruta, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666);
        gxgl_vita_traza = traza_gxgl;
        traza("pase R %s «%s»: empieza", ctx->nombre, ctx->arg);
    }
    if (vueltas < 1) vueltas = 1;
    if (doble && vueltas < 2) vueltas = 2; /* RKO (06/12/26 11:00) — T9.13c (A) */
    vmin = (uint32_t)opcion_i(ctx->arg, "vmin", vueltas - 1);
    if (vmin >= (uint32_t)vueltas) vmin = (uint32_t)vueltas - 1u;
    opcion(ctx->arg, "lote", lote, sizeof lote);
    opcion(ctx->arg, "suf", suf, sizeof suf);
    /* el .dff */
    snprintf(ruta, sizeof ruta, "%s/dff/%s.dff", ctx->dir, ctx->nombre);
    if ((rc = dff_abrir(&d, ruta)) != DFF_OK) {
        ctx->pant("R: %s: %s (%s)\n", ruta, dff_error_nombre(rc), d.error);
        return 2;
    }
    /* RKO (05/12/26 20:42) — T9.13b-2a2 (A): dff_abrir crece a saltos dobles (una .dff de 34 MiB ocupa 64 MiB del montón): se ENCOGE al tamaño leído. En newlib
     * encoger con realloc parte el bloque en el sitio (mismo puntero: los punteros de los frames siguen valiendo); si moviera, se avisa y no se usa.
     * Con ss=2 la lectura pide 5,4 MiB y en t910c_b_dinl_vscom f27 el frame salía cortado (85 de 122 lotes) sin error: montón agotado. «encoge=0» lo apaga */
    if (opcion_i(ctx->arg, "encoge", 1) && d.tam > 0) {
        void* q = realloc(d.datos, d.tam);
        traza("encoger la .dff de %u KiB: %s", (unsigned)(d.tam / 1024u), q == NULL ? "realloc NULL (se queda como estaba)" : q == (void*)d.datos ? "en el sitio" : "¡MOVIDA!");
        if (q != NULL && q != (void*)d.datos) {
            ctx->pant("R: realloc movió la .dff al encogerla: abortado\n");
            return 2;
        }
    }
    nf = ctx->frames && ctx->frames < d.n_frames ? ctx->frames : d.n_frames;
    ctx->pant("R: %s: %u frames (%u del .dff)\n", ruta, nf, d.n_frames);
    if (quitar) {
        snprintf(ruta, sizeof ruta, "%s/q/%s.quitar", ctx->dir, ctx->nombre);
        if (quitar_leer(ruta, ctx->nombre) < 0) {
            ctx->pant("R: falta %s (quitar=1)\n", ruta);
            dff_cerrar(&d);
            return 2;
        }
        if ((g_ql = (uint32_t*)malloc((g_nq ? g_nq : 1u) * sizeof *g_ql)) == NULL) return 2;
        ctx->pant("R: %u dibujos a quitar\n", g_nq);
    }
    sel = (uint8_t*)calloc(nf ? nf : 1u, 1);
    for (v = 0; v < NM; v++) med[v] = (uint32_t*)calloc((nf ? nf : 1u) * ((uint32_t)vueltas - vmin), sizeof(uint32_t)); /* T9.13b-2b (A): las vueltas medidas */
    if (sel == NULL || med[NM - 1] == NULL) return 2;
    lote_leer(lote, sel, nf);
    /* los resultados */
    snprintf(ruta, sizeof ruta, "%s.gl.tsv", ctx->base);
    tsv = fopen(ruta, "w");
    snprintf(ruta, sizeof ruta, "%s.gl.txt", ctx->base);
    txt = fopen(ruta, "w");
    if (tsv == NULL || txt == NULL) return ctx->pant("R: no puedo escribir %s\n", ruta), 2;
    /* RKO (04/12/26 21:43) — T9.13b-2a (A): «volcar=N»: los N primeros lotes (desde el estado inicial) a la traza, para comparar con el PC
     * (gxgl_render compilado con -DGXGL_VOLCADO y GXGL_VOLCAR=N) */
    gxgl_volcar_fn = traza_gxgl, gxgl_volcar_lotes = opcion_i(ctx->arg, "volcar", 0);
    gxgl_vita_modo = (unsigned)opcion_i(ctx->arg, "modo", 1); /* 1 por defecto desde la entrega 11: con arrays del cliente vitaGL lee los datos al cerrar la escena */ /* RKO (04/12/26 22:06) — T9.13b-2a (A): 1 VBO/IBO, 2 paleta por lote, 3 las dos */
    fprintf(txt, "gxgl_vita_modo %u (1 = VBO/IBO por lote, 2 = paleta de cada lote en su sitio)\n", gxgl_vita_modo);
    traza("R %s «%s»: .dff de %u KiB abierta, %u frames", ctx->nombre, ctx->arg, (unsigned)(d.tam / 1024u), nf);
    fprintf(txt, "pase R (gxgl sobre vitaGL, banco_gl.c): %s, %u frames, opciones «%s», variante %s, vitaGL md5 %s\n", ctx->nombre, nf, ctx->arg,
            SCON4_BANCO_VARIANTE, SCON4_VITAGL_MD5);
    fprintf(tsv, "#vuelta\tframe\tlotes\tdibujos\tllamadas\tquitados\tcambios_prog\tcambios_estado\tcambios_tex\tprog_nuevos\tn_comp\tde_cache");
    for (v = 0; v < NM; v++) fprintf(tsv, "\t%s", M_NOM[v]);
    fprintf(tsv, "\tleido\tvram_kib\tmonton_kib\n"); /* RKO (05/12/26 21:10) — T9.13b-2b (A): + vram_kib y monton_kib */
    /* vitaGL */
    sceKernelGetFreeMemorySize(&mem);
    fprintf(txt, "memoria de usuario libre antes de vitaGL: %u KiB (montón de newlib: el .dff de %u KiB ya dentro)\n", (unsigned)(mem.size_user / 1024u),
            (unsigned)(d.tam / 1024u));
    traza("antes de vglInitExtended: memoria de usuario libre %u KiB", (unsigned)(mem.size_user / 1024u));
    banco_gl_iniciar(ctx->pant);
    traza("vglInitExtended hecho: pools libres KiB RAM %u VRAM %u SLOW %u BUDGET %u", (unsigned)(vglMemFree(VGL_MEM_RAM) / 1024u),
          (unsigned)(vglMemFree(VGL_MEM_VRAM) / 1024u), (unsigned)(vglMemFree(VGL_MEM_SLOW) / 1024u), (unsigned)(vglMemFree(VGL_MEM_BUDGET) / 1024u));
    fprintf(txt, "vglInitExtended (960×544, sin MSAA, umbral 12 MiB): %.1f ms; pools libres/total KiB: RAM %u/%u VRAM %u/%u SLOW %u/%u BUDGET %u/%u\n",
            (double)g_init_us / 1000.0, (unsigned)(vglMemFree(VGL_MEM_RAM) / 1024u), (unsigned)(vglMemTotal(VGL_MEM_RAM) / 1024u),
            (unsigned)(vglMemFree(VGL_MEM_VRAM) / 1024u), (unsigned)(vglMemTotal(VGL_MEM_VRAM) / 1024u), (unsigned)(vglMemFree(VGL_MEM_SLOW) / 1024u),
            (unsigned)(vglMemTotal(VGL_MEM_SLOW) / 1024u), (unsigned)(vglMemFree(VGL_MEM_BUDGET) / 1024u), (unsigned)(vglMemTotal(VGL_MEM_BUDGET) / 1024u));
    fprintf(txt, "GL: %s / %s / %s\n", (const char*)glGetString(GL_VENDOR), (const char*)glGetString(GL_RENDERER), (const char*)glGetString(GL_VERSION));
    /* RKO (05/12/26 09:38) — T9.13b-2a2 (A): «bc1=M» (gxgl_vita_bc1), «trtex=1» (traza por textura) y «texprueba=K» (la autoprueba de BC1; acaba el pase) */
    gxgl_vita_bc1 = (unsigned)opcion_i(ctx->arg, "bc1", 2), gxgl_vita_traza_tex = opcion_i(ctx->arg, "trtex", 0);
    fprintf(txt, "gxgl_vita_bc1 %u (bit 1 NPOT, bit 2 con mips, bit 4 todas: como RGBA8); traza por textura %d\n", gxgl_vita_bc1, gxgl_vita_traza_tex);
    if (opcion_i(ctx->arg, "texprueba", 0) > 0) {
        autoprueba_tex(txt, opcion_i(ctx->arg, "texprueba", 0));
        fprintf(txt, "texprueba: fin (el pase acaba aquí)\n");
        fclose(txt), fclose(tsv);
        traza("texprueba: fin");
        gxgl_vita_traza = NULL;
        if (g_traza >= 0) sceIoClose(g_traza), g_traza = -1;
        dff_cerrar(&d);
        return 0;
    }
    if (gxp) {
        snprintf(ruta, sizeof ruta, "%s/gxp", ctx->dir);
        plat_mkdir(ruta);
        {
            static char dir_gxp[600];
            snprintf(dir_gxp, sizeof dir_gxp, "%s", ruta);
            gxgl_vita_gxp_dir = dir_gxp;
        }
    } else {
        gxgl_vita_gxp_dir = NULL;
    }
    memset(&gxgl_vita, 0, sizeof gxgl_vita);
    /* gxgl como gxgl_render de T9.10c (y T9.11 con copias=1) */
    memset(&cfg, 0, sizeof cfg);
    cfg.ancho = 640, cfg.alto = 528, cfg.esc_x = cfg.esc_y = 1.0f, cfg.pal_peq = GXGL_PALETA_PEQ, cfg.memo = 2, cfg.volcar_lote = -1;
    /* RKO (06/12/26 10:52) — T9.13c (A): «pres=169|43», el EFB físico de la pantalla (gxgl_tam como gxgl_render --escala 544/480 [--aspecto 960:544]) */
    if (pres == 169 || pres == 43) {
        gxgl_tam(544.0f / 480.0f, pres == 169 ? 960.0f / 544.0f : 0.0f, &cfg.ancho, &cfg.alto);
        cfg.esc_x = (float)cfg.ancho / (float)GXGL_LOG_ANCHO, cfg.esc_y = (float)cfg.alto / (float)GXGL_LOG_ALTO;
        if (pres == 169) k169 = (float)((640.0 / 480.0) * (double)cfg.alto / (double)cfg.ancho), cfg.ancho169 = 1;
        fprintf(txt, "pres=%d: EFB físico %ux%u (escala %g x %g)%s; presentación a 960x544 en cada frame\n", pres, cfg.ancho, cfg.alto, (double)cfg.esc_x, (double)cfg.esc_y,
                pres == 169 ? ", 16:9 (gxestado_ancho)" : ", 4:3");
    } else if (pres != 0) {
        fprintf(txt, "pres=%d no existe (169 o 43): sin presentación\n", pres);
    }
    /* RKO (06/12/26 10:52) — T9.13c (A): «ss=K» = cfg.ss de gxgl (gxgl.h): gxgl escala por dentro y gxgl_leer ya devuelve el tamaño de arriba */
    cfg.ss = (uint8_t)opcion_i(ctx->arg, "ss", 1);
    cfg.copias = (uint8_t)(copias != 0);
    if (opcion_i(ctx->arg, "vcop", 0) && copias) cfg.cb_copia = vcop_cb, g_vc_dir = ctx->dir, g_vc_nombre = ctx->nombre, g_vc_suf = suf; /* RKO (06/12/26 11:31) — T9.13c (A) */
    cfg.xfb = (uint8_t)(copias != 0 || pres == 169 || pres == 43);
    gxgl_partido_forzar_mem = (uint32_t)opcion_i(ctx->arg, "forzar", 0);
    gxgl_copia_rect(0, 0, GXGL_LOG_ANCHO, GXGL_LOG_ALTO, cfg.ancho, cfg.alto, cfg.esc_x, cfg.esc_y, sal);
    rgba = (uint8_t*)malloc((size_t)cfg.ancho * cfg.alto * 4u + 16u);
    if (dff_repro_iniciar(&rp, &d, 1) != DFF_OK || rgba == NULL) return ctx->pant("R: sin memoria (reproductor)\n"), 2;
    n_est = dff_estado_fifo(&d, DFF_ESTADO_TLUT, NULL, 0);
    est = (uint8_t*)malloc(n_est ? n_est : 1u);
    if (est == NULL) return 2;
    dff_estado_fifo(&d, DFF_ESTADO_TLUT, est, n_est);
    dff_estado_regfile(&d, &ref);
    gxestado_iniciar(&es), gxestado_restaurar_registro(&es, &ref);
    fflush(txt);
    if (opcion_i(ctx->arg, "swap", 1) == 0) fprintf(txt, "swap=0 RECHAZADO (vitaGL agota su pool de RAM sin presentar y cuelga la consola): swap por frame\n");
    if (opcion_i(ctx->arg, "geom", 1) == 2) { /* RKO (05/12/26 21:20) — T9.13b-2b (A): desde otro hilo */
        const int hg = (g_geom_txt = txt, plat_hilo_crear("scon4-glprueba", geom_hilo, NULL, 1u << 20, 1u << 1, 0));
        if (hg < 0) fprintf(txt, "geometría: no se pudo crear el hilo (0x%08X)\n", (unsigned)hg);
        else plat_hilo_esperar(hg, NULL, 0);
    } else if (opcion_i(ctx->arg, "geom", 1)) {
        autoprueba_geom(txt);
    }
    if (hilos == 3 && ids) return ctx->pant("R: hilos=3 no lleva ids=1\n"), 2;
    fflush(txt);
    traza("gxgl_iniciar (640×528, copias %d)", copias);
    if ((rc = gxgl_iniciar(&g, &cfg, &es)) != 0) {
        fprintf(txt, "gxgl_iniciar: %d %s\n", rc, g.error_txt), fclose(txt), fclose(tsv);
        return ctx->pant("R: gxgl_iniciar %d: %s\n", rc, g.error_txt), 2;
    }
    /* RKO (06/12/26 10:52) — T9.13c (A): el supermuestreo que quedó (cfg.ss con su control de memoria) */
    fprintf(txt, "supermuestreo de una muestra: pedido ss=%u, en uso K = %u (EFB interno %ux%u; se lee la muestra (%u,%u) de cada bloque)%s%s; copias %u, XFB %u\n",
            (unsigned)cfg.ss, g.ss, g.cfg.ancho, g.cfg.alto, g.ss / 2u, g.ss / 2u, g.ss_aviso[0] ? "; AVISO: " : "", g.ss_aviso, (unsigned)cfg.copias, (unsigned)cfg.xfb);
    traza("gxgl_iniciar: ss %u (%s), EFB interno %ux%u", g.ss, g.ss_aviso[0] ? g.ss_aviso : "sin aviso", g.cfg.ancho, g.cfg.alto);
    if (k169 > 0.0f) gxestado_ancho(&es, 1, k169), gxestado_marcador(&es, 0);
    if ((cfg.copias || cfg.xfb) && prepcop) { /* RKO (06/12/26 10:52) — T9.13c (A): los programas de copia/presentación ANTES de los frames (0 compilaciones en el frame) */
        const uint64_t tp = plat_us();
        const uint32_t cc0 = gxgl_vita.copias_cache, c0 = banco_gl_compilaciones;
        int np;
        traza("preparar los programas de copia (todas=%d)", prepcop == 2);
        np = gxgl_vita_preparar_copias(&g, prepcop == 2);
        fprintf(txt, "preparar copias: %d compilados, %u de la caché GXP, %u compilaciones de libshacccg, %.1f ms%s\n", np, gxgl_vita.copias_cache - cc0,
                banco_gl_compilaciones - c0, (double)(plat_us() - tp) / 1000.0, np < 0 ? " (FALLA o sin caché)" : "");
        if (g.error) fprintf(txt, "error al preparar las copias: %d %s\n", g.error, g.error_txt), g.error = 0, g.error_txt[0] = 0;
        fflush(txt);
    }
    if (pres == 169 || pres == 43) prgba = (uint8_t*)malloc(960u * 544u * 4u + 16u);
    traza("autoprueba de orientación (gxgl_leer)");
    if (orientacion(&g, txt) != 0) ctx->pant("R: ¡orientación MAL! (.gl.txt)\n");
    fflush(txt);
    if (g.error) fprintf(txt, "error de GL en gxgl_iniciar o en la autoprueba: %d %s\n", g.error, g.error_txt), g.error = 0, g.error_txt[0] = 0;
    if (ids) {
        GxGlCfg c2 = cfg;
        c2.ids = 1, c2.copias = c2.xfb = 0;
        gxestado_iniciar(&es2), gxestado_restaurar_registro(&es2, &ref);
        traza("gxgl_iniciar (ids)");
        if (gxgl_iniciar(&g2, &c2, &es2) != 0) return ctx->pant("R: gxgl_iniciar (ids)\n"), 2;
        traza("estado inicial (ids)");
        gxgl_frame(&g2, est, n_est, &rp.mem);
    }
    {
        const uint64_t t0 = plat_us();
        const uint32_t c0 = banco_gl_compilaciones;
        traza("estado inicial");
        gxgl_frame(&g, est, n_est, &rp.mem); /* el estado inicial (como dffview y gxgl_render: DFF_ESTADO_TLUT antes del frame 0) */
        if (swap) vglSwapBuffers(GL_FALSE);
        if (fin) glFinish();
        fprintf(txt, "estado inicial: %.2f ms, %u compilaciones\n", (double)(plat_us() - t0) / 1000.0, banco_gl_compilaciones - c0);
        if (g.error) fprintf(txt, "error en el estado inicial: %d %s\n", g.error, g.error_txt), g.error = 0, g.error_txt[0] = 0;
    }
    /* RKO (05/12/26 21:10) — T9.13b-2b (A): el núcleo del pase y la carga, justo antes de los frames */
    if (nr >= 0 && nr <= 2) fprintf(txt, "hilo del pase fijado al núcleo %d: 0x%08X\n", nr, (unsigned)sceKernelChangeThreadCpuAffinityMask(0, 0x10000 << nr));
    if (carga) {
        /* RKO (05/12/26 21:55) — T9.13b-2b (A): con hilos=3 (núcleos 0-2 ocupados) primero el 3; si no se puede, el pedido con la prioridad más baja (carga_empezar) */
        int cn_usado = cn, pr = 0;
        if (cn == 3 || hilos == 3) {
            hc = carga_empezar(3, 0), cn_usado = 3;
            if (hc < 0) {
                fprintf(txt, "carga: el núcleo 3 no se puede (0x%08X, sin CapUnlocker)\n", (unsigned)hc);
                cn_usado = cn == 3 ? 0 : cn, pr = 191;
                hc = carga_empezar(cn_usado, pr);
            }
        } else if (cn >= 0 && cn <= 2) {
            pr = opcion_i(ctx->arg, "cp", 0);
            hc = carga_empezar(cn, pr);
        }
        if (hc < 0) fprintf(txt, "carga: no se pudo crear el hilo en el núcleo %d (0x%08X)\n", cn_usado, (unsigned)hc), hc = -1;
        else fprintf(txt, "carga: memcpy 2 x 4 MiB sin parar en el núcleo %d, prioridad %s\n", cn_usado, pr ? "191 (la más baja de usuario: solo corre cuando el otro hilo de ese núcleo espera)" : "la de serie"), t_carga = plat_us();
    }
    n_med = 0;
    if (hilos == 3) { /* RKO (05/12/26 21:20) — T9.13b-2b (A): el render en su núcleo (Tubo, arriba): este hilo es el render; productor y trabajador, en los suyos */
        static Tubo T;
        uint32_t kr = 0, cap_fifo = 0, q;
        int hp = -1;
        uint64_t t_ant = 0;
        memset(&T, 0, sizeof T);
        T.ctx = ctx, T.d = &d, T.rp = &rp, T.g = &g, T.nf = nf, T.vmin = vmin, T.vueltas = (uint32_t)vueltas;
        T.np = opcion_i(ctx->arg, "np", 0), T.nt = opcion_i(ctx->arg, "nt", 1);
        T.cola_j = (uint32_t)opcion_i(ctx->arg, "cola_j", 0), T.cola_l = (uint32_t)opcion_i(ctx->arg, "cola_l", 0);
        T.k169 = k169, T.sindib = sindib, T.doble = doble; /* RKO (06/12/26 10:52) — T9.13c (A) */
        for (q = 0; q < nf; q++)
            if (d.frames[q].fifo_tam > cap_fifo) cap_fifo = d.frames[q].fifo_tam;
        T.fifo[0] = (uint8_t*)malloc(cap_fifo + 32u), T.fifo[1] = (uint8_t*)malloc(cap_fifo + 32u);
        if (T.cola_j || T.cola_l) T.juego = (uint8_t*)malloc(256u * 1024u);
        T.s_paq = sceKernelCreateSema("scon4-r-paq", 0, 0, 1 << 20, NULL), T.s_lib = sceKernelCreateSema("scon4-r-lib", 0, 1, 1 << 20, NULL);
        T.dec = es.dec; /* tras el estado inicial (la serie: es.dec al empezar el frame 0) */
        __asm__ volatile("vmrs %0, fpscr" : "=r"(T.fpscr)); /* RKO (05/12/26 21:23) — T9.13b-2b (A) */
        fprintf(txt, "hilos=3: productor «scon4-prod» en el núcleo %d, trabajador de gxcola en el %d, render (este hilo) en el %d; FIFO doble de 2 x %u KiB; cola_j %u cola_l %u ms\n",
                T.np, T.nt, nr, cap_fifo / 1024u, T.cola_j, T.cola_l);
        fflush(txt);
        if (T.fifo[0] == NULL || T.fifo[1] == NULL || T.s_paq < 0 || T.s_lib < 0 || T.np < 0 || T.np > 2 || T.nt < 0 || T.nt > 2 ||
            (hp = plat_hilo_crear("scon4-prod", t3_productor, &T, 1u << 20, 1u << T.np, 0)) < 0) {
            fprintf(txt, "hilos=3: no se pudo montar (memoria, semáforos 0x%08X/0x%08X o hilo 0x%08X)\n", (unsigned)T.s_paq, (unsigned)T.s_lib, (unsigned)hp);
            mal = 1;
        }
        traza("hilos=3: en marcha");
        t_ant = plat_us();
        while (!mal) {
            uint32_t m[NM], c0, dc0, k;
            uint64_t tw0, tg0, tg1, t2, t3, prog0, comp_us0, sub0;
            Hueco h;
            GxGlStats st;
            int leido = 0;
            SceUInt to = 1000000;
            tw0 = plat_us();
            if (sceKernelWaitSema(T.s_paq, 1, &to) < 0) { /* despierto cada segundo (por si algo se para: la traza lo dirá) */
                /* RKO (05/12/26 21:55) — T9.13b-2b (A): los LATIDOS de los tres hilos (siempre que haya traza): quién se ha parado */
                traza("hilos=3: render esperando el trozo %u; latidos: productor metió %u, trabajador empezó %u e hizo %u, render dibujó %u; fin %d; carga %llu MB",
                      kr, __atomic_load_n(&T.lat_prod, __ATOMIC_SEQ_CST), __atomic_load_n(&T.lat_trab_ini, __ATOMIC_SEQ_CST),
                      __atomic_load_n(&T.n_hechos, __ATOMIC_SEQ_CST), kr, T.fin, (unsigned long long)(g_carga_bytes / 1000000u));
                continue;
            }
            if (__atomic_load_n(&T.n_hechos, __ATOMIC_SEQ_CST) <= kr) {
                if (__atomic_load_n(&T.fin, __ATOMIC_SEQ_CST)) break;
                continue;
            }
            h = T.hueco[kr & 1u];
            memset(m, 0, sizeof m);
            m[M_ESPR] = (uint32_t)(plat_us() - tw0);
            if (h.rc != 0) traza("v%u f%u: gxgl_frame_cpu rc %d", h.pz.v, h.pz.f, h.rc);
            if (g_nq && h.pz.ult && !(doble && h.pz.v > 0u)) gxgl_quitar(&g, g_ql, quitar_de(h.pz.f)); /* como la serie: solo el último trozo (los del prólogo, sin quitar) */
            c0 = banco_gl_compilaciones, dc0 = gxgl_vita.de_cache, prog0 = gxgl_vita.ns_prog, comp_us0 = banco_gl_compila_us, sub0 = gxgl_partido.ns_subir;
            tg0 = plat_us();
            g_vc_sel = sel[h.pz.f] && h.pz.leer && h.pz.ult, g_vc_f = h.pz.f; /* RKO (06/12/26 11:31) — T9.13c (A): vcop */
            g_vc_c = doble && h.pz.v > 0u;
            gxgl_frame_gl(&g, h.rc);
            tg1 = plat_us();
            st = g.st;
            if (doble && h.pz.v == 0u && h.pz.ult && h.pz.f + 1u == T.nf) gxgl_copias_olvidar(&g); /* RKO (06/12/26 11:12) — T9.13c (A): la vuelta 1 de «doble» sin las copias de
                                                                                             * la 0 (como una pasada nueva; el trabajador espera al liberado de abajo) */
            sceKernelSignalSema(T.s_lib, 1); /* LIBERADO POR EL RENDER (contrato 2): el trabajador ya puede escribir el trozo siguiente */
            kr++;
            if (!h.pz.ult) continue; /* un trozo de prólogo: sin presentar (como la serie) */
            if (prgba != NULL) { /* RKO (06/12/26 10:52) — T9.13c (A): la presentación de cada frame (us_pres; en el periodo) */
                const uint64_t tq = plat_us();
                gxgl_presentar(&g, 960u, 544u, 0, NULL);
                m[M_PRES] = (uint32_t)(plat_us() - tq);
            }
            m[M_COPIAS] = (uint32_t)(st.ns_copias / 1000u);
            if (h.rc != 0) n_rc_mal++;
            if (swap) vglSwapBuffers(GL_FALSE);
            t2 = plat_us();
            if (fin) glFinish();
            t3 = plat_us();
            if (g.error) {
                if (n_err < 20u) fprintf(txt, "ERROR en el frame %u (vuelta %u): %d %s\n", h.pz.f, h.pz.v, g.error, g.error_txt);
                n_err++;
                g.error = 0, g.error_txt[0] = 0;
            }
            m[M_PAQ] = (uint32_t)(st.ns_paq / 1000u), m[M_LOTES] = (uint32_t)(st.ns_lotes / 1000u), m[M_TEX] = h.us_tex;
            m[M_GL] = (uint32_t)(st.ns_dibujo / 1000u), m[M_PROG] = (uint32_t)((gxgl_vita.ns_prog - prog0) / 1000u);
            m[M_GLNETO] = m[M_GL] > m[M_PROG] ? m[M_GL] - m[M_PROG] : 0u;
            m[M_SUBIR] = (uint32_t)((gxgl_partido.ns_subir - sub0) / 1000u);
            m[M_FRAME] = h.us_cpu + (uint32_t)(tg1 - tg0);
            m[M_SWAP] = (uint32_t)(t2 - tg1 - m[M_PRES]), m[M_FIN] = (uint32_t)(t3 - t2); /* RKO (06/12/26 10:52) — T9.13c (A): sin la presentación */
            m[M_COMP] = (uint32_t)(banco_gl_compila_us - comp_us0);
            m[M_PARED] = (uint32_t)(t3 - t_ant), t_ant = t3; /* el PERIODO del frame en el render (cabecera de Tubo) */
            m[M_ESPT] = h.us_espt;
            if (sel[h.pz.f] && h.pz.leer) { /* la lectura, como en la serie (y fuera del periodo del frame siguiente: t_ant se corre) */
                uint64_t ta = plat_us(), tb;
                traza("f%u: gxgl_leer", h.pz.f);
                if (prgba != NULL) { /* RKO (06/12/26 10:52) — T9.13c (A): la pantalla presentada (960×544 entera) */
                    if (gxgl_presentar(&g, 960u, 544u, 0, prgba) == 0) {
                        snprintf(ruta, sizeof ruta, "%s/res/%s_f%04u%s_p%d.efb", ctx->dir, ctx->nombre, h.pz.f, suf, pres);
                        if (efb_escribir(ruta, prgba, 960u, 544u) == 0) n_pres++;
                        else n_mal_leer++;
                    } else {
                        n_mal_leer++;
                    }
                }
                if (prgba != NULL && !efb_pres) {
                    tb = plat_us();
                    leido = 1;
                } else if (gxgl_leer(&g, (uint32_t)sal[2], (uint32_t)sal[3], rgba) == 0) {
                    tb = plat_us();
                    if (prgba != NULL) snprintf(ruta, sizeof ruta, "%s/res/%s_f%04u%s_e%d.efb", ctx->dir, ctx->nombre, h.pz.f, suf, pres);
                    else snprintf(ruta, sizeof ruta, "%s/res/%s_f%04u%s%s.efb", ctx->dir, ctx->nombre, h.pz.f, suf, doble && h.pz.v > 0u ? "_c" : "");
                    if (efb_escribir(ruta, rgba, (uint32_t)sal[2], (uint32_t)sal[3]) == 0) leido = 1, n_leidos++;
                    else n_mal_leer++;
                    m[M_LEER] = (uint32_t)(tb - ta), m[M_ESCR] = (uint32_t)(plat_us() - tb);
                } else {
                    n_mal_leer++;
                }
                t_ant = plat_us();
            }
            fprintf(tsv, "%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u", h.pz.v, h.pz.f, st.lotes, st.dibujos, st.llamadas, st.quitados, st.cambios_prog,
                    st.cambios_estado, st.cambios_tex, st.prog_nuevos, banco_gl_compilaciones - c0, gxgl_vita.de_cache - dc0);
            for (k = 0; k < NM; k++) fprintf(tsv, "\t%u", m[k]);
            {
                const uint32_t vk = (uint32_t)(vglMemFree(VGL_MEM_VRAM) / 1024u), mk = (uint32_t)(mallinfo().uordblks / 1024u);
                fprintf(tsv, "\t%d\t%u\t%u\n", leido, vk, mk);
                if (h.pz.mide) {
                    if (vk < vram_min) vram_min = vk;
                    if (vk > vram_max) vram_max = vk;
                    if (mk > monton_max) monton_max = mk;
                    if (mk < monton_min) monton_min = mk;
                }
            }
            if (traza_n >= 2) fflush(tsv), traza("v%u f%u: hecho (periodo %u us); latidos: productor %u, trabajador %u/%u, render %u", h.pz.v, h.pz.f, m[M_PARED],
                                           __atomic_load_n(&T.lat_prod, __ATOMIC_SEQ_CST), __atomic_load_n(&T.lat_trab_ini, __ATOMIC_SEQ_CST),
                                           __atomic_load_n(&T.n_hechos, __ATOMIC_SEQ_CST), kr);
            if (h.pz.mide && n_med < nf * ((uint32_t)vueltas - vmin))
                for (k = 0; k < NM; k++) med[k][n_med] = m[k];
            n_med += h.pz.mide ? 1u : 0u;
            if (h.pz.f % 10u == 0u) ctx->pant("R: hilos=3 vuelta %u frame %u/%u (periodo %.1f ms, GPU %.1f)\r", h.pz.v + 1u, h.pz.f, nf, m[M_PARED] / 1000.0, m[M_FIN] / 1000.0);
        }
        if (hp >= 0) plat_hilo_esperar(hp, NULL, 0);
        if (T.err) fprintf(txt, "hilos=3: el productor paró: %s\n", T.msg), mal = 1;
        fprintf(txt, "hilos=3: FPSCR del render 0x%08X, del productor (y del trabajador) 0x%08X\n", (unsigned)T.fpscr, (unsigned)T.fpscr_prod);
        fprintf(txt, "hilos=3: %u trozos hechos por el trabajador, %u dibujados por el render; gxcola: esperas %llu, dormidas %llu, despertares %llu; juego %.0f MB\n",
                __atomic_load_n(&T.n_hechos, __ATOMIC_SEQ_CST), kr, (unsigned long long)T.cola.st.esperas, (unsigned long long)T.cola.st.dormidas,
                (unsigned long long)T.cola.st.despertares, (double)T.juego_bytes / 1e6);
        percentiles(txt, "us_barrera (el productor en gxcola_juntar, todos los trozos)", T.barr, T.n_barr);
        /* RKO (06/12/26 10:52) — T9.13c (A): contrato (1) */
        fprintf(txt, "contrato (1): barrera de reserva al empezar cada frame lógico; juntas hechas por ella %llu (sindib=%d: tiene que ser = frames; sin él, 0), "
                     "pendiente tras la c1 %u veces (tiene que ser 0); %.1f ms en total en gxcola_reserva\n",
                (unsigned long long)T.cola.st.reservas, sindib, T.err_resv, (double)T.us_resv / 1000.0);
        if (T.s_paq >= 0) sceKernelDeleteSema(T.s_paq);
        if (T.s_lib >= 0) sceKernelDeleteSema(T.s_lib);
        free(T.fifo[0]), free(T.fifo[1]), free(T.barr), free(T.juego);
    } else
    for (v = 0; v < (uint32_t)vueltas && !mal; v++) {
        const int ult = v + 1u == (uint32_t)vueltas, mide = v >= vmin;
        if (v > 0) { /* otra vuelta: el reproductor desde el principio, el MISMO GxGl (sus cachés vivas) */
            if (doble && v == 1u) gxgl_copias_olvidar(&g); /* RKO (06/12/26 11:12) — T9.13c (A): «doble»: la vuelta 1 sin las copias de la 0 */
            dff_repro_cerrar(&rp);
            if (dff_repro_iniciar(&rp, &d, 1) != DFF_OK) {
                mal = 1;
                break;
            }
        }
        for (f = 0; f < nf && !mal; f++) {
            const uint8_t* p;
            uint32_t n, c0, dc0, k;
            uint64_t tp0, t0, t1, t2, t3, tex0 = gxgl_vita.ns_tex, prog0 = gxgl_vita.ns_prog, comp_us0 = banco_gl_compila_us, sub0 = gxgl_partido.ns_subir;
            uint32_t m[NM];
            int leido = 0;
            static GxDec tmp;
            Cortes ct;
            ctx->despierta();
            memset(m, 0, sizeof m);
            c0 = banco_gl_compilaciones, dc0 = gxgl_vita.de_cache;
            if (traza_n >= 2) {
                sceKernelGetFreeMemorySize(&mem);
                traza("v%u f%u: montón de newlib en uso %u KiB (de %u); memoria libre %u KiB; pools libres KiB RAM %u VRAM %u; caché gxtex %u KiB", v, f,
                      (unsigned)(mallinfo().uordblks / 1024u), (unsigned)(_newlib_heap_size_user / 1024u), (unsigned)(mem.size_user / 1024u),
                      (unsigned)(vglMemFree(VGL_MEM_RAM) / 1024u), (unsigned)(vglMemFree(VGL_MEM_VRAM) / 1024u), (unsigned)(g.tex.bytes_vivos / 1024u));
            }
            tp0 = plat_us();
            /* un frame con prólogo: los frames del juego de dentro, cada uno con su gxgl_frame (gxgl_render.c, pasar) */
            ct.n = 0;
            tmp = es.dec;
            gxdec_run(&tmp, d.frames[f].fifo, d.frames[f].fifo_tam, prologo_visitar, &ct);
            if (ct.n) {
                const int ta = rp.texturas_antes;
                uint32_t ini = 0;
                rp.texturas_antes = 0;
                dff_repro_frame(&rp, f);
                for (k = 0; k < ct.n; k++) {
                    dff_repro_hasta(&rp, ct.pos[k]);
                    if (k169 > 0.0f) gxestado_ancho(&es, 1, k169), gxestado_marcador(&es, 0); /* RKO (06/12/26 10:52) — T9.13c (A) */
                    gxgl_frame(&g, d.frames[f].fifo + ini, ct.pos[k] - ini, &rp.mem);
                    if (ids && ult) gxgl_frame(&g2, d.frames[f].fifo + ini, ct.pos[k] - ini, &rp.mem);
                    ini = ct.pos[k] + 5u;
                }
                dff_repro_hasta(&rp, d.frames[f].fifo_tam);
                rp.texturas_antes = ta;
                p = d.frames[f].fifo + ini, n = d.frames[f].fifo_tam - ini;
                if (ult) fprintf(stderr, "R: %s f%u: prólogo de %u frames del juego (como dffview --entero)\n", ctx->nombre, f, ct.n);
                tex0 = gxgl_vita.ns_tex, prog0 = gxgl_vita.ns_prog, comp_us0 = banco_gl_compila_us, sub0 = gxgl_partido.ns_subir; /* se mide solo el último trozo */
                c0 = banco_gl_compilaciones, dc0 = gxgl_vita.de_cache;
            } else {
                dff_repro_frame_entero(&rp, f, &p, &n);
            }
            if (g_nq && !(doble && v > 0u)) {
                const uint32_t nq = quitar_de(f);
                gxgl_quitar(&g, g_ql, nq);
                if (ids && ult) gxgl_quitar(&g2, g_ql, nq);
            }
            if (k169 > 0.0f) gxestado_ancho(&es, 1, k169), gxestado_marcador(&es, 0); /* RKO (06/12/26 10:52) — T9.13c (A) */
            t0 = plat_us();
            { /* RKO (05/12/26 20:42) — T9.13b-2a2 (A): el rc de gxgl_frame (gxpaq) a la traza si no es 0 */
                const int rcf = (g_vc_sel = sel[f] && (ult || (doble && v == 0u)), g_vc_f = f, g_vc_c = doble && v > 0u, gxgl_frame(&g, p, n, &rp.mem)); /* RKO (06/12/26 11:31) — T9.13c (A): vcop */
                if (rcf != 0) traza("v%u f%u: gxgl_frame rc %d (lotes %u)", v, f, rcf, g.st.lotes), n_rc_mal++;
            }
            t1 = plat_us();
            if (prgba != NULL) { /* RKO (06/12/26 10:52) — T9.13c (A): la presentación de cada frame (us_pres) */
                gxgl_presentar(&g, 960u, 544u, 0, NULL);
                m[M_PRES] = (uint32_t)(plat_us() - t1);
            }
            m[M_COPIAS] = (uint32_t)(g.st.ns_copias / 1000u);
            if (swap) vglSwapBuffers(GL_FALSE);
            t2 = plat_us();
            if (fin) glFinish();
            t3 = plat_us();
            if (g.error) { /* se apunta y se sigue (para sacar de una pasada todo lo que vitaGL no acepte); el pase acaba «CON ERROR» */
                if (n_err < 20u) {
                    fprintf(stderr, "R: %s f%u: %s\n", ctx->nombre, f, g.error_txt);
                    fprintf(txt, "ERROR en el frame %u (vuelta %u): %d %s\n", f, v, g.error, g.error_txt);
                    ctx->pant("R: f%u: %s\n", f, g.error_txt);
                }
                n_err++;
                g.error = 0, g.error_txt[0] = 0;
            }
            m[M_FRAME] = (uint32_t)(t1 - t0);
            m[M_PAQ] = (uint32_t)(g.st.ns_paq / 1000u), m[M_LOTES] = (uint32_t)(g.st.ns_lotes / 1000u);
            m[M_TEX] = (uint32_t)((gxgl_vita.ns_tex - tex0) / 1000u);
            m[M_GL] = (uint32_t)(g.st.ns_dibujo / 1000u), m[M_PROG] = (uint32_t)((gxgl_vita.ns_prog - prog0) / 1000u);
            m[M_GLNETO] = m[M_GL] > m[M_PROG] ? m[M_GL] - m[M_PROG] : 0u;
            m[M_SWAP] = (uint32_t)(t2 - t1 - m[M_PRES]), m[M_FIN] = (uint32_t)(t3 - t2); /* RKO (06/12/26 10:52) — T9.13c (A): sin la presentación */
            m[M_COMP] = (uint32_t)(banco_gl_compila_us - comp_us0);
            m[M_PARED] = (uint32_t)(t3 - tp0);
            m[M_SUBIR] = (uint32_t)((gxgl_partido.ns_subir - sub0) / 1000u); /* RKO (05/12/26 21:20) — T9.13b-2b (A) */
            if (ids && ult) traza("f%u: gxgl_frame (ids)", f), gxgl_frame(&g2, p, n, &rp.mem);
            if (sel[f] && (ult || (doble && v == 0u))) {
                uint64_t ta, tb;
                traza("f%u: gxgl_leer", f);
                ta = plat_us();
                if (prgba != NULL) { /* RKO (06/12/26 10:52) — T9.13c (A): la pantalla presentada (960×544 entera) */
                    if (gxgl_presentar(&g, 960u, 544u, 0, prgba) == 0) {
                        snprintf(ruta, sizeof ruta, "%s/res/%s_f%04u%s_p%d.efb", ctx->dir, ctx->nombre, f, suf, pres);
                        if (efb_escribir(ruta, prgba, 960u, 544u) == 0) n_pres++;
                        else n_mal_leer++;
                    } else {
                        n_mal_leer++;
                    }
                }
                if (prgba != NULL && !efb_pres) {
                    tb = plat_us();
                    leido = 1;
                } else if (gxgl_leer(&g, (uint32_t)sal[2], (uint32_t)sal[3], rgba) == 0) {
                    tb = plat_us();
                    if (prgba != NULL) snprintf(ruta, sizeof ruta, "%s/res/%s_f%04u%s_e%d.efb", ctx->dir, ctx->nombre, f, suf, pres);
                    else snprintf(ruta, sizeof ruta, "%s/res/%s_f%04u%s%s.efb", ctx->dir, ctx->nombre, f, suf, doble && v > 0u ? "_c" : "");
                    if (efb_escribir(ruta, rgba, (uint32_t)sal[2], (uint32_t)sal[3]) == 0) leido = 1, n_leidos++;
                    else n_mal_leer++;
                    m[M_LEER] = (uint32_t)(tb - ta), m[M_ESCR] = (uint32_t)(plat_us() - tb);
                } else {
                    n_mal_leer++;
                }
                if (ids) traza("f%u: gxgl_leer (ids)", f);
                if (ids && gxgl_leer(&g2, (uint32_t)sal[2], (uint32_t)sal[3], rgba) == 0) { /* RKO (06/12/26 10:52) — T9.13c (A): con ss, gxgl_leer ya da el tamaño de sal */
                    snprintf(ruta, sizeof ruta, "%s/res/%s_f%04u_ids.efb", ctx->dir, ctx->nombre, f);
                    if (efb_escribir(ruta, rgba, (uint32_t)sal[2], (uint32_t)sal[3]) != 0) n_mal_leer++;
                }
            }
            fprintf(tsv, "%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u", v, f, g.st.lotes, g.st.dibujos, g.st.llamadas, g.st.quitados, g.st.cambios_prog,
                    g.st.cambios_estado, g.st.cambios_tex, g.st.prog_nuevos, banco_gl_compilaciones - c0, gxgl_vita.de_cache - dc0);
            for (k = 0; k < NM; k++) fprintf(tsv, "\t%u", m[k]);
            { /* RKO (05/12/26 21:10) — T9.13b-2b (A): VRAM libre de vitaGL y montón de newlib en uso, tras el frame (fuera de los tiempos) */
                const uint32_t vk = (uint32_t)(vglMemFree(VGL_MEM_VRAM) / 1024u), mk = (uint32_t)(mallinfo().uordblks / 1024u);
                fprintf(tsv, "\t%d\t%u\t%u\n", leido, vk, mk);
                if (v >= vmin) {
                    if (vk < vram_min) vram_min = vk;
                    if (vk > vram_max) vram_max = vk;
                    if (mk > monton_max) monton_max = mk;
                    if (mk < monton_min) monton_min = mk;
                }
            }
            if (traza_n >= 2) fflush(tsv), fflush(txt);
            if (mide) /* RKO (05/12/26 21:10) — T9.13b-2b (A): las vueltas desde vmin */
                for (k = 0; k < NM; k++) med[k][n_med] = m[k];
            n_med += mide ? 1u : 0u;
            if (f % 10u == 0u) ctx->pant("R: vuelta %u frame %u/%u (%.1f ms CPU, %.1f GPU)\r", v + 1u, f, nf, m[M_FRAME] / 1000.0, m[M_FIN] / 1000.0);
        }
    }
    ctx->pant("\n");
    if (hc >= 0) { /* RKO (05/12/26 21:10) — T9.13b-2b (A): parar la carga */
        const double s = (double)(plat_us() - t_carga) / 1e6;
        carga_parar(hc);
        fprintf(txt, "carga: %.0f MB/s copiados durante los frames (%.1f s)\n", s > 0 ? (double)g_carga_bytes / 1e6 / s : 0.0, s);
    }
    /* el resumen */
    fprintf(txt, "frames leídos: %u (fallos de lectura/escritura: %u); el .efb de la cabecera de banco_gl.c en %s/res/\n", n_leidos, n_mal_leer, ctx->dir);
    /* RKO (06/12/26 10:52) — T9.13c (A): presentación, copias, rc −100 y frames con rc ≠ 0 */
    if (prgba != NULL) fprintf(txt, "pantallas presentadas leídas (_p%d.efb, 960x544): %u\n", pres, n_pres);
    if (g.cfg.cb_copia == vcop_cb) fprintf(txt, "vcop: destinos de copia escritos %u, fallidos %u\n", g_vc_n, g_vc_mal); /* RKO (06/12/26 11:33) — T9.13c (A) */
    fprintf(txt, "copias (último frame): hechas %u, al XFB %u, nuevas %u, mapas que leen una copia %u, vivas %u (%u KiB); programas de copia: compilados %u, de la caché %u\n",
            g.st.copias_hechas, g.st.xfb_copias, g.st.copias_nuevas, g.st.lee_copia, g.st.copias_vivas, g.st.kb_copias, gxgl_vita.copias_comp, gxgl_vita.copias_cache);
    fprintf(txt, "frames con rc de gxgl_frame(_cpu) != 0: %u; GXPAQ_ERR_MEMORIA (rc -100): cortes %u, recuperados (frame repetido entero) %u, perdidos (frame cortado) %u%s\n",
            n_rc_mal, gxgl_partido.mem_cortes, gxgl_partido.mem_recuperados, gxgl_partido.mem_perdidos, opcion_i(ctx->arg, "forzar", 0) ? " (forzar=N: uno forzado)" : "");
    fprintf(txt, "vueltas medidas %u..%d (%u frames), ms por frame:\n", vmin, vueltas - 1, n_med); /* RKO (05/12/26 21:10) — T9.13b-2b (A) */
    for (v = 0; v < NM; v++) percentiles(txt, M_NOM[v], med[v], n_med);
    fprintf(txt, "VRAM de vitaGL libre en las vueltas medidas: mín %u máx %u KiB (de %u); montón de newlib en uso: mín %u máx %u KiB (de %u)\n", vram_min, vram_max,
            (unsigned)(vglMemTotal(VGL_MEM_VRAM) / 1024u), monton_min, monton_max, (unsigned)(_newlib_heap_size_user / 1024u)); /* RKO (05/12/26 21:10) — T9.13b-2b (A) */
    fprintf(txt, "programas: vivos %u; en el proceso: compilados %u, de la caché GXP %u, caché con otra clave %u, escritos %u, sin escribir %u, fallos %u; "
                 "compilaciones de libshacccg %u (%.1f ms; %.1f ms por compilación)\n",
            g.n_prog, gxgl_vita.compilados, gxgl_vita.de_cache, gxgl_vita.cache_mal, gxgl_vita.cache_escritos, gxgl_vita.cache_fallos, gxgl_vita.fallos,
            banco_gl_compilaciones, (double)banco_gl_compila_us / 1000.0,
            banco_gl_compilaciones ? (double)banco_gl_compila_us / 1000.0 / banco_gl_compilaciones : 0.0);
    fprintf(txt, "caché GXP: %s\n", gxgl_vita_gxp_dir ? gxgl_vita_gxp_dir : "(apagada)");
    /* RKO (05/12/26 22:20) — T9.13b-2b (A): las cuentas del frame partido, en la serie y en hilos=3 (+ fallos de subida y pendientes: R M2) */
    fprintf(txt, "texturas del frame partido: subidas %u, borradas %u, subidas anuladas %u, sin nombre %u, cola máx %u, SUBIDAS FALLIDAS %u (pendientes de reintento %u)\n",
            gxgl_partido.subidas, gxgl_partido.borrados, gxgl_partido.anuladas, gxgl_partido.sin_nombre, gxgl_partido.cola_max, gxgl_partido.fallos,
            gxgl_partido.pendientes);
    fprintf(txt, "texturas: caché de gxtex %u KiB vivos; pools de vitaGL al acabar, libres/total KiB: RAM %u/%u VRAM %u/%u SLOW %u/%u BUDGET %u/%u\n",
            (unsigned)(g.tex.bytes_vivos / 1024u), (unsigned)(vglMemFree(VGL_MEM_RAM) / 1024u), (unsigned)(vglMemTotal(VGL_MEM_RAM) / 1024u),
            (unsigned)(vglMemFree(VGL_MEM_VRAM) / 1024u), (unsigned)(vglMemTotal(VGL_MEM_VRAM) / 1024u), (unsigned)(vglMemFree(VGL_MEM_SLOW) / 1024u),
            (unsigned)(vglMemTotal(VGL_MEM_SLOW) / 1024u), (unsigned)(vglMemFree(VGL_MEM_BUDGET) / 1024u), (unsigned)(vglMemTotal(VGL_MEM_BUDGET) / 1024u));
    sceKernelGetFreeMemorySize(&mem);
    if (n_err) mal = 1;
    fprintf(txt, "errores de GL o de compilación: %u (los 20 primeros, arriba); errores al subir texturas: %u; atributos con otra posición tras enlazar: %u; programas reenlazados sin huecos: %u\n", n_err,
            gxgl_vita.err_tex, gxgl_vita.atr_mal, gxgl_vita.reenlazados);
    fprintf(txt, "memoria de usuario libre al acabar: %u KiB; pase entero %.1f s; %s\n", (unsigned)(mem.size_user / 1024u), (double)(plat_us() - t_pase) / 1e6,
            mal ? "CON ERROR" : "bien");
    ctx->pant("R: %s: %u frames leídos, %u compilaciones, %u de la caché GXP%s\n", ctx->nombre, n_leidos, banco_gl_compilaciones, gxgl_vita.de_cache,
              mal ? ", CON ERROR" : "");
    (void)vtxt;
    if (opcion_i(ctx->arg, "progs", 1)) { /* RKO (04/12/26 22:02) — T9.13b-2a (A): la autoprueba con los programas de verdad (gxgl.c) */
        traza("autoprueba con los programas reales (%u)", g.n_prog);
        fflush(txt);
        gxgl_vita_prueba_progs(&g, txt);
    }
    fclose(tsv), fclose(txt);
    traza("fin del pase (%s); cierro", mal ? "CON ERROR" : "bien");
    gxgl_vita_traza = NULL;
    if (g_traza >= 0) sceIoClose(g_traza), g_traza = -1;
    if (ids) gxgl_cerrar(&g2), gxestado_cerrar(&es2);
    gxgl_cerrar(&g);
    gxestado_cerrar(&es);
    dff_repro_cerrar(&rp);
    dff_cerrar(&d);
    free(est), free(rgba), free(prgba), free(sel), free(g_ql), g_ql = NULL;
    for (v = 0; v < NM; v++) free(med[v]);
    return mal ? 2 : 0;
}
#else
typedef int banco_gl_solo_vita; /* RKO (04/12/26 22:23) — T9.13b-2a (A): fuera de la Vita, vacío */
#endif
