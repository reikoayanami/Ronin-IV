/* RKO (22/10/26 19:11) — T7.2: la ventana del port (ventana.h): enganche al retrace de VI, pila del host, limitador a
 * 59,94 Hz y medidas del ritmo.
 * RKO (05/11/26 17:46) — T7.14 (B): EL BUCLE REAL. `scon4-core boot ISO --ventana` dibuja cada frame del juego en directo con
 * gxtrad → aurora, en el mismo proceso, con el patrón de hsdview (T7.13; docs/f7/imagen.md §3.5 y §16; ADR 006 puntos 1, 2 y 20).
 * Se fueron el `--wrap=VISetPostRetraceCallback` de T7.2 (el enganche al retrace) y la pila ucontext (la llamada en la pila del
 * host es gos_host_call, port/include/os/gos_host.h).
 *
 * USO (preset linux-gcc-ventana; build/port-linux-gcc-ventana/scon4-core):
 *   scon4-core boot ISO --ventana [--mando] [--visor] …     (o SCON4_VENTANA=1)
 * Variables (todas opcionales; «sí» = cualquier valor no vacío distinto de 0):
 *   SCON4_VENTANA_DIR=DIR       carpeta de datos de aurora (user/, cache/ y la caché de Mesa); por defecto <carpeta del
 *                               ejecutable>/scon4-ventana. Nunca ~/.local/share ni ~/.cache.
 *   SCON4_VENTANA_OCULTA=1      sin ventana visible: SDL la crea oculta y no se muestra nunca (como `--oculta` de dffview y
 *                               hsdview: aurora_comun.cpp), se dibuja igual (EFB sin superficie) y no hay eventos. Para pruebas
 *                               y lotes. Con ella, por defecto, sin limitador y a escala 1.
 *   SCON4_VENTANA_RITMO=0|1     el limitador a 59,94 Hz (abajo, «Ritmo»). Por defecto 1 con la ventana visible y 0 oculta.
 *   RKO (11/11/26 14:00) — T7.20 (A): la espera del limitador (aurora_comun.cpp, «reloj»; también dffview y hsdview):
 *   SCON4_VENTANA_ESPERA=µs     margen de espera activa: duerme hasta el instante − µs y gira el resto (los despertares tardíos
 *                               del planificador caen dentro). 0 = solo dormir (lo de T7.2-T7.19); 0-16000; por defecto 500
 *                               (ac::ESPERA_DEFECTO_US, medido en T7.20). El TSV lleva espera_us, activa_us y cpu_us (CPU del hilo
 *                               principal); resumen con tools/ventana_ritmo.py.
 *   RKO (11/11/26 14:17) — T7.20 (B): el modo de 59,94 Hz del monitor y el vsync (monitor.h, vblank.h; abajo, «MONITOR»):
 *   SCON4_VENTANA_MONITOR=HZ    con la ventana visible y Hyprland, pasa el monitor de la ventana a su modo de ≈HZ («59.94», «59,94»
 *                               o 1 = 60000/1001) a la misma resolución, en caliente (`hyprctl keyword monitor`, sin tocar ficheros),
 *                               y lo devuelve a como estaba al salir por cualquier camino (incluidos Ctrl+C, kill -9 y caídas: un
 *                               guardián). Sin Hyprland, sin ese modo o si algo falla: aviso y sigue sin cambiar nada. Oculta: nada.
 *                               SCON4_HYPRCTL=RUTA usa otro hyprctl (el falso de las pruebas: port/tests/hyprctl_falso.py).
 *   SCON4_VENTANA_VSYNC=V       0 = sin vsync (Mailbox y el limitador del reloj, lo de siempre); 1 o drm = FIFO de aurora con el
 *                               limitador atado al vblank del monitor (DRM, solo lectura; si no se puede, ranuras del reloj); reloj =
 *                               FIFO con ranuras del reloj; drm:CONECTOR = el vblank de ese conector («DP-3») aunque no se haya
 *                               cambiado el monitor (pruebas: el juego va al ritmo de ese monitor). Por defecto 0, también con el
 *                               monitor a 59,94 Hz: el vsync es EXPERIMENTAL (RKO (11/11/26 18:30) — T7.20, sesión del usuario:
 *                               a la vista, igual que sin vsync; pero la FIFO dejó dos tramos de 90-220 ms por copia con la imagen
 *                               quieta y ~4 ms de espera fija por copia; sin vsync, a 59,94 Hz, salió limpio. Ver docs/f7/ventana.md).
 *   SCON4_VENTANA_VSYNC_MARGEN=µs  con vsync, cuánto antes del vblank se presenta cada copia (500-15000; 5000 por defecto).
 *                               El TSV lleva vblank_ns, ranura y salto (vblank.h).
 *   RKO (24/11/26 19:25) — T8.27 (C): la Steam Deck (tools/deck/scon4.sh; ventana_aurora.cpp):
 *   SCON4_VENTANA_COMPLETA=0|1  1 = a pantalla completa desde el arranque (con la visible; F11 sigue alternando). Con gamescope (el modo
 *                               Juego de la Deck) la ventana pasa a 1280×800 y el EFB se rasteriza a ese tamaño. Por defecto 0.
 *   SCON4_VENTANA_ASPECTO=W:H   RKO (24/11/26 21:16) — T8.27 (C) (2): con el formato 16:9, el aspecto de la imagen ancha (entre 4:3 y 16:9; «16:10»).
 *                               Sin ella, con la visible, el de la ventana si está entre 16:10 y 16:9 (la Deck: 1280×800 entero) y
 *                               si no 16:9; con la oculta o una escala fija, 16:9 (pruebas y referencias, como siempre).
 *   SCON4_VENTANA_RATON=0|1     0 = ni ratón ni tacto (no llegan a ImGui ni a nadie; puntero oculto): con Steam Input, el panel
 *                               derecho de la Deck es un ratón. Por defecto 1.
 *   SCON4_VENTANA_ESCALA=K      EFB de aurora de K × 640×480 (resolución interna). Por defecto 0 (la de la ventana) con la
 *                               ventana visible y 1 oculta o con capturas; 1 = el tamaño de la consola, para comparar.
 *   SCON4_VENTANA_CAPTURAS=DIR  capturas del EFB (640×480 RGB, PNG; readback de aurora, sin ImGui, como dffview --lote) de los
 *   SCON4_VENTANA_LOTE=L        frames L: «0,30,60» o «0-600/30». Los números son los de SCON4_GXFIFO_LOG (n.º de copia al XFB
 *                               desde 0): la captura del frame N es la imagen que dibujan los bytes de la línea «N bytes hash»
 *                               (la que copia al XFB la copia N+1), y su .dff (SCON4_GXFIFO_DFF_FRAMES=A-B) es el frame N − A
 *                               de dffview. Fichero DIR/<base>_fNNN.png (al menos 3 cifras, como dffview; <base> =
 *                               SCON4_VENTANA_BASE, por defecto «scon4»).
 *                               Fuerzan escala 1 salvo SCON4_VENTANA_ESCALA explícita (que entonces avisa). No paran el juego:
 *                               la ejecución dura lo que diga SCON4_MAX_FRAMES (o el escenario); al salir se esperan las
 *                               pendientes.
 *   RKO (06/11/26 21:18) — T7.18 (A): la captura canónica y la nativa (aurora_comun.cpp, «capturas»; las lee ventana_aurora.cpp):
 *   SCON4_VENTANA_CAPTURA_REDUCCION=caja|punto  con SCON4_VENTANA_ESCALA ≠ 1, cómo se reduce la captura a 640×480: caja (por
 *                               defecto: la media de la huella K×K de cada píxel lógico, la copia del EFB con reducción de aurora,
 *                               truncada a 8 bits) o punto (la de T7.14-T7.17: el píxel más cercano al centro). A escala 1, igual.
 *   SCON4_VENTANA_CAPTURA_NATIVA=0|1|solo  además (1) o en vez (solo) de la canónica, DIR/<base>_fNNN_nativa.png: el EFB a la
 *                               resolución interna (K·640×K·480), sin reducir. Con «solo», la escala por defecto es la de sin
 *                               capturas (1 oculta, la de la ventana visible).
 *   SCON4_VENTANA_TSV=F         una fila por frame: n, copia, retrace, lógico, escena, bytes, llegada/límite/despertar/fin
 *                               (ns desde el primero), juego/gxtrad/aurora (µs), res (0 presentado, 1 dibujado sin presentar,
 *                               2 saltado, 3 cerrar), reancla y el código de gxdec.
 *   SCON4_VENTANA_ASINCRONO=1   sin GX_AURORA_SET_DRAWS_BLOCKING: aurora se salta los dibujos cuyo pipeline aún compila en vez
 *                               de esperarlo (sin tirones, pero frames incompletos; las capturas pueden salir distintas).
 *   RKO (11/11/26 19:56) — T7.21a (B): la interfaz SOBRE la imagen (sobre.h, interfaz.cpp; abajo, «INTERFAZ»): el visor de entrenamiento y las
 *   tarjetas del mando, con el ImGui de aurora (solo en la ventana: nunca en el EFB, las capturas ni los .dff):
 *   SCON4_VENTANA_VISOR=LISTA   capas encendidas al arrancar: «cajas» (cajas de golpe y esferas de recepción sobre los luchadores),
 *                               «panel» (estado y frame data) e «historial» (de entrada), separadas por comas, o «todo». Sin la
 *                               variable, ninguna; con --mando se encienden y apagan con F3, F4 y F5 (atajos «visor», «datos» y
 *                               «entrada» de mandos.ini).
 *   SCON4_VENTANA_TARJETAS=0|1  las tarjetas con el nombre del mando de cada jugador (P1 abajo a la izquierda, P2 abajo a la
 *                               derecha, P3 y P4 encima). Por defecto 1 con --mando y 0 sin él.
 *   SCON4_VENTANA_FUENTE=RUTA|0 la fuente TTF de la interfaz; por defecto, Liberation Sans, DejaVu Sans o Noto Sans del sistema (la
 *                               primera que exista); 0 = la de serie de ImGui.
 *   SCON4_VENTANA_SOBRE_CAPTURAS=1  PRUEBAS, con SCON4_VENTANA_CAPTURAS/LOTE: además de cada captura, DIR/<base>_fNNN_sobre.png, lo
 *                               que ImGui dibujó en ese frame compuesto por software sobre la captura (sobre_soft.cpp): con la
 *                               oculta no hay superficie y aurora no pinta ImGui. La canónica no cambia.
 *   SCON4_VENTANA_SOBRE_TAM=WxH PRUEBAS, con la oculta: el tamaño de ventana que se finge para ImGui (por defecto 1280x720: la
 *                               imagen de 960×720 con franjas de 160 px a los lados; 960x720, sin franjas).
 *   SCON4_VENTANA_PAUSA_IMAGEN=1  PRUEBAS, con la oculta: la pausa del port hace también sus frames de pausa (sin superficie) y,
 *                               con SCON4_VENTANA_SOBRE_CAPTURAS, lee la copia que presentaría: DIR/<base>_fNNN_pausa.png.
 *   SCON4_VENTANA_PAUSA_CERRAR=K  PRUEBAS: en la K-ésima imagen de pausa, como si el usuario cerrara la ventana (sale con exit(0)).
 * Además siguen valiendo SCON4_GXFIFO_LOG, SCON4_GXFIFO_GXDEC y SCON4_GXFIFO_DFF: --ventana pone SCON4_GXFIFO=bufer si no está
 * (ventana_preparar_fifo) y no admite SCON4_GXFIFO=descartar ni SCON4_GXFIFO_LIMITE=pad. La ventana no escribe nada en las
 * líneas de SCON4_GXFIFO_LOG: salen igual con ella o sin ella (lo comprueba C, build/t714/c).
 * Ejemplo (pruebas, sin nada visible): SCON4_VENTANA_OCULTA=1 SCON4_VENTANA_DIR=build/t714/b/datos SCON4_VENTANA_CAPTURAS=DIR
 *   SCON4_VENTANA_LOTE=100-1000/100 SCON4_MAX_FRAMES=1200 scon4-core boot ISO --ventana
 *
 * CÓMO VA. El juego corre en sus corrutinas (pilas en la RAM de consola). La FIFO de GX del port va en modo búfer con el límite de
 * frame en la copia al XFB (T7.10: GXCopyDisp llama a gxfifo_copia_xfb al terminar) y la ventana es un diagnóstico más de gxfifo
 * (gxfifo_diag_anadir, tras los de gxdiag y gxdff): ve los bytes de cada frame ANTES de que se vacíe el búfer. En ese punto, dentro
 * de GXCopyDisp y en la corrutina del juego, cierre() lee del lado del juego lo que el host necesita (VIGetRetraceCount, el frame
 * lógico y la escena; solo lectura) y llama a va_frame (ventana_aurora.cpp) con gos_host_call, en la pila del host y con el
 * entorno de coma flotante del host. Allí: eventos → empezar el frame de aurora → gxtrad_frame sobre la FIFO entera con la RAM viva
 * (el registro de gxdec persiste entre frames: HSD no reenvía el estado que cree puesto, imagen.md §3.6) → captura si toca →
 * limitador → aurora_end_frame, cuyo drain asegura que el hilo de la FIFO de aurora ha leído la RAM de consola antes de volver al
 * juego (imagen.md §3.5, punto 2). Lo único que vuelve es `cerrar`, y cierre() sale entonces con exit(0) (atexit cierra el .dff,
 * el informe de UNIMPL y la ventana). Nada del host escribe en la RAM de consola ni en el tiempo virtual: con las mismas
 * entradas, SCON4_PAD_LOG y la FIFO de cada frame son las mismas con la ventana (visible, oculta, con limitador o sin él) y sin
 * ella (lockstep L1, ADR 006 punto 20). aurora se inicia en ventana_abrir, en el hilo principal antes de gos_run_main (después de
 * gmem_init: la RAM de consola ocupa ya 0x80000000 cuando Dawn y Mesa reservan) y se cierra en ventana_cerrar.
 *
 * RITMO (decisión de T7.14). Un frame de ventana por copia al XFB: cada copia se traduce, se dibuja y se presenta. El limitador no
 * cuenta copias sino el reloj VIRTUAL de VI: la copia que se cierra en el retrace r se presenta en ancla + (r − r0) · 1001/60000 s
 * (CLOCK_MONOTONIC; ancla y r0 se fijan en el primer frame y al reanclar). Así el ritmo es el de la consola en los tres casos:
 *  - una copia por retrace (lo normal): 59,94 Hz exactos, como el limitador de T7.2;
 *  - varias copias en el mismo retrace (transiciones): van seguidas, sin esperar (aurora presenta en mailbox: se ve la última);
 *    con un limitador por copia irían a 59,94 copias/s y la transición duraría el doble que en la consola;
 *  - retraces sin copia (cargas): el host no recibe nada mientras el juego carga (no hay enganche al retrace: ni hace falta ni se
 *    puede sin tocar vi.c), y la copia siguiente espera hasta su instante, es decir, la carga dura en tiempo real lo mismo que
 *    en tiempo virtual, como en la consola. Para que la ventana siga respondiendo, las esperas largas se hacen a trozos de 8 ms
 *    bombeando los eventos de SDL (Wayland contesta así a los ping del compositor y el cierre se atiende). Lo que tarda el host
 *    en calcular la carga en sí es poco (≤ 36 ms medidos: el DVD es la ISO): no hay frames de ventana «vacíos» entre medias.
 * Si el juego va más de 2 periodos por detrás del instante previsto (el primer frame, compilación de pipelines, una pausa del
 * mando), se reancla en vez de recuperar a ráfagas. Con el limitador apagado (oculta por defecto) el juego va tan deprisa como
 * pueda. Con --mando y --visor el ritmo es el de la ventana (scon4_core.c les quita su limitador).
 *
 * EVENTOS. Sin el visor, aurora_update cada frame (aurora no se pausa al perder el foco: pauseOnFocusLost = false). Cerrar la
 * ventana (o SDL_EVENT_QUIT) sale limpio con exit(0) desde el juego en esa copia. Un vigilante de eventos de SDL
 * (SDL_AddEventWatch: lo ve todo aunque otro saque el evento de la cola) apunta además el cierre y los cambios de tamaño de la
 * ventana de aurora, porque:
 *  - con --visor, el visor 2D saca de la cola con SDL_PollEvent todos los eventos (también los de esta ventana) en cada frame
 *    lógico; si aurora_update hiciera lo mismo, cada uno perdería la mitad de los del otro. Con el visor, el host solo bombea
 *    (SDL_PumpEvents), el cierre llega por el vigilante y el tamaño se rehace a mano (webgpu::resize_swapchain, como en
 *    aurora_comun con la oculta). Los eventos de teclado de esta ventana los ve el visor (F1-F7 y Esc le llegan también desde ella);
 *  - minimizada u oculta (SDL_WINDOW_HIDDEN), aurora_update se quedaría en SDL_WaitEvent (window::poll_events con is_paused):
 *    entonces también solo se bombea. El frame se dibuja igual sin superficie (como la oculta: aurora_comun::empezar_frame) y no
 *    se presenta («seguir sin presentar, con el limitador»): el registro de gxtrad y el estado de aurora siguen al día.
 * El teclado como mando (--mando) lee el estado de SDL (SDL_GetKeyboardState), que no depende de quién saque los eventos.
 *
 * RKO (11/11/26 19:56) — T7.21a (B): INTERFAZ (ADR 006 puntos 16 y 20; docs/f7/mando.md §4.4 y §4.5). Sin nada que la active (ninguna de sus
 * variables y sin fuente «vivo») no existe: ni una llamada de más. Con ella:
 *  - en cada copia, tras gxtrad_frame, va_frame llama a iz_frame: el marco (dónde cae la imagen en la ventana: el viewport de
 *    presentación de aurora) y los dibujos de ImGui (cajas, paneles, tarjetas), que aurora pinta DESPUÉS del EFB, en la pasada de
 *    la superficie. Las capturas y los .dff no los ven;
 *  - una vez por frame lógico, en el gancho del mando (ventana_sobre_logico, que scon4-core pone en gos_visor_despues: después de
 *    consumir la fila y de la pausa; el visor 2D, si lo hay, sigue en gos_visor_frame, antes): visor_leer y la frame data en vivo
 *    de los paneles. Solo lectura. El juego dibuja antes de la lógica en cada vuelta, así que en la pausa la ventana enseña la
 *    imagen de la copia anterior y, leyendo después de la pausa, los paneles enseñan el estado de ESA imagen;
 *  - con --mando, los atajos «visor», «datos», «entrada» (F3/F4/F5) cambian las capas (con --visor además, cada ventana cambia las
 *    suyas con el mismo atajo: los dos son oyentes de entrada_sdl) y «pantalla» (F11) alterna la pantalla completa;
 *  - LA PAUSA CON IMAGEN: con el port en pausa (toque de Back o F1; entrada_sdl) no llegan copias. El oyente de la pausa llama a
 *    va_pausa como mucho a 60 Hz: eventos de la ventana (cerrarla sale limpio; redimensionar funciona) y un frame de aurora sin
 *    dibujos del juego que presenta la ÚLTIMA imagen con la interfaz encima (rótulo «PAUSA»). La última imagen es una copia de
 *    pantalla que se guarda al final de cada frame (una copia del EFB a textura, como la de las capturas; con el antiparpadeo ya
 *    existe) y que aurora presenta con GX_AURORA_PRESENT_COPY: el EFB se borra al empezar cada frame de aurora, así que un frame
 *    vacío no la conserva. Nada del juego ni de su tiempo virtual se toca, y gxtrad no ve los frames de pausa: las imágenes
 *    siguientes salen bit a bit como sin pausa (build/t721/b: capturas con md5 iguales). Con la ventana oculta, la pausa no
 *    presenta nada (como antes), salvo SCON4_VENTANA_PAUSA_IMAGEN=1.
 *
 * POSIX/Linux en el lado del host (clock_nanosleep, prctl, setenv en aurora_comun.cpp); este fichero es C99 con setenv aislado
 * (_putenv_s en Windows, F9). El lado del juego no sabe nada de la ventana (ADR 005). */
#include "ventana.h"

#include "ventana_aurora.h"

#include "interfaz.h" /* RKO (11/11/26 19:56) — T7.21a (B): la capa de interfaz (iz_leer_entorno, iz_logico) */
#include "monitor.h" /* RKO (11/11/26 14:17) — T7.20 (B) */
#include "vblank.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "guest/gmem.h"   /* GMEM_BASE: la física 0 en el host */
#include "guest/gxfifo.h" /* gx_fifo.modo */
#include "os/gos.h"       /* VIGetRetraceCount */
#include "os/gos_host.h"  /* gos_host_call */
#include "os/gxfifo_entorno.h"

#define VENTANA_MEM1 0x01800000u
#define VENTANA_LOGICO 0x80223460u /* GameState+0x34: frames lógicos, como PADR_FRAME de pad.c y gxdff.c */
#define VENTANA_ESCENA 0x80223470u /* GameState+0x44: escena del bucle de main */

static int activa;  /* ventana abierta y enganchada */
static int cerrada; /* ventana_cerrar ya hecho */
static uint32_t n_llamadas;
static int monitor_hecho; /* RKO (11/11/26 14:17) — T7.20 (B): SCON4_VENTANA_MONITOR dejó el monitor a ≈HZ (cambiado o ya estaba) */

static int env_si(const char* nombre) {
    const char* v = getenv(nombre);
    return v && *v && strcmp(v, "0") != 0;
}

static const char* env_txt(const char* nombre) {
    const char* v = getenv(nombre);
    return v && *v ? v : NULL;
}

static uint32_t rd32(uint32_t a) {
    const uint8_t* q = (const uint8_t*)GMEM_HOST_BASE + (a & 0x3FFFFFFFu);
    return (uint32_t)q[0] << 24 | (uint32_t)q[1] << 16 | (uint32_t)q[2] << 8 | q[3];
}

int ventana_preparar_fifo(void) {
    const char* g = getenv("SCON4_GXFIFO");
    const char* l = getenv("SCON4_GXFIFO_LIMITE");

    if (l && *l && strcmp(l, "copia") != 0) {
        fprintf(stderr, "scon4: --ventana presenta en la copia al XFB: no admite SCON4_GXFIFO_LIMITE=%s\n", l);
        return 2;
    }
    if (!g || !*g) {
#if defined(_WIN32)
        _putenv_s("SCON4_GXFIFO", "bufer");
#else
        setenv("SCON4_GXFIFO", "bufer", 1);
#endif
    } else if (strcmp(g, "bufer") != 0 && strcmp(g, "búfer") != 0) {
        fprintf(stderr, "scon4: --ventana necesita la FIFO en modo búfer: no admite SCON4_GXFIFO=%s\n", g);
        return 2;
    }
    return 0;
}

/* RKO (11/11/26 14:17) — T7.20 (B): MONITOR. SCON4_VENTANA_MONITOR cambia el modo ANTES de crear la ventana (en el monitor
 * enfocado, que es donde la abre Hyprland: así el cambio de modo, que en muchos monitores deja la pantalla en negro un momento, no
 * pilla a la cadena de intercambio a medias y aurora la crea ya a 59,94 Hz) y a los 120 frames comprueba que la ventana está en
 * ese monitor. La restauración: atexit (en la pila del host: el exit del cierre de la ventana corre en la corrutina del juego) y,
 * si el proceso muere sin pasar por exit, el guardián (monitor.h). El vsync (vblank.h) va atado al vblank de ese monitor. */
static void monitor_restaurar_host(void* arg) {
    (void)arg;
    mon_restaurar();
}
static void monitor_al_salir(void) { gos_host_call(monitor_restaurar_host, NULL); }
static void monitor_comprobar_host(void* arg) {
    (void)arg;
    (void)mon_comprobar_ventana();
}

/* SCON4_VENTANA_MONITOR, SCON4_VENTANA_VSYNC y SCON4_VENTANA_VSYNC_MARGEN (cabecera): cambia el monitor si toca, inicia vblank.c y
 * pone op->vsync. -1 solo si un valor está mal escrito. */
static int monitor_y_vsync(VaOpciones* op) {
    const char* vm = env_txt("SCON4_VENTANA_MONITOR");
    const char* vv = env_txt("SCON4_VENTANA_VSYNC");
    const char* vg = env_txt("SCON4_VENTANA_VSYNC_MARGEN");
    char conector[64] = "";
    long margen = 5000;
    int a_5994 = 0; /* el monitor está a ≈59,94 Hz */
    VbFuente fuente = VB_NINGUNA;

    if (vg) {
        char* fin;
        margen = strtol(vg, &fin, 10);
        if (*fin || margen < 500 || margen > 15000) {
            fprintf(stderr, "scon4: ventana: SCON4_VENTANA_VSYNC_MARGEN=%s no vale (µs, 500-15000)\n", vg);
            return -1;
        }
    }
    /* RKO (11/11/26 17:26) — T7.20 (R): SCON4_VENTANA_VSYNC se valida ANTES de cambiar el monitor: si no, un valor mal escrito cambiaba el
     * modo, salía con error y el atexit lo devolvía (dos cambios de modo, la pantalla en negro dos veces, para nada) */
    if (vv && strcmp(vv, "0") != 0 && strcmp(vv, "1") != 0 && strcmp(vv, "drm") != 0 && strcmp(vv, "reloj") != 0 &&
        !(strncmp(vv, "drm:", 4) == 0 && vv[4])) {
        fprintf(stderr, "scon4: ventana: SCON4_VENTANA_VSYNC=%s no vale (0, 1, drm, reloj o drm:CONECTOR)\n", vv);
        return -1;
    }
    if (vm && strcmp(vm, "0") != 0) {
        const double hz = mon_leer_hz(vm);
        MonInfo mi;
        if (!(hz > 0)) {
            fprintf(stderr, "scon4: ventana: SCON4_VENTANA_MONITOR=%s no vale (59.94, «59,94» o 1)\n", vm);
            return -1;
        }
        if (op->oculta) {
            fprintf(stderr, "scon4: ventana: SCON4_VENTANA_MONITOR con la ventana oculta: no hace nada\n");
        } else {
            const MonResultado r = mon_activar(hz, &mi);
            if (r == MON_CAMBIADO) atexit(monitor_al_salir); /* antes que ventana_cerrar: corre después (la ventana ya cerrada) */
            if (r != MON_NADA) {
                monitor_hecho = 1;
                a_5994 = fabs(mi.hz - 60000.0 / 1001.0) < 0.05;
                snprintf(conector, sizeof conector, "%s", mi.nombre);
            }
        }
    }
    if (!vv) fuente = VB_NINGUNA; /* RKO (11/11/26 18:30) — T7.20 (ORQ): por defecto sin vsync, también a 59,94 Hz (cabecera) */
    else if (strcmp(vv, "0") == 0) fuente = VB_NINGUNA;
    else if (strcmp(vv, "1") == 0 || strcmp(vv, "drm") == 0) {
        fuente = VB_DRM;
        if (!conector[0]) {
            fprintf(stderr, "scon4: ventana: SCON4_VENTANA_VSYNC=%s sin el monitor (SCON4_VENTANA_MONITOR): sin vsync\n", vv);
            fuente = VB_NINGUNA;
        }
    } else if (strcmp(vv, "reloj") == 0) {
        fuente = VB_RELOJ;
    } else if (strncmp(vv, "drm:", 4) == 0 && vv[4]) {
        fuente = VB_DRM;
        snprintf(conector, sizeof conector, "%s", vv + 4);
    } else {
        fprintf(stderr, "scon4: ventana: SCON4_VENTANA_VSYNC=%s no vale (0, 1, drm, reloj o drm:CONECTOR)\n", vv);
        return -1;
    }
    if (fuente != VB_NINGUNA && !a_5994)
        fprintf(stderr, "scon4: ventana: vsync sin el monitor a 59,94 Hz (SCON4_VENTANA_VSYNC=%s): solo para pruebas\n", vv);
    if (fuente != VB_NINGUNA) {
        vb_iniciar(fuente, conector, (int64_t)margen * 1000);
        op->vsync = 1;
    }
    return 0;
}

/* el diagnóstico de gxfifo: el cierre de cada frame (cabecera, «CÓMO VA») */
static void cierre(uint32_t frame, int inicio, const uint8_t* p, uint32_t n, char* extra, size_t cap) {
    /* RKO (05/11/26 19:49) — T7.14 (R): estática, no local: cierre() corre en la corrutina del juego, cuya pila está en la RAM de
     * consola, y va_frame escribe en el VaFrame (`cerrar`). Así lo único que el host escribe queda en su memoria (gos_host.h: nada
     * del host escribe en la RAM de consola). No hay dos cierres a la vez (un solo hilo del juego corre en cada momento). */
    static VaFrame f;

    (void)extra, (void)cap; /* no escribe nada en la línea del frame: SCON4_GXFIFO_LOG sale igual con ventana y sin ella */
    if (!activa) return;
    memset(&f, 0, sizeof f);
    f.n = n_llamadas++;
    f.copia = inicio ? -1 : (int64_t)frame;
    f.retrace = VIGetRetraceCount();
    f.logico = rd32(VENTANA_LOGICO);
    f.escena = (int32_t)rd32(VENTANA_ESCENA);
    f.fifo = p;
    f.len = n;
    f.mem.base = (const uint8_t*)GMEM_HOST_BASE;
    f.mem.size = VENTANA_MEM1;
    /* RKO (11/11/26 14:17) — T7.20 (B): con la ventana ya en pantalla (2 s), ¿está en el monitor cambiado? (solo informa) */
    if (monitor_hecho && f.n == 120) gos_host_call(monitor_comprobar_host, NULL);
    gos_host_call(va_frame, &f);
    if (f.cerrar) {
        fprintf(stderr, "scon4: ventana cerrada por el usuario en la copia %lld (frame lógico %u, retrace %u)\n",
                (long long)f.copia, (unsigned)f.logico, (unsigned)f.retrace);
        exit(0); /* atexit: ventana_cerrar, el .dff y el informe de UNIMPL */
    }
}

int ventana_abrir(const char* dir, int visor, int vivo) {
    VaOpciones op;
    const char* v;

    if (activa) return 0;
    if (gx_fifo.modo != GXFIFO_BUFER || gxfifo_limite_modo() != GXFIFO_LIMITE_COPIA) {
        fprintf(stderr, "scon4: ventana: la FIFO tiene que ir en modo búfer con el límite en la copia (ventana_preparar_fifo antes "
                        "de gxfifo_entorno)\n");
        return -1;
    }
    memset(&op, 0, sizeof op);
    op.datos = dir && *dir ? dir : env_txt("SCON4_VENTANA_DIR");
    op.oculta = env_si("SCON4_VENTANA_OCULTA");
    op.capturas = env_txt("SCON4_VENTANA_CAPTURAS");
    op.lote = env_txt("SCON4_VENTANA_LOTE");
    op.base = env_txt("SCON4_VENTANA_BASE");
    if (!op.base) op.base = "scon4";
    op.tsv = env_txt("SCON4_VENTANA_TSV");
    op.asincrono = env_si("SCON4_VENTANA_ASINCRONO");
    op.antiparpadeo = env_si("SCON4_VENTANA_ANTIPARPADEO"); /* RKO (06/11/26 16:54) — T7.17 (B) */
    op.visor = visor;
    op.vivo = vivo; /* RKO (11/11/26 19:56) — T7.21a (B) */
    v = env_txt("SCON4_VENTANA_RITMO");
    op.ritmo = v ? strcmp(v, "0") != 0 : !op.oculta;
    v = env_txt("SCON4_VENTANA_ESCALA");
    op.escala = v ? strtof(v, NULL) : -1.f; /* -1 = por defecto (va_iniciar) */
    if ((op.capturas != NULL) != (op.lote != NULL)) {
        fprintf(stderr, "scon4: ventana: SCON4_VENTANA_CAPTURAS y SCON4_VENTANA_LOTE van juntas\n");
        return -1;
    }
    if (va_leer_espera() != 0) return -1; /* RKO (11/11/26 17:52) — T7.20 (ORQ): antes del monitor (una errata no lo cambia) */
    /* RKO (11/11/26 19:56) — T7.21a (B): las variables de la capa de interfaz (sobre.h), también antes del monitor y de crear la ventana */
    if (iz_leer_entorno(vivo, op.oculta, op.capturas != NULL) != 0) return -1;
    if (monitor_y_vsync(&op) != 0) return -1; /* RKO (11/11/26 14:17) — T7.20 (B): antes de crear la ventana */
    if (va_iniciar(&op) != 0) return -1; /* en el hilo principal: ya es la pila del host */
    if (gxfifo_diag_anadir(cierre) != 0) {
        fprintf(stderr, "scon4: ventana: no queda sitio para otro diagnóstico de gxfifo\n");
        gos_host_call(va_terminar, NULL);
        return -1;
    }
    activa = 1;
    atexit(ventana_cerrar);
    return 0;
}

/* RKO (11/11/26 19:56) — T7.21a (B): la capa de interfaz (ventana.h) */
int ventana_sobre(void) { return activa && va_sobre(); }
int ventana_activa(void) { return activa && !cerrada; } /* RKO (12/12/26 12:49) — T10.10 */

void ventana_sobre_logico(void) {
    if (activa) gos_host_call(iz_logico, NULL);
}

void ventana_cerrar(void) {
    if (!activa || cerrada) return;
    cerrada = 1;
    activa = 0; /* un cierre de frame que llegue después (no debería) no llama al host */
    gos_host_call(va_terminar, NULL);
}
