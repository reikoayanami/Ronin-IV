/* RKO (03/12/26 18:57) — T9.12b-3 (B): el pase D7 de scon4-banco (la puerta del plan B, ADR 008 fila T9.12b; docs/f9/doble-instancia-aux.md §1): el dibujo de
 * la 2.ª instancia del juego (inst2.o: las bibliotecas del juego enlazadas otra vez con el prefijo i2_, su propia RAM de consola i2___gmem_ram y su propia
 * ventana de pilas; port/src/vita/d7_instancia.py) EN OTRO NÚCLEO, frente al dibujo de hoy. Solo con la opción de CMake SCON4_BANCO_D7 (banco aparte:
 * SCON40005 «SCON4 banco d7»); sin ella este fichero ni se compila. Es la prueba de build/t912b2/a/d7 (A, T9.12b-2) llevada al banco.
 * escenarios.txt: «nombre iso frames D7 [opciones]» = un pase con zonas (como P, sin sonido) en el que, en cada dibujo (fn_80011884, por el gancho
 * zonas_d7_gancho de banco_zonas.c, con las zonas EN PAUSA durante lo que no es el dibujo de la 1.ª):
 *   (1) sincroniza la 2.ª con la 1.ª: MEM1 (24 MiB), la ventana de pilas (8 MiB) y los estáticos del host emparejados (d7_pares.txt, de d7_pares.py:
 *       .data/.bss de las dos instancias) traduciendo punteros (RAM, pilas, objetos y funciones de la 1.ª → los de la 2.ª). FUERA de toda medida;
 *   (2) despierta al hilo «scon4-d7» (creado al preparar con plat_hilo_crear: registrado en el trampolín; su pila REAL lleva dentro la ventana de pilas
 *       de la 2.ª, así que el SP está siempre dentro de la pila del hilo) y ESPERA (en serie): el hilo pone el FPSCR/MXCSR del juego, y corre
 *       i2_fn_80011884 con el SP en la ventana de la 2.ª al mismo desplazamiento que el de la 1.ª (D5), escribiendo en SU FIFO; cronometra DENTRO del
 *       hilo (sin el despertar) con plat_us, el reloj de las zonas en la Vita (sin libperf);
 *   (3) la 1.ª dibuja como siempre (con sus zonas: columna «dibujo»), cronometrada igual (plat_us justo alrededor de la llamada);
 *   (4) compara las dos FIFO byte a byte (y, con ram=1, MEM1 de las dos RAM), también fuera de la medida.
 * Opciones (5.ª columna y siguientes; van en el nombre del resultado como en P):
 *   i2=0|1     0 = el CONTROL: sin 2.ª instancia (solo se cronometra el dibujo de la 1.ª: tiene que costar lo de P en el banco de hoy); por defecto 1
 *   sinc=1     con i2=0: sincroniza igual (sin dibujar la 2.ª): lo que la copia de 32 MiB enfría las cachés para la 1.ª
 *   nucleo=K   el hilo de la 2.ª en el núcleo K (0-3; el 3 con CapUnlocker). Sin nucleo= ni mismo=: «otro», el primer núcleo distinto del que tiene el
 *              hilo del juego en ese dibujo (si el juego se mueve a él, el hilo se cambia de núcleo; se cuentan los cambios)
 *   mismo=1    el hilo de la 2.ª en el MISMO núcleo que el del juego en ese dibujo (separa «otro núcleo / caché fría» de «código duplicado»)
 *   orden=12   la 1.ª dibuja ANTES que la 2.ª (por defecto 21: la 2.ª primero, como la prueba del PC; la RAM de la 2.ª es la copia de antes del dibujo)
 *   fifo=0     las dos FIFO en descartar (como el banco de hoy, sin comparar); por defecto las dos en búfer (y se comparan)
 *   ram=1      compara también MEM1 de las dos RAM tras dibujar (48 MiB de lectura por dibujo: lento en la Vita)
 * Salida: <base>.d7.tsv (una fila por dibujo) y una sección del resumen (p50/p90/p99/máx de cada dibujo, razón 2.ª/1.ª, FIFO distintas, núcleos).
 * Asertos: el dibujo de la 2.ª no cede (coro_actual de la 2.ª sigue NULL en su hilo) ni corre tics de MusyX (i2_gos_musyx_tic_gancho apunta a un
 * contador). La 2.ª no tiene los --wrap del enlace (ni las zonas: sus llamadas internas van a i2_X); con fino=0 (la Vita sin libperf) la 1.ª solo
 * paga los contadores de las zonas en sus envoltorios (lo dice el informe). */
#if !defined(__vita__) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE /* sched_getcpu */
#endif
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef SCON4_BANCO_D7
#define SCON4_BANCO_D7 1 /* este fichero solo existe en el banco d7 (para quien lo compile suelto: protoxtu de check.sh) */
#endif
#include "banco_ext.h"
#include "banco_zonas.h"
#include "coro.h"
#include "guest/gxfifo.h"
#include "guestmem.h"
#include "plataforma.h"

#if defined(__vita__)
#include <psp2/kernel/threadmgr.h>
typedef SceUID Sem;
static int sem_crear(Sem* s, const char* nombre) { return (*s = sceKernelCreateSema(nombre, 0, 0, 1, NULL)) >= 0 ? 0 : -1; }
static void sem_esperar(Sem* s) { (void)sceKernelWaitSema(*s, 1, NULL); }
static void sem_dar(Sem* s) { (void)sceKernelSignalSema(*s, 1); }
#else
#include <errno.h>
#include <semaphore.h>
#include <sched.h>
#include <unistd.h>
typedef sem_t Sem;
static int sem_crear(Sem* s, const char* nombre) { return (void)nombre, sem_init(s, 0, 0); }
static void sem_esperar(Sem* s) {
    while (sem_wait(s) != 0 && errno == EINTR) {}
}
static void sem_dar(Sem* s) { (void)sem_post(s); }
#endif

/* la 2.ª instancia (inst2.o) */
extern unsigned char __gmem_ram[], i2___gmem_ram[];
extern unsigned char *gmem_pilas, *i2_gmem_pilas;
extern GxFifo i2_gx_fifo;
extern void (*i2_gos_musyx_tic_gancho)(int fin);
void i2_fn_80011884(void);
Coro* i2_coro_actual(void);

#define D7_MEM1 0x01800000u
#define D7_PILAS 0x00800000u
#define D7_RAM 0x02000000u
#define PADR_SCENE 0x80223470u /* como banco.c */
#define D7_PILA_HILO (9u << 20) /* la del hilo «scon4-d7»: la ventana de pilas de la 2.ª (8 MiB) + la zona del trampolín + guardas + sus marcos */
#define D7_GUARDA 0x10000u

typedef struct { uintptr_t a1, a2, n; } Par;
typedef struct { uintptr_t f1, f2; } ParF;
typedef struct {
    uint32_t d1, d2, w2, sinc; /* µs: dibujo de la 1.ª, de la 2.ª (dentro de su hilo), la 2.ª vista desde el juego (con el despertar), la copia */
    int32_t escena;
    uint8_t fifo_igual, ram_igual, nucleo_juego, nucleo_d7;
    uint32_t fifo1, fifo2;
} D7Fila;

static int activo, con_i2 = 1, sinc_sola, mismo, nucleo_pedido = -1, orden12, fifo_bufer = 1, comparar_ram;
static Par* po;
static size_t npo;
static ParF* pf;
static size_t npf;
static unsigned char* pil2;
static uint8_t *buf1, *buf2;
static uint32_t cap1, cap2;
static D7Fila* filas;
static size_t nfil, capfil;
static FILE* ft;
static ZonasPant pant_;
static char estado_txt[400];
static uint64_t n_dib, n_fifo_ig, n_ram_ig, n_tics_i2, n_cede, n_mueve, tr_ram, tr_pil, tr_obj, tr_fn, bytes_estat;
static unsigned nucleos_vistos_j[16], nucleos_vistos_d7[16];
static uint64_t n_mismo_nucleo; /* dibujos con la 2.ª en el mismo núcleo que el juego (visto, no pedido) */
/* el hilo de la 2.ª */
static Sem s_trabajo, s_hecho;
static int hilo = -1, hilo_listo, nucleo_hilo = -1;
static volatile int parar;
static void* sp2;
static unsigned long long fp_juego;
static uint32_t t2_us, nucleo_d7_ult;
static int cedio;

/* ------------------------------------------------------------------------------------------------------------- utilidades -- */
static unsigned long long fp_leer(void) {
#if defined(__x86_64__) || defined(__i386__)
    return __builtin_ia32_stmxcsr();
#elif defined(__arm__) && defined(__VFP_FP__) && !defined(__SOFTFP__)
    unsigned v;
    __asm__ volatile("vmrs %0, fpscr" : "=r"(v));
    return v;
#else
    return 0;
#endif
}
static void fp_poner(unsigned long long v) {
#if defined(__x86_64__) || defined(__i386__)
    __builtin_ia32_ldmxcsr((unsigned)v);
#elif defined(__arm__) && defined(__VFP_FP__) && !defined(__SOFTFP__)
    __asm__ volatile("vmsr fpscr, %0" : : "r"((unsigned)v));
#else
    (void)v;
#endif
}

/* el núcleo en que corre el hilo que llama (Vita: currentCpuId de sceKernelGetThreadInfo; Linux: sched_getcpu); 255 = no se sabe */
static unsigned nucleo_actual(void) {
#if defined(__vita__)
    SceKernelThreadInfo info;
    memset(&info, 0, sizeof info);
    info.size = sizeof info;
    if (sceKernelGetThreadInfo(sceKernelGetThreadId(), &info) < 0) return 255;
    unsigned c = (unsigned)info.currentCpuId;
    if (c < 4) return c;
    for (unsigned k = 0; k < 4; k++) /* por si viene como máscara (0x10000 << k) */
        if (c == (0x10000u << k)) return k;
    return 255;
#else
    int c = sched_getcpu();
    return c >= 0 && c < 255 ? (unsigned)c : 255;
#endif
}

/* llama a f con el SP en sp (Vita: plat_llamar_en_pila; x86-64: un trampolín propio, alineado a 16) */
#if defined(__x86_64__)
void d7_llamar_en_pila(void (*f)(void), void* sp);
__asm__(".text\n.globl d7_llamar_en_pila\n.type d7_llamar_en_pila,@function\nd7_llamar_en_pila:\n push %rbp\n mov %rsp,%rbp\n mov %rsi,%rsp\n"
        " and $-16,%rsp\n call *%rdi\n mov %rbp,%rsp\n pop %rbp\n ret\n.size d7_llamar_en_pila,.-d7_llamar_en_pila\n");
#endif

static int cmp_po(const void* a, const void* b) {
    uintptr_t x = ((const Par*)a)->a1, y = ((const Par*)b)->a1;
    return x < y ? -1 : x > y;
}
static int cmp_pf(const void* a, const void* b) {
    uintptr_t x = ((const ParF*)a)->f1, y = ((const ParF*)b)->f1;
    return x < y ? -1 : x > y;
}

/* la tabla de pares (direcciones de enlace) → direcciones de verdad, con las dos anclas (datos: __gmem_ram; código: banco_d7_preparar) */

static int leer_pares(char* msg, size_t len) {
    char ruta[600], lin[256];
    FILE* f;
    uintptr_t a_ram = 0, a_fn = 0, s_dat, s_txt;
    size_t cpo = 0, cpf = 0, j = 0, fuera_ram = 0, grandes = 0;

#if defined(__vita__)
    snprintf(ruta, sizeof ruta, "app0:d7_pares.txt");
#else
    {
        ssize_t n = readlink("/proc/self/exe", ruta, sizeof ruta - 32);
        char* b;
        if (n <= 0) return snprintf(msg, len, "d7: sin /proc/self/exe"), -1;
        ruta[n] = 0;
        b = strrchr(ruta, '/');
        snprintf(b ? b + 1 : ruta, 32, "d7_pares.txt");
    }
#endif
    f = fopen(ruta, "r");
    if (!f) return snprintf(msg, len, "d7: no se puede abrir %.200s", ruta), -1;
    while (fgets(lin, sizeof lin, f)) {
        char t, q[16], nom[96];
        unsigned long a, b, n;
        if (lin[0] == 'A' && sscanf(lin, "%c %15s %lx", &t, q, &a) == 3) {
            if (!strcmp(q, "ram")) a_ram = a;
            else if (!strcmp(q, "fn")) a_fn = a;
        } else if (lin[0] == 'O' && sscanf(lin, "%c %lx %lx %lx %95s", &t, &a, &b, &n, nom) == 5) {
            if (npo == cpo) po = realloc(po, (cpo = cpo ? cpo * 2 : 1024) * sizeof *po);
            if (!po) break;
            if (!strcmp(nom, "gx_fifo")) continue; /* la FIFO de cada instancia, a mano */
            po[npo++] = (Par){a, b, n};
        } else if (lin[0] == 'F' && sscanf(lin, "%c %lx %lx", &t, &a, &b) == 3) {
            if (npf == cpf) pf = realloc(pf, (cpf = cpf ? cpf * 2 : 4096) * sizeof *pf);
            if (!pf) break;
            pf[npf++] = (ParF){a, b};
        }
    }
    fclose(f);
    if (!a_ram || !a_fn || !po || !pf) return snprintf(msg, len, "d7: %.200s incompleta (anclas o memoria)", ruta), -1;
    s_dat = (uintptr_t)__gmem_ram - a_ram;
    s_txt = ((uintptr_t)&banco_d7_preparar & ~(uintptr_t)1) - (a_fn & ~(uintptr_t)1);
    for (size_t i = 0; i < npo; i++) {
        Par p = po[i];
        p.a1 += s_dat, p.a2 += s_dat;
        if (p.a1 - (uintptr_t)__gmem_ram < D7_RAM) { fuera_ram++; continue; } /* la RAM y las variables del DOL (alias dentro de ella): aparte */
        if (p.n > (1u << 20)) { grandes++; continue; }                       /* aram (16 MiB): el dibujo no la lee */
        po[j++] = p;
    }
    npo = j;
    for (size_t i = 0; i < npf; i++) pf[i].f1 += s_txt, pf[i].f2 += s_txt;
    qsort(po, npo, sizeof *po, cmp_po);
    qsort(pf, npf, sizeof *pf, cmp_pf);
    snprintf(msg, len, "d7: %.200s: %u objetos (fuera: %u de la RAM, %u de más de 1 MiB) y %u funciones; desplazamientos datos 0x%lx código 0x%lx", ruta,
             (unsigned)npo, (unsigned)fuera_ram, (unsigned)grandes, (unsigned)npf, (unsigned long)s_dat, (unsigned long)s_txt);
    return 0;
}

static uintptr_t traducir(uintptr_t v, int contar) {
    uintptr_t r1 = (uintptr_t)__gmem_ram, p1 = (uintptr_t)gmem_pilas;
    size_t lo, hi;
    if (v - r1 < D7_RAM) { if (contar) tr_ram++; return (uintptr_t)i2___gmem_ram + (v - r1); }
    if (p1 && v - p1 < D7_PILAS) { if (contar) tr_pil++; return (uintptr_t)pil2 + (v - p1); }
    lo = 0, hi = npo;
    while (lo < hi) { size_t m = (lo + hi) / 2; if (po[m].a1 <= v) lo = m + 1; else hi = m; }
    if (lo && v - po[lo - 1].a1 < po[lo - 1].n) { if (contar) tr_obj++; return po[lo - 1].a2 + (v - po[lo - 1].a1); }
    lo = 0, hi = npf;
    while (lo < hi) { size_t m = (lo + hi) / 2; if (pf[m].f1 < v) lo = m + 1; else hi = m; }
    if (lo < npf && pf[lo].f1 == v) { if (contar) tr_fn++; return pf[lo].f2; }
    return v;
}

/* Linux: la ventana de pilas de la 1.ª tiene páginas de guarda (coro.c, PROT_NONE): solo los tramos legibles, según /proc/self/maps */
static void copiar_pilas(void) {
#if defined(__vita__)
    memcpy(pil2, gmem_pilas, D7_PILAS); /* en la Vita la ventana es parte de la pila del hilo del juego: legible entera */
#else
    FILE* m = fopen("/proc/self/maps", "r");
    char l[512];
    uintptr_t p0 = (uintptr_t)gmem_pilas, p1 = p0 + D7_PILAS;
    while (m && fgets(l, sizeof l, m)) {
        uintptr_t a, b;
        char pr[8];
        if (sscanf(l, "%" SCNxPTR "-%" SCNxPTR " %7s", &a, &b, pr) != 3 || pr[0] != 'r') continue;
        if (a < p0) a = p0;
        if (b > p1) b = p1;
        if (a < b) memcpy(pil2 + (a - p0), (const void*)a, b - a);
    }
    if (m) fclose(m);
#endif
}

static void sincronizar(void) {
    int contar = n_dib == 0;
    memcpy(i2___gmem_ram, __gmem_ram, D7_MEM1);
    copiar_pilas();
    for (size_t i = 0; i < npo; i++) {
        unsigned char* d = (unsigned char*)po[i].a2;
        memcpy(d, (const void*)po[i].a1, po[i].n);
        if (contar) bytes_estat += po[i].n;
        for (uintptr_t o = (-po[i].a1) & (sizeof(uintptr_t) - 1); o + sizeof(uintptr_t) <= po[i].n; o += sizeof(uintptr_t)) {
            uintptr_t v, w;
            memcpy(&v, d + o, sizeof v);
            w = traducir(v, contar);
            if (w != v) memcpy(d + o, &w, sizeof w);
        }
    }
}

/* ------------------------------------------------------------------------------------------------------- el hilo de la 2.ª -- */
static void tic_i2(int fin) { (void)fin, n_tics_i2++; } /* aserto: el dibujo de la 2.ª no corre tics de MusyX */
static void cuerpo(void) {
    uint64_t t0 = plat_us();
    i2_fn_80011884();
    t2_us = (uint32_t)(plat_us() - t0);
    cedio = i2_coro_actual() != NULL; /* aserto: no cede (su TLS de corrutina sigue vacía en este hilo) */
}
#if defined(__vita__)
static int cuerpo_px(void* x) { (void)x, cuerpo(); return 0; }
#endif
static int hilo_fn(void* x) {
    (void)x;
#if defined(__vita__)
    {
        /* la ventana de pilas de la 2.ª, en la parte baja de la pila REAL de este hilo (encima de la zona del trampolín, con guardas) */
        uint32_t lo, hi, tope, sp, p;
        __asm__ volatile("mov %0, sp" : "=r"(sp));
        if (plat_hilo_limites(&lo, &hi, &tope) == 0) {
            p = (tope + D7_GUARDA + 0xFFFu) & ~0xFFFu;
            if (p + D7_PILAS + D7_GUARDA <= sp - 0x10000u) pil2 = (unsigned char*)(uintptr_t)p;
            snprintf(estado_txt, sizeof estado_txt, "hilo scon4-d7: pila 0x%08X-0x%08X, zona del trampolín bajo 0x%08X, SP 0x%08X; pilas de la 2.ª 0x%08X-0x%08X%s",
                     (unsigned)lo, (unsigned)hi, (unsigned)tope, (unsigned)sp, (unsigned)p, (unsigned)(p + D7_PILAS), pil2 ? "" : " → NO CABEN");
        } else {
            snprintf(estado_txt, sizeof estado_txt, "hilo scon4-d7 SIN REGISTRAR en el trampolín: no se usa");
        }
    }
#else
    pil2 = aligned_alloc(4096, D7_PILAS);
    snprintf(estado_txt, sizeof estado_txt, "hilo scon4-d7 (pthread); pilas de la 2.ª en el montón %p", (void*)pil2);
#endif
    hilo_listo = pil2 ? 1 : -1;
    sem_dar(&s_hecho);
    if (!pil2) return 1;
    for (;;) {
        sem_esperar(&s_trabajo);
        if (parar) break;
        fp_poner(fp_juego);
        nucleo_d7_ult = nucleo_actual();
#if defined(__vita__)
        plat_llamar_en_pila(sp2, cuerpo_px, NULL);
#elif defined(__x86_64__)
        d7_llamar_en_pila(cuerpo, sp2);
#else
#error "D7: falta llamar en otra pila en esta arquitectura"
#endif
        sem_dar(&s_hecho);
    }
    return 0;
}

#if defined(__vita__)
static void mover_hilo(unsigned k) {
    if ((int)k == nucleo_hilo || k > 3) return;
    if (sceKernelChangeThreadCpuAffinityMask(hilo, (int)(0x10000u << k)) >= 0) nucleo_hilo = (int)k, n_mueve++;
}
#endif

/* ---------------------------------------------------------------------------------------------------------- el gancho -- */
static void dibujo_2(void) {
    uint64_t t0;
    int32_t off = (int32_t)((uintptr_t)__builtin_frame_address(0) - (uintptr_t)gmem_pilas);
    if ((uint32_t)off >= D7_PILAS) {
        fprintf(stderr, "d7: la pila del dibujo no está en la ventana de pilas: se para\n");
        abort();
    }
    sp2 = pil2 + off - 1024;
    i2_gos_musyx_tic_gancho = tic_i2;
    i2_gx_fifo.gancho = NULL, i2_gx_fifo.len = 0;
    if (fifo_bufer) i2_gx_fifo.modo = GXFIFO_BUFER, i2_gx_fifo.buf = buf2, i2_gx_fifo.cap = cap2;
    else i2_gx_fifo.modo = GXFIFO_DESCARTAR, i2_gx_fifo.buf = NULL, i2_gx_fifo.cap = 0;
    fp_juego = fp_leer();
    t0 = plat_us();
    sem_dar(&s_trabajo);
    sem_esperar(&s_hecho);
    filas[nfil].w2 = (uint32_t)(plat_us() - t0);
    filas[nfil].d2 = t2_us;
    filas[nfil].nucleo_d7 = (uint8_t)nucleo_d7_ult;
    if (nucleo_d7_ult < 16) nucleos_vistos_d7[nucleo_d7_ult]++;
    n_cede += cedio;
    n_mismo_nucleo += nucleo_d7_ult == filas[nfil].nucleo_juego;
    if (fifo_bufer) buf2 = i2_gx_fifo.buf, cap2 = i2_gx_fifo.cap;
}

static void gancho(void (*dibujar)(void)) {
    D7Fila* fl;
    GxFifo g;
    uint32_t l0, n1 = 0, n2 = 0;
    uint64_t t0;
    unsigned nj;
    int con2;

    if (nfil >= capfil) { /* sin sitio para la fila (no pasa: capfil = frames + 16): solo la 1.ª, sin medir */
        dibujar();
        return;
    }
    fl = &filas[nfil];
    memset(fl, 0, sizeof *fl);
    zonas_pausa(1);
    nj = nucleo_actual();
    fl->nucleo_juego = (uint8_t)nj;
    if (nj < 16) nucleos_vistos_j[nj]++;
    fl->escena = (int32_t)__builtin_bswap32(*(const uint32_t*)gmem_host(PADR_SCENE)); /* big-endian en la RAM de consola */
    con2 = con_i2 && hilo_listo == 1;
#if defined(__vita__)
    if (con2) {
        if (mismo) mover_hilo(nj);
        else if (nucleo_pedido < 0 && (nucleo_hilo < 0 || (unsigned)nucleo_hilo == nj)) mover_hilo((nj + 1) % 3); /* «otro» */
    }
#endif
    if (con2 || sinc_sola) {
        t0 = plat_us();
        sincronizar();
        fl->sinc = (uint32_t)(plat_us() - t0);
    }
    if (con2 && !orden12) dibujo_2();
    /* la 1.ª: su FIFO en búfer aparte (si estaba en descartar) para comparar; como siempre, con sus zonas */
    g = gx_fifo;
    int cambie = fifo_bufer && g.modo != GXFIFO_BUFER;
    if (cambie) gx_fifo.modo = GXFIFO_BUFER, gx_fifo.gancho = NULL, gx_fifo.buf = buf1, gx_fifo.cap = cap1, gx_fifo.len = 0;
    l0 = gx_fifo.len;
    zonas_pausa(0);
    t0 = plat_us();
    dibujar();
    fl->d1 = (uint32_t)(plat_us() - t0);
    zonas_pausa(1);
    if (con2 && orden12) dibujo_2();
    if (fifo_bufer) {
        n1 = gx_fifo.len - l0;
        n2 = con2 ? i2_gx_fifo.len : 0;
        fl->fifo_igual = con2 && n1 == n2 && !memcmp(gx_fifo.buf + l0, i2_gx_fifo.buf, n1);
    }
    fl->fifo1 = n1, fl->fifo2 = n2;
    if (con2 && comparar_ram) {
        fl->ram_igual = !memcmp(__gmem_ram, i2___gmem_ram, D7_MEM1);
        n_ram_ig += fl->ram_igual;
    }
    if (cambie) {
        uint64_t tot = gx_fifo.total;
        buf1 = gx_fifo.buf, cap1 = gx_fifo.cap;
        gx_fifo = g;
        gx_fifo.total = tot;
    }
    n_dib++;
    n_fifo_ig += fl->fifo_igual;
    if (ft)
        fprintf(ft, "%u\t%d\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\n", (unsigned)n_dib, fl->escena, fl->d1, fl->d2, fl->w2, fl->sinc, fl->fifo1,
                fl->fifo2, fl->fifo_igual, comparar_ram ? fl->ram_igual : 2u, fl->nucleo_juego, fl->nucleo_d7);
    if (con2 && fifo_bufer && !fl->fifo_igual && n_dib - n_fifo_ig <= 5)
        fprintf(stderr, "d7: dibujo %u: FIFO DISTINTA (%u frente a %u bytes)\n", (unsigned)n_dib, n1, n2);
    nfil++;
    zonas_pausa(0);
}

/* ----------------------------------------------------------------------------------------------------- preparar y resumen -- */
static int opcion(const char* arg, const char* nom, int def) {
    const char* s = arg ? strstr(arg, nom) : NULL;
    while (s && s != arg && s[-1] != ' ' && s[-1] != '\t') s = strstr(s + 1, nom); /* la opción entera, no el final de otra */
    return s ? atoi(s + strlen(nom)) : def;
}

int banco_d7_preparar(const char* arg, const char* base, unsigned frames, ZonasPant pant) {
    char msg[400], ruta[600];

    pant_ = pant;
    con_i2 = opcion(arg, "i2=", 1) != 0;
    sinc_sola = opcion(arg, "sinc=", 0) != 0;
    mismo = opcion(arg, "mismo=", 0) != 0;
    nucleo_pedido = opcion(arg, "nucleo=", -1);
    orden12 = opcion(arg, "orden=", 21) == 12;
    fifo_bufer = opcion(arg, "fifo=", 1) != 0;
    comparar_ram = opcion(arg, "ram=", 0) != 0;
    capfil = (size_t)frames + 16;
    filas = calloc(capfil, sizeof *filas);
    if (!filas) return pant("d7: sin memoria para las filas\n"), 2;
    if (con_i2 || sinc_sola) {
        if (leer_pares(msg, sizeof msg) != 0) return pant("%s\n", msg), fprintf(stderr, "scon4-banco: %s\n", msg), 2;
        pant("%s\n", msg);
        fprintf(stderr, "scon4-banco: %s\n", msg);
    }
    if (con_i2) {
        unsigned nuc = nucleo_pedido >= 0 && nucleo_pedido < 4 ? 1u << nucleo_pedido : 0;
        if (sem_crear(&s_trabajo, "scon4-d7-trabajo") != 0 || sem_crear(&s_hecho, "scon4-d7-hecho") != 0)
            return pant("d7: no se pudieron crear los semáforos\n"), 2;
        hilo = plat_hilo_crear("scon4-d7", hilo_fn, NULL, D7_PILA_HILO, nuc, 0);
        if (hilo < 0) return pant("d7: no se pudo crear el hilo scon4-d7 (0x%08X)\n", (unsigned)hilo), 2;
        nucleo_hilo = nucleo_pedido;
        sem_esperar(&s_hecho);
        pant("%s\n", estado_txt);
        fprintf(stderr, "scon4-banco: %s\n", estado_txt);
        if (hilo_listo != 1) return 2;
    } else if (sinc_sola) {
        pil2 = malloc(D7_PILAS); /* solo destino de la copia (el control de la caché) */
        if (!pil2) return pant("d7: sin memoria para la copia de las pilas\n"), 2;
    }
    snprintf(ruta, sizeof ruta, "%s.d7.tsv", base);
    remove(ruta);
    ft = fopen(ruta, "w");
    if (ft) {
        static char buf[32 * 1024];
        setvbuf(ft, buf, _IOFBF, sizeof buf);
        fprintf(ft, "# RKO — scon4-banco (T9.12b-3) pase D7 «%s»: µs con plat_us; d2 dentro del hilo scon4-d7, w2 vista desde el juego (con el despertar)\n", arg);
        fprintf(ft, "dibujo\tescena\td1\td2\tw2\tsinc\tfifo1\tfifo2\tfifo_igual\tram_igual\tnucleo_juego\tnucleo_d7\n");
    }
    snprintf(msg, sizeof msg, "d7: 2.ª instancia %s%s; núcleo %s; orden %s; FIFO %s; MEM1 %s", con_i2 ? "SÍ" : "NO (control: la 1.ª sola)",
             sinc_sola && !con_i2 ? " con la copia" : "", mismo ? "el MISMO que el juego" : nucleo_pedido >= 0 ? "fijo (nucleo=)" : "otro (el primero distinto)",
             orden12 ? "1.ª y luego 2.ª" : "2.ª y luego 1.ª", fifo_bufer ? "en búfer, comparadas" : "descartadas", comparar_ram ? "comparada" : "sin comparar");
    pant("%s\n", msg);
    fprintf(stderr, "scon4-banco: %s\n", msg);
    zonas_d7_gancho = gancho;
    activo = 1;
    return 0;
}

static int cmp_u32(const void* a, const void* b) {
    uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;
    return x < y ? -1 : x > y;
}
static uint32_t pct(const uint32_t* v, size_t n, double p) {
    size_t i = (size_t)(p * (double)(n - 1) + 0.5);
    return v[i < n ? i : n - 1];
}

/* una línea: escena (o «todas»), n, p50/p90/p99/máx de d1, d2, w2 y la razón 2.ª/1.ª (de los p50 y la mediana de las razones por dibujo) */
static void linea(FILE* f, const char* nom, int32_t esc, int todas) {
    size_t n = 0;
    uint32_t *a = malloc(nfil * sizeof *a), *b = malloc(nfil * sizeof *b), *w = malloc(nfil * sizeof *w), *r = malloc(nfil * sizeof *r);
    char txt[500];
    if (!a || !b || !w || !r) goto fuera;
    for (size_t i = 0; i < nfil; i++)
        if (todas || filas[i].escena == esc) {
            a[n] = filas[i].d1, b[n] = filas[i].d2, w[n] = filas[i].w2;
            r[n] = filas[i].d1 ? (uint32_t)(1000.0 * filas[i].d2 / filas[i].d1 + 0.5) : 0;
            n++;
        }
    if (!n) goto fuera;
    qsort(a, n, sizeof *a, cmp_u32), qsort(b, n, sizeof *b, cmp_u32), qsort(w, n, sizeof *w, cmp_u32), qsort(r, n, sizeof *r, cmp_u32);
    snprintf(txt, sizeof txt, "%-6s %6u | 1.ª %6.2f %6.2f %6.2f %6.2f | 2.ª %6.2f %6.2f %6.2f %6.2f | 2.ª+despertar %6.2f %6.2f | 2.ª/1.ª p50 %.3f p90 %.3f p99 %.3f (mediana por dibujo %.3f)\n",
             nom, (unsigned)n, pct(a, n, .5) / 1e3, pct(a, n, .9) / 1e3, pct(a, n, .99) / 1e3, a[n - 1] / 1e3, pct(b, n, .5) / 1e3, pct(b, n, .9) / 1e3,
             pct(b, n, .99) / 1e3, b[n - 1] / 1e3, pct(w, n, .5) / 1e3, pct(w, n, .99) / 1e3, pct(a, n, .5) ? (double)pct(b, n, .5) / pct(a, n, .5) : 0.0,
             pct(a, n, .9) ? (double)pct(b, n, .9) / pct(a, n, .9) : 0.0, pct(a, n, .99) ? (double)pct(b, n, .99) / pct(a, n, .99) : 0.0, pct(r, n, .5) / 1e3);
    if (f) fputs(txt, f);
    pant_("%s", txt);
fuera:
    free(a), free(b), free(w), free(r);
}

void banco_d7_resumen(FILE* f) {
    char txt[600];
    int32_t vistas[32];
    int nv = 0;
    uint64_t s_sinc = 0;

    if (!activo) return;
    activo = 0;
    zonas_d7_gancho = NULL;
    if (ft) fclose(ft), ft = NULL;
    if (hilo >= 0) {
        parar = 1;
        sem_dar(&s_trabajo);
        (void)plat_hilo_esperar(hilo, NULL, 0);
        hilo = -1;
    }
    for (size_t i = 0; i < nfil; i++) {
        int k;
        s_sinc += filas[i].sinc;
        for (k = 0; k < nv && vistas[k] != filas[i].escena; k++) {}
        if (k == nv && nv < 32) vistas[nv++] = filas[i].escena;
    }
    snprintf(txt, sizeof txt, "D7 (T9.12b-3): %llu dibujos; FIFO iguales %llu de %llu%s; MEM1 igual %s; tics de MusyX en la 2.ª %llu; la 2.ª cedió %llu; "
             "copia media %.2f ms (fuera de la medida)\n", (unsigned long long)n_dib, (unsigned long long)n_fifo_ig, (unsigned long long)n_dib,
             con_i2 && fifo_bufer ? (n_fifo_ig == n_dib ? " (TODAS)" : " (HAY DISTINTAS)") : " (sin comparar)",
             comparar_ram ? (n_ram_ig == n_dib ? "en todos" : "NO en todos") : "sin comparar", (unsigned long long)n_tics_i2, (unsigned long long)n_cede,
             nfil ? (double)s_sinc / (double)nfil / 1e3 : 0.0);
    if (f) fputs(txt, f);
    pant_("%s", txt);
    {
        char hj[160] = "", hd[160] = "";
        size_t kj = 0, kd = 0;
        for (unsigned c = 0; c < 16; c++) {
            if (nucleos_vistos_j[c] && kj < sizeof hj) kj += (size_t)snprintf(hj + kj, sizeof hj - kj, " %u:%u", c, nucleos_vistos_j[c]);
            if (nucleos_vistos_d7[c] && kd < sizeof hd) kd += (size_t)snprintf(hd + kd, sizeof hd - kd, " %u:%u", c, nucleos_vistos_d7[c]);
        }
        snprintf(txt, sizeof txt, "D7: traducidos en la 1.ª copia: RAM %llu, pilas %llu, objetos %llu, funciones %llu; %llu bytes de estáticos por copia; dibujos por "
                 "núcleo (núcleo:dibujos) del juego%s y de la 2.ª%s; con los dos en el MISMO núcleo %llu; cambios de núcleo del hilo d7 %llu\n",
                 (unsigned long long)tr_ram, (unsigned long long)tr_pil, (unsigned long long)tr_obj, (unsigned long long)tr_fn, (unsigned long long)bytes_estat,
                 hj, hd, (unsigned long long)n_mismo_nucleo, (unsigned long long)n_mueve);
    }
    if (f) fputs(txt, f);
    pant_("%s", txt);
    {
        const char* cab = "D7 por escena: ms por dibujo p50 p90 p99 máx (1.ª = el dibujo de hoy, con sus zonas; 2.ª = i2_fn_80011884 dentro de su hilo)\n";
        if (f) fputs(cab, f);
        pant_("%s", cab);
    }
    for (int k = 0; k < nv; k++) {
        char nom[16];
        snprintf(nom, sizeof nom, "%d", vistas[k]);
        linea(f, nom, vistas[k], 0);
    }
    linea(f, "todas", 0, 1);
}
