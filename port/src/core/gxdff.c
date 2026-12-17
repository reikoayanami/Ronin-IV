/* RKO (24/10/26 19:11) — T7.10: volcado .dff de la FIFO del port (contrato en gxdff.h). Esqueleto del orquestador: sin variables, nada. */
/* RKO (24/10/26 19:23) — T7.10 (A1): el volcado .dff de la FIFO del port en scon4-core (docs/f7/imagen.md §14, ADR 006) y el contexto de
 * las líneas de SCON4_GXFIFO_LOG.
 *
 * SCON4_GXFIFO_DFF=FICHERO (con SCON4_GXFIFO=bufer, como SCON4_GXFIFO_GXDEC) graba la FIFO del port en un FIFO log de Dolphin (.dff)
 * con el escritor común (port/src/gfx/dff_escritor.h, en scon4_gx): lo leen dff_info, dffview y el FIFO Player de Dolphin.
 * SCON4_GXFIFO_DFF_FRAMES=A-B (inclusive; también «A» para un solo frame y «A-» para grabar hasta salir) dice qué frames van al
 * fichero. Por defecto, 0-59: 60 frames desde el arranque, como las grabaciones de T7.6, con un tamaño acotado (unos MB); casi
 * siempre hará falta elegir el rango con SCON4_GXFIFO_LOG (las columnas lógico y escena de abajo). Los frames son los del límite de
 * la FIFO (os/gxfifo_entorno.h): con el de copia (por defecto), el número de copia del EFB al XFB, como el grabador de Dolphin; con
 * SCON4_GXFIFO_LIMITE=pad, frames lógicos (vale, pero no es el corte de Dolphin: se avisa al empezar).
 *
 * Cómo se graba: un diagnóstico más de gxfifo (gxfifo_diag_anadir; no escribe nada en la línea del frame, así que SCON4_GXFIFO_LOG
 * y SCON4_GXFIFO_GXDEC salen igual con o sin volcado). En CADA límite desde el arranque (también «# inicio» y los frames fuera del
 * rango, con grabar = 0: el escritor lleva su propio gxdec y su TMEM sombra, y el estado inicial del .dff es el de la GPU justo
 * antes del primer frame grabado) llama a dffw_frame con los bytes del frame y la RAM de consola de verdad (GxMemView desde
 * GMEM_BASE, 0x01800000 bytes). Con el límite de copia, el corte es el EXACTO de Dolphin: la cola de GXCopyDisp (los BP que van
 * tras el BP 0x52; gxfifo_cola) se quita del frame que se cierra y se pone al principio del siguiente (FifoRecorder cierra el frame
 * en el BP 0x52). El escritor se abre en el primer límite (el id del juego, SCON4() → «SG4JDA»/«G4NJDA», se sabe al cargar el
 * DOL) y se cierra en cuanto pasa el último frame del rango (el fichero queda completo y deja de costar), al salir (atexit: fin
 * de main y el tope SCON4_MAX_FRAMES) o con una señal (gxdff_senal, desde on_fatal de scon4_core.c; SIGTERM de timeout y Ctrl+C
 * a mitad de un frame esperan a que acabe). Al cerrar, una línea en stderr con lo grabado. Si el escritor no se puede abrir,
 * mensaje y exit(2) en ese momento (el fichero ya se probó a crear en gxdff_entorno). Un error de gxdec en un frame no para nada:
 * se cuenta y sale en el resumen.
 *
 * Contexto de SCON4_GXFIFO_LOG (con el límite de copia, haya volcado o no): dos columnas tras el hash, «lógico escena»: el frame
 * lógico (0x80223460, la 1.ª columna de SCON4_PAD_LOG) y la escena del bucle de main (0x80223470, la de PAD-ESCENA) al cerrar el
 * frame, es decir, en la copia que lo termina. Sirven para elegir rangos: el título, la selección o el combate (escena) y el frame
 * lógico que se ve en las tablas del mando. Solo leen la RAM.
 *
 * RKO (06/11/26 11:04) — T7.17 (B): SCON4_GXFIFO_DFF_PREVIO=N (por defecto 0): los N frames anteriores a A se graban como
 * PRÓLOGO (DFFW_PROLOGO de dff_escritor.h): van dentro del frame 0 del fichero, delante de A, con su copia de pantalla convertida
 * en copia a textura con borrado, así que la numeración no se mueve (frame k del .dff = copia A + k) y el .dff lleva las copias
 * del EFB a textura que el juego hace en esos frames y lee después (el fundido del vuelo de cámara de 1v1 Fight: la copia de
 * pantalla de la 7538 se lee hasta la 7590; con A = 7547 hace falta PREVIO=9). Al cerrar, si algún dibujo grabado leyó una copia
 * del EFB hecha antes del primer frame grabado (y que la CPU no ha reescrito), un AVISO con cuántas lecturas y el PREVIO que haría
 * falta: sin él, dffview y el FIFO Player ven esa textura como esté en la RAM del port (a cero) y la imagen no es la del directo.
 * A escala de ventana el directo = dffview también vale con prólogo; dffview --entero aplica todas las actualizaciones del frame
 * 0 de golpe, así que es exacto mientras la memoria que leen el prólogo y el frame A no cambie entre ellos (por trozos, siempre).
 * El prólogo no cambia nada del juego (solo qué se escribe en el fichero). */
#include "gxdff.h"

#include <inttypes.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dff_escritor.h"
#include "guest/gmem.h" /* GMEM_BASE: la física 0 en el host; SCON4() */
#include "guest/gxfifo.h"
#include "os/gxfifo_entorno.h"

#define GXDFF_MEM1 0x01800000u
#define GXDFF_LOGICO 0x80223460u /* GameState+0x34: frames lógicos (handle_controller_inputs), como PADR_FRAME de pad.c */
#define GXDFF_ESCENA 0x80223470u /* GameState+0x44: escena del bucle de main, como PADR_SCENE de pad.c */

static uint32_t rd32(uint32_t a) {
    const uint8_t* q = (const uint8_t*)GMEM_HOST_BASE + (a & 0x3FFFFFFFu);

    return (uint32_t)q[0] << 24 | (uint32_t)q[1] << 16 | (uint32_t)q[2] << 8 | q[3];
}

static void contexto(char* t, size_t cap) {
    snprintf(t, cap, "%" PRIu32 " %" PRId32, rd32(GXDFF_LOGICO), (int32_t)rd32(GXDFF_ESCENA));
}

/* ---- el volcado ---- */
enum { SIN_VOLCADO, POR_ABRIR, ABIERTO, CERRADO };
static int estado;
static const char* ruta;
static uint32_t fr_a = 0, fr_b = 59; /* SCON4_GXFIFO_DFF_FRAMES */
static int sin_fin;                  /* «A-»: hasta salir */
static uint32_t previo;              /* SCON4_GXFIFO_DFF_PREVIO (RKO 06/11/26 11:04 — T7.17, B) */
static DffEscritor* w;
static GxMemView mem;
static uint8_t* junto;               /* la cola del frame anterior + el frame sin su cola (corte de Dolphin) */
static uint32_t junto_cap;
static uint8_t cola_ant[16];
static uint32_t n_cola_ant;
static uint32_t vistos, grabados, primero = UINT32_MAX, ultimo, err_gxdec, err_gxdec_grab;
static char primer_err[256];
static volatile sig_atomic_t en_escritor, senal; /* gxdff_senal */

static void cerrar(const char* motivo) {
    DffwEstad e;
    char rango[64];
    int rc;

    if (estado != ABIERTO) return;
    estado = CERRADO;
    memset(&e, 0, sizeof e);
    en_escritor = 1;
    rc = dffw_cerrar(w, &e);
    en_escritor = 0;
    w = NULL;
    if (grabados) snprintf(rango, sizeof rango, "%" PRIu32 "-%" PRIu32, primero, ultimo);
    else if (sin_fin) snprintf(rango, sizeof rango, "ninguno del rango %" PRIu32 "-", fr_a);
    else snprintf(rango, sizeof rango, "ninguno del rango %" PRIu32 "-%" PRIu32, fr_a, fr_b);
    fprintf(stderr,
            "scon4: SCON4_GXFIFO_DFF: %s (%s): %" PRIu32 " frames grabados (%s) de %" PRIu32 " vistos; %" PRIu32 " actualizaciones (textura %" PRIu32 ", XF %" PRIu32 ", vértices %" PRIu32
            ", TMEM %" PRIu32 "); FIFO %" PRIu64 " B, memoria %" PRIu64 " B; frames con error de gxdec: %" PRIu32
            " (grabados %" PRIu32 ")%s%s\n",
            ruta, motivo, e.frames_grabados, rango, e.frames_vistos, e.n_act, e.act_por_tipo[0], e.act_por_tipo[1], e.act_por_tipo[2], e.act_por_tipo[3],
            e.bytes_fifo, e.bytes_act, err_gxdec, err_gxdec_grab, primer_err[0] ? "; el primero: " : "", primer_err);
    if (rc != 0) fprintf(stderr, "scon4: SCON4_GXFIFO_DFF: %s: error %d al terminar el fichero\n", ruta, rc);
    /* RKO (06/11/26 11:04) — T7.17 (B): el prólogo y las copias del EFB que el .dff no lleva */
    if (e.frames_prologo)
        fprintf(stderr, "scon4: SCON4_GXFIFO_DFF: %s: prólogo de %" PRIu32 " frames (SCON4_GXFIFO_DFF_PREVIO), dentro del primero\n", ruta,
                e.frames_prologo);
    if (e.lect_copia_previa && e.lect_copia_previa == e.lect_copia_prologo) /* RKO (06/11/26 11:27) — T7.17 (B) */
        fprintf(stderr,
                "scon4: SCON4_GXFIFO_DFF: %s: %" PRIu32 " lecturas de textura de copias del EFB anteriores, todas dentro del prólogo (la "
                "más antigua, %" PRIu32 " frames antes de él): una realimentación (cada frame lee la copia del anterior); el primer "
                "frame del prólogo la ve a cero y la diferencia se diluye frame a frame (cuanto más largo, menos llega al frame %" PRIu32
                ")\n",
                ruta, e.lect_copia_previa, e.copia_previa_dist, fr_a);
    else if (e.lect_copia_previa)
        fprintf(stderr,
                "scon4: SCON4_GXFIFO_DFF: AVISO: %s: %" PRIu32 " lecturas de textura de copias del EFB hechas antes del primer frame "
                "grabado (la más antigua, %" PRIu32 " frames antes): el .dff no las lleva y dffview y el FIFO Player no verán lo "
                "mismo que el directo; con SCON4_GXFIFO_DFF_PREVIO=%" PRIu32 " sí\n",
                ruta, e.lect_copia_previa, e.copia_previa_dist, e.frames_prologo + e.copia_previa_dist);
    if (senal) { /* llegó SIGTERM/SIGINT mientras se cerraba: ahora sí */
        int s = senal;

        senal = 0;
        raise(s);
    }
}

static void salir(void) { cerrar("al salir"); }

static void abrir(void) {
    DffwOpciones op;
    char err[256];

    dffw_opciones_defecto(&op);
    op.juego = SCON4() ? "SG4JDA" : "G4NJDA";
    err[0] = '\0';
    w = dffw_abrir(ruta, &op, err, sizeof err);
    if (!w) {
        fprintf(stderr, "scon4: SCON4_GXFIFO_DFF: no se puede abrir el escritor de %s: %s\n", ruta, err[0] ? err : "?");
        estado = CERRADO;
        exit(2);
    }
    mem.base = (const uint8_t*)GMEM_HOST_BASE;
    mem.size = GXDFF_MEM1;
    estado = ABIERTO;
}

static void volcado(uint32_t frame, int inicio, const uint8_t* p, uint32_t n, char* extra, size_t cap) {
    uint32_t c = gxfifo_cola(), m;
    const uint8_t* q = p;
    int grabar, rc;

    (void)extra, (void)cap; /* no escribe en la línea del frame */
    if (estado == POR_ABRIR) abrir();
    if (estado != ABIERTO) return;
    if (c > n || c > sizeof cola_ant) c = 0; /* gxfifo ya la comprueba; por si acaso */
    m = n - c;
    if (n_cola_ant) { /* el corte de Dolphin: la cola de la copia anterior abre este frame */
        if (junto_cap < n_cola_ant + m) {
            uint8_t* t = (uint8_t*)realloc(junto, n_cola_ant + m);

            if (!t) {
                fprintf(stderr, "scon4: SCON4_GXFIFO_DFF: sin memoria para un frame de %" PRIu32 " bytes\n", n_cola_ant + m);
                abort();
            }
            junto = t, junto_cap = n_cola_ant + m;
        }
        memcpy(junto, cola_ant, n_cola_ant);
        memcpy(junto + n_cola_ant, p, m);
        q = junto, m += n_cola_ant;
    }
    memcpy(cola_ant, p + (n - c), c);
    n_cola_ant = c;
    grabar = !inicio && frame >= fr_a && (sin_fin || frame <= fr_b);
    if (!grabar && !inicio && frame < fr_a && fr_a - frame <= previo) grabar = DFFW_PROLOGO; /* RKO (06/11/26 11:04) — T7.17 (B) */
    en_escritor = 1;
    rc = dffw_frame(w, q, m, &mem, grabar);
    en_escritor = 0;
    vistos++;
    if (grabar == 1) {
        if (!grabados++) primero = frame;
        ultimo = frame;
    }
    if (rc == DFFW_ERR_GXDEC) {
        err_gxdec++, err_gxdec_grab += grabar != 0;
        if (!primer_err[0])
            snprintf(primer_err, sizeof primer_err, "%s%" PRIu32 ": %s", inicio ? "inicio " : "frame ", inicio ? 0 : frame,
                     dffw_error(w));
    } else if (rc != 0) {
        fprintf(stderr, "scon4: SCON4_GXFIFO_DFF: error %d del escritor en el %s %" PRIu32 ": %s\n", rc,
                inicio ? "inicio" : "frame", frame, dffw_error(w));
        cerrar("error del escritor");
        return;
    }
    if (senal) { /* SIGTERM/SIGINT llegó a mitad del frame (gxdff_senal): cerrar y volver a lanzarla */
        int s = senal;

        senal = 0;
        cerrar(s == SIGINT ? "SIGINT, al acabar el frame" : "SIGTERM, al acabar el frame");
        raise(s);
        return;
    }
    if (!inicio && !sin_fin && frame >= fr_b) cerrar("fin del rango");
}

int gxdff_senal(int sig) {
    if (estado != ABIERTO) return 0;
    if (en_escritor) {
        if (sig == SIGTERM || sig == SIGINT) {
            senal = sig;
            return 1;
        }
        fprintf(stderr, "scon4: SCON4_GXFIFO_DFF: señal %d dentro del escritor: %s queda sin terminar\n", sig, ruta);
        estado = CERRADO;
        return 0;
    }
    cerrar(sig == SIGTERM ? "SIGTERM" : sig == SIGINT ? "SIGINT" : "señal");
    return 0;
}

/* «A-B», «A» o «A-»: números decimales sin signo */
static int leer_frames(const char* v) {
    char* e;
    unsigned long a, b;

    if (*v < '0' || *v > '9') return -1;
    a = strtoul(v, &e, 10);
    if (a > UINT32_MAX) return -1;
    if (*e == '\0') {
        fr_a = fr_b = (uint32_t)a;
        return 0;
    }
    if (*e != '-') return -1;
    v = e + 1;
    if (*v == '\0') {
        fr_a = (uint32_t)a, sin_fin = 1;
        return 0;
    }
    if (*v < '0' || *v > '9') return -1;
    b = strtoul(v, &e, 10);
    if (*e || b > UINT32_MAX || b < a) return -1;
    fr_a = (uint32_t)a, fr_b = (uint32_t)b;
    return 0;
}

int gxdff_entorno(void) {
    const char* v = getenv("SCON4_GXFIFO_DFF");
    const char* f = getenv("SCON4_GXFIFO_DFF_FRAMES");
    const char* lg = getenv("SCON4_GXFIFO_LOG");
    const char* pv = getenv("SCON4_GXFIFO_DFF_PREVIO");
    FILE* t;

    if (gxfifo_limite_modo() == GXFIFO_LIMITE_COPIA && gxfifo_por_frame()) {
        gxfifo_contexto(contexto);
        if (lg && *lg) /* sin registro, el contexto solo va en las líneas de stderr de los diagnósticos: sin nota */
            gxfifo_nota("RKO — T7.10: dos columnas más tras el hash, lógico escena: el frame lógico (0x80223460, la 1.ª columna "
                        "de SCON4_PAD_LOG) y la escena (0x80223470, la de PAD-ESCENA) al cerrar el frame (en su copia)");
    }
    if (!v || !*v) {
        if (f && *f) fprintf(stderr, "scon4: SCON4_GXFIFO_DFF_FRAMES sin SCON4_GXFIFO_DFF: no se vuelca nada\n");
        return 0;
    }
    if (gx_fifo.modo != GXFIFO_BUFER) {
        fprintf(stderr, "scon4: SCON4_GXFIFO_DFF necesita SCON4_GXFIFO=bufer (el escritor lee los bytes de cada frame)\n");
        return 2;
    }
    if (f && *f && leer_frames(f) != 0) {
        fprintf(stderr, "scon4: SCON4_GXFIFO_DFF_FRAMES: «%s» no vale (A-B, A o A-; frames desde 0)\n", f);
        return 2;
    }
    if (pv && *pv) { /* RKO (06/11/26 11:04) — T7.17 (B) */
        char* e;
        unsigned long n = strtoul(pv, &e, 10);
        if (*pv < '0' || *pv > '9' || *e || n > UINT32_MAX) {
            fprintf(stderr, "scon4: SCON4_GXFIFO_DFF_PREVIO: «%s» no vale (un número de frames)\n", pv);
            return 2;
        }
        previo = (uint32_t)n;
    }
    t = fopen(v, "wb"); /* para avisar ya de una ruta mala; el escritor lo vuelve a crear en el primer frame */
    if (!t) {
        fprintf(stderr, "scon4: SCON4_GXFIFO_DFF: no se puede crear %s\n", v);
        return 2;
    }
    fclose(t);
    if (gxfifo_diag_anadir(volcado) != 0) {
        fprintf(stderr, "scon4: SCON4_GXFIFO_DFF: no queda sitio para otro diagnóstico de gxfifo\n");
        return 2;
    }
    ruta = v;
    estado = POR_ABRIR;
    atexit(salir);
    if (gxfifo_limite_modo() == GXFIFO_LIMITE_PAD)
        fprintf(stderr, "scon4: SCON4_GXFIFO_DFF con SCON4_GXFIFO_LIMITE=pad: los frames del .dff son frames lógicos, no el "
                        "corte de Dolphin (la copia al XFB)\n");
    return 0;
}
