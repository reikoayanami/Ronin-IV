/* RKO (05/11/26 14:45) — T7.13 (A): hsdview, el lado del juego (contrato en hsdv.h; docs/f7/imagen.md §4.2, ADR 006).
 *
 * hsdv_ejecutar arranca como scon4-core (port/src/core/scon4_core.c): la RAM de consola (gmem), el DOL y el FST desde la ISO
 * (boot_from_iso), el DVD del port sobre la ISO, el modo NI y el SO del port con el DefaultThread del DOL, y corre en el hilo
 * principal del juego (gos_run_main) un `main` propio: la inicialización de main y la escena de hsdview (hsdv_juego.c) y, en
 * cada frame, el cuerpo del bucle de GAME_Main. La versión (G4NJDA o SG4JDA) sale del DOL, como en scon4-core.
 *
 * La FIFO de GX del port va en modo búfer (include/guest/gxfifo.h) desde ANTES de arrancar, con el límite de frame en la copia al
 * XFB (os/gxfifo_entorno.h, T7.10: GXCopyDisp llama a gxfifo_copia_xfb al terminar). hsdview es un diagnóstico más de gxfifo
 * (gxfifo_diag_anadir), así que ve los bytes de cada frame ANTES de que se vacíe el búfer. En ese punto, dentro de GXCopyDisp y en
 * la corrutina del juego:
 *   1. si se pidió volcado_dff, el frame va al escritor de .dff de T7.10 (port/src/gfx/dff_escritor.h) como en gxdff.c: todos
 *      desde el arranque (el escritor lleva su propio gxdec y la TMEM sombra) y con el corte exacto de Dolphin (la cola de
 *      GXCopyDisp, los BP de detrás del BP 0x52, abre el frame siguiente). A diferencia de gxdff.c, que graba un tramo a mitad de
 *      partida, aquí se graba también lo de antes de la primera copia («inicio», el HsdvFrame n = 0, con toda la inicialización
 *      de GX): el .dff es la sesión entera desde el registro a cero, y el frame k del .dff es el HsdvFrame n = k;
 *   2. el host recibe el HsdvFrame EN LA PILA DEL HOST (hsdv_pila.c: gos_host_call desde T7.14) y deja en una HsdvOrden del
 *      host lo que quiere para el frame siguiente. El HsdvFrame lleva los bytes tal cual (con la cola: el «frame bytes hash» de
 *      SCON4_GXFIFO_LOG con el límite de copia) y la vista de MEM1 desde GMEM_BASE.
 * El bucle lee esa orden SOLO al principio de cada frame (antes de cargar, animar, mover la cámara y dibujar), de modo que con las
 * mismas órdenes la FIFO de cada frame es la misma con ventana y sin ella: nada del host escribe en la RAM de consola ni en el
 * tiempo virtual (el host corre en su pila, con su memoria, y el reloj del SO del port no lo ve).
 *
 * Números: HsdvFrame.n cuenta las llamadas al host desde el arranque (0 = todo lo anterior a la primera copia, incluida). Las
 * primeras son de la propia inicialización de main: fn_8000CF20 (m_boot.c) tiene sus bucles de frame (avisos, tarjeta de memoria,
 * la pantalla de carga «読み込み中»): 73 copias en las dos ISO, con modelo = -1 y la orden aún sin aplicar. El modelo pedido sale
 * en el frame siguiente (73), que aún lleva encima el último frame del fundido del arranque; desde el 75 el reposo es estable.
 * modelo/animacion/anim_frame son lo que el bucle ha puesto antes de dibujar ese frame; -1 si nada.
 *
 * C99 y nada del host salvo stdio/stdlib (ADR 005); la pila del host es gos_host_call (os/gos_host.h, desde T7.14; portable). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "dff_escritor.h"
#include "dolvars.h" /* DV_ADDR_DefaultThread_80244BD0 */
#include "guest/gmem.h"
#include "guest/gxfifo.h"
#include "gxdec.h" /* T9.3 (R): gxdec_expansor */
#include "guest/ppcfp.h"
#include "guestmem.h"
#include "hsdv_interno.h"
#include "os/gos.h"
#include "os/gxfifo_entorno.h"

#define HSDV_MEM1 0x01800000u

/* ---- el catálogo (decisión del usuario, build/t713/REGLAS.md). Las rutas, del FST de cada ISO (build/t713/a/fst.py): ----
 *  fpack/chr/nar0000.fpk: chr/nar/0000.dat + .jcv (G4NJDA); SCON4 añade 0000.mot y 0000.seq. Igual de tamaño en las dos.
 *  fpack/chr/ita0000.fpk: en SG4JDA 316 KB (0000.dat de 264 KB, con .mot y .seq): el Itachi que cambió el mod; en G4NJDA, 167 KB.
 *  fpack/stg/0010000.fpk: stg/001/0000.dat (706 KB), el escenario 1, en las dos.
 *  …3000.fpk de cada personaje: SOLO sonido (3000.poo/.pro/.sam/.sdi, MusyX), ningún .dat. Los modelos de las técnicas van en
 *  …1000.fpk (con los efectos y los .mot en G4NJDA); identificados mirándolos en hsdview: chr/nar/1102.dat es el Oiroke no Jutsu
 *  (Naruto convertido en chica entre nubes) y chr/nar/1004.dat un remolino de chakra azul (efecto de técnica); chr/ita/1900.dat, en
 *  cambio, es una carta de prueba de mezclas del TEV (color × alfa: AlphaMask, Blend, Modulate, Replace, pass, add, Sub) que
 *  se quedó en el disco: útil para comparar materiales con Dolphin.
 *  El .dat de Naruto y el de Itachi son idénticos en las dos ISO (mismo FNV-1a descomprimido); SCON4 cambia sus .mot y .seq
 *  (movimientos y guion), así que las animaciones de «Itachi (SCON4)» no son las de GNT4. */
static const HsdvModelo catalogo[] = {
    {"Naruto (GNT4)", "fpack/chr/nar0000.fpk", "chr/nar/0000.dat", 0, 1},
    {"Naruto (SCON4)", "fpack/chr/nar0000.fpk", "chr/nar/0000.dat", 0, 2},
    {"Itachi (SCON4)", "fpack/chr/ita0000.fpk", "chr/ita/0000.dat", 0, 2},
    {"Itachi (GNT4)", "fpack/chr/ita0000.fpk", "chr/ita/0000.dat", 0, 1},
    {"Escenario 001", "fpack/stg/0010000.fpk", "stg/001/0000.dat", 0, 0},
    {"Naruto: Oiroke no Jutsu", "fpack/chr/nar1000.fpk", "chr/nar/1102.dat", 0, 0},
    {"Naruto: remolino de chakra", "fpack/chr/nar1000.fpk", "chr/nar/1004.dat", 0, 0},
    {"Carta de prueba del TEV", "fpack/chr/ita1000.fpk", "chr/ita/1900.dat", 0, 0},
};
#define HSDV_NCAT ((int)(sizeof catalogo / sizeof catalogo[0]))

int hsdv_num_modelos(void) { return HSDV_NCAT; }
const HsdvModelo* hsdv_modelo(int i) { return i >= 0 && i < HSDV_NCAT ? &catalogo[i] : NULL; }

/* ---- estado del motor (memoria del host; nada de esto está en la RAM de consola) ---- */
static struct {
    HsdvHost host;
    void* usuario;
    HsdvOrden orden;        /* la última que ha devuelto el host; el bucle la lee al principio de cada frame */
    uint32_t n;             /* llamadas al host */
    int cargado;            /* índice del catálogo pedido la última vez (-1: ninguno) */
    int dib_modelo, dib_anim, num_anim;
    float anim_frame, anim_fin;
    const char* error;
    char error_txt[256];
    /* .dff */
    DffEscritor* dff;
    const char* dff_ruta;
    uint8_t* junto;
    uint32_t junto_cap;
    uint8_t cola_ant[16];
    uint32_t n_cola_ant;
    uint32_t dff_err_gxdec;
    int dff_fallo;
} E;

typedef struct Llamada {
    const HsdvFrame* f;
    HsdvOrden o;
} Llamada;

static void en_el_host(void* a) {
    Llamada* l = (Llamada*)a;

    E.host(l->f, &l->o, E.usuario);
}

/* el .dff, como volcado() de port/src/core/gxdff.c */
static void volcar_dff(const uint8_t* p, uint32_t n) {
    uint32_t c = gxfifo_cola(), m;
    const uint8_t* q = p;
    GxMemView mem;
    int rc;

    if (!E.dff || E.dff_fallo) return;
    if (c > n || c > sizeof E.cola_ant) c = 0;
    m = n - c;
    if (E.n_cola_ant) {
        if (E.junto_cap < E.n_cola_ant + m) {
            uint8_t* t = (uint8_t*)realloc(E.junto, E.n_cola_ant + m);

            if (!t) {
                fprintf(stderr, "hsdv: .dff: sin memoria para un frame de %u bytes\n", (unsigned)(E.n_cola_ant + m));
                abort();
            }
            E.junto = t, E.junto_cap = E.n_cola_ant + m;
        }
        memcpy(E.junto, E.cola_ant, E.n_cola_ant);
        memcpy(E.junto + E.n_cola_ant, p, m);
        q = E.junto, m += E.n_cola_ant;
    }
    memcpy(E.cola_ant, p + (n - c), c);
    E.n_cola_ant = c;
    mem.base = (const uint8_t*)GMEM_HOST_BASE;
    mem.size = HSDV_MEM1;
    rc = dffw_frame(E.dff, q, m, &mem, 1);
    if (rc == DFFW_ERR_GXDEC) {
        if (!E.dff_err_gxdec++) fprintf(stderr, "hsdv: .dff: error de gxdec en el frame %u: %s\n", (unsigned)E.n, dffw_error(E.dff));
    } else if (rc != 0) {
        fprintf(stderr, "hsdv: .dff: error %d del escritor en el frame %u: %s\n", rc, (unsigned)E.n, dffw_error(E.dff));
        E.dff_fallo = 1;
    }
}

/* el diagnóstico de gxfifo: el cierre de cada frame (hsdv.c, cabecera) */
static void cierre(uint32_t frame, int inicio, const uint8_t* p, uint32_t n, char* extra, size_t cap) {
    /* RKO (06/11/26 09:11) — T7.16 (R): estáticas, no locales (como el VaFrame de ventana.c en T7.14 y `LlamadaFila`
     * de entrada.c): cierre() corre en la corrutina del juego, cuya pila está en la RAM de consola, y el host escribe la
     * HsdvOrden de `l` (en_el_host, dentro de hsdv_pila_llamar → gos_host_call) y lee `f`. Así lo que el host escribe queda
     * en su memoria (gos_host.h). No hay dos cierres a la vez (un solo hilo del juego corre en cada momento). */
    static HsdvFrame f;
    static Llamada l;

    (void)frame, (void)inicio, (void)extra, (void)cap; /* no escribe nada en la línea del frame */
    volcar_dff(p, n);
    memset(&f, 0, sizeof f);
    f.n = E.n;
    f.fifo = p;
    f.len = n;
    f.mem.base = (const uint8_t*)GMEM_HOST_BASE;
    f.mem.size = HSDV_MEM1;
    f.modelo = E.dib_modelo;
    f.animacion = E.dib_anim;
    f.num_animaciones = E.num_anim;
    f.anim_frame = E.anim_frame;
    f.anim_fin = E.anim_fin;
    f.error = E.error;
    l.f = &f;
    l.o = E.orden;
    hsdv_pila_llamar(en_el_host, &l);
    E.orden = l.o;
    E.n++;
}

static int disponible(int i) {
    const HsdvModelo* m = hsdv_modelo(i);

    return m && (m->version == 0 || m->version == (SCON4() ? 2 : 1));
}

/* el `main` de hsdview (DefaultThread) */
static void hilo_juego(void) {
    if (hsdvj_iniciar() != 0) return;
    for (;;) {
        HsdvOrden o = E.orden; /* el único punto en que entra lo del host */

        if (o.salir) break;
        if (o.modelo != E.cargado) {
            E.cargado = o.modelo;
            E.error = NULL;
            E.dib_modelo = -1;
            if (o.modelo < 0) {
                hsdvj_liberar();
            } else if (!disponible(o.modelo)) {
                hsdvj_liberar();
                snprintf(E.error_txt, sizeof E.error_txt, "el modelo %d no existe o no es de esta ISO (%s)", o.modelo,
                         SCON4() ? "SG4JDA" : "G4NJDA");
                E.error = E.error_txt;
            } else if (hsdvj_cargar(hsdv_modelo(o.modelo), E.error_txt, sizeof E.error_txt) != 0) {
                E.error = E.error_txt;
            } else {
                E.dib_modelo = o.modelo;
            }
            E.num_anim = E.dib_modelo >= 0 ? hsdvj_num_animaciones() : 0;
        }
        E.dib_anim = hsdvj_animar(E.dib_modelo >= 0 ? o.animacion : -1, o.velocidad, o.paso, &E.anim_frame, &E.anim_fin);
        hsdvj_camara(o.giro, o.inclinacion, o.distancia);
        hsdvj_frame(); /* cierra con GXCopyDisp: cierre() y el host */
    }
}

int hsdv_ejecutar(const HsdvOpciones* op, const HsdvOrden* inicial, HsdvHost host, void* usuario) {
    static int usado;
    BootState bs;

    if (usado++) {
        fprintf(stderr, "hsdv: hsdv_ejecutar solo una vez por proceso\n");
        return 2;
    }
    if (!op || !op->iso || !host) {
        fprintf(stderr, "hsdv: faltan la ISO o el host\n");
        return 2;
    }
    /* como los escenarios, jugar.sh y las pruebas que arrancan el juego: las funciones sin portar avisan una vez y devuelven 0 (sin
     * la variable, el modo estricto aborta en la primera: OSRegisterVersion, de GXInit). Quien quiera el estricto, que la ponga. */
    if (!getenv("SCON4_UNIMPL")) {
#if defined(_WIN32)
        _putenv_s("SCON4_UNIMPL", "tolerant");
#else
        setenv("SCON4_UNIMPL", "tolerant", 0);
#endif
    }
    memset(&E, 0, sizeof E);
    E.host = host;
    E.usuario = usuario;
    if (inicial) E.orden = *inicial;
    else E.orden.modelo = -1, E.orden.animacion = -1, E.orden.velocidad = 1.0f;
    E.cargado = -1;
    E.dib_modelo = E.dib_anim = -1;
    /* la FIFO: búfer desde el arranque, límite en la copia al XFB y hsdview como diagnóstico (sin registro ni variables) */
    gxfifo_entorno_cerrar();
    gxfifo_modo(GXFIFO_BUFER, NULL);
    /* RKO (26/11/26 14:23) — T9.3 (R): con SCON4_O1=diferido los gxdec de hsdview (volcado, .dff, ventana) expanden la pseudo-orden de O1
     * (gxdec.h), como en scon4-core (gxdiag_entorno); sin pseudo-órdenes no cambia nada */
    gxdec_expansor = gxfifo_expandir;
    if (gxfifo_diag_anadir(cierre) != 0) {
        fprintf(stderr, "hsdv: no queda sitio para el diagnóstico de gxfifo\n");
        return 2;
    }
    if (gmem_init() != 0) return 1;
    if (boot_from_iso(op->iso, &bs) != 0 || gos_dvd_mount(op->iso) != 0) {
        fprintf(stderr, "hsdv: no se puede arrancar desde %s\n", op->iso);
        gmem_shutdown();
        return 1;
    }
    if (op->volcado_dff) {
        DffwOpciones dop;
        char err[256];

        dffw_opciones_defecto(&dop);
        dop.juego = SCON4() ? "SG4JDA" : "G4NJDA";
        err[0] = '\0';
        E.dff = dffw_abrir(op->volcado_dff, &dop, err, sizeof err);
        if (!E.dff) {
            fprintf(stderr, "hsdv: no se puede crear %s: %s\n", op->volcado_dff, err[0] ? err : "?");
            gos_dvd_unmount();
            gmem_shutdown();
            return 1;
        }
        E.dff_ruta = op->volcado_dff;
    }
    /* RKO (05/11/26 17:43) — T7.14 (A): sin hsdv_pila_preparar: gos_host_call pone el entorno del host (sin FTZ) al entrar en él */
    PPC_SET_NI(1); /* OSInit activa el modo no IEEE (ADR 004) */
    gos_init(DV_ADDR_DefaultThread_80244BD0);
    gos_set_busy_ticks(1024); /* como scon4-core: el retrace de VI llega en los bucles de sondeo */
    gos_run_main(hilo_juego);
    PPC_SET_NI(0);
    if (E.dff) {
        DffwEstad st;
        int rc = dffw_cerrar(E.dff, &st);

        fprintf(stderr, "hsdv: .dff %s: %u frames grabados de %u; %u actualizaciones; FIFO %llu B, memoria %llu B; frames con error "
                        "de gxdec: %u%s\n",
                E.dff_ruta, (unsigned)st.frames_grabados, (unsigned)st.frames_vistos, (unsigned)st.n_act,
                (unsigned long long)st.bytes_fifo, (unsigned long long)st.bytes_act, (unsigned)E.dff_err_gxdec,
                rc ? " (error al cerrar)" : "");
        E.dff = NULL;
        if (rc != 0 || E.dff_fallo) {
            free(E.junto); /* RKO (05/11/26 17:03) — T7.13 (R): también en este camino, como en la salida normal */
            gxfifo_entorno_cerrar();
            gos_dvd_unmount();
            gmem_shutdown();
            return 1;
        }
    }
    free(E.junto);
    gxfifo_entorno_cerrar();
    gos_dvd_unmount();
    gmem_shutdown();
    return 0;
}
