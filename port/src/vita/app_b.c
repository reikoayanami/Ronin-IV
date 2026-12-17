/* RKO (10/12/26 16:17) — T9.18a (B): los ganchos de B en la app de la Vita (app_b.h): el sonido de T9.14, la tarjeta de producción de T9.15 y el menú de
 * T9.16a/b en el juego vivo. Solo la Vita (como app_main.c: el análisis estático del PC compila todo port/src/vita con gcc).
 *
 * MODO DE PRUEBA DE B (para las pruebas del orquestador; nunca las partidas ni los .ini del usuario): si existe ux0:data/scon4/pruebas/app_prueba.txt,
 *   entreno.ini → ux0:data/scon4/pruebas/app_entreno.ini, mandos.ini → ux0:data/scon4/pruebas/app_mandos.ini y la tarjeta → el camino de producción
 *   con la raíz desviada (SCON4_TARJETA_RAIZ_PRUEBA, T9.15): ux0:data/scon4/tarjeta_prueba/app/A. El registro lo dice en la línea «B: modo de prueba».
 * Sin ese fichero: ux0:data/scon4/entreno.ini, ux0:data/scon4/mandos.ini y ux0:data/scon4/tarjeta/A (lo de producción). */
#if defined(__vita__)
#include "app_b.h"

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#include <psp2/ctrl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>
#include <vitaGL.h>

#include "audio/salida.h"
#include "audio/salida_disp.h"
#include "entreno.h"
#include "guest/gmem.h" /* RKO (11/12/26 10:59) — T9.19 (C): la traza del menú lee la RAM de consola (solo lectura) */
#include "gxestado.h"
#include "gxgl.h"
#include "menu_vita.h"
#include "musyx/mx_aux_hilo.h"
#include "os/sonido.h"
#include "os/tarjeta.h"
#include "plataforma.h"
#include "vita_mandos.h"
#include "vita_opciones.h"

#ifndef SCON4_VITAGL_MD5
#define SCON4_VITAGL_MD5 "sin-md5"
#endif

void appb_imgui_soltar(void); /* app_b_imgui.cpp: el contexto de ImGui de la pantalla de T9.17 fuera, antes de mv_iniciar */
void appb_imgui_aviso(const char* txt); /* RKO (11/12/26 11:08) — T9.19 (C): app_b_imgui.cpp: un aviso centrado (dentro del frame de ImGui) */
int appl_activo(void);         /* RKO (11/12/26 06:49) — T9.18b (A): el lockstep de C (débil en app_juego.c): sin .ini, tarjeta ni menú */

#define NUCLEO_AUDIO 1u                 /* con gxcola (núcleo 1): el juego va en el 0 y el render en el 2 (A) */
#define PRIO_AUDIO (0x10000100 - 4)     /* el mezclador, por encima de gxcola y del render (de serie, 0x10000100); el dispositivo va a −8 */
/* RKO (10/12/26 16:43) — T9.18a (B): el hilo «scon4-aux» de MusyX (D4, encendido por defecto en la Vita «en cualquier núcleo») AL NÚCLEO DEL JUEGO. El juego lo
 * espera en cada frame (mx_aux_hilo_juntar, en padr_hook); con la prioridad de serie, en el núcleo 1 (gxcola: gxgl_frame_cpu 61 ms en combate, e2) o
 * en el 2 (render) no corre mientras esos trabajan (el planificador de la Vita no reparte entre iguales) y el juego se queda esperándolo. En el 0 corre
 * cuando el juego se bloquea (la barrera c1 de gxcola, su propia junta): como mucho, lo de antes de D4 (≈ 1,45 ms en serie). */
#define NUCLEO_AUX 0u
#define PRIO_AUX_2 (0x10000100 - 2) /* RKO (11/12/26 11:51) — T9.19 (C): el aux de serie va al núcleo 2 con esta (más que el render, menos que el audio) */
/* RKO (11/12/26 06:52) — T9.18b (A): B1 de R: eo_res_defecto ya la declara entreno.h (EO_IMAGEN && MV_APP), no a mano aquí */
static const char PRUEBA[] = "ux0:data/scon4/pruebas/app_prueba.txt";

/* RKO (11/12/26 10:59) — T9.19 (C): EL HILO DE E/S («scon4-es», núcleo 2 con el render, prioridad por debajo de la de serie: casi todo es esperar al disco).
 * Vuelca la tarjeta diferida (gos_tarjeta_diferir: el hilo del juego solo captura; antes eran 25-40 ms de E/S en él) y lo que le encarguen con
 * appb_es_encargar (la E/S del registro de 10 s de A). Diagnósticos por fichero (pruebas/, se miran al arrancar):
 *   app_tarjeta_sincrona.txt   → la tarjeta como en T9.18b (volcado en el hilo del juego), para comparar el tirón;
 *   app_sonido_sin_estirar.txt → la salida de sonido como en T9.18b (sin el estirado del tiempo);
 *   app_sonido_estirar.txt     → «S O W» en ms (secuencia, solape, búsqueda) del estirado (de serie 40 8 10 desde 13:02, C2; antes 80 10 20);
 *   app_menu_traza.txt         → apunta en el registro cada cambio del estado del menú (0x80243160, 8 × s16), del modo (0x802261EC) y de la escena. */
#define PRIO_ES (0x10000100 + 8)
#define NUCLEO_ES 2u
static SceUID g_es_sema = -1;
static int g_es_h = -1;
static volatile int g_es_parar;
static void (*volatile g_es_fn)(void);
static uint32_t g_es_encargos, g_es_pisados;
static double g_es_ms_max, g_es_ms_suma;
static int g_traza_menu;
static unsigned g_nucleo_audio = NUCLEO_AUDIO, g_nucleo_aux = NUCLEO_AUX; /* T9.19 (C): con los diagnósticos de núcleo */

/* RKO (11/12/26 12:54) — T9.19 (C2): la tarjeta y los encargos, en DOS hilos (R-4 y la vuelta 5: un encargo del registro llegó a tardar 1011 ms, y una
 * captura de la tarjeta que llegase entonces esperaba detrás = el último guardado sin escribir todo ese rato). «scon4-es» solo vuelca la tarjeta;
 * «scon4-reg» (el mismo núcleo, prioridad un poco más baja) hace los encargos. Si «scon4-reg» no se crea, los encargos se hacen en el sitio. */
#define PRIO_REG (PRIO_ES + 2)
static SceUID g_reg_sema = -1;
static int g_reg_h = -1;
static void es_avisar(void) {
    if (g_es_sema >= 0) sceKernelSignalSema(g_es_sema, 1);
}
static int es_hilo(void* arg) { /* arg NULL = la tarjeta («scon4-es»); no NULL = los encargos («scon4-reg») */
    const int reg_hilo = arg != NULL;
    while (!g_es_parar) {
        SceUInt to = 100000; /* 100 ms: también mira solo */
        void (*fn)(void);
        sceKernelWaitSema(reg_hilo ? g_reg_sema : g_es_sema, 1, &to);
        if (!reg_hilo) {
            while (gos_tarjeta_diferida_trabajar()) {}
            continue;
        }
        fn = __atomic_exchange_n(&g_es_fn, NULL, __ATOMIC_ACQ_REL);
        if (fn) {
            const uint64_t t0 = plat_us();
            double ms;
            fn();
            ms = (double)(plat_us() - t0) / 1000.0;
            g_es_ms_suma += ms;
            if (ms > g_es_ms_max) g_es_ms_max = ms;
        }
    }
    return 0;
}
static void es_arrancar(void) {
    if (g_es_h >= 0) return;
    g_es_sema = sceKernelCreateSema("scon4-es", 0, 0, 64, NULL);
    if (g_es_sema < 0) return;
    g_es_h = plat_hilo_crear("scon4-es", es_hilo, NULL, 256u << 10, 1u << NUCLEO_ES, PRIO_ES);
    if (g_es_h < 0) return;
    g_reg_sema = sceKernelCreateSema("scon4-reg", 0, 0, 64, NULL);
    if (g_reg_sema >= 0) g_reg_h = plat_hilo_crear("scon4-reg", es_hilo, (void*)1, 256u << 10, 1u << NUCLEO_ES, PRIO_REG);
}
void appb_es_encargar(void (*fn)(void)) {
    if (g_reg_h < 0 || g_es_parar) {
        fn();
        return;
    }
    g_es_encargos++;
    if (__atomic_exchange_n(&g_es_fn, fn, __ATOMIC_ACQ_REL) != NULL) g_es_pisados++; /* el anterior aún sin hacer: uno basta */
    sceKernelSignalSema(g_reg_sema, 1);
}
static void es_parar(void) {
    if (g_es_h < 0) return;
    gos_tarjeta_diferir(NULL); /* lo pendiente, volcado (aquí si el hilo no llega) y apagado */
    g_es_parar = 1;
    es_avisar();
    if (g_reg_h >= 0) sceKernelSignalSema(g_reg_sema, 1);
    plat_hilo_esperar(g_es_h, NULL, 0);
    if (g_reg_h >= 0) plat_hilo_esperar(g_reg_h, NULL, 0);
    g_es_h = -1, g_reg_h = -1;
    { /* un encargo que se quedó sin hacer */
        void (*fn)(void) = __atomic_exchange_n(&g_es_fn, NULL, __ATOMIC_ACQ_REL);
        if (fn) fn();
    }
}

/* RKO (11/12/26 11:08) — T9.19 (C): EN LA VITA, SOLO 1 CONTRA 1 (decisión del usuario 27/11/26, T9.7; ADR 008 «3-4 jugadores»: un filtro del host, sin tocar la
 * simulación). El menú lo mueve el guion m_title.seq (VM SEQ, en la ISO): ocultar sus cartas sería cambiar el juego. El filtro mira la RAM de
 * consola (solo lectura) en appb_mando: si el modo de combate (GameCfg+0x14, 0x802261EC) es de más de 2 luchadores y el juego está en la escena
 * de la selección de personajes, mete B (la acción B del perfil de mandos, pulsada y soltada a frames alternos) hasta salir de ella, y el render
 * pinta 4 s el aviso «En la Vita, solo 1 contra 1». Apagado en el lockstep (sin appb_mando); en la app, encendido de serie (usuario, 11/12/26 11:16) salvo con pruebas/app_sin_filtro4.txt. */
static uint32_t ram32(uint32_t a);
static int g_filtro4 = 1; /* ENCENDIDO de serie: decisión del usuario 11/12/26 11:16 (C-1); pruebas/app_sin_filtro4.txt lo apaga */
static volatile uint64_t g_aviso_hasta; /* plat_us hasta el que se pinta el aviso */
static uint32_t g_filtro4_veces, g_filtro4_frames;
#define ESCENA_SELECCION 5 /* confirmado en el PC (PAD-ESCENA de los sg4_modo_*: el modo se fija en la escena 3 y 7 frames después entra en la 5; de la 5 se vuelve a la 3 con el modo a 0); falta verlo en el aparato */
static int modo_prohibido(int m) {
    switch (m) {
    case 3:  /* Battle Mode: 2P vs 2CPU (cuatro) */
    case 20: /* 4 Player Battle */
    case 23: /* 2P Survival */
    case 12: /* Battle Mode: Three Man Cell (seis) */
    case 11: /* Watch Mode: Three Man Cell */
    case 4: case 13: case 26: case 27: /* Three Man Cell del menú principal (seis) */
        return 1;
    }
    return 0;
}
static uint32_t ctrl_de_accion(int accion) { /* un bit de sceCtrl que el perfil asigna a esa acción (0 si ninguno) */
    const uint32_t m = vm_botones(accion);
    uint32_t bit;
    for (bit = 1; bit <= 0x8000u; bit <<= 1)
        if (vm_mascara_de_ctrl(bit) & m) return bit;
    if (vm_mascara_de_ctrl(VM_CTRL_TRASERO) & m) return VM_CTRL_TRASERO; /* RKO (11/12/26 12:17) — T9.19 (C): el toque trasero también cuenta */
    return 0;
}
static uint32_t filtro4(uint32_t b) {
    static int fase;
    const uint32_t bb = ctrl_de_accion(VM_B);
    uint32_t bit;
    if (!modo_prohibido((int)ram32(0x802261ECu)) || (int)ram32(0x80223470u) != ESCENA_SELECCION) {
        fase = 0;
        return b;
    }
    if (fase == 0) {
        g_filtro4_veces++;
        g_aviso_hasta = plat_us() + 4000000u;
        app_reg("C: filtro de 1 contra 1: modo %d en la selección → vuelta atrás con B y aviso\n", (int)ram32(0x802261ECu));
    }
    g_filtro4_frames++;
    for (bit = 1; bit <= 0x8000u; bit <<= 1) /* nada de A ni de START mientras tanto */
        if (vm_mascara_de_ctrl(bit) & vm_botones(VM_A)) b &= ~bit;
    if (vm_mascara_de_ctrl(VM_CTRL_TRASERO) & vm_botones(VM_A)) b &= ~VM_CTRL_TRASERO; /* RKO (11/12/26 12:17) — T9.19 (C): y el toque trasero, si es A */
    b &= ~(uint32_t)VM_CTRL_START;
    if (++fase & 2) b |= bb; /* B pulsado 2 frames, soltado 2 */
    else b &= ~bb;
    return b;
}
static void sobre(void* ud) { /* dentro del frame de ImGui de mv_dibujar: el aviso y el visor */
    (void)ud;
    if (plat_us() < g_aviso_hasta) appb_imgui_aviso("En la Vita, solo 1 contra 1\n(los modos de 3 y 4 luchadores no están)");
    if (app_visor_activo()) app_visor_dibujar(NULL);
}

/* la traza del menú (con app_menu_traza.txt), en appb_mando (hilo del juego, una vez por frame lógico) */
static uint32_t ram32(uint32_t a) {
    const uint8_t* q = (const uint8_t*)GMEM_HOST_BASE + (a & 0x3FFFFFFFu);
    return (uint32_t)q[0] << 24 | (uint32_t)q[1] << 16 | (uint32_t)q[2] << 8 | q[3];
}
static int ram16(uint32_t a) {
    const uint8_t* q = (const uint8_t*)GMEM_HOST_BASE + (a & 0x3FFFFFFFu);
    return (int16_t)((uint16_t)q[0] << 8 | q[1]);
}
static void traza_menu(void) {
    static int ant[11], hay;
    int v[11], i, cambio = !hay;
    for (i = 0; i < 8; i++) v[i] = ram16(0x80243160u + 2u * (uint32_t)i);
    v[8] = (int)ram32(0x802261ECu), v[9] = (int)ram32(0x802261E8u), v[10] = (int)ram32(0x80223470u);
    for (i = 0; i < 11 && !cambio; i++) cambio = v[i] != ant[i];
    if (!cambio) return;
    app_reg("C: menú [%d %d %d %d %d %d %d %d] modo %d juego %d escena %d\n", v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8], v[9], v[10]);
    memcpy(ant, v, sizeof ant), hay = 1;
}

/* ---------------------------------------------------------------------------------------------------- el registro ---- */
static FILE* g_reg; /* el de appb_preparar (si no, app_reg de A) */
static void reg(const char* fmt, ...) {
    char l[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(l, sizeof l, fmt, ap);
    va_end(ap);
    if (g_reg) fputs(l, g_reg), fflush(g_reg);
    else app_reg("%s", l);
}

/* ---------------------------------------------------------------------------- el cerrojo de ImGui (giro + espera) ---- */
static volatile int g_cerrojo;
static void cerrar_imgui(void) {
    unsigned v = 0;
    while (__atomic_exchange_n(&g_cerrojo, 1, __ATOMIC_ACQUIRE))
        if (++v > 64u) sceKernelDelayThread(50), v = 0; /* juego (núcleo 0) y render (núcleo 2): el que lo tiene no tarda (≤ 1 ms el frame del menú) */
}
static void abrir_imgui(void) { __atomic_store_n(&g_cerrojo, 0, __ATOMIC_RELEASE); }

/* ---------------------------------------------------------------------------------------------------- el estado ---- */
static int g_prueba;               /* el modo de prueba de B */
static int g_sonido_ok;            /* au_abrir bien y la salida abierta */
static int g_menu_ok, g_menu_fallo; /* mv_iniciar (en el 1.er appb_encima: el render es el dueño de vitaGL) */
static volatile int g_pausado;     /* el menú abierto (o su cierre sin acabar): el juego quieto */
static int g_cierre_pend;          /* el menú se cerró y falta aplicar/guardar (solo en pausa: gxcola quieta) */
static uint64_t g_t_ant, g_t_abierto;
static uint32_t g_aplicados, g_guardados, g_guardar_mal;

static int existe(const char* ruta) {
    SceIoStat st;
    return sceIoGetstat(ruta, &st) >= 0;
}

static unsigned fp_leer(void) { /* el FPSCR de este hilo (lo de control: AHP, DN, FZ, RMode), como TA del banco */
    unsigned r;
    __asm__ volatile("vmrs %0, fpscr" : "=r"(r));
    return r & 0x07C00000u;
}

/* los hilos de la salida: plat_hilo_crear (trampolín por hilo), con el mezclador por encima de la prioridad de serie */
static int crear_audio(const char* nombre, int (*fn)(void*), void* arg, unsigned pila, unsigned nucleos, int prioridad) {
    return plat_hilo_crear(nombre, fn, arg, pila, nucleos, prioridad ? prioridad : PRIO_AUDIO);
}

/* ------------------------------------------------------------------------------------------------- (0) y (1) ---- */
void appb_antes_de_boot(void) { gos_sonido_fijar(1); }

int appb_preparar(const char* iso, FILE* r) {
    int rc, mal = 0;
    const char *ini = NULL, *mandos = NULL;
    uint64_t t0 = plat_us();
    g_reg = r;
    if (appl_activo()) { /* T9.18b (A): el lockstep (como lockstep.sh: sin tarjeta ni opciones) — solo el sonido */
        g_menu_fallo = 1;
        reg("B: LOCKSTEP: sin entreno.ini, mandos.ini, tarjeta ni menú\n");
        goto sonido;
    }
    g_prueba = existe(PRUEBA);
    if (g_prueba) {
        ini = "ux0:data/scon4/pruebas/app_entreno.ini";
        mandos = "ux0:data/scon4/pruebas/app_mandos.ini";
        setenv("SCON4_TARJETA_RAIZ_PRUEBA", "ux0:data/scon4/tarjeta_prueba/app", 1);
        reg("B: modo de prueba (%s): ini %s, mandos %s, tarjeta ux0:data/scon4/tarjeta_prueba/app/A\n", PRUEBA, ini, mandos);
    }
    /* las opciones (entreno.ini) y los mandos (mandos.ini). RKO (10/12/26 17:28) — T9.18a (B): decisión del usuario: la resolución interna por defecto es
     * 480 en la Vita de mano y 544 en la PSTV (eo_res_defecto, antes de vo_cargar; la línea «resolucion» de un entreno.ini que ya exista manda) */
    /* RKO (11/12/26 14:21) — T9.19 (orq): decisión del usuario al cierre, con la tabla de la PSTV (480 ≈ 16-18 frame/s, 960 ≈ 9): 480×272 de serie en las dos
     * consolas; la fila del menú se queda (VO_RES_FIJA sigue en 0) y la línea «resolucion» de un entreno.ini que ya exista sigue mandando */
    eo_res_defecto(272);
    rc = vo_cargar(ini);
    reg("B: opciones %s (vo_cargar %d%s%s); aparato %s: resolución por defecto %d, en uso %d\n", vo_ruta(), rc, vo_aviso()[0] ? ": " : "", vo_aviso(),
        vm_pstv() ? "PS TV" : "PS Vita", 272, eo_opciones()->res_alto);
    vm_modo_ext2(1);
    rc = vm_cargar(mandos);
    reg("B: mandos %s (vm_cargar %d%s%s); perfil «%s»%s\n", vm_ruta(), rc, vm_aviso()[0] ? ": " : "", vm_aviso(), vm_perfil_nombre(),
        vm_es_defecto() ? " (de serie)" : "");
    /* la tarjeta: el camino de producción (gos_tarjeta_arranque(1): crear la carpeta con la lección del EACCES y fijarla, saltando los .gci que no se
     * pueden cargar) */
    rc = gos_tarjeta_arranque(1);
    reg("B: tarjeta gos_tarjeta_arranque(1) = %d: %s (.bak recuperados %u)\n", rc, gos_tarjeta_descripcion(), gos_tarjeta_cuentas()->recuperados);
    if (rc != 0) mal |= 1;
    /* RKO (11/12/26 10:59) — T9.19 (C): la tarjeta diferida (el hilo de E/S vuelca; el del juego solo captura) y la traza del menú */
    es_arrancar(); /* (también para la E/S del registro de A) */
    if (rc == 0 && gos_tarjeta_persiste() && g_es_h >= 0 && !existe("ux0:data/scon4/pruebas/app_tarjeta_sincrona.txt")) {
        gos_tarjeta_diferir(es_avisar);
        reg("C: tarjeta DIFERIDA (hilo de E/S «scon4-es» %d, núcleo %u, prioridad 0x%08X; encargos en «scon4-reg» %d)\n", g_es_h, NUCLEO_ES, (unsigned)PRIO_ES,
            g_reg_h); /* T9.19 (C2, 12:55): + el hilo de los encargos */
    } else {
        reg("C: tarjeta en el hilo del juego como en T9.18b (%s); hilo de E/S %d\n",
            rc != 0 ? "sin tarjeta" : !gos_tarjeta_persiste() ? "no persiste" : g_es_h < 0 ? "sin hilo de E/S" : "pruebas/app_tarjeta_sincrona.txt", g_es_h);
    }
    g_traza_menu = existe("ux0:data/scon4/pruebas/app_menu_traza.txt");
    g_filtro4 = !existe("ux0:data/scon4/pruebas/app_sin_filtro4.txt"); /* T9.19 (C): de serie, encendido (usuario, 11:16) */
    reg("C: filtro de 1 contra 1 %s\n", g_filtro4 ? "ENCENDIDO (modos 3 20 23 12 11 4 13 26 27 en la escena 5 → atrás)" : "apagado (pruebas/app_sin_filtro4.txt)");
    if (g_traza_menu) reg("C: TRAZA DEL MENÚ (pruebas/app_menu_traza.txt): cada cambio de menú[0..7], modo, juego y escena\n");
sonido:
    /* RKO (11/12/26 11:03) — T9.19 (C): diagnósticos de núcleo (A, AVISOS 10:59): pruebas/app_audio_nucleo2.txt → el mezclador y el dispositivo al núcleo 2
     * (el del render, que pasa el frame esperando a la GPU) en vez del 1 (el del trabajador de gxcola, camino crítico); pruebas/app_aux_nucleo2.txt
     * → el hilo aux de MusyX al núcleo 2 en vez del 0 (el del juego, que lo espera en cada frame) */
    g_nucleo_audio = existe("ux0:data/scon4/pruebas/app_audio_nucleo2.txt") ? 2u : NUCLEO_AUDIO;
    /* RKO (11/12/26 13:32) — T9.19 (C2): pruebas/app_audio_nucleo3.txt → al núcleo 3 (el del expansor de O1 y el ayudante de A): con el trabajador del
     * núcleo 1 como cuello a ≤ 720 (A, vuelta 6), medir dónde estorba menos el mezclador (≈ 5 %) + el estirado (≈ 4 %) */
    if (g_nucleo_audio == NUCLEO_AUDIO && existe("ux0:data/scon4/pruebas/app_audio_nucleo3.txt")) g_nucleo_audio = 3u;
    /* RKO (11/12/26 11:51) — T9.19 (C): el aux de MusyX DE SERIE en el núcleo 2, como el banco (TA: ta_auxn = 2). En el 0, con el juego, la junta de
     * cada tic esperaba un trabajo que corría en su propio núcleo (A, vuelta 3: tics de MusyX 7,2-7,4 ms de pared por frame frente a ≈ 3,4 en el
     * banco). pruebas/app_aux_nucleo0.txt = lo de antes (en el 0) */
    g_nucleo_aux = existe("ux0:data/scon4/pruebas/app_aux_nucleo0.txt") ? 0u : 2u;
    mx_aux_hilo_nucleos(1u << g_nucleo_aux); /* antes de gos_init: el hilo se crea con la primera llamada apuntada */
    /* T9.19 (C): en el 2, por encima del render (0x10000100) para que no lo tape (el motivo de T9.18a para llevarlo al 0); en el 0, la de serie */
    mx_aux_hilo_prioridad(g_nucleo_aux == 2u ? PRIO_AUX_2 : 0);
    /* el sonido: la salida de la Vita (sceAudioOut, 2 búferes) con el mezclador en el núcleo 1 */
    if (!gos_sonido()) gos_sonido_fijar(1); /* (si A no llamó a appb_antes_de_boot) */
    {
        AuDispHilos hh = {crear_audio, plat_hilo_esperar};
        AuDispCfg cfg;
        memset(&cfg, 0, sizeof cfg);
        cfg.nucleos = 1u << g_nucleo_audio; /* T9.19 (C) */
        cfg.fp = fp_leer(), cfg.con_fp = 1;
        /* RKO (11/12/26 10:59) — T9.19 (C): el estirado del tiempo (salvo con pruebas/app_sonido_sin_estirar.txt; S O W de pruebas/app_sonido_estirar.txt) */
        cfg.estirar = !existe("ux0:data/scon4/pruebas/app_sonido_sin_estirar.txt");
        {
            FILE* f = fopen("ux0:data/scon4/pruebas/app_sonido_estirar.txt", "r");
            if (f) {
                if (fscanf(f, "%u %u %u", &cfg.est_sec_ms, &cfg.est_sol_ms, &cfg.est_busca_ms) != 3) cfg.est_sec_ms = cfg.est_sol_ms = cfg.est_busca_ms = 0;
                fclose(f);
            }
            /* RKO (11/12/26 12:28) — T9.19 (C2): pruebas/app_sonido_tempo_min.txt «P [lo que sea]» = el tempo más bajo del estirado en % (9-100; de serie 8) */
            f = fopen("ux0:data/scon4/pruebas/app_sonido_tempo_min.txt", "r");
            if (f) {
                if (fscanf(f, "%u", &cfg.est_tempo_min_pct) != 1) cfg.est_tempo_min_pct = 0;
                fclose(f);
            }
            /* RKO (11/12/26 12:32) — T9.19 (C2): pruebas/app_sonido_margen.txt «M [lo que sea]» = el margen del control en fotos (1-6; de serie 2 desde 13:02, antes 3): menos = menos retraso */
            f = fopen("ux0:data/scon4/pruebas/app_sonido_margen.txt", "r");
            if (f) {
                if (fscanf(f, "%u", &cfg.est_margen_fotos) != 1 || cfg.est_margen_fotos > 6u) cfg.est_margen_fotos = 0;
                fclose(f);
            }
        }
        /* T9.19 (C2, 13:02): de serie 40/8/10 y margen 2 (antes 80/10/20 y 3) */
        reg("C: estirado del tiempo %s (S %u, O %u, W %u ms; 0 = de serie 40/8/10; tempo mínimo %u %%, 0 = 8; margen %u fotos, 0 = 2)\n",
            cfg.estirar ? "ENCENDIDO" : "apagado (app_sonido_sin_estirar.txt)", cfg.est_sec_ms, cfg.est_sol_ms, cfg.est_busca_ms, cfg.est_tempo_min_pct,
            cfg.est_margen_fotos);
        au_disp_hilos(&hh);
        au_disp_config(&cfg, 1u << g_nucleo_audio);
        rc = au_abrir(iso, 1, NULL);
        g_sonido_ok = rc == 0 && au_abierta();
        vo_sonido_aplicar(); /* «sonido reducido» del .ini */
        reg("B: sonido %s (au_abrir %d; mezclador y dispositivo en el núcleo %u, prioridad 0x%08X/−8; MusyX aux en el núcleo %u; FPSCR 0x%08X; "
            "sonido reducido %s)\n",
            g_sonido_ok ? "ABIERTO" : "SIN ABRIR", rc, g_nucleo_audio, (unsigned)PRIO_AUDIO, g_nucleo_aux, cfg.fp, au_sonido_reducido_vale() ? "sí" : "no");
        if (!g_sonido_ok) mal |= 2;
    }
    reg("B: appb_preparar en %.1f ms\n", (double)(plat_us() - t0) / 1000.0);
    g_reg = NULL; /* desde aquí, app_reg de A (el render y el juego escriben a la vez: que lo ordene A) */
    return mal;
}

int appb_imagen_tam(struct VoImagen* im) {
    vo_imagen_tam(im);
    return 1;
}

/* ------------------------------------------------------------------------------------------------- (2) y (3) ---- */
static void menu_abierto_ahora(uint64_t ahora) {
    if (g_pausado) return;
    __atomic_store_n(&g_pausado, 1, __ATOMIC_SEQ_CST);
    g_t_abierto = ahora;
    au_pausa(1);
}

uint32_t appb_mando(uint32_t b, uint8_t lx, uint8_t ly, uint64_t ahora) {
    uint32_t al;
    if (g_traza_menu) traza_menu(); /* T9.19 (C) */
    if (g_filtro4) b = filtro4(b);   /* T9.19 (C): antes del menú de B (con él abierto el juego no ve nada) */
    if (!g_menu_ok) return b; /* hasta que el render inicie el menú: tal cual */
    cerrar_imgui();
    al = mv_entrada(b, lx, ly, ahora);
    if (mv_abierto()) menu_abierto_ahora(ahora);
    abrir_imgui();
    return al;
}

int appb_menu_abierto(void) { return __atomic_load_n(&g_pausado, __ATOMIC_SEQ_CST); }

/* --------------------------------------------------------------------------------------------------------- (4) ---- */
static void reponer_gl(const struct GxGl* g) {
    /* R1 de T9.16a: el menú deja el framebuffer 0, el viewport 960×544 y el scissor apagado; gxgl no los repone al empezar el frame: como los deja
     * gxgl_presentar al acabar (el EFB, VPW(ancho) × alto, scissor encendido) */
    if (g == NULL) return;
    glBindFramebuffer(GL_FRAMEBUFFER, g->fbo);
    glViewport(0, 0, (GLsizei)(g->cfg.ancho + (g->cfg.ancho & 1u)), (GLsizei)g->cfg.alto);
    glEnable(GL_SCISSOR_TEST);
}

static void cierre(void) {
    /* en pausa (gxcola quieta, el juego quieto): lo de «al cerrar» y guardar */
    struct GxGl* g = app_gxgl();
    struct GxEstado* es = app_gxestado();
    const int ra = g && es ? vo_imagen_aplicar(g, es) : -9;
    const int rg = vo_guardar(), rm = vm_guardar();
    if (ra == 1) g_aplicados++;
    if (rg == 0 && rm == 0) g_guardados++;
    else g_guardar_mal++;
    reg("B: menú cerrado tras %.1f s: vo_imagen_aplicar %d (EFB %ux%u ss %u %s), vo_guardar %d, vm_guardar %d%s%s%s\n",
        (double)(plat_us() - g_t_abierto) / 1e6, ra, g ? g->cfg.ancho : 0u, g ? g->cfg.alto : 0u, g ? (unsigned)g->ss : 0u,
        g && g->cfg.ancho169 ? "16:9" : "4:3", rg, rm, vo_aviso()[0] || vm_aviso()[0] ? "; aviso: " : "", vo_aviso(), vm_aviso());
}

void appb_encima(int pausa) {
    const uint64_t t0 = plat_us();
    int cerrado = 0, dibujado = 0;
    if (!g_menu_ok) {
        MvCfg mc;
        if (g_menu_fallo) return;
        appb_imgui_soltar();
        memset(&mc, 0, sizeof mc);
        mc.gxp_dir = gxgl_vita_gxp_dir, mc.vgl_md5 = SCON4_VITAGL_MD5, mc.fuente_px = 26, mc.confirmar = 0, mc.mantener_ms = 600;
        if (mv_iniciar(&mc) != 0) {
            g_menu_fallo = 1;
            reg("B: mv_iniciar FALLA: %s (sin menú: el mando va tal cual)\n", mv_error());
            return;
        }
        reg("B: menú iniciado en %.1f ms (ImGui %s; Select+Start 0,6 s lo abre)\n", (double)(plat_us() - t0) / 1000.0, mv_version());
        g_t_ant = t0;
        __atomic_store_n(&g_menu_ok, 1, __ATOMIC_SEQ_CST);
    }
    if (pausa) {
        /* el juego está quieto en su gancho: el mando del menú lo leo yo aquí */
        SceCtrlData c;
        uint32_t b;
        memset(&c, 0, sizeof c);
        if (vm_ext2()) sceCtrlPeekBufferPositiveExt2(0, &c, 1);
        else sceCtrlPeekBufferPositive(0, &c, 1);
        b = c.buttons | vm_trasero_leer();
        if (!c.lx && !c.ly && !c.rx && !c.ry) c.lx = c.ly = c.rx = c.ry = 128; /* R1 de T9.16b: los 4 a 0 = sin modo analógico */
        sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DEFAULT);
        cerrar_imgui();
        mv_entrada(b, c.lx, c.ly, t0);
        abrir_imgui();
    }
    cerrar_imgui();
    { /* RKO (11/12/26 06:44) — T9.18b (A): + el visor de A (app_visor_dibujar, debajo del menú, en el mismo frame de ImGui); apagado, ni frame de ImGui */
        const int vis = app_visor_activo(), av = plat_us() < g_aviso_hasta; /* T9.19 (C): + el aviso del filtro de 1 contra 1 */
        mv_sobre(vis || av ? sobre : NULL, NULL);
        if (mv_abierto() || vis || av) {
            mv_dibujar((float)((t0 - g_t_ant) / 1e6));
            dibujado = 1;
        }
    }
    cerrado = mv_cerrado(); /* (mv_dibujar cierra en el acto con «Sí, salir») */
    abrir_imgui();
    g_t_ant = t0;
    if (cerrado) g_cierre_pend = 1;
    if (g_cierre_pend && pausa) {
        g_cierre_pend = 0;
        cierre();
        dibujado = 1; /* (gxgl_cambiar_tam toca el estado de GL) */
        if (mv_salir_pedido()) {
            reponer_gl(app_gxgl());
            reg("B: «Salir del port» confirmado\n");
            app_salir(0);
            return;
        }
        au_pausa(0);
        __atomic_store_n(&g_pausado, 0, __ATOMIC_SEQ_CST);
    }
    if (dibujado) reponer_gl(app_gxgl());
}

/* --------------------------------------------------------------------------------------------------------- (5) ---- */
void appb_cerrar(void) {
    static int hecho;
    AuDispCuentas c;
    const TarjetaCuentas* tc = gos_tarjeta_cuentas();
    if (hecho++) return;
    es_parar(); /* T9.19 (C): lo pendiente de la tarjeta, volcado; el hilo de E/S, parado */
    if (g_menu_ok) {
        const int rg = vo_guardar(), rm = vm_guardar();
        reg("B: al salir: vo_guardar %d, vm_guardar %d (0 = bien o nada que guardar)\n", rg, rm);
    }
    au_cerrar();
    au_disp_cuentas(&c);
    reg("B: audio al salir: dispositivo %s, %llu bloques de %u, faltas %u, recortes %u, perdidas %u, tardes %u, huecos %u (máx %.1f ms), latencia %.1f ms (máx "
        "%.1f), razón %.5f (%.5f..%.5f), núcleo %d, error 0x%08X\n",
        c.abierto ? "abierto" : "sin abrir", (unsigned long long)c.bloques, AU_DISP_GRANO, c.faltas, c.recortes, c.perdidas, c.tardes, c.huecos, c.hueco_max_ms,
        c.lat_media_ms, c.lat_max_ms, c.razon, c.razon_min, c.razon_max, c.nucleo, (unsigned)c.error);
    reg("B: tarjeta al salir: %s; operaciones %u, volcados %u, escritos %u, errores %u, .bak recuperados %u (lo pendiente lo vuelca su atexit)\n",
        gos_tarjeta_descripcion(), tc->operaciones, tc->volcados, tc->escritos, tc->errores, tc->recuperados);
    { /* RKO (11/12/26 10:59) — T9.19 (C) */
        const TarjetaDiferidaCuentas* d = gos_tarjeta_diferida_cuentas();
        reg("C: tarjeta diferida: capturas %u (sustituidas %u), volcadas %u, fallos %u; captura media %.0f µs (máx %.0f) en el hilo del juego; volcado medio %.1f ms "
            "(máx %.1f) en el hilo de E/S; en el hilo del juego %u operaciones, media %.2f ms (máx %.2f); encargos de E/S %u (pisados %u, máx %.1f ms)\n",
            d->capturas, d->sustituidas, d->volcadas, d->fallos, d->capturas ? d->captura_us_suma / d->capturas : 0.0, d->captura_us_max,
            d->volcadas ? d->volcar_ms_suma / d->volcadas : 0.0, d->volcar_ms_max, d->juego_n, d->juego_n ? d->juego_ms_suma / d->juego_n : 0.0, d->juego_ms_max,
            (unsigned)g_es_encargos, (unsigned)g_es_pisados, g_es_ms_max);
        /* RKO (11/12/26 12:53) — T9.19 (C2): la ventana del diferido (R-4): de la captura —el juego ya dice «guardado»— al disco */
        reg("C: tarjeta diferida: captura → disco media %.1f ms (máx %.1f) en %u volcados\n", d->volcadas ? d->disco_ms_suma / d->volcadas : 0.0,
            d->disco_ms_max, d->volcadas);
        reg("C: audio al salir: estirado %llu bloques (%.1f s; tempo medio %.2f, mín %.2f), entradas %u, salidas %u, faltas en él %u, pasos %llu, %.0f µs de CPU; "
            "mezclador %.1f s de %llu fotos; retraso real en el estirado %.0f ms de media (máx %.0f)\n", /* T9.19 (C2, 12:33): + el retraso */
            (unsigned long long)c.est_bloques, (double)c.est_bloques * AU_DISP_GRANO / AU_DISP_HZ, c.est_bloques ? c.est_tempo_suma / (double)c.est_bloques : 0.0,
            c.est_tempo_min, c.est_entradas, c.est_salidas, c.est_faltas, (unsigned long long)c.est_pasos, c.est_us, (double)c.mezcla_us / 1e6,
            (unsigned long long)c.mezcla_fotos, c.est_bloques ? c.est_retraso_suma_ms / (double)c.est_bloques : 0.0, c.est_retraso_max_ms);
    }
    reg("C: filtro de 1 contra 1: %u veces, %u frames con B metida\n", g_filtro4_veces, g_filtro4_frames); /* T9.19 (C) */
    reg("B: menú: aperturas %u, cierres %u, aplicados %u, guardados %u (mal %u)\n", mv_est.aperturas, mv_est.cierres, g_aplicados, g_guardados, g_guardar_mal);
}

/* --------------------------------------------------------------------------------------------------------- (6) ---- */
void appb_linea(char* buf, unsigned n) {
    AuDispCuentas c;
    MxAuxHiloCuentas x;
    static MxAuxHiloCuentas x0;
    const TarjetaCuentas* tc = gos_tarjeta_cuentas();
    if (!n) return;
    au_disp_cuentas(&c); /* (sin cerrojo: cifras de diagnóstico) */
    mx_aux_hilo_cuentas(&x);
    /* RKO (10/12/26 16:43) — T9.18a (B): + el hilo aux de MusyX desde la línea anterior: juntas con algo pendiente, de ellas cuántas lo encontraron sin acabar
     * (el juego esperó) y cuántas durmieron */
    snprintf(buf, n, "audio %s bloques %llu faltas %u recortes %u tardes %u huecos %u lat máx %.0f ms; aux %s juntas %llu esperas %llu dormidas %llu; "
             "menú %s (abierto %u veces); tarjeta op %u esc %u err %u",
             g_sonido_ok ? "sí" : "NO", (unsigned long long)c.bloques, c.faltas, c.recortes, c.tardes, c.huecos, c.lat_max_ms, x.hilo_vivo ? "hilo" : "en el tic",
             (unsigned long long)(x.juntas - x0.juntas), (unsigned long long)(x.esperas - x0.esperas), (unsigned long long)(x.dormidas - x0.dormidas),
             !g_menu_ok ? (g_menu_fallo ? "FALLA" : "sin iniciar") : g_pausado ? "ABIERTO" : "cerrado", mv_est.aperturas, tc->operaciones, tc->escritos, tc->errores);
    x0 = x;
    { /* RKO (11/12/26 10:59) — T9.19 (C): desde la línea anterior: el estirado (% del tiempo, tempo medio, entradas/salidas, faltas en él), el mezclador (ms de pared
       * por s y µs por foto) y la tarjeta diferida (capturas, volcadas, máx de captura y de volcado) */
        static AuDispCuentas c0;
        static uint64_t t_ant;
        const TarjetaDiferidaCuentas* d = gos_tarjeta_diferida_cuentas();
        const uint64_t ahora = plat_us();
        const double seg = t_ant ? (double)(ahora - t_ant) / 1e6 : 0.0;
        const uint64_t eb = c.est_bloques - c0.est_bloques, mf = c.mezcla_fotos - c0.mezcla_fotos;
        const size_t l = strlen(buf);
        if (l + 1 < n)
            /* RKO (11/12/26 12:33) — T9.19 (C2): + el retraso del sonido en tiempo real (media de la línea; máx de la sesión) */
            snprintf(buf + l, n - l, "; C: estirado %.0f %% (tempo %.2f, retraso %.0f ms, máx %.0f) ent %u sal %u faltas %u; mezclador %.1f ms/s (%.0f µs/foto); tarjeta cap %u vol %u (máx %.0f µs / %.1f ms; hilo del juego máx %.1f ms; captura → disco máx %.1f ms)",
                     seg > 0 ? 100.0 * (double)eb * AU_DISP_GRANO / AU_DISP_HZ / seg : 0.0, eb ? (c.est_tempo_suma - c0.est_tempo_suma) / (double)eb : 1.0,
                     eb ? (c.est_retraso_suma_ms - c0.est_retraso_suma_ms) / (double)eb : 0.0, c.est_retraso_max_ms,
                     c.est_entradas - c0.est_entradas, c.est_salidas - c0.est_salidas, c.est_faltas - c0.est_faltas,
                     seg > 0 ? (double)(c.mezcla_us - c0.mezcla_us) / 1000.0 / seg : 0.0, mf ? (double)(c.mezcla_us - c0.mezcla_us) / (double)mf : 0.0,
                     d->capturas, d->volcadas, d->captura_us_max, d->volcar_ms_max, d->juego_ms_max, d->disco_ms_max); /* T9.19 (C2, 12:53): + captura → disco */
        c0 = c, t_ant = ahora;
    }
}
#endif /* __vita__ */
