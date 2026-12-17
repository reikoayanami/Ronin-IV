/* RKO (26/09/26 13:05) — T4.4: corrutinas sobre coro_x86_64.S y pilas en la RAM de consola.
 * RKO (05/11/26 17:41) — T7.14 (A): + coro_create_host (pila en el montón del host, para gos_host_call) y coro_actual.
 * RKO (07/11/26 12:29) — T7.12b (A): un coro_*.S por arquitectura (x86-64, i386; ARMv7 la de la Vita, de C) y su marco inicial aquí
 * (marco_inicial); en la Vita, sin mprotect ni mmap de usuario: pilas sin página de guarda y la del host con malloc. */
#include "coro.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if !defined(__vita__)
#include <sys/mman.h>
#endif

#include "guestmem.h"

void coro_switch(void** save_sp, void* load_sp);
void coro_trampoline(void);

#define GUARD      0x1000u
#define SLOT       (CORO_STACK_SIZE + GUARD)
#define STACK_END  (GMEM_STACK_BASE + (GMEM_MAP_SIZE - GMEM_MEM1_SIZE))
#define NSLOTS     ((STACK_END - GMEM_STACK_BASE) / SLOT)

static unsigned char used[NSLOTS];

/* RKO (05/11/26 17:41) — T7.14 (A): la corrutina en curso (coro_actual). Por hilo del sistema: las corrutinas de un hilo no
 * pasan a otro, y un hilo del host que nunca cambia de corrutina (los de aurora o Mesa) ve NULL. */
static _Thread_local Coro* actual;
/* NULL para el Coro de coro_init_host (la pila propia del hilo): así nunca queda apuntando a uno que ya no existe */
static Coro* con_pila(Coro* c) { return c && (c->stack_lo || c->host_mem) ? c : NULL; }

uint32_t gstack_alloc(void) {
    for (unsigned i = 0; i < NSLOTS; i++) {
        if (used[i]) continue;
        uint32_t base = GMEM_STACK_BASE + i * SLOT;
        /* página de guarda abajo: un desbordamiento da SIGSEGV en vez de pisar la pila vecina (la Vita no tiene mprotect) */
#if !defined(__vita__)
        if (mprotect(gmem_host(base), GUARD, PROT_NONE) != 0) return 0;
#endif
        used[i] = 1;
        return base + GUARD;
    }
    return 0;
}

void gstack_free(uint32_t stack_lo) {
    unsigned i = (stack_lo - GUARD - GMEM_STACK_BASE) / SLOT;
    if (i >= NSLOTS || !used[i]) {
        fprintf(stderr, "gstack_free: pila 0x%08X no reservada\n", stack_lo);
        abort();
    }
#if !defined(__vita__)
    mprotect(gmem_host(stack_lo - GUARD), GUARD, PROT_READ | PROT_WRITE);
#endif
    used[i] = 0;
}

unsigned gstack_in_use(void) {
    unsigned n = 0;
    for (unsigned i = 0; i < NSLOTS; i++) n += used[i];
    return n;
}

void coro_init_host(Coro* self) {
    memset(self, 0, sizeof(*self));
}

/* coro_trampoline llama a run(r13) y, cuando vuelve, a coro_finished(r13); r13 = Coro*. */
__attribute__((noreturn)) void coro_finished(void* arg);
static void run(void* arg) {
    Coro* c = arg;
    c->fn(c->arg);
}

/* Marco inicial que coro_switch "restaura" en la pila que acaba en `top` (alineado a 16). Uno por arquitectura, a juego con
 * su coro_*.S (T7.12b). */
static void marco_inicial(Coro* c, uintptr_t top) {
#if defined(__x86_64__) && defined(_WIN32)
    /* RKO (11/12/26 18:39) — T10.1 (F10, ADR 009): coro_x86_64_win.S (ABI Microsoft x64). Desde top hacia abajo: [0: la vuelta falsa del
     * trampolín][coro_trampoline][rbp][rbx][rdi][rsi][r12=run][r13=c][r14][r15][DeallocationStack][StackLimit][StackBase][176 bytes:
     * mxcsr|fcw, relleno, xmm6-15 a 0]. Tras el ret, rsp = top - 8 (≡ 8 mód 16, como al entrar en una función). Los límites del TEB: la
     * pila de la corrutina (por encima de su guarda) y, para DeallocationStack, el principio de la reserva (la guarda incluida). */
    uintptr_t lo, reserva;
    if (c->stack_lo) {
        lo = (uintptr_t)gmem_host(c->stack_lo);
        reserva = lo - GUARD;
    } else {
        reserva = (uintptr_t)c->host_mem;
        lo = reserva + GUARD;
    }
    uint64_t* sp = (uint64_t*)top;
    *--sp = 0;                          /* vuelta de coro_trampoline: 0 = fin de la pila para el desenrollador */
    *--sp = (uint64_t)(uintptr_t)coro_trampoline;
    *--sp = 0;                          /* rbp */
    *--sp = 0;                          /* rbx */
    *--sp = 0;                          /* rdi */
    *--sp = 0;                          /* rsi */
    *--sp = (uint64_t)(uintptr_t)run;   /* r12: función que llama el trampolín */
    *--sp = (uint64_t)(uintptr_t)c;     /* r13: su argumento (la corrutina) */
    *--sp = 0;                          /* r14 */
    *--sp = 0;                          /* r15 */
    *--sp = (uint64_t)reserva;          /* DeallocationStack (gs:0x1478) */
    *--sp = (uint64_t)lo;               /* StackLimit (gs:0x10) */
    *--sp = (uint64_t)top;              /* StackBase (gs:0x08) */
    sp -= 176 / 8;
    memset(sp, 0, 176);
    unsigned short fcw;                 /* MXCSR y x87 heredados de quien crea la corrutina, como en System V */
    __asm__ volatile("fnstcw %0" : "=m"(fcw));
    sp[0] = (uint64_t)__builtin_ia32_stmxcsr() | ((uint64_t)fcw << 32);
    c->sp = sp;
#elif defined(__x86_64__)
    /* [mxcsr|fcw][r15][r14][r13][r12][rbx][rbp][ret=coro_trampoline].
     * Tras el ret, rsp queda alineado a 16 justo antes del call de coro_trampoline (ABI System V). */
    uint64_t* sp = (uint64_t*)(top - 8);
    *sp = (uint64_t)(uintptr_t)coro_trampoline;
    *--sp = 0;                          /* rbp */
    *--sp = 0;                          /* rbx */
    *--sp = (uint64_t)(uintptr_t)run;   /* r12: función que llama el trampolín */
    *--sp = (uint64_t)(uintptr_t)c;     /* r13: su argumento (la corrutina) */
    *--sp = 0;                          /* r14 */
    *--sp = 0;                          /* r15 */
    /* MXCSR y palabra de control x87 heredados de quien crea la corrutina (como la FPU perezosa del SDK, que deja al
     * hilo nuevo con el FPSCR del último usuario de la FPU): así el modo NI/FTZ de OSInit llega a todos los hilos. */
    unsigned short fcw;
    __asm__ volatile("fnstcw %0" : "=m"(fcw));
    *--sp = (uint64_t)__builtin_ia32_stmxcsr() | ((uint64_t)fcw << 32);
    c->sp = sp;
#elif defined(__i386__)
    /* RKO (07/11/26 12:29) — T7.12b (A): coro_i386.S (cdecl, Linux -m32). [mxcsr][fcw][edi][esi][ebx][ebp][ret=coro_trampoline], con
     * esi = función y edi = argumento. El ret deja esp = top (múltiplo de 16) y el trampolín reserva 12 + 4 (el argumento), así que
     * esp vuelve a ser múltiplo de 16 en su call, como pide el ABI i386 de Linux. MXCSR y x87 heredados, como en x86-64. */
    uint32_t* sp = (uint32_t*)(top - 4);
    unsigned short fcw;
    *sp = (uint32_t)(uintptr_t)coro_trampoline;
    *--sp = 0;                          /* ebp */
    *--sp = 0;                          /* ebx */
    *--sp = (uint32_t)(uintptr_t)run;   /* esi: función que llama el trampolín */
    *--sp = (uint32_t)(uintptr_t)c;     /* edi: su argumento (la corrutina) */
    __asm__ volatile("fnstcw %0" : "=m"(fcw));
    *--sp = fcw;
    *--sp = __builtin_ia32_stmxcsr();
    c->sp = sp;
#elif defined(__arm__)
    /* RKO (07/11/26 12:33) — T7.12b (C): coro_armv7.S (AAPCS, la Vita). 104 bytes de sp hacia arriba: [d8-d15][fpscr][r4-r11][lr], que
     * coro_switch saca con vpop {d8-d15}; pop {r3-r11, lr} (el FPSCR va en r3); vmsr fpscr, r3; bx lr. lr = coro_trampoline (en
     * modo ARM: bit 0 a 0), r4 = la función, r5 = su argumento. top - 104 es múltiplo de 8 (top lo es de 16): el sp del trampolín
     * queda en top, alineado como pide el AAPCS. FPSCR heredado de quien crea la corrutina (FZ = modo NI, como el MXCSR en x86). */
    uint32_t* sp = (uint32_t*)(top - 104);
    unsigned fpscr;
    memset(sp, 0, 104);                         /* d8-d15 (palabras 0-15), r6-r11 */
    __asm__ volatile("vmrs %0, fpscr" : "=r"(fpscr));
    sp[16] = fpscr;                             /* r3 → FPSCR */
    sp[17] = (uint32_t)(uintptr_t)run;          /* r4: función que llama el trampolín */
    sp[18] = (uint32_t)(uintptr_t)c;            /* r5: su argumento (la corrutina) */
    sp[25] = (uint32_t)(uintptr_t)coro_trampoline; /* lr */
    c->sp = sp;
#else
#error "coro.c: falta el marco inicial de esta arquitectura (un coro_*.S por arquitectura, ADR 005)"
#endif
}

int coro_create(Coro* c, CoroFn fn, void* arg, Coro* on_finish) {
    memset(c, 0, sizeof(*c));
    c->stack_lo = gstack_alloc();
    if (!c->stack_lo) return -1;
    c->stack_size = CORO_STACK_SIZE;
    c->fn = fn;
    c->arg = arg;
    c->on_finish = on_finish;
    marco_inicial(c, (uintptr_t)gmem_host(c->stack_lo + c->stack_size));
    return 0;
}

/* RKO (05/11/26 17:41) — T7.14 (A): pila del host para gos_host_call. mmap y no malloc: la reserva de varios MiB no ocupa
 * memoria hasta que se toca (aurora usa una fracción) y la página de guarda de abajo convierte un desbordamiento en SIGSEGV
 * en vez de pisar el montón. Como el resto de este fichero, de POSIX; en Windows (F9) irá VirtualAlloc + PAGE_GUARD, y en la
 * Vita su asignador de bloques, junto al coro_*.S de cada uno (ADR 005). */
#if defined(__vita__)
/* RKO (07/11/26 17:26) — T7.12b (A): zona de pila del host para coro_create_host en la Vita (dentro de la pila del hilo; reserva sin devolución) */
static unsigned char* zona_host;
static size_t zona_host_n, zona_host_usado;
void coro_fijar_zona_host(void* p, size_t n) {
    zona_host = (unsigned char*)p;
    zona_host_n = n;
    zona_host_usado = 0;
}
#endif

int coro_create_host(Coro* c, CoroFn fn, void* arg, Coro* on_finish, size_t size) {
    size_t len = ((size + GUARD - 1) & ~(size_t)(GUARD - 1)) + GUARD;
    void* mem;

    memset(c, 0, sizeof(*c));
#if defined(__vita__)
    /* T7.12b (A): la Vita, sin mmap ni guarda; el tope, alineado a 16 (malloc da 8).
     * RKO (07/11/26 17:26) — T7.12b (A): si la plataforma fijó una zona dentro de la pila del hilo (coro_fijar_zona_host), de ahí: el kernel mata la
     * aplicación si el SP está fuera de la pila registrada del hilo en cualquier entrada asíncrona, no solo en las llamadas al sistema. */
    if (zona_host != NULL) {
        size_t n = (len + 15) & ~(size_t)15;
        if (zona_host_usado + n > zona_host_n) return -1;
        mem = zona_host + zona_host_usado;
        zona_host_usado += n;
        c->host_mem = mem;
        c->host_len = 0; /* 0 = de la zona: coro_destroy no lo libera */
        c->fn = fn;
        c->arg = arg;
        c->on_finish = on_finish;
        marco_inicial(c, ((uintptr_t)mem + n) & ~(uintptr_t)15);
        return 0;
    }
    mem = malloc(len + 16);
    if (mem == NULL) return -1;
    c->host_mem = mem;
    c->host_len = len;
    c->fn = fn;
    c->arg = arg;
    c->on_finish = on_finish;
    marco_inicial(c, ((uintptr_t)mem + len) & ~(uintptr_t)15);
    return 0;
#else
    mem = mmap(NULL, len, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mem == MAP_FAILED) return -1;
    if (mprotect(mem, GUARD, PROT_NONE) != 0) {
        munmap(mem, len);
        return -1;
    }
    c->host_mem = mem;
    c->host_len = len;
    c->fn = fn;
    c->arg = arg;
    c->on_finish = on_finish;
    marco_inicial(c, (uintptr_t)mem + len);
    return 0;
#endif
}

/* RKO (05/11/26 17:45) — T7.14 (A): el «flush to zero» del host, movido de gos.c (host_ftz, T7.1) para que gos_host_call lo use sin
 * enlazar el planificador. Resultados subnormales de las operaciones de C → ±0, lo que FPSCR.NI hace en Gekko.
 * x86-64: MXCSR.FTZ sin DAZ, como Dolphin. ARM: FZ (bit 24 de FPCR en AArch64 y de FPSCR en VFP), que además trata como
 * 0 las entradas subnormales (FTZ + DAZ): pendiente de contrastar con las pruebas de ppcfp cuando llegue la Vita. */
int coro_ftz(int on) {
#if defined(__x86_64__) || defined(__i386__)
    unsigned csr = __builtin_ia32_stmxcsr();
    __builtin_ia32_ldmxcsr(on ? (csr | 0x8000u) : (csr & ~0x8000u));
    return (csr & 0x8000u) != 0;
#elif defined(__aarch64__)
    unsigned long long fpcr, antes;
    __asm__ volatile("mrs %0, fpcr" : "=r"(fpcr));
    antes = fpcr;
    fpcr = on ? (fpcr | (1ull << 24)) : (fpcr & ~(1ull << 24));
    __asm__ volatile("msr fpcr, %0" : : "r"(fpcr));
    return (int)((antes >> 24) & 1);
#elif defined(__arm__) && defined(__VFP_FP__) && !defined(__SOFTFP__)
    unsigned fpscr, antes;
    __asm__ volatile("vmrs %0, fpscr" : "=r"(fpscr));
    antes = fpscr;
    fpscr = on ? (fpscr | (1u << 24)) : (fpscr & ~(1u << 24));
    /* RKO (07/11/26 15:21) — T7.12b (R, propuesta de C): y DN (bit 25, «NaN por defecto») siempre a 0. La Vita arranca con DN=1 y entonces
     * todo NaN que sale de una operación es 0x7FC00000/0x7FF8…, cuando Gekko y x86 propagan el de la entrada (0xFFFFFFFF del juego
     * salía 0x7FC00000 en el montón, visto por C en Vita3K). Así lo heredan todas las corrutinas (marco_inicial copia el FPSCR) sin
     * depender de quien arranque el port. */
    fpscr &= ~(1u << 25);
    __asm__ volatile("vmsr fpscr, %0" : : "r"(fpscr));
    return (int)((antes >> 24) & 1);
#else
#error "coro.c: falta el «flush to zero» de esta arquitectura (FPSCR.NI de Gekko, ADR 004)"
#endif
}

void coro_finished(void* arg) {
    Coro* c = arg;
    c->finished = 1;
    actual = con_pila(c->on_finish);
    void* dummy;
    coro_switch(&dummy, c->on_finish->sp);
    __builtin_unreachable();
}

void coro_destroy(Coro* c) {
    if (c->stack_lo) gstack_free(c->stack_lo);
    c->stack_lo = 0;
#if defined(__vita__)
    if (c->host_mem && c->host_len) free(c->host_mem); /* T7.12b (A): malloc en la Vita (host_len 0 = de la zona del hilo) */
#else
    if (c->host_mem) munmap(c->host_mem, c->host_len); /* T7.14 (A): coro_create_host */
#endif
    c->host_mem = NULL;
    c->host_len = 0;
}

void coro_switch_to(Coro* from, Coro* to) {
    actual = con_pila(to); /* al volver aquí, quien nos devolvió el control ya ha puesto actual = from */
    coro_switch(&from->sp, to->sp);
}

Coro* coro_actual(void) { return actual; }
