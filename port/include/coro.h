/* RKO (26/09/26 13:00) — T4.4: corrutinas cooperativas deterministas para los hilos del SO de la consola.
 * Las pilas viven en la RAM de consola (0x81800000-0x82000000, gstack_*): así la dirección de una variable local es
 * una dirección de consola válida (GADDR/DP_SET la aceptan) y el código del host (libc, UBSan) tiene pila de sobra
 * sin pisar las pilas pequeñas que el juego reserva para sus hilos. Cada pila lleva una página de guarda. */
#ifndef PORT_CORO_H
#define PORT_CORO_H
#include <stddef.h>
#include <stdint.h>

typedef void (*CoroFn)(void* arg);

typedef struct Coro {
    void* sp;           /* rsp guardado mientras no se ejecuta */
    uint32_t stack_lo;  /* dirección de consola de la pila (0 = pila del host: el hilo del host o coro_create_host) */
    uint32_t stack_size;
    CoroFn fn;
    void* arg;
    int finished;
    struct Coro* on_finish; /* a quién se cede al terminar */
    void* host_mem;     /* RKO (05/11/26 17:41) — T7.14 (A): coro_create_host: la pila en el montón del host (con su guarda) */
    size_t host_len;
} Coro;

#define CORO_STACK_SIZE 0x40000u /* 256 KiB por hilo (+4 KiB de guarda): 31 hilos en 8 MiB */

void coro_init_host(Coro* self);  /* representa el hilo del host que llama */
int coro_create(Coro* c, CoroFn fn, void* arg, Coro* on_finish); /* 0 = OK; reserva pila con gstack_alloc */
#if defined(__vita__)
/* RKO (07/11/26 17:26) — T7.12b (A): zona (dentro de la pila del hilo) de la que coro_create_host toma sus pilas en la Vita */
void coro_fijar_zona_host(void* p, size_t n);
#endif
void coro_destroy(Coro* c);       /* libera la pila (no puede ser la corrutina en curso) */
void coro_switch_to(Coro* from, Coro* to);

/* RKO (05/11/26 17:41) — T7.14 (A): lo que necesita gos_host_call (os/gos_host.h, imagen.md §3.5).
 * coro_create_host: como coro_create, pero con una pila de `size` bytes en el MONTÓN DEL HOST (fuera de la RAM de consola, con
 *   página de guarda), para el código del host (aurora, SDL) que no puede dejar sus marcos en las pilas del juego. stack_lo = 0.
 *   El entorno de coma flotante inicial es el de quien la crea (como coro_create); quien la usa fija el suyo al empezar.
 * coro_actual: la corrutina que corre en este hilo del sistema (la última a la que se cambió con coro_switch_to, o la on_finish
 *   de una que terminó); NULL = en la pila propia del hilo (ningún cambio aún, o de vuelta en un Coro de coro_init_host).
 *   Por hilo del sistema (TLS). */
int coro_create_host(Coro* c, CoroFn fn, void* arg, Coro* on_finish, size_t size);
Coro* coro_actual(void);
/* El «flush to zero» del entorno de coma flotante del hilo que llama (lo que pone PPC_SET_NI para FPSCR.NI, gos.c), sin tocar
 * nada más; devuelve el estado anterior. Aquí por ser de la CPU (MXCSR, FPCR o FPSCR); gos_host_call lo quita en el host. */
int coro_ftz(int on);

/* Pilas en la ventana 0x81800000-0x82000000 */
uint32_t gstack_alloc(void);       /* 0 si no quedan huecos */
void gstack_free(uint32_t stack_lo);
unsigned gstack_in_use(void);
#endif
