/* RKO (24/10/26 21:13) — T7.11 (V3): lo que visor_fd calcula además de VisorFdMov, con las columnas de `framedata.py --detalle`. NO es parte
 * del contrato de os/visor_fd.h (que no cambia): lo usa test_visor_fd.c para comparar cada ejecución con framedata.py y lo puede usar quien
 * quiera un historial (el gancho avisa de cada movimiento cuando ya no le falta nada, también de los que un movimiento más nuevo tapó antes
 * de acabar). C99 puro. */
#ifndef PORT_OS_VISOR_FD_INTERNO_H
#define PORT_OS_VISOR_FD_INTERNO_H

#include "os/visor_fd.h"

enum { /* columna «resultado» de framedata.py (sin el «*» de los golpes ajenos, que va en VisorFdExtra.propio) */
    VFD_RES_AIRE, VFD_RES_GOLPE, VFD_RES_BLOQUEO, VFD_RES_OTRO, VFD_RES_AGARRE, VFD_RES_DANO, VFD_RES_CORTADA
};

typedef struct VisorFdExtra {
    int32_t total;         /* «total» (VISOR_FD_NADA si no hay) */
    int32_t cadena;        /* «cadena»: acción que siguió antes de volver a estar libre (VISOR_FD_NADA si no) */
    int resultado;         /* VFD_RES_* */
    int propio;            /* 1 = todos los golpes de la caja propia (sin «*») */
    int32_t primer_golpe;  /* «primer_golpe» (kk del primer golpe) */
    int32_t guardia_rival; /* «guardia_rival» */
    int32_t hitstun, blockstun; /* del último golpe (+0x2E4/+0x2D8 del rival) */
    int32_t inactivo;      /* «inactivo»: primer frame libre del rival − frame del último golpe */
    int32_t derribo;       /* «derribo» (0/1; VISOR_FD_NADA si el rival no volvió a estar libre) */
    int32_t g_aturd;       /* «g_aturd» (de la primera fila con la caja activa o de la primera de la acción), siempre */
    int32_t dur;           /* «dur» (filas de la ejecución) */
    int32_t n_golpes;
    int visible_al_cerrar; /* era el que publicaba visor_fd_ultimo() cuando se cerró */
} VisorFdExtra;

typedef void (*VisorFdCierre)(void* ctx, int hueco, const VisorFdMov* m, const VisorFdExtra* x);

/* cb(ctx, …) por cada movimiento (solo ataques, como la tabla) cuando ya no le falta nada; NULL lo quita */
void visor_fd_al_cerrar(VisorFd* s, VisorFdCierre cb, void* ctx);

#endif
