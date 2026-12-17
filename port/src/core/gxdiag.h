/* RKO (23/10/26 21:11) — T7.8: diagnóstico de la FIFO de GX en scon4-core (SCON4_GXFIFO_GXDEC=1; gxdiag.c). */
#ifndef PORT_CORE_GXDIAG_H
#define PORT_CORE_GXDIAG_H

/* Lee SCON4_GXFIFO_GXDEC (0 o vacía: nada; 1: gxdec por frame). Llamar después de gxfifo_entorno(): con 1 necesita
 * SCON4_GXFIFO=bufer. Devuelve 0, o 2 con un mensaje en stderr. */
int gxdiag_entorno(void);

#endif
