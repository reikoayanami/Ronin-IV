/* RKO (24/10/26 20:59) — T7.11: el visor 2D en directo (ADR 006 punto 15; docs/f7/mando.md §4.3): una ventana SDL3 con SDL_Renderer (vista
 * lateral sobre el eje P1→P2 con la altura, vista cenital x/z, cajas de golpe y esferas de recepción, panel de frame data y estado,
 * historial de entrada), solo con SDL3 (SCON4_SDL). Lo completa el agente de la ventana (V2); la API la decide él, avisando en
 * build/t711/AVISOS.md. Regla: dibuja en el host con SDL, NUNCA con las funciones GX del juego; no toca la RAM de consola.
 * RKO (24/10/26 21:10) — T7.11 (V2): la API. Tres piezas:
 *   1. el DIBUJO (visor2d_pintar): un VisorFrame (+ la frame data en vivo y el historial) en cualquier SDL_Renderer; lo usan la
 *      ventana, las capturas y el test, sin ventana ni juego;
 *   2. el HISTORIAL de entrada (VisorHist), de la columna `ent` de cada luchador, en notación numérica con su duración en frames;
 *   3. la VENTANA y el enganche con scon4-core (visor2d_abrir / visor2d_frame): la instantánea se toma una vez por frame lógico en
 *      el gancho del mando (port/src/os/pad.c llama a gos_visor_frame), en la pila del host, y la ventana se repinta ahí y en la
 *      pausa del port. SOLO LECTURA: visor_leer() y nada más del juego. */
#ifndef PORT_VISOR_VISOR2D_H
#define PORT_VISOR_VISOR2D_H

#include <SDL3/SDL.h>
#include <stddef.h>
#include <stdint.h>

#include "os/visor_data.h"
#include "os/visor_fd.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ capas ---- */
enum {
    VISOR_CAPA_CAJAS = 1,     /* cajas de golpe y esferas de recepción (F3; atajo «visor») */
    VISOR_CAPA_PANEL = 2,     /* panel de estado y frame data (F4; atajo «datos») */
    VISOR_CAPA_HISTORIAL = 4, /* historial de entrada (F5; atajo «entrada») */
    VISOR_CAPA_TODAS = 7,
    /* RKO (13/11/26 19:12) — T7.23: las capas de la extensión (visor_data.h, VisorExtra), FUERA de VISOR_CAPA_TODAS (lo de siempre no cambia):
     * solo con SCON4_VISOR_CAPAS=…,proyectiles / agarres (visor 2D) o las opciones del menú de entrenamiento (sobre la imagen) */
    VISOR_CAPA_PROY = 8,      /* A: cajas de los proyectiles (con VISOR_CAPA_CAJAS) */
    VISOR_CAPA_AGARRE = 16    /* B: agarres */
};

#define VISOR_W 1280 /* tamaño lógico de la vista (la ventana escala con letterbox) */
#define VISOR_H 720

/* ------------------------------------------------------------------ historial de entrada ---- */
#define VISOR_HIST_N 32
/* bits de `ent` que entran en el historial (tools/framedata/README.md, fd_entradas.py): 1 adelante, 2 atrás, 4 arriba, 8 abajo
 * (ya en espejo), 0x10 B, 0x20 A, 0x200 Y, 0x2000 X, 0x4000 Z, 0x800/0x1000 esquivas. Fuera: 0x80 y 0x400 (la guardia, que el
 * juego deriva de «atrás») y 0x100 (mira a la izquierda: no es una entrada). */
#define VISOR_HIST_MASCARA 0x7A3Fu
typedef struct VisorHistEnt {
    uint16_t ent;    /* ent & VISOR_HIST_MASCARA */
    uint32_t frames; /* cuántos frames seguidos lleva (o llevó) así */
} VisorHistEnt;
typedef struct VisorHist {
    uint32_t chr;     /* luchador al que pertenece (si cambia el ChrP o el personaje del hueco, se vacía) */
    int32_t pj;
    int n;            /* entradas válidas; e[0] es la más reciente */
    VisorHistEnt e[VISOR_HIST_N];
} VisorHist;
/* un frame más para los 12 huecos (f->n == 0: se vacían todos) */
void visor_hist_paso(VisorHist h[VISOR_NSLOT], const VisorFrame* f);
/* notación de una entrada: dirección en numérico (5 = neutro) + botones (A B X Y Z; «e1»/«e2» las esquivas): «6B», «2», «5AB» */
void visor_hist_nota(uint16_t ent, char* buf, size_t n);

/* ------------------------------------------------------------------ dibujo ---- */
/* cámara de la vista lateral (eje P1→P2 y escala): la lleva quien pinta frame a frame, para suavizar el zum */
typedef struct VisorCamara {
    int lista;
    float ax, az;   /* eje P1→P2 (unitario, en x/z) */
    float mx, mz;   /* punto medio */
    float escala;   /* px por unidad de la vista lateral (suavizada) */
    float escala_c; /* px por unidad de la cenital (también sigue a los dos luchadores) */
} VisorCamara;

typedef struct VisorVista {
    const VisorFrame* f;
    const VisorFd* fd;     /* NULL = sin frame data en vivo */
    const VisorHist* hist; /* VISOR_NSLOT historiales o NULL */
    unsigned capas;        /* VISOR_CAPA_* */
    int pausado;           /* rótulo «PAUSA» */
    const char* rotulo;    /* texto de la cabecera; NULL = nada */
    VisorCamara* cam;      /* NULL = se calcula en el momento, sin suavizar */
    const VisorExtra* x;   /* RKO (13/11/26 19:12) — T7.23 (A): proyectiles y agarres del mismo instante (NULL = nada; se pintan con VISOR_CAPA_PROY / _AGARRE) */
} VisorVista;

/* Pinta la vista entera en R, en coordenadas lógicas VISOR_W × VISOR_H (quien llama pone la presentación lógica o un objetivo
 * de ese tamaño). No toca nada del juego. Actualiza v->cam si no es NULL. */
void visor2d_pintar(SDL_Renderer* R, const VisorVista* v);
/* Líneas del panel del luchador i de v->f (las mismas que se pintan); devuelve cuántas */
int visor2d_panel(const VisorVista* v, int i, char lineas[][128], int max);
/* RKO (11/11/26 19:53) — T7.21a (C): el % de chakra que enseña el panel (0x3C00 = 100 %), para los paneles sobre la imagen (gfx/visor_paneles.cpp) */
int visor2d_chakra_pct(const VisorLuchador* l);
/* Colores (para las pruebas): del jugador (hueco), caja que golpea / ocupada, fondo */
SDL_Color visor2d_color_jugador(int hueco);
SDL_Color visor2d_color_caja(int golpea);
SDL_Color visor2d_color_fondo(void);
/* Proyección (para las pruebas): punto de mundo → píxel lógico en la vista lateral (cenital = 0) o en la cenital (1), con la
 * cámara de v (o la calculada si v->cam es NULL) */
void visor2d_proyectar(const VisorVista* v, int cenital, const float p[3], float* X, float* Y);
/* RKO (13/11/26 19:12) — T7.23 (A): la caja de un proyectil que golpea (rojo de la TOUCH del juego, 0xFF4040) */
SDL_Color visor2d_color_proy(void);
/* ¿golpea la caja de este luchador? (g_activo y g_aturd ≠ 0: fn_8003D548, como framedata.py) */
int visor2d_golpea(const VisorLuchador* l);

/* Captura de la vista a PNG con el renderizador por software (sin ventana ni SDL_Init); 0 = bien */
int visor2d_capturar(const VisorVista* v, const char* ruta);

/* ------------------------------------------------------------------ ventana y enganche (scon4-core) ---- */
typedef struct VisorOpciones {
    int ventana;          /* --visor / SCON4_VISOR=1: abrir la ventana */
    int vivo;             /* hay fuente «vivo» (--mando, SCON4_PAD_LIVE, SCON4_MANDO_VIRTUAL): la pausa, el avance, el ritmo y
                             los atajos del mando los lleva entrada_sdl (el visor se engancha con entrada_sdl_registrar_visor) */
    int ritmo;            /* limitador propio a 59,94 Hz sin «vivo»: -1 = por defecto (sí con ventana; no con --ventana) */
    const char* capturas; /* SCON4_VISOR_CAPTURAS=DIR: PNG de los frames de SCON4_VISOR_FRAMES (sin ventana si no hay --visor) */
    int (*leer)(VisorFrame* f); /* la lectura (visor_leer de os/visor_data.h): la pasa scon4-core, para que esta biblioteca no
                                   dependa de la RAM de consola (el test la enlaza sin el juego) */
    int (*leer_extra)(VisorExtra* x, const VisorFrame* f, unsigned que); /* RKO (13/11/26 19:12) — T7.23 (A): visor_leer_extra (NULL = sin extensión) */
} VisorOpciones;

/* Lee el entorno (SCON4_VISOR_RITMO, SCON4_VISOR_CAPAS, SCON4_VISOR_FRAMES, SCON4_VISOR_PREFIJO) y abre la ventana si se pide.
 * Desde main, en la pila del host, después de gmem_init y antes de arrancar el juego (antes de PADInit: así entrada_sdl ve la
 * ventana y lee su teclado). 0 = bien. */
int visor2d_abrir(const VisorOpciones* o);
/* El gancho: una vez por frame lógico, desde padr_hook (pad.c), ANTES de consumir la fila del mando. */
void visor2d_frame(void);
void visor2d_cerrar(void);
/* Para las pruebas: ¿sigue abierta la ventana?, las capas de ahora, pausas/avances propios y una copia de lo que muestra la
 * ventana (SDL_RenderReadPixels; NULL sin ventana; la libera quien llama con SDL_DestroySurface) */
int visor2d_ventana_abierta(void);
unsigned visor2d_capas(void);
void visor2d_contadores(unsigned* pausas, unsigned* avances);
SDL_Surface* visor2d_leer_ventana(void);

/* lo llama pad.c (port/src/os/pad.c) en su gancho si no es NULL; scon4-core lo pone a visor2d_frame */
extern void (*gos_visor_frame)(void);

#ifdef __cplusplus
}
#endif
#endif
