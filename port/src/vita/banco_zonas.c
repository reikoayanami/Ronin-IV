/* RKO (25/11/26 20:16) — T9.1 (A): el pase P por zonas, la calibración de los MHz (pase MHZ) y libperf en scon4-banco (lo que hace cada zona,
 * en banco_zonas.h). Los ganchos son envoltorios de enlazador (-Wl,--wrap=X): solo existen en el enlace de scon4-banco, llaman siempre a la
 * función de verdad (__real_X) con los mismos argumentos y, fuera de un pase con zonas, no hacen nada más; ni src/ ni scon4-core cambian.
 * Relojes (el más barato que haya): en la Vita con libperf, el contador de ciclos de la PMU del A9 (PMCCNTR, leído desde el modo usuario porque
 * libperf abre PMUSERENR al proceso; por hilo: no cuenta cuando el hilo no corre); en el PC, rdtsc; si no, plat_us (sceKernelGetProcessTimeWide,
 * una llamada al sistema que en el hilo del juego pasa además por el trampolín: cara, por eso sin «fino» lo solo-GX solo se cuenta).
 * libperf (shoui520/libperf, MIT; build/t91/a/ext): no está en el repo; con -DSCON4_LIBPERF=<su build> se enlaza su stub débil de ScePerf,
 * libperf.suprx va en el vpk y libperf.skprx se carga en caliente desde ux0:data/scon4/ (abajo). Las 5 funciones que se usan se declaran aquí abajo (no hace falta su cabecera). */
#include "banco_zonas.h"

#include <math.h> /* T9.4 (B): cosf/sinf/sqrtf del microbanco de O2 */
#include <stdlib.h>
#include <string.h>

#include "plataforma.h"

/* RKO (26/11/26 13:04) — T9.3 (B): O1 (ADR 008): la zona o1 (gxmtx_emitir) y el lado de GX (opción gx=1: gxdec con la expansión de las pseudo-órdenes) */
#include "../gfx/gxmtx.h"
#include "guest/gmem.h"
#include "guest/gxfifo.h"
#include "gxdec.h"
#include "os/gxfifo_entorno.h"
/* RKO (26/11/26 16:52) — T9.4 (B): O2 (ADR 008; los lotes de A, include/guest/ppcfp_lote.h): opción o2=0|1 de los pases con zonas (rápido / lento en caliente,
 * ppcfp_lote_fijar), las caídas a la vía lenta por función en el resumen y la autoprueba de los lotes en el aparato (pase MHZ con o2=N: el fuzz
 * de A, port/tests/ppcfp_lote_fuzz.c, con el FPSCR/MXCSR de verdad, y un microbanco rápido/lento) */
#include "../../tests/ppcfp_lote_fuzz.h"
#include "guest/ppcfp_lote.h"
/* RKO (27/11/26 07:32) — T9.5 (B): O4 (la fma de doble con camino rápido exacto de A, port/src/os/ppcfp_fma.c): opción o4=0|1 de los pases con zonas
 * (rápido / lento en caliente, ppcfp_o4_fijar), las llamadas y caídas por causa en el resumen (ppcfp_o4_cuenta) y la autoprueba en el aparato (pase
 * MHZ con o4=N: el fuzz de A, port/tests/ppcfp_o4_fuzz.c, con el FZ del host puesto, y su microbanco rápido/lento cronometrado aquí) */
#include "../../tests/ppcfp_o4_fuzz.h"
#include "guest/ppcfp.h"
/* RKO (27/11/26 10:44) — T9.6 (B): O7 (la reverb HI de MusyX, HandleReverb, en lote exacto de A: port/include/musyx/mx_o7.h): opción o7=0|1 de los
 * pases con zonas (rápido / lento en caliente, mx_o7_fijar), las cuentas por causa en el resumen (mx_o7_cuenta) y la autoprueba en el aparato (pase
 * MHZ con o7=N: el fuzz de A, port/tests/mx_o7_fuzz.c, en la RAM de consola libre del pase MHZ, y su microbanco lento/rápido cronometrado aquí) */
#include "../../tests/mx_o7_fuzz.h"
#include "../../include/musyx/mx_o7.h"
/* RKO (03/12/26 14:51) — T9.12b-2 (B): D4 (port/include/musyx/mx_aux_hilo.h): opción aux=0|1|2 de los pases con zonas (apagado / los auxiliares de MusyX
 * en el hilo «scon4-aux» / con retrasos de estrés; -1 = la de SCON4_MUSYX_AUX) y auxn=MÁSCARA (núcleos del hilo para plat_hilo_crear: bit k = núcleo
 * k, 8 = el 4.º con CapUnlocker; 0 = cualquiera), y sus cuentas en el resumen: para medir en T9.12b-3 la zona «musyx» con y sin el hilo (la espera
 * de la junta del tic cae en «musyx»; la del gancho del mando, en el resto) */
#include "../../include/musyx/mx_aux_hilo.h"

#if defined(__x86_64__) || defined(__i386__)
#include <x86intrin.h>
#endif
#if defined(__vita__)
#include <psp2/kernel/modulemgr.h>
#include <psp2/types.h>
#endif
#if defined(__vita__) && defined(SCON4_LIBPERF)
#include <sys/stat.h>
#include <taihen.h> /* T9.1 (A): taiLoadStartKernelModule / taiStopUnloadKernelModule (VitaSDK) */
int sceKernelGetPMUSERENR(void); /* SceLibKernel (lo usa libperf/user.c) */
#endif
#if defined(__vita__) && defined(SCON4_LIBPERF)
/* la API de libperf que usa el banco (include/libperf.h de shoui520/libperf; los NID, en su user/exports.yml) */
int scePerfArmPmonReset(SceUID threadId);
int scePerfArmPmonSelectEvent(SceUID threadId, SceUInt32 counter, SceUInt8 eventCode);
int scePerfArmPmonStart(SceUID threadId);
int scePerfArmPmonStop(SceUID threadId);
int scePerfArmPmonGetCounterValue(SceUID threadId, SceUInt32 counter, SceUInt32* value);
#endif

/* RKO (26/11/26 13:04) — T9.3 (B): + Z_O1, lo que queda de gxmtx_emitir (O1) sin las hojas solo-GX: en inmediato, el ejecutor entero menos
 * sus PSMTXConcat/InvXpose/ScaledAdd (las cargas de GX, PSMTXInverse, HSD_MtxInverseConcat, la copia «no invertible»); en diferido, escribir
 * la pseudo-orden. Va al final para no mover las columnas de T9.1. */
enum { Z_RESTO, Z_LOGICA, Z_DIBUJO, Z_GX, Z_MUSYX, Z_O1, Z_N };
static const char* const ZNOM[Z_N] = {"resto", "logica", "dibujo", "solo_gx", "musyx", "o1"};
enum { R_US, R_TSC, R_PMU };
static const char* const RNOM[] = {"plat_us (sceKernelGetProcessTimeWide / CLOCK_MONOTONIC)", "rdtsc", "PMCCNTR (ciclos de la PMU, libperf)"};

/* los 4 juegos de eventos del A9 (códigos aceptados por libperf: docs/agents/api-contract.md; el A9 no tiene «instrucciones retiradas»
 * (0x08): 0x68, instrucciones renombradas, es lo más parecido) */
static const struct {
    const char* nombre;
    uint8_t ev[6];
    const char* nom[6];
} JUEGOS[4] = {
    {"cachés y saltos", {0x01, 0x03, 0x04, 0x10, 0x12, 0x68}, {"fallo_cache_I", "fallo_cache_D", "acceso_D", "fallo_prediccion", "saltos_predecibles", "instr_renombradas"}},
    {"paradas", {0x60, 0x61, 0x62, 0x66, 0x67, 0x68}, {"parada_cache_I", "parada_cache_D", "parada_TLB", "emision_sin_despacho", "emision_vacia", "instr_renombradas"}},
    {"tuberías y VFP", {0x70, 0x71, 0x72, 0x73, 0x74, 0x68}, {"tuberia_principal", "tuberia_2", "tuberia_carga", "vfp_renombradas", "neon_renombradas", "instr_renombradas"}},
    {"memoria", {0x06, 0x07, 0x65, 0x05, 0x02, 0x81}, {"lecturas_D", "escrituras_D", "desalojos_D", "fallo_uTLB_D", "fallo_uTLB_I", "parada_escritura"}},
};

/* ------------------------------------------------------------------------------------------------------------------- relojes -- */
static int reloj_modo = R_US;
static double ticks_us = 1.0; /* ticks del reloj por µs (calibrado al preparar) */

#if defined(__arm__)
static inline uint32_t pmccntr(void) {
    uint32_t v;
    __asm__ volatile("mrc p15, 0, %0, c9, c13, 0" : "=r"(v));
    return v;
}
static inline uint32_t pmxevcntr(uint32_t i) { /* PMSELR = i; PMXEVCNTR */
    uint32_t v;
    __asm__ volatile("mcr p15, 0, %1, c9, c12, 5\n\tisb\n\tmrc p15, 0, %0, c9, c13, 2" : "=r"(v) : "r"(i));
    return v;
}
static uint32_t pmu_ult32;
static uint64_t pmu_ext; /* PMCCNTR es de 32 bits (≈ 9,7 s a 444 MHz): se extiende con la diferencia */
#endif

static inline uint64_t reloj(void) {
#if defined(__arm__)
    if (reloj_modo == R_PMU) {
        uint32_t c = pmccntr();
        pmu_ext += (uint32_t)(c - pmu_ult32);
        pmu_ult32 = c;
        return pmu_ext;
    }
#elif defined(__x86_64__) || defined(__i386__)
    if (reloj_modo == R_TSC) return __rdtsc();
#endif
    return plat_us();
}

/* ------------------------------------------------------------------------------------------------------------------- libperf -- */
/* RKO (25/11/26 21:05) — T9.1 (A): carga EN CALIENTE (decisión del usuario, 25/11/26: ur0:tai/config.txt no se toca). Al arrancar el banco, en el hilo
 * principal y ANTES de crear el hilo «scon4-juego»: taiLoadStartKernelModule(<dir>/libperf.skprx) (taiHEN: taihen-user.c, solo si
 * ksceSblACMgrIsShell → el banco con libperf es «unsafe» y HENkaku tiene que tener activado el homebrew inseguro) y luego app0:libperf.suprx
 * (su module_start abre la PMU del proceso: PMCR/PMUSERENR iniciales para los hilos que se creen después y los del proceso; libperf
 * docs/agents/architecture.md). Al salir (plat_al_salir: plat_salir/plat_relanzar), en orden inverso. Si la carga del .skprx falla (p. ej.
 * porque un arranque anterior murió sin descargarlo: el 2.º no casa con las firmas ya parcheadas y no arranca), se intenta igual el .suprx:
 * sus importaciones enlazan con el que ya está. Si el .suprx no arranca, NO se llama a ninguna importación débil de ScePerf (sin enlazar
 * se cae: AGENTS.md de libperf, punto 5) y todo sigue sin PMU. */
static int lp_estado = -1; /* -1 = sin probar en este hilo; 0 = no; 1 = la PMU es accesible */
static char lp_txt[300];
#if defined(__vita__) && defined(SCON4_LIBPERF)
static SceUID lp_kid = -1, lp_uid = -1; /* el .skprx (UID de usuario que da taiHEN) y el .suprx */
static int lp_kerr, lp_uerr, lp_ust;    /* sus códigos (error de carga y estado de arranque) */
static int lp_suprx_ok;                 /* el .suprx arrancó: las importaciones débiles están enlazadas */
#endif

void zonas_libperf_descargar(void) {
#if defined(__vita__) && defined(SCON4_LIBPERF)
    int st = 0;
    if (lp_suprx_ok) {
        scePerfArmPmonStop(0);
        lp_suprx_ok = 0;
    }
    if (lp_uid >= 0) sceKernelStopUnloadModule(lp_uid, 0, NULL, 0, NULL, &st), lp_uid = -1; /* su module_stop cierra la PMU del proceso */
    if (lp_kid > 0) taiStopUnloadKernelModule(lp_kid, 0, NULL, 0, NULL, &st), lp_kid = -1;  /* quita sus 2 parches de 2 bytes */
#endif
}

void zonas_libperf_cargar(void) {
#if defined(__vita__) && defined(SCON4_LIBPERF)
    char ruta[300];
    struct stat st_;
    /* RKO (25/11/26 21:27) — T9.1 (A): Vita3K imita taiLoadStartKernelModuleForUser cargando el .skprx como un módulo de USUARIO y ejecuta su
     * module_start, que llama a importaciones de kernel sin resolver: el banco se queda colgado (visto 25/11/26). Con taiHEN de verdad
     * siempre hay un config.txt (ux0:tai/ o ur0:tai/; Vita3K: «taiHEN: no config.txt found»): sin ninguno, no se intenta el kernel. */
    if (stat("ux0:tai/config.txt", &st_) != 0 && stat("ur0:tai/config.txt", &st_) != 0) {
        lp_kid = -1, lp_kerr = 1; /* 1 = no se intentó */
    } else {
        snprintf(ruta, sizeof ruta, "%s/libperf.skprx", plat_dir());
        lp_kid = taiLoadStartKernelModule(ruta, 0, NULL, 0);
        lp_kerr = lp_kid > 0 ? 0 : (int)lp_kid; /* 0 no es un UID válido */
        if (lp_kid <= 0) lp_kid = -1;
    }
    lp_ust = 0;
    lp_uid = sceKernelLoadStartModule("app0:libperf.suprx", 0, NULL, 0, NULL, &lp_ust);
    lp_uerr = lp_uid < 0 ? (int)lp_uid : 0;
    lp_suprx_ok = lp_uid >= 0 && lp_ust == 0;
    plat_al_salir = zonas_libperf_descargar;
#endif
}

int zonas_libperf(char* msg, size_t len) {
#if defined(__vita__) && defined(SCON4_LIBPERF)
    if (lp_estado < 0) {
        int pmuserenr = -1, r = 0, r2 = 0;
        uint32_t v = 0;
        char k[80], u[80];
        lp_estado = 0;
        if (lp_kid > 0) snprintf(k, sizeof k, "kernel cargado id=0x%08X", (unsigned)lp_kid);
        else if (lp_kerr == 1) snprintf(k, sizeof k, "kernel NO intentado (sin ux0:tai ni ur0:tai/config.txt: ¿emulador?)");
        else snprintf(k, sizeof k, "kernel NO cargado (0x%08X%s)", (unsigned)lp_kerr, lp_kerr == 0 ? ": id 0, ¿emulador?" : "");
        if (lp_uid >= 0) snprintf(u, sizeof u, "suprx id=0x%08X estado=0x%08X", (unsigned)lp_uid, (unsigned)lp_ust);
        else snprintf(u, sizeof u, "suprx NO cargado (0x%08X)", (unsigned)lp_uerr);
        if (lp_suprx_ok) {
            pmuserenr = sceKernelGetPMUSERENR(); /* lo que mira libperf antes de tocar la PMU (user.c) */
            r = scePerfArmPmonStart(0);          /* los contadores de ESTE hilo (por hilo: el del juego) */
            if (r >= 0) r2 = scePerfArmPmonGetCounterValue(0, 31, &v);
            lp_estado = (pmuserenr & 1) && r >= 0 && r2 >= 0;
        }
        snprintf(lp_txt, sizeof lp_txt, "libperf: %s / %s / PMUSERENR=%d / PMU accesible %s", k, u, pmuserenr,
                 lp_estado == 1 ? "sí" : "no");
        if (lp_suprx_ok && lp_estado != 1)
            snprintf(lp_txt + strlen(lp_txt), sizeof lp_txt - strlen(lp_txt), " (start 0x%08X, ciclos 0x%08X)", (unsigned)r, (unsigned)r2);
        else if (lp_estado == 1)
            snprintf(lp_txt + strlen(lp_txt), sizeof lp_txt - strlen(lp_txt), " (ciclos %u)", (unsigned)v);
    }
#else
    lp_estado = 0;
#if defined(__vita__)
    snprintf(lp_txt, sizeof lp_txt, "libperf: este banco se compiló sin SCON4_LIBPERF (sin PMU)");
#else
    snprintf(lp_txt, sizeof lp_txt, "libperf: no aplica fuera de la Vita (reloj rdtsc o CLOCK_MONOTONIC)");
#endif
#endif
    if (msg && len) snprintf(msg, len, "%s", lp_txt);
    return lp_estado;
}

/* programa el juego de eventos K (0-3) en los 6 contadores del hilo y arranca todos (también el de ciclos). 0 = bien. */
static int pmu_programar(int k, char* msg, size_t len) {
#if defined(__vita__) && defined(SCON4_LIBPERF)
    int r = scePerfArmPmonStop(0);
    for (int i = 0; r >= 0 && i < 6; i++) r = scePerfArmPmonSelectEvent(0, (SceUInt32)i, JUEGOS[k].ev[i]);
    if (r >= 0) r = scePerfArmPmonReset(0);
    if (r >= 0) r = scePerfArmPmonStart(0);
    if (r < 0) snprintf(msg, len, "PMU: no se pudo programar el juego %d (0x%08X)", k + 1, (unsigned)r);
    else snprintf(msg, len, "PMU: juego %d (%s) programado", k + 1, JUEGOS[k].nombre);
    return r < 0;
#else
    snprintf(msg, len, "PMU: no hay (juego %d pedido)", k + 1);
    return 1;
#endif
}

/* --------------------------------------------------------------------------------------------------------------- las zonas -- */
static int zon;          /* zonas activas (pase con zonas) */
static int fino;         /* lo solo-GX cronometrado por llamada */
static int pmu_juego = -1; /* 0-3: los eventos se leen en cada cambio de zona gruesa; -1 = sin eventos */
static uint8_t pila[32];
static int np = 1;       /* pila[0] = Z_RESTO */
static uint64_t t_ult;
static uint64_t acc[Z_N];          /* ticks del frame en curso por zona (exclusivos) */
static uint64_t ev_acc[Z_N][6];    /* eventos del frame en curso por zona */
#if defined(__arm__)
static uint32_t ev_ult[6];
#endif
static uint32_t ngx, ntrans;       /* llamadas solo-GX y cambios de zona gruesa del frame */
static uint32_t no1;               /* T9.3 (B): órdenes de O1 emitidas en el frame (gxmtx_emitir) */
static int o2_pedido = -1;         /* T9.4 (B): opción o2=0|1 del pase (-1 = la de SCON4_O2) */
static int o4_pedido = -1;         /* T9.5 (B): opción o4=0|1 del pase (-1 = la de SCON4_O4) */
/* RKO (27/11/26 10:37) — T9.6 (B): opción o1=0|1 del pase (1 = diferido, 0 = inmediato; -1 = la de SCON4_O1), para que T9.7 cambie O1 pase a pase sin
 * otro env.txt; se fija antes de que el juego emita la primera orden de matriz (gxmtx_fijar_modo; SCON4_O1 solo la lee gxmtx.c) */
static int o1_pedido = -1;
static int o7_pedido = -1;         /* T9.6 (B): opción o7=0|1 del pase (-1 = la de SCON4_O7) */
static int aux_pedido = -1;        /* T9.12b-2 (B): opción aux=0|1|2 del pase (-1 = la de SCON4_MUSYX_AUX) */
static int gx_lado;              /* T9.3 (B): opción gx=1: gxdec del frame (con la expansión) en cada límite, FUERA de las zonas */
static uint64_t gx_t, gx_exp_t;    /* T9.3 (B): ticks del frame en ese gxdec y, dentro, en las expansiones */
static uint32_t gx_pseudo;         /* T9.3 (B): pseudo-órdenes expandidas en el frame */
static int setup_prof, jobj_prof;  /* dentro de Setup*ModelMtx / de HSD_JObjSetupMatrixSub */
static unsigned desajustes, desbordes, ganchos_en_zona;
static FILE* fz;
static double coste_par_ns, coste_us_ns; /* un par de lecturas del reloj de las zonas / de plat_us, en la corrutina del juego */
static int coste_medido;

static void ev_cargar(int z) {
#if defined(__arm__)
    if (pmu_juego < 0) return;
    for (uint32_t i = 0; i < 6; i++) {
        uint32_t v = pmxevcntr(i);
        ev_acc[z][i] += (uint32_t)(v - ev_ult[i]);
        ev_ult[i] = v;
    }
#else
    (void)z;
#endif
}
static void ev_rebase(void) {
#if defined(__arm__)
    if (pmu_juego < 0) return;
    for (uint32_t i = 0; i < 6; i++) ev_ult[i] = pmxevcntr(i);
#endif
}

static void entrar(int z) {
    uint64_t t = reloj();
    int top = pila[np - 1];
    acc[top] += t - t_ult;
    ev_cargar(top);
    ntrans++;
    if (np < (int)sizeof pila) pila[np++] = (uint8_t)z;
    else desbordes++;
    t_ult = t;
}

static void salir(int z) {
    uint64_t t = reloj();
    int top = pila[np - 1];
    acc[top] += t - t_ult;
    t_ult = t;
    ev_cargar(top);
    ntrans++;
    if (np > 1 && top == z) np--;
    else {
        int k = np - 1;
        desajustes++;
        while (k > 0 && pila[k] != z) k--;
        if (k > 0) np = k;
    }
}

int zonas_activas(void) { return zon; }

void zonas_tic(int fin) {
    if (!zon) return;
    if (!fin) entrar(Z_MUSYX);
    else salir(Z_MUSYX);
}

/* ------------------------------------------------------------------------------------------- los envoltorios (--wrap) -- */
void __real_TsksExec(int from, int to);
void __real_wP_RunObjectFrameFunctions(void);
void __real_fn_80011884(void);
void* __real_gfn_host_of(uint32_t guest);
void __real_HSD_JObjSetupMatrixSub(void* jobj);
void __real_PSMTXConcat(const float* a, const float* b, float* ab);
uint32_t __real_PSMTXInvXpose(const float* src, float* dst);
void __real_HSD_MtxScaledAdd(void* src, void* add, void* dst, float scale);

void __wrap_TsksExec(int from, int to);
void __wrap_wP_RunObjectFrameFunctions(void);
void __wrap_fn_80011884(void);
void* __wrap_gfn_host_of(uint32_t guest);
void SetupEnvelopeModelMtx(void* pobj, void* vmtx, void* mtx, uint32_t rendermode); /* game/pobj3.c, la de verdad: SIN --wrap (abajo) */
void __wrap_HSD_JObjSetupMatrixSub(void* jobj);
void __wrap_PSMTXConcat(const float* a, const float* b, float* ab);
uint32_t __wrap_PSMTXInvXpose(const float* src, float* dst);
void __wrap_HSD_MtxScaledAdd(void* src, void* add, void* dst, float scale);

/* lógica: solo fuera de toda zona (el TsksExec(0x19, 0x1E) de dentro de fn_80011884 sigue siendo dibujo) */
void __wrap_TsksExec(int from, int to) {
    if (zon && np == 1) {
        entrar(Z_LOGICA);
        __real_TsksExec(from, to);
        salir(Z_LOGICA);
    } else {
        __real_TsksExec(from, to);
    }
}
void __wrap_wP_RunObjectFrameFunctions(void) {
    if (zon && np == 1) {
        entrar(Z_LOGICA);
        __real_wP_RunObjectFrameFunctions();
        salir(Z_LOGICA);
    } else {
        __real_wP_RunObjectFrameFunctions();
    }
}
#if defined(SCON4_BANCO_D7)
/* RKO (03/12/26 18:59) — T9.12b-3 (B): el pase D7 (banco_d7.c; solo en el banco d7, opción de CMake SCON4_BANCO_D7). zonas_d7_gancho(dibujar) hace lo
 * suyo alrededor de dibujar() (el dibujo de la 1.ª con su zona, lo de siempre) y pone en pausa las zonas mientras tanto (zonas_pausa): la copia a la 2.ª
 * instancia, su dibujo en otro hilo y la comparación de las FIFO no cuentan en ninguna zona. */
void (*zonas_d7_gancho)(void (*dibujar)(void));
void zonas_pausa(int si) {
    if (!zon) return;
    if (si) {
        uint64_t t = reloj();
        acc[pila[np - 1]] += t - t_ult;
        ev_cargar(pila[np - 1]);
        t_ult = t;
    } else {
        ev_rebase();
        t_ult = reloj();
    }
}
static void dibujo_con_zona(void) {
    if (zon && np == 1) {
        entrar(Z_DIBUJO);
        __real_fn_80011884();
        salir(Z_DIBUJO);
    } else {
        __real_fn_80011884();
    }
}
#endif
void __wrap_fn_80011884(void) {
#if defined(SCON4_BANCO_D7)
    if (zonas_d7_gancho) {
        zonas_d7_gancho(dibujo_con_zona);
        return;
    }
#endif
    if (zon && np == 1) {
        entrar(Z_DIBUJO);
        __real_fn_80011884();
        salir(Z_DIBUJO);
    } else {
        __real_fn_80011884();
    }
}
/* Lo que llaman los Setup*ModelMtx (y pobj_load_nrm_tex, que solo llaman ellos) es solo-GX, salvo lo de HSD_JObjSetupMatrixSub (estado).
 * SetupEnvelopeModelMtx NO se envuelve con --wrap: es el método +0x40 de la clase hsdPObj (pobj4.c guarda GFNU(SetupEnvelopeModelMtx) en
 * la RAM de consola) y la tabla de gen/fntable.c la referencia desde su propia unidad (con su stub débil): con --wrap, pobj4.c tendría
 * __wrap_X, que no está en la tabla, y gfn_guest_of le daría una dirección SINTÉTICA (0xFFF0…) → .data distinta (visto en el lockstep del
 * banco, columna 6 desde el frame 121). SetupRigid/SharedVtx solo se llaman desde SetupEnvelopeModelMtx (misma unidad: --wrap no las verían).
 * Así que se entra por donde la llama HSD_PObjDisp, GFNCALL(m40) → gfn_host_of: con zonas, para esa función devuelve el envoltorio de abajo
 * (que llama a la de verdad); sin zonas, gfn_host_of da lo mismo que siempre. Nada de eso se guarda en la RAM de consola. */
static void gx_setup_envelope(void* pobj, void* vmtx, void* mtx, uint32_t rendermode) {
    setup_prof++;
    SetupEnvelopeModelMtx(pobj, vmtx, mtx, rendermode);
    setup_prof--;
}
void* __wrap_gfn_host_of(uint32_t guest) {
    void* h = __real_gfn_host_of(guest);
    if (zon && h == (void*)SetupEnvelopeModelMtx) return (void*)gx_setup_envelope;
    return h;
}
void __wrap_HSD_JObjSetupMatrixSub(void* jobj) {
    jobj_prof++;
    __real_HSD_JObjSetupMatrixSub(jobj);
    jobj_prof--;
}
/* una hoja solo-GX: la llamada de verdad entre dos lecturas del reloj (lo de antes va a la zona de arriba, lo de dentro a solo_gx) */
static uint64_t ngx_fn[3]; /* en todo el pase: PSMTXConcat, PSMTXInvXpose, HSD_MtxScaledAdd */
#define SOLO_GX(i, llamada)                                                                                                                 \
    do {                                                                                                                                    \
        if (zon && setup_prof && !jobj_prof) {                                                                                              \
            ngx++, ngx_fn[i]++;                                                                                                             \
            if (fino) {                                                                                                                     \
                uint64_t t0 = reloj();                                                                                                      \
                acc[pila[np - 1]] += t0 - t_ult;                                                                                            \
                llamada;                                                                                                                    \
                t_ult = reloj();                                                                                                            \
                acc[Z_GX] += t_ult - t0;                                                                                                    \
                break;                                                                                                                      \
            }                                                                                                                               \
        }                                                                                                                                   \
        llamada;                                                                                                                            \
    } while (0)
void __wrap_PSMTXConcat(const float* a, const float* b, float* ab) { SOLO_GX(0, __real_PSMTXConcat(a, b, ab)); }
uint32_t __wrap_PSMTXInvXpose(const float* src, float* dst) {
    uint32_t r;
    SOLO_GX(1, r = __real_PSMTXInvXpose(src, dst));
    return r;
}
void __wrap_HSD_MtxScaledAdd(void* src, void* add, void* dst, float scale) { SOLO_GX(2, __real_HSD_MtxScaledAdd(src, add, dst, scale)); }

/* RKO (26/11/26 13:04) — T9.3 (B): O1. gxmtx_emitir (gxmtx.c) la llaman pobj3.c y displayfunc2.c (otras unidades: --wrap la ve; nadie guarda su
 * dirección en la RAM de consola). Con fino, una zona: lo de dentro menos las hojas solo-GX (que siguen yendo a solo_gx, como en T9.1: en inmediato
 * el ejecutor las llama dentro de SetupEnvelopeModelMtx); sin fino, solo se cuentan. Las llamadas al ejecutor desde la expansión (lado de GX)
 * no pasan por aquí ni por setup_prof. */
void __real_gxmtx_emitir(GxmtxOrden* o);
void __wrap_gxmtx_emitir(GxmtxOrden* o);
void __wrap_gxmtx_emitir(GxmtxOrden* o) {
    if (zon) {
        no1++;
        if (fino) {
            entrar(Z_O1);
            __real_gxmtx_emitir(o);
            salir(Z_O1);
            return;
        }
    }
    __real_gxmtx_emitir(o);
}

/* RKO (26/11/26 13:04) — T9.3 (B): opción gx=1 (con SCON4_GXFIFO=bufer): en cada límite de la FIFO (la copia al XFB, dentro del dibujo), gxdec
 * recorre el frame con la RAM de consola, sin visitante (registro y hash, como el diagnóstico de scon4-core) y con la expansión de las pseudo-
 * órdenes: lo que el hilo de render tendrá que hacer de más en diferido. Se cronometra aparte y se saca de las zonas (no es del hilo de la
 * simulación): «suma» sigue siendo la simulación; «us» (pared) lo lleva dentro. */
static GxDec gx_dec;
static int gx_expandir_medido(unsigned sub, const uint8_t* carga, uint32_t n, const uint8_t** out, uint32_t* len) {
    uint64_t t0 = reloj();
    int r = gxfifo_expandir(sub, carga, n, out, len);
    gx_exp_t += reloj() - t0;
    gx_pseudo++;
    return r;
}
static void gx_diag(uint32_t frame, int inicio, const uint8_t* p, uint32_t n, char* extra, size_t cap) {
    uint64_t t0;
    (void)frame, (void)inicio, (void)extra, (void)cap;
    if (!zon || !gx_lado) return;
    t0 = reloj();
    acc[pila[np - 1]] += t0 - t_ult; /* lo de antes, a su zona */
    gxdec_run(&gx_dec, p, n, NULL, NULL);
    t_ult = reloj();
    gx_t += t_ult - t0;
}

/* ------------------------------------------------------------------------------------------------------ preparar y frames -- */
typedef struct {
    uint32_t frame;
    int32_t escena;
    uint32_t us;
    uint32_t ngx;
    float z[Z_N]; /* µs */
    uint32_t no1;       /* T9.3 (B) */
    float lado_gx, exp; /* T9.3 (B): µs (fuera de las zonas) */
} ZMuestra;
static ZMuestra* zm;
static size_t nzm, capzm;
#define MAX_ESC 64
static int32_t esc_id[MAX_ESC];
static int nesc;
static uint64_t agg[MAX_ESC + 1][Z_N][7]; /* por escena (y la última fila = todas): 6 eventos + ticks */
static uint64_t agg_n[MAX_ESC + 1];

static void calibrar(void) {
    double mejor = 0;
    if (reloj_modo == R_US) {
        ticks_us = 1.0;
        return;
    }
    for (int k = 0; k < 4; k++) { /* 4 × 50 ms; el máximo (un desalojo del hilo solo puede bajar los ciclos contados) */
        uint64_t u0 = plat_us(), r0 = reloj(), u1;
        while ((u1 = plat_us()) - u0 < 50000) {}
        double v = (double)(reloj() - r0) / (double)(u1 - u0);
        if (v > mejor) mejor = v;
    }
    ticks_us = mejor > 0 ? mejor : 1.0;
}

int zonas_preparar(const char* arg, const char* base, unsigned frames, int con_sonido, ZonasPant pant) {
    char ruta[600], msg[400]; /* T9.5 (B): 240 → 320 (+ O4); T9.6 (B): → 400 (+ o1=, O7) */
    const char* s;
    int fino_pedido = -1, juego = 0;

    if (arg && (s = strstr(arg, "pmu=")) != NULL) juego = atoi(s + 4);
    if (arg && (s = strstr(arg, "fino=")) != NULL) fino_pedido = atoi(s + 5) != 0;
    gx_lado = arg && (s = strstr(arg, "gx=")) != NULL && atoi(s + 3) != 0; /* T9.3 (B) */
    o2_pedido = arg && (s = strstr(arg, "o2=")) != NULL ? atoi(s + 3) != 0 : -1; /* T9.4 (B): O2 en caliente; y las cuentas desde cero */
    if (o2_pedido >= 0) ppcfp_lote_fijar(o2_pedido);
    ppcfp_lote_cuentas_cero();
    o4_pedido = arg && (s = strstr(arg, "o4=")) != NULL ? atoi(s + 3) != 0 : -1; /* T9.5 (B): O4 en caliente; y las cuentas desde cero */
    if (o4_pedido >= 0) ppcfp_o4_fijar(o4_pedido);
    else if (ppcfp_o4_modo < 0) ppcfp_o4_iniciar();
    ppcfp_o4_cuentas_cero();
    o1_pedido = arg && (s = strstr(arg, "o1=")) != NULL ? atoi(s + 3) != 0 : -1; /* T9.6 (B): O1 por pase */
    if (o1_pedido >= 0) gxmtx_fijar_modo(o1_pedido ? GXMTX_MODO_DIFERIDO : GXMTX_MODO_INMEDIATO);
    o7_pedido = arg && (s = strstr(arg, "o7=")) != NULL ? atoi(s + 3) != 0 : -1; /* T9.6 (B): O7 en caliente; y las cuentas desde cero */
    if (o7_pedido >= 0) mx_o7_fijar(o7_pedido);
    else (void)mx_o7_on();
    mx_o7_cuentas_cero();
    aux_pedido = arg && (s = strstr(arg, "aux=")) != NULL ? atoi(s + 4) : -1; /* T9.12b-2 (B): el hilo de los auxiliares por pase; antes de que el juego corra */
    if (aux_pedido >= 0) mx_aux_hilo_fijar(aux_pedido);
    else (void)mx_aux_hilo_on();
    if (arg && (s = strstr(arg, "auxn=")) != NULL) mx_aux_hilo_nucleos((unsigned)strtoul(s + 5, NULL, 0));
    mx_aux_hilo_cuentas_cero();
    reloj_modo = R_US;
#if defined(__x86_64__) || defined(__i386__)
    reloj_modo = R_TSC;
#endif
    zonas_libperf(msg, sizeof msg);
    pant("%s\n", msg);
    fprintf(stderr, "scon4-banco: %s\n", msg);
#if defined(__arm__)
    if (lp_estado == 1) {
        reloj_modo = R_PMU;
        pmu_ult32 = pmccntr();
    }
#endif
    pmu_juego = -1;
    if (juego >= 1 && juego <= 4) {
        if (lp_estado == 1) {
            if (pmu_programar(juego - 1, msg, sizeof msg) == 0) pmu_juego = juego - 1;
        } else snprintf(msg, sizeof msg, "PMU: juego %d pedido pero sin libperf: el pase sigue sin eventos", juego);
        pant("%s\n", msg);
        fprintf(stderr, "scon4-banco: %s\n", msg);
    }
    fino = fino_pedido >= 0 ? fino_pedido : reloj_modo != R_US;
    calibrar();
    capzm = (size_t)frames + 16;
    zm = malloc(capzm * sizeof *zm);
    if (!zm) capzm = 0;
    nzm = 0, nesc = 0;
    memset(agg, 0, sizeof agg), memset(agg_n, 0, sizeof agg_n);
    memset(acc, 0, sizeof acc), memset(ev_acc, 0, sizeof ev_acc);
    memset(ngx_fn, 0, sizeof ngx_fn);
    np = 1, pila[0] = Z_RESTO, ngx = ntrans = 0, desajustes = desbordes = ganchos_en_zona = 0, coste_medido = 0;
    no1 = 0, gx_t = gx_exp_t = 0, gx_pseudo = 0; /* T9.3 (B) */
    if (gx_lado) { /* T9.3 (B): el lado de GX; necesita los bytes (después de gxfifo_entorno, que vacía las ranuras de diagnóstico) */
        GxMemView m;
        m.base = (const uint8_t*)GMEM_HOST_BASE;
        m.size = 0x01800000u; /* MEM1 */
        gxdec_iniciar(&gx_dec, &m);
        gxdec_expansor = gx_expandir_medido;
        if (gx_fifo.modo != GXFIFO_BUFER || gxfifo_diag_anadir(gx_diag) != 0) {
            snprintf(msg, sizeof msg, "zonas: gx=1 pide SCON4_GXFIFO=bufer y una ranura de diagnóstico libre: el pase sigue sin el lado de GX");
            pant("%s\n", msg);
            fprintf(stderr, "scon4-banco: %s\n", msg);
            gx_lado = 0;
        }
    }
    snprintf(ruta, sizeof ruta, "%s.zonas.tsv", base);
    fz = fopen(ruta, "w");
    if (fz) {
        static char buf[64 * 1024];
        setvbuf(fz, buf, _IOFBF, sizeof buf);
        fprintf(fz, "# RKO — scon4-banco (T9.1) zonas por frame lógico (µs, exclusivas: suman el frame); reloj %s, %.3f ticks/µs, fino %d%s\n",
                RNOM[reloj_modo], ticks_us, fino, con_sonido ? ", con sonido" : ", sin sonido");
        fprintf(fz, "frame\tescena\tus\tlogica\tdibujo\tsolo_gx\tmusyx\tresto\tsuma\tllamadas_gx");
        fprintf(fz, "\to1\tordenes_o1\tlado_gx\texpandir\tpseudo"); /* T9.3 (B): o1 está en suma; lado_gx (con expandir dentro) NO */
        if (pmu_juego >= 0) {
            fprintf(fz, "\tticks");
            for (int i = 0; i < 6; i++) fprintf(fz, "\t%s", JUEGOS[pmu_juego].nom[i]);
        }
        fputc('\n', fz);
    }
    snprintf(msg, sizeof msg, "zonas: reloj %s (%.3f ticks/µs), fino %d, %s; O1 %s%s, FIFO %s, lado de GX %s; O2 %s%s; O4 %s%s; O7 %s%s", RNOM[reloj_modo], ticks_us,
             fino, pmu_juego >= 0 ? JUEGOS[pmu_juego].nombre : "sin eventos PMU", gxmtx_modo() == GXMTX_MODO_DIFERIDO ? "diferido" : "inmediato",
             o1_pedido >= 0 ? " (o1=)" : " (SCON4_O1)", /* T9.6 (B) */
             gx_fifo.modo == GXFIFO_BUFER ? "bufer" : gx_fifo.modo == GXFIFO_DESCARTAR ? "descartar" : "gancho", gx_lado ? "sí (gx=1)" : "no",
             ppcfp_lote_on() ? "rápido" : "lento", o2_pedido >= 0 ? " (o2=)" : " (SCON4_O2)", /* T9.4 (B) */
             ppcfp_o4_modo == 1 ? "rápido" : "lento", o4_pedido >= 0 ? " (o4=)" : " (SCON4_O4)", /* T9.5 (B) */
             mx_o7_on() ? "rápido" : "lento", o7_pedido >= 0 ? " (o7=)" : " (SCON4_O7)"); /* T9.6 (B) */
    pant("%s\n", msg);
    fprintf(stderr, "scon4-banco: %s\n", msg);
    /* T9.12b-2 (B): el hilo de los auxiliares de MusyX, en su propia línea */
    snprintf(msg, sizeof msg, "zonas: auxiliares de MusyX %s%s", mx_aux_hilo_modo == 2 ? "en su hilo con estrés" : mx_aux_hilo_modo == 1 ? "en su hilo" : "en el tic",
             aux_pedido >= 0 ? " (aux=)" : " (SCON4_MUSYX_AUX)");
    pant("%s\n", msg);
    fprintf(stderr, "scon4-banco: %s\n", msg);
    zon = 1;
    t_ult = reloj();
    ev_rebase();
    return 0;
}

/* el coste de los relojes, medido una vez en el primer gancho (en la corrutina del juego: en la Vita, plat_us pasa por el trampolín) */
static void medir_coste(void) {
    volatile uint64_t sumidero = 0;
    uint64_t u0 = plat_us();
    for (int i = 0; i < 20000; i++) {
        uint64_t a = reloj(), b = reloj();
        sumidero += b - a;
    }
    coste_par_ns = (double)(plat_us() - u0) * 1000.0 / 20000.0;
    u0 = plat_us();
    for (int i = 0; i < 2000; i++) {
        uint64_t a = plat_us(), b = plat_us();
        sumidero += b - a;
    }
    coste_us_ns = (double)(plat_us() - u0) * 1000.0 / 2000.0;
    (void)sumidero;
    coste_medido = 1;
}

static int esc_indice(int32_t e) {
    for (int k = 0; k < nesc; k++)
        if (esc_id[k] == e) return k;
    if (nesc < MAX_ESC) return esc_id[nesc] = e, nesc++;
    return -1;
}

void zonas_corte(void) {
    uint64_t t;
    if (!zon) return;
    t = reloj();
    acc[pila[np - 1]] += t - t_ult;
    t_ult = t;
    ev_cargar(pila[np - 1]);
    if (np != 1) ganchos_en_zona++;
}

void zonas_gancho_ini(uint32_t frame, int32_t escena, uint32_t us, int valido) {
    if (!zon) return;
    if (!coste_medido) medir_coste();
    if (valido) {
        ZMuestra m = {frame, escena, us, ngx, {0}, no1, (float)((double)gx_t / ticks_us), (float)((double)gx_exp_t / ticks_us)};
        double suma = 0;
        int k = esc_indice(escena);
        for (int z = 0; z < Z_N; z++) m.z[z] = (float)((double)acc[z] / ticks_us), suma += m.z[z];
        if (nzm < capzm) zm[nzm++] = m;
        if (fz) {
            fprintf(fz, "%u\t%d\t%u\t%.1f\t%.1f\t%.1f\t%.1f\t%.1f\t%.1f\t%u", frame, escena, us, m.z[Z_LOGICA], m.z[Z_DIBUJO], m.z[Z_GX], m.z[Z_MUSYX],
                    m.z[Z_RESTO], suma, ngx);
            fprintf(fz, "\t%.1f\t%u\t%.1f\t%.1f\t%u", m.z[Z_O1], no1, m.lado_gx, m.exp, gx_pseudo); /* T9.3 (B) */
            if (pmu_juego >= 0) {
                uint64_t tt = 0, e[6] = {0};
                for (int z = 0; z < Z_N; z++) {
                    tt += acc[z];
                    for (int i = 0; i < 6; i++) e[i] += ev_acc[z][i];
                }
                fprintf(fz, "\t%llu", (unsigned long long)tt);
                for (int i = 0; i < 6; i++) fprintf(fz, "\t%llu", (unsigned long long)e[i]);
            }
            fputc('\n', fz);
            if (frame % 600 == 0) fflush(fz);
        }
        for (int r = 0; r < 2; r++) {
            int fila = r ? MAX_ESC : k;
            if (fila < 0) continue;
            agg_n[fila]++;
            for (int z = 0; z < Z_N; z++) {
                agg[fila][z][6] += acc[z];
                for (int i = 0; i < 6; i++) agg[fila][z][i] += ev_acc[z][i];
            }
        }
    }
    memset(acc, 0, sizeof acc);
    memset(ev_acc, 0, sizeof ev_acc);
    ngx = ntrans = 0;
    no1 = 0, gx_t = gx_exp_t = 0, gx_pseudo = 0; /* T9.3 (B) */
}

void zonas_gancho_fin(void) {
    if (!zon) return;
    ev_rebase();
    t_ult = reloj();
}

/* --------------------------------------------------------------------------------------------------------------- resumen -- */
static int cmp_f(const void* a, const void* b) {
    float x = *(const float*)a, y = *(const float*)b;
    return x < y ? -1 : x > y;
}
static float pctf(const float* v, size_t n, double p) {
    size_t i = (size_t)(p * (double)(n - 1) + 0.5);
    return v[i < n ? i : n - 1];
}

static void sal(FILE* f, ZonasPant pant, const char* txt) {
    if (f) fputs(txt, f);
    pant("%s", txt);
}

void zonas_resumen(FILE* f, ZonasPant pant) {
    char txt[400];
    float* v;
    if (!zon) return;
    zon = 0;
    if (fz) fclose(fz), fz = NULL;
    snprintf(txt, sizeof txt, "zonas (T9.1; T9.3: o1 y lado de GX): reloj %s, %.3f ticks/µs; fino %d; %s; O1 %s; FIFO %s; lado de GX %s; pseudo-órdenes "
             "escritas %llu, expandidas %llu\n", RNOM[reloj_modo], ticks_us, fino, pmu_juego >= 0 ? JUEGOS[pmu_juego].nombre : "sin eventos PMU",
             gxmtx_modo() == GXMTX_MODO_DIFERIDO ? "diferido" : "inmediato", gx_fifo.modo == GXFIFO_BUFER ? "bufer" : gx_fifo.modo == GXFIFO_DESCARTAR ? "descartar" : "gancho",
             gx_lado ? "sí" : "no", (unsigned long long)gxfifo_pseudo_escritas(), (unsigned long long)gxfifo_pseudo_expandidas());
    sal(f, pant, txt);
    snprintf(txt, sizeof txt, "coste en la corrutina del juego: un par de lecturas del reloj de las zonas %.0f ns, un par de plat_us %.0f ns; desajustes de la "
             "pila %u, ganchos de frame dentro de una zona %u, desbordes %u\n", coste_par_ns, coste_us_ns, desajustes, ganchos_en_zona, desbordes);
    sal(f, pant, txt);
    snprintf(txt, sizeof txt, "llamadas solo-GX en todo el pase: PSMTXConcat %llu, PSMTXInvXpose %llu, HSD_MtxScaledAdd %llu\n",
             (unsigned long long)ngx_fn[0], (unsigned long long)ngx_fn[1], (unsigned long long)ngx_fn[2]);
    sal(f, pant, txt);
    /* T9.4 (B): O2, los lotes de todo el pase por función (intentados = la función con O2 encendido; caídas = repetidas por la vía lenta) */
    snprintf(txt, sizeof txt, "O2 (T9.4): %s%s; lotes en todo el pase (intentados, caídas a la vía lenta):\n", ppcfp_lote_on() ? "rápido" : "lento",
             o2_pedido >= 0 ? " (o2= del pase)" : " (SCON4_O2)");
    sal(f, pant, txt);
    for (int i = 0; i < PPCFP_LOTE_N; i++) {
        unsigned long n = (unsigned long)ppcfp_lote_cuenta[i][0], c = (unsigned long)ppcfp_lote_cuenta[i][1];
        snprintf(txt, sizeof txt, "o2 %-10s intentados %10lu caidas %10lu (%.3f %%)\n", ppcfp_lote_nombre[i], n, c, n ? 100.0 * (double)c / (double)n : 0.0);
        sal(f, pant, txt);
    }
    /* T9.5 (B): O4, las fma de doble de todo el pase (ppcfp_fma_soft) por causa: rápido, lento (modo), caída por clase, caída por rango; u32 de A:
     * «suma» = rapido + lento + clase + rango, que debe dar «llamadas» (si no, algún contador dio la vuelta) */
    {
        unsigned long n = (unsigned long)ppcfp_o4_cuenta[PPCFP_O4_LLAMADAS], sum = 0;
        for (int i = PPCFP_O4_RAPIDO; i < PPCFP_O4_N; i++) sum += (unsigned long)ppcfp_o4_cuenta[i];
        snprintf(txt, sizeof txt, "O4 (T9.5): %s%s; fma de doble en todo el pase: llamadas %lu, suma de las causas %lu%s\n", ppcfp_o4_modo == 1 ? "rápido" : "lento",
                 o4_pedido >= 0 ? " (o4= del pase)" : " (SCON4_O4)", n, sum, sum == n ? "" : " (¡NO CUADRA!)");
        sal(f, pant, txt);
        for (int i = PPCFP_O4_RAPIDO; i < PPCFP_O4_N; i++) {
            static const char* const clave[PPCFP_O4_N] = {"llamadas", "rapido", "lento", "clase", "rango"};
            unsigned long c = (unsigned long)ppcfp_o4_cuenta[i];
            snprintf(txt, sizeof txt, "o4 %-8s %10lu (%.3f %%)  %s\n", clave[i], c, n ? 100.0 * (double)c / (double)n : 0.0, ppcfp_o4_nombre[i]);
            sal(f, pant, txt);
        }
    }
    /* T9.6 (B): O7, las llamadas a HandleReverb de todo el pase por causa (u32 de A): llamadas = rápidas + guarda + caídas (si no, algún contador dio la
     * vuelta); muestras_lentas = las de la vía de siempre dentro de guarda y caídas (sobre 160 por llamada). Con O7 lento, todo a cero. */
    {
        unsigned long n = (unsigned long)mx_o7_cuenta[MX_O7_LLAMADAS];
        unsigned long sum = (unsigned long)mx_o7_cuenta[MX_O7_RAPIDAS] + (unsigned long)mx_o7_cuenta[MX_O7_GUARDA] + (unsigned long)mx_o7_cuenta[MX_O7_CAIDAS];
        snprintf(txt, sizeof txt, "O7 (T9.6): %s%s; HandleReverb en todo el pase: llamadas %lu, rápidas+guarda+caídas %lu%s\n", mx_o7_on() ? "rápido" : "lento",
                 o7_pedido >= 0 ? " (o7= del pase)" : " (SCON4_O7)", n, sum, sum == n ? "" : " (¡NO CUADRA!)");
        sal(f, pant, txt);
        for (int i = MX_O7_RAPIDAS; i < MX_O7_CN; i++) {
            static const char* const clave[MX_O7_CN] = {"llamadas", "rapidas", "guarda", "caidas", "muestras_lentas"};
            unsigned long c = (unsigned long)mx_o7_cuenta[i];
            double base = i == MX_O7_MUESTRAS_LENTAS ? 160.0 * (double)n : (double)n;
            snprintf(txt, sizeof txt, "o7 %-16s %10lu (%.4f %%)  %s\n", clave[i], c, base > 0 ? 100.0 * (double)c / base : 0.0, mx_o7_nombre[i]);
            sal(f, pant, txt);
        }
    }
    /* T9.12b-2 (B): el hilo de los auxiliares (D4): tics apuntados, callbacks que corrió el hilo, juntas con algo pendiente, de ellas las que esperaron al
     * hilo y las que durmieron, y como mucho cuántos pendientes; apagado, todo a cero */
    {
        MxAuxHiloCuentas c;
        mx_aux_hilo_cuentas(&c);
        snprintf(txt, sizeof txt, "AUX (T9.12b-2): %s%s; apuntados %lu, callbacks en el hilo %lu, juntas %lu (esperando %lu, dormidas %lu), máx. pendientes %lu\n",
                 mx_aux_hilo_modo == 2 ? "hilo con estrés" : mx_aux_hilo_modo == 1 ? "hilo" : "en el tic", aux_pedido >= 0 ? " (aux= del pase)" : " (SCON4_MUSYX_AUX)",
                 (unsigned long)c.apuntadas, (unsigned long)c.callbacks, (unsigned long)c.juntas, (unsigned long)c.esperas, (unsigned long)c.dormidas,
                 (unsigned long)c.max_pend);
        sal(f, pant, txt);
    }
    sal(f, pant, "escena zona               n    media      p50      p95      p99      máx  % del frame (media; ms por frame lógico)\n");
    v = malloc((nzm ? nzm : 1) * sizeof *v);
    if (!v) return;
    for (int k = 0; k <= nesc; k++) {
        /* zonas, dibujo inclusivo (dibujo + solo_gx), la suma y el frame de pared; luego las llamadas solo-GX y el coste estimado */
        /* T9.3 (B): + o1 (en la suma), gx_sim = solo_gx + o1 (lo de O1 que queda en el hilo de la simulación) y, con gx=1, lado_gx y expandir (fuera) */
        static const char* const fila[] = {"logica", "dibujo", "solo_gx", "dibujo+gx", "musyx", "resto", "suma", "frame", "o1", "gx_sim", "lado_gx", "expandir"};
        double media_frame = 0;
        char nom[16];
        size_t n = 0;
        if (k == nesc) snprintf(nom, sizeof nom, "todas");
        else snprintf(nom, sizeof nom, "%d", esc_id[k]);
        for (size_t i = 0; i < nzm; i++)
            if (k == nesc || zm[i].escena == esc_id[k]) media_frame += zm[i].us, n++;
        if (!n) continue;
        media_frame /= (double)n;
        for (unsigned c = 0; c < sizeof fila / sizeof fila[0]; c++) {
            double s = 0;
            size_t m = 0;
            if (c >= 10 && !gx_lado) continue; /* T9.3 (B): el lado de GX solo con gx=1 */
            for (size_t i = 0; i < nzm; i++) {
                const ZMuestra* q = &zm[i];
                float x;
                if (k != nesc && q->escena != esc_id[k]) continue;
                switch (c) {
                case 0: x = q->z[Z_LOGICA]; break;
                case 1: x = q->z[Z_DIBUJO]; break;
                case 2: x = q->z[Z_GX]; break;
                case 3: x = q->z[Z_DIBUJO] + q->z[Z_GX]; break;
                case 4: x = q->z[Z_MUSYX]; break;
                case 5: x = q->z[Z_RESTO]; break;
                case 6: x = q->z[0] + q->z[1] + q->z[2] + q->z[3] + q->z[4] + q->z[5]; break; /* T9.3 (B): + o1 */
                case 7: x = (float)q->us; break;
                case 8: x = q->z[Z_O1]; break;
                case 9: x = q->z[Z_GX] + q->z[Z_O1]; break;
                case 10: x = q->lado_gx; break;
                default: x = q->exp; break;
                }
                v[m++] = x, s += x;
            }
            qsort(v, m, sizeof *v, cmp_f);
            snprintf(txt, sizeof txt, "%-6s %-12s %7u %8.3f %8.3f %8.3f %8.3f %8.3f %6.1f %%\n", nom, fila[c], (unsigned)m, s / (double)m / 1000.0,
                     pctf(v, m, .50) / 1000.0, pctf(v, m, .95) / 1000.0, pctf(v, m, .99) / 1000.0, v[m - 1] / 1000.0,
                     media_frame > 0 ? 100.0 * s / (double)m / media_frame : 0.0);
            sal(f, pant, txt);
        }
        {
            double s = 0;
            uint32_t mx = 0;
            for (size_t i = 0; i < nzm; i++)
                if (k == nesc || zm[i].escena == esc_id[k]) s += zm[i].ngx, mx = zm[i].ngx > mx ? zm[i].ngx : mx;
            snprintf(txt, sizeof txt, "%-6s llamadas solo-GX por frame: media %.0f, máx %u; coste estimado de sus ganchos%s: %.3f ms por frame\n", nom,
                     s / (double)n, mx, fino ? " (un par de lecturas por llamada)" : " (sin fino: solo se cuentan)",
                     fino ? s / (double)n * coste_par_ns / 1e6 : 0.0);
            sal(f, pant, txt);
            s = 0, mx = 0; /* RKO (26/11/26 13:04) — T9.3 (B): las órdenes de O1 (cada una, dos lecturas más del reloj con fino) */
            for (size_t i = 0; i < nzm; i++)
                if (k == nesc || zm[i].escena == esc_id[k]) s += zm[i].no1, mx = zm[i].no1 > mx ? zm[i].no1 : mx;
            snprintf(txt, sizeof txt, "%-6s órdenes de O1 (gxmtx_emitir) por frame: media %.0f, máx %u; coste estimado de su gancho: %.3f ms por frame\n",
                     nom, s / (double)n, mx, fino ? s / (double)n * coste_par_ns / 1e6 : 0.0);
            sal(f, pant, txt);
        }
    }
    free(v);
    if (pmu_juego >= 0) {
        snprintf(txt, sizeof txt, "PMU, juego %d (%s), por frame y zona (media; ticks = ciclos del hilo; en las zonas gruesas: solo_gx va dentro de dibujo)\n",
                 pmu_juego + 1, JUEGOS[pmu_juego].nombre);
        sal(f, pant, txt);
        snprintf(txt, sizeof txt, "escena zona      ticks %s %s %s %s %s %s\n", JUEGOS[pmu_juego].nom[0], JUEGOS[pmu_juego].nom[1], JUEGOS[pmu_juego].nom[2],
                 JUEGOS[pmu_juego].nom[3], JUEGOS[pmu_juego].nom[4], JUEGOS[pmu_juego].nom[5]);
        sal(f, pant, txt);
        for (int k = 0; k <= nesc; k++) {
            int fila = k == nesc ? MAX_ESC : k;
            char nom[16];
            double n = (double)agg_n[fila];
            if (!agg_n[fila]) continue;
            if (k == nesc) snprintf(nom, sizeof nom, "todas");
            else snprintf(nom, sizeof nom, "%d", esc_id[k]);
            for (int z = 0; z < Z_N; z++) {
                const uint64_t* a = agg[fila][z];
                if (z == Z_GX && !fino) continue;
                snprintf(txt, sizeof txt, "%-6s %-8s %.0f %.0f %.0f %.0f %.0f %.0f %.0f\n", nom, ZNOM[z], a[6] / n, a[0] / n, a[1] / n, a[2] / n, a[3] / n,
                         a[4] / n, a[5] / n);
                sal(f, pant, txt);
            }
        }
    }
}

/* --------------------------------------------------------------------------------------------------------------- pase MHZ -- */
/* VUELTAS × 100 sumas dependientes (add x, x, y: cada una espera a la anterior; 1 ciclo de latencia en la ALU entera del A9 y de x86): el bucle
 * hace 102 instrucciones por vuelta y la cadena dependiente marca el ritmo (≈ 100 ciclos por vuelta; subs/bne van en paralelo). */
static __attribute__((noinline)) uint32_t bucle_sumas(uint32_t vueltas) {
    uint32_t x = 0, y = 1;
#if defined(__arm__)
    __asm__ volatile("1:\n\t.rept 100\n\tadd %0, %0, %2\n\t.endr\n\tsubs %1, %1, #1\n\tbne 1b" : "+r"(x), "+r"(vueltas) : "r"(y) : "cc");
#elif defined(__x86_64__) || defined(__i386__)
    __asm__ volatile("1:\n\t.rept 100\n\tadd %2, %0\n\t.endr\n\tdec %1\n\tjnz 1b" : "+r"(x), "+r"(vueltas) : "r"(y) : "cc");
#else
    for (uint32_t i = 0; i < vueltas * 100u; i++) x += y;
#endif
    return x;
}

int banco_autoprueba_sso(char* msg, size_t len); /* banco_sso.c (B); débil en banco.c */

/* ------------------------------------------------------------------------------------------------- autoprueba de O2 (T9.4) -- */
/* RKO (26/11/26 16:52) — T9.4 (B): la autoprueba de los lotes de O2 en el aparato (pase MHZ con «o2=N»): (1) el fuzz de A (ppcfp_lote_fuzz: cada lote frente a
 * la vía lenta bit a bit, todas las clases de entrada, NI 0 y 1) con N casos por función, en trozos de 1000 (semillas 1, 2…; despierta entre
 * trozos), con el FPSCR de la Vita (FZ/DN de ARM) o el MXCSR del PC; (2) un microbanco: concat, inverse, invxpose y multvec sobre 64 matrices
 * de verdad (rotación·escala + traslación, como las de los huesos), con el lote apagado (la vía lenta) y encendido (ppcfp_lote_fijar), en µs por
 * cada 1000 llamadas. Deja el modo de O2 como estaba. 0 = todo igual. */
u32 PSMTXInverse(const f32* src, f32* inv); /* port/src/os/mtx.c */
void PSMTXMultVec(const f32* m, const void* src, void* dst);
static u32 o2_be(float x) { /* el float en big-endian, como en la RAM de consola (los hosts del port son little-endian) */
    u32 w;
    memcpy(&w, &x, 4);
    return __builtin_bswap32(w);
}
#define O2P(a) ((f32*)(void*)(a))
static void o2_aviso(const char* t) { fprintf(stderr, "scon4-banco: o2 fuzz: %s\n", t); }
static int o2_autoprueba(const BancoCtx* ctx, FILE* f, uint64_t casos) {
    static u32 M[64][12], D[4][12], V[64][3], W[4][3];
    FuzzCuenta c[6], t[6];
    char txt[400];
    int modo0 = ppcfp_lote_on(), r = 0;
    uint64_t dist = 0, u0 = plat_us(), hechos;

    memset(t, 0, sizeof t);
    for (hechos = 0; hechos < casos; hechos += 1000) {
        uint64_t n = casos - hechos < 1000 ? casos - hechos : 1000;
        dist += ppcfp_lote_fuzz(n, 1 + hechos / 1000, FZ_TODAS, c, o2_aviso);
        for (int i = 0; i < 6; i++)
            t[i].casos += c[i].casos, t[i].lotes += c[i].lotes, t[i].empates += c[i].empates, t[i].franjas += c[i].franjas, t[i].distintos += c[i].distintos;
        ctx->despierta();
    }
    snprintf(txt, sizeof txt, "autoprueba O2 (T9.4): fuzz de los lotes frente a la vía lenta, %llu casos por función: %s (%llu distintos, %.1f s)\n",
             (unsigned long long)casos, dist ? "DISTINTOS" : "todo igual", (unsigned long long)dist, (double)(plat_us() - u0) / 1e6);
    sal(f, ctx->pant, txt);
    fputs(txt, stderr);
    for (int i = 0; i < 6; i++) {
        snprintf(txt, sizeof txt, "o2 fuzz %-10s casos %llu lotes %llu empates %llu franjas %llu distintos %llu\n", ppcfp_lote_fuzz_nombre(i),
                 (unsigned long long)t[i].casos, (unsigned long long)t[i].lotes, (unsigned long long)t[i].empates, (unsigned long long)t[i].franjas,
                 (unsigned long long)t[i].distintos);
        sal(f, ctx->pant, txt);
    }
    r = dist != 0;
    for (int k = 0; k < 64; k++) { /* rotación alrededor de un eje (Rodrigues) · escala + traslación, y un vector */
        float a = 0.1f + 0.37f * (float)k, x = cosf(0.7f * (float)k), y = sinf(1.3f * (float)k), z = 0.5f, l = sqrtf(x * x + y * y + z * z);
        float co = cosf(a), si = sinf(a), s = 0.75f + 0.01f * (float)k, R9[9];
        x /= l, y /= l, z /= l;
        R9[0] = co + x * x * (1 - co), R9[1] = x * y * (1 - co) - z * si, R9[2] = x * z * (1 - co) + y * si;
        R9[3] = y * x * (1 - co) + z * si, R9[4] = co + y * y * (1 - co), R9[5] = y * z * (1 - co) - x * si;
        R9[6] = z * x * (1 - co) - y * si, R9[7] = z * y * (1 - co) + x * si, R9[8] = co + z * z * (1 - co);
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) M[k][i * 4 + j] = o2_be(R9[i * 3 + j] * s);
            M[k][i * 4 + 3] = o2_be(10.0f * (float)(i + 1) - 0.3f * (float)k);
            V[k][i] = o2_be(0.5f * (float)k - 3.0f * (float)i);
        }
    }
    for (int fn = 0; fn < 4; fn++) {
        static const char* const nom[4] = {"concat", "inverse", "invxpose", "multvec"};
        double us[2];
        for (int m = 0; m < 2; m++) {
            uint64_t a;
            volatile u32 sum = 0;
            ppcfp_lote_fijar(m);
            ppcfp_lote_cuentas_cero();
            a = plat_us();
            for (int it = 0; it < 200; it++)
                for (int k = 0; k < 64; k++) {
                    switch (fn) {
                    case 0: __real_PSMTXConcat(O2P(M[k]), O2P(M[(k + 1) & 63]), O2P(D[k & 3])); break;
                    case 1: sum += PSMTXInverse(O2P(M[k]), O2P(D[k & 3])); break;
                    case 2: sum += __real_PSMTXInvXpose(O2P(M[k]), O2P(D[k & 3])); break;
                    default: PSMTXMultVec(O2P(M[k]), V[k], W[k & 3]); break;
                    }
                }
            us[m] = (double)(plat_us() - a) / (200.0 * 64.0 / 1000.0);
            (void)sum;
        }
        snprintf(txt, sizeof txt, "o2 micro %-10s lenta %.1f µs/1000, rápida %.1f µs/1000 (%.2f×); caídas en la rápida %lu de %lu\n", nom[fn], us[0], us[1],
                 us[1] > 0 ? us[0] / us[1] : 0.0, (unsigned long)ppcfp_lote_cuenta[fn == 3 ? PPCFP_LOTE_MULTVEC : fn][1],
                 (unsigned long)ppcfp_lote_cuenta[fn == 3 ? PPCFP_LOTE_MULTVEC : fn][0]);
        sal(f, ctx->pant, txt);
        fputs(txt, stderr);
        ctx->despierta();
    }
    ppcfp_lote_fijar(modo0);
    ppcfp_lote_cuentas_cero();
    return r;
}

/* ------------------------------------------------------------------------------------------------- autoprueba de O4 (T9.5) -- */
/* RKO (27/11/26 07:32) — T9.5 (B): la autoprueba de O4 en el aparato (pase MHZ con «o4=N»): (1) el fuzz de A (ppcfp_o4_fuzz: el camino rápido y el
 * despachador frente a ppcfp_fma_lenta bit a bit, NI 0 y 1, sus 10 familias —clases, casi-empates construidos, cancelaciones, fronteras—) con N casos,
 * en trozos de 1000 (semillas 1, 2…; despierta entre trozos), con el FZ del host puesto (fz = 1: en la Vita, FPSCR.FZ, como corre el juego; en el PC,
 * MXCSR FTZ+DAZ); (2) el microbanco de A (ppcfp_o4_micro: fma de doble «como las del juego», polinomios de sen/cos y raíces de MSL) con O4 lento y
 * rápido, cronometrado aquí en µs por cada 1000 fma, con las caídas del rápido. Deja el modo de O4 como estaba. 0 = todo igual. */
static void o4_aviso(const char* t) { fprintf(stderr, "scon4-banco: o4 fuzz: %s\n", t); }
static int o4_autoprueba(const BancoCtx* ctx, FILE* f, uint64_t casos) {
    O4Cuenta c, t;
    char txt[400];
    int modo0 = ppcfp_o4_modo < 0 ? ppcfp_o4_iniciar() : ppcfp_o4_modo;
    uint64_t dist = 0, u0 = plat_us(), hechos, ac = 0, de = 0;
    const uint32_t nmicro = 200000;

    memset(&t, 0, sizeof t);
    for (hechos = 0; hechos < casos; hechos += 1000) {
        uint64_t n = casos - hechos < 1000 ? casos - hechos : 1000;
        memset(&c, 0, sizeof c);
        dist += ppcfp_o4_fuzz(n, 1 + hechos / 1000, O4F_TODAS, 1, &c, o4_aviso);
        for (int i = 0; i < O4F_FAMILIAS; i++)
            t.casos[i] += c.casos[i], t.aceptados[i] += c.aceptados[i], t.decide[i] += c.decide[i], t.distintos[i] += c.distintos[i];
        ctx->despierta();
    }
    for (int i = 0; i < O4F_FAMILIAS; i++) ac += t.aceptados[i], de += t.decide[i];
    snprintf(txt, sizeof txt, "autoprueba O4 (T9.5): fuzz de la fma rápida frente a la lenta (FZ puesto), %llu casos: %s (%llu distintos; aceptados %llu, "
             "decide el redondeo a impar %llu; %.1f s)\n", (unsigned long long)casos, dist ? "DISTINTOS" : "todo igual", (unsigned long long)dist,
             (unsigned long long)ac, (unsigned long long)de, (double)(plat_us() - u0) / 1e6);
    sal(f, ctx->pant, txt);
    fputs(txt, stderr);
    for (int i = 0; i < O4F_FAMILIAS; i++) {
        snprintf(txt, sizeof txt, "o4 fuzz %-14s casos %llu aceptados %llu decide %llu distintos %llu\n", ppcfp_o4_fuzz_nombre(i),
                 (unsigned long long)t.casos[i], (unsigned long long)t.aceptados[i], (unsigned long long)t.decide[i], (unsigned long long)t.distintos[i]);
        sal(f, ctx->pant, txt);
    }
    {
        double us[2];
        unsigned long caidas = 0, llamadas = 0;
        volatile uint64_t sum = 0;
        for (int m = 0; m < 2; m++) {
            uint64_t a;
            ppcfp_o4_cuentas_cero();
            a = plat_us();
            sum += ppcfp_o4_micro(nmicro, m);
            us[m] = (double)(plat_us() - a) / ((double)nmicro / 1000.0);
            if (m) {
                llamadas = (unsigned long)ppcfp_o4_cuenta[PPCFP_O4_LLAMADAS];
                caidas = (unsigned long)(ppcfp_o4_cuenta[PPCFP_O4_CLASE] + ppcfp_o4_cuenta[PPCFP_O4_RANGO]);
            }
            ctx->despierta();
        }
        (void)sum;
        snprintf(txt, sizeof txt, "o4 micro fma_doble lenta %.2f µs/1000, rápida %.2f µs/1000 (%.2f×); caídas en la rápida %lu de %lu\n", us[0], us[1],
                 us[1] > 0 ? us[0] / us[1] : 0.0, caidas, llamadas);
        sal(f, ctx->pant, txt);
        fputs(txt, stderr);
    }
    ppcfp_o4_fijar(modo0);
    ppcfp_o4_cuentas_cero();
    return dist != 0;
}

/* ------------------------------------------------------------------------------------------------- autoprueba de O7 (T9.6) -- */
/* RKO (27/11/26 10:45) — T9.6 (B): la autoprueba de O7 en el aparato (pase MHZ con «o7=N»): (1) el fuzz de A (mx_o7_fuzz: HandleReverb por el lote frente
 * a la vía de siempre, byte a byte en toda la zona; NI 0/1, todas las clases, empates y diminutos construidos, solapes para la guarda) con N llamadas en
 * trozos de 500 (semillas 1, 2…; despierta entre trozos) sobre la RAM de consola libre en el pase MHZ (0x80700000, 512 KiB: no corre el juego), un trozo
 * con el FZ del host puesto (en la Vita, FPSCR.FZ, como el hilo del juego; en el PC, MXCSR FTZ+DAZ) y el siguiente sin él (el fuzz de A no lo toca);
 * (2) el microbanco de A (mx_o7_micro: la reverb de GNT4 con ruido) lento y rápido, cronometrado aquí en µs por llamada (160 muestras), con las sumas
 * (tienen que dar igual) y las caídas del rápido. Deja el modo de O7 como estaba. 0 = todo igual. */
#define O7_ZONA 0x80700000u
static unsigned o7_fz(int on) { /* el «flush to zero» del host (como en ppcfp_o4_fuzz.c): devuelve el registro de antes */
#if defined(__x86_64__) || defined(__i386__)
    unsigned csr, nuevo;
    __asm__ volatile("stmxcsr %0" : "=m"(csr));
    nuevo = on ? (csr | 0x8040u) : (csr & ~0x8040u);
    __asm__ volatile("ldmxcsr %0" ::"m"(nuevo));
    return csr;
#elif defined(__arm__)
    unsigned v, nuevo;
    __asm__ volatile("vmrs %0, fpscr" : "=r"(v));
    nuevo = on ? (v | (1u << 24)) : (v & ~(1u << 24));
    __asm__ volatile("vmsr fpscr, %0" ::"r"(nuevo));
    return v;
#else
    (void)on;
    return 0;
#endif
}
static void o7_fz_restaurar(unsigned v) {
#if defined(__x86_64__) || defined(__i386__)
    __asm__ volatile("ldmxcsr %0" ::"m"(v));
#elif defined(__arm__)
    __asm__ volatile("vmsr fpscr, %0" ::"r"(v));
#else
    (void)v;
#endif
}
static void o7_aviso(const char* t) { fprintf(stderr, "scon4-banco: o7 fuzz: %s\n", t); }
static int o7_autoprueba(const BancoCtx* ctx, FILE* f, uint64_t casos) {
    Mxo7FuzzCuenta c, t, tfz;
    char txt[400];
    int modo0 = mx_o7_on();
    uint64_t dist = 0, u0 = plat_us(), hechos, trozo = 0;
    const uint32_t nmicro = 2000;

    memset(&t, 0, sizeof t), memset(&tfz, 0, sizeof tfz);
    for (hechos = 0; hechos < casos; hechos += 500, trozo++) {
        uint64_t n = casos - hechos < 500 ? casos - hechos : 500;
        int fz = (trozo & 1) == 0;
        unsigned antes = o7_fz(fz);
        memset(&c, 0, sizeof c);
        dist += mx_o7_fuzz(n, 1 + trozo, O7_ZONA, &c, o7_aviso);
        o7_fz_restaurar(antes);
        Mxo7FuzzCuenta* d = fz ? &tfz : &t;
        d->casos += c.casos, d->enteras += c.enteras, d->caidas += c.caidas, d->guarda += c.guarda, d->muestras += c.muestras;
        d->empates += c.empates, d->franjas += c.franjas, d->distintos += c.distintos;
        ctx->despierta();
    }
    snprintf(txt, sizeof txt, "autoprueba O7 (T9.6): fuzz de HandleReverb por el lote frente a la vía de siempre, %llu llamadas: %s (%llu distintos; %.1f s)\n",
             (unsigned long long)casos, dist ? "DISTINTOS" : "todo igual", (unsigned long long)dist, (double)(plat_us() - u0) / 1e6);
    sal(f, ctx->pant, txt);
    fputs(txt, stderr);
    for (int k = 0; k < 2; k++) {
        const Mxo7FuzzCuenta* d = k ? &t : &tfz;
        snprintf(txt, sizeof txt, "o7 fuzz %-6s llamadas %llu enteras %llu caidas %llu guarda %llu muestras %llu empates %llu franjas %llu distintos %llu\n",
                 k ? "sin FZ" : "con FZ", (unsigned long long)d->casos, (unsigned long long)d->enteras, (unsigned long long)d->caidas,
                 (unsigned long long)d->guarda, (unsigned long long)d->muestras, (unsigned long long)d->empates, (unsigned long long)d->franjas,
                 (unsigned long long)d->distintos);
        sal(f, ctx->pant, txt);
    }
    {
        double us[2];
        uint32_t suma[2];
        unsigned long caidas = 0, llamadas = 0;
        unsigned antes = o7_fz(1); /* como el hilo del juego */
        for (int m = 0; m < 2; m++) {
            uint64_t a;
            mx_o7_cuentas_cero();
            a = plat_us();
            suma[m] = mx_o7_micro(O7_ZONA, nmicro, m);
            us[m] = (double)(plat_us() - a) / (double)nmicro;
            if (m) {
                llamadas = (unsigned long)mx_o7_cuenta[MX_O7_LLAMADAS];
                caidas = (unsigned long)mx_o7_cuenta[MX_O7_GUARDA] + (unsigned long)mx_o7_cuenta[MX_O7_CAIDAS];
            }
            ctx->despierta();
        }
        o7_fz_restaurar(antes);
        if (suma[0] != suma[1]) dist++;
        snprintf(txt, sizeof txt, "o7 micro HandleReverb lenta %.2f µs/llamada, rápida %.2f µs/llamada (%.2f×); sumas %08lx %08lx (%s); caídas+guarda en la rápida %lu de %lu\n",
                 us[0], us[1], us[1] > 0 ? us[0] / us[1] : 0.0, (unsigned long)suma[0], (unsigned long)suma[1], suma[0] == suma[1] ? "iguales" : "DISTINTAS",
                 caidas, llamadas);
        sal(f, ctx->pant, txt);
        fputs(txt, stderr);
    }
    mx_o7_fijar(modo0);
    mx_o7_cuentas_cero();
    return dist != 0;
}

/* RKO (03/12/26 07:29) — T9.12 (A): el coste del trampolín de las llamadas al sistema (pase MHZ con «tramp=N»; ADR 008 fila T9.12, punto 4). N llamadas
 * (10^6 por defecto) a una importada barata, sceKernelGetTLSAddr(PLAT_TLS_HUECO) (código de usuario de SceLibKernel: lee TPIDRURO y no entra
 * en el kernel), por un puntero y en un bucle que no se puede quitar (suma los resultados), en siete variantes; la mejor de 3 repeticiones:
 *   base           __real_sceKernelGetTLSAddr (el stub, SIN envoltorio: referencia débil, por puntero; a propósito, para la línea base)
 *   nuevo directo  el __wrap_ de siempre con el trampolín por hilo, el hilo registrado y el SP dentro de su pila (el caso del juego)
 *   nuevo sin reg  el mismo, con el hilo SIN registrar (hueco 0xFC a 0: hilos del sistema, el principal)
 *   nuevo cambio   el mismo, registrado con [lo, tope) (plat_hilo_registrar_zona): el SP de aquí queda fuera y cada llamada cambia de pila a la
 *                  zona del trampolín de ESTE hilo, que sigue dentro de su pila real (sin riesgo de la comprobación asíncrona)
 *   viejo directo / viejo apagado / viejo cambio   la copia literal del trampolín GLOBAL de T7.12b (trampolin.S, scon4_trampolin_viejo) sobre
 *                  su estructura (scon4_coste_viejo): el «antes», en el mismo binario y con el mismo bucle
 * Ciclos: los de la PMU si hay libperf (PMCCNTR); si no, µs × MHz de scePowerGetArmClockFrequency. Por llamada y por encima de «base».
 * En Linux no aplica (no hay trampolín): lo dice y vuelve. */
#if defined(__vita__)
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>
typedef void* (*TrFn)(int);
extern void* __real_sceKernelGetTLSAddr(int) __attribute__((weak));
extern void* scon4_coste_envoltorio_viejo(int) __attribute__((weak));
extern struct {
    uint32_t lo, hi, tope, cambios;
} scon4_coste_viejo __attribute__((weak));
__attribute__((noinline)) static uint32_t tr_bucle(TrFn fn, uint32_t n) {
    uint32_t s = 0;
    for (uint32_t i = 0; i < n; i++) s += (uint32_t)(uintptr_t)fn(PLAT_TLS_HUECO);
    return s;
}
/* la mejor de 3: µs y ticks del reloj de las zonas */
static void tr_medir(TrFn fn, uint32_t n, const BancoCtx* ctx, double* us, double* ticks, uint32_t* suma) {
    *us = 1e30, *ticks = 0;
    for (int r = 0; r < 3; r++) {
        uint64_t c0 = reloj(), u0 = plat_us();
        *suma = tr_bucle(fn, n);
        uint64_t u1 = plat_us(), c1 = reloj();
        if ((double)(u1 - u0) < *us) *us = (double)(u1 - u0), *ticks = (double)(c1 - c0);
        ctx->despierta();
    }
}
#endif
static void tramp_coste(const BancoCtx* ctx, FILE* f, uint64_t n64) {
    char txt[400];
#if defined(__vita__)
    enum { BASE, N_DIR, N_SINREG, N_CAMBIO, V_DIR, V_APAG, V_CAMBIO, NV };
    static const char* const NOM[NV] = {"base (sin envoltorio)", "nuevo, directo", "nuevo, sin registrar", "nuevo, cambio de pila",
                                        "viejo, directo", "viejo, apagado", "viejo, cambio de pila"};
    double us[NV] = {0}, tk[NV] = {0};
    uint32_t suma[NV] = {0}, n = n64 ? (uint32_t)(n64 > 100000000u ? 100000000u : n64) : 1000000u, lo, hi, tope, c0, c1;
    int mhz = scePowerGetArmClockFrequency(), ok = 1;
    unsigned cambios_n = 0, cambios_v = 0;
    TrFn nuevo = sceKernelGetTLSAddr; /* con --wrap, la dirección es la de __wrap_sceKernelGetTLSAddr */

    if (!__real_sceKernelGetTLSAddr || !scon4_coste_envoltorio_viejo || !&scon4_coste_viejo || plat_hilo_limites(&lo, &hi, &tope) != 0) {
        snprintf(txt, sizeof txt, "coste del trampolín: no se puede medir (sin __real_/trampolín viejo, o este hilo sin registrar: %s)\n",
                 plat_hilo_registrado() > 0 ? "registrado" : "sin registrar");
        sal(f, ctx->pant, txt);
        fputs(txt, stderr);
        return;
    }
    tr_medir(__real_sceKernelGetTLSAddr, n, ctx, &us[BASE], &tk[BASE], &suma[BASE]);
    tr_medir(nuevo, n, ctx, &us[N_DIR], &tk[N_DIR], &suma[N_DIR]);
    plat_hilo_quitar(); /* el mismo hilo, sin registrar; luego, el registro tal cual */
    tr_medir(nuevo, n, ctx, &us[N_SINREG], &tk[N_SINREG], &suma[N_SINREG]);
    ok &= plat_hilo_registrar_zona(NULL, lo, hi, tope) == 0;
    if (ok && plat_hilo_registrar_zona(NULL, lo, tope, tope) == 0) { /* [lo, tope): el SP de aquí, encima de tope, queda fuera */
        c0 = plat_hilo_cambios();
        tr_medir(nuevo, n, ctx, &us[N_CAMBIO], &tk[N_CAMBIO], &suma[N_CAMBIO]);
        c1 = plat_hilo_cambios();
        cambios_n = c1 - c0;
        ok &= plat_hilo_registrar_zona(NULL, lo, hi, tope) == 0;
    } else ok = 0;
    scon4_coste_viejo.cambios = 0, scon4_coste_viejo.tope = tope, scon4_coste_viejo.hi = hi, scon4_coste_viejo.lo = lo;
    tr_medir(scon4_coste_envoltorio_viejo, n, ctx, &us[V_DIR], &tk[V_DIR], &suma[V_DIR]);
    scon4_coste_viejo.lo = 0;
    tr_medir(scon4_coste_envoltorio_viejo, n, ctx, &us[V_APAG], &tk[V_APAG], &suma[V_APAG]);
    scon4_coste_viejo.hi = tope, scon4_coste_viejo.lo = lo;
    tr_medir(scon4_coste_envoltorio_viejo, n, ctx, &us[V_CAMBIO], &tk[V_CAMBIO], &suma[V_CAMBIO]);
    cambios_v = scon4_coste_viejo.cambios;
    scon4_coste_viejo.lo = 0;
    snprintf(txt, sizeof txt, "coste del trampolín (T9.12): %u llamadas a sceKernelGetTLSAddr(0x%X) por variante, la mejor de 3; CPU %d MHz; ciclos: %s%s\n",
             (unsigned)n, PLAT_TLS_HUECO, mhz, reloj_modo == R_PMU ? "PMCCNTR" : "µs × MHz", ok ? "" : " (¡el registro no se pudo rehacer!)");
    sal(f, ctx->pant, txt);
    fputs(txt, stderr);
    for (int v = 0; v < NV; v++) {
        double ns = us[v] * 1000.0 / n, cic = reloj_modo == R_PMU ? tk[v] / n : ns * mhz / 1000.0;
        double cic0 = reloj_modo == R_PMU ? tk[BASE] / n : us[BASE] * mhz / n;
        snprintf(txt, sizeof txt, "  %-24s %8.1f ns  %7.1f ciclos por llamada  (+%.1f sobre base)%s\n", NOM[v], ns, cic, cic - cic0,
                 suma[v] == suma[BASE] ? "" : "  ¡RESULTADO DISTINTO!");
        sal(f, ctx->pant, txt);
        fputs(txt, stderr);
    }
    snprintf(txt, sizeof txt, "  cambios de pila contados: nuevo %u, viejo %u (esperado: %u cada uno, 3 repeticiones; más las importadas del reloj en el nuevo)\n"
             "  %s\n", cambios_n, cambios_v, 3 * n, ok ? "registro restaurado" : "FALLO al restaurar el registro");
    sal(f, ctx->pant, txt);
    fputs(txt, stderr);
#else
    (void)n64;
    snprintf(txt, sizeof txt, "coste del trampolín: no aplica fuera de la Vita (no hay trampolín)\n");
    sal(f, ctx->pant, txt);
    fputs(txt, stderr);
#endif
}

int banco_mhz(const BancoCtx* ctx) {
    char txt[512], ruta[600], msg[300]; /* RKO (03/12/26 08:21) — T9.12 (orq): msg como lp_txt (300) y txt con sitio: con zonas_libperf en línea, gcc avisaba de truncado */
    FILE* f;
    uint32_t millones = ctx->frames ? ctx->frames : 100, vueltas;
    int pmu, frecs[8], nf = 0;
    const char* s;

    if (millones > 2000) millones = 2000; /* PMCCNTR es de 32 bits: 2·10^9 ciclos caben a 444 MHz */
    vueltas = millones * 10000u;
    if ((s = strstr(ctx->arg, "f=")) != NULL) { /* f=444,333,…: medir a esas frecuencias (scePowerSetArmClockFrequency); por defecto, la de env.txt */
        s += 2;
        while (nf < 8 && *s >= '0' && *s <= '9') {
            frecs[nf++] = atoi(s);
            while (*s >= '0' && *s <= '9') s++;
            if (*s == ',') s++;
        }
    }
    if (!nf) frecs[nf++] = 0;
    snprintf(ruta, sizeof ruta, "%s.mhz.txt", ctx->base);
    f = fopen(ruta, "w");
    pmu = zonas_libperf(msg, sizeof msg);
    snprintf(txt, sizeof txt, "# RKO — scon4-banco (T9.1) pase MHZ: %u millones de sumas dependientes por repetición, 5 repeticiones (la más rápida)\n%s\n",
             (unsigned)millones, msg);
    sal(f, ctx->pant, txt);
    fputs(txt, stderr);
#if defined(__arm__)
    if (pmu == 1) reloj_modo = R_PMU, pmu_ult32 = pmccntr();
#elif defined(__x86_64__) || defined(__i386__)
    reloj_modo = R_TSC;
#endif
    for (int q = 0; q < nf; q++) {
        int pedido = frecs[q], power = plat_cpu_mhz(pedido);
        double mejor_t = 1e30, mejor_c = 0;
        for (int r = 0; r < 5; r++) {
            uint64_t c0 = reloj(), u0 = plat_us(), u1, c1;
            bucle_sumas(vueltas);
            u1 = plat_us(), c1 = reloj();
            if ((double)(u1 - u0) < mejor_t) mejor_t = (double)(u1 - u0), mejor_c = (double)(c1 - c0);
            ctx->despierta();
        }
        snprintf(txt, sizeof txt, "pedido %d MHz → scePowerGetArmClockFrequency %d MHz; bucle: %.0f µs → %.1f MHz (10^6·sumas/µs); %s: %.0f ticks → %.1f "
                 "ticks/µs, %.3f ticks por suma\n", pedido, power, mejor_t, (double)millones * 1e6 / mejor_t,
                 reloj_modo == R_PMU ? "ciclos de la PMU" : reloj_modo == R_TSC ? "rdtsc" : "plat_us", mejor_c, mejor_c / mejor_t,
                 mejor_c / ((double)millones * 1e6));
        sal(f, ctx->pant, txt);
        fputs(txt, stderr);
    }
    {
        /* el coste de los relojes desde el hilo principal del banco (sin corrutina; el pase P lo mide además dentro del juego) */
        volatile uint64_t sum = 0;
        uint64_t u0 = plat_us();
        for (int i = 0; i < 20000; i++) {
            uint64_t a = plat_us(), b = plat_us();
            sum += b - a;
        }
        double us_ns = (double)(plat_us() - u0) * 1000.0 / 20000.0;
        u0 = plat_us();
        for (int i = 0; i < 200000; i++) {
            uint64_t a = reloj(), b = reloj();
            sum += b - a;
        }
        snprintf(txt, sizeof txt, "coste de un par de lecturas: plat_us %.0f ns; reloj de las zonas (%s) %.1f ns\n", us_ns, RNOM[reloj_modo],
                 (double)(plat_us() - u0) * 1000.0 / 200000.0);
        (void)sum;
        sal(f, ctx->pant, txt);
        fputs(txt, stderr);
    }
    if ((s = strstr(ctx->arg, "o2=")) != NULL) /* T9.4 (B): la autoprueba de O2 */
        o2_autoprueba(ctx, f, strtoull(s + 3, NULL, 10));
    if ((s = strstr(ctx->arg, "o4=")) != NULL) /* T9.5 (B): la autoprueba de O4 */
        o4_autoprueba(ctx, f, strtoull(s + 3, NULL, 10));
    if ((s = strstr(ctx->arg, "o7=")) != NULL) /* T9.6 (B): la autoprueba de O7 */
        o7_autoprueba(ctx, f, strtoull(s + 3, NULL, 10));
    if ((s = strstr(ctx->arg, "tramp=")) != NULL) /* RKO (03/12/26 07:29) — T9.12 (A): el coste del trampolín por hilo frente al global */
        tramp_coste(ctx, f, strtoull(s + 6, NULL, 10));
    {
        int r = banco_autoprueba_sso(msg, sizeof msg);
        snprintf(txt, sizeof txt, "autoprueba SSO: %s → %s\n", msg, r ? "FALLO" : "OK");
        sal(f, ctx->pant, txt);
        fputs(txt, stderr);
    }
    if (f) fclose(f);
    reloj_modo = R_US;
    (void)pmu;
    return 0;
}
