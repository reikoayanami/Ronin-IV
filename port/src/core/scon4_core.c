/* RKO (26/09/26 20:50) — T5.8: scon4-core, la herramienta nativa headless (hito L1 del plan, F6). De momento:
 *   scon4-core boot ISO     arranca el `main` real del juego (game/m_main.c) sobre el SO del port, como lo dejaría el
 *                           IPL: DOL + FST en MEM1 (boot_from_iso), DVD sobre la ISO, DefaultThread del DOL y FPSCR.NI.
 * Con SCON4_UNIMPL=tolerant recorre lo que pueda y el informe de UNIMPL (SCON4_UNIMPL_REPORT) da la frontera: qué
 * funciones sin portar se ejecutan y en qué orden (tools/frontier.sh). */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "dolvars.h"
#include "guest/ppcfp.h"
#include "guestfn.h"
#include "guestmem.h"
#include "os/gos.h"
#ifdef SCON4_VENTANA
#include "ventana.h" /* RKO (22/10/26 19:18) — T7.2: port/src/gfx (solo con -DSCON4_VENTANA=ON) */
#include "entreno.h" /* RKO (15/11/26 08:24) — T8.3 (B): em_sonido_aplicar (la pestaña Sonido) */
#endif
#include "entrada.h" /* RKO (22/10/26 20:29) — T7.3: port/src/input (opciones del mando) */
#include "os/gxfifo_entorno.h" /* RKO (23/10/26 19:32) — T7.7: SCON4_GXFIFO y SCON4_GXFIFO_LOG */
#include "os/sonido.h" /* RKO (14/11/26 08:42) — T8.1 (orq): SCON4_SONIDO */
#include "os/tarjeta.h" /* RKO (15/11/26 14:23) — T8.4 (B): SCON4_TARJETA */
#include "os/gos_host.h" /* RKO (08/12/26 11:27) — T9.15 (A): gos_host_preparar (la pila del host al arrancar) */
#include "os/videos.h" /* RKO (22/11/26 23:43) — T8.19 (B): SCON4_VIDEOS */
#include "audio/salida.h" /* RKO (15/11/26 08:24) — T8.3 (A): la salida de sonido del host (port/src/audio) */
#include "reinicio.h" /* RKO (17/11/26 14:45) — T8.7 (C): el reinicio en caliente (port/src/core/reinicio.c) */
#ifdef SCON4_RED
#include "red/red.h" /* RKO (12/12/26 06:17) — T10.7 (F10): la red local por retardo (port/src/red) */
#ifdef SCON4_VENTANA
#include "red_menu.h" /* RKO (12/12/26 12:52) — T10.10: la partida en red desde el menú (relanzar, la espera, el aviso) */
#endif
#endif
#include "gxdiag.h"             /* RKO (23/10/26 21:12) — T7.8: SCON4_GXFIFO_GXDEC (gxdec por frame) */
#include "gxdff.h"              /* RKO (24/10/26 19:11) — T7.10: SCON4_GXFIFO_DFF (volcado .dff) */
#ifdef SCON4_SDL
#include "entrada_sdl.h"
int scon4_mando_main(int argc, char** argv); /* port/src/input/asistente.c */
#include "os/visor_data.h" /* RKO (24/10/26 21:16) — T7.11 (V2): visor_leer, la lectura que usa el visor */
#include "visor2d.h"       /* RKO (24/10/26 21:16) — T7.11 (V2): el visor 2D en directo (port/src/visor) */
#endif

void guest_main(void); /* game/m_main.c (en el port, `main` del DOL se llama guest_main) */
/* RKO (13/11/26 22:18) — T7.24b (A): `scon4-core fpk ISO …` (alias `fpk-dump`): lista y extrae los .fpk con el C del port (src/core/fpk_dump.c) */
int scon4_fpk_main(int argc, char** argv);
/* RKO (17/11/26 14:51) — T8.7 (B): `scon4-core tarjeta listar|exportar|importar|convertir|crear-ref` (src/core/tarjeta_herr.c) */
int scon4_tarjeta_main(int argc, char** argv);
/* RKO (23/11/26 06:53) — T8.20 (D): `scon4-core video comprobar ISO …`: los fotogramas I con el C del decodificador HVQM4 del port frente a
 * build/hvqm4_ref (src/core/video_herr.c) */
int scon4_video_main(int argc, char** argv);

static void run_game(void) { guest_main(); }

#if defined(SCON4_SDL) && defined(SCON4_VENTANA)
/* RKO (11/11/26 20:05) — T7.21a (B): gos_visor_frame (os/pad.c) es un solo puntero y es del visor 2D (--visor, que se queda como vista de
 * depuración): toma su instantánea ANTES de consumir la fila del mando. La capa de interfaz de la ventana del juego
 * (port/src/gfx/sobre.h) convive con él en un segundo gancho del mismo sitio, gos_visor_despues: una vez por frame lógico también,
 * pero DESPUÉS de consumir la fila (y de la pausa del port), para que durante la pausa sus paneles enseñen el estado de la imagen
 * que se ve en la ventana (el porqué, en os/pad.c). Cada uno hace su lectura (visor_leer), en la pila del host. */
extern void (*gos_visor_despues)(void);
#endif

#ifdef SCON4_SDL
/* RKO (15/11/26 08:24) — T8.3 (B): la pausa del port (la de entrada_sdl: toque de Back, F1, el menú F10, un mando desconectado) calla la salida de
 * sonido del host (au_pausa, con su rampa) y la devuelve en el primer frame tras ella: entrada_sdl llama a ->pausa en cada vuelta del
 * bucle de la pausa y a ->atajos(f, 0) una vez por frame fuera de ella. No atiende atajos (suyos = 0). Las dos llamadas van en el hilo de la simulación; nada del juego. */
static int sonido_en_pausa;
static void sonido_oy_atajos(uint32_t flancos, int en_pausa) {
    (void)flancos;
    if (!en_pausa && sonido_en_pausa) sonido_en_pausa = 0, au_pausa(0);
}
static void sonido_oy_pausa(uint32_t frame) {
    (void)frame;
    if (!sonido_en_pausa) sonido_en_pausa = 1, au_pausa(1);
}
static const EntradaSdlVisor OYENTE_SONIDO = {sonido_oy_atajos, sonido_oy_pausa};
#endif

/* si el juego revienta (lo normal mientras falten piezas), el informe de UNIMPL se escribe igualmente */
static void on_fatal(int sig) {
    /* RKO (24/10/26 19:25) — T7.10 (A1): termina el volcado .dff (SCON4_GXFIFO_DFF); con SIGTERM/SIGINT a mitad de un frame del
     * escritor, vuelve sin más y gxdff lanza la señal otra vez al acabar ese frame (gxdff.h) */
    if (gxdff_senal(sig)) return;
    gunimpl_report();
    signal(sig, SIG_DFL);
    raise(sig);
}

static void catch_fatal(void) {
    static char alt[64 * 1024]; /* pila propia: puede fallar dentro de una corrutina con poca pila */
    stack_t ss = {.ss_sp = alt, .ss_size = sizeof(alt)};
    sigaltstack(&ss, NULL);
    struct sigaction sa = {.sa_handler = on_fatal, .sa_flags = SA_ONSTACK};
    int sigs[] = {SIGSEGV, SIGBUS, SIGABRT, SIGFPE, SIGILL, SIGTERM, SIGINT}; /* T5.40: + timeout/Ctrl-C */
    for (unsigned i = 0; i < sizeof(sigs) / sizeof(sigs[0]); i++) sigaction(sigs[i], &sa, NULL);
}

#ifdef SCON4_RED
/* RKO (12/12/26 07:51) — T10.8 (F10, red local): el arranque sincronizado (port/include/red/red.h). La huella del código la escribe CMake en
 * cada compilación (port/cmake/huella_codigo.cmake → huella_codigo.c); el hash del estado, os/pad.c. */
extern const char scon4_huella_codigo[];
unsigned long long gos_estado_hash(void);
int gos_estado_volcar(const char* ruta); /* T10.9 (os/pad.c) */
void gos_estado_alterar(void);

static void poner_entorno(const char* k, const char* v) {
#ifdef _WIN32
    _putenv_s(k, v);
#else
    setenv(k, v, 1);
#endif
}

/* RKO (12/12/26 18:17) — T10.11b: la huella de este PC, la del saludo y la de la búsqueda de partidas del menú (red_menu.c). 0, o -1 (la ISO) */
int scon4_red_huella(const char* iso, RedHuella* hu) {
    memset(hu, 0, sizeof *hu);
    snprintf(hu->codigo, sizeof hu->codigo, "%s", scon4_huella_codigo);
    if (red_huella_iso(iso, &hu->iso_hash, &hu->iso_tam) != 0) return -1;
    /* en red el sonido va siempre encendido (main fuerza SCON4_SONIDO=1): en el saludo ya es gos_sonido(); en el menú, la del proceso que se
     * relanzará, no la de este (con la ventana oculta, apagado). Los vídeos salen iguales en los dos: visibles + sonido, o SCON4_VIDEOS */
    hu->sonido = 1;
    hu->videos = gos_videos() ? 1 : 0;
    red_huella_opciones(hu->opciones, sizeof hu->opciones);
    return 0;
}

/* el saludo con la huella, la tarjeta del que crea (decisión del usuario del 12/12/26: en memoria en los dos, nadie escribe en disco) y el
 * registro en la capa de entrada. 0; 2 si no casan las huellas o falla la tarjeta; 3 si falla la red. Antes de gos_init. */
/* RKO (12/12/26 09:47) — T10.9: `grabar` = la grabación que ha pedido el usuario (--grabar), o NULL; sin ninguna, la partida se graba en la
 * carpeta de desincronías (red_desinc_preparar) y se borra al salir si no hubo desincronía. */
static int red_arranque(RedOpciones* ro, const char* iso, int ventana_visible, const char* grabar) {
    static const EntradaRed er = {red_fila};
    RedHuella hu;
    int r;

    if (scon4_red_huella(iso, &hu) != 0) return 2; /* T10.11b: antes, aquí mismo */
    ro->hash_estado = gos_estado_hash;
    ro->volcar_estado = gos_estado_volcar, ro->alterar_estado = gos_estado_alterar; /* T10.9 */
    /* el que crea carga la suya antes de saludar (si falla, ni se saluda); el que se une no carga la suya */
    if (ro->crear) {
        if (gos_tarjeta_arranque(ventana_visible) != 0) return 2;
        gos_tarjeta_sin_persistencia();
    }
    if ((r = red_iniciar(ro, &hu)) != 0) return r == 2 ? 2 : r == RED_CANCELADA ? RED_CANCELADA : 3; /* T10.10: + cancelada */
    if (ro->crear) {
        u32 len = 0;
        const u8* img = gos_tarjeta_imagen(0, &len);
        if ((r = red_tarjeta_enviar(gos_tarjeta(), img, img ? len : 0)) != 0) return r == RED_CANCELADA ? r : 3;
    } else {
        int m = 0;
        uint8_t* img = NULL;
        uint32_t len = 0;
        if ((r = red_tarjeta_recibir(&m, &img, &len)) != 0) return r == RED_CANCELADA ? r : 3;
        r = gos_tarjeta_fijar_imagen(m, img, len);
        free(img);
        if (r != 0) return 2;
    }
    {
        /* T10.9: la carpeta de esta partida (los volcados de una desincronía) y, si el usuario no graba ya, la grabación en ella */
        const char* ya = grabar ? grabar : getenv("SCON4_PAD_RECORD");
        char g[1200];
        if (red_desinc_preparar(iso, ya && *ya ? ya : NULL, g, sizeof g) == 0 && g[0]) poner_entorno("SCON4_PAD_RECORD", g);
    }
    entrada_registrar_red(&er);
    return 0;
}
#endif

int main(int argc, char** argv) {
    /* RKO (22/10/26 19:18) — T7.2: `--ventana` (en cualquier posición) o SCON4_VENTANA=1 abren la ventana de aurora
     * (docs/f7/ventana.md). Sin ventana, todo sigue igual. */
    const char* ev = getenv("SCON4_VENTANA");
    int ventana = ev && *ev && strcmp(ev, "0") != 0;
    /* RKO (22/10/26 20:29) — T7.3: mando (docs/f7/mando-uso.md): `--mando` (fuente «vivo», = SCON4_PAD_LIVE=1),
     * `--grabar F` (= SCON4_PAD_RECORD) y `--mandos F` (= SCON4_MANDOS), en cualquier posición; `scon4-core mando …` es
     * el asistente (= scon4-mando). Sin ellas, todo sigue igual. */
    EntradaOpciones eo = {0, NULL, NULL, -1};
    /* RKO (24/10/26 21:16) — T7.11 (V2): el visor 2D en directo (docs/f7/mando.md §4.3): `--visor` (en cualquier posición) o
     * SCON4_VISOR=1 abren su ventana; SCON4_VISOR_CAPTURAS=DIR (con SCON4_VISOR_FRAMES) escribe PNG de esos frames, con ventana o
     * sin ella. Sin nada de eso, nada cambia y SDL ni se toca. */
    const char* evis = getenv("SCON4_VISOR");
    const char* ecap = getenv("SCON4_VISOR_CAPTURAS");
    int visor = evis && *evis && strcmp(evis, "0") != 0;
#ifdef SCON4_SDL
    if (argc >= 2 && strcmp(argv[1], "mando") == 0) return scon4_mando_main(argc - 1, argv + 1);
#endif
    /* RKO (13/11/26 22:18) — T7.24b (A): antes de las opciones del juego; `boot` no cambia */
    if (argc >= 2 && (strcmp(argv[1], "fpk") == 0 || strcmp(argv[1], "fpk-dump") == 0)) return scon4_fpk_main(argc - 1, argv + 1);
    if (argc >= 2 && strcmp(argv[1], "tarjeta") == 0) return scon4_tarjeta_main(argc - 1, argv + 1); /* T8.7 (B) */
    if (argc >= 2 && strcmp(argv[1], "video") == 0) return scon4_video_main(argc - 1, argv + 1); /* RKO (23/11/26 06:53) — T8.20 (D) */
#if defined(SCON4_RED) && defined(SCON4_VENTANA)
    red_menu_iniciar(argc, argv); /* RKO (12/12/26 12:52) — T10.10: antes de tocar argv y antes de cualquier otro atexit (el relanzamiento es el último) */
#endif
#ifdef SCON4_RED
    /* RKO (12/12/26 06:17) — T10.7 (F10): --red-crear [PUERTO] | --red-unirse HOST[:PUERTO], --red-retardo N, --red-origen K (y SCON4_RED_*);
     * las quita de argv. Sin ellas, nada cambia. */
    static RedOpciones ro; /* T10.10: static, los ganchos de red_menu.c la leen durante toda la partida */
    int pide_red = red_opciones(&argc, argv, &ro);
    if (pide_red < 0) return 2;
#endif
    for (int i = 1; i < argc; i++) {
        int quita = 0;
        if (strcmp(argv[i], "--ventana") == 0) ventana = 1, quita = 1;
        else if (strcmp(argv[i], "--visor") == 0) visor = 1, quita = 1; /* T7.11 (V2) */
        else if (strcmp(argv[i], "--mando") == 0) eo.vivo = 1, quita = 1;
        else if (strcmp(argv[i], "--mando-solo") == 0 && i + 1 < argc) /* RKO (12/12/26 14:29) — T10.10 (sesión con el usuario): = SCON4_MANDO_SOLO */
        {
#ifdef _WIN32
            _putenv_s("SCON4_MANDO_SOLO", argv[i + 1]); /* (poner_entorno solo existe con SCON4_RED) */
#else
            setenv("SCON4_MANDO_SOLO", argv[i + 1], 1);
#endif
            quita = 2;
        }
        else if ((strcmp(argv[i], "--grabar") == 0 || strcmp(argv[i], "--mandos") == 0) && i + 1 < argc) {
            if (argv[i][3] == 'r') eo.grabar = argv[i + 1];
            else eo.mandos = argv[i + 1];
            quita = 2;
        }
        if (quita) {
            memmove(&argv[i], &argv[i + quita], (size_t)(argc - i - quita + 1) * sizeof(*argv)); /* con el NULL final */
            argc -= quita, i--;
        }
    }
    if (argc < 3 || strcmp(argv[1], "boot") != 0) {
        fprintf(stderr, "uso: scon4-core boot ISO [--ventana] [--mando] [--grabar TABLA.tsv] [--mandos mandos.ini] [--mando-solo N] [--visor]\n"
#ifdef SCON4_RED
                        "                        [--red-crear [PUERTO] | --red-unirse HOST[:PUERTO]] [--red-retardo N] [--red-origen K]\n"
                        "                        [--red-comprobar N] [--red-forzar] [--red-menu]\n"
#endif
#ifdef SCON4_SDL
                        "     scon4-core mando lista|ver|asignar|probar …   (el asistente del mando; = scon4-mando)\n"
#endif
                        "     scon4-core fpk ISO [RUTA.fpk | --todos] [--extraer DIR]   (los .fpk del disco; = fpk-dump)\n"
                        "     scon4-core tarjeta listar|exportar|importar|convertir|crear-ref …   (las partidas: .raw y carpetas GCI)\n"
        );
        return 2;
    }
#ifdef SCON4_SDL
    entrada_usar_sdl();
#endif
    if (ventana) eo.ritmo = 0; /* la ventana ya pone el limitador a 59,94 Hz */
    entrada_opciones(&eo);
#ifdef SCON4_RED
    /* RKO (12/12/26 07:51) — T10.8: en red, el sonido va siempre encendido (con y sin sonido el estado es otro; quien no quiera oírlo usa
     * «silencio», que es solo del PC) y SCON4_SEED no vale. El saludo, la huella y la tarjeta van más abajo, donde se carga la tarjeta. */
    if (pide_red == 1) {
        const char* sd = getenv("SCON4_SEED");
        const char* so = getenv("SCON4_SONIDO");
        if (sd && *sd) {
            fprintf(stderr, "scon4-core: en red no vale SCON4_SEED (cambia la semilla: las dos partidas no serían la misma)\n");
            return 2;
        }
        if (so && strcmp(so, "0") == 0) {
            fprintf(stderr, "scon4-core: en red el sonido va siempre encendido (SCON4_SONIDO=0 no vale); para no oírlo, «silencio» en entreno.ini\n");
            return 2;
        }
        poner_entorno("SCON4_SONIDO", "1");
    }
#endif
#ifndef SCON4_SDL
    if (visor || (ecap && *ecap)) { /* T7.11 (V2) */
        fprintf(stderr, "scon4-core: el visor (--visor, SCON4_VISOR, SCON4_VISOR_CAPTURAS) necesita SDL3: este scon4-core está "
                        "compilado sin SDL3 (-DSCON4_SDL=OFF)\n");
        return 2;
    }
#endif
#ifndef SCON4_VENTANA
    if (ventana) {
        fprintf(stderr, "scon4-core: compilado sin ventana (usa el preset linux-gcc-ventana)\n");
        return 2;
    }
#endif
    /* RKO (23/10/26 19:32) — T7.7: la FIFO de GX del port (include/guest/gxfifo.h): SCON4_GXFIFO=descartar|bufer (por defecto
     * descartar: nada cambia) y SCON4_GXFIFO_LOG=FICHERO («frame bytes hash» por frame lógico; límite en pad.c). Antes de
     * arrancar el juego, para que el búfer vea también lo escrito antes del primer frame.
     * RKO (24/10/26 19:47) — T7.10 (A1): el límite va ahora por defecto en la copia al XFB (GXCopyDisp; SCON4_GXFIFO_LIMITE=pad, el
     * de antes; os/gxfifo_entorno.h). */
#ifdef SCON4_VENTANA
    /* RKO (05/11/26 17:48) — T7.14 (B): la ventana presenta en el cierre de cada frame de la FIFO (la copia al XFB): modo búfer */
    if (ventana && ventana_preparar_fifo() != 0) return 2;
#endif
    /* RKO (15/11/26 08:24) — T8.3 (B): la regla de encendido (os/sonido.h, gos_sonido_arranque; antes, T8.1, gos_sonido_entorno): sin SCON4_SONIDO, el
     * sonido se enciende SOLO con la ventana visible (--ventana o SCON4_VENTANA=1 sin SCON4_VENTANA_OCULTA=1), con el dispositivo de SDL3;
     * las pruebas, el lockstep (su «ven» va con la oculta) y los escenarios siguen apagados. SCON4_AUDIO_SDL=0|1 fuerza el dispositivo y
     * SCON4_AUDIO_WAV=RUTA escribe el WAV (solo con el sonido encendido). Antes de gos_init. */
    int au_sdl = 0;
    const char* au_wav = NULL;
    {
        const char* oc = getenv("SCON4_VENTANA_OCULTA");
        const int visible = ventana && !(oc && *oc && strcmp(oc, "0") != 0); /* como env_si de ventana.c */
        const char* wv = getenv("SCON4_AUDIO_WAV");
        if (gos_sonido_arranque(visible, &au_sdl) != 0) return 2;
#ifndef SCON4_SDL
        if (au_sdl) {
            const char* fs = getenv("SCON4_AUDIO_SDL");
            if (fs && strcmp(fs, "1") == 0) {
                fprintf(stderr, "scon4-core: SCON4_AUDIO_SDL=1: este scon4-core está compilado sin SDL3 (-DSCON4_SDL=OFF)\n");
                return 2;
            }
            au_sdl = 0; /* sin SDL3, solo el WAV si se pide */
        }
#endif
        if (wv && *wv) {
            if (gos_sonido()) au_wav = wv;
            else fprintf(stderr, "scon4-core: SCON4_AUDIO_WAV sin el sonido encendido (SCON4_SONIDO=1): no se escribe\n");
        }
    }
    /* RKO (22/11/26 23:43) — T8.19 (B): SCON4_VIDEOS (os/videos.h): apagada por defecto en todo, también con la ventana visible (hasta T8.24);
     * sin la variable, ni una línea más en la salida. Encendida, mientras falte el reproductor, h4m_play es el stub UNIMPL de siempre: se avisa. */
    /* RKO (23/11/26 22:41) — T8.24 (D): la regla de arranque (os/videos.h, gos_videos_arranque; decisión del usuario tras la sesión de T8.24): sin
     * SCON4_VIDEOS, encendidos al jugar con la ventana VISIBLE y el sonido encendido, como el sonido; apagados sin ventana, con la oculta (el «ven»
     * del lockstep) y en pruebas y oráculos. SCON4_VIDEOS=0 los apaga siempre y =1 los enciende (exige el sonido, abajo) */
    {
        const char* oc = getenv("SCON4_VENTANA_OCULTA");
        const int visible = ventana && !(oc && *oc && strcmp(oc, "0") != 0); /* la misma que la del sonido, arriba */
        if (gos_videos_arranque(visible) != 0) return 2;
    }
    /* RKO (23/11/26 18:47) — T8.23 (B): el reproductor ya está portado (h4m_play entero): el aviso de T8.19 sobra. Con los vídeos encendidos hace falta
     * la AI DMA virtual (os/ai.c), que solo existe con el sonido encendido: sin ella el callback de AI del vídeo (fn_800CC97C) no llega, la
     * cola de PCM no se vacía y h4m_play no acabaría nunca. Se dice y se sale en vez de colgarse. */
    if (gos_videos() && !gos_sonido()) {
        fprintf(stderr, "scon4-core: SCON4_VIDEOS=1 necesita el sonido encendido (SCON4_SONIDO=1, o la ventana visible): el audio del vídeo "
                        "va por la AI DMA virtual\n");
        return 2;
    }
    if (gxfifo_entorno() != 0) return 2;
    if (gxdiag_entorno() != 0) return 2; /* RKO (23/10/26 21:12) — T7.8: después, porque necesita el modo búfer */
    if (gxdff_entorno() != 0) return 2; /* RKO (24/10/26 19:11) — T7.10: SCON4_GXFIFO_DFF (volcado .dff), después de gxdiag */
    catch_fatal();
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[2], &bs) != 0 || gos_dvd_mount(argv[2]) != 0) return 1;
#ifdef SCON4_VENTANA
    /* después de gmem_init (la RAM de consola ya ocupa 0x80000000 cuando Dawn y Mesa reservan) y antes del modo NI
     * RKO (05/11/26 17:48) — T7.14 (B): y después de gxfifo_entorno, gxdiag_entorno y gxdff_entorno (su diagnóstico de gxfifo va
     * tras los de ellos). El bucle real: cabecera de port/src/gfx/ventana.c. Con el visor, los dos leen la cola de SDL. */
    {
        /* RKO (11/11/26 19:56) — T7.21a (B): ¿hay fuente «vivo»? (como entrada_init): la capa de interfaz tiene entonces atajos, pausa y tarjetas */
        const char* lv = getenv("SCON4_PAD_LIVE");
        const char* mv = getenv("SCON4_MANDO_VIRTUAL");
        int vivo = eo.vivo || (lv && *lv && strcmp(lv, "0") != 0) || (mv && *mv);
#ifndef SCON4_SDL
        vivo = 0;
#endif
        if (ventana && ventana_abrir(NULL, visor || (ecap && *ecap), vivo) != 0) return 1;
    }
#endif
#ifdef SCON4_SDL
    /* RKO (24/10/26 21:16) — T7.11 (V2): el visor, después de gmem_init (como la ventana) y antes de arrancar el juego: PADInit
     * (entrada_init) ve ya su ventana, y entrada_sdl lee su teclado (los atajos F1-F11 de mandos.ini). */
    if (visor || (ecap && *ecap)) {
        VisorOpciones vo;
        const char* lv = getenv("SCON4_PAD_LIVE");
        const char* mv = getenv("SCON4_MANDO_VIRTUAL");

        memset(&vo, 0, sizeof vo);
        vo.ventana = visor;
        vo.vivo = eo.vivo || (lv && *lv && strcmp(lv, "0") != 0) || (mv && *mv); /* como entrada_init */
        vo.ritmo = ventana ? 0 : -1; /* con --ventana, el ritmo es de la ventana */
        vo.capturas = ecap && *ecap ? ecap : NULL;
        vo.leer = visor_leer;
        vo.leer_extra = visor_leer_extra; /* RKO (13/11/26 19:12) — T7.23 (A): proyectiles y agarres (capas fuera de «todas») */
        if (visor2d_abrir(&vo) != 0) return 1;
        gos_visor_frame = visor2d_frame;
    }
#ifdef SCON4_VENTANA
    /* RKO (11/11/26 20:05) — T7.21a (B): con la capa de interfaz de la ventana, su frame lógico va en el segundo gancho del mando */
    if (ventana && ventana_sobre()) gos_visor_despues = ventana_sobre_logico;
#endif
#if defined(SCON4_RED) && defined(SCON4_VENTANA)
    /* RKO (12/12/26 12:52) — T10.10: la pestaña Red del menú (y SCON4_RED_MENU_PRUEBA), con ventana y sin red; con --red-menu, los ganchos de la espera y del aviso */
    if (ventana && pide_red == 0 && red_menu_registrar(argv[2]) != 0) return 2; /* T10.11b: + la ISO (la huella de la búsqueda) */
    if (ventana && pide_red == 1) red_menu_ganchos(&ro);
#endif
#endif
    /* RKO (15/11/26 08:24) — T8.3 (A): la salida de sonido del host (audio/salida.h): en el hilo principal, tras gos_dvd_mount y la ventana y antes
     * del modo NI y de gos_run_main (SDL abre el dispositivo aquí; su hilo y el de audio heredan el entorno de coma flotante del host).
     * Con el sonido apagado, o sin SDL ni WAV, no hace nada. Pone ella el gancho del frame (os/pad.c) y su atexit. */
    if (au_abrir(argv[2], au_sdl, au_wav) != 0) return 1;
#ifdef SCON4_VENTANA
    if (ventana) em_sonido_aplicar(); /* RKO (15/11/26 08:24) — T8.3 (B): la pestaña Sonido de entreno.ini (ya cargado en ventana_abrir) a la salida */
#endif
#ifdef SCON4_SDL
    if (gos_sonido()) entrada_sdl_registrar_oyente(&OYENTE_SONIDO, 0); /* RKO (15/11/26 08:24) — T8.3 (B): la pausa del port calla el host */
#endif
    /* RKO (15/11/26 14:23) — T8.4 (B): SCON4_TARJETA (os/tarjeta.h): sin definir o «no», lo de hoy (nada se reserva ni se escribe, ni una
     * línea más en la salida); si no, carga la imagen de la ranura A antes de gos_init (que pone el dispositivo) y lo dice en stderr. */
    /* RKO (17/11/26 14:43) — T8.7 (A): con la regla de encendido (os/tarjeta.h, gos_tarjeta_arranque, como el sonido): sin SCON4_TARJETA y
     * con la ventana VISIBLE, la carpeta GCI por defecto; sin ventana o con la oculta, lo de hoy */
    {
        const char* oc = getenv("SCON4_VENTANA_OCULTA");
#ifdef SCON4_RED
        if (pide_red == 1) { /* RKO (12/12/26 07:51) — T10.8: el arranque sincronizado (la tarjeta del que crea, la huella, el saludo) */
            const int r = red_arranque(&ro, argv[2], ventana && !(oc && *oc && strcmp(oc, "0") != 0), eo.grabar);
#ifdef SCON4_VENTANA
            if (r != 0) return red_menu_fallo(r); /* T10.10: con --red-menu, el aviso y el port otra vez sin red */
            red_menu_conectado();
#else
            if (r != 0) return r;
#endif
        } else
#endif
        if (gos_tarjeta_arranque(ventana && !(oc && *oc && strcmp(oc, "0") != 0)) != 0) return 2;
        entrada_tarjeta(gos_tarjeta_clave(), gos_tarjeta_descripcion()); /* la clave en las grabaciones */
    }
    if (gos_tarjeta_descripcion()) fprintf(stderr, "scon4-core: tarjeta: %s\n", gos_tarjeta_descripcion());
    /* RKO (17/11/26 14:45) — T8.7 (C): el bucle de arranque. OSResetSystem (os/osinit.c) vuelve aquí (gos_reinicio_pedido) en vez de acabar el
     * proceso: reinicio.c rehace la máquina (MEM1 desde el DOL, los estáticos del juego; la tarjeta, la ARAM y el reloj se conservan) y el
     * juego arranca otra vez, con la ventana, el sonido, el mando y los registros como estaban. */
    {
        /* RKO (08/12/26 11:27) — T9.15 (A): la pila del host, reservada al arrancar (os/gos_host.h; antes, en la primera gos_host_call). En el PC
         * es un mmap que no ocupa hasta que se toca, con el entorno de coma flotante de este hilo antes del modo NI (el de siempre) */
        char msg[160];
        if (gos_host_preparar(msg, sizeof msg) != 0) {
            fprintf(stderr, "scon4-core: %s\n", msg);
            return 2;
        }
    }
    for (;;) {
        PPC_SET_NI(1); /* OSInit activa el modo no IEEE (ADR 004) */
        gos_init(DV_ADDR_DefaultThread_80244BD0);
        gos_set_busy_ticks(1024); /* ~25 µs por espera activa: el retrace de VI llega en los bucles de sondeo */
        gos_run_main(run_game);
        if (!gos_reinicio_pedido()) break;
        if (scon4_reinicio(argv[2]) != 0) return 1;
    }
    printf("scon4-core: main terminó\n");
    /* RKO (15/11/26 08:24) — T8.3 (A): vacía la cola, cierra el WAV y el dispositivo (también por atexit en los otros caminos)
     * RKO (15/11/26 09:25) — T8.3 (R): ANTES de ventana_cerrar: aurora_shutdown hace SDL_Quit, que destruye el AudioStream de au; después,
     * el SDL_SetAudioStreamFrequencyRatio del hilo de audio y el SDL_DestroyAudioStream de sdl_cerrar usarían un objeto liberado
     * (build/t83/r/sdlquit/quit.c: SEGV con el controlador dummy). Por exit() ya iba bien: su atexit es posterior al de la ventana. */
    au_cerrar();
#ifdef SCON4_SDL
    visor2d_cerrar(); /* T7.11 (V2) */
#endif
#ifdef SCON4_VENTANA
    ventana_cerrar();
#endif
    gos_dvd_unmount();
    gmem_shutdown();
    return 0;
}
