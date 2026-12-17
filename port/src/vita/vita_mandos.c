/* RKO (10/12/26 08:00) — T9.16b (B): los mandos reasignables de la Vita (vita_mandos.h): el perfil «PS Vita» sobre mandos.c, el asistente y mandos.ini.
 * C99 puro: también en el PC (test_vita_mandos). */
#include "vita_mandos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "entrada.h" /* la fuente «vivo» (EntradaVivo) */
#if defined(__vita__)
#include <psp2/ctrl.h>
#include <psp2/kernel/sysmem.h> /* sceKernelIsPSVitaTV (T9.16b) */
#include <psp2/touch.h>         /* el táctil trasero (T9.16b) */
#endif

/* ---------------------------------------------------------------- tablas ---- */
/* VM_B_* → el botón de gamepad de mandos.h y su nombre en mandos.ini (L2/R2 son gatillos: E_GP_GATILLO) */
static const struct {
    uint8_t tipo, idx;
    const char* ini;
    const char* nombre[2];
} BOT[VM_BOTONES] = {
    [VM_B_CRUZ] = {E_GP_BOTON, GPB_SUR, "sur", {"Cruz", "Cross"}},
    [VM_B_CIRCULO] = {E_GP_BOTON, GPB_ESTE, "este", {"Círculo", "Circle"}},
    [VM_B_CUADRADO] = {E_GP_BOTON, GPB_OESTE, "oeste", {"Cuadrado", "Square"}},
    [VM_B_TRIANGULO] = {E_GP_BOTON, GPB_NORTE, "norte", {"Triángulo", "Triangle"}},
    [VM_B_L1] = {E_GP_BOTON, GPB_LB, "lb", {"L1", "L1"}},
    [VM_B_R1] = {E_GP_BOTON, GPB_RB, "rb", {"R1", "R1"}},
    [VM_B_L2] = {E_GP_GATILLO, GPE_LT, "lt", {"L2", "L2"}},
    [VM_B_R2] = {E_GP_GATILLO, GPE_RT, "rt", {"R2", "R2"}},
    [VM_B_L3] = {E_GP_BOTON, GPB_L3, "l3", {"L3", "L3"}},
    [VM_B_R3] = {E_GP_BOTON, GPB_R3, "r3", {"R3", "R3"}},
    /* RKO (10/12/26 10:02) — T9.16b (B): el táctil trasero (decisión del usuario): «pala1», el botón trasero de un gamepad de SDL */
    [VM_B_TRASERO] = {E_GP_BOTON, GPB_PALA1, "pala1", {"Táctil trasero", "Rear touch"}},
};
/* RKO (10/12/26 10:02) — T9.16b (B): el de serie de la Vita (decisión del usuario, AVISOS 09:54): A Cruz, B Cuadrado, X Círculo, Y Triángulo, L L1,
 * R R1; Z = táctil trasero en la de mano y R2 en la PSTV (sin panel trasero; R2 con Ext2 y un DS3/DS4) */
static const uint32_t DEF_MANO[VM_ACCIONES] = {1u << VM_B_CRUZ, 1u << VM_B_CUADRADO, 1u << VM_B_CIRCULO, 1u << VM_B_TRIANGULO,
                                               1u << VM_B_TRASERO, 1u << VM_B_L1, 1u << VM_B_R1};
static const uint32_t DEF_TV[VM_ACCIONES] = {1u << VM_B_CRUZ, 1u << VM_B_CUADRADO, 1u << VM_B_CIRCULO, 1u << VM_B_TRIANGULO,
                                             1u << VM_B_R2, 1u << VM_B_L1, 1u << VM_B_R1};
static const int DEST[VM_ACCIONES] = {D_A, D_B, D_X, D_Y, D_Z, D_L, D_R};
static const char* const ACC[VM_ACCIONES] = {"A", "B", "X", "Y", "Z", "L", "R"};

static int g_ext2 = 1;        /* T9.16b (decisión del usuario): Ext2 siempre */
static int g_pstv, g_pstv_fijado;
static Mandos g_m;          /* [general] del fichero (socd, puerta) y sus perfiles */
static Perfil g_base;       /* el perfil sin las 7 acciones: sticks, cruceta, ajustes (el leído o el de serie) */
static Perfil g_uso;        /* el vigente: g_base + las máscaras */
static uint32_t g_mask[VM_ACCIONES];
static uint32_t g_mask_def[VM_ACCIONES];
static EstadoPerfil g_ep;
static int g_cambiado, g_roto, g_iniciado;
static char g_aviso[200];
static char g_ruta[600];

/* la máscara de botones de la Vita de una entrada (0 si no es de las que se asignan) */
static uint32_t bit_de_entrada(const Entrada* e) {
    for (int b = 0; b < VM_BOTONES; b++)
        if (e->tipo == BOT[b].tipo && e->idx == BOT[b].idx) return 1u << b;
    return 0;
}

/* g_uso = g_base con las 7 acciones de las máscaras (en el orden de los bits: Cruz … R3) y los analógicos de L/R (los gatillos de su máscara) */
static void rehacer(void) {
    g_uso = g_base;
    g_uso.nasig[D_L_ANALOGICO] = g_uso.nasig[D_R_ANALOGICO] = 0;
    for (int a = 0; a < VM_ACCIONES; a++) {
        const int d = DEST[a];
        g_uso.nasig[d] = 0;
        /* el orden: primero los gatillos (como «lt | lb» del de serie), luego los demás */
        for (int pasada = 0; pasada < 2; pasada++)
            for (int b = 0; b < VM_BOTONES && g_uso.nasig[d] < MANDOS_MAX_ALT; b++) {
                Entrada* e;
                if (!(g_mask[a] & (1u << b)) || (BOT[b].tipo == E_GP_GATILLO) != (pasada == 0)) continue;
                e = &g_uso.asig[d][g_uso.nasig[d]++];
                memset(e, 0, sizeof *e);
                e->tipo = BOT[b].tipo, e->idx = BOT[b].idx, e->signo = 0, e->tecla = -1;
                if (BOT[b].tipo == E_GP_GATILLO && (a == VM_L || a == VM_R)) {
                    const int da = a == VM_L ? D_L_ANALOGICO : D_R_ANALOGICO;
                    if (g_uso.nasig[da] < MANDOS_MAX_ALT) g_uso.asig[da][g_uso.nasig[da]++] = *e;
                }
            }
    }
}

static void mascaras_de(const Perfil* p, uint32_t* m) {
    for (int a = 0; a < VM_ACCIONES; a++) {
        m[a] = 0;
        for (int k = 0; k < p->nasig[DEST[a]]; k++) m[a] |= bit_de_entrada(&p->asig[DEST[a]][k]);
    }
}

static void base_de(const Perfil* p) {
    g_base = *p;
    snprintf(g_base.nombre, sizeof g_base.nombre, "%s", vm_perfil_nombre());
    memset(&g_base.filtro, 0, sizeof g_base.filtro);
    snprintf(g_base.filtro.nombre, sizeof g_base.filtro.nombre, "%s", g_pstv ? "ps tv" : "ps vita");
    g_base.tipo = TIPO_GAMEPAD;
    g_base.jugador = 0;
}

static void serie(void) { /* el de serie de la plataforma vigente: base (sticks, ajustes) del PC y las 7 acciones de DEF_* */
    base_de(mandos_perfil_defecto(TIPO_GAMEPAD));
    memcpy(g_mask_def, g_pstv ? DEF_TV : DEF_MANO, sizeof g_mask_def);
    memcpy(g_mask, g_mask_def, sizeof g_mask);
}
static void iniciar(void) {
    if (g_iniciado) return;
    g_iniciado = 1;
#if defined(__vita__)
    if (!g_pstv_fijado) g_pstv = sceKernelIsPSVitaTV() == 1;
#endif
    mandos_defecto(&g_m);
    serie();
    rehacer();
}
void vm_modo_pstv(int pstv) {
    g_pstv = pstv ? 1 : 0, g_pstv_fijado = 1;
    if (!g_iniciado) return;
    serie();
    g_cambiado = 0;
    rehacer();
}
int vm_pstv(void) {
    iniciar();
    return g_pstv;
}
const char* vm_perfil_nombre(void) { return g_pstv ? VM_PERFIL_TV : VM_PERFIL; }

/* ---------------------------------------------------------------- lo que llega del mando ---- */
void vm_modo_ext2(int ext2) { g_ext2 = ext2 ? 1 : 0; }
int vm_ext2(void) { return g_ext2; }

uint32_t vm_botones_menu(uint32_t b) {
    b &= ~VM_CTRL_TRASERO; /* el toque trasero no es del menú */
    if (!g_ext2) return b;
    /* ext2: L1/R1 llegan en 0x400/0x800 y L2/R2 en 0x100/0x200; el menú quiere L1/R1 en 0x100/0x200 (y L2/R2/L3/R3 no los usa) */
    return (b & ~(uint32_t)(VM_CTRL_LTRIGGER | VM_CTRL_RTRIGGER | VM_CTRL_L1 | VM_CTRL_R1 | VM_CTRL_L3 | VM_CTRL_R3)) |
           ((b & VM_CTRL_L1) ? VM_CTRL_LTRIGGER : 0u) | ((b & VM_CTRL_R1) ? VM_CTRL_RTRIGGER : 0u);
}

/* el botón VM_B_* de cada bit de sceCtrl en el modo vigente (−1 = no se asigna) */
static int boton_de_bit(uint32_t bit) {
    switch (bit) {
    case VM_CTRL_CROSS: return VM_B_CRUZ;
    case VM_CTRL_CIRCLE: return VM_B_CIRCULO;
    case VM_CTRL_SQUARE: return VM_B_CUADRADO;
    case VM_CTRL_TRIANGLE: return VM_B_TRIANGULO;
    case VM_CTRL_LTRIGGER: return g_ext2 ? VM_B_L2 : VM_B_L1;
    case VM_CTRL_RTRIGGER: return g_ext2 ? VM_B_R2 : VM_B_R1;
    case VM_CTRL_L1: return VM_B_L1;
    case VM_CTRL_R1: return VM_B_R1;
    case VM_CTRL_L3: return VM_B_L3;
    case VM_CTRL_R3: return VM_B_R3;
    }
    return -1;
}

uint32_t vm_mascara_de_ctrl(uint32_t botones) {
    uint32_t m = 0;
    for (uint32_t bit = 1; bit && bit <= 0x8000u; bit <<= 1) {
        int b;
        if (!(botones & bit)) continue;
        if (bit == VM_CTRL_SELECT) m |= VM_SELECT;
        else if (bit == VM_CTRL_START) m |= VM_START;
        else if ((b = boton_de_bit(bit)) >= 0) m |= 1u << b;
        else m |= VM_OTRO;
    }
    /* el toque trasero (T9.16b): un botón en la de mano; en la PSTV no existe (nadie lo pone; si llega, «otro») */
    if (botones & VM_CTRL_TRASERO) m |= g_pstv ? VM_OTRO : 1u << VM_B_TRASERO;
    if (botones & ~(0xFFFFu | VM_CTRL_TRASERO)) m |= VM_OTRO;
    return m;
}

static int16_t eje(uint8_t v) {
    const int x = ((int)v - 128) * 258; /* 0 → −32768 (recortado), 128 → 0, 255 → 32766 */
    return (int16_t)(x < -32768 ? -32768 : x > 32767 ? 32767 : x);
}

void vm_estado_de_ctrl(uint32_t botones, uint8_t lx, uint8_t ly, uint8_t rx, uint8_t ry, EstadoDisp* s) {
    const uint32_t m = vm_mascara_de_ctrl(botones);
    memset(s, 0, sizeof *s);
    s->gamepad = 1;
    for (int b = 0; b < VM_BOTONES; b++) {
        if (!(m & (1u << b))) continue;
        if (BOT[b].tipo == E_GP_BOTON) s->gp_boton[BOT[b].idx] = 1;
        else s->gp_eje[BOT[b].idx] = 32767; /* L2/R2: digitales a fondo */
    }
    s->gp_boton[GPB_BACK] = (m & VM_SELECT) != 0;
    s->gp_boton[GPB_START] = (m & VM_START) != 0;
    s->gp_boton[GPB_CRUCETA_ARRIBA] = (botones & VM_CTRL_UP) != 0;
    s->gp_boton[GPB_CRUCETA_ABAJO] = (botones & VM_CTRL_DOWN) != 0;
    s->gp_boton[GPB_CRUCETA_IZQUIERDA] = (botones & VM_CTRL_LEFT) != 0;
    s->gp_boton[GPB_CRUCETA_DERECHA] = (botones & VM_CTRL_RIGHT) != 0;
    /* sceCtrl da 0 en los sticks si no se pidió el modo analógico: entonces, en el centro */
    if (lx == 0 && ly == 0 && rx == 0 && ry == 0) lx = ly = rx = ry = 128;
    s->gp_eje[GPE_IZQ_X] = eje(lx), s->gp_eje[GPE_IZQ_Y] = eje(ly);
    s->gp_eje[GPE_DER_X] = eje(rx), s->gp_eje[GPE_DER_Y] = eje(ry);
}

void vm_pad(uint32_t botones, uint8_t lx, uint8_t ly, uint8_t rx, uint8_t ry, GcPad* out) {
    EstadoDisp s;
    iniciar();
    vm_estado_de_ctrl(botones, lx, ly, rx, ry, &s);
    mandos_evaluar(&g_m, &g_uso, &s, &g_ep, NULL, 0, out);
}
void vm_pad_reiniciar(void) { memset(&g_ep, 0, sizeof g_ep); }

/* ---------------------------------------------------------------- el táctil trasero (T9.16b) ---- */
int vm_trasero_en_zona(int x, int y, int x0, int y0, int x1, int y1) {
    const long ancho = (long)x1 - x0, alto = (long)y1 - y0;
    long dx, dy;
    if (ancho <= 0 || alto <= 0 || x < x0 || x > x1 || y < y0 || y > y1) return 0;
    dx = (long)x - x0, dy = (long)y - y0;
    if (dy * 100 >= alto * VM_TRASERO_ALTO_PCT) return 0;                               /* abajo: donde se sujeta */
    return dx * 100 < ancho * VM_TRASERO_ANCHO_PCT || (ancho - dx) * 100 < ancho * VM_TRASERO_ANCHO_PCT; /* esquina izquierda o derecha */
}
#if defined(__vita__)
uint32_t vm_trasero_leer(void) {
    static int listo; /* 0 sin preparar, 1 listo, −1 no hay (PSTV o fallo) */
    static int x0, y0, x1, y1;
    SceTouchData d;
    if (!listo) {
        SceTouchPanelInfo info;
        listo = -1;
        iniciar();
        if (!g_pstv && sceTouchSetSamplingState(SCE_TOUCH_PORT_BACK, SCE_TOUCH_SAMPLING_STATE_START) >= 0) {
            memset(&info, 0, sizeof info);
            if (sceTouchGetPanelInfo(SCE_TOUCH_PORT_BACK, &info) >= 0 && info.maxAaX > info.minAaX && info.maxAaY > info.minAaY)
                x0 = info.minAaX, y0 = info.minAaY, x1 = info.maxAaX, y1 = info.maxAaY;
            else x0 = 0, y0 = 0, x1 = 1919, y1 = 1087; /* (sin información: el rango nominal de sceTouch) */
            listo = 1;
        }
    }
    if (listo < 0) return 0;
    memset(&d, 0, sizeof d);
    if (sceTouchPeek(SCE_TOUCH_PORT_BACK, &d, 1) < 0) return 0;
    for (unsigned k = 0; k < d.reportNum && k < SCE_TOUCH_MAX_REPORT; k++)
        if (vm_trasero_en_zona(d.report[k].x, d.report[k].y, x0, y0, x1, y1)) return VM_CTRL_TRASERO;
    return 0;
}
#else
uint32_t vm_trasero_leer(void) { return 0; }
#endif

/* ---------------------------------------------------------------- la fuente «vivo» ---- */
static VmLector g_lector;
static uint32_t g_puertos_tabla, g_filas;
#if defined(__vita__)
static void lector_ctrl(uint32_t* b, uint8_t* lx, uint8_t* ly, uint8_t* rx, uint8_t* ry) {
    SceCtrlData c;
    memset(&c, 0, sizeof c);
    if (g_ext2) sceCtrlPeekBufferPositiveExt2(0, &c, 1);
    else sceCtrlPeekBufferPositive(0, &c, 1);
    *b = c.buttons | vm_trasero_leer(), *lx = c.lx, *ly = c.ly, *rx = c.rx, *ry = c.ry;
}
#else
static void lector_ctrl(uint32_t* b, uint8_t* lx, uint8_t* ly, uint8_t* rx, uint8_t* ry) { *b = 0, *lx = *ly = *rx = *ry = 128; }
#endif
static int vivo_iniciar(const EntradaConfig* c) {
    g_puertos_tabla = c ? c->puertos_tabla : 0;
    g_filas = 0;
    vm_pad_reiniciar();
    return 0;
}
static uint32_t vivo_fila(uint32_t frame, const uint32_t motor[4], EntradaFila* out) {
    GcPad p[4];
    uint32_t b = 0;
    uint8_t lx = 128, ly = 128, rx = 128, ry = 128;
    (void)frame, (void)motor;
    (g_lector ? g_lector : lector_ctrl)(&b, &lx, &ly, &rx, &ry);
    vm_pad(b, lx, ly, rx, ry, &p[0]);
    for (int k = 1; k < 4; k++) gc_reposo(&p[k], (g_puertos_tabla >> k) & 1u);
    gc_fila(p, out);
    g_filas++;
    return 0; /* sin atajos del port (Select+Start es del menú) */
}
static const EntradaVivo VIVO = {vivo_iniciar, vivo_fila};
void vm_vivo_registrar(VmLector lector) {
    iniciar();
    g_lector = lector;
    entrada_registrar_vivo(&VIVO);
}
uint32_t vm_vivo_filas(void) { return g_filas; }
const struct EntradaVivo* vm_vivo(void) { return &VIVO; }

/* ---------------------------------------------------------------- el modelo ---- */
const char* vm_accion_nombre(int a) { return a >= 0 && a < VM_ACCIONES ? ACC[a] : ""; }
const char* vm_boton_nombre(int b, int id) { return b >= 0 && b < VM_BOTONES ? BOT[b].nombre[id == 1 ? 1 : 0] : ""; }
uint32_t vm_botones(int a) {
    iniciar();
    return a >= 0 && a < VM_ACCIONES ? g_mask[a] : 0;
}
static void mascara_txt(uint32_t m, int id, char* buf, size_t n) {
    size_t l = 0;
    if (!buf || !n) return;
    buf[0] = 0;
    /* en el orden en que van en mandos.ini: gatillos primero */
    for (int pasada = 0; pasada < 2; pasada++)
        for (int b = 0; b < VM_BOTONES; b++) {
            int k;
            if (!(m & (1u << b)) || (BOT[b].tipo == E_GP_GATILLO) != (pasada == 0)) continue;
            k = snprintf(buf + l, l < n ? n - l : 0, "%s%s", l ? " / " : "", BOT[b].nombre[id == 1 ? 1 : 0]);
            if (k > 0) l += (size_t)k;
            if (l >= n) return;
        }
    if (!l) snprintf(buf, n, "%s", id == 1 ? "(none)" : "(ninguno)");
}
void vm_botones_txt(int a, int id, char* buf, size_t n) { mascara_txt(vm_botones(a), id, buf, n); }
int vm_accion_de(int b) {
    iniciar();
    if (b < 0 || b >= VM_BOTONES) return -1;
    for (int a = 0; a < VM_ACCIONES; a++)
        if (g_mask[a] & (1u << b)) return a;
    return -1;
}
int vm_poner(int a, int b) {
    int otra;
    uint32_t antes[VM_ACCIONES];
    iniciar();
    if (a < 0 || a >= VM_ACCIONES || b < 0 || b >= VM_BOTONES) return -2;
    if (b == VM_B_TRASERO && g_pstv) return -2; /* T9.16b: la PSTV no tiene táctil trasero */
    memcpy(antes, g_mask, sizeof antes);
    otra = vm_accion_de(b);
    if (otra == a) otra = -1;
    if (otra >= 0) {
        g_mask[otra] &= ~(1u << b);
        if (!g_mask[otra]) g_mask[otra] = g_mask[a] & ~(1u << b); /* intercambio: se queda con los de esta */
        if (!g_mask[otra]) g_mask[otra] = antes[otra];              /* (no pasa: esta tenía al menos un botón distinto) */
    }
    g_mask[a] = 1u << b;
    if (memcmp(antes, g_mask, sizeof antes)) g_cambiado = 1, rehacer();
    return otra;
}
void vm_restablecer(void) {
    iniciar();
    if (memcmp(g_mask, g_mask_def, sizeof g_mask)) memcpy(g_mask, g_mask_def, sizeof g_mask), g_cambiado = 1, rehacer();
}
int vm_es_defecto(void) {
    iniciar();
    return !memcmp(g_mask, g_mask_def, sizeof g_mask);
}
const Perfil* vm_perfil(void) {
    iniciar();
    return &g_uso;
}

/* ---------------------------------------------------------------- el fichero ---- */
static void avisar(const char* t) { snprintf(g_aviso, sizeof g_aviso, "%s", t); }
const char* vm_aviso(void) { return g_aviso; }
const char* vm_ruta(void) { return g_ruta; }
int vm_cambiado(void) { return g_cambiado; }

/* ¿vale el perfil «PS Vita» del fichero? Cada acción con al menos un botón y todos de la Vita; START = start; nada en back (Select es del menú) */
static int perfil_vale(const Perfil* p, char* por, size_t n) {
    for (int a = 0; a < VM_ACCIONES; a++) {
        const int d = DEST[a];
        if (!p->nasig[d]) return snprintf(por, n, "%s sin botón", ACC[a]), 0;
        for (int k = 0; k < p->nasig[d]; k++)
            if (!bit_de_entrada(&p->asig[d][k]) || (g_pstv && bit_de_entrada(&p->asig[d][k]) == 1u << VM_B_TRASERO))
                return snprintf(por, n, "%s con un botón que la %s no tiene", ACC[a], g_pstv ? "PSTV" : "Vita"), 0;
    }
    if (p->nasig[D_START] != 1 || p->asig[D_START][0].tipo != E_GP_BOTON || p->asig[D_START][0].idx != GPB_START)
        return snprintf(por, n, "START tiene que ser Start"), 0;
    for (int d = 0; d < D_NUM; d++)
        for (int k = 0; k < p->nasig[d]; k++)
            if (p->asig[d][k].tipo == E_GP_BOTON && p->asig[d][k].idx == GPB_BACK) return snprintf(por, n, "Select es del menú"), 0;
    return 1;
}

int vm_cargar(const char* ruta) {
    int r;
    char tmp[600];
    FILE* nul;
    iniciar();
    g_aviso[0] = 0, g_roto = 0, g_cambiado = 0;
    if (ruta && *ruta) snprintf(g_ruta, sizeof g_ruta, "%s", ruta);
    else snprintf(g_ruta, sizeof g_ruta, "%s", mandos_ruta(tmp, sizeof tmp));
    /* el de serie, por si acaso */
    mandos_defecto(&g_m);
    serie();
    /* los mensajes de mandos_leer (una línea por error) no van a ninguna parte: el aviso del menú lo dice corto */
#if defined(__vita__)
    nul = NULL;
#else
    nul = fopen("/dev/null", "w");
#endif
    r = mandos_leer(&g_m, g_ruta, nul ? (void*)nul : (void*)stderr);
    if (nul) fclose(nul);
    if (r == 1) { /* no existe: el de serie */
        mandos_defecto(&g_m);
        rehacer();
        return 0;
    }
    if (r < 0) {
        mandos_defecto(&g_m);
        avisar("mandos.ini: no se puede leer; mando de serie");
        rehacer();
        return -1;
    }
    if (g_m.nerrores) {
        char t[120];
        snprintf(t, sizeof t, "mandos.ini con errores (%d): de serie (el viejo irá a .roto)", g_m.nerrores);
        mandos_defecto(&g_m);
        avisar(t);
        g_roto = 1;
        rehacer();
        return 1;
    }
    for (int i = 0; i < g_m.nperfiles; i++) {
        char por[80];
        if (strcmp(g_m.perfiles[i].nombre, vm_perfil_nombre())) continue;
        if (!perfil_vale(&g_m.perfiles[i], por, sizeof por)) {
            char t[160];
            snprintf(t, sizeof t, "mandos.ini: «%s» no vale (%s): de serie", vm_perfil_nombre(), por);
            avisar(t);
            rehacer();
            return 1;
        }
        base_de(&g_m.perfiles[i]);
        mascaras_de(&g_m.perfiles[i], g_mask);
        break;
    }
    rehacer();
    return 0;
}

static int existe(const char* r) {
    FILE* f = fopen(r, "rb");
    if (f) fclose(f);
    return f != NULL;
}

int vm_guardar(void) {
    char* cuerpo;
    char cab[96];
    int rc;
    iniciar();
    if (!g_cambiado) return 0;
    if (!g_ruta[0]) {
        char tmp[600];
        snprintf(g_ruta, sizeof g_ruta, "%s", mandos_ruta(tmp, sizeof tmp));
    }
    if (g_roto) { /* el que tenía errores, aparte (.roto, .roto1 … .roto9: en la Vita rename no pisa) */
        char viejo[640];
        int ok = 0;
        for (int k = 0; k < 10 && !ok; k++) {
            if (k == 0) snprintf(viejo, sizeof viejo, "%s.roto", g_ruta);
            else snprintf(viejo, sizeof viejo, "%s.roto%d", g_ruta, k);
            if (existe(viejo)) continue;
            ok = rename(g_ruta, viejo) == 0;
        }
        if (!ok) {
            avisar("mandos.ini tiene errores y no se pudo apartar como .roto: sin guardar");
            return -1;
        }
        g_roto = 0;
    }
    cuerpo = (char*)malloc(4096);
    if (!cuerpo) return avisar("sin memoria para guardar mandos.ini"), -1;
    mandos_perfil_txt(&g_uso, cuerpo, 4096);
    snprintf(cab, sizeof cab, "[perfil \"%s\"]", vm_perfil_nombre());
    rc = mandos_reescribir_seccion(g_ruta, cab, cuerpo);
    free(cuerpo);
    if (rc != 0) return avisar("no se pudo guardar mandos.ini"), -1;
    g_cambiado = 0;
    g_aviso[0] = 0; /* RKO (10/12/26 10:42) — T9.16b (B) (R4): guardado bien, el aviso de antes (de la carga o de un guardado fallido) ya no vale */
    return 0;
}

/* ---------------------------------------------------------------- el asistente ---- */
static struct {
    int fase, uno, paso, accion;
    uint32_t prov[VM_ACCIONES];
    uint32_t antes[VM_ACCIONES];
    int hay_quieto;
    uint64_t t_quieto;
    int tragando;
    int select;             /* Select abajo (sin Start): «mantener» al SOLTARLO (si llega Start, es cancelar o el Select+Start del menú) */
    uint32_t cambios;
    char msg[120];
    int tras_fijo; /* RKO (10/12/26 10:42) — T9.16b (B) (R3): el dedo ya estaba en el panel trasero al armar: no cuenta hasta levantarlo */
} A;

static void armar_paso(int paso, uint64_t ms) {
    A.paso = paso, A.fase = VMA_REPOSO, A.hay_quieto = 0, A.t_quieto = ms, A.select = 0;
    A.accion = A.uno ? A.accion : paso;
    A.cambios++;
}
void vm_asis_empezar(uint64_t ms) {
    iniciar();
    memset(A.prov, 0, sizeof A.prov);
    memcpy(A.antes, g_mask, sizeof A.antes);
    A.uno = 0, A.msg[0] = 0, A.tragando = 0;
    armar_paso(0, ms);
}
void vm_asis_uno(int accion, uint64_t ms) {
    iniciar();
    if (accion < 0 || accion >= VM_ACCIONES) return;
    memset(A.prov, 0, sizeof A.prov);
    memcpy(A.antes, g_mask, sizeof A.antes);
    A.uno = 1, A.accion = accion, A.msg[0] = 0, A.tragando = 0;
    armar_paso(0, ms);
}
static void terminar(void) {
    A.fase = VMA_INACTIVO, A.accion = -1, A.tragando = 1, A.cambios++;
}
void vm_asis_cancelar(void) {
    if (A.fase == VMA_INACTIVO) return;
    memcpy(g_mask, A.antes, sizeof g_mask); /* nada cambia (con «uno» todavía no se había tocado) */
    rehacer();
    terminar();
}
/* ¿el botón b lo cogió ya un paso anterior de «todo»? devuelve la acción o −1 */
static int cogido(int b) {
    for (int a = 0; a < A.paso; a++)
        if (A.prov[a] & (1u << b)) return a;
    return -1;
}
static void siguiente(uint64_t ms) {
    if (A.uno || A.paso + 1 >= VM_ACCIONES) {
        if (!A.uno) {
            memcpy(g_mask, A.prov, sizeof g_mask);
            if (memcmp(g_mask, A.antes, sizeof g_mask)) g_cambiado = 1;
            rehacer();
        }
        terminar();
        return;
    }
    armar_paso(A.paso + 1, ms);
}

int vm_asis_avanzar(uint32_t botones, uint64_t ms) {
    uint32_t m = vm_mascara_de_ctrl(botones);
    /* RKO (10/12/26 10:42) — T9.16b (B) (R3 del revisor): un dedo apoyado en el panel trasero no bloquea el asistente: «soltar todo» (REPOSO y
     * el tragar del final) no mira ese bit; y si al armar ya estaba, no se coge como el botón del paso hasta que se levante y se vuelva a tocar */
    const uint32_t sin_tras = botones & ~VM_CTRL_TRASERO;
    if (!(botones & VM_CTRL_TRASERO)) A.tras_fijo = 0;
    if (A.fase == VMA_INACTIVO) {
        if (A.tragando && sin_tras == 0) A.tragando = 0, A.cambios++;
        return VMA_EV_NADA;
    }
    if (A.fase == VMA_REPOSO) {
        if (sin_tras) {
            A.hay_quieto = 0;
            return VMA_EV_NADA;
        }
        if (!A.hay_quieto) A.hay_quieto = 1, A.t_quieto = ms;
        if (ms - A.t_quieto >= VM_ASIS_QUIETO_MS) {
            A.fase = VMA_ARMADO, A.cambios++;
            A.tras_fijo = (botones & VM_CTRL_TRASERO) != 0;
            return VMA_EV_ARMADO;
        }
        return VMA_EV_NADA;
    }
    if (A.tras_fijo) m &= ~(1u << VM_B_TRASERO);
    /* ARMADO: el primer botón */
    if (m & VM_START) {
        vm_asis_cancelar();
        return VMA_EV_CANCELADO;
    }
    if (m & VM_SELECT) { /* Select: se decide al soltarlo (con Start antes de soltar, cancelar) */
        A.select = 1;
        return VMA_EV_NADA;
    }
    if (!m && !A.select) return VMA_EV_NADA;
    if (!m && A.select) { /* Select soltado solo: mantener el que tenía (lo que no haya cogido un paso anterior) */
        A.select = 0;
        uint32_t queda = g_mask[A.accion];
        if (!A.uno)
            for (int b = 0; b < VM_BOTONES; b++)
                if ((queda & (1u << b)) && cogido(b) >= 0) queda &= ~(1u << b);
        if (!queda) {
            snprintf(A.msg, sizeof A.msg, "no vale mantener: sus botones ya los tienen otras acciones; elige uno");
            A.fase = VMA_REPOSO, A.hay_quieto = 0, A.cambios++;
            return VMA_EV_REPETIDA;
        }
        if (!A.uno) A.prov[A.accion] = queda;
        A.msg[0] = 0;
        siguiente(ms);
        return A.fase == VMA_INACTIVO ? VMA_EV_FIN : VMA_EV_MANTENIDA;
    }
    for (int b = 0; b < VM_BOTONES; b++) {
        if (!(m & (1u << b))) continue;
        if (A.uno) {
            const int otra = vm_poner(A.accion, b);
            if (otra >= 0)
                snprintf(A.msg, sizeof A.msg, "%s pasa a %s; %s se queda con el de %s", BOT[b].nombre[0], ACC[A.accion], ACC[otra], ACC[A.accion]);
            else A.msg[0] = 0;
            siguiente(ms);
            return VMA_EV_FIN;
        }
        {
            const int c = cogido(b);
            if (c >= 0) {
                snprintf(A.msg, sizeof A.msg, "%s ya es de %s: elige otro", BOT[b].nombre[0], ACC[c]);
                A.fase = VMA_REPOSO, A.hay_quieto = 0, A.cambios++;
                return VMA_EV_REPETIDA;
            }
        }
        A.prov[A.accion] = 1u << b;
        A.msg[0] = 0;
        siguiente(ms);
        return A.fase == VMA_INACTIVO ? VMA_EV_FIN : VMA_EV_CAPTURADA;
    }
    return VMA_EV_NADA; /* solo cruceta u otro: nada */
}

int vm_asis_activo(void) { return A.fase != VMA_INACTIVO; }
int vm_asis_tragando(void) { return A.tragando; }
int vm_asis_fase(void) { return A.fase; }
int vm_asis_accion(void) { return A.fase == VMA_INACTIVO ? -1 : A.accion; }
int vm_asis_paso(void) { return A.uno ? 0 : A.paso; }
int vm_asis_pasos(void) { return A.uno ? 1 : VM_ACCIONES; }
uint32_t vm_asis_provisional(int a) { return a >= 0 && a < VM_ACCIONES && !A.uno && a < A.paso ? A.prov[a] : 0; }
const char* vm_asis_mensaje(void) { return A.msg; }
uint32_t vm_asis_cambios(void) { return A.cambios; }
