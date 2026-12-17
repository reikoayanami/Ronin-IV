/* RKO (08/12/26 15:57) — T9.16a (A): el pase «MN» de scon4-banco (banco_ext.h): el MENÚ PROPIO DE LA VITA (menu_vita.h) encima de la imagen presentada de una
 * .dff en bucle (gxgl sobre vitaGL como el pase R con pres=169|43: docs/f9/imagen-vita.md), para que el usuario lo maneje en la tele con el mando y
 * para que el orquestador lo pruebe sin él con un GUION DE PULSACIONES. Solo en el banco con el menú (opción de CMake SCON4_BANCO_MENU: vitaGL + ImGui;
 * TITLEID SCON40011, variante menu).
 *
 * escenarios.txt: «<id> <iso> <frames> MN [opciones]» (la ISO no se usa). Lee <dir>/dff/<id>.dff y la repite en bucle con el MISMO GxGl (como «vueltas»
 * del pase R). frames = cuántas vueltas del bucle (iteraciones: un frame del .dff o, con el menú abierto y el fondo quieto, solo el menú); 0 = sin fin
 * (hasta «Salir del port»). Cada iteración:
 *   1. el mando (sceCtrlPeekBufferPositive, puerto 0; en la PSTV el DS3/DS4 llega igual) OR el guion → mv_entrada (Select+Start, lo que llega al juego)
 *   2. si el menú está cerrado (o fondo=vivo): un frame del .dff (gxgl_frame con los prólogos partidos como el pase R) y gxgl_presentar a 960×544
 *      (su FBO); con el menú abierto y fondo=quieto (por defecto, como la pausa del port del PC) el juego no avanza y se repite la última imagen
 *   3. ivgl_blit: la imagen presentada al framebuffer 0 (la pantalla)
 *   4. mv_dibujar: el menú, SOLO en el framebuffer 0 (nunca en el EFB ni en lo que se lee)
 *   5. vglSwapBuffers (+ glFinish con fin=1)
 *   6. al cerrar el menú: vo_imagen_aplicar (resolución/aspecto/ss, en caliente entre dos frames) y vo_guardar (el .ini de pruebas)
 * Opciones:
 *   ini=NOMBRE    el .ini de las opciones: <dir>/pruebas/NOMBRE.ini (por defecto <dir>/pruebas/menu.ini; con «:» o «/», la ruta tal cual: NUNCA el de
 *                 producción ux0:data/scon4/entreno.ini en las pruebas)
 *   menu=0        sin el menú (ni ImGui): la línea base del coste por frame con el menú cerrado (la imagen y el blit, igual)
 *   fondo=vivo    el juego sigue dibujándose bajo el menú abierto (por defecto «quieto»)
 *   congelar=N    tras N frames del .dff el juego se queda quieto aunque el menú esté cerrado (con menu=0: el coste del blit solo, la base del menú abierto)
 *   vsync=0|1     esperar al vblank en el swap (1 por defecto: el menú a 60 Hz; las medidas, con 0)
 *   fin=0|1       glFinish tras el swap (1 por defecto: us_fin ≈ lo que la GPU aún tenía; con vsync=1 incluye la espera)
 *   fuente=PX     el tamaño de la fuente de ImGui (26 por defecto; 13, 20, 39…)
 *   confirmar=0|1|2  0 = el de la región de la consola, 1 = ✕, 2 = ○;  mantener=MS  Select+Start (600)
 *   pulsar=GUION  el guion de pulsaciones en la línea: «MS:BOTONES,MS:BOTONES,…» (MS desde que empiezan las iteraciones; BOTONES = nombres unidos
 *                 con «+»: U D L R X O T C (cuadrado) L1 R1 SE ST, o «-» = nada; cada entrada vale hasta la siguiente), OR con el mando de verdad
 *   guion=NOMBRE  lo mismo desde <dir>/mn/NOMBRE.tsv (una entrada por línea: «MS<TAB>BOTONES»; # comentario)
 *   salir=0       al pedir «Salir del port» acaba el pase y el banco sigue como tras cualquier pase (por defecto 1: el proceso sale con plat_salir
 *                 tras escribir los resultados y el .resumen.txt de banco.c, sin encadenar: la salida limpia; banco_salir_pedido)
 *   foto=MS,MS…   (diagnóstico; una foto tarda ≈ 3 s y ese tiempo NO cuenta en el reloj del guion) la pantalla entera (framebuffer 0 con el menú) en la primera iteración desde cada MS, a <dir>/res/<id>_mnNNNNNN.efb
 *                 (cabecera SC4E de banco_gl.c; fila 0 = la de arriba)
 *   pres=169|43   (opcional) fuerza el aspecto al arrancar por encima del .ini;  ss=K igual
 *   traza=0|1|2   como el pase R (<base>.traza.txt); 2 = una línea por segundo
 * Salida: <base>.mn.tsv (una fila por iteración) y <base>.mn.txt (el resumen: coste de ImGui con el menú abierto y cerrado, dibujos/vértices, memoria
 * —pools de vitaGL y montón antes/después de iniciar el menú—, el programa de ImGui —compilado o de la caché—, el guion seguido y el .ini resultante). */
#if defined(__vita__) && defined(SCON4_BANCO_MENU)
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <malloc.h>
#include <psp2/ctrl.h>
#include <psp2/io/fcntl.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <vitaGL.h>

#include "banco_ext.h"
#include "dff.h"
#include "gxdec.h"
#include "gxestado.h"
#include "gxgl.h"
#include "imgui_impl_vgl.h"
#include "menu_vita.h"
#include "plataforma.h"
#include "vita_opciones.h"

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

/* ---------------------------------------------------------------- el guion de pulsaciones */
typedef struct Paso { uint32_t ms, botones; } Paso;
static Paso* g_guion;
static uint32_t g_nguion;
static uint32_t botones_de(const char* s, int* mal) {
    static const struct { const char* n; uint32_t b; } N[] = {
        {"U", SCE_CTRL_UP},        {"D", SCE_CTRL_DOWN},          {"L", SCE_CTRL_LEFT},          {"R", SCE_CTRL_RIGHT},     {"X", SCE_CTRL_CROSS},
        {"O", SCE_CTRL_CIRCLE},    {"T", SCE_CTRL_TRIANGLE},      {"C", SCE_CTRL_SQUARE},        {"L1", SCE_CTRL_LTRIGGER}, {"R1", SCE_CTRL_RTRIGGER},
        {"SE", SCE_CTRL_SELECT},   {"ST", SCE_CTRL_START},
    };
    uint32_t b = 0;
    char t[16];
    while (*s && *s != ',' && *s != '\n' && *s != '\r') {
        size_t k = 0;
        unsigned i;
        int ok = 0;
        while (*s && *s != '+' && *s != ',' && *s != '\n' && *s != '\r' && k + 1 < sizeof t) t[k++] = *s++;
        t[k] = 0;
        if (*s == '+') s++;
        if (!strcmp(t, "-") || !t[0]) continue;
        for (i = 0; i < sizeof N / sizeof N[0]; i++)
            if (!strcmp(t, N[i].n)) b |= N[i].b, ok = 1;
        if (!ok) (*mal)++;
    }
    return b;
}
static int guion_poner(uint32_t ms, uint32_t b) {
    Paso* nb = (Paso*)realloc(g_guion, (g_nguion + 1u) * sizeof *g_guion);
    if (nb == NULL) return -1;
    g_guion = nb, g_guion[g_nguion].ms = ms, g_guion[g_nguion].botones = b, g_nguion++;
    return 0;
}
static int guion_linea(const char* s, int* mal) { /* «MS:BOTONES,MS:BOTONES…» */
    while (*s) {
        char* e;
        const unsigned long ms = strtoul(s, &e, 10);
        if (e == s || *e != ':') return (*mal)++, -1;
        s = e + 1;
        if (guion_poner((uint32_t)ms, botones_de(s, mal)) != 0) return -1;
        while (*s && *s != ',') s++;
        if (*s == ',') s++;
    }
    return 0;
}
static int guion_fichero(const char* ruta, int* mal) {
    FILE* f = fopen(ruta, "r");
    char l[256];
    if (f == NULL) return -1;
    while (fgets(l, sizeof l, f)) {
        char* e;
        unsigned long ms;
        if (l[0] == '#' || l[0] == '\n' || l[0] == '\r') continue;
        ms = strtoul(l, &e, 10);
        if (e == l) {
            (*mal)++;
            continue;
        }
        while (*e == '\t' || *e == ' ') e++;
        guion_poner((uint32_t)ms, botones_de(e, mal));
    }
    fclose(f);
    return 0;
}
static uint32_t guion_en(uint32_t ms) { /* la última entrada con ms ≤ ms (el guion va en orden) */
    uint32_t i, b = 0;
    for (i = 0; i < g_nguion && g_guion[i].ms <= ms; i++) b = g_guion[i].botones;
    return b;
}
static void botones_txt(uint32_t b, char* t, size_t n) {
    static const struct { const char* n; uint32_t b; } N[] = {
        {"U", SCE_CTRL_UP},  {"D", SCE_CTRL_DOWN},  {"L", SCE_CTRL_LEFT},      {"R", SCE_CTRL_RIGHT},     {"X", SCE_CTRL_CROSS},  {"O", SCE_CTRL_CIRCLE},
        {"T", SCE_CTRL_TRIANGLE}, {"C", SCE_CTRL_SQUARE}, {"L1", SCE_CTRL_LTRIGGER}, {"R1", SCE_CTRL_RTRIGGER}, {"SE", SCE_CTRL_SELECT}, {"ST", SCE_CTRL_START},
    };
    size_t k = 0;
    unsigned i;
    t[0] = 0;
    for (i = 0; i < sizeof N / sizeof N[0]; i++)
        if (b & N[i].b) k += (size_t)snprintf(t + k, k < n ? n - k : 0, "%s%s", k ? "+" : "", N[i].n);
    if (!k) snprintf(t, n, "-");
}

/* ---------------------------------------------------------------- los cortes de un prólogo (como banco_gl.c) */
typedef struct Cortes { uint32_t n, pos[512]; } Cortes;
static int prologo_visitar(void* ud, const GxRegFile* r, const GxCmd* c) {
    Cortes* ct = (Cortes*)ud;
    (void)r;
    if (c->tipo == GXDEC_BP && c->prof == 0 && c->reg == 0x52 && (c->valor & DFF_BP52_PROLOGO) && c->len == 5 && ct->n < 512u) ct->pos[ct->n++] = c->pos;
    return 0;
}

static int cmp_u32(const void* a, const void* b) {
    const uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;
    return x < y ? -1 : x > y;
}
static void percentiles(FILE* f, const char* nom, uint32_t* v, uint32_t n) {
    if (n == 0) {
        fprintf(f, "  %-12s (sin muestras)\n", nom);
        return;
    }
    qsort(v, n, sizeof *v, cmp_u32);
    fprintf(f, "  %-12s p50 %8.3f  p95 %8.3f  máx %8.3f ms  (n = %u)\n", nom, v[n / 2] / 1000.0, v[(n * 95u) / 100u] / 1000.0, v[n - 1u] / 1000.0, n);
}

static void pools(FILE* f, const char* cuando) {
    SceKernelFreeMemorySizeInfo mem = {.size = sizeof mem};
    sceKernelGetFreeMemorySize(&mem);
    fprintf(f, "memoria %s: pools de vitaGL libres KiB RAM %u VRAM %u SLOW %u BUDGET %u; montón de newlib en uso %u KiB (de %u); memoria de usuario libre %u KiB\n",
            cuando, (unsigned)(vglMemFree(VGL_MEM_RAM) / 1024u), (unsigned)(vglMemFree(VGL_MEM_VRAM) / 1024u), (unsigned)(vglMemFree(VGL_MEM_SLOW) / 1024u),
            (unsigned)(vglMemFree(VGL_MEM_BUDGET) / 1024u), (unsigned)(mallinfo().uordblks / 1024u), (unsigned)(_newlib_heap_size_user / 1024u),
            (unsigned)(mem.size_user / 1024u));
}

static int foto(const char* ruta) { /* el framebuffer 0 (960×544) antes del swap; glReadPixels de vitaGL da la fila 0 abajo */
    uint8_t* b = (uint8_t*)malloc(960u * 544u * 4u);
    uint32_t cab[4], y;
    FILE* f;
    int bien = 1;
    if (b == NULL) return -1;
    glReadPixels(0, 0, 960, 544, GL_RGBA, GL_UNSIGNED_BYTE, b);
    if ((f = fopen(ruta, "wb")) == NULL) return free(b), -1;
    memcpy(&cab[0], "SC4E", 4), cab[1] = 960, cab[2] = 544, cab[3] = 0;
    bien &= fwrite(cab, 1, sizeof cab, f) == sizeof cab;
    for (y = 0; y < 544u; y++) bien &= fwrite(b + (size_t)(543u - y) * 960u * 4u, 1, 960u * 4u, f) == 960u * 4u;
    bien &= fclose(f) == 0;
    free(b);
    return bien ? 0 : -1;
}

enum { C_ENTRADA, C_RENDER, C_BLIT, C_IMGUI, C_GLIMGUI, C_SWAP, C_FIN, C_PARED, NC };
static const char* const C_NOM[NC] = {"us_entrada", "us_render", "us_blit", "us_imgui", "us_gl_imgui", "us_swap", "us_fin", "us_pared"};

int banco_menu(const BancoCtx* ctx) {
    static Dff d;
    static GxRegFile ref;
    static GxEstado es;
    static GxGl g;
    DffRepro rp;
    GxGlCfg cfg;
    VoImagen im;
    MvCfg mc;
    char ruta[600], ini[600], txtb[300], pul[1024]; /* RKO (08/12/26 16:33) — T9.16a (A), R4: ini de 300 a 600 (aviso de truncado) */
    const int con_menu = opcion_i(ctx->arg, "menu", 1), traza_n = opcion_i(ctx->arg, "traza", 1), fin = opcion_i(ctx->arg, "fin", 1);
    const int vsync = opcion_i(ctx->arg, "vsync", 1), salir_app = opcion_i(ctx->arg, "salir", 1);
    int fondo_vivo = 0, rc, mal = 0, malg = 0, pres_forz = opcion_i(ctx->arg, "pres", 0), ss_forz = opcion_i(ctx->arg, "ss", 0);
    uint32_t nf, f = 0, it, n_it = ctx->frames, *med[2][2][NC], nmed[2][2], fotos_ms[16], n_fotos = 0, fotos_hechas = 0, n_err = 0, n_aplic = 0, n_aplic_mal = 0;
    uint8_t* est = NULL;
    uint32_t n_est;
    FILE *tsv = NULL, *txt = NULL;
    uint64_t t_ini, t_ant;
    int vs_ahora = -1;
    const uint32_t congelar = (uint32_t)opcion_i(ctx->arg, "congelar", 0);
    uint32_t f_total = 0;
    uint64_t t_fotos = 0; /* lo que tardaron las fotos: fuera del reloj del guion */
    uint32_t it_vram = 0xFFFFFFFFu;
    uint32_t max_listas = 0, max_cmds = 0, max_vtx = 0, max_idx = 0;
    memset(med, 0, sizeof med), memset(nmed, 0, sizeof nmed);
    {
        char v[16];
        if (opcion(ctx->arg, "fondo", v, sizeof v)) fondo_vivo = !strcmp(v, "vivo");
    }
    if (traza_n > 0) {
        snprintf(ruta, sizeof ruta, "%s.traza.txt", ctx->base);
        g_traza = sceIoOpen(ruta, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666);
        traza("pase MN %s «%s»: empieza", ctx->nombre, ctx->arg);
    }
    /* el guion */
    pul[0] = 0;
    if (opcion(ctx->arg, "pulsar", pul, sizeof pul)) guion_linea(pul, &malg);
    if (opcion(ctx->arg, "guion", txtb, sizeof txtb)) {
        snprintf(ruta, sizeof ruta, "%s/mn/%s.tsv", ctx->dir, txtb);
        if (guion_fichero(ruta, &malg) != 0) return ctx->pant("MN: falta %s\n", ruta), 2;
    }
    if (opcion(ctx->arg, "foto", txtb, sizeof txtb)) {
        const char* s = txtb;
        while (*s && n_fotos < 16u) {
            char* e;
            fotos_ms[n_fotos++] = (uint32_t)strtoul(s, &e, 10);
            if (e == s) break;
            s = *e == ',' ? e + 1 : e;
        }
    }
    /* las opciones (B): el .ini de PRUEBAS */
    snprintf(ruta, sizeof ruta, "%s/pruebas", ctx->dir);
    plat_mkdir(ruta);
    if (!opcion(ctx->arg, "ini", txtb, sizeof txtb)) snprintf(ini, sizeof ini, "%s/pruebas/menu.ini", ctx->dir);
    else if (strchr(txtb, ':') || strchr(txtb, '/')) snprintf(ini, sizeof ini, "%s", txtb);
    else snprintf(ini, sizeof ini, "%s/pruebas/%s.ini", ctx->dir, txtb);
    rc = vo_cargar(ini);
    traza("vo_cargar(%s) = %d «%s»", ini, rc, vo_aviso());
    banco_gl_msaa = vo_msaa_arranque();
    /* el .dff */
    snprintf(ruta, sizeof ruta, "%s/dff/%s.dff", ctx->dir, ctx->nombre);
    if ((rc = dff_abrir(&d, ruta)) != DFF_OK) return ctx->pant("MN: %s: %s (%s)\n", ruta, dff_error_nombre(rc), d.error), 2;
    if (d.tam > 0) {
        void* q = realloc(d.datos, d.tam); /* como el pase R («encoge»): en newlib, en el sitio */
        if (q != NULL && q != (void*)d.datos) return ctx->pant("MN: realloc movió la .dff al encogerla: abortado\n"), 2;
    }
    nf = d.n_frames;
    snprintf(ruta, sizeof ruta, "%s.mn.tsv", ctx->base);
    tsv = fopen(ruta, "w");
    snprintf(ruta, sizeof ruta, "%s.mn.txt", ctx->base);
    txt = fopen(ruta, "w");
    if (tsv == NULL || txt == NULL) return ctx->pant("MN: no puedo escribir %s\n", ruta), 2;
    fprintf(txt, "pase MN (el menú de la Vita sobre la imagen presentada, banco_menu.c): %s, %u frames del .dff en bucle, %u iteraciones (0 = sin fin), opciones «%s», "
                 "variante %s, vitaGL md5 %s\n",
            ctx->nombre, nf, n_it, ctx->arg, SCON4_BANCO_VARIANTE, SCON4_VITAGL_MD5);
    fprintf(txt, "opciones: %s (vo_cargar %d%s%s); MSAA del arranque %d\n", vo_ruta(), rc, vo_aviso()[0] ? ": " : "", vo_aviso(), banco_gl_msaa);
    fprintf(txt, "guion: %u entradas%s%s\n", g_nguion, malg ? " (CON NOMBRES MALOS: " : "", malg ? "ver la línea)" : "");
    fprintf(tsv, "#it\tms\tframe\tabierto\tdibujado\tbotones\tal_juego");
    for (it = 0; it < NC; it++) fprintf(tsv, "\t%s", C_NOM[it]);
    fprintf(tsv, "\tlistas\tcomandos\tvertices\tindices\tvram_kib\tmonton_kib\tpestana\tfoco\n");
    /* vitaGL */
    pools(txt, "antes de vitaGL");
    banco_gl_iniciar(ctx->pant);
    pools(txt, "tras vglInitExtended");
    {
        static char dir_gxp[600];
        snprintf(dir_gxp, sizeof dir_gxp, "%s/gxp", ctx->dir);
        plat_mkdir(dir_gxp);
        gxgl_vita_gxp_dir = dir_gxp;
    }
    memset(&gxgl_vita, 0, sizeof gxgl_vita);
    gxgl_vita_modo = 1, gxgl_vita_bc1 = 2; /* lo de H3 */
    /* el GxGl con el tamaño de las opciones (vo_imagen_tam: 960×544 16:9 o 725×544 4:3, …, y ss) */
    vo_imagen_tam(&im);
    if (pres_forz == 169 || pres_forz == 43) { /* forzado por la línea (no se guarda) */
        gxgl_tam(544.0f / 480.0f, pres_forz == 169 ? 960.0f / 544.0f : 0.0f, &im.ancho, &im.alto);
        im.esc_x = (float)im.ancho / (float)GXGL_LOG_ANCHO, im.esc_y = (float)im.alto / (float)GXGL_LOG_ALTO;
        im.ancho169 = pres_forz == 169, im.k169 = pres_forz == 169 ? (float)((640.0 / 480.0) * (double)im.alto / (double)im.ancho) : 0.0f;
    }
    if (ss_forz > 0) im.ss = ss_forz;
    memset(&cfg, 0, sizeof cfg);
    cfg.ancho = im.ancho, cfg.alto = im.alto, cfg.esc_x = im.esc_x, cfg.esc_y = im.esc_y, cfg.ancho169 = (uint8_t)im.ancho169, cfg.ss = (uint8_t)im.ss;
    cfg.pal_peq = GXGL_PALETA_PEQ, cfg.memo = 2, cfg.volcar_lote = -1, cfg.xfb = 1;
    fprintf(txt, "EFB físico %ux%u (escala %g x %g), %s, ss %d; presentación a 960x544 y blit a la pantalla en cada iteración\n", cfg.ancho, cfg.alto, (double)cfg.esc_x,
            (double)cfg.esc_y, im.ancho169 ? "16:9" : "4:3", im.ss);
    if (dff_repro_iniciar(&rp, &d, 1) != DFF_OK) return ctx->pant("MN: sin memoria (reproductor)\n"), 2;
    n_est = dff_estado_fifo(&d, DFF_ESTADO_TLUT, NULL, 0);
    if ((est = (uint8_t*)malloc(n_est ? n_est : 1u)) == NULL) return 2;
    dff_estado_fifo(&d, DFF_ESTADO_TLUT, est, n_est);
    dff_estado_regfile(&d, &ref);
    gxestado_iniciar(&es), gxestado_restaurar_registro(&es, &ref);
    traza("gxgl_iniciar %ux%u ss %d", cfg.ancho, cfg.alto, im.ss);
    if ((rc = gxgl_iniciar(&g, &cfg, &es)) != 0) {
        fprintf(txt, "gxgl_iniciar: %d %s\n", rc, g.error_txt), fclose(txt), fclose(tsv);
        return ctx->pant("MN: gxgl_iniciar %d: %s\n", rc, g.error_txt), 2;
    }
    gxestado_ancho(&es, im.ancho169, im.k169), gxestado_marcador(&es, im.marcador);
    {
        const uint64_t tp = plat_us();
        const int np = gxgl_vita_preparar_copias(&g, 0);
        fprintf(txt, "preparar copias/presentación: %d, %.1f ms\n", np, (double)(plat_us() - tp) / 1000.0);
        if (g.error) fprintf(txt, "error al preparar: %d %s\n", g.error, g.error_txt), g.error = 0, g.error_txt[0] = 0;
    }
    gxgl_frame(&g, est, n_est, &rp.mem); /* el estado inicial */
    vglSwapBuffers(GL_FALSE), glFinish();
    /* el programa del blit (y de ImGui), también con menu=0: la línea base lleva la misma presentación a la pantalla */
    {
        const int rb = ivgl_iniciar(gxgl_vita_gxp_dir, SCON4_VITAGL_MD5);
        fprintf(txt, "programa del blit/ImGui: %s en %.1f ms%s%s\n", rb != 0 ? "FALLA" : ivgl_st.de_cache ? "LEÍDO DE LA CACHÉ GXP" : "COMPILADO",
                (double)ivgl_st.us_programa / 1000.0, ivgl_st.cache_escrito ? " (escrito en la caché)" : "", ivgl_st.error);
    }
    /* el menú */
    pools(txt, "antes de iniciar el menú");
    if (con_menu) {
        const uint64_t t0 = plat_us();
        memset(&mc, 0, sizeof mc);
        mc.gxp_dir = gxgl_vita_gxp_dir, mc.vgl_md5 = SCON4_VITAGL_MD5;
        mc.fuente_px = opcion_i(ctx->arg, "fuente", 26), mc.confirmar = opcion_i(ctx->arg, "confirmar", 0), mc.mantener_ms = opcion_i(ctx->arg, "mantener", 600);
        traza("mv_iniciar");
        if (mv_iniciar(&mc) != 0) {
            fprintf(txt, "mv_iniciar FALLA: %s\n", mv_error()), fclose(txt), fclose(tsv);
            return ctx->pant("MN: mv_iniciar: %s\n", mv_error()), 2;
        }
        fprintf(txt, "menú iniciado en %.1f ms: ImGui %s, fuente %d px (atlas %ux%u RGBA8 = %u KiB de VRAM/RAM de vitaGL), programa %s en %.1f ms%s%s\n",
                (double)(plat_us() - t0) / 1000.0, mv_version(), mc.fuente_px, ivgl_st.atlas_w, ivgl_st.atlas_h, ivgl_st.atlas_w * ivgl_st.atlas_h * 4u / 1024u,
                ivgl_st.de_cache ? "LEÍDO DE LA CACHÉ GXP" : "COMPILADO", (double)ivgl_st.us_programa / 1000.0, ivgl_st.cache_mal ? " (la caché no valía)" : "",
                ivgl_st.cache_escrito ? " (escrito en la caché)" : "");
        pools(txt, "tras iniciar el menú");
    } else {
        fprintf(txt, "menu=0: sin menú ni ImGui (línea base)\n");
    }
    fflush(txt);
    ctx->pant("MN: %s en bucle; Select+Start mantenidos abren el menú%s\n", ctx->nombre, g_nguion ? " (con guion)" : "");
    {
        const uint32_t cap = n_it ? n_it : 20000u;
        for (int a = 0; a < 2; a++)
            for (int b = 0; b < 2; b++)
                for (int c = 0; c < NC; c++)
                    if ((med[a][b][c] = (uint32_t*)malloc(cap * sizeof(uint32_t))) == NULL) return 2;
    }
    t_ini = t_ant = plat_us();
    for (it = 0; n_it == 0 || it < n_it; it++) {
        uint32_t m[NC], b, al_juego, ms;
        uint64_t t0, t1, t2, t3, t4, t5, t6;
        int abierto, dibujado = 0;
        SceCtrlData c;
        char bt[64], bj[64];
        memset(m, 0, sizeof m);
        ctx->despierta();
        t0 = plat_us();
        ms = (uint32_t)((t0 - t_ini - t_fotos) / 1000u); /* el reloj del guion SIN las fotos (una foto tarda ≈ 3 s: entrega 1) */
        /* 1. la entrada */
        memset(&c, 0, sizeof c);
        sceCtrlPeekBufferPositive(0, &c, 1);
        b = c.buttons | guion_en(ms);
        /* RKO (10/12/26 10:41) — T9.16b (A), R1: la regla de vm_estado_de_ctrl (los 4 a 0 = sin modo analógico → centro); un eje solo a 0 es el tope */
        if (!c.lx && !c.ly && !c.rx && !c.ry) c.lx = c.ly = c.rx = c.ry = 128;
        al_juego = con_menu ? mv_entrada(b, c.lx, c.ly, t0) : b;
        abierto = con_menu && mv_abierto();
        t1 = plat_us();
        /* el vsync: con el menú abierto y el juego quieto, a 60 Hz (si vsync=1) */
        {
            const int quiero = vsync ? 1 : 0;
            if (quiero != vs_ahora) vglWaitVblankStart(quiero ? GL_TRUE : GL_FALSE), vs_ahora = quiero;
        }
        /* 2. el juego (un frame del .dff) */
        if ((!abierto || fondo_vivo) && (congelar == 0 || f_total < congelar)) {
            const uint8_t* p;
            uint32_t n, k;
            static GxDec tmp;
            Cortes ct;
            if (f >= nf) { /* otra vuelta: el reproductor desde el principio, el MISMO GxGl */
                dff_repro_cerrar(&rp);
                if (dff_repro_iniciar(&rp, &d, 1) != DFF_OK) {
                    mal = 1;
                    break;
                }
                f = 0;
            }
            ct.n = 0;
            tmp = es.dec;
            gxdec_run(&tmp, d.frames[f].fifo, d.frames[f].fifo_tam, prologo_visitar, &ct);
            if (ct.n) {
                const int ta = rp.texturas_antes;
                uint32_t ini0 = 0;
                rp.texturas_antes = 0;
                dff_repro_frame(&rp, f);
                for (k = 0; k < ct.n; k++) {
                    dff_repro_hasta(&rp, ct.pos[k]);
                    gxestado_ancho(&es, g.cfg.ancho169, im.k169);
                    gxgl_frame(&g, d.frames[f].fifo + ini0, ct.pos[k] - ini0, &rp.mem);
                    ini0 = ct.pos[k] + 5u;
                }
                dff_repro_hasta(&rp, d.frames[f].fifo_tam);
                rp.texturas_antes = ta;
                p = d.frames[f].fifo + ini0, n = d.frames[f].fifo_tam - ini0;
            } else {
                dff_repro_frame_entero(&rp, f, &p, &n);
            }
            gxestado_ancho(&es, g.cfg.ancho169, im.k169);
            if ((rc = gxgl_frame(&g, p, n, &rp.mem)) != 0) traza("it%u f%u: gxgl_frame rc %d", it, f, rc);
            gxgl_presentar(&g, 960u, 544u, 0, NULL);
            dibujado = 1, f++, f_total++;
        }
        t2 = plat_us();
        /* 3. la imagen presentada a la pantalla */
        ivgl_blit(g.pant_tex);
        t3 = plat_us();
        /* 4. el menú, encima, solo en la pantalla */
        if (con_menu) mv_dibujar((float)((t0 - t_ant) / 1e6));
        t4 = plat_us();
        if (fotos_hechas < n_fotos && ms >= fotos_ms[fotos_hechas]) {
            snprintf(ruta, sizeof ruta, "%s/res/%s_mn%06u.efb", ctx->dir, ctx->nombre, (unsigned)ms);
            traza("foto %s", ruta);
            {
                const uint64_t tf = plat_us();
                const int rf = foto(ruta);
                t_fotos += plat_us() - tf;
                fprintf(txt, "foto a %u ms (iteración %u, menú %s, pestaña «%s», foco «%s»): %s (%.0f ms)\n", ms, it, abierto ? "abierto" : "cerrado",
                        abierto ? mv_pestana() : "", abierto ? mv_foco() : "", rf == 0 ? ruta : "FALLA", (double)(plat_us() - tf) / 1000.0);
            }
            fotos_hechas++;
        }
        /* (la foto queda fuera de las medidas: pared = entrada + render + blit + menú + swap + fin) */
        /* RKO (08/12/26 16:38) — T9.16a (A), R1 (BLOQUEANTE del revisor): el blit y el menú dejan el framebuffer 0, el viewport de 960×544 y el scissor
         * apagado, y gxgl NO pone ni el viewport ni el scissor al empezar el frame (gxgl.c:2093-2095): se dejan como gxgl_presentar al acabar (gxgl.c:2596-2599:
         * el EFB, VPW(ancho) × alto y el scissor encendido) o el frame siguiente pinta con 960×544 dentro de un EFB de 725×544 (el 4:3 de la entrega 2 salía
         * ampliado y cortado). Después de la foto (lee el framebuffer enlazado: el 0) y antes del swap; el swap de vitaGL es del framebuffer 0 sin enlazarlo */
        glBindFramebuffer(GL_FRAMEBUFFER, g.fbo);
        glViewport(0, 0, (GLsizei)(g.cfg.ancho + (g.cfg.ancho & 1u)), (GLsizei)g.cfg.alto);
        glEnable(GL_SCISSOR_TEST);
        /* 5. el swap */
        {
            const uint64_t ts = plat_us();
            vglSwapBuffers(GL_FALSE);
            t5 = plat_us();
            if (fin) glFinish();
            t6 = plat_us();
            m[C_SWAP] = (uint32_t)(t5 - ts), m[C_FIN] = (uint32_t)(t6 - t5);
        }
        if (g.error) {
            if (n_err < 10u) fprintf(txt, "ERROR de gxgl en la iteración %u: %d %s\n", it, g.error, g.error_txt);
            n_err++, g.error = 0, g.error_txt[0] = 0;
        }
        m[C_ENTRADA] = (uint32_t)(t1 - t0), m[C_RENDER] = (uint32_t)(t2 - t1), m[C_BLIT] = (uint32_t)(t3 - t2);
        m[C_IMGUI] = abierto ? mv_est.us_imgui : 0, m[C_GLIMGUI] = abierto ? mv_est.us_gl : 0;
        (void)t4;
        m[C_PARED] = (uint32_t)(t4 - t0) + m[C_SWAP] + m[C_FIN];
        /* 6. al cerrar el menú: lo de «al cerrar» y guardar */
        if (con_menu && mv_cerrado()) {
            const int ra = vo_imagen_aplicar(&g, &es);
            const int rg = vo_guardar();
            if (ra == 1) {
                n_aplic++;
                vo_imagen_tam(&im); /* k169 del aspecto nuevo para los frames siguientes */
            } else if (ra < 0) {
                n_aplic_mal++;
            }
            fprintf(txt, "cierre del menú (iteración %u, %u ms): vo_imagen_aplicar %d (EFB ahora %ux%u, ss %u, %s), vo_guardar %d%s%s\n", it, ms, ra, g.cfg.ancho,
                    g.cfg.alto, (unsigned)g.ss, g.cfg.ancho169 ? "16:9" : "4:3", rg, vo_aviso()[0] ? "; aviso: " : "", vo_aviso());
            {
                const VoDiag* dg = vo_diag();
                fprintf(txt, "  vo_diag: aplicados %u, fallidos %u; VRAM libre antes/después del último cambio %u/%u KiB; %u µs de CPU\n", dg->aplicados, dg->fallidos,
                        dg->vram_antes_kib, dg->vram_despues_kib, dg->us_ultimo);
            }
            it_vram = it + 30u; /* la VRAM libre 30 iteraciones después (vitaGL libera en diferido) */
            traza("cierre del menú: aplicar %d guardar %d", ra, rg);
            fflush(txt);
        }
        /* la fila y las medidas */
        botones_txt(b, bt, sizeof bt), botones_txt(al_juego, bj, sizeof bj);
        {
            const uint32_t vk = (uint32_t)(vglMemFree(VGL_MEM_VRAM) / 1024u), mk = (uint32_t)(mallinfo().uordblks / 1024u);
            fprintf(tsv, "%u\t%u\t%u\t%d\t%d\t%s\t%s", it, ms, dibujado ? f - 1u : 0xFFFFFFFFu, abierto, dibujado, bt, bj);
            for (int k = 0; k < NC; k++) fprintf(tsv, "\t%u", m[k]);
            fprintf(tsv, "\t%u\t%u\t%u\t%u\t%u\t%u\t%s\t%s\n", abierto ? mv_est.listas : 0u, abierto ? mv_est.comandos : 0u, abierto ? mv_est.vertices : 0u,
                    abierto ? mv_est.indices : 0u, vk, mk, abierto ? mv_pestana() : "", abierto ? mv_foco() : "");
        }
        if (abierto) {
            if (mv_est.listas > max_listas) max_listas = mv_est.listas;
            if (mv_est.comandos > max_cmds) max_cmds = mv_est.comandos;
            if (mv_est.vertices > max_vtx) max_vtx = mv_est.vertices;
            if (mv_est.indices > max_idx) max_idx = mv_est.indices;
        }
        if (it >= 2u) { /* las 2 primeras fuera (arranque) */
            const uint32_t cap = n_it ? n_it : 20000u;
            if (nmed[abierto][dibujado] < cap) {
                for (int k = 0; k < NC; k++) med[abierto][dibujado][k][nmed[abierto][dibujado]] = m[k];
                nmed[abierto][dibujado]++;
            }
        }
        if (it == it_vram) fprintf(txt, "  VRAM libre de vitaGL 30 iteraciones tras el último cierre (iteración %u): %u KiB\n", it, (unsigned)(vglMemFree(VGL_MEM_VRAM) / 1024u));
        if (traza_n >= 2 && (it % 60u) == 0u) traza("it%u %u ms: abierto %d dibujado %d pared %u us", it, ms, abierto, dibujado, m[C_PARED]), fflush(tsv);
        t_ant = t0;
        if (con_menu && mv_salir_pedido()) {
            fprintf(txt, "«Salir del port» confirmado en la iteración %u (%u ms)\n", it, ms);
            traza("salir pedido");
            it++;
            break;
        }
    }
    /* el resumen */
    fprintf(txt, "iteraciones: %u; frames del .dff dibujados en total: %u; aperturas %u, cierres %u; aplicados al cerrar %u (fallidos %u); errores de gxgl %u\n", it,
            nmed[0][1] + nmed[1][1], mv_est.aperturas, mv_est.cierres, n_aplic, n_aplic_mal, n_err);
    {
        static const char* const NOM[2][2] = {{"MENÚ CERRADO, juego quieto (congelar=N: el blit solo)", "MENÚ CERRADO (juego + blit)"}, {"MENÚ ABIERTO, juego quieto (blit + menú)", "MENÚ ABIERTO sobre el juego (fondo=vivo)"}};
        for (int a = 0; a < 2; a++)
            for (int bb = 0; bb < 2; bb++) {
                if (!nmed[a][bb]) continue;
                fprintf(txt, "%s: %u iteraciones (sin las 2 primeras), ms:\n", NOM[a][bb], nmed[a][bb]);
                for (int k = 0; k < NC; k++) percentiles(txt, C_NOM[k], med[a][bb][k], nmed[a][bb]);
            }
    }
    fprintf(txt, "ImGui con el menú abierto, máximos por frame: %u listas, %u comandos de dibujo (glDrawElements), %u vértices, %u índices\n", max_listas, max_cmds, max_vtx,
            max_idx);
    pools(txt, "al acabar");
    fflush(txt);
    if (con_menu) { /* el .ini resultante */
        FILE* fi = fopen(vo_ruta(), "r");
        char l[256];
        fprintf(txt, "---- %s ----\n", vo_ruta());
        if (fi == NULL) fprintf(txt, "(no existe)\n");
        else {
            while (fgets(l, sizeof l, fi)) fputs(l, txt);
            fclose(fi);
        }
        fprintf(txt, "---- fin ----\n");
    }
    fprintf(txt, "%s\n", mal ? "CON ERROR" : "bien");
    fclose(tsv), fclose(txt);
    traza("fin del pase MN");
    if (g_traza >= 0) sceIoClose(g_traza), g_traza = -1;
    ctx->pant("\nMN: %u iteraciones, aperturas %u%s\n", it, mv_est.aperturas, mv_salir_pedido() ? ", salir pedido" : "");
    {
        const int salir = con_menu && mv_salir_pedido();
        if (con_menu) mv_cerrar();
        ivgl_cerrar();
        gxgl_cerrar(&g);
        gxestado_cerrar(&es);
        dff_repro_cerrar(&rp);
        dff_cerrar(&d);
        free(est), free(g_guion), g_guion = NULL, g_nguion = 0;
        for (int a = 0; a < 2; a++)
            for (int bb = 0; bb < 2; bb++)
                for (int k = 0; k < NC; k++) free(med[a][bb][k]);
        if (salir && salir_app) banco_salir_pedido = 1; /* banco.c: el .resumen.txt y plat_salir */
    }
    return mal ? 2 : 0;
}
#else
typedef int banco_menu_solo_vita;
#endif
