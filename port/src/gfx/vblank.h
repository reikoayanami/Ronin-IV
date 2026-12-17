/* RKO (11/11/26 14:17) — T7.20 (B): el ritmo con vsync (FIFO de aurora) con el monitor a 59,94 Hz: el reloj virtual de VI atado a
 * los vblank del monitor. Lo usa el limitador de ventana_aurora.cpp (limitar) cuando SCON4_VENTANA_VSYNC está en marcha (ventana.c,
 * USO); el porqué completo está en vblank.c («POR QUÉ ASÍ»).
 *
 * RANURAS. Cada vblank del monitor es una ranura. La copia del retrace virtual r va en la ranura n0 + (r − r0) (n0 y r0 se fijan al
 * anclar) y se presenta en el instante D(n) = V(n) − margen, siendo V(n) el vblank previsto de esa ranura (el último vblank medido
 * + (n − su número) · periodo). Así:
 *  - una copia por retrace (lo normal): una por ranura, cada frame del juego se ve exactamente un refresco, al ritmo REAL del
 *    monitor (59,94 Hz ≈ 59,9401: unos ppm de diferencia, que no se acumulan como desfase porque la ranura es la verdad);
 *  - retraces sin copia (cargas): ranuras vacías, el monitor repite la imagen como el VI de la consola, y la carga dura lo mismo;
 *  - otra copia en el mismo retrace: FIFO la enseñaría un refresco de todas formas, así que va a la ranura siguiente y el reloj se
 *    corre una ranura (en vez de encolarla, que dejaría un frame más de latencia para siempre);
 *  - copia tarde (pasada su ranura más la tolerancia, margen/4): a la primera ranura que aún alcanza y el reloj se corre esas
 *    ranuras (el monitor repite la anterior: un tirón visible, inevitable); a más de 2 ranuras se reancla.
 * FUENTES del vblank: VB_DRM (el CRTC del conector en /dev/dri/cardN: DRM_IOCTL_CRTC_GET_SEQUENCE, solo lectura, sin ser maestro)
 * o VB_RELOJ (sin DRM: ranuras sintéticas a 1001/60000 s desde el primer frame; la fase con el monitor real es la que toque y
 * deriva unos ppm: un tirón cada muchos minutos). */
#ifndef SCON4_GFX_VBLANK_H
#define SCON4_GFX_VBLANK_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum VbFuente { VB_NINGUNA = 0, VB_DRM = 1, VB_RELOJ = 2 } VbFuente;

typedef struct VbDecision {
    int64_t objetivo; /* instante (CLOCK_MONOTONIC, ns) en que presentar: D(ranura); si ya pasó (dentro de la tolerancia), ya */
    int64_t vblank;   /* V(ranura): el vblank previsto */
    int64_t ranura;   /* número de ranura desde la del primer frame */
    int32_t salto;    /* ranuras que se ha corrido el reloj en este frame (otra copia en el mismo retrace o tarde) */
    uint8_t reancla;  /* ancla nueva: primer frame, retrace hacia atrás o más de 2 ranuras tarde */
} VbDecision;

/* El núcleo, puro (sin reloj ni DRM: lo prueba test_monitor). */
typedef struct VbEstado {
    int64_t margen, tol; /* ns: presentar en V − margen; se da por llegado hasta V − margen + tol */
    int anclado;
    uint32_t r0, r_ult;
    int64_t n0, n_ult, n_primera;
    uint64_t frames, mismo, tarde, saltos, reanclas, huecos;
} VbEstado;
/* Con el último vblank medido (su número seq y su instante t_seq, ns) y el periodo (ns), la ranura del retrace y su instante. */
void vb_decidir(VbEstado* e, uint32_t retrace, int64_t ahora, int64_t seq, int64_t t_seq, double periodo, VbDecision* d);

/* Arranque: DRM sobre el conector (el nombre del monitor en Hyprland: «DP-3») si se pide y se puede; si no, el reloj (con aviso).
 * margen_ns: SCON4_VENTANA_VSYNC_MARGEN. Devuelve la fuente en uso. */
VbFuente vb_iniciar(VbFuente quiero, const char* conector, int64_t margen_ns);
VbFuente vb_fuente(void);
/* La decisión del frame (en el limitador, con el reloj ya leído). */
void vb_limite(uint32_t retrace, int64_t ahora, VbDecision* d);
/* Una línea a stderr: fuente, periodo medido (Hz y ppm frente a 59,9401), margen y contadores. */
void vb_informe(void);
void vb_cerrar(void);
/* Periodo medido del monitor (ns; 0 si no hay DRM): para el informe y las pruebas. */
double vb_periodo(void);

#ifdef __cplusplus
}
#endif
#endif
