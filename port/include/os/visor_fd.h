/* RKO (24/10/26 20:59) — T7.11: frame data EN VIVO (arranque, activos, recuperación y ventaja del último movimiento de cada luchador), a partir
 * de la secuencia de VisorFrame (visor_data.h). CONTRATO del orquestador: no cambiar la API sin avisar en build/t711/AVISOS.md.
 * Las reglas son las de tools/framedata/framedata.py (la tabla de la subpágina de frame data del manual): con los mismos frames,
 * las mismas cifras. C99 puro, sin nada del juego ni del host (también para la Vita). Solo lee VisorFrame: no toca la consola. */
#ifndef PORT_OS_VISOR_FD_H
#define PORT_OS_VISOR_FD_H

#include <stdint.h>

#include "os/visor_data.h"

#define VISOR_FD_NADA INT32_MIN /* campo sin valor (no golpeó, no se bloqueó, aún en curso…) */

typedef struct VisorFdMov {
    int valido;              /* hay un movimiento medido (o en curso) en este hueco */
    int en_curso;            /* 1 mientras el movimiento no ha terminado (las cifras que faltan, VISOR_FD_NADA) */
    uint32_t frame_ini;      /* frame (VisorFrame.frame) en que empezó */
    int32_t accion;          /* acción (curso) */
    char nota[8];            /* notación numérica según la entrada que lo provocó (5A, 2B, 6X, j.B…); "" si no se sabe */
    int32_t arranque, activos, recuperacion; /* frames, con las definiciones de framedata.py */
    int32_t ventaja;         /* frames sobre el rival al terminar (golpe o bloqueo); VISOR_FD_NADA si no tocó */
    int golpeo, bloqueado;   /* 0/1 */
    int32_t dano, aturd;     /* daño y aturdimiento de la caja que tocó; VISOR_FD_NADA si no */
} VisorFdMov;

typedef struct VisorFd VisorFd; /* opaco */

VisorFd* visor_fd_nuevo(void);
void visor_fd_libera(VisorFd* s);
/* un frame más, en orden (los frames sin combate, f->n = 0, reinician lo que haga falta) */
void visor_fd_paso(VisorFd* s, const VisorFrame* f);
/* el último movimiento medido (o en curso) del hueco h (0-11); nunca NULL (valido = 0 si no hay) */
const VisorFdMov* visor_fd_ultimo(const VisorFd* s, int h);

#endif
