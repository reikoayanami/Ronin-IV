/* RKO (05/11/26 17:41) — T7.14 (A): la llamada en la pila del host (contrato en os/gos_host.h; imagen.md §3.5; ADR 006 punto 2).
 *
 * Una sola corrutina del host para todo el proceso (`pila`), con GOS_HOST_PILA bytes de pila en el montón del host
 * (coro_create_host: mmap con página de guarda, fuera de la RAM de consola), creada en la primera llamada desde un hilo del juego.
 * Corre un bucle: ejecuta el pedido (fn, arg) y devuelve el control a la corrutina que llamó con el mismo coro_switch_to del
 * planificador (coro.h). Sustituye a las tres pilas ucontext provisionales de T7.2-T7.13 (gfx/ventana.c, input/pila_host.c y
 * hsdview/hsdv_pila.c) y no tiene nada de x86 ni de Linux: lo de cada arquitectura está en coro_*.S/coro.c (ADR 005).
 *
 * Cuándo se cambia de pila. coro_actual() dice qué corrutina corre: si es un hilo del juego (pila en la RAM de consola,
 * stack_lo ≠ 0), se cambia a la del host; si no (la pila propia del hilo del sistema —el host antes o después de gos_run_main, o
 * cualquier hilo del sistema que no sea el del juego— o la propia corrutina del host: llamada reentrante), fn se llama allí mismo.
 * Lo mismo responde gos_en_host(). Como fn no puede volver a entrar en el juego, solo hay un pedido en curso a la vez.
 *
 * Coma flotante. coro_switch guarda y repone el entorno de cada corrutina (en x86-64, MXCSR y la palabra de control x87): el del
 * juego vuelve intacto al regresar, con sus banderas, y lo que haga el host con el suyo se queda en la corrutina del host. El de
 * la corrutina del host se fija una vez, al empezar: el del hilo que la crea (lo hereda, como toda corrutina) SIN el «flush to
 * zero» del modo NI (coro_ftz(0)). Es el del hilo principal antes de PPC_SET_NI(1), porque el port no toca del entorno de
 * coma flotante más que el FTZ (PPC_SET_NI es lo único que lo cambia; el juego no fija el redondeo). En la llamada directa desde
 * la pila propia del hilo, el FTZ se quita y se repone alrededor de fn (el host después de PPC_SET_NI(1) también lo tiene).
 *
 * Determinismo. Nada de aquí lee ni escribe el tiempo virtual, la planificación del SO del port ni la RAM de consola: con las
 * mismas entradas, la simulación es la misma con llamadas o sin ellas (lockstep L1; test_gos_host lo comprueba). Lo único que
 * queda en la pila del juego es lo de cualquier cambio de hilo del SO del port: el marco de gos_host_call y los registros que
 * guarda coro_switch (menos de 200 bytes), y, en la primera llamada, el de crear la corrutina (memset, mmap y mprotect).
 *
 * Coste: dos coro_switch por llamada, ~24 ns en el EtrOS (test_gos_host lo mide); nada frente a un frame. */
#include "os/gos_host.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "coro.h"

static Coro pila;         /* la corrutina del host (pila en el montón del host) */
static int lista;
static Coro* vuelta;      /* la corrutina del juego que espera el pedido en curso */
static void (*pedido_fn)(void*);
static void* pedido_arg;

static void bucle(void* arg) {
    (void)arg;
    coro_ftz(0); /* el entorno del host: coro_switch lo conserva en esta corrutina de una llamada a otra */
    for (;;) {
        pedido_fn(pedido_arg);
        coro_switch_to(&pila, vuelta);
    }
}

int gos_en_host(void) {
    const Coro* c = coro_actual();

    return !c || !c->stack_lo;
}

/* RKO (08/12/26 11:27) — T9.15 (A): la reserva al arrancar (gos_host.h). En la Vita la pila sale de la zona del host (plataforma.c) y se pinta: el fondo
 * (GUARDA_HOST) es la guarda que comprueba gos_host_guarda_ok y el resto da el máximo usado (gos_host_pila_usada). El marco inicial de
 * coro_create_host está en lo alto: se pinta solo hasta PINTA_TOPE bytes por debajo. En el PC no se pinta (el mmap no ocupa hasta que se toca). */
#define PINTA 0xA5u
#define GUARDA_HOST 0x1000u
#define PINTA_TOPE 256u
static unsigned char* pila_lo; /* Vita: el fondo de la pila del host (pintado) y su tamaño */
static unsigned pila_n;

int gos_host_preparar(char* msg, unsigned len) {
    if (lista) {
        if (msg && len) snprintf(msg, len, "pila del host ya reservada");
        return 0;
    }
    if (coro_create_host(&pila, bucle, NULL, NULL, GOS_HOST_PILA) != 0) {
        if (msg && len) snprintf(msg, len, "no se puede reservar la pila del host (%u KiB)", GOS_HOST_PILA >> 10);
        return -1;
    }
#if defined(__vita__)
    {
        /* coro_create_host: el tope, alineado a 16, en mem + n (n = GOS_HOST_PILA + 4 KiB, redondeado); el fondo, host_mem */
        unsigned char* lo = (unsigned char*)pila.host_mem;
        unsigned n = (unsigned)(GOS_HOST_PILA + 0x1000u);
        memset(lo, PINTA, n - PINTA_TOPE);
        pila_lo = lo;
        pila_n = n;
    }
#endif
    lista = 1;
    if (msg && len) snprintf(msg, len, "pila del host reservada al arrancar: %u KiB", GOS_HOST_PILA >> 10);
    return 0;
}

unsigned gos_host_pila_usada(void) {
    unsigned i;
    if (pila_lo == NULL) return 0;
    for (i = GUARDA_HOST; i < pila_n - PINTA_TOPE && pila_lo[i] == PINTA; i++) {}
    return pila_n - i;
}

int gos_host_guarda_ok(void) {
    unsigned i;
    if (pila_lo == NULL) return 1;
    for (i = 0; i < GUARDA_HOST; i++)
        if (pila_lo[i] != PINTA) return 0;
    return 1;
}

void gos_host_call(void (*fn)(void*), void* arg) {
    Coro* c = coro_actual();

    if (!c || !c->stack_lo) { /* ya en una pila del host */
        int ftz = coro_ftz(0);

        fn(arg);
        coro_ftz(ftz);
        return;
    }
    if (!lista) {
#if defined(__vita__)
        /* RKO (08/12/26 11:27) — T9.15 (A): en la Vita, nunca en la primera llamada (gos_host_preparar al arrancar) */
        fprintf(stderr, "gos: gos_host_call sin gos_host_preparar (la pila del host se reserva al arrancar)\n");
        abort();
#else
        char msg[160];
        /* Sin plan B: llamar en la pila del juego dejaría marcos del host en la RAM de consola (rompe el lockstep sin avisar). */
        if (gos_host_preparar(msg, sizeof msg) != 0) {
            fprintf(stderr, "gos: %s\n", msg);
            abort();
        }
#endif
    }
    pedido_fn = fn;
    pedido_arg = arg;
    vuelta = c;
    coro_switch_to(c, &pila);
}
