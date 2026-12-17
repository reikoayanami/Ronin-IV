/* RKO (26/09/26 13:15) — T4.4: prueba de corrutinas y pilas en la RAM de consola. */
#include <fenv.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#if defined(_WIN32)
#include <process.h> /* RKO (11/12/26 18:42) — T10.1 (F10): sin fork; el desbordamiento, en una copia de este programa (_spawnl) */
#else
#include <sys/wait.h>
#endif
#include <unistd.h>

#include "coro.h"
#include "guest/gmem.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

static Coro host, a, b;
static char trace[64];
static int tlen;
static u32 local_addr;
static int a_round_after;
static int inherited_round;
/* RKO (22/10/26 17:48) — T7.1 (rev-ni): fegetround de glibc en x86-64 solo lee la palabra de control x87 (fnstcw), así
 * que no ve el MXCSR, que es el que llevan las operaciones SSE (y el FTZ que acompaña a gos_fp_ni). El redondeo del
 * MXCSR se mira con una división en simple: 1/3 hacia abajo = 0x3EAAAAAA, al más cercano = 0x3EAAAAAB. */
static u32 inherited_sse_q;
static u32 sse_third(void) {
    volatile f32 one = 1.0f, three = 3.0f;
    f32 q = one / three;
    u32 u;
    memcpy(&u, &q, 4);
    return u;
}
static void fni(void* arg) {
    (void)arg;
    inherited_round = fegetround();
    inherited_sse_q = sse_third();
}

static void fa(void* arg) {
    (void)arg;
    volatile double acc = 0;
    int local = 1;
    local_addr = GADDR(&local); /* dirección de consola válida: no aborta */
    fesetround(FE_UPWARD);
    for (int i = 0; i < 3; i++) {
        trace[tlen++] = 'A';
        acc += i * 1.5;
        coro_switch_to(&a, &b);
    }
    a_round_after = fegetround();
    char buf[64];
    snprintf(buf, sizeof(buf), "%.3f", acc + local); /* libc sobre pila de consola (UBSan activo) */
    CHECK(!strcmp(buf, "5.500"));
}

static void fb(void* arg) {
    (void)arg;
    for (int i = 0; i < 3; i++) {
        trace[tlen++] = 'b';
        CHECK(fegetround() == FE_TONEAREST); /* el redondeo de A no se filtra a B */
        coro_switch_to(&b, &a);
    }
}

#if defined(_WIN32)
/* RKO (11/12/26 18:42) — T10.1 (F10, ADR 009): coro_x86_64_win.S cambia los límites de pila del TEB con la pila. Dentro de una corrutina, una
 * variable local tiene que caer en [StackLimit, StackBase); y un SIGSEGV (acceso a la guarda) tiene que poder salir con siglongjmp, que
 * en MinGW desenrolla con RtlUnwind (fpk_dump.c lo hace así con los .fpk malos). */
#include <setjmp.h>
#include <windows.h>
static int teb_bien;
static void fteb(void* arg) {
    (void)arg;
    NT_TIB* tib = (NT_TIB*)NtCurrentTeb();
    volatile char local = 0;
    teb_bien = (char*)&local >= (char*)tib->StackLimit && (char*)&local < (char*)tib->StackBase;
}
static sigjmp_buf salto;
static volatile int caidas;
static void caida(int sig) {
    caidas++;
    siglongjmp(salto, sig);
}
static void fsalto(void* arg) {
    volatile char* guarda = (volatile char*)arg;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = caida;
    sigaction(SIGSEGV, &sa, NULL);
    for (int i = 0; i < 3; i++) /* tres veces: el manejador sigue puesto (la UCRT lo quita antes de llamarlo) */
        if (sigsetjmp(salto, 1) == 0) *guarda = 1;
    sa.sa_handler = SIG_DFL;
    sigaction(SIGSEGV, &sa, NULL);
}
#endif

static int deep(int n) {
    volatile char pad[4096];
    pad[0] = (char)n;
    return n ? deep(n - 1) + pad[0] : 0;
}
static void overflow(void* arg) {
    (void)arg;
    deep(1000); /* ~4 MiB > 256 KiB de pila → página de guarda */
}

int main(int argc, char** argv) {
    CHECK(gmem_init() == 0);
    if (fails) return 1;
    coro_init_host(&host);
#if defined(_WIN32)
    /* RKO (11/12/26 18:42) — T10.1 (F10, ADR 009): el hijo del desbordamiento (abajo) es este mismo programa con --desborda */
    if (argc > 1 && !strcmp(argv[1], "--desborda")) {
        freopen("NUL", "w", stderr);
        Coro o;
        coro_create(&o, overflow, NULL, &host);
        coro_switch_to(&host, &o);
        return 0;
    }
#else
    (void)argc, (void)argv;
#endif

    /* Alternancia A/B determinista; A termina y vuelve al host; B queda a medias y se destruye. */
    CHECK(coro_create(&a, fa, NULL, &host) == 0);
    CHECK(coro_create(&b, fb, NULL, &host) == 0);
    coro_switch_to(&host, &a);
    trace[tlen] = 0;
    CHECK(!strcmp(trace, "AbAbAb"));
    CHECK(a.finished && !b.finished);
    CHECK(local_addr >= GMEM_STACK_BASE && local_addr < 0x82000000u);
    CHECK(a_round_after == FE_UPWARD);
    CHECK(fegetround() == FE_TONEAREST);
    coro_destroy(&a);
    coro_destroy(&b);
    CHECK(gstack_in_use() == 0);

    /* MXCSR (y palabra de control x87) heredados de quien crea la corrutina.
     * RKO (22/10/26 16:01) — T7.1: FPSCR.NI ya no está en el MXCSR (es gos_fp_ni, del SO del port: el FTZ que lo acompaña se
     * prueba en test_gos, que enlaza gos.c); la herencia del entorno de coma flotante se comprueba con el redondeo. */
    fesetround(FE_DOWNWARD);
    Coro n;
    CHECK(coro_create(&n, fni, NULL, &host) == 0);
    fesetround(FE_TONEAREST);
    coro_switch_to(&host, &n);
    CHECK(inherited_round == FE_DOWNWARD && fegetround() == FE_TONEAREST);
    CHECK(inherited_sse_q == 0x3EAAAAAAu && sse_third() == 0x3EAAAAABu); /* MXCSR heredado y el del host restaurado */
    coro_destroy(&n);

    /* Capacidad y reutilización de pilas */
    Coro many[40];
    int made = 0;
    while (made < 40 && coro_create(&many[made], fa, NULL, &host) == 0) made++;
    printf("pilas disponibles: %d de %u KiB\n", made, CORO_STACK_SIZE / 1024);
    CHECK(made == 31);
    for (int i = 0; i < made; i++) coro_destroy(&many[i]);
    CHECK(gstack_in_use() == 0);
    for (int r = 0; r < 100; r++) {
        Coro t;
        CHECK(coro_create(&t, fa, NULL, &host) == 0);
        coro_destroy(&t);
    }

#if defined(_WIN32)
    {
        NT_TIB* tib = (NT_TIB*)NtCurrentTeb();
        void *base = tib->StackBase, *limite = tib->StackLimit;
        Coro t;
        CHECK(coro_create(&t, fteb, NULL, &host) == 0);
        coro_switch_to(&host, &t);
        CHECK(teb_bien);
        CHECK(tib->StackBase == base && tib->StackLimit == limite); /* los del hilo, de vuelta */
        coro_destroy(&t);
        CHECK(coro_create(&t, fsalto, NULL, &host) == 0);
        t.arg = gmem_host(t.stack_lo - 0x1000u); /* la guarda de su propia pila (run lo lee en el primer salto) */
        coro_switch_to(&host, &t);
        CHECK(t.finished && caidas == 3);
        coro_destroy(&t);
    }
#endif
    /* Desbordamiento → SIGSEGV en la guarda (en un hijo) */
#if defined(_WIN32)
    /* RKO (11/12/26 18:42) — T10.1 (F10, ADR 009): en Windows, el hijo muere con la excepción de la guarda (PAGE_NOACCESS): acceso inválido
     * (0xC0000005) o, si ya no cabe ni el registro de la excepción, desbordamiento de pila (0xC00000FD). Cualquier otro código (0, o el
     * 0xC0000409 de un TEB que no describe la pila de la corrutina) es un fallo. */
    {
        unsigned rc = (unsigned)_spawnl(_P_WAIT, argv[0], argv[0], "--desborda", (char*)NULL);
        printf("desbordamiento en una corrutina: el hijo sale con 0x%08X\n", rc);
        CHECK(rc == 0xC0000005u || rc == 0xC00000FDu);
    }
#else
    pid_t pid = fork();
    if (pid == 0) {
        freopen("/dev/null", "w", stderr);
        Coro o;
        coro_create(&o, overflow, NULL, &host);
        coro_switch_to(&host, &o);
        _exit(0);
    }
    int st;
    waitpid(pid, &st, 0);
    CHECK(WIFSIGNALED(st) && WTERMSIG(st) == SIGSEGV);
#endif

    gmem_shutdown();
    if (fails) {
        fprintf(stderr, "test_coro: %d fallo(s)\n", fails);
        return 1;
    }
    printf("test_coro: OK\n");
    return 0;
}
