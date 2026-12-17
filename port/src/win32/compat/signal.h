/* RKO (11/12/26 18:38) — T10.1 (F10, ADR 009): signal.h de MinGW + lo de POSIX que usa el port (scon4_core.c, fpk_dump.c, tarjeta_herr.c):
 * struct sigaction y sigaction sobre signal() de la UCRT, sigaltstack (no hace nada: en Windows el manejador corre en la pila del hilo que
 * falla) y SIGBUS (no existe: signal() lo rechaza y sigaction devuelve -1, que nadie mira). La UCRT vuelve el manejador a SIG_DFL antes de
 * llamarlo (SIGSEGV, SIGFPE, SIGILL): sigaction lo reinstala cada vez con un trampolín, como la semántica de POSIX sin SA_RESETHAND.
 * En port/src/win32/plat_win32.c. Pendiente (ADR 009): VEH para lo que signal() no ve (hilos que no son de la CRT). */
#ifndef SCON4_WIN32_SIGNAL_H
#define SCON4_WIN32_SIGNAL_H
#include_next <signal.h>
#include <stddef.h>

#ifndef SIGBUS
#define SIGBUS 10
#endif
#define SA_ONSTACK 0x08000000
#define SA_RESTART 0x10000000
#define SA_NODEFER 0x40000000
#define SA_RESETHAND 0x80000000

#include <sys/types.h> /* _sigset_t; sigset_t solo con _POSIX */
#ifndef _POSIX
typedef _sigset_t sigset_t;
#endif
typedef struct {
    void* ss_sp;
    int ss_flags;
    size_t ss_size;
} stack_t;
struct sigaction {
    void (*sa_handler)(int);
    sigset_t sa_mask;
    int sa_flags;
};
#define sigemptyset(s) (*(s) = 0, 0)
#define sigfillset(s) (*(s) = ~(sigset_t)0, 0)
#define sigaddset(s, n) (*(s) |= (sigset_t)1 << (n), 0)

#ifdef __cplusplus
extern "C" {
#endif
int sigaction(int sig, const struct sigaction* nueva, struct sigaction* vieja);
static inline int sigaltstack(const stack_t* ss, stack_t* viejo) {
    (void)ss;
    if (viejo) viejo->ss_sp = NULL, viejo->ss_flags = 0, viejo->ss_size = 0;
    return 0;
}
#ifdef __cplusplus
}
#endif
#endif
