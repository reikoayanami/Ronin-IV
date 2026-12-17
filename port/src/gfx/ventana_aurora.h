/* RKO (22/10/26 19:11) — T7.2: adaptador C de aurora para ventana.c (ventana_aurora.cpp). Interno de port/src/gfx: el
 * resto del port no ve aurora (ADR 005). Todas se llaman desde el hilo principal y en la pila del host.
 * RKO (05/11/26 17:45) — T7.14 (B): rehecho para el bucle real: ventana.c (el lado del juego, C) recoge el frame en el cierre de
 * gxfifo y llama a va_frame con gos_host_call; ventana_aurora.cpp (el host, C++) lo traduce con gxtrad, lo presenta con aurora
 * (aurora_comun) y marca el ritmo. El diseño, en la cabecera de ventana.c. */
#ifndef SCON4_GFX_VENTANA_AURORA_H
#define SCON4_GFX_VENTANA_AURORA_H
#include <stdint.h>

#include "gxdec.h" /* GxMemView */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct VaOpciones {
    const char* datos;    /* carpeta de datos de aurora; NULL = <carpeta del ejecutable>/scon4-ventana */
    int oculta;           /* SCON4_VENTANA_OCULTA: la ventana se crea y no se muestra nunca */
    float escala;         /* SCON4_VENTANA_ESCALA: EFB de K × 640×480; 0 = el de la ventana */
    int ritmo;            /* SCON4_VENTANA_RITMO: limitador a 59,94 Hz por el retrace virtual */
    int asincrono;        /* SCON4_VENTANA_ASINCRONO: sin GX_AURORA_SET_DRAWS_BLOCKING */
    int visor;            /* el visor 2D comparte la cola de eventos de SDL */
    const char* capturas; /* SCON4_VENTANA_CAPTURAS (carpeta ya creada) o NULL */
    const char* lote;     /* SCON4_VENTANA_LOTE */
    const char* base;     /* SCON4_VENTANA_BASE (nombre de las capturas) */
    const char* tsv;      /* SCON4_VENTANA_TSV o NULL */
    int antiparpadeo;     /* RKO (06/11/26 16:54) — T7.17 (B): SCON4_VENTANA_ANTIPARPADEO: el filtro vertical de las copias (parche 0007) */
    int vsync;            /* RKO (11/11/26 14:16) — T7.20 (B): FIFO de aurora y limitar() por los vblank (vblank.c; ventana.c lo inicia) */
    int vivo;             /* RKO (11/11/26 19:55) — T7.21a (B): hay fuente «vivo» (--mando…): la capa de interfaz (sobre.h) tiene atajos, pausa y tarjetas */
} VaOpciones;

/* Un frame que se cierra (lo rellena el lado del juego; solo lectura para el host salvo `cerrar`). */
typedef struct VaFrame {
    uint32_t n;          /* llamadas desde el arranque: 0 = «# inicio» (hasta la primera copia, incluida) */
    int64_t copia;       /* el frame de SCON4_GXFIFO_LOG (número de copia al XFB desde 0); -1 en «# inicio» */
    uint32_t retrace;    /* VIGetRetraceCount(): el reloj virtual de VI al cerrar el frame */
    uint32_t logico;     /* frame lógico (0x80223460, 1.ª columna de SCON4_PAD_LOG) */
    int32_t escena;      /* escena del bucle de main (0x80223470) */
    const uint8_t* fifo; /* los bytes del frame tal cual (con la cola de GXCopyDisp), como los ve SCON4_GXFIFO_LOG */
    uint32_t len;
    GxMemView mem;       /* MEM1 desde GMEM_BASE */
    int cerrar;          /* salida: la ventana pide salir (cerrada por el usuario) */
} VaFrame;

/* aurora_initialize y lo demás (aurora_comun: carpeta de datos, oculta, escala, ajuste 4:3), gxtrad, el vigilante de eventos y las
 * capturas. Desde el hilo principal (pila del host) antes de gos_run_main. 0 = OK. */
int va_iniciar(const VaOpciones* op);

/* RKO (11/11/26 17:52) — T7.20 (ORQ): SCON4_VENTANA_ESPERA comprobada antes de cambiar el monitor (ventana.c; va_iniciar la vuelve a
 * leer). 0 = vale o no está; -1 con el mensaje en stderr. */
int va_leer_espera(void);

/* El frame (VaFrame*): eventos, gxtrad → aurora, captura, limitador y aurora_end_frame. En la pila del host (gos_host_call). */
void va_frame(void* frame);

/* Capturas pendientes, informe del ritmo (stderr y TSV) y aurora_shutdown. En la pila del host; arg sin usar. */
void va_terminar(void* arg);

/* RKO (11/11/26 19:55) — T7.21a (B): la capa de interfaz sobre la imagen (sobre.h, interfaz.h).
 * va_sobre: ¿está activa? (va_iniciar ya hecho; si no lo está, nada de lo de abajo se llama y la ventana va como antes).
 * va_pausa: un frame de PAUSA, desde el oyente de la pausa de entrada_sdl (interfaz.cpp), en la pila del host y con el juego
 * parado en su gancho del mando: eventos de la ventana, un frame de aurora SIN dibujos del juego que vuelve a presentar la última
 * imagen (la copia de pantalla guardada, GX_AURORA_PRESENT_COPY) con la interfaz encima, y nada más: ni gxtrad, ni el limitador,
 * ni una fila en el TSV. Devuelve 1 si la ventana pide salir (cerrada por el usuario).
 * va_pantalla_completa: el atajo «pantalla» (F11): alterna la pantalla completa de la ventana del juego; oculta, nada. */
int va_sobre(void);
int va_pausa(void);
/* RKO (12/12/26 12:49) — T10.10: un frame como el de la pausa (eventos; la última imagen si la hay, si no la pantalla borrada) con dibujar(ctx)
 * encima (ImGui), para las pantallas de la red (red_pantalla.cpp). En la pila del host. 1 si la ventana pide salir. */
int va_espera(void (*dibujar)(void*), void* ctx);
void va_pantalla_completa(void);

#ifdef __cplusplus
}
#endif
#endif
