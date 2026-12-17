/* RKO (10/12/26 08:05) — T9.16b (A): el pase «VV» de scon4-banco: el VISOR DE ENTRENAMIENTO (cajas de golpe, esferas de recepción, panel de frame data e
 * historial: visor_sobre.cpp y visor_paneles.cpp del PC, sin cambios) con el JUEGO VIVO, el menú de la Vita encima (pestañas Visor, Colores, Mandos…) y el
 * ORÁCULO «lo que dibuja el visor en la Vita = en el PC». Diseño aprobado (build/t916b/AVISOS.md, orq 10/12/26 07:58; visor_vita.h).
 *
 * escenarios.txt: «<nombre> <iso> <frames> VV [opciones]»: un pase de JUEGO como T/L (la grabación esc/<nombre>.tsv, hasta <frames> frames lógicos) con:
 *  - en cada COPIA al XFB (un diagnóstico de gxfifo, como la ventana del PC: ventana.c), la FIFO del frame por el estado de GX (la cámara del visor:
 *    proyección y viewport de XF), vs_cierre (la instantánea de la imagen), el oráculo y, en la Vita, la imagen: el fondo (negro, o un frame de la .dff
 *    de la MISMA grabación: fondo=dff) + ImGui (las capas del visor y el menú) + swap;
 *  - en cada FRAME LÓGICO (gos_visor_despues, como iz_logico del PC): visor_leer + vp_logico, el oráculo del panel y, en la Vita, el mando: Select+Start
 *    mantenidos abren el menú; ABIERTO, el juego se queda quieto dentro de este gancho (el menú a 60 Hz sobre la última imagen) hasta cerrarlo; al
 *    cerrar, vo_guardar y vm_guardar (dos veces + relanzar: las líneas de la entrega).
 * Opciones (5.ª columna y siguientes; van en el nombre de los resultados, como MN):
 *   visor=0      sin visor ni nada de esto: la FIFO se descarta como en T/L (la línea base del coste)
 *   capas=LISTA  las capas al arrancar: «cajas», «panel», «historial» con «+», «todo» o «nada» (por defecto, las del .ini)
 *   cam=est|trad el estado de GX para la cámara: gxestado_frame sin visitante (por defecto: más barato) o gxtrad_frame con un sumidero que descarta (EL
 *                MISMO recorrido que la ventana del PC)
 *   oraculo=1    <base>.oraculo.txt (visor_vita.h: la cámara y cada caja/esfera en píxeles lógicos del EFB por imagen, el panel por frame lógico)
 *   dibujar=0    sin el frame de ImGui con el menú cerrado (bisección; la cámara, el cierre y el oráculo siguen)   dump=F,…  SCON4_PAD_DUMP
 *   ls=1         SCON4_PAD_LOG + comparación con ref/<nombre>.frames, como L (el contrato de sobre.h: el visor no cambia el juego) [banco.c]
 *   ancho=169|43 la cámara (gxestado_ancho) y el marco como el 16:9 o el 4:3 de la Vita (por defecto, el del .ini; con oraculo=1, 43 si no se dice)
 *   (solo Vita) fotoc=COPIA,… (fotos de esas copias, deterministas; res/<base>_cNNNNNN.efb)  fondo=negro|dff  dff=NOMBRE (<dir>/dff/NOMBRE.dff, por defecto <nombre>_vv)  desde=COPIA (la copia del frame 0 de la .dff)
 *   (solo Vita) ini=NOMBRE (<dir>/pruebas/NOMBRE.ini; por defecto pruebas/visor.ini)  mandos=NOMBRE (<dir>/pruebas/NOMBRE.ini; por defecto
 *               pruebas/mandos.ini)  guion=NOMBRE (mn/NOMBRE.tsv)  pulsar=GUION  foto=MS,…  vsync=0|1 (con el menú cerrado; 0 por defecto)  fin=0|1
 *               vivo=1 (el mando de la Vita al juego: SCON4_PAD_LIVE=1 con el lector de vita_mandos.h; sin él, la grabación)  ext2=0|1 (1 por defecto)
 *               congelar=F,… (e3: el juego se para en esos frames lógicos, con la última imagen, hasta pulsar ○; el menú se puede abrir)
 *               reloj=FRAME (el reloj de guion=, pulsar= y foto= empieza al llegar a ese frame lógico; por defecto, el 1.º)
 *               fuente=PX  confirmar=0|1|2  mantener=MS  salir=0|1
 * Salida: <base>.vv.tsv (una fila por copia: tiempos y dibujos) y <base>.vv.txt (resumen: coste del visor por frame, dibujos/vértices, orígenes de la
 * cámara, memoria, fotos, el .ini y el mandos.ini resultantes); <base>.oraculo.txt con oraculo=1. En Linux (banco del oráculo, SCON4_BANCO_VISOR) solo
 * lo que no dibuja: estado, vs_cierre, vp_logico y el oráculo. */
#if defined(SCON4_BANCO_VISOR)
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "guest/gmem.h" /* GMEM_HOST_BASE */
#include "guest/gxfifo.h" /* gxfifo_modo, gxfifo_expandir (T9.16b-e2: O1 diferido) */
#include "gxdec.h"
#include "gxestado.h"
#include "gxtrad.h"
#include "os/gos_host.h"
#include "os/gxfifo_entorno.h"
#include "plataforma.h"
#include "visor_vita.h"
#include "entreno.h" /* eo_opciones, eo_mutables: las capas */
#include "visor2d.h" /* VISOR_CAPA_* */

#if defined(__vita__)
#include <malloc.h>
#include <psp2/ctrl.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <vitaGL.h>

#include "banco_ext.h"
#include "dff.h"
#include "vita_opciones.h"
#include "gxgl.h"
#include "imgui_impl_vgl.h"
#include "menu_vita.h"
#include "vita_mandos.h"
extern unsigned int _newlib_heap_size_user; /* banco.c */
#endif

extern void (*gos_visor_despues)(void); /* os/pad.c */

#define VV_MEM1 0x01800000u
#define VV_LOGICO 0x80223460u /* GameState+0x34 (como VENTANA_LOGICO de ventana.c) */
#define VV_ESCENA 0x80223470u

static uint32_t rd32(uint32_t a) {
    const uint8_t* q = (const uint8_t*)GMEM_HOST_BASE + (a & 0x3FFFFFFFu);
    return (uint32_t)q[0] << 24 | (uint32_t)q[1] << 16 | (uint32_t)q[2] << 8 | q[3];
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

/* ---------------------------------------------------------------- el estado del pase */
enum { M_ESTADO, M_CIERRE, M_FONDO, M_IMGUI, M_SWAP, M_FIN, M_COPIA, NM };
static const char* const M_NOM[NM] = {"us_estado", "us_cierre", "us_fondo", "us_imgui", "us_swap", "us_fin", "us_copia"};
static struct {
    int activo, cam_trad, ancho169, oraculo;
    int fifo_activa, dibujar;   /* e2: la FIFO en búfer (si no, descartar: coste cero con todo apagado); dibujar=0: sin ImGui (bisección del montón) */
    uint32_t apagados, encendidos; /* e2: cambios de la FIFO a descartar / a búfer */
    float k169;
    char base[600], dir[600], arg[384]; /* T9.16b (A), R5: como Pase.arg (banco.c) */
    void (*pant)(const char* fmt, ...);
    FILE *orac, *tsv;
    uint32_t copias, logicos, cap, n;
    uint32_t* med[NM];
    uint32_t origen[4];         /* copias de combate (escena 6) por VsCamara.origen (0 = sin cámara válida) */
    uint32_t err_gx, rc_gx_primero;
    uint64_t us_logico, us_logico_max; /* visor_leer + vp_logico (+ oráculo del panel) */
    uint32_t max_listas, max_cmds, max_vtx;
} V;
static GxTrad g_tr; /* solo su es (cam=est) o entero (cam=trad: el sumidero descarta) */
static void descartar(void* ud, const void* d, uint32_t n) { (void)ud, (void)d, (void)n; }
/* RKO (10/12/26 09:00) — T9.16b (A), e2: ¿hace falta el visor? Con todas las capas apagadas (y sin oráculo) NO: la FIFO pasa a descartar (como T/L: ni
 * bytes ni diagnóstico ni estado de GX) y el frame lógico no lee nada; el menú sigue (su mando va aparte). El contrato de sobre.h: apagado = coste cero. */
/* RKO (10/12/26 10:41) — T9.16b (A), R2: en la Vita solo cuentan las cajas (panel e historial no se dibujan ni salen en el menú: si un .ini los trae,
 * «Cajas = no» tiene que apagar de verdad). En Linux (el banco del oráculo), todas. */
#if defined(__vita__)
#define VV_CAPAS_VIVAS ((unsigned)VISOR_CAPA_CAJAS)
#else
#define VV_CAPAS_VIVAS (~0u)
#endif
static int visor_hace_falta(void) { return V.oraculo || (eo_opciones()->capas & VV_CAPAS_VIVAS) != 0; }

static unsigned capas_de(const char* s) {
    unsigned c = 0;
    if (!strcmp(s, "todo")) return VISOR_CAPA_CAJAS | VISOR_CAPA_PANEL | VISOR_CAPA_HISTORIAL;
    if (strstr(s, "cajas")) c |= VISOR_CAPA_CAJAS;
    if (strstr(s, "panel")) c |= VISOR_CAPA_PANEL;
    if (strstr(s, "historial")) c |= VISOR_CAPA_HISTORIAL;
    return c;
}

/* ================================================================= la Vita: la imagen, el menú, el mando ===== */
#if defined(__vita__)
typedef struct Paso { uint32_t ms, botones; } Paso;
static struct {
    int menu_ok, fondo_dff, vsync, fin, vivo, salir_app, hay_img_dff;
    uint32_t desde, nf, f;         /* fondo=dff: la copia del frame 0, frames y el siguiente que toca */
    char ini[600], mandos[600];
    Paso* guion;
    uint32_t nguion;
    uint32_t fotos_ms[16], n_fotos, fotos_hechas;
    uint32_t fotos_c[16], n_fotos_c, fotos_c_hechas; /* fotoc=: por número de copia (deterministas, para comparar entre corridas) */
    uint64_t t_ini, t_fotos, t_dib;
    uint32_t cong[8], ncong, icong, raw; /* e3: congelar=F,…: el juego se para en esos frames lógicos hasta ○ (la prueba del usuario); raw = el mando + guion */
    int congelado;
    uint32_t reloj_desde; /* reloj=FRAME: el reloj del guion y de foto= empieza en ese frame lógico (antes, guion vacío); 0 = al enganchar */
    int reloj_ok;
    uint32_t al_juego;
    uint8_t lx, ly, rx, ry;
    int vs_ahora;
    uint32_t cierres, aperturas_ini;
    FILE* txt;
    /* la .dff */
    Dff d;
    DffRepro rp;
    GxRegFile ref;
    GxEstado es;
    GxGl g;
    VoImagen im;
    uint8_t* est;
    uint32_t n_est;
} W;

static uint32_t botones_de(const char* s, int* mal) {
    static const struct { const char* n; uint32_t b; } N[] = {
        {"U", SCE_CTRL_UP},          {"D", SCE_CTRL_DOWN},       {"L", SCE_CTRL_LEFT},     {"R", SCE_CTRL_RIGHT},  {"X", SCE_CTRL_CROSS},
        {"O", SCE_CTRL_CIRCLE},      {"T", SCE_CTRL_TRIANGLE},   {"C", SCE_CTRL_SQUARE},   {"SE", SCE_CTRL_SELECT}, {"ST", SCE_CTRL_START},
        {"L1", 0x400u},              {"R1", 0x800u},             {"L2", 0x100u},           {"R2", 0x200u},          {"L3", 0x2u}, {"R3", 0x4u},
        {"TT", VM_CTRL_TRASERO}, /* RKO (10/12/26 10:02) — T9.16b (B): el táctil trasero simulado (vita_mandos.h) */
    }; /* con ext2 (vita_mandos.h): L1/R1 = 0x400/0x800, L2/R2 = 0x100/0x200, L3/R3 = 0x2/0x4; con ext2=0, L1/R1 = SCE_CTRL_L/RTRIGGER (0x100/0x200) */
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
            if (!strcmp(t, N[i].n)) b |= vm_ext2() || (N[i].b & 0xC00u) == 0 ? N[i].b : N[i].b >> 2, ok = 1; /* ext2=0: L1/R1 → 0x100/0x200 */
        if (!ok) (*mal)++;
    }
    return b;
}
static int guion_poner(uint32_t ms, uint32_t b) {
    Paso* nb = (Paso*)realloc(W.guion, (W.nguion + 1u) * sizeof *W.guion);
    if (nb == NULL) return -1;
    W.guion = nb, W.guion[W.nguion].ms = ms, W.guion[W.nguion].botones = b, W.nguion++;
    return 0;
}
static void guion_linea(const char* s, int* mal) {
    while (*s) {
        char* e;
        const unsigned long ms = strtoul(s, &e, 10);
        if (e == s || *e != ':') {
            (*mal)++;
            return;
        }
        s = e + 1;
        if (guion_poner((uint32_t)ms, botones_de(s, mal)) != 0) return;
        while (*s && *s != ',') s++;
        if (*s == ',') s++;
    }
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
static uint32_t guion_en(uint32_t ms) {
    uint32_t i, b = 0;
    if (!W.reloj_ok) return 0;
    for (i = 0; i < W.nguion && W.guion[i].ms <= ms; i++) b = W.guion[i].botones;
    return b;
}
static uint32_t reloj_ms(uint64_t ahora) { return W.reloj_ok ? (uint32_t)((ahora - W.t_ini - W.t_fotos) / 1000u) : 0u; }

/* el mando + el guion → mv_entrada (Select+Start; con el menú abierto, nada al juego) */
static void leer_mando(void) {
    SceCtrlData c;
    const uint64_t ahora = plat_us();
    uint32_t b;
    memset(&c, 0, sizeof c);
    if (!W.reloj_ok && rd32(VV_LOGICO) >= W.reloj_desde) {
        W.reloj_ok = 1, W.t_ini = ahora, W.t_fotos = 0;
        fprintf(W.txt, "reloj del guion en marcha en el frame lógico %u\n", (unsigned)rd32(VV_LOGICO));
    }
    if (vm_ext2()) sceCtrlPeekBufferPositiveExt2(0, &c, 1);
    else sceCtrlPeekBufferPositive(0, &c, 1);
    b = c.buttons | vm_trasero_leer() | guion_en(reloj_ms(ahora)); /* RKO (10/12/26 10:02) — T9.16b (B): + el táctil trasero (0 en la PSTV) */
    /* RKO (10/12/26 10:41) — T9.16b (A), R1: la regla de vm_estado_de_ctrl (los 4 a 0 = sin modo analógico → centro); un eje solo a 0 es el tope */
    W.lx = c.lx, W.ly = c.ly, W.rx = c.rx, W.ry = c.ry;
    if (!W.lx && !W.ly && !W.rx && !W.ry) W.lx = W.ly = W.rx = W.ry = 128;
    W.raw = b;
    W.al_juego = W.menu_ok ? mv_entrada(b, W.lx, W.ly, ahora) : b;
}
static void leer_host(void* a) {
    (void)a;
    leer_mando();
}
/* vivo=1: la fuente «vivo» de vita_mandos.h pide la fila del juego aquí (en la corrutina del juego: el mando y mv_entrada, en la pila del host) */
static void lector(uint32_t* botones, uint8_t* lx, uint8_t* ly, uint8_t* rx, uint8_t* ry) {
    gos_host_call(leer_host, NULL);
    *botones = W.al_juego, *lx = W.lx, *ly = W.ly, *rx = W.rx, *ry = W.ry;
}

static void pools(FILE* f, const char* cuando) {
    SceKernelFreeMemorySizeInfo mem = {.size = sizeof mem};
    sceKernelGetFreeMemorySize(&mem);
    fprintf(f, "memoria %s: pools de vitaGL libres KiB RAM %u VRAM %u; montón de newlib en uso %u KiB (de %u); memoria de usuario libre %u KiB\n", cuando,
            (unsigned)(vglMemFree(VGL_MEM_RAM) / 1024u), (unsigned)(vglMemFree(VGL_MEM_VRAM) / 1024u), (unsigned)(mallinfo().uordblks / 1024u),
            (unsigned)(_newlib_heap_size_user / 1024u), (unsigned)(mem.size_user / 1024u));
}

static int foto(const char* ruta) { /* como banco_menu.c: el framebuffer 0 (960×544) antes del swap */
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

/* el frame de ImGui de mv_dibujar: las capas del visor (debajo del menú) */
static uint32_t g_logico_img;
static int32_t g_escena_img;
static void sobre(void* ud) {
    SobreMarco m;
    (void)ud;
    vvv_marco(&m, V.ancho169, mv_abierto(), g_logico_img, g_escena_img);
    vvv_capas = eo_opciones()->capas;
    vvv_dibujar(&m);
    if (W.congelado && !mv_abierto()) { /* e3: el aviso de la pausa de congelar= (abajo, centrado) */
        char t[96];
        snprintf(t, sizeof t, "PAUSA (frame %u):  O sigue   Select+Start: menu", (unsigned)g_logico_img);
        vvv_aviso(t);
    }
}

/* los cortes de un prólogo de la .dff (como banco_menu.c y banco_gl.c) */
typedef struct Cortes { uint32_t n, pos[512]; } Cortes;
static int prologo_visitar(void* ud, const GxRegFile* r, const GxCmd* c) {
    Cortes* ct = (Cortes*)ud;
    (void)r;
    if (c->tipo == GXDEC_BP && c->prof == 0 && c->reg == 0x52 && (c->valor & DFF_BP52_PROLOGO) && c->len == 5 && ct->n < 512u) ct->pos[ct->n++] = c->pos;
    return 0;
}
static void dff_un_frame(void) { /* el frame W.f de la .dff con gxgl y su presentación a 960×544 */
    const uint8_t* p;
    uint32_t n, k;
    static GxDec tmp;
    Cortes ct;
    ct.n = 0;
    tmp = W.es.dec;
    gxdec_run(&tmp, W.d.frames[W.f].fifo, W.d.frames[W.f].fifo_tam, prologo_visitar, &ct);
    if (ct.n) {
        const int ta = W.rp.texturas_antes;
        uint32_t ini0 = 0;
        W.rp.texturas_antes = 0;
        dff_repro_frame(&W.rp, W.f);
        for (k = 0; k < ct.n; k++) {
            dff_repro_hasta(&W.rp, ct.pos[k]);
            gxestado_ancho(&W.es, W.g.cfg.ancho169, W.im.k169);
            gxgl_frame(&W.g, W.d.frames[W.f].fifo + ini0, ct.pos[k] - ini0, &W.rp.mem);
            ini0 = ct.pos[k] + 5u;
        }
        dff_repro_hasta(&W.rp, W.d.frames[W.f].fifo_tam);
        W.rp.texturas_antes = ta;
        p = W.d.frames[W.f].fifo + ini0, n = W.d.frames[W.f].fifo_tam - ini0;
    } else {
        dff_repro_frame_entero(&W.rp, W.f, &p, &n);
    }
    gxestado_ancho(&W.es, W.g.cfg.ancho169, W.im.k169);
    gxgl_frame(&W.g, p, n, &W.rp.mem);
    gxgl_presentar(&W.g, 960u, 544u, 0, NULL);
    W.f++;
}

/* el fondo: la última imagen de la .dff (si la hay) o negro */
static void fondo(int64_t copia, int nuevo) {
    if (W.fondo_dff && nuevo && copia >= (int64_t)W.desde && W.f < W.nf && copia == (int64_t)W.desde + W.f) {
        dff_un_frame();
        W.hay_img_dff = 1;
    } else if (W.fondo_dff && nuevo && W.hay_img_dff && copia >= (int64_t)W.desde + W.nf) {
        W.hay_img_dff = 0; /* pasado el tramo de la .dff: negro */
    }
    if (W.hay_img_dff) {
        ivgl_blit(W.g.pant_tex);
    } else {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glViewport(0, 0, 960, 544);
        glDisable(GL_SCISSOR_TEST);
        glClearColor(0.f, 0.f, 0.f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT);
    }
}

/* una imagen en la pantalla: fondo + ImGui (visor y menú) + foto + swap. m (si no es NULL) recibe los tiempos. */
static void imagen(int64_t copia, int nuevo, uint32_t* m) {
    uint64_t t0 = plat_us(), t1, t2, t3, t4;
    char ruta[1400];
    const int quiero = mv_abierto() || W.congelado ? 1 : W.vsync;
    if (quiero != W.vs_ahora) vglWaitVblankStart(quiero ? GL_TRUE : GL_FALSE), W.vs_ahora = quiero;
    fondo(copia, nuevo);
    t1 = plat_us();
    /* el contrato de sobre.h: con todas las capas apagadas y el menú cerrado, ni el frame de ImGui */
    /* T9.16b (A), R2: en la Vita, solo las cajas */
    if (W.menu_ok && (mv_abierto() || ((eo_opciones()->capas & VV_CAPAS_VIVAS) != 0 && V.dibujar))) mv_dibujar(W.t_dib ? (float)((t0 - W.t_dib) / 1e6) : 1.0f / 60.0f);
    W.t_dib = t0;
    t2 = plat_us();
    if (W.reloj_ok && W.fotos_hechas < W.n_fotos && reloj_ms(t2) >= W.fotos_ms[W.fotos_hechas]) {
        const uint32_t ms = reloj_ms(t2);
        snprintf(ruta, sizeof ruta, "%s/res/%s_vv%06u.efb", V.dir, strrchr(V.base, '/') ? strrchr(V.base, '/') + 1 : V.base, (unsigned)ms);
        {
            const uint64_t tf = plat_us();
            const int rf = foto(ruta);
            W.t_fotos += plat_us() - tf;
            fprintf(W.txt, "foto a %u ms (copia %lld, frame lógico %u, menú %s, pestaña «%s», foco «%s», capas %u): %s (%.0f ms)\n", ms, (long long)copia,
                    (unsigned)g_logico_img, mv_abierto() ? "abierto" : "cerrado", mv_abierto() ? mv_pestana() : "", mv_abierto() ? mv_foco() : "",
                    eo_opciones()->capas, rf == 0 ? ruta : "FALLA", (double)(plat_us() - tf) / 1000.0);
        }
        W.fotos_hechas++;
        t2 = plat_us();
    }
    while (nuevo && W.fotos_c_hechas < W.n_fotos_c && copia >= (int64_t)W.fotos_c[W.fotos_c_hechas]) {
        snprintf(ruta, sizeof ruta, "%s/res/%s_c%06u.efb", V.dir, strrchr(V.base, '/') ? strrchr(V.base, '/') + 1 : V.base, (unsigned)copia);
        {
            const uint64_t tf = plat_us();
            const int rf = copia == (int64_t)W.fotos_c[W.fotos_c_hechas] ? foto(ruta) : -1;
            W.t_fotos += plat_us() - tf;
            fprintf(W.txt, "foto de la copia %u (frame lógico %u, capas %u, fondo %s): %s\n", (unsigned)W.fotos_c[W.fotos_c_hechas], (unsigned)g_logico_img,
                    eo_opciones()->capas, W.hay_img_dff ? "dff" : "negro", rf == 0 ? ruta : "FALLA (o copia saltada)");
        }
        W.fotos_c_hechas++;
        t2 = plat_us();
    }
    /* R1 de T9.16a: gxgl no repone FBO, viewport ni scissor al empezar su frame: se dejan como gxgl_presentar */
    if (W.fondo_dff) {
        glBindFramebuffer(GL_FRAMEBUFFER, W.g.fbo);
        glViewport(0, 0, (GLsizei)(W.g.cfg.ancho + (W.g.cfg.ancho & 1u)), (GLsizei)W.g.cfg.alto);
        glEnable(GL_SCISSOR_TEST);
    }
    vglSwapBuffers(GL_FALSE);
    t3 = plat_us();
    if (W.fin) glFinish();
    t4 = plat_us();
    if (m != NULL) m[M_FONDO] = (uint32_t)(t1 - t0), m[M_IMGUI] = (uint32_t)(t2 - t1), m[M_SWAP] = (uint32_t)(t3 - t2), m[M_FIN] = (uint32_t)(t4 - t3);
    if (W.menu_ok) {
        if (ivgl_st.listas > V.max_listas) V.max_listas = ivgl_st.listas;
        if (ivgl_st.comandos > V.max_cmds) V.max_cmds = ivgl_st.comandos;
        if (ivgl_st.vertices > V.max_vtx) V.max_vtx = ivgl_st.vertices;
    }
}

/* al cerrar el menú: guardar (las opciones y los mandos) y lo de la imagen */
static void al_cerrar(void) {
    const int rg = vo_guardar(), rm = vm_guardar();
    VoImagen im;
    vo_imagen_tam(&im);
    V.ancho169 = im.ancho169, V.k169 = im.k169;
    W.cierres++;
    fprintf(W.txt, "cierre del menú (%u ms, frame lógico %u): vo_guardar %d%s%s; vm_guardar %d%s%s; capas %u; aspecto %s\n", reloj_ms(plat_us()),
            (unsigned)g_logico_img, rg, vo_aviso()[0] ? " aviso: " : "", vo_aviso(), rm, vm_aviso()[0] ? " aviso: " : "", vm_aviso(), eo_opciones()->capas,
            V.ancho169 ? "16:9" : "4:3");
    if (W.fondo_dff) {
        const int ra = vo_imagen_aplicar(&W.g, &W.es);
        if (ra == 1) vo_imagen_tam(&W.im);
        fprintf(W.txt, "  vo_imagen_aplicar %d (EFB de la .dff %ux%u)\n", ra, W.g.cfg.ancho, W.g.cfg.alto);
    }
    fflush(W.txt);
}

/* en el gancho del frame lógico: el mando y, con el menú abierto, el juego quieto aquí */
static void menu_logico(void) {
    if (!W.vivo) leer_mando(); /* con vivo=1 lo ha leído ya el lector (la fila de este frame) */
    if (!W.menu_ok) return;
    if (W.icong < W.ncong && rd32(VV_LOGICO) >= W.cong[W.icong]) { /* e3: congelar= — el juego quieto aquí hasta ○ (con el menú cerrado) */
        uint32_t ant = W.raw;
        W.icong++, W.congelado = 1;
        fprintf(W.txt, "congelado en el frame lógico %u (%u ms)\n", (unsigned)rd32(VV_LOGICO), reloj_ms(plat_us()));
        for (;;) {
            sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DEFAULT);
            imagen(-1, 0, NULL);
            leer_mando();
            if (mv_cerrado()) al_cerrar();
            if (mv_salir_pedido()) break;
            if (!mv_abierto() && (W.raw & SCE_CTRL_CIRCLE) && !(ant & SCE_CTRL_CIRCLE)) break;
            ant = W.raw;
        }
        W.congelado = 0;
        fprintf(W.txt, "sigue (%u ms)\n", reloj_ms(plat_us()));
    }
    while (mv_abierto()) {
        sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DEFAULT);
        imagen(-1, 0, NULL);
        leer_mando();
        if (mv_cerrado()) al_cerrar();
        if (mv_salir_pedido()) break;
    }
    if (mv_cerrado()) al_cerrar();
    if (mv_salir_pedido()) {
        fprintf(W.txt, "«Salir del port» confirmado en el frame lógico %u\n", (unsigned)g_logico_img);
        fflush(W.txt);
        if (W.salir_app) setenv("SCON4_BANCO_SALIR", "1", 1); /* banco.c, tras_pase: plat_salir sin esperar a START */
        exit(0); /* on_exit(fin) de banco.c: el .resumen.txt (y PAD_LOG) y, desde aquí, banco_visor_resumen */
    }
}

static int cabe(int n, size_t cap) { return n >= 0 && (size_t)n < cap; } /* RKO (10/12/26 10:41) — T9.16b (A), R5: snprintf sin recortar */
static int vita_preparar(const char* arg) {
    char v[300], ruta[700];
    int mal = 0, rc;
    W.vs_ahora = -1;
    W.reloj_desde = (uint32_t)opcion_i(arg, "reloj", 0);
    W.vsync = opcion_i(arg, "vsync", 0), W.fin = opcion_i(arg, "fin", 0), W.vivo = opcion_i(arg, "vivo", 0), W.salir_app = opcion_i(arg, "salir", 1);
    snprintf(ruta, sizeof ruta, "%s.vv.txt", V.base);
    if ((W.txt = fopen(ruta, "w")) == NULL) return V.pant("VV: no puedo escribir %s\n", ruta), -1;
    vm_modo_ext2(opcion_i(arg, "ext2", 1)); /* antes del guion: los nombres L1/R1 dependen del modo */
    if (opcion(arg, "pulsar", v, sizeof v)) guion_linea(v, &mal);
    if (opcion(arg, "guion", v, sizeof v)) {
        if (!cabe(snprintf(ruta, sizeof ruta, "%s/mn/%s.tsv", V.dir, v), sizeof ruta)) return V.pant("VV: ruta del guion demasiado larga\n"), -1;
        if (guion_fichero(ruta, &mal) != 0) return V.pant("VV: falta %s\n", ruta), -1;
    }
    if (opcion(arg, "foto", v, sizeof v)) {
        const char* s = v;
        while (*s && W.n_fotos < 16u) {
            char* e;
            W.fotos_ms[W.n_fotos++] = (uint32_t)strtoul(s, &e, 10);
            if (e == s) break;
            s = *e == ',' ? e + 1 : e;
        }
    }
    if (opcion(arg, "congelar", v, sizeof v)) {
        const char* s = v;
        while (*s && W.ncong < 8u) {
            char* e;
            W.cong[W.ncong++] = (uint32_t)strtoul(s, &e, 10);
            if (e == s) break;
            s = *e == ',' ? e + 1 : e;
        }
    }
    if (opcion(arg, "fotoc", v, sizeof v)) {
        const char* s = v;
        while (*s && W.n_fotos_c < 16u) {
            char* e;
            W.fotos_c[W.n_fotos_c++] = (uint32_t)strtoul(s, &e, 10);
            if (e == s) break;
            s = *e == ',' ? e + 1 : e;
        }
    }
    /* las opciones y los mandos: SIEMPRE ficheros de pruebas */
    snprintf(ruta, sizeof ruta, "%s/pruebas", V.dir);
    plat_mkdir(ruta);
    /* RKO (10/12/26 10:41) — T9.16b (A), R5: rutas recortadas = error (y sin -Wformat-truncation) */
    if (!cabe(opcion(arg, "ini", v, sizeof v) ? snprintf(W.ini, sizeof W.ini, "%s/pruebas/%s.ini", V.dir, v)
                                              : snprintf(W.ini, sizeof W.ini, "%s/pruebas/visor.ini", V.dir),
              sizeof W.ini) ||
        !cabe(opcion(arg, "mandos", v, sizeof v) ? snprintf(W.mandos, sizeof W.mandos, "%s/pruebas/%s.ini", V.dir, v)
                                                 : snprintf(W.mandos, sizeof W.mandos, "%s/pruebas/mandos.ini", V.dir),
              sizeof W.mandos))
        return V.pant("VV: ruta de ini= o mandos= demasiado larga\n"), -1;
    rc = vo_cargar(W.ini);
    fprintf(W.txt, "pase VV (el visor con el juego vivo, banco_visor.c): %s, opciones «%s», variante %s, vitaGL %s\n", V.base, arg, SCON4_BANCO_VARIANTE,
            SCON4_VITAGL_MD5);
    fprintf(W.txt, "opciones: %s (vo_cargar %d%s%s)\n", vo_ruta(), rc, vo_aviso()[0] ? ": " : "", vo_aviso());
    rc = vm_cargar(W.mandos);
    fprintf(W.txt, "mandos: %s (vm_cargar %d%s%s); sceCtrl %s; perfil «%s» (%s)\n", vm_ruta(), rc, vm_aviso()[0] ? ": " : "", vm_aviso(),
            vm_ext2() ? "PeekBufferPositiveExt2" : "PeekBufferPositive", vm_perfil_nombre(),
            vm_pstv() ? "PSTV: sin táctil trasero" : "Vita de mano: táctil trasero en las esquinas de arriba"); /* T9.16b (B) 10:03 */
    fprintf(W.txt, "guion: %u entradas%s\n", W.nguion, mal ? " (CON NOMBRES MALOS)" : "");
    if (W.vivo) {
        setenv("SCON4_PAD_LIVE", "1", 1);
        unsetenv("SCON4_PAD_REPLAY"); /* B (AVISOS 08:18): con la tabla, «guion y después vivo» = la grabación hasta su final; sin ella, vivo desde el 1.º */
        vm_vivo_registrar(lector);
        fprintf(W.txt, "vivo=1: el mando de la Vita (+ guion) al juego por vita_mandos.h (SCON4_PAD_LIVE=1, sin SCON4_PAD_REPLAY: vivo desde el 1.er frame)\n");
    }
    /* la .dff del fondo */
    W.fondo_dff = opcion(arg, "fondo", v, sizeof v) && !strcmp(v, "dff");
    if (W.fondo_dff) {
        char nom[160];
        const char* b = strrchr(V.base, '/');
        if (!opcion(arg, "dff", nom, sizeof nom)) {
            /* <nombre>_vv: el nombre del escenario es lo que va entre la última «/» y el primer «.» */
            size_t k = 0;
            b = b ? b + 1 : V.base;
            while (b[k] && b[k] != '.' && k + 1 < sizeof nom - 4) nom[k] = b[k], k++;
            snprintf(nom + k, sizeof nom - k, "_vv");
        }
        W.desde = (uint32_t)opcion_i(arg, "desde", 0);
        if (!cabe(snprintf(ruta, sizeof ruta, "%s/dff/%s.dff", V.dir, nom), sizeof ruta)) return V.pant("VV: ruta de la .dff demasiado larga\n"), -1;
        if ((rc = dff_abrir(&W.d, ruta)) != DFF_OK) return V.pant("VV: %s: %s (%s)\n", ruta, dff_error_nombre(rc), W.d.error), -1;
        if (W.d.tam > 0) {
            void* q = realloc(W.d.datos, W.d.tam);
            if (q != NULL && q != (void*)W.d.datos) return V.pant("VV: realloc movió la .dff al encogerla\n"), -1;
        }
        W.nf = W.d.n_frames;
        fprintf(W.txt, "fondo=dff: %s, %u frames desde la copia %u\n", ruta, W.nf, W.desde);
    } else {
        fprintf(W.txt, "fondo=negro\n");
    }
    fflush(W.txt);
    return 0;
}

static int vita_enganchar(const char* arg) {
    MvCfg mc;
    int rc;
    pools(W.txt, "antes de vitaGL");
    banco_gl_iniciar(V.pant);
    pools(W.txt, "tras vglInitExtended");
    {
        static char dir_gxp[700];
        snprintf(dir_gxp, sizeof dir_gxp, "%s/gxp", V.dir);
        plat_mkdir(dir_gxp);
        gxgl_vita_gxp_dir = dir_gxp;
    }
    if (W.fondo_dff) {
        GxGlCfg cfg;
        memset(&gxgl_vita, 0, sizeof gxgl_vita);
        gxgl_vita_modo = 1, gxgl_vita_bc1 = 2;
        vo_imagen_tam(&W.im);
        memset(&cfg, 0, sizeof cfg);
        cfg.ancho = W.im.ancho, cfg.alto = W.im.alto, cfg.esc_x = W.im.esc_x, cfg.esc_y = W.im.esc_y, cfg.ancho169 = (uint8_t)W.im.ancho169, cfg.ss = (uint8_t)W.im.ss;
        cfg.pal_peq = GXGL_PALETA_PEQ, cfg.memo = 2, cfg.volcar_lote = -1, cfg.xfb = 1;
        if (dff_repro_iniciar(&W.rp, &W.d, 1) != DFF_OK) return V.pant("VV: sin memoria (reproductor)\n"), -1;
        W.n_est = dff_estado_fifo(&W.d, DFF_ESTADO_TLUT, NULL, 0);
        if ((W.est = (uint8_t*)malloc(W.n_est ? W.n_est : 1u)) == NULL) return -1;
        dff_estado_fifo(&W.d, DFF_ESTADO_TLUT, W.est, W.n_est);
        dff_estado_regfile(&W.d, &W.ref);
        gxestado_iniciar(&W.es), gxestado_restaurar_registro(&W.es, &W.ref);
        if ((rc = gxgl_iniciar(&W.g, &cfg, &W.es)) != 0) return fprintf(W.txt, "gxgl_iniciar: %d %s\n", rc, W.g.error_txt), V.pant("VV: gxgl_iniciar %d\n", rc), -1;
        gxestado_ancho(&W.es, W.im.ancho169, W.im.k169), gxestado_marcador(&W.es, W.im.marcador);
        gxgl_vita_preparar_copias(&W.g, 0);
        gxgl_frame(&W.g, W.est, W.n_est, &W.rp.mem); /* el estado inicial */
        vglSwapBuffers(GL_FALSE), glFinish();
        fprintf(W.txt, "gxgl de la .dff: EFB %ux%u %s ss %d\n", cfg.ancho, cfg.alto, W.im.ancho169 ? "16:9" : "4:3", W.im.ss);
    }
    rc = ivgl_iniciar(gxgl_vita_gxp_dir, SCON4_VITAGL_MD5);
    fprintf(W.txt, "programa del blit/ImGui: %s\n", rc != 0 ? "FALLA" : ivgl_st.de_cache ? "de la caché GXP" : "compilado");
    memset(&mc, 0, sizeof mc);
    mc.gxp_dir = gxgl_vita_gxp_dir, mc.vgl_md5 = SCON4_VITAGL_MD5;
    mc.fuente_px = opcion_i(arg, "fuente", 26), mc.confirmar = opcion_i(arg, "confirmar", 0), mc.mantener_ms = opcion_i(arg, "mantener", 600);
    if (mv_iniciar(&mc) != 0) return fprintf(W.txt, "mv_iniciar FALLA: %s\n", mv_error()), V.pant("VV: mv_iniciar: %s\n", mv_error()), -1;
    W.menu_ok = 1;
    mv_sobre(sobre, NULL);
    pools(W.txt, "tras iniciar el menú");
    fflush(W.txt);
    return 0; /* W.t_ini: al llegar al frame lógico reloj= (leer_mando) */
}
#endif /* __vita__ */

/* ================================================================= el juego: la copia y el frame lógico ===== */
typedef struct Copia { uint32_t frame; int inicio; const uint8_t* p; uint32_t n; } Copia;
static void copia_host(void* a) {
    const Copia* c = (const Copia*)a;
    GxMemView mem;
    uint32_t m[NM];
    uint64_t t0 = plat_us(), t1, t2;
    const int64_t copia = c->inicio ? -1 : (int64_t)c->frame;
    int rc;
    memset(m, 0, sizeof m);
    mem.base = (const uint8_t*)GMEM_HOST_BASE;
    mem.size = VV_MEM1;
    if (V.cam_trad) {
        gxtrad_ancho(&g_tr, V.ancho169, V.k169);
        rc = c->n ? gxtrad_frame(&g_tr, c->p, c->n, &mem) : 0;
    } else {
        gxestado_ancho(&g_tr.es, V.ancho169, V.k169);
        rc = c->n ? gxestado_frame(&g_tr.es, c->p, c->n, &mem, NULL, NULL) : 0;
    }
    if (rc != 0 && V.err_gx++ == 0) V.rc_gx_primero = (uint32_t)rc;
    t1 = plat_us();
    vvv_cierre(&g_tr, &mem);
    t2 = plat_us();
    {
        const VsCamara* cam = NULL;
        const VisorFrame* f = vs_instantanea(&cam);
        if (f->escena == 6 && f->n > 0) V.origen[cam->valida ? (cam->origen & 3) : 0]++;
    }
    vvo_imagen(V.orac, copia, rd32(VV_LOGICO));
    m[M_ESTADO] = (uint32_t)(t1 - t0), m[M_CIERRE] = (uint32_t)(t2 - t1);
#if defined(__vita__)
    g_logico_img = rd32(VV_LOGICO), g_escena_img = (int32_t)rd32(VV_ESCENA);
    imagen(copia, 1, m);
#endif
    m[M_COPIA] = (uint32_t)(plat_us() - t0);
    if (V.n < V.cap)
        for (int k = 0; k < NM; k++) V.med[k][V.n] = m[k];
    V.n++;
    if (V.tsv) {
        fprintf(V.tsv, "%lld\t%u\t%d", (long long)copia, (unsigned)rd32(VV_LOGICO), (int)rd32(VV_ESCENA));
        for (int k = 0; k < NM; k++) fprintf(V.tsv, "\t%u", m[k]);
#if defined(__vita__)
        fprintf(V.tsv, "\t%u\t%u\t%u\t%u\n", ivgl_st.listas, ivgl_st.comandos, ivgl_st.vertices, W.menu_ok ? (unsigned)mv_abierto() : 0u);
#else
        fprintf(V.tsv, "\t0\t0\t0\t0\n");
#endif
    }
    V.copias++;
    if (!visor_hace_falta() && V.fifo_activa) gxfifo_modo(GXFIFO_DESCARTAR, NULL), V.fifo_activa = 0, V.apagados++;
}
static void diag(uint32_t frame, int inicio, const uint8_t* p, uint32_t n, char* extra, size_t cap) {
    static Copia c; /* estática: diag corre en la corrutina del juego (pila en la RAM de consola), como cierre() de ventana.c */
    (void)extra, (void)cap;
    c.frame = frame, c.inicio = inicio, c.p = p, c.n = n;
    gos_host_call(copia_host, &c);
}
static void logico_host(void* a) {
    const uint64_t t0 = plat_us();
    uint64_t us;
    (void)a;
    if (visor_hace_falta()) {
        if (!V.fifo_activa) gxfifo_modo(GXFIFO_BUFER, NULL), V.fifo_activa = 1, V.encendidos++; /* el 1.er frame tras encender va a medias */
        vvv_logico();
        vvo_logico(V.orac, rd32(VV_LOGICO));
    }
    us = plat_us() - t0;
    V.us_logico += us;
    if (us > V.us_logico_max) V.us_logico_max = us;
    V.logicos++;
#if defined(__vita__)
    menu_logico();
#endif
}
static void despues(void) { gos_host_call(logico_host, NULL); }

/* ================================================================= banco.c ===== */
int banco_visor_preparar(const char* dir, const char* base, const char* arg, unsigned frames, void (*pant)(const char* fmt, ...)) {
    char v[96], ruta[700];
    memset(&V, 0, sizeof V);
    snprintf(V.dir, sizeof V.dir, "%s", dir), snprintf(V.base, sizeof V.base, "%s", base), snprintf(V.arg, sizeof V.arg, "%s", arg);
    V.pant = pant;
    V.activo = opcion_i(arg, "visor", 1);
    V.dibujar = opcion_i(arg, "dibujar", 1);
    if (opcion(arg, "dump", v, sizeof v)) setenv("SCON4_PAD_DUMP", v, 1); /* e2: volcado de la RAM en esos frames (con ls=1: <base>.frames.F.ram) */
    else unsetenv("SCON4_PAD_DUMP");
    if (!V.activo) return pant("VV: visor=0 (la FIFO se descarta como en T/L: la línea base)\n"), 0;
    V.cam_trad = opcion(arg, "cam", v, sizeof v) && !strcmp(v, "trad");
    V.oraculo = opcion_i(arg, "oraculo", 0);
    setenv("SCON4_GXFIFO", "bufer", 1);
    V.fifo_activa = 1; /* como ventana_preparar_fifo: el límite en la copia (el de por defecto) */
    unsetenv("SCON4_GXFIFO_LIMITE");
#if defined(__vita__)
    if (vita_preparar(arg) != 0) return -1;
#else
    eo_cargar(); /* las opciones del PC (SCON4_ENTRENO_INI: en el oráculo, el vacío de lockstep.sh, como la ventana del PC): las del panel */
#endif
    {
        const char* eo = getenv("SCON4_VISOR_ORACULO");
        if (V.oraculo) snprintf(ruta, sizeof ruta, "%s.oraculo.txt", base);
        else if (eo && *eo) snprintf(ruta, sizeof ruta, "%s", eo);
        else ruta[0] = 0;
        if (ruta[0]) {
            if ((V.orac = fopen(ruta, "w")) == NULL) return pant("VV: no puedo escribir %s\n", ruta), -1;
            static char buf[256 * 1024];
            setvbuf(V.orac, buf, _IOFBF, sizeof buf);
            vvo_cabecera(V.orac);
        }
    }
    if (opcion(arg, "capas", v, sizeof v)) eo_mutables()->capas = capas_de(v);
#if defined(__vita__)
    {
        VoImagen im;
        vo_imagen_tam(&im);
        V.ancho169 = im.ancho169, V.k169 = im.k169;
    }
#endif
    if (opcion(arg, "ancho", v, sizeof v)) V.ancho169 = !strcmp(v, "169");
    else if (V.oraculo) V.ancho169 = 0;
    if (V.k169 == 0.f) V.k169 = (float)((640.0 / 480.0) * 544.0 / 960.0);
    V.cap = frames + frames / 8u + 64u;
    for (int k = 0; k < NM; k++)
        if ((V.med[k] = (uint32_t*)malloc(V.cap * sizeof(uint32_t))) == NULL) V.cap = 0;
    snprintf(ruta, sizeof ruta, "%s.vv.tsv", base);
    if ((V.tsv = fopen(ruta, "w")) != NULL) {
        static char buf2[64 * 1024];
        setvbuf(V.tsv, buf2, _IOFBF, sizeof buf2);
        fprintf(V.tsv, "#copia\tlogico\tescena");
        for (int k = 0; k < NM; k++) fprintf(V.tsv, "\t%s", M_NOM[k]);
        fprintf(V.tsv, "\tlistas\tcomandos\tvertices\tabierto\n");
    }
    pant("VV: visor con la cámara de %s, capas %u, %s, oráculo %s\n", V.cam_trad ? "gxtrad" : "gxestado", eo_opciones()->capas, V.ancho169 ? "16:9" : "4:3",
         V.orac ? "sí" : "no");
    return 0;
}

int banco_visor_enganchar(void) {
    if (!V.activo) return 0;
    gxtrad_iniciar(&g_tr, descartar, NULL);
    /* RKO (10/12/26 09:00) — T9.16b (A), e2: con SCON4_O1=diferido (la PSTV) la FIFO lleva las pseudo-órdenes de O1 (0xF8): sin expansor, gxdec da
     * GXDEC_ERR_OPCODE en cada frame con matrices (e1: 2226 errores y la cámara al origen 3). Como scon4-core (gxdiag.c) y hsdview. */
    if (gxdec_expansor == NULL) gxdec_expansor = gxfifo_expandir;
    if (gxfifo_diag_anadir(diag) != 0) return V.pant("VV: no queda sitio para otro diagnóstico de gxfifo\n"), -1;
    gos_visor_despues = despues;
#if defined(__vita__)
    if (vita_enganchar(V.arg) != 0) return -1;
#endif
    return 0;
}

static int cmp_u32(const void* a, const void* b) {
    const uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;
    return x < y ? -1 : x > y;
}

void banco_visor_resumen(FILE* f) {
    FILE* o;
    if (!V.activo) {
        if (f) fprintf(f, "VV: visor=0 (sin visor: la línea base)\n");
        return;
    }
    if (V.orac) fclose(V.orac), V.orac = NULL;
    if (V.tsv) fclose(V.tsv), V.tsv = NULL;
#if defined(__vita__)
    o = W.txt;
#else
    o = NULL;
#endif
    for (int pasada = 0; pasada < 2; pasada++) {
        FILE* s = pasada ? f : o;
        if (s == NULL) continue;
        fprintf(s, "VV: %u copias, %u frames lógicos; cámara de %s; errores del estado de GX %u (el primero rc %u); copias de combate con cámara por "
                   "origen: 1 (la FIFO casa con el CObj) %u, 2 %u, 3 (calculada del CObj) %u, sin cámara %u\n",
                V.copias, V.logicos, V.cam_trad ? "gxtrad" : "gxestado", V.err_gx, V.rc_gx_primero, V.origen[1], V.origen[2], V.origen[3], V.origen[0]);
        fprintf(s, "VV: visor_leer + vp_logico (+ oráculo del panel) por frame lógico: media %.1f µs, máx %.1f µs\n",
                V.logicos ? (double)V.us_logico / (double)V.logicos : 0.0, (double)V.us_logico_max);
        if (V.n > 2u && V.cap) {
            const uint32_t n = (V.n < V.cap ? V.n : V.cap) - 2u;
            fprintf(s, "VV: por copia (sin las 2 primeras; ms):\n");
            for (int k = 0; k < NM; k++) {
                uint32_t* v = V.med[k] + 2;
                qsort(v, n, sizeof *v, cmp_u32);
                fprintf(s, "  %-10s p50 %8.3f  p95 %8.3f  p99 %8.3f  máx %8.3f  (n = %u)\n", M_NOM[k], v[n / 2] / 1000.0, v[(n * 95u) / 100u] / 1000.0,
                        v[(n * 99u) / 100u] / 1000.0, v[n - 1u] / 1000.0, n);
            }
        }
        fprintf(s, "VV: ImGui, máximos por frame: %u listas, %u comandos de dibujo, %u vértices\n", V.max_listas, V.max_cmds, V.max_vtx);
        fprintf(s, "VV: la FIFO a descartar %u veces y a búfer %u (todas las capas apagadas = sin visor); ImGui del visor %s\n", V.apagados, V.encendidos,
                V.dibujar ? "sí" : "NO (dibujar=0)");
        fprintf(s, "VV: pila del host usada %u B (guarda %s)\n", gos_host_pila_usada(), gos_host_guarda_ok() ? "intacta" : "PISADA");
    }
#if defined(__vita__)
    if (W.txt) {
        pools(W.txt, "al acabar");
        fprintf(W.txt, "menú: aperturas %u, cierres %u; fotos %u de %u (por tiempo) y %u de %u (por copia)\n", mv_est.aperturas, W.cierres, W.fotos_hechas,
                W.n_fotos, W.fotos_c_hechas, W.n_fotos_c);
        for (int k = 0; k < 2; k++) { /* los .ini resultantes */
            const char* r = k ? vm_ruta() : vo_ruta();
            FILE* fi = fopen(r, "r");
            char l[256];
            fprintf(W.txt, "---- %s ----\n", r);
            if (fi == NULL) fprintf(W.txt, "(no existe)\n");
            else {
                while (fgets(l, sizeof l, fi)) fputs(l, W.txt);
                fclose(fi);
            }
            fprintf(W.txt, "---- fin ----\n");
        }
        fclose(W.txt), W.txt = NULL;
    }
#endif
}
#else
typedef int banco_visor_sin_visor;
#endif
