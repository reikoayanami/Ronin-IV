/* RKO (05/11/26 14:41) — T7.13 (A): la pila del host de hsdview (hsdv_interno.h).
 * RKO (05/11/26 17:43) — T7.14 (A): la pila ucontext provisional de T7.13 la sustituye gos_host_call (os/gos_host.h): una corrutina del
 * host del SO del port con 8 MiB de pila en el montón del host (GOS_HOST_PILA, lo mismo que medía esta), sin ucontext y en todas
 * las plataformas (ADR 005). Ya no hace falta prepararla antes de PPC_SET_NI(1): gos_host_call quita el «flush to zero» del
 * modo NI al entrar en el host y el juego recupera el suyo al volver (antes, getcontext guardaba el entorno de coma flotante que
 * hubiera al prepararla, y por eso hsdv.c la preparaba antes del modo NI). */
#include "hsdv_interno.h"

#include "os/gos_host.h"

void hsdv_pila_llamar(void (*fn)(void*), void* arg) { gos_host_call(fn, arg); }
