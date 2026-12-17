/* RKO (07/11/26 12:31) — T7.12b (C): scon4-banco, el banco de medida de la simulación SIN imagen (ADR 006, T7.12b; ADR 005: la
 * Vita va sin rollback). Lo mismo que «scon4-core boot ISO» sin ventana, sin SDL ni aurora, con un guion de mando de T5.80 (la tabla
 * real.tsv de build/t580/rev/esc/<n>/) durante N frames, y además:
 *   - un registro de tiempos por frame lógico (µs; el gancho gos_visor_frame de os/pad.c, una vez por frame antes de consumir la
 *     fila del mando): frame, escena y el tiempo de simulación de ese frame (de un gancho al siguiente, sin el propio gancho);
 *   - un resumen p50/p95/p99/máx por escena (y cuántos frames pasan de 16,683 ms, el frame de 59,94 Hz);
 *   - en el pase L, SCON4_PAD_LOG con el hash del montón (SCON4_PAD_HEAP) y, si está la referencia de PC, la comparación de las
 *     columnas 1-7 frame a frame (la del lockstep de docs/f7/verificacion.md §4.1) en el propio aparato;
 *   - en pantalla (debugScreen en la Vita; stdout en Linux), el progreso y el resumen.
 * Carpeta de datos (plat_dir(): ux0:data/scon4 en la Vita; en Linux, el primer argumento):
 *   env.txt                 VAR=valor que se cargan al arrancar (plataforma.h): SCON4_UNIMPL=tolerant y compañía
 *   escenarios.txt          una línea por pase: «nombre iso frames pase heap» (pase T = tiempo, sin SCON4_PAD_LOG; L = lockstep)
 *   <iso>.iso               la ISO (G4NJDA.iso)
 *   esc/<nombre>.tsv        la tabla del mando
 *   ref/<nombre>.frames     (opcional) el SCON4_PAD_LOG de referencia de PC (T5.80) para el pase L
 *   res/<nombre>.<pase>.<variante>.*   lo que escribe: .tiempos.tsv, .resumen.txt, .log (stdout+stderr), .frames (pase L) y
 *                           .unimpl.tsv; <variante> = la build (SCON4_BANCO_VARIANTE: o2t = -O2 Thumb, o3t, o2a = -O2 ARM…)
 * Variables propias (env.txt): SCON4_VITA_MHZ (reloj de la CPU, 444 por defecto), SCON4_BANCO_SALIR=1 (salir al acabar sin
 * esperar a START: Vita3K), SCON4_VITA_DN (FPSCR.DN, 0 por defecto) y SCON4_BANCO_X86_DAZ=1 (PC: DAZ como el FZ de ARM); fp_preparar. Uso: Vita: sin argumentos = menú (arriba/abajo, X ejecuta, triángulo ejecuta desde ahí todos en cadena, START sale);
 *      «-e N» ejecuta el pase N (desde 1) y «-c» encadena con el siguiente (se relanza con sceAppMgrLoadExec).
 *      Linux: scon4-banco DIR -e N (sin menú ni cadena).
 * RKO (24/11/26 09:27) — T8.25 (A): pases nuevos (ADR 007, T8.25: medir el sonido y los vídeos en la Vita real). La 4.ª columna de escenarios.txt:
 *   T / L      la simulación sin sonido (lo de T7.12b, igual);
 *   TS / LS    con el sonido encendido (SCON4_SONIDO=1: el C de MusyX, la AI DMA y el DTK en tiempo virtual; sin salida del host): además
 *              del tiempo por frame, el tiempo de pared dentro del tic de MusyX (gancho gos_musyx_tic_gancho de os/sonido.h, alrededor del
 *              callback de 5 ms) y las voces activas de la DSP (DSPvoice.state != 0) por frame; LS compara con ref/<nombre>.LS.frames
 *              (la de build/ref_sonido: la misma simulación que el PC con sonido);
 *   TV / LV    con sonido y vídeos (SCON4_VIDEOS=1 y la semilla 0x12345678 de lockstep.sh --videos; LV además SCON4_PAD_VIDEO=1, la
 *              columna del vídeo, que no se compara): la decodificación de HVQM4 dentro de la simulación; LV compara con ref/<nombre>.LV.frames
 *              (build/ref_videos);
 *   M / V      no corren el juego: llaman a banco_mezclador (B) / banco_video (C) con un BancoCtx (banco_ext.h); la 5.ª columna y las
 *              siguientes son su «arg».
 * En T/L/TS/LS/TV/LV, .tiempos.tsv lleva «frame escena us» y, con sonido, «tic_us tics voces» (tic_us = µs de pared dentro de los tics de
 * MusyX de ese frame, que ya están dentro de us). El resumen añade la memoria (Vita: libre de usuario al empezar y al acabar y el montón
 * de newlib en uso; Linux: el máximo residente).
 * RKO (25/11/26 20:31) — T9.1 (A): pases del perfil en el aparato (ADR 008, T9.1; banco_zonas.{h,c}):
 *   P / PS     la simulación (sin / con sonido) con las ZONAS de cada frame (lógica, dibujo, solo-GX, tic de MusyX, resto: exclusivas, suman el
 *              frame) en <base>.zonas.tsv y su p50/p95/p99 en el resumen; la 5.ª columna y siguientes son opciones: «pmu=1..4» (juego de
 *              eventos de la PMU del A9, con libperf) y «fino=0|1» (lo solo-GX por llamada; por defecto, si el reloj es barato);
 *   MHZ        no corre el juego: la frecuencia de la CPU (scePowerGetArmClockFrequency, un bucle de sumas dependientes y, con libperf, los
 *              ciclos) en <base>.mhz.txt; «mhz - N MHZ [f=444,333]», N = millones de sumas por repetición.
 *   SCON4_BANCO_ZONAS=1 (env.txt) enciende las zonas también en T/L/TS/LS: para comprobar que los ganchos no cambian la simulación (pase L).
 * RKO (26/11/26 08:03) — T9.2 (A): pase G (ADR 008, T9.2: el spike de la imagen): no corre el juego; banco_gx (banco_gx.c) mide gxdec en el A9 sobre
 *   <dir>/dff/<nombre>.dff (con y sin hash, el estado de GX al día, la cota de la caché de DL; opciones vueltas=N, hilo, carga); como en P,
 *   las opciones van en el nombre de los resultados (<nombre>.G-vueltas2-hilo.<variante>.*). */
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "coro.h"
#include "dolvars.h"
#include "guest/ppcfp.h"
#include "guestfn.h"
#include "guestmem.h"
#include "os/gos.h"
#include "os/gos_host.h" /* RKO (08/12/26 11:27) — T9.15 (A): gos_host_preparar (la pila del host al arrancar) */
#include "os/gxfifo_entorno.h"
#include "plataforma.h"
#include "banco_ext.h"       /* T8.25 (A): los pases M y V */
#include "musyx/mx_dspctrl.h" /* T8.25 (A): salNumVoices, dspVoice (las voces activas) */
#include "os/sonido.h"        /* T8.25 (A): gos_sonido_entorno y el gancho del tic */
#include "os/videos.h"        /* T8.25 (A): gos_videos_entorno */
#include "audio/salida.h"      /* RKO (06/12/26 17:42) — T9.14 (A): el pase TA (au_abrir con el dispositivo de la Vita) */
#include "audio/salida_disp.h" /* T9.14 (A) */
#include "musyx/mx_aux_hilo.h"  /* T9.14 (A): TA, el núcleo del hilo de MusyX aux (mx_aux_hilo_nucleos) */
#include "banco_zonas.h"      /* T9.1 (A): el pase P por zonas y el pase MHZ */
#include <malloc.h>

#if !defined(__vita__)
#include <sys/resource.h> /* T8.25 (A): el máximo residente para el resumen */
#endif
#if defined(__vita__)
#include <psp2/ctrl.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/sysmem.h> /* T8.25 (A): sceKernelGetFreeMemorySize */

#include "debugScreen.h"
/* Montón de newlib: por defecto 128 MiB en VitaSDK; el banco reserva poco (tablas, FST, muestras), pero el juego no usa el montón
 * del host (su RAM es __gmem_ram, en .bss). 64 MiB deja sitio de sobra. */
/* RKO (26/11/26 08:07) — T9.2 (A): 64 → 128 MiB por el pase G (banco_gx.c): el .dff entero en el montón (dff_abrir, hasta 64 MiB con su realloc a
 * saltos) + 25 MiB de la RAM del reproductor; el de 4 jugadores de 60 frames pesa 63 MB. Quedan ≈ 56 MiB de memoria de usuario libre (eran
 * ≈ 120; ningún otro pase la usa: el juego va en .bss y las piezas en el montón). */
#if defined(SCON4_BANCO_D7)
/* RKO (03/12/26 19:07) — T9.12b-3 (B): el banco d7 vuelve a 64 MiB: la 2.ª instancia del juego compromete ≈ +52 MiB de .bss al cargar (su RAM de 32 MiB y
 * su ARAM de 16) y su hilo una pila de 9 MiB; con 128 no cabría en los ≈ 56 MiB libres. El pase G (el .dff en el montón) no va en este banco. */
unsigned int _newlib_heap_size_user = 64 * 1024 * 1024;
#elif defined(SCON4_BANCO_VITAGL)
/* RKO (04/12/26 18:41) — T9.13b-2a (A): con vitaGL, 96 MiB: sus pools salen de la memoria de usuario que deja libre el montón (con 128 quedaban
 * ≈ 11 MiB tras vglInitExtended y la consola se colgó); la .dff más grande de los 1v1 pesa 35 MB.
 * RKO (04/12/26 22:22) — T9.13b-2a (A): 112: con 96 las .dff de > 32 MiB no abren (dff_abrir crece a saltos dobles: 32 → 64 MiB pide 96 a la vez);
 * a cambio banco_gl_iniciar baja el pool circular de vitaGL de 32 a 16 MiB (la RAM libre tras iniciar queda como con 96) */
unsigned int _newlib_heap_size_user = 112 * 1024 * 1024;
#else
unsigned int _newlib_heap_size_user = 128 * 1024 * 1024;
#endif
#endif

#ifndef SCON4_BANCO_OPCIONES
#define SCON4_BANCO_OPCIONES "?"
#endif
#ifndef SCON4_BANCO_VARIANTE
#define SCON4_BANCO_VARIANTE "pc"
#endif

extern void (*gos_visor_frame)(void); /* os/pad.c (T7.11 V2): una vez por frame lógico */
int ppcfp_fma_autotest(char* msg, size_t len); /* tests/guest/ppcfp_fma_test.c (B), con PPCFP_FMA_TEST_EMBED */
int coro_autotest(char* msg, size_t len);      /* prueba_coro.c: el cambio de contexto en este procesador */
int fp_autotest(char* msg, size_t len);        /* prueba_fp.c: FZ, DAZ, NaN y el redondeo de los subnormales en este procesador */
/* RKO (10/12/26 08:10) — T9.16b (A): el pase VV (banco_visor.c; stubs débiles abajo) */
int banco_visor_preparar(const char* dir, const char* base, const char* arg, unsigned frames, void (*pant)(const char* fmt, ...));
int banco_visor_enganchar(void);
void banco_visor_resumen(FILE* f);
/* RKO (07/11/26 16:34) — T7.12b (A): ¿las variables del DOL están donde dice su dirección de consola respecto a la RAM (__gmem_ram)? Con
 * base variable, &lbl_X - __gmem_ram tiene que ser X - 0x80000000; en identidad, &lbl_X == X. 0 = bien. */
extern unsigned char lbl_8024B198[], lbl_80276D64[], lbl_80222BA8[], DefaultThread_80244BD0[];
/* RKO (07/11/26 17:20) — T7.12b (A): ¿el SP de una corrutina del juego (pila de la ventana de consola 0x81800000…, gmem_pilas) está dentro de la
 * pila registrada del hilo? En la Vita real, si no, el kernel mata la aplicación en cualquier entrada asíncrona (crash3). 0 = bien. */
static unsigned hilo_pila_bytes; /* la pila que aceptó el kernel para el hilo del juego */
static char pilas_msg[240];       /* dónde quedaron las pilas de corrutina (para el .log) */
static char host_msg[160];        /* RKO (08/12/26 11:27) — T9.15 (A): la reserva de la pila del host (gos_host_preparar) */
static uint32_t sp_corrutina;
static void sp_corrutina_fn(void* arg) {
    (void)arg;
#if defined(__arm__)
    __asm__ volatile("mov %0, sp" : "=r"(sp_corrutina));
#else
    sp_corrutina = (uint32_t)(uintptr_t)__builtin_frame_address(0);
#endif
}
static int sp_autotest(char* msg, size_t len) {
    Coro host, c;
    int dentro;

    coro_init_host(&host);
    if (coro_create(&c, sp_corrutina_fn, NULL, &host) != 0) {
        snprintf(msg, len, "SP de las corrutinas: coro_create falló");
        return 1;
    }
    coro_switch_to(&host, &c);
    dentro = plat_sp_en_pila_hilo(sp_corrutina);
    snprintf(msg, len, "SP de una corrutina del juego 0x%08X (pila de consola 0x%08X): %s", (unsigned)sp_corrutina, (unsigned)c.stack_lo,
             dentro > 0 ? "dentro de la pila del hilo" : dentro < 0 ? "no aplica (Linux)" : "FUERA de la pila del hilo");
    coro_destroy(&c);
    return dentro == 0;
}
int main(int argc, char** argv);
static int reubicacion_autotest(char* msg, size_t len) {
    static const struct { const char* n; const unsigned char* p; uint32_t a; } V[] = {
        {"lbl_8024B198", lbl_8024B198, DV_ADDR_lbl_8024B198}, {"lbl_80276D64", lbl_80276D64, DV_ADDR_lbl_80276D64},
        {"lbl_80222BA8", lbl_80222BA8, DV_ADDR_lbl_80222BA8}, {"DefaultThread_80244BD0", DefaultThread_80244BD0, DV_ADDR_DefaultThread_80244BD0},
    };
    unsigned i, malas = 0;
    int k = snprintf(msg, len, "reubicación: RAM de consola en %p, main en %p;", (void*)GMEM_HOST_BASE, (void*)main);
    for (i = 0; i < sizeof V / sizeof V[0]; i++) {
        uint32_t g = gmem_guest(V[i].p);
        if (g != V[i].a) {
            malas++;
            if (k >= 0 && (size_t)k < len) k += snprintf(msg + k, len - k, " %s en %08x (debía %08x)", V[i].n, (unsigned)g, (unsigned)V[i].a);
        }
    }
    if (k >= 0 && (size_t)k < len) snprintf(msg + k, len - k, " %u de %u variables del DOL en su sitio", (unsigned)(sizeof V / sizeof V[0]) - malas,
                                             (unsigned)(sizeof V / sizeof V[0]));
    return malas != 0;
}
void guest_main(void);                /* game/m_main.c */

#define FRAME_60HZ_US 16683u /* 1 / 59,94 Hz */
#define PADR_FRAME 0x80223460u /* como os/pad.c: GameState+0x34, frames lógicos */
#define PADR_SCENE 0x80223470u /* GameState+0x44, escena del bucle de main */

/* ------------------------------------------------------------------------------------------------------------------ pantalla -- */
static void pant_init(void) {
#if defined(__vita__)
    psvDebugScreenInit();
#endif
}

#if defined(__vita__)
/* la fuente de debugScreen solo tiene ASCII: las letras con tilde, la eñe, «…» y «—» del texto (UTF-8) a su forma sin adornos */
static char* ascii(char* s) {
    static const char* const de[] = {"á", "é", "í", "ó", "ú", "ü", "ñ", "Á", "É", "Í", "Ó", "Ú", "Ñ", "…", "—", "«", "»", "µ"};
    static const char* const a[] = {"a", "e", "i", "o", "u", "u", "n", "A", "E", "I", "O", "U", "N", "...", "-", "\"", "\"", "u"};
    char *r = s, *w = s;

    while (*r) {
        size_t k;
        for (k = 0; k < sizeof de / sizeof de[0]; k++) {
            size_t n = strlen(de[k]);
            if (!strncmp(r, de[k], n)) {
                size_t m = strlen(a[k]);
                memcpy(w, a[k], m); /* m <= n: nunca adelanta a la lectura */
                w += m, r += n;
                break;
            }
        }
        if (k == sizeof de / sizeof de[0]) *w++ = *r++;
    }
    *w = 0;
    return s;
}
#endif

__attribute__((format(printf, 1, 2))) static void pant(const char* fmt, ...) {
    char buf[1024];
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
#if defined(__vita__)
    psvDebugScreenPuts(ascii(buf));
#else
    fputs(buf, stdout);
    fflush(stdout);
#endif
}

#if defined(__vita__)
/* espera a que se pulse (y suelte) uno de MASCARA; devuelve el botón */
static unsigned boton(unsigned mascara) {
    SceCtrlData c;
    unsigned antes = ~0u;

    for (;;) {
        sceCtrlPeekBufferPositive(0, &c, 1);
        unsigned nuevo = c.buttons & ~antes & mascara;
        antes = c.buttons;
        if (nuevo) {
            for (unsigned b = 1; b; b <<= 1)
                if (nuevo & b) return b;
        }
        sceKernelDelayThread(16 * 1000);
    }
}
#endif

/* El entorno de coma flotante del hilo (petición de B): en ARM el FPSCR (FZ = bit 24, el modo NI; DN = bit 25, NaN por defecto;
 * RMode = bits 22-23); en x86 el MXCSR (FTZ = bit 15, DAZ = bit 6, RC = bits 13-14). Para el registro y la pantalla. */
static const char* fp_entorno(char* buf, size_t n) {
#if defined(__arm__)
    unsigned r;
    __asm__ volatile("vmrs %0, fpscr" : "=r"(r));
    snprintf(buf, n, "FPSCR=0x%08X (FZ=%u DN=%u RMode=%u)", r, (r >> 24) & 1, (r >> 25) & 1, (r >> 22) & 3);
#elif defined(__x86_64__) || defined(__i386__)
    unsigned r = __builtin_ia32_stmxcsr();
    snprintf(buf, n, "MXCSR=0x%08X (FTZ=%u DAZ=%u RC=%u)", r, (r >> 15) & 1, (r >> 6) & 1, (r >> 13) & 3);
#else
    snprintf(buf, n, "entorno FP desconocido");
#endif
    return buf;
}

/* El modo «NaN por defecto» y el DAZ, antes de crear ninguna corrutina (las corrutinas heredan el entorno de quien las crea; PPC_SET_NI
 * solo cambia el FZ/FTZ):
 *  - ARM: la Vita arranca con FPSCR.DN = 1 (visto en Vita3K: FPSCR=0x03000000): todo NaN que sale de una operación es 0x7FC00000/
 *    0x7FF8…, cuando Gekko (y x86) propagan el NaN de la entrada (0xFFFFFFFF del juego seguía siendo 0xFFFFFFFF en PC y salía
 *    0x7FC00000 en ARM: diferencia en el montón). SCON4_VITA_DN (env.txt; por defecto 0) = el DN que se deja.
 *    RKO (07/11/26 15:21) — T7.12b (R): desde que coro_ftz (coro.c) pone DN=0 en ARM, PPC_SET_NI(1) lo vuelve a 0 antes de gos_init: el
 *    juego (y fp_autotest, que también pasa por coro_ftz) corre siempre con DN=0; SCON4_VITA_DN ya solo se ve en la línea «antes del
 *    juego» del registro.
 *  - x86 (experimento): SCON4_BANCO_X86_DAZ=1 pone MXCSR.DAZ: con FTZ, lo mismo que el FZ de ARM (entradas subnormales = 0), para
 *    reproducir en el PC lo que hace la Vita. */
static void fp_preparar(void) {
#if defined(__arm__)
    const char* e = getenv("SCON4_VITA_DN");
    unsigned r, dn = e && *e ? (unsigned)atoi(e) & 1 : 0;
    __asm__ volatile("vmrs %0, fpscr" : "=r"(r));
    r = (r & ~(1u << 25)) | dn << 25;
    __asm__ volatile("vmsr fpscr, %0" : : "r"(r));
#elif defined(__x86_64__) || defined(__i386__)
    const char* e = getenv("SCON4_BANCO_X86_DAZ");
    if (e && !strcmp(e, "1")) __builtin_ia32_ldmxcsr(__builtin_ia32_stmxcsr() | 0x40u);
#endif
}

/* ---------------------------------------------------------------------------------------------------------------- escenarios -- */
typedef struct {
    char nombre[64], iso[16], pase[4];
    unsigned frames, heap;
    char arg[384]; /* RKO (24/11/26 09:27) — T8.25 (A): pases M y V, la 5.ª columna y siguientes (o "") */ /* RKO (10/12/26 10:41) — T9.16b (A), R5: 192 → 384 (las líneas VV largas) */
} Pase;

/* RKO (24/11/26 09:27) — T8.25 (A): qué es cada pase: el juego (T/L con S = sonido, V = sonido y vídeos) o una pieza (M, V) */
static int pase_valido(const char* x) {
    static const char* const v[] = {"T", "L", "TS", "LS", "TV", "LV", "M", "V", "P", "PS", "MHZ", "G", "H", "D7", "R", "S", "TA", "TJ", "MN", "VV"}; /* RKO (10/12/26 08:08) — T9.16b (A): + VV (banco_visor.c) */ /* RKO (08/12/26 15:58) — T9.16a (A): + MN (banco_menu.c) */ /* RKO (08/12/26 11:35) — T9.15 (A): + TJ (banco_tarj.c) */ /* RKO (06/12/26 17:42) — T9.14 (A): + TA; T9.1 (A): + P, PS y MHZ; T9.2 (A): + G; T9.12 (B): + H; T9.12b-3 (B): + D7; RKO (04/12/26 18:15) — T9.13b-2a (A): + R y S */
    for (unsigned k = 0; k < sizeof v / sizeof v[0]; k++)
        if (!strcmp(x, v[k])) return 1;
    return 0;
}
static int pase_pieza(const Pase* p) { return !strcmp(p->pase, "M") || !strcmp(p->pase, "V") || !strcmp(p->pase, "MHZ") || !strcmp(p->pase, "G") || !strcmp(p->pase, "H") || !strcmp(p->pase, "R") || !strcmp(p->pase, "S") || (!strcmp(p->pase, "TJ") && tj_es_pieza(p->arg)) || !strcmp(p->pase, "MN"); } /* RKO (08/12/26 15:58) — T9.16a (A): + MN */ /* T9.15 (A): + TJ bucle/comprobar */ /* T9.2 (A): + G; T9.12 (B): + H; T9.13b-2a (A): + R y S */
static int pase_zonas(const Pase* p) { return p->pase[0] == 'P' || !strcmp(p->pase, "D7"); } /* RKO (25/11/26 20:31) — T9.1 (A): P y PS; RKO (03/12/26 19:01) — T9.12b-3 (B): + D7 (zonas sin sonido + banco_d7.c) */
/* RKO (03/12/26 19:07) — T9.12b-3 (B): D7 con «ls=1»: además el SCON4_PAD_LOG del pase (heap 1) y su comparación con ref/<nombre>.frames, como L (la 1.ª
 * instancia no cambia con la 2.ª dibujando) */
static int pase_d7_ls(const Pase* p) { return !strcmp(p->pase, "D7") && strstr(p->arg, "ls=1") != NULL; }
/* RKO (06/12/26 17:42) — T9.14 (A): TA = la simulación con sonido Y el mezclador del host vivo (au_abrir con el dispositivo propio de la Vita, el hilo del
 * mezclador y el del dispositivo en el núcleo mezn); opciones (5.ª columna y siguientes, también en el nombre de los resultados): mez=0 (todo igual
 * pero sin au_abrir: la referencia para ver si el mezclador frena a la simulación), mezn=0..3 (por defecto 1), colchon=N, reducido=1 */
static int pase_ta(const Pase* p) { return !strcmp(p->pase, "TA"); }
/* RKO (10/12/26 08:08) — T9.16b (A): VV = el visor con el juego vivo (banco_visor.c): un pase de juego sin sonido ni vídeos (su «V» no es la de LV);
 * con «ls=1», SCON4_PAD_LOG y la comparación con ref/<nombre>.frames como L (el contrato de sobre.h: el visor no cambia el juego) */
static int pase_vv(const Pase* p) { return !strcmp(p->pase, "VV"); }
static int pase_vv_ls(const Pase* p) { return pase_vv(p) && strstr(p->arg, "ls=1") != NULL; }
/* RKO (10/12/26 08:08) — T9.16b (A): las opciones de VV en el nombre de los resultados (sin «=», separadas por «-», hasta n − 1 caracteres; las que llevan
 * una ruta o una lista larga, como guion= o foto=, solo con su valor) */
static void vv_etiqueta(const char* a, char* etq, size_t n) {
    size_t k = 0;
    etq[0] = 0;
    while (*a && k + 2 < n) {
        while (*a == ' ' || *a == '\t') a++;
        if (!*a) break;
        etq[k++] = '-';
        for (; *a && *a != ' ' && *a != '\t' && k + 1 < n; a++)
            if (*a != '=' && *a != ',' && *a != '/' && *a != ':') etq[k++] = *a;
        etq[k] = 0;
    }
}
static int pase_sonido(const Pase* p) { return !pase_pieza(p) && !pase_vv(p) && (p->pase[1] == 'S' || p->pase[1] == 'V' || pase_ta(p)); } /* T9.14 (A): + TA; T9.16b (A): VV no */
static int pase_videos(const Pase* p) { return !pase_pieza(p) && !pase_vv(p) && p->pase[1] == 'V'; } /* T9.16b (A): VV no */

#define MAX_PASES 64
static Pase pases[MAX_PASES];
static int npases;

static int leer_escenarios(void) {
    char ruta[512], linea[512]; /* RKO (10/12/26 10:41) — T9.16b (A), R5: 256 → 512 */
    FILE* f;

    snprintf(ruta, sizeof ruta, "%s/escenarios.txt", plat_dir());
    f = fopen(ruta, "r");
    if (!f) return -1;
    while (npases < MAX_PASES && fgets(linea, sizeof linea, f)) {
        Pase* p = &pases[npases];
        /* RKO (10/12/26 10:41) — T9.16b (A), R5: una línea que no cabe NO se corre recortada (ni su resto como línea aparte): aviso y fuera */
        if (strchr(linea, '\n') == NULL && !feof(f)) {
            int ch;
            while ((ch = fgetc(f)) != EOF && ch != '\n') {}
            if (linea[0] != '#') pant("escenarios.txt: línea de más de %u caracteres, NO se corre: %.40s...\n", (unsigned)(sizeof linea - 2), linea);
            continue;
        }
        if (linea[0] == '#' || linea[0] == '\n' || linea[0] == '\r') continue;
        p->heap = 1;
        p->arg[0] = 0;
        {
            int fin4 = 0;
            if (sscanf(linea, "%63s %15s %u %3s%n", p->nombre, p->iso, &p->frames, p->pase, &fin4) < 4 || !pase_valido(p->pase)) continue;
            if (pase_pieza(p) || pase_zonas(p) || !strcmp(p->pase, "TA") || !strcmp(p->pase, "TJ") || pase_vv(p)) { /* T9.16b (A): + VV */ /* T9.15 (A): + TJ */ /* T9.14 (A): + TA; T8.25 (A): el resto de la línea, tal cual (sin los blancos de delante ni el salto final); T9.1 (A): + P */
                const char* r = linea + fin4;
                size_t n;
                while (*r == ' ' || *r == '\t') r++;
                if (strlen(r) >= sizeof p->arg) { /* T9.16b (A), R5: tampoco recortada aquí */
                    pant("escenarios.txt: opciones de más de %u caracteres, NO se corre: %.40s...\n", (unsigned)(sizeof p->arg - 1), linea);
                    continue;
                }
                snprintf(p->arg, sizeof p->arg, "%s", r);
                n = strlen(p->arg);
                while (n && (p->arg[n - 1] == '\n' || p->arg[n - 1] == '\r' || p->arg[n - 1] == ' ')) p->arg[--n] = 0;
            } else {
                sscanf(linea + fin4, "%u", &p->heap);
            }
            npases++;
        }
    }
    fclose(f);
    return npases;
}

/* ---------------------------------------------------------------------------------------------------------- medida por frame -- */
typedef struct {
    uint32_t frame;
    int32_t escena;
    uint32_t us;
    uint32_t tic_us;      /* T8.25 (A): µs de pared dentro de los tics de MusyX del frame (con sonido) */
    uint16_t tics, voces; /* T8.25 (A): cuántos tics y voces de la DSP activas al empezar el frame */
} Muestra;

static Muestra* mu;
static size_t nmu, capmu;
static uint64_t t_fin_gancho, t_dentro, t_inicio;
static uint32_t frame_ant, objetivo;
static int32_t escena_ant;
static FILE* ftiempos;
static const Pase* actual;
static char base[512]; /* <dir>/res/<nombre>.<pase>.<variante> */
static int cadena, indice;
/* RKO (24/11/26 09:27) — T8.25 (A): el tic de MusyX (gancho gos_musyx_tic_gancho): lo acumulado desde el último gancho del frame y cada tic suelto */
static int con_sonido;
static uint64_t tic_t0, tic_total_us, tic_n;
static uint32_t tic_frame_us, tic_frame_n, tic_max_us;
static uint32_t* tic_v; /* µs de cada tic, para los percentiles */
static size_t ntic_v, captic_v;
static uint16_t voces_ant;
static unsigned voces_max;
#if defined(__vita__)
static SceKernelFreeMemorySizeInfo mem_ini;
#endif

static void banco_tic(int fin) {
    if (!fin) {
        zonas_tic(0); /* T9.1 (A): la zona del tic de MusyX (nada si el pase no tiene zonas) */
        tic_t0 = plat_us();
        return;
    }
    uint32_t d = (uint32_t)(plat_us() - tic_t0);
    zonas_tic(1);
    tic_frame_us += d, tic_frame_n++, tic_total_us += d, tic_n++;
    if (d > tic_max_us) tic_max_us = d;
    if (ntic_v < captic_v) tic_v[ntic_v++] = d;
}

/* las voces de la DSP activas (hwIsActive: DSPvoice.state != 0); solo lee la RAM de consola */
static unsigned voces_activas(void) {
    unsigned n = 0, nv = salNumVoices.v;
    uint32_t vb = dspVoice.v;
    if (!vb) return 0;
    for (unsigned i = 0; i < nv; i++) n += DP(DSPvoice, vb + i * (uint32_t)sizeof(DSPvoice))->state != 0;
    return n;
}

static uint32_t rd32(uint32_t guest) {
    const uint8_t* p = gmem_host(guest);
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

/* Vigilante del entorno de coma flotante del hilo del juego (FPSCR en ARM, MXCSR en x86): si algo lo cambia entre dos ganchos (el
 * juego no lo toca: solo PPC_SET_NI al arrancar), o si lo cambia la propia llamada al reloj del sistema, se cuenta y se apunta el
 * primer frame (en Vita3K, una llamada al sistema emulada podría devolver el FPSCR de serie). En el resumen y en el .log. */
static unsigned fp_leer(void) {
#if defined(__arm__)
    unsigned r;
    __asm__ volatile("vmrs %0, fpscr" : "=r"(r));
    return r & 0x07C00000u; /* AHP, DN, FZ, RMode: lo de control (sin los indicadores de excepción) */
#elif defined(__x86_64__) || defined(__i386__)
    return __builtin_ia32_stmxcsr() & 0xFFC0u; /* FTZ, RC, máscaras, DAZ */
#else
    return 0;
#endif
}
static unsigned fp_salida, fp_cambios, fp_cambios_reloj, fp_primer_frame, fp_visto;

static void banco_frame(void) {
    zonas_corte(); /* RKO (25/11/26 20:31) — T9.1 (A): lo primero: el frame de las zonas acaba donde empieza el gancho */
    unsigned fp_antes = fp_leer();
    uint64_t t = plat_us();
    unsigned fp_tras_reloj = fp_leer();
    uint32_t frame = rd32(PADR_FRAME);

    if (fp_salida && fp_antes != fp_salida) {
        if (!fp_cambios++) fp_primer_frame = frame, fp_visto = fp_antes;
    }
    if (fp_tras_reloj != fp_antes && !fp_cambios_reloj++) fprintf(stderr, "scon4-banco: el reloj del sistema cambia el entorno FP: %08x → %08x\n", fp_antes, fp_tras_reloj);
    int32_t escena = (int32_t)rd32(PADR_SCENE);

    /* el tiempo desde el gancho anterior es el del frame anterior: su lógica, su render (a la FIFO) y su fila del mando */
    zonas_gancho_ini(frame_ant, escena_ant, t_fin_gancho ? (uint32_t)(t - t_fin_gancho) : 0, t_fin_gancho != 0); /* T9.1 (A) */
    d2_frame(frame_ant, escena_ant); /* RKO (03/12/26 18:58) — T9.12b-3 (A): D2: barre el mapa del frame que acaba (fuera de la medida) */
    if (t_fin_gancho) {
        uint32_t us = (uint32_t)(t - t_fin_gancho);
        if (nmu < capmu) mu[nmu++] = (Muestra){frame_ant, escena_ant, us, tic_frame_us, (uint16_t)tic_frame_n, voces_ant};
        if (ftiempos && con_sonido) fprintf(ftiempos, "%u\t%d\t%u\t%u\t%u\t%u\n", frame_ant, escena_ant, us, tic_frame_us, tic_frame_n, voces_ant);
        else if (ftiempos) fprintf(ftiempos, "%u\t%d\t%u\n", frame_ant, escena_ant, us);
    }
    frame_ant = frame;
    escena_ant = escena;
    tic_frame_us = tic_frame_n = 0; /* T8.25 (A) */
    if (con_sonido) {
        unsigned v = voces_activas();
        voces_ant = (uint16_t)v;
        if (v > voces_max) voces_max = v;
    }
    if (frame % 60 == 0 && nmu) {
        uint64_t s = 0;
        size_t k, n = nmu < 60 ? nmu : 60;
        for (k = nmu - n; k < nmu; k++) s += mu[k].us;
        pant("\x1b[12;1H  frame %6u / %u   escena %d   media de los últimos %u: %7.2f ms   \n", frame, objetivo, escena, (unsigned)n,
             (double)s / (double)n / 1000.0);
        if (ftiempos && frame % 600 == 0) fflush(ftiempos); /* si el juego cae, queda lo medido hasta aquí */
    }
#if defined(__vita__)
    {
        /* RKO (07/11/26 15:31) — T7.12b (R): sin tocar los botones, la Vita apaga la pantalla y entra en reposo a los pocos minutos (ajustes de
         * ahorro de energía) y un pase de 4 jugadores dura más de 10: cada 60 ganchos se reinician los temporizadores de inactividad
         * (como hacen VitaShell o RetroArch). Va dentro del gancho, fuera de la medida (t_dentro). */
        static unsigned ganchos;
        if (++ganchos % 60 == 0) sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DEFAULT);
    }
#endif
    t_fin_gancho = plat_us();
    t_dentro += t_fin_gancho - t;
    fp_salida = fp_leer();
    zonas_gancho_fin(); /* T9.1 (A): lo último */
}

/* ------------------------------------------------------------------------------------------------------------------- resumen -- */
static int cmp_u32(const void* a, const void* b) {
    uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;
    return x < y ? -1 : x > y;
}

static uint32_t pct(const uint32_t* v, size_t n, double p) {
    size_t i = (size_t)(p * (double)(n - 1) + 0.5);
    return v[i < n ? i : n - 1];
}

/* una fila del resumen: escena (o -999 = todas), n, media, p50, p95, p99, máx, > 16,683 ms */
static void fila_resumen(FILE* f, int32_t escena, uint32_t* v, size_t n) {
    uint64_t s = 0;
    size_t lentos = 0;
    char nom[16];

    if (!n) return;
    for (size_t i = 0; i < n; i++) s += v[i], lentos += v[i] > FRAME_60HZ_US;
    qsort(v, n, sizeof *v, cmp_u32);
    if (escena == -999) snprintf(nom, sizeof nom, "todas");
    else snprintf(nom, sizeof nom, "%d", escena);
    const char* fmt = "%-6s %7u %8.2f %8.2f %8.2f %8.2f %9.2f %7u (%4.1f %%)\n";
    double ms = 1000.0;
    if (f)
        fprintf(f, fmt, nom, (unsigned)n, (double)s / (double)n / ms, pct(v, n, .50) / ms, pct(v, n, .95) / ms, pct(v, n, .99) / ms,
                v[n - 1] / ms, (unsigned)lentos, 100.0 * (double)lentos / (double)n);
    pant(fmt, nom, (unsigned)n, (double)s / (double)n / ms, pct(v, n, .50) / ms, pct(v, n, .95) / ms, pct(v, n, .99) / ms, v[n - 1] / ms,
         (unsigned)lentos, 100.0 * (double)lentos / (double)n);
}

/* RKO (24/11/26 09:27) — T8.25 (A): una fila del resumen del tic de MusyX: escena, n, µs dentro de los tics por frame (media, p50, p95, p99, máx), tics
 * por frame, voces activas (media y máx) y la parte del tiempo del frame que se va en MusyX. v = los tic_us de esas muestras (se ordena). */
static void fila_tic(FILE* f, int32_t escena, uint32_t* v, size_t n, uint64_t frame_us, uint64_t tics, uint64_t voces, unsigned vmax) {
    uint64_t s = 0;
    char nom[16], txt[200];

    if (!n) return;
    for (size_t i = 0; i < n; i++) s += v[i];
    qsort(v, n, sizeof *v, cmp_u32);
    if (escena == -999) snprintf(nom, sizeof nom, "todas");
    else snprintf(nom, sizeof nom, "%d", escena);
    snprintf(txt, sizeof txt, "%-6s %7u %8.3f %8.3f %8.3f %8.3f %8.3f %6.2f %6.1f %4u %6.1f %%\n", nom, (unsigned)n, (double)s / (double)n / 1000.0,
             pct(v, n, .50) / 1000.0, pct(v, n, .95) / 1000.0, pct(v, n, .99) / 1000.0, v[n - 1] / 1000.0, (double)tics / (double)n,
             (double)voces / (double)n, vmax, frame_us ? 100.0 * (double)s / (double)frame_us : 0.0);
    if (f) fputs(txt, f);
    pant("%s", txt);
}

/* las columnas de SCON4_PAD_LOG frente a la referencia, fila a fila: 1-6 (frame, cola, fila, escena, botones, hash de .data..bss) por un
 * lado y la 7 (hash del montón) por otro, solo si las dos la tienen (con SCON4_PAD_HEAP distinto, una sale «-»). No para en la primera
 * diferencia: cuenta las filas distintas de cada grupo y su primer frame (el montón puede diferir a tramos y volver a ser igual). Una
 * última línea sin salto no cuenta (un port que cae deja la línea a medias: lockstep.py igual). Devuelve las filas comparadas, o -1 si
 * falta un fichero. */
typedef struct {
    long filas, nref, d16, d7;
    unsigned p16, p7;
} Comparacion;

/* RKO (24/11/26 09:31) — T8.25 (A): la siguiente línea que no es comentario; un comentario más largo que el búfer se consume entero (la cabecera del
 * SCON4_PAD_LOG con la columna del vídeo pasa de 256 B: su cola contaba como una fila distinta) */
static char* linea_datos(char* l, int n, FILE* f) {
    char* r;
    while ((r = fgets(l, n, f)) != NULL && l[0] == '#')
        while (!strchr(l, '\n') && fgets(l, n, f)) {}
    return r;
}

static long comparar(const char* mio, const char* ref, Comparacion* c) {
    FILE *a = fopen(mio, "r"), *b = fopen(ref, "r");
    char la[1024], lb[1024];

    memset(c, 0, sizeof *c);
    if (!a || !b) {
        if (a) fclose(a);
        if (b) fclose(b);
        return -1;
    }
    for (;;) {
        char *ra, *rb;
        ra = linea_datos(la, sizeof la, a);
        rb = linea_datos(lb, sizeof lb, b);
        if (rb && strchr(lb, '\n')) c->nref++;
        if (!ra || !rb || !strchr(la, '\n') || !strchr(lb, '\n')) break;
        char ca[7][24], cb[7][24];
        int ka = sscanf(la, "%23s %23s %23s %23s %23s %23s %23s", ca[0], ca[1], ca[2], ca[3], ca[4], ca[5], ca[6]);
        int kb = sscanf(lb, "%23s %23s %23s %23s %23s %23s %23s", cb[0], cb[1], cb[2], cb[3], cb[4], cb[5], cb[6]);
        int igual16 = ka == 7 && kb == 7, igual7;
        unsigned fr = (unsigned)strtoul(ca[0], NULL, 10);
        for (int k = 0; igual16 && k < 6; k++)
            if (strcmp(ca[k], cb[k])) igual16 = 0;
        igual7 = ka == 7 && kb == 7 && (!strcmp(ca[6], cb[6]) || !strcmp(ca[6], "-") || !strcmp(cb[6], "-"));
        c->filas++;
        if (!igual16 && !c->d16++) c->p16 = fr ? fr : (unsigned)c->filas;
        if (!igual7 && !c->d7++) c->p7 = fr ? fr : (unsigned)c->filas;
    }
    while (linea_datos(lb, sizeof lb, b))
        if (strchr(lb, '\n')) c->nref++;
    fclose(a);
    fclose(b);
    return c->filas;
}

/* RKO (06/12/26 17:42) — T9.14 (A): el pase TA. ta_abrir: las opciones, los ganchos de los hilos (plat_hilo_crear: trampolín por hilo), la configuración
 * (los dos hilos en el núcleo mezn, con el entorno FP de este hilo ANTES de gos_init: el del pase M, con el que el mezclador da el hash del PC) y
 * au_abrir con el dispositivo (sdl = 1 en la Vita = el propio; en el PC el binario sin SDL no abre nada y el pase sale como TS). Con
 * SCON4_AUDIO_DIAG=1: el resumen del audio en el .log. ta_resumen (en fin, tras el atexit de au_cerrar): las cuentas del dispositivo */
static int ta_mez = 1, ta_mezn = 1, ta_juegon = 0, ta_auxn = 2; /* T9.14 (A): + juegon/auxn (18:02) */
static unsigned ta_opcion(const char* arg, const char* clave, unsigned def) {
    const char* s = strstr(arg, clave);
    return s ? (unsigned)strtoul(s + strlen(clave), NULL, 10) : def;
}
static int ta_abrir(const Pase* p, const char* iso) {
    AuDispHilos hh = {plat_hilo_crear, plat_hilo_esperar};
    AuDispCfg cfg;

    ta_mez = (int)ta_opcion(p->arg, "mez=", 1);
    ta_mezn = (int)ta_opcion(p->arg, "mezn=", 1) & 3;
    if (ta_opcion(p->arg, "reducido=", 0)) setenv("SCON4_AUDIO_REDUCIDO", "1", 1);
    else unsetenv("SCON4_AUDIO_REDUCIDO");
    setenv("SCON4_AUDIO_DIAG", "1", 1);
    pant("TA: mezclador %s (núcleo %d), colchón %u, reducido %u\n", ta_mez ? "VIVO" : "apagado (mez=0)", ta_mezn,
         ta_opcion(p->arg, "colchon=", 2400), ta_opcion(p->arg, "reducido=", 0));
    fprintf(stderr, "scon4-banco: TA: mez=%d mezn=%d colchon=%u reducido=%u\n", ta_mez, ta_mezn, ta_opcion(p->arg, "colchon=", 2400),
            ta_opcion(p->arg, "reducido=", 0));
    /* RKO (06/12/26 18:02) — T9.14 (A): HALLAZGO 3a de R: el hilo del juego y el de MusyX aux (D4) iban a «cualquier núcleo» y podían caer en el del
     * mezclador. En TA (también con mez=0, para que la referencia sea la misma) se fijan: juego en juegon (por defecto 0; 1 si mezn = 0) y aux en
     * auxn (por defecto el que queda de 1-2); las máscaras salen en el resumen. Solo en la Vita (en el PC no hace nada) */
    ta_juegon = (int)ta_opcion(p->arg, "juegon=", ta_mezn == 0 ? 1u : 0u) & 3;
    ta_auxn = (int)ta_opcion(p->arg, "auxn=", ta_mezn == 2 ? 1u : 2u) & 3;
    mx_aux_hilo_nucleos(1u << ta_auxn);
#if defined(__vita__)
    {
        int r = sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), (int)(0x10000u << ta_juegon));
        fprintf(stderr, "scon4-banco: TA: hilo del juego al núcleo %d (0x%08X) → %d; máscara ahora 0x%08X; aux al núcleo %d\n", ta_juegon,
                0x10000u << ta_juegon, r, (unsigned)sceKernelGetThreadCpuAffinityMask(sceKernelGetThreadId()), ta_auxn);
    }
#endif
    pant("TA: juego en el núcleo %d, MusyX aux en el %d\n", ta_juegon, ta_auxn);
    if (!ta_mez) return 0;
    memset(&cfg, 0, sizeof cfg);
    cfg.nucleos = 1u << ta_mezn;
    cfg.colchon = ta_opcion(p->arg, "colchon=", 0);
    cfg.fp = fp_leer(), cfg.con_fp = 1;
    au_disp_hilos(&hh);
    au_disp_config(&cfg, 1u << ta_mezn);
    if (au_abrir(iso, 1, NULL) != 0) {
        pant("TA: au_abrir falló\n");
        return -1;
    }
    pant("TA: salida de sonido %s\n", au_abierta() ? "abierta" : "SIN ABRIR (¿sin dispositivo?)");
    return 0;
}
static void ta_resumen(FILE* f) {
    AuDispCuentas c;
    char txt[900]; /* T9.14 (A, 18:04): 600 se quedaba corto con las cifras largas */

    if (!pase_ta(actual)) return;
    au_cerrar(); /* (ya lo hizo su atexit; idempotente) */
    au_disp_cuentas(&c);
    snprintf(txt, sizeof txt, "TA: mezclador %s, núcleo %d (juego %d, aux %d); dispositivo %s: %llu bloques de %u, faltas %u, recortes %u, perdidas %u, latencia %.1f ms "
             "de media (máx %.1f), razón %.5f (%.5f..%.5f), bloque %.1f µs (máx %.1f), error 0x%08X (lo del mezclador, en el .log: «scon4: audio:»)\n",
             ta_mez ? "VIVO" : "apagado (mez=0)", ta_mezn, ta_juegon, ta_auxn, c.abierto ? "abierto" : "sin abrir", (unsigned long long)c.bloques, AU_DISP_GRANO,
             c.faltas, c.recortes, c.perdidas, c.lat_media_ms, c.lat_max_ms, c.razon, c.razon_min, c.razon_max, c.bloque_us_media,
             c.bloque_us_max, (unsigned)c.error);
    if (f) fputs(txt, f);
    pant("%s", txt);
}

static void tras_pase(void);

static void fin(int estado, void* arg) {
    char ruta[600], ref[600];
    FILE* f;
    uint64_t total = plat_us() - t_inicio;

    (void)arg;
    fflush(NULL); /* SCON4_PAD_LOG y el informe de UNIMPL, antes de leerlos y antes de un posible relanzado */
    if (ftiempos) fclose(ftiempos), ftiempos = NULL;
    snprintf(ruta, sizeof ruta, "%s.resumen.txt", base);
    f = fopen(ruta, "w");
    pant("\x1b[14;1H");
    if (f) {
        fprintf(f, "# RKO — scon4-banco (T7.12b): %s pase %s, %u frames, heap %u\n", actual->nombre, actual->pase, actual->frames, actual->heap);
        fprintf(f, "salida %d (4 = tope de frames: lo normal); %u muestras; reloj de la CPU %d MHz; opciones «%s»; gcc %s\n", estado,
                (unsigned)nmu, plat_cpu_mhz(0), SCON4_BANCO_OPCIONES, __VERSION__);
        fprintf(f, "tiempo total %.1f s (dentro del gancho del banco, fuera de la medida: %.2f s)\n", (double)total / 1e6,
                (double)t_dentro / 1e6);
        {
            char txt[200];
            fprintf(f, "%s\n", plat_pila_hilo_txt(txt, sizeof txt)); /* T7.12b (C): el trampolín de las llamadas al sistema */
        }
        fprintf(f, "entorno FP del hilo del juego: cambió entre ganchos en %u frames (primero en el %u: %08x); lo cambió el reloj %u veces\n",
                fp_cambios, fp_primer_frame, fp_visto, fp_cambios_reloj);
        fprintf(f, "escena       n    media      p50      p95      p99       máx  > 16,683 ms   (ms por frame lógico)\n");
    }
    pant("%s %s: salida %d, %u frames medidos, %.1f s, %d MHz\n", actual->nombre, actual->pase, estado, (unsigned)nmu, (double)total / 1e6,
         plat_cpu_mhz(0));
    if (fp_cambios || fp_cambios_reloj)
        pant("OJO: el entorno FP del juego cambió en %u frames (primero %u: %08x); el reloj lo cambió %u veces\n", fp_cambios, fp_primer_frame,
             fp_visto, fp_cambios_reloj);
    pant("escena       n    media      p50      p95      p99       máx  > 16,683 ms\n");
    if (nmu) {
        uint32_t* v = malloc(nmu * sizeof *v);
        int32_t vistas[64];
        int nv = 0;
        if (!v) nmu = 0, pant("resumen: sin memoria\n"); /* RKO (07/11/26 15:24) — T7.12b (R): antes escribía en NULL */
        for (size_t i = 0; i < nmu; i++) {
            int k;
            for (k = 0; k < nv && vistas[k] != mu[i].escena; k++) {}
            if (k == nv && nv < 64) vistas[nv++] = mu[i].escena;
        }
        for (int k = 0; k < nv; k++) {
            size_t n = 0;
            for (size_t i = 0; i < nmu; i++)
                if (mu[i].escena == vistas[k]) v[n++] = mu[i].us;
            fila_resumen(f, vistas[k], v, n);
        }
        for (size_t i = 0; i < nmu; i++) v[i] = mu[i].us;
        fila_resumen(f, -999, v, nmu);
        /* RKO (24/11/26 09:27) — T8.25 (A): el tic de MusyX por escena (con sonido) */
        if (con_sonido && v) {
            const char* cab = "tic de MusyX (ms de pared por frame lógico, dentro del tiempo de arriba)\n"
                              "escena       n    media      p50      p95      p99      máx   tics  voces  máx  % del frame\n";
            if (f) fputs(cab, f);
            pant("%s", cab);
            for (int k = 0; k <= nv; k++) {
                size_t n = 0;
                uint64_t fu = 0, ti = 0, vo = 0;
                unsigned vm = 0;
                for (size_t i = 0; i < nmu; i++)
                    if (k == nv || mu[i].escena == vistas[k]) {
                        v[n++] = mu[i].tic_us, fu += mu[i].us, ti += mu[i].tics, vo += mu[i].voces;
                        if (mu[i].voces > vm) vm = mu[i].voces;
                    }
                fila_tic(f, k == nv ? -999 : vistas[k], v, n, fu, ti, vo, vm);
            }
            if (ntic_v) {
                qsort(tic_v, ntic_v, sizeof *tic_v, cmp_u32);
                char txt[240];
                snprintf(txt, sizeof txt, "tics de MusyX: %llu, %.1f µs de media; uno a uno p50 %.1f p95 %.1f p99 %.1f máx %u µs (presupuesto del tic: 5000 µs "
                         "de sonido); voces activas máx %u\n", (unsigned long long)tic_n, tic_n ? (double)tic_total_us / (double)tic_n : 0.0,
                         (double)pct(tic_v, ntic_v, .50), (double)pct(tic_v, ntic_v, .95), (double)pct(tic_v, ntic_v, .99), tic_max_us, voces_max);
                if (f) fputs(txt, f);
                pant("%s", txt);
            }
        }
        free(v);
    }
    zonas_resumen(f, pant); /* RKO (25/11/26 20:31) — T9.1 (A): las zonas (si el pase las tenía) */
    d2_resumen(f, pant);    /* RKO (03/12/26 18:58) — T9.12b-3 (A): D2 (sin SCON4_D2, nada) */
    banco_d7_resumen(f);    /* RKO (03/12/26 19:01) — T9.12b-3 (B): D7 (si el pase lo era) */
    ta_resumen(f);
    tj_resumen(f, pant);    /* RKO (08/12/26 11:35) — T9.15 (A): TJ (si el pase lo era) */          /* RKO (06/12/26 17:42) — T9.14 (A): TA (si el pase lo era) */
    if (pase_vv(actual)) banco_visor_resumen(f); /* RKO (10/12/26 08:08) — T9.16b (A): VV */
    {
        /* RKO (24/11/26 09:27) — T8.25 (A): la memoria (presupuesto de una aplicación en la Vita ≈ 365 MiB) */
        char txt[300];
#if defined(__vita__)
        SceKernelFreeMemorySizeInfo m = {.size = sizeof m};
        struct mallinfo mi = mallinfo();
        sceKernelGetFreeMemorySize(&m);
        snprintf(txt, sizeof txt, "memoria: libre de usuario %.1f MiB al empezar el pase y %.1f al acabar (cdram %.1f, phycont %.1f); montón de newlib "
                 "en uso %.1f MiB de %.1f tomados (reservados %u MiB)\n", mem_ini.size_user / 1048576.0, m.size_user / 1048576.0,
                 m.size_cdram / 1048576.0, m.size_phycont / 1048576.0, mi.uordblks / 1048576.0, mi.arena / 1048576.0, _newlib_heap_size_user >> 20);
#else
        struct rusage ru;
        getrusage(RUSAGE_SELF, &ru);
        snprintf(txt, sizeof txt, "memoria: máximo residente %.1f MiB (Linux)\n", ru.ru_maxrss / 1024.0);
#endif
        if (f) fputs(txt, f);
        pant("%s", txt);
    }
    if (actual->pase[0] == 'L' || pase_d7_ls(actual) || pase_vv_ls(actual)) { /* L, LS, LV; T9.12b-3 (B): + D7 con ls=1 (frente a ref/<nombre>.frames, sin sonido); T9.16b (A): + VV con ls=1 */
        Comparacion c;
        long n;
        snprintf(ruta, sizeof ruta, "%s.frames", base);
        /* RKO (24/11/26 09:28) — T8.25 (A): L = ref/<nombre>.frames (T5.80, sin sonido); LS y LV = ref/<nombre>.LS.frames / .LV.frames (build/ref_sonido,
         * build/ref_videos) */
        if (actual->pase[1] && actual->pase[0] == 'L') snprintf(ref, sizeof ref, "%s/ref/%s.%s.frames", plat_dir(), actual->nombre, actual->pase);
        else snprintf(ref, sizeof ref, "%s/ref/%s.frames", plat_dir(), actual->nombre);
        n = comparar(ruta, ref, &c);
        if (n < 0) {
            pant("lockstep: sin referencia (%s): tráete %s y compáralo en el PC\n", ref, ruta);
            if (f) fprintf(f, "lockstep: sin referencia en el aparato\n");
        } else {
            const char* v = c.d16 || c.d7 ? "DISTINTO" : (n == c.nref ? "IGUAL" : "IGUAL (más corto que la referencia)");
            char txt[900];
            snprintf(txt, sizeof txt,
                     "lockstep frente a %s: %s; %ld filas comparadas de %ld; columnas 1-6: %ld distintas (primer frame %u); "
                     "columna 7 (montón): %ld distintas (primer frame %u)",
                     ref, v, n, c.nref, c.d16, c.p16, c.d7, c.p7);
            pant("%s\n", txt);
            if (f) fprintf(f, "%s\n", txt);
        }
    }
    if (f) fclose(f);
    tras_pase();
}

/* RKO (24/11/26 09:28) — T8.25 (A): lo que viene tras un pase (antes al final de fin; ahora también tras los pases M y V): en la Vita, salir
 * (SCON4_BANCO_SALIR=1), encadenar con el siguiente o esperar a START; en Linux, nada */
static void tras_pase(void) {
#if defined(__vita__)
    {
        /* SCON4_BANCO_SALIR=1 (env.txt): salir sin esperar a START ni encadenar (pruebas automáticas en Vita3K) */
        const char* salir = getenv("SCON4_BANCO_SALIR");
        if (salir && !strcmp(salir, "1")) plat_salir(0);
    }
    if (cadena && indice + 1 < npases) {
        char n1[16];
        char* argv[] = {"-e", n1, "-c", NULL};
        pant("\nsiguiente pase en 5 s (pulsa O para parar la cadena)…\n");
        uint64_t t0 = plat_us();
        int parar = 0;
        while (plat_us() - t0 < 5000000u) {
            SceCtrlData c;
            sceCtrlPeekBufferPositive(0, &c, 1);
            if (c.buttons & SCE_CTRL_CIRCLE) parar = 1;
            sceKernelDelayThread(50 * 1000);
        }
        if (!parar) {
            snprintf(n1, sizeof n1, "%d", indice + 2);
            plat_relanzar(argv);
            pant("no se pudo relanzar: abre el banco otra vez y elige el pase %d\n", indice + 2);
        }
    }
    pant("\nSTART para salir\n");
    boton(SCE_CTRL_START);
    plat_salir(0);
#endif
}

/* ------------------------------------------------------------------------------------------------------------------- un pase -- */
static void run_game(void) {
    char fp[96];
    /* en el hilo del juego, tras gos_init y PPC_SET_NI(1): el FZ tiene que estar a 1 (lo hereda la corrutina) */
    fp_entorno(fp, sizeof fp);
    fprintf(stderr, "scon4-banco: entorno FP del hilo del juego: %s\n", fp);
    pant("hilo del juego: %s\n", fp);
    guest_main();
}

/* RKO (24/11/26 09:28) — T8.25 (A): las piezas de los pases M (banco_mezclador, B) y V (banco_video, C), por si el banco se enlaza sin ellas */
__attribute__((weak)) int banco_mezclador(const BancoCtx* ctx) {
    ctx->pant("este banco se compiló sin banco_mezclador.c (pase M)\n");
    return 2;
}
__attribute__((weak)) int banco_video(const BancoCtx* ctx) {
    ctx->pant("este banco se compiló sin banco_video.c (pase V)\n");
    return 2;
}
__attribute__((weak)) int banco_gx(const BancoCtx* ctx) { /* RKO (26/11/26 08:03) — T9.2 (A) */
    ctx->pant("este banco se compiló sin banco_gx.c (pase G)\n");
    return 2;
}
__attribute__((weak)) int banco_hilos(const BancoCtx* ctx) { /* RKO (03/12/26 07:30) — T9.12 (B): la autoprueba de hilos del trampolín (banco_hilos.c) */
    ctx->pant("este banco se compiló sin banco_hilos.c (pase H)\n");
    return 2;
}
/* RKO (04/12/26 18:15) — T9.13b-2a (A): los pases R (banco_gl.c, A) y S (banco_somb.c, B), solo en el banco con vitaGL (opción de CMake SCON4_BANCO_VITAGL) */
__attribute__((weak)) int banco_gl(const BancoCtx* ctx) {
    ctx->pant("este banco se compiló sin vitaGL (pase R: opción de CMake SCON4_BANCO_VITAGL)\n");
    return 2;
}
/* RKO (08/12/26 15:58) — T9.16a (A): el pase MN (banco_menu.c), solo en el banco con el menú (opción de CMake SCON4_BANCO_MENU) */
int banco_salir_pedido; /* RKO (08/12/26 16:05) — T9.16a (A): banco_ext.h */
__attribute__((weak)) int banco_menu(const BancoCtx* ctx) {
    ctx->pant("este banco se compiló sin el menú (pase MN: opción de CMake SCON4_BANCO_MENU)\n");
    return 3;
}
__attribute__((weak)) int banco_somb(const BancoCtx* ctx) {
    ctx->pant("este banco se compiló sin vitaGL o sin banco_somb.c (pase S: opción de CMake SCON4_BANCO_VITAGL)\n");
    return 2;
}
/* RKO (10/12/26 08:10) — T9.16b (A): el pase VV (banco_visor.c), solo en el banco con el visor (SCON4_BANCO_VISOR: en la Vita, con el menú) */
__attribute__((weak)) int banco_visor_preparar(const char* dir, const char* b, const char* arg, unsigned frames, void (*pt)(const char* fmt, ...)) {
    (void)dir, (void)b, (void)arg, (void)frames;
    pt("este banco se compiló sin el visor (pase VV: opción de CMake SCON4_BANCO_VISOR)\n");
    return 3;
}
__attribute__((weak)) int banco_visor_enganchar(void) { return 3; }
__attribute__((weak)) void banco_visor_resumen(FILE* f) { (void)f; }
/* RKO (03/12/26 18:58) — T9.12b-3 (A): D2 (banco_d2.c, solo con SCON4_D2=ON); sin él, nada */
__attribute__((weak)) void d2_preparar(const char* arg, const char* base, void (*pant)(const char* fmt, ...)) { (void)arg, (void)base, (void)pant; }
__attribute__((weak)) void d2_frame(uint32_t frame, int32_t escena) { (void)frame, (void)escena; }
__attribute__((weak)) void d2_resumen(FILE* f, void (*pant)(const char* fmt, ...)) { (void)f, (void)pant; }
/* RKO (03/12/26 19:01) — T9.12b-3 (B): D7 (banco_d7.c, solo con SCON4_BANCO_D7); sin él, el pase D7 dice que falta la pieza */
__attribute__((weak)) int banco_d7_preparar(const char* arg, const char* base, unsigned frames, void (*pant)(const char* fmt, ...)) {
    (void)arg, (void)base, (void)frames;
    pant("este banco se compiló sin banco_d7.c (pase D7: opción de CMake SCON4_BANCO_D7)\n");
    return 2;
}
__attribute__((weak)) void banco_d7_resumen(FILE* f) { (void)f; }
/* RKO (25/11/26 20:31) — T9.1 (A): la autoprueba SSO de B (banco_sso.c: tests/guest/sso_test.c con el compilador y las opciones de este banco) */
__attribute__((weak)) int banco_autoprueba_sso(char* msg, size_t len) {
    snprintf(msg, len, "este banco se compiló sin banco_sso.c");
    return 2;
}

static void despierta(void) {
#if defined(__vita__)
    sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DEFAULT);
#endif
}

/* RKO (24/11/26 09:28) — T8.25 (A): un pase M o V: la pieza con su BancoCtx (banco_ext.h), su .log (stderr) y una línea de resumen; luego lo de siempre */
static int ejecutar_pieza(const Pase* p) {
    char ruta[600], iso[600], txt[400];
    BancoCtx ctx;
    uint64_t t0;
    int r;
    FILE* f;

    for (const char* const* e = (const char* const[]){".resumen.txt", ".log", ".mhz.txt", ".gx.tsv", ".gx.txt", ".gl.tsv", ".gl.txt", ".tarjeta.txt", ".traza.tsv", NULL}; *e; e++) { /* T9.1 (A): + .mhz.txt; T9.2 (A): + .gx.* */
        snprintf(ruta, sizeof ruta, "%s%s", base, *e);
        remove(ruta);
    }
    snprintf(iso, sizeof iso, "%s/%s.iso", plat_dir(), p->iso);
    pant("\x1b[2J\x1b[1;1HSCON4 banco (T8.25) — pase %d/%d: %s %s, %u, arg «%s»%s\n", indice + 1, npases, p->nombre, p->pase, p->frames, p->arg,
         cadena ? " (cadena)" : "");
    pant("ISO %s\nresultados %s.*\nCPU %d MHz, opciones «%s»\n", iso, base, plat_cpu_mhz(0), SCON4_BANCO_OPCIONES);
    snprintf(ruta, sizeof ruta, "%s.log", base);
#if defined(__vita__)
    freopen(ruta, "w", stderr);
#else
    if (!freopen(ruta, "w", stderr)) return 1;
#endif
    setvbuf(stderr, NULL, _IOLBF, 0);
    fprintf(stderr, "scon4-banco: %s pase %s variante %s, opciones «%s», CPU %d MHz, arg «%s»\n", p->nombre, p->pase, SCON4_BANCO_VARIANTE,
            SCON4_BANCO_OPCIONES, plat_cpu_mhz(0), p->arg);
#if defined(__vita__)
    mem_ini.size = sizeof mem_ini;
    sceKernelGetFreeMemorySize(&mem_ini);
#endif
    ctx = (BancoCtx){.dir = plat_dir(), .iso = iso, .nombre = p->nombre, .base = base, .frames = p->frames, .arg = p->arg, .pant = pant,
                     .despierta = despierta};
    t0 = plat_us();
    r = !strcmp(p->pase, "M") ? banco_mezclador(&ctx) : !strcmp(p->pase, "MHZ") ? banco_mhz(&ctx) : !strcmp(p->pase, "G") ? banco_gx(&ctx)
        : !strcmp(p->pase, "H") ? banco_hilos(&ctx) : !strcmp(p->pase, "R") ? banco_gl(&ctx) : !strcmp(p->pase, "S") ? banco_somb(&ctx)
        : !strcmp(p->pase, "TJ") ? banco_tarj(&ctx) /* RKO (08/12/26 11:35) — T9.15 (A): TJ bucle/comprobar */
        : !strcmp(p->pase, "MN") ? banco_menu(&ctx) /* RKO (08/12/26 15:58) — T9.16a (A): el menú de la Vita (banco_menu.c) */
        : banco_video(&ctx); /* T9.1 (A): + MHZ; T9.2 (A): + G; RKO (03/12/26 07:30) — T9.12 (B): + H; RKO (04/12/26 18:15) — T9.13b-2a (A): + R y S */
    {
        double s = (double)(plat_us() - t0) / 1e6;
#if defined(__vita__)
        SceKernelFreeMemorySizeInfo m = {.size = sizeof m};
        struct mallinfo mi = mallinfo();
        sceKernelGetFreeMemorySize(&m);
        snprintf(txt, sizeof txt, "%s %s: %d (%s), %.1f s; memoria libre de usuario %.1f → %.1f MiB, montón de newlib en uso %.1f MiB\n", p->nombre,
                 p->pase, r, r == 0 ? "bien" : r == 1 ? "DISTINTO de la referencia" : "no se pudo", s, mem_ini.size_user / 1048576.0,
                 m.size_user / 1048576.0, mi.uordblks / 1048576.0);
#else
        struct rusage ru;
        getrusage(RUSAGE_SELF, &ru);
        snprintf(txt, sizeof txt, "%s %s: %d (%s), %.1f s; máximo residente %.1f MiB\n", p->nombre, p->pase, r,
                 r == 0 ? "bien" : r == 1 ? "DISTINTO de la referencia" : "no se pudo", s, ru.ru_maxrss / 1024.0);
#endif
    }
    pant("%s", txt);
    fputs(txt, stderr);
    snprintf(ruta, sizeof ruta, "%s.resumen.txt", base);
    if ((f = fopen(ruta, "w")) != NULL) {
        fprintf(f, "# RKO — scon4-banco (T8.25): %s pase %s, %u, arg «%s»; variante %s, opciones «%s», gcc %s\n%s", p->nombre, p->pase, p->frames,
                p->arg, SCON4_BANCO_VARIANTE, SCON4_BANCO_OPCIONES, __VERSION__, txt);
        fclose(f);
    }
    fflush(NULL);
#if defined(__vita__)
    if (banco_salir_pedido) { /* RKO (08/12/26 16:05) — T9.16a (A): «Salir del port» del menú (pase MN): con el resumen ya escrito, sin esperar a START ni encadenar */
        pant("salida pedida por el pase (plat_salir)\n");
        plat_salir(0);
    }
#endif
    tras_pase();
    return r;
}

static int ejecutar(int i) {
    char ruta[600], iso[600];
    const Pase* p = &pases[i];

    actual = p;
    indice = i;
    objetivo = p->frames;
    snprintf(ruta, sizeof ruta, "%s/res", plat_dir());
    plat_mkdir(ruta);
    {
        /* RKO (25/11/26 20:52) — T9.1 (A): en P/PS, las opciones van en el nombre de los resultados («P pmu=2 fino=0» → <nombre>.P-pmu2-fino0.<variante>):
         * los pases P de un mismo escenario con opciones distintas no se pisan */
        char etq[48] = "";
        size_t k = 0;
        for (const char* a = p->arg; (pase_zonas(p) || !strcmp(p->pase, "G") || !strcmp(p->pase, "R") || !strcmp(p->pase, "S") || pase_ta(p) || !strcmp(p->pase, "MN")) && *a && k + 2 < sizeof etq;) { /* T9.16a (A): + MN */ /* T9.2 (A): + G; T9.14 (A): + TA */
            while (*a == ' ' || *a == '\t') a++;
            if (!*a) break;
            etq[k++] = '-';
            for (; *a && *a != ' ' && *a != '\t' && k + 1 < sizeof etq; a++)
                if (*a != '=') etq[k++] = *a;
            etq[k] = 0;
        }
        {
            /* RKO (08/12/26 11:35) — T9.15 (A): TJ, con todas sus opciones en el nombre (hasta 120 caracteres): dos líneas TJ que solo difieren en una
             * opción (p. ej. «n=2» para repetir un bucle tras un corte) no se pisan */
            char etq_tj[128] = "";
            if (!strcmp(p->pase, "TJ")) tj_etiqueta(p->nombre, p->arg, etq_tj, sizeof etq_tj);
            if (pase_vv(p)) vv_etiqueta(p->arg, etq_tj, sizeof etq_tj); /* RKO (10/12/26 08:08) — T9.16b (A): VV, como TJ (todas sus opciones) */
            snprintf(base, sizeof base, "%s/res/%s.%s%s.%s", plat_dir(), p->nombre, p->pase, etq_tj[0] ? etq_tj : etq, SCON4_BANCO_VARIANTE);
        }
    }
    if (pase_pieza(p)) return ejecutar_pieza(p); /* RKO (24/11/26 09:28) — T8.25 (A): M y V no corren el juego */
    /* fuera los resultados de un pase anterior antes de escribir: Vita3K no trunca con fopen(«w») (quedaba la cola del fichero viejo) */
    {
        static const char* const ext[] = {".frames", ".tiempos.tsv", ".resumen.txt", ".log", ".unimpl.tsv", ".zonas.tsv", ".tarjeta.txt", ".traza.tsv"}; /* T9.15 (A): + .tarjeta.txt y .traza.tsv */ /* T9.1 (A): + .zonas.tsv */
        for (unsigned k = 0; k < sizeof ext / sizeof ext[0]; k++) {
            snprintf(ruta, sizeof ruta, "%s%s", base, ext[k]);
            remove(ruta);
        }
    }
    /* el entorno del pase (lo de env.txt queda salvo esto): como tools/verify/lockstep.sh, variante sin0 */
    snprintf(ruta, sizeof ruta, "%s/esc/%s.tsv", plat_dir(), p->nombre);
    setenv("SCON4_PAD_REPLAY", ruta, 1);
    snprintf(ruta, sizeof ruta, "%u", p->frames);
    setenv("SCON4_MAX_FRAMES", ruta, 1);
    if (!getenv("SCON4_UNIMPL")) setenv("SCON4_UNIMPL", "tolerant", 1);
    if (!getenv("SCON4_UNIMPL_MAX_CALLS")) setenv("SCON4_UNIMPL_MAX_CALLS", "100000000", 1);
    snprintf(ruta, sizeof ruta, "%s.unimpl.tsv", base);
    setenv("SCON4_UNIMPL_REPORT", ruta, 1);
    if (p->pase[0] == 'L' || pase_d7_ls(p) || !strcmp(p->pase, "TJ") || pase_vv_ls(p)) { /* T9.12b-3 (B): + D7 con ls=1; RKO (08/12/26 11:35) — T9.15 (A): + TJ (heap=N); T9.16b (A): + VV con ls=1 (heap 1) */
        snprintf(ruta, sizeof ruta, "%s.frames", base);
        setenv("SCON4_PAD_LOG", ruta, 1);
        snprintf(ruta, sizeof ruta, "%u", !strcmp(p->pase, "TJ") ? tj_heap(p->arg) : p->heap);
        setenv("SCON4_PAD_HEAP", ruta, 1);
    } else {
        unsetenv("SCON4_PAD_LOG");
    }
    /* RKO (24/11/26 09:28) — T8.25 (A): el sonido y los vídeos los decide el pase (no env.txt), como tools/verify/lockstep.sh --sonido / --videos: S =
     * SCON4_SONIDO=1; V = además SCON4_VIDEOS=1 y SCON4_SEED=0x12345678 (y, en LV, SCON4_PAD_VIDEO=1: la columna del vídeo de la referencia) */
    con_sonido = pase_sonido(p) || (!strcmp(p->pase, "TJ") && tj_sonido(p->arg)); /* RKO (08/12/26 12:56) — T9.15 (B): + TJ con sonido=1 */
    if (con_sonido) setenv("SCON4_SONIDO", "1", 1);
    else unsetenv("SCON4_SONIDO");
    if (pase_videos(p)) {
        setenv("SCON4_VIDEOS", "1", 1);
        setenv("SCON4_SEED", "0x12345678", 1);
        if (p->pase[0] == 'L') setenv("SCON4_PAD_VIDEO", "1", 1);
        else unsetenv("SCON4_PAD_VIDEO");
    } else {
        unsetenv("SCON4_VIDEOS");
        unsetenv("SCON4_PAD_VIDEO");
    }
    snprintf(iso, sizeof iso, "%s/%s.iso", plat_dir(), p->iso);
    snprintf(ruta, sizeof ruta, "%s.tiempos.tsv", base);
    ftiempos = fopen(ruta, "w");
    if (ftiempos) {
        static char buf[64 * 1024];
        setvbuf(ftiempos, buf, _IOFBF, sizeof buf);
        fprintf(ftiempos, "# RKO — scon4-banco (T7.12b) %s pase %s: frame\tescena\tus (tiempo de simulación del frame lógico)%s\n", p->nombre,
                p->pase, con_sonido ? "\ttic_us (µs de pared dentro de los tics de MusyX, T8.25)\ttics\tvoces (activas de la DSP)" : "");
    }
    capmu = p->frames + 16;
    mu = malloc(capmu * sizeof *mu);
    if (!mu) capmu = 0; /* RKO (07/11/26 15:24) — T7.12b (R): sin memoria, sin muestras (antes escribía en NULL); el .tiempos.tsv sigue */
    pant("\x1b[2J\x1b[1;1HSCON4 banco (T7.12b) — pase %d/%d: %s %s, %u frames%s\n", i + 1, npases, p->nombre, p->pase, p->frames,
         cadena ? " (cadena)" : "");
    pant("ISO %s\ntabla %s\nresultados %s.*\nCPU %d MHz, opciones «%s»\n", iso, getenv("SCON4_PAD_REPLAY"), base, plat_cpu_mhz(0),
         SCON4_BANCO_OPCIONES);
    /* stdout y stderr del juego (PAD-ESCENA, UNIMPL…) a un fichero: en la Vita no hay terminal */
    snprintf(ruta, sizeof ruta, "%s.log", base);
#if defined(__vita__)
    freopen(ruta, "w", stderr);
    freopen(ruta, "a", stdout);
#else
    if (!freopen(ruta, "w", stderr)) return 1;
#endif
    setvbuf(stderr, NULL, _IOLBF, 0);
    {
        char fp[96];
        fprintf(stderr, "scon4-banco: %s pase %s variante %s, opciones «%s», CPU %d MHz; entorno FP al arrancar: %s\n", p->nombre, p->pase,
                SCON4_BANCO_VARIANTE, SCON4_BANCO_OPCIONES, plat_cpu_mhz(0), fp_entorno(fp, sizeof fp));
    }
    fprintf(stderr, "scon4-banco: %s\n", pilas_msg); /* T7.12b (A) */
    fprintf(stderr, "scon4-banco: %s\n", host_msg);  /* RKO (08/12/26 11:27) — T9.15 (A) */
    {
        /* RKO (25/11/26 21:05) — T9.1 (A): la autoprueba de libperf (kernel / suprx / PMUSERENR / PMU accesible), en el hilo del juego */
        char msg[320];
        zonas_libperf(msg, sizeof msg);
        fprintf(stderr, "scon4-banco: %s\n", msg);
        pant("%s\n", msg);
    }
    {
        /* RKO (07/11/26 16:34) — T7.12b (A): autoprueba de REUBICACIÓN. La Vita real carga el módulo en otra dirección que la de enlace;
         * las variables del DOL tienen que moverse con __gmem_ram (gen/dolsyms.S, relativas a su sección). Si alguna saliera
         * absoluta, aquí se ve y se para limpio en vez de caer luego leyendo basura. */
        char msg[256];
        int r = reubicacion_autotest(msg, sizeof msg);
        fprintf(stderr, "scon4-banco: %s → %s\n", msg, r ? "FALLO" : "OK");
        pant("%s → %s\n", msg, r ? "FALLO" : "OK");
        fflush(stderr);
        if (r) {
            pant("variables del DOL sin reubicar: el banco no sigue (START sale)\n");
            return 3;
        }
    }
    {
        /* la fma soft de ppcfp.h en este procesador (B): 4 M de casos, 1-3 s en el A9; MAL = la Vita no daría la simulación de PC.
         * Antes de arrancar el juego: deja NI como estaba (0) y no toca la RAM de consola. */
        char msg[256];
        uint64_t t0 = plat_us();
        int r = ppcfp_fma_autotest(msg, sizeof msg);
        fprintf(stderr, "scon4-banco: %s → %s (%.2f s)\n", msg, r ? "FALLO" : "OK", (double)(plat_us() - t0) / 1e6);
        pant("%s → %s\n", msg, r ? "FALLO" : "OK");
    }
    {
        /* RKO (25/11/26 20:31) — T9.1 (A): la autoprueba SSO (B): el código big-endian con scalar_storage_order de este compilador, en este procesador */
        char msg[256];
        int r = banco_autoprueba_sso(msg, sizeof msg);
        fprintf(stderr, "scon4-banco: autoprueba SSO: %s → %s\n", msg, r ? "FALLO" : "OK");
        pant("autoprueba SSO: %s → %s\n", msg, r ? "FALLO" : "OK");
    }
    {
        char txt[200];
        fprintf(stderr, "scon4-banco: %s\n", plat_pila_hilo_txt(txt, sizeof txt)); /* RKO (07/11/26 16:11) — T7.12b (C) */
        pant("%s\nautoprueba de corrutinas (con llamadas al sistema desde una corrutina)...\n", txt);
        fflush(stderr);
    }
    {
        char msg[384];
        int r = coro_autotest(msg, sizeof msg);
        fprintf(stderr, "scon4-banco: %s → %s\n", msg, r ? "FALLO" : "OK");
        pant("%s → %s\n", msg, r ? "FALLO" : "OK");
    }
    fp_preparar();
    {
        char msg[256];
        int r = fp_autotest(msg, sizeof msg);
        fprintf(stderr, "scon4-banco: %s → %s\n", msg, r ? "DISTINTO DE GEKKO" : "como Gekko");
        pant("%s → %s\n", msg, r ? "DISTINTO DE GEKKO" : "como Gekko");
    }
    {
        char fp[96];
        fprintf(stderr, "scon4-banco: entorno FP tras fp_preparar (SCON4_VITA_DN / SCON4_BANCO_X86_DAZ): %s\n", fp_entorno(fp, sizeof fp));
        pant("antes del juego: %s\n", fp);
    }
    /* RKO (10/12/26 08:10) — T9.16b (A): VV (banco_visor.c): la FIFO en modo búfer (antes de gxfifo_entorno, como ventana_preparar_fifo) y, después, su
     * diagnóstico de cada copia, el gancho del frame lógico y, en la Vita, vitaGL y el menú */
    if (pase_vv(p) && banco_visor_preparar(plat_dir(), base, p->arg, p->frames, pant) != 0) return 2;
    if (gxfifo_entorno() != 0) return 2; /* SCON4_GXFIFO (por defecto, descartar), como scon4-core */
    if (pase_vv(p) && banco_visor_enganchar() != 0) return 2; /* T9.16b (A) */
    /* RKO (24/11/26 09:28) — T8.25 (A): el interruptor del sonido y el de los vídeos, antes de gos_init (como scon4-core sin ventana); con sonido, el gancho
     * del tic de MusyX (solo mide tiempo de pared) */
    if (gos_sonido_entorno() != 0 || gos_videos_entorno() != 0) return 2;
    if (gos_videos() && !gos_sonido()) return 2;
    fprintf(stderr, "scon4-banco: sonido %s, vídeos %s\n", gos_sonido() ? "ENCENDIDO" : "apagado", gos_videos() ? "ENCENDIDOS" : "apagados");
    pant("sonido %s, vídeos %s\n", gos_sonido() ? "ENCENDIDO" : "apagado", gos_videos() ? "ENCENDIDOS" : "apagados");
    if (con_sonido) {
        captic_v = (size_t)p->frames * 4 + 64; /* ≈ 3,3 tics por frame de 59,94 Hz */
        tic_v = malloc(captic_v * sizeof *tic_v);
        if (!tic_v) captic_v = 0;
        gos_musyx_tic_gancho = banco_tic;
    }
    {
        /* RKO (25/11/26 20:31) — T9.1 (A): las zonas (P/PS, o cualquier pase de juego con SCON4_BANCO_ZONAS=1: la prueba de que no cambian nada) */
        const char* ez = getenv("SCON4_BANCO_ZONAS");
        if ((pase_zonas(p) || (ez && !strcmp(ez, "1"))) && zonas_preparar(p->arg, base, p->frames, con_sonido, pant) != 0) return 2;
    }
    d2_preparar(p->arg, base, pant); /* RKO (03/12/26 18:58) — T9.12b-3 (A): D2 (la marca, «d2=0|1» en P/PS; sin SCON4_D2, nada) */
    if (!strcmp(p->pase, "D7") && banco_d7_preparar(p->arg, base, p->frames, pant) != 0) return 2; /* RKO (03/12/26 19:01) — T9.12b-3 (B): D7 */
#if defined(__vita__)
    mem_ini.size = sizeof mem_ini;
    sceKernelGetFreeMemorySize(&mem_ini);
#endif
    on_exit(fin, NULL);
    /* RKO (08/12/26 11:35) — T9.15 (A): TJ (guardar/cargar): la tarjeta gci: de tarjeta_prueba/<carpeta>, después de on_exit(fin) (su atexit, el volcado de
     * lo pendiente, corre antes que fin) y antes de gos_init (que pone el dispositivo) */
    if (!strcmp(p->pase, "TJ") && tj_preparar(p->nombre, p->arg, base, pant) != 0) return 2;
    gos_visor_frame = banco_frame;
    if (gmem_init() != 0) {
        pant("gmem_init falló\n");
        return 1;
    }
    {
        char msg[256];
        int r = sp_autotest(msg, sizeof msg); /* RKO (07/11/26 17:20) — T7.12b (A) */
        fprintf(stderr, "scon4-banco: %s → %s\n", msg, r ? "FALLO" : "OK");
        pant("%s → %s\n", msg, r ? "FALLO" : "OK");
        fflush(stderr);
        if (r) {
            pant("las corrutinas no corren en la pila del hilo: el banco no sigue\n");
            return 3;
        }
    }
    BootState bs;
    if (boot_from_iso(iso, &bs) != 0 || gos_dvd_mount(iso) != 0) {
        pant("no se puede arrancar %s\n", iso);
        return 1;
    }
    if (pase_ta(p) && ta_abrir(p, iso) != 0) return 2; /* RKO (06/12/26 17:42) — T9.14 (A): el mezclador vivo (antes de gos_init, como scon4-core) */
    pant("arrancando…\n");
    t_inicio = plat_us();
    PPC_SET_NI(1); /* OSInit activa el modo no IEEE (ADR 004) */
    gos_init(DV_ADDR_DefaultThread_80244BD0);
    gos_set_busy_ticks(1024);
    {
        char fp[96];
        fprintf(stderr, "scon4-banco: entorno FP tras gos_init: %s\n", fp_entorno(fp, sizeof fp));
    }
    gos_run_main(run_game);
    printf("scon4-banco: main terminó\n");
    return 0;
}

/* ---------------------------------------------------------------------------------------------------------------------- main -- */
static int banco_main(int argc, char** argv) {
    int e = -1, a = 1, malas, nenv, mhz;
    char ruta[600];
    static char fp0[96];
    const char* emhz;
    /* RKO (07/11/26 16:11) — T7.12b (C): lo primero, en el hilo principal: los límites de su pila para el trampolín de las llamadas al sistema
     * (trampolin.S; en la Vita real el kernel mata la aplicación si llegan desde la pila de una corrutina). En Linux no hace nada. */
    int pila_ok = plat_pila_hilo_init();

    pant_init();
    {
        /* RKO (07/11/26 17:20) — T7.12b (A): las pilas de las corrutinas del juego, en la parte baja de la pila de ESTE hilo (plat_hilo_juego) */
        char msg[200];
        void *pilas, *zona;
        unsigned zona_n;
        int r = plat_pilas_juego(&pilas, &zona, &zona_n, msg, sizeof msg);
        if (r == 0 && pilas) r = gmem_fijar_pilas(pilas);
#if defined(__vita__)
        if (r == 0 && zona) coro_fijar_zona_host(zona, zona_n);
#endif
        pant("%s%s (pila del hilo del juego: %u MiB)\n", msg, r ? " → FALLO: sin sitio" : "", hilo_pila_bytes >> 20);
        snprintf(pilas_msg, sizeof pilas_msg, "%s%s (pila del hilo del juego: %u MiB)", msg, r ? " → FALLO: sin sitio" : "", hilo_pila_bytes >> 20);
        /* RKO (08/12/26 11:27) — T9.15 (A): la pila del host de gos_host_call, AL ARRANCAR (de la zona del host en la Vita): si no cabe, el banco no
         * sigue (antes se pedía en la primera gos_host_call y abortaba a mitad: el cuelgue del pase TA de T9.14) */
        if (r == 0) {
            r = gos_host_preparar(host_msg, sizeof host_msg);
            pant("%s%s\n", host_msg, r ? " → FALLO" : "");
        }
        if (r != 0) {
            pant("el banco no puede seguir: START sale\n");
#if defined(__vita__)
            boton(SCE_CTRL_START);
            plat_salir(0);
#endif
            return 3;
        }
    }
#if !defined(__vita__)
    if (argc >= 2 && argv[1][0] != '-') plat_set_dir(argv[a++]);
#endif
    for (; a < argc; a++) {
        if (!strcmp(argv[a], "-e") && a + 1 < argc) e = atoi(argv[++a]) - 1;
        else if (!strcmp(argv[a], "-c")) cadena = 1;
    }
    snprintf(ruta, sizeof ruta, "%s/env.txt", plat_dir());
    nenv = plat_entorno_cargar(ruta, &malas);
    emhz = getenv("SCON4_VITA_MHZ"); /* reloj de la CPU (444 por defecto: lo que pediría el juego; 333 = el de serie) */
    mhz = plat_cpu_mhz(emhz && *emhz ? atoi(emhz) : 444);
    pant("\x1b[2J\x1b[1;1HSCON4 banco (T7.12b) — simulación sin imagen\n");
    pant("datos %s; env.txt: %d variables%s; CPU %d MHz; opciones «%s» (%s)\n", plat_dir(), nenv, malas ? " (con líneas malas)" : "",
         mhz, SCON4_BANCO_OPCIONES, SCON4_BANCO_VARIANTE);
    pant("al arrancar: %s\n", fp_entorno(fp0, sizeof fp0));
    if (pila_ok != 0) pant("OJO: no se pudo leer la pila del hilo: sin trampolín, la Vita real matará el banco en la primera llamada al sistema\n");
    if (leer_escenarios() <= 0) {
        pant("no hay pases en %s/escenarios.txt\n", plat_dir());
#if defined(__vita__)
        pant("START para salir\n");
        boton(SCE_CTRL_START);
        plat_salir(0);
#endif
        return 2;
    }
    if (e >= 0 && e < npases) return ejecutar(e);
#if defined(__vita__)
    {
        int sel = 0;
        for (;;) {
            pant("\x1b[4;1Harriba/abajo elige, X ejecuta, TRIÁNGULO ejecuta desde aquí hasta el final (en cadena), START sale\n\n");
            for (int i = 0; i < npases; i++)
                pant("%s %2d. %-24s %s %6u  %-2s %s %s\x1b[K\n", i == sel ? ">" : " ", i + 1, pases[i].nombre, pases[i].iso, pases[i].frames,
                     pases[i].pase, /* T8.25 (A): T/L/TS/LS/TV/LV/M/V */
                     /* T9.1 (A): + P (zonas) y MHZ */
                     !strcmp(pases[i].pase, "MHZ") ? "mhz" : !strcmp(pases[i].pase, "H") ? "hilos" /* T9.12 (B) */
                     : pase_pieza(&pases[i]) ? (pases[i].pase[0] == 'M' ? "mezclador" : "video")
                     : pases[i].pase[0] == 'T' ? "tiempo" : pases[i].pase[0] == 'P' ? "zonas" : !strcmp(pases[i].pase, "D7") ? "d7" /* T9.12b-3 (B) */ : "lockstep",
                     pase_pieza(&pases[i]) || pase_zonas(&pases[i]) ? pases[i].arg : pases[i].pase[1] == 'S' ? "con sonido" : pases[i].pase[1] == 'V' ? "con videos" : "");
            unsigned b = boton(SCE_CTRL_UP | SCE_CTRL_DOWN | SCE_CTRL_CROSS | SCE_CTRL_TRIANGLE | SCE_CTRL_START);
            if (b == SCE_CTRL_UP) sel = (sel + npases - 1) % npases;
            else if (b == SCE_CTRL_DOWN) sel = (sel + 1) % npases;
            else if (b == SCE_CTRL_START) plat_salir(0);
            else {
                cadena = b == SCE_CTRL_TRIANGLE;
                return ejecutar(sel);
            }
        }
    }
#else
    fprintf(stderr, "uso: scon4-banco DIR -e N   (N de 1 a %d, los pases de DIR/escenarios.txt)\n", npases);
    return 2;
#endif
}

/* RKO (07/11/26 17:20) — T7.12b (A): el banco entero corre en un hilo con pila grande (plataforma.c: plat_hilo_juego), para que las pilas de las
 * corrutinas del juego estén DENTRO de la pila registrada del hilo (el kernel de la Vita lo comprueba también en las entradas
 * asíncronas). En Linux, directo. */
int main(int argc, char** argv) {
    /* RKO (25/11/26 21:05) — T9.1 (A): libperf en caliente (.skprx de ux0:data/scon4 y app0:libperf.suprx), aquí, en el hilo principal y ANTES de crear el
     * hilo del juego (hereda la PMU abierta); se descarga en plat_salir/plat_relanzar o al volver (abajo). Sin SCON4_LIBPERF no hace nada. */
    zonas_libperf_cargar();
    int r = plat_hilo_juego(banco_main, argc, argv, &hilo_pila_bytes);
    zonas_libperf_descargar();
#if defined(__vita__)
    if (r < 0 && hilo_pila_bytes == 0) {
        pant_init();
        pant("no se pudo crear el hilo del juego con pila de 9-12 MiB (0x%08X): START sale\n", (unsigned)r);
        boton(SCE_CTRL_START);
        plat_salir(0);
    }
#endif
    return r;
}
