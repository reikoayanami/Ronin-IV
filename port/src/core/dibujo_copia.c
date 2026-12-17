/* RKO (03/12/26 10:42) — T9.12b-1 (B): SCON4_DIBUJO_COPIA, diagnóstico del plan B de H1 (ADR 008, T9.12b): el dibujo del juego del frame N (fn_80011884 y lo
 * que cuelga: HSD_StartRender + fn_80011B58 + HSD_EndRender + TsksExec(0x19, 0x1E) + fn_80086A60) sobre una COPIA de la RAM de consola, en el
 * mismo hilo: se guarda MEM1 antes, se llama al dibujo de verdad y después se TIRA lo que escribió en MEM1 (se devuelve cada página
 * cambiada a como estaba), salvo la FIFO (gx_fifo, en el montón del host: no se toca). Es lo mismo que ejecutar el dibujo sobre una copia
 * y quedarse solo con la FIFO. Si la simulación (lockstep) y la FIFO salen iguales, el dibujo no escribe nada que necesite la lógica.
 * Solo en scon4-core (envoltorio de enlazador -Wl,--wrap=fn_80011884 en port/CMakeLists.txt); sin la variable, __real_fn_80011884 tal cual.
 *   SCON4_DIBUJO_COPIA=1|copia   tirar las escrituras del dibujo en MEM1 (0x80000000-0x81800000)
 *   SCON4_DIBUJO_COPIA=diferir   (RKO (03/12/26 10:49)) como copia, pero lo que escribió el dibujo N se vuelve a escribir en la RAM al entrar en el
 *                                fn_80011804 siguiente (la copia al XFB, tras la lógica del N+1), salvo los bytes que la lógica cambió entre
 *                                medias (conflictos: se queda lo de la lógica, como en la consola): el plan B con la vuelta de lo escrito al
 *                                juntarse los dos hilos. Si da IGUAL, la lógica del N+1 no lee nada de lo que escribe el dibujo del N.
 *   SCON4_DIBUJO_COPIA=medir     solo medir (instantáneas y diferencias, nada se tira): tiene que dar el lockstep de siempre
 *   SCON4_DIBUJO_COPIA_GUARDA=A-B[,A-B…]  (copia) direcciones de consola [A, B) cuyas escrituras del dibujo SÍ se quedan (la bisección)
 *   SCON4_DIBUJO_COPIA_HOST=A-B[,A-B…]    (copia) direcciones del host [A, B) (estáticos del port: nm) que también se devuelven
 *   SCON4_DIBUJO_COPIA_LOG=F|auto  registro (auto = <SCON4_PAD_LOG>.dibujo): una fila por dibujo (F …), el detalle de las primeras SCON4_DIBUJO_COPIA_DETALLE (50) y, al salir,
 *                                las páginas y los rangos de bytes que escribió el dibujo en todo el pase; con él se comparan también
 *                                la pila de la corrutina del dibujo y los estáticos del host ([__data_start, _end)): más lento.
 * Cuenta además, por dibujo, el tiempo virtual que avanza (OSGetTime: busy_tick en cada OSRestoreInterrupts), los retraces de VI, los
 * cambios de hilo de consola (envoltorio de coro_switch_to: a otro hilo que el del dibujo) y los tics de MusyX (gos_musyx_tic_gancho, si
 * nadie lo usa) dentro y fuera del dibujo: lo que se tiraría de otro código que corra DENTRO del dibujo. Todo el estado propio va en el
 * montón (dc): en los estáticos del host solo queda el puntero, que no cambia tras el arranque. Ganchos débiles para otro diagnóstico
 * (dibujo_gancho_ini/_fin): un solo __wrap_fn_80011884 en scon4-core. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "coro.h"
#include "guest/gmem.h"
#include "os/gos.h"
#include "os/sonido.h"

u32 VIGetRetraceCount(void);
void __real_fn_80011884(void);
void __wrap_fn_80011884(void);
void __real_coro_switch_to(Coro* from, Coro* to);
void __wrap_coro_switch_to(Coro* from, Coro* to);
/* otro diagnóstico de la zona del dibujo (p. ej. el de A, T9.12b-1) puede definir estos dos: se llaman antes y después del dibujo */
void dibujo_gancho_ini(void) __attribute__((weak));
void dibujo_gancho_fin(void) __attribute__((weak));
#if defined(_WIN32)
/* RKO (11/12/26 18:40) — T10.1 (F10, ADR 009): en PE los límites los da el guion de enlace de MinGW (__data_start__ … __bss_end__). Entre .data y
 * .bss quedan .rdata/.pdata/.xdata (solo lectura): se leen y comparan; devolverlas no las cambia, porque nunca difieren. */
extern char __data_start__[], __bss_end__[];
#define __data_start __data_start__
#define _end __bss_end__
#else
extern char __data_start[], _end[];
#endif

#define DC_MEM1 0x01800000u
#define DC_PILAS 0x00800000u
#define DC_PAG 4096u
#define DC_NRANGO 2048 /* rangos de GUARDA y HOST (la bisección) */

typedef struct {
    uintptr_t lo, hi;
} DcRango;

typedef struct {
    int modo; /* 1 = medir, 2 = copia, 3 = diferir */
    int en_dibujo;
    OSThread* hilo;
    uint32_t cambios, tics_dentro, tics_fuera;
    void (*tic_prev)(int fin);
    unsigned char *ram0, *pil0, *host0;
    uintptr_t host_lo, host_hi;
    uint32_t pil_lo, pil_len; /* la pila de consola de la corrutina del dibujo */
    DcRango guarda[DC_NRANGO], hostr[DC_NRANGO];
    int nguarda, nhostr;
    FILE* log;
    uint32_t detalle, n;
    /* totales del pase */
    uint64_t ram_bytes, pil_bytes, host_bytes, dt_tot, devueltas;
    uint32_t f_tiempo, f_retrace, f_cambio, f_tic;
    uint32_t *cnt_ram, *cnt_pil, *cnt_host; /* por página: en cuántos dibujos cambió */
    uint32_t* uni;                          /* MEM1: bit por palabra de 4 bytes escrita alguna vez por el dibujo */
    DcRango* r;                             /* rangos del dibujo en curso (para el detalle) */
    size_t nr, capr;
    unsigned char apartado[DC_PAG]; /* dc_devolver: los bytes de las guardas de una página */
    /* diferir: lo que escribió el último dibujo (dirección de consola, valor de antes y de después), pendiente de volver a la RAM */
    uint32_t* w_dir;
    unsigned char *w_antes, *w_despues, *w_tmp;
    void (*pad_prev)(void); /* el gos_pad_replay_hook de pad.c (el hash del SCON4_PAD_LOG): diferir lo envuelve */
    size_t w_n, w_cap;
    int w_pend;
    uint64_t w_bytes, w_conflictos, w_vueltas, w_tarde;
    /* RKO (03/12/26 10:57): censo (con el registro) de las tareas de las prioridades 0x19-0x1D, las que corre el TsksExec(0x19, 0x1E) del dibujo */
    uint32_t tsk_fn[128], tsk_n[128], ntsk; /* bytes devueltos, bytes en conflicto, vueltas en fn_80011804, vueltas en el dibujo siguiente */
} DibujoCopia;

static DibujoCopia* dc; /* NULL = apagado (lo de siempre) */
#define DC_NOMBRE(m) ((m) == 1 ? "medir" : (m) == 3 ? "diferir" : "copia")

static int dc_rangos(const char* s, DcRango* v, int max) {
    int n = 0;
    while (s && *s && n < max) {
        char* e;
        unsigned long long a = strtoull(s, &e, 0), b;
        if (*e != '-') break;
        b = strtoull(e + 1, &e, 0);
        v[n].lo = (uintptr_t)a, v[n].hi = (uintptr_t)b, n++;
        s = (*e == ',') ? e + 1 : NULL;
    }
    return n;
}

static void td_tic(int fin);
static void dc_tic(int fin) {
    if (dc && dc->tic_prev) dc->tic_prev(fin);
    if (dc && !fin) {
        if (dc->en_dibujo) dc->tics_dentro++;
        else dc->tics_fuera++;
    }
    td_tic(fin);
}

void __wrap_coro_switch_to(Coro* from, Coro* to) {
    /* switch_to (os/gos.c) fija el hilo en curso ANTES de cambiar: si ya no es el del dibujo, el dibujo cede a otro hilo de consola
     * (las llamadas al host de gos_host.c no cambian de hilo y no cuentan) */
    if (dc && dc->en_dibujo && OSGetCurrentThread() != dc->hilo) dc->cambios++;
    __real_coro_switch_to(from, to);
}

/* rangos de [a, a+len) que difieren de [b, …) (por palabras de 4 bytes; se juntan si quedan a ≤ 16 bytes); bytes = los bytes distintos.
 * cnt (por página) y uni (bit por palabra) si no son NULL; con guardar, los rangos van a dc->r (direcciones: base + desplazamiento). */
static uint64_t dc_dif(const unsigned char* a, const unsigned char* b, size_t len, uintptr_t base, uint32_t* cnt, uint32_t* uni, int guardar,
                       size_t* nrangos) {
    uint64_t bytes = 0;
    size_t nr = 0;
    uintptr_t rlo = 0, rhi = 0;
    int abierto = 0;
    for (size_t p = 0; p < len; p += DC_PAG) {
        size_t pl = len - p < DC_PAG ? len - p : DC_PAG;
        if (memcmp(a + p, b + p, pl) == 0) continue;
        if (cnt) cnt[p / DC_PAG]++;
        for (size_t o = p; o < p + pl; o += 4) {
            uint32_t x, y;
            memcpy(&x, a + o, 4), memcpy(&y, b + o, 4);
            if (x == y) continue;
            for (int k = 0; k < 4; k++) bytes += a[o + k] != b[o + k];
            if (uni) uni[o / 128] |= 1u << ((o / 4) & 31);
            if (abierto && o <= rhi + 16) {
                rhi = o + 4;
                continue;
            }
            if (abierto) {
                nr++;
                if (guardar) {
                    if (dc->nr == dc->capr) dc->capr = dc->capr ? dc->capr * 2 : 256, dc->r = realloc(dc->r, dc->capr * sizeof(DcRango));
                    dc->r[dc->nr].lo = base + rlo, dc->r[dc->nr].hi = base + rhi, dc->nr++;
                }
            }
            rlo = o, rhi = o + 4, abierto = 1;
        }
    }
    if (abierto) {
        nr++;
        if (guardar) {
            if (dc->nr == dc->capr) dc->capr = dc->capr ? dc->capr * 2 : 256, dc->r = realloc(dc->r, dc->capr * sizeof(DcRango));
            dc->r[dc->nr].lo = base + rlo, dc->r[dc->nr].hi = base + rhi, dc->nr++;
        }
    }
    if (nrangos) *nrangos = nr;
    return bytes;
}

/* devuelve las páginas de MEM1 que cambió el dibujo a la instantánea, salvo los bytes de los rangos GUARDA (se apartan, se devuelve la página
 * entera y se vuelven a poner) */
static uint32_t dc_devolver(unsigned char* ram, const unsigned char* r0) {
    unsigned char* apartado = dc->apartado;
    uint32_t n = 0;
    for (uint32_t p = 0; p < DC_MEM1; p += DC_PAG) {
        uint32_t a = GMEM_BASE + p, b = a + DC_PAG;
        if (memcmp(ram + p, r0 + p, DC_PAG) == 0) continue;
        n++;
        for (int i = 0; i < dc->nguarda; i++) {
            uint32_t lo = (uint32_t)dc->guarda[i].lo, hi = (uint32_t)dc->guarda[i].hi;
            if (lo < a) lo = a;
            if (hi > b) hi = b;
            if (lo < hi) memcpy(apartado + (lo - a), ram + (lo - GMEM_BASE), hi - lo);
        }
        memcpy(ram + p, r0 + p, DC_PAG);
        for (int i = 0; i < dc->nguarda; i++) {
            uint32_t lo = (uint32_t)dc->guarda[i].lo, hi = (uint32_t)dc->guarda[i].hi;
            if (lo < a) lo = a;
            if (hi > b) hi = b;
            if (lo < hi) memcpy(ram + (lo - GMEM_BASE), apartado + (lo - a), hi - lo);
        }
    }
    return n;
}

/* diferir: apunta los bytes que cambió el dibujo (fuera de las guardas, que se quedan ya) con su valor de antes y el de después */
static void dc_apuntar(const unsigned char* ram, const unsigned char* r0) {
    dc->w_n = 0;
    for (uint32_t p = 0; p < DC_MEM1; p += DC_PAG) {
        if (memcmp(ram + p, r0 + p, DC_PAG) == 0) continue;
        for (uint32_t k = p; k < p + DC_PAG; k++) {
            uint32_t a = GMEM_BASE + k;
            int g = 0;
            if (ram[k] == r0[k]) continue;
            for (int i = 0; i < dc->nguarda && !g; i++) g = a >= dc->guarda[i].lo && a < dc->guarda[i].hi;
            if (g) continue;
            if (dc->w_n == dc->w_cap) {
                dc->w_cap = dc->w_cap ? dc->w_cap * 2 : 4096;
                dc->w_dir = realloc(dc->w_dir, dc->w_cap * 4), dc->w_antes = realloc(dc->w_antes, dc->w_cap), dc->w_despues = realloc(dc->w_despues, dc->w_cap);
                dc->w_tmp = realloc(dc->w_tmp, dc->w_cap);
                if (!dc->w_dir || !dc->w_antes || !dc->w_despues || !dc->w_tmp) abort();
            }
            dc->w_dir[dc->w_n] = a, dc->w_antes[dc->w_n] = r0[k], dc->w_despues[dc->w_n] = ram[k], dc->w_n++;
        }
    }
    dc->w_pend = 1;
}

/* diferir: vuelve a escribir lo apuntado, salvo donde la RAM ya no tiene el valor de antes (la lógica lo cambió: conflicto) */
static void dc_volver(int tarde) {
    unsigned char* ram = GMEM_HOST_BASE;
    uint32_t conf = 0;
    if (!dc || !dc->w_pend) return;
    for (size_t i = 0; i < dc->w_n; i++) {
        unsigned char* b = ram + (dc->w_dir[i] - GMEM_BASE);
        if (*b != dc->w_antes[i]) {
            if (dc->log && conf < 8) fprintf(dc->log, "C\t%u\t0x%08X\t%02X\t%02X\t%02X\n", dc->n, dc->w_dir[i], dc->w_antes[i], dc->w_despues[i], *b);
            conf++;
            continue;
        }
        *b = dc->w_despues[i];
    }
    if (conf && dc->log) fflush(dc->log); /* que se vean aunque el juego aborte después */
    dc->w_bytes += dc->w_n, dc->w_conflictos += conf, dc->w_pend = 0;
    if (tarde) dc->w_tarde++;
    else dc->w_vueltas++;
}

/* diferir: el gancho del mando (HSD_PadRenewMasterStatus, tras el dibujo y antes de la lógica) calcula el hash del SCON4_PAD_LOG. En la consola ese
 * hash ya ve lo que escribió el dibujo; aquí se pone lo apuntado SOLO mientras dura el gancho y se quita después (la lógica sigue sin verlo): el
 * hash compara el estado como si el dibujo hubiera escrito, y la lógica corre sin lo del dibujo hasta la vuelta en fn_80011804. */
extern void (*gos_pad_replay_hook)(void);
static void dc_pad_gancho(void) {
    unsigned char* ram = GMEM_HOST_BASE;
    if (!dc->w_pend) {
        dc->pad_prev();
        return;
    }
    for (size_t i = 0; i < dc->w_n; i++) {
        unsigned char* b = ram + (dc->w_dir[i] - GMEM_BASE);
        dc->w_tmp[i] = *b, *b = dc->w_despues[i];
    }
    dc->pad_prev();
    for (size_t i = 0; i < dc->w_n; i++) ram[dc->w_dir[i] - GMEM_BASE] = dc->w_tmp[i];
}

void __real_fn_80011804(void);
void __wrap_fn_80011804(void);
void __wrap_fn_80011804(void) {
    if (dc && dc->modo == 3) dc_volver(0);
    __real_fn_80011804();
}

/* el censo: la lista circular de tsk.c (centinelas en lbl_80222FC8[30], 0x10 B: siguiente +0, función +8; centinela = función 0); la misma
 * dirección en G4NJDA y SG4JDA */
static void dc_censo_tareas(void) {
    for (uint32_t pr = 0x19; pr < 0x1E; pr++) {
        uint32_t cab = 0x80222FC8u + pr * 0x10u, n = DP(gu32, cab)->v;
        for (int guarda = 0; n && n != cab && guarda < 4096; guarda++) {
            uint32_t fn = DP(gu32, n + 8)->v, i;
            if (fn == 0) break; /* el centinela de la prioridad siguiente */
            for (i = 0; i < dc->ntsk && dc->tsk_fn[i] != fn; i++) {
            }
            if (i == dc->ntsk && dc->ntsk < 128) dc->tsk_fn[dc->ntsk++] = fn;
            if (i < 128) dc->tsk_n[i]++;
            n = DP(gu32, n)->v;
        }
    }
}

static void dc_al_salir(void) {
    FILE* f = dc ? dc->log : NULL;
    if (!f) return;
    fprintf(f, "# fin: dibujos=%u ram_bytes=%llu pila_bytes=%llu host_bytes=%llu dt_ticks=%llu paginas_devueltas=%llu\n", dc->n,
            (unsigned long long)dc->ram_bytes, (unsigned long long)dc->pil_bytes, (unsigned long long)dc->host_bytes,
            (unsigned long long)dc->dt_tot, (unsigned long long)dc->devueltas);
    fprintf(f, "# diferir: bytes devueltos=%llu conflictos=%llu vueltas en fn_80011804=%llu en el dibujo siguiente=%llu\n", (unsigned long long)dc->w_bytes,
            (unsigned long long)dc->w_conflictos, (unsigned long long)dc->w_vueltas, (unsigned long long)dc->w_tarde);
    fprintf(f, "# dibujos con: tiempo_virtual=%u retrace=%u cambio_de_hilo=%u tic_musyx=%u; tics de MusyX dentro=%u fuera=%u\n", dc->f_tiempo,
            dc->f_retrace, dc->f_cambio, dc->f_tic, dc->tics_dentro, dc->tics_fuera);
    for (uint32_t i = 0; i < dc->ntsk; i++) fprintf(f, "T\t0x%08X\t%u\n", dc->tsk_fn[i], dc->tsk_n[i]);
    for (uint32_t p = 0; p < DC_MEM1 / DC_PAG; p++)
        if (dc->cnt_ram[p]) fprintf(f, "PR\t0x%08X\t%u\n", GMEM_BASE + p * DC_PAG, dc->cnt_ram[p]);
    for (uint32_t p = 0; p < DC_PILAS / DC_PAG; p++)
        if (dc->cnt_pil[p]) fprintf(f, "PP\t0x%08X\t%u\n", GMEM_BASE + DC_MEM1 + p * DC_PAG, dc->cnt_pil[p]);
    for (uintptr_t p = 0; p < (dc->host_hi - dc->host_lo + DC_PAG - 1) / DC_PAG; p++)
        if (dc->cnt_host[p]) fprintf(f, "PH\t0x%llX\t%u\n", (unsigned long long)(dc->host_lo + p * DC_PAG), dc->cnt_host[p]);
    /* la unión de lo escrito en MEM1 (por palabras), en rangos */
    {
        uint32_t lo = 0, abierto = 0;
        for (uint32_t w = 0; w <= DC_MEM1 / 4; w++) {
            int b = w < DC_MEM1 / 4 && (dc->uni[w / 32] >> (w & 31) & 1);
            if (b && !abierto) lo = w, abierto = 1;
            else if (!b && abierto) fprintf(f, "U\t0x%08X\t0x%08X\t%u\n", GMEM_BASE + lo * 4, GMEM_BASE + w * 4, (w - lo) * 4), abierto = 0;
        }
    }
    fclose(f);
    dc->log = NULL;
}

static void dc_iniciar(void) {
    static int visto;
    const char* e;
    if (visto) return;
    visto = 1;
    e = getenv("SCON4_DIBUJO_COPIA");
    if (!e || !*e || strcmp(e, "0") == 0) return;
    dc = calloc(1, sizeof(*dc));
    if (!dc) abort();
    dc->modo = strcmp(e, "medir") == 0 ? 1 : strcmp(e, "diferir") == 0 ? 3 : 2;
    dc->ram0 = malloc(DC_MEM1);
    dc->nguarda = dc_rangos(getenv("SCON4_DIBUJO_COPIA_GUARDA"), dc->guarda, DC_NRANGO);
    dc->nhostr = dc_rangos(getenv("SCON4_DIBUJO_COPIA_HOST"), dc->hostr, DC_NRANGO);
    dc->cnt_ram = calloc(DC_MEM1 / DC_PAG, 4);
    dc->uni = calloc(DC_MEM1 / 128, 4);
    e = getenv("SCON4_DIBUJO_COPIA_LOG");
    if (e && strcmp(e, "auto") == 0) { /* «auto»: junto al SCON4_PAD_LOG de la ejecución (el lockstep pone uno por escenario y variante) */
        const char* pl = getenv("SCON4_PAD_LOG");
        static char ruta[4096]; /* T9.12b-1 (B): solo con la variable (herramienta) */
        e = NULL;
        if (pl && *pl && strlen(pl) + 8 < sizeof(ruta)) snprintf(ruta, sizeof(ruta), "%s.dibujo", pl), e = ruta;
    }
    if (e && *e) {
        dc->log = fopen(e, "w");
        if (!dc->log) perror("SCON4_DIBUJO_COPIA_LOG");
    }
    e = getenv("SCON4_DIBUJO_COPIA_DETALLE");
    dc->detalle = e && *e ? (uint32_t)strtoul(e, NULL, 0) : 50;
    if (dc->log || dc->nhostr) {
        dc->host_lo = (uintptr_t)__data_start & ~(uintptr_t)(DC_PAG - 1), dc->host_hi = (uintptr_t)_end;
        dc->host0 = malloc(dc->host_hi - dc->host_lo);
        dc->cnt_host = calloc((dc->host_hi - dc->host_lo) / DC_PAG + 1, 4);
    }
    if (dc->log) {
        dc->pil0 = malloc(DC_PILAS);
        dc->cnt_pil = calloc(DC_PILAS / DC_PAG, 4);
        fprintf(dc->log, "# SCON4_DIBUJO_COPIA=%s guarda=%d host=%d; host [0x%llX, 0x%llX)\n", DC_NOMBRE(dc->modo), dc->nguarda, dc->nhostr,
                (unsigned long long)dc->host_lo, (unsigned long long)dc->host_hi);
        fprintf(dc->log, "# F\tn\tretrace\tdt_ticks\tretraces\tcambios\ttics\tram_bytes\tram_rangos\tpila_bytes\thost_bytes\thost_rangos\tdevueltas\n");
        atexit(dc_al_salir);
    }
    if (!dc->ram0 || !dc->cnt_ram || !dc->uni || ((dc->log || dc->nhostr) && (!dc->host0 || !dc->cnt_host)) || (dc->log && (!dc->pil0 || !dc->cnt_pil)))
        abort();
    if (dc->modo == 3 && gos_pad_replay_hook) dc->pad_prev = gos_pad_replay_hook, gos_pad_replay_hook = dc_pad_gancho;
    if (gos_musyx_tic_gancho != dc_tic) dc->tic_prev = gos_musyx_tic_gancho, gos_musyx_tic_gancho = dc_tic;
    fprintf(stderr, "SCON4_DIBUJO_COPIA: %s (diagnóstico de T9.12b-1; guarda %d, host %d)\n", DC_NOMBRE(dc->modo), dc->nguarda, dc->nhostr);
}

static int dc_en_host(uintptr_t lo, uintptr_t hi, uintptr_t a) { return a >= lo && a < hi; }

void __wrap_fn_80011884(void) {
    unsigned char* ram = GMEM_HOST_BASE;
    unsigned char* pil;
    uint32_t rt0;
    OSTime t0;
    dc_iniciar();
    if (!dc) {
        if (dibujo_gancho_ini) dibujo_gancho_ini();
        __real_fn_80011884();
        if (dibujo_gancho_fin) dibujo_gancho_fin();
        return;
    }
    /* la pila de la corrutina en curso (la del dibujo), no la ventana entera: entre pila y pila hay páginas de guarda sin acceso (coro.c) */
    {
        Coro* c = coro_actual();
        pil = NULL, dc->pil_lo = 0, dc->pil_len = 0;
        if (c && c->stack_lo && c->stack_size <= DC_PILAS) pil = DP(unsigned char, c->stack_lo), dc->pil_lo = c->stack_lo, dc->pil_len = c->stack_size;
    }
    dc_volver(1); /* diferir: si no hubo fn_80011804 entre medias (otro bucle), lo pendiente vuelve aquí */
    memcpy(dc->ram0, ram, DC_MEM1);
    if (dc->pil0 && pil) memcpy(dc->pil0, pil, dc->pil_len);
    if (dc->host0) memcpy(dc->host0, (void*)dc->host_lo, dc->host_hi - dc->host_lo);
    if (dc->log) dc_censo_tareas();
    rt0 = VIGetRetraceCount();
    t0 = OSGetTime();
    dc->hilo = OSGetCurrentThread();
    dc->cambios = 0;
    {
        uint32_t td0 = dc->tics_dentro;
        dc->en_dibujo = 1;
        if (dibujo_gancho_ini) dibujo_gancho_ini();
        __real_fn_80011884();
        if (dibujo_gancho_fin) dibujo_gancho_fin();
        dc->en_dibujo = 0;
        {
            OSTime dt = OSGetTime() - t0;
            uint32_t drt = VIGetRetraceCount() - rt0, tics = dc->tics_dentro - td0;
            size_t rr = 0, hr = 0;
            int det = dc->log && dc->n < dc->detalle;
            uint64_t rb, pb = 0, hb = 0;
            uint32_t dev = 0;
            dc->nr = 0;
            rb = dc_dif(ram, dc->ram0, DC_MEM1, GMEM_BASE, dc->cnt_ram, dc->uni, det, &rr);
            if (dc->pil0 && pil) pb = dc_dif(pil, dc->pil0, dc->pil_len, dc->pil_lo, dc->cnt_pil + (dc->pil_lo - GMEM_BASE - DC_MEM1) / DC_PAG, NULL, det, NULL);
            if (dc->host0 && dc->log) hb = dc_dif((const unsigned char*)dc->host_lo, dc->host0, dc->host_hi - dc->host_lo, dc->host_lo, dc->cnt_host, NULL, det, &hr);
            if (dc->modo == 3) dc_apuntar(ram, dc->ram0);
            if (dc->modo >= 2) {
                dev = dc_devolver(ram, dc->ram0);
                for (int i = 0; i < dc->nhostr; i++) {
                    uintptr_t lo = dc->hostr[i].lo, hi = dc->hostr[i].hi;
                    if (lo < dc->host_lo) lo = dc->host_lo;
                    if (hi > dc->host_hi) hi = dc->host_hi;
                    /* nunca el propio dc (está en el montón: no cae aquí) ni nada fuera de [__data_start, _end) */
                    if (lo < hi && dc_en_host(dc->host_lo, dc->host_hi, lo))
                        memcpy((void*)lo, dc->host0 + (lo - dc->host_lo), hi - lo);
                }
            }
            dc->ram_bytes += rb, dc->pil_bytes += pb, dc->host_bytes += hb, dc->dt_tot += (uint64_t)dt, dc->devueltas += dev;
            dc->f_tiempo += dt != 0, dc->f_retrace += drt != 0, dc->f_cambio += dc->cambios != 0, dc->f_tic += tics != 0;
            if (dc->log) {
                fprintf(dc->log, "F\t%u\t%u\t%lld\t%u\t%u\t%u\t%llu\t%lu\t%llu\t%llu\t%lu\t%u\n", dc->n, rt0, (long long)dt, drt, dc->cambios, tics,
                        (unsigned long long)rb, (unsigned long)rr, (unsigned long long)pb, (unsigned long long)hb, (unsigned long)hr, dev);
                if (det)
                    for (size_t i = 0; i < dc->nr; i++) {
                        uintptr_t lo = dc->r[i].lo;
                        const char* z = lo < GMEM_BASE + DC_MEM1 && lo >= GMEM_BASE ? "R" : (lo >= GMEM_BASE + DC_MEM1 && lo < GMEM_BASE + DC_MEM1 + DC_PILAS ? "P" : "H");
                        if (dc->host0 && lo >= dc->host_lo && lo < dc->host_hi) z = "H";
                        fprintf(dc->log, "%s\t%u\t0x%llX\t0x%llX\t%llu\n", z, dc->n, (unsigned long long)lo, (unsigned long long)dc->r[i].hi,
                                (unsigned long long)(dc->r[i].hi - lo));
                    }
            }
            dc->n++;
        }
    }
}

/* ===================================================================================================================================
 * RKO (03/12/26 10:48) — T9.12b-1 (B), punto 4: SCON4_TIC_DIAG, el tic de MusyX (snd_handle_irq_801FA458, hardware.c; cada 5 ms de tiempo virtual desde la
 * interrupción de la AI DMA: salCallback_801FBF80 → call_user_callback de hw_dolphin.c). Envoltorios (solo scon4-core) de sus dos piezas que
 * no ve el juego: salCtrlDsp (la lista de órdenes de la DSP y la foto para el mezclador del host) y salHandleAuxProcessing (los callbacks
 * auxiliares: la reverb HI y el eco de GNT4 sobre los búferes auxA/auxB de MEM1). Sin la variable, __real_X tal cual.
 *   SCON4_TIC_DIAG=medir     cronometra (CLOCK_MONOTONIC) el tic entero (gos_musyx_tic_gancho), salCtrlDsp y salHandleAuxProcessing, y cuenta
 *                            los bytes de MEM1 que cambia cada salHandleAuxProcessing (instantánea y comparación: lento); nada cambia
 *   SCON4_TIC_DIAG=tiempo    (RKO (03/12/26 10:54)) solo cronometra (sin la instantánea de MEM1 de «medir», que infla el tic)
 *   SCON4_TIC_DIAG=aux_diferido  (RKO (03/12/26 10:54)) salHandleAuxProcessing no corre en el tic: se apunta (con su salAuxFrame) y las apuntadas corren en
 *                            orden justo antes del gancho del mando (el hash del SCON4_PAD_LOG): lo que haría otro hilo que se junta con la
 *                            simulación solo ahí. Si --sonido sale IGUAL, la lógica no lee nada de lo que escribe y puede ir aparte.
 *                            (RKO (03/12/26 10:56)) También se juntan antes de las llamadas del juego que cambian los auxiliares (envoltorios:
 *                            sndSetAuxProcessingCallbacks, sndAuxCallbackPrepareReverbHI/PrepareDelay, sndAuxCallbackUpdateSettingsReverbHI;
 *                            code_800cf300.c las llama por nombre): sin eso, una apuntada con el estudio aún sin callback corría ya con él.
 *   SCON4_TIC_DIAG=sin_aux   NO llama a salHandleAuxProcessing (¿lo que hace la reverb en el hilo de la simulación se ve? con lockstep --sonido)
 *   SCON4_TIC_DIAG_LOG=F|auto  el resumen (al salir; auto = <SCON4_PAD_LOG>.tic) */
#include <time.h>
void __real_salHandleAuxProcessing(void);
void __wrap_salHandleAuxProcessing(void);
void __real_salCtrlDsp(void* dest);
void __wrap_salCtrlDsp(void* dest);

typedef struct {
    int modo; /* 1 = medir, 2 = sin_aux, 3 = tiempo, 4 = aux_diferido */
    uint8_t pend[256];     /* aux_diferido: el salAuxFrame de cada llamada apuntada */
    uint32_t npend, max_pend;
    uint64_t diferidas, juntes_juego;
    void (*pad_prev)(void);
    FILE* log;
    uint64_t t_tic0, ns_tic, ns_aux, ns_ctrl, n_tic, n_aux, n_ctrl, aux_bytes, aux_con_cambios;
    unsigned char* ram0;
} TicDiag;
static TicDiag* td; /* NULL = apagado */
#define TD_NOMBRE(m) ((m) == 1 ? "medir" : (m) == 2 ? "sin_aux" : (m) == 3 ? "tiempo" : "aux_diferido")
extern gu8 salAuxFrame; /* hw_dspctrl.c / hardware.c: el trío de búferes auxiliares (0-2) */

/* aux_diferido: corre las apuntadas, en orden, cada una con el salAuxFrame que tenía al apuntarse */
static void td_juntar(void) {
    uint8_t ahora;
    if (!td || !td->npend) return;
    ahora = salAuxFrame.v;
    for (uint32_t i = 0; i < td->npend; i++) salAuxFrame.v = td->pend[i], __real_salHandleAuxProcessing();
    salAuxFrame.v = ahora;
    td->diferidas += td->npend, td->npend = 0;
}
static void td_pad_gancho(void) {
    td_juntar();
    td->pad_prev();
}

static uint64_t td_ns(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000000000u + (uint64_t)t.tv_nsec;
}

static void td_al_salir(void) {
    if (!td || !td->log) return;
    fprintf(td->log, "# SCON4_TIC_DIAG=%s (T9.12b-1 B): tics=%llu ns_tic=%llu salCtrlDsp=%llu ns_ctrl=%llu salHandleAuxProcessing=%llu ns_aux=%llu\n",
            TD_NOMBRE(td->modo), (unsigned long long)td->n_tic, (unsigned long long)td->ns_tic, (unsigned long long)td->n_ctrl,
            (unsigned long long)td->ns_ctrl, (unsigned long long)td->n_aux, (unsigned long long)td->ns_aux);
    if (td->n_tic)
        fprintf(td->log, "media por tic (µs): tic %.2f  ctrl %.2f  aux %.2f  resto %.2f\n", td->ns_tic / 1e3 / td->n_tic, td->ns_ctrl / 1e3 / td->n_tic,
                td->ns_aux / 1e3 / td->n_tic, ((double)td->ns_tic - td->ns_ctrl - td->ns_aux) / 1e3 / td->n_tic);
    if (td->modo == 4) fprintf(td->log, "aux_diferido: %llu juntadas; como mucho %u pendientes a la vez; %llu llamadas del juego a los auxiliares\n", (unsigned long long)td->diferidas,
                td->max_pend, (unsigned long long)td->juntes_juego);
    fprintf(td->log, "salHandleAuxProcessing que cambiaron MEM1: %llu de %llu (bytes cambiados en total %llu)\n", (unsigned long long)td->aux_con_cambios,
            (unsigned long long)td->n_aux, (unsigned long long)td->aux_bytes);
    fclose(td->log);
    td->log = NULL;
}

static void td_iniciar(void) {
    static int visto;
    const char* e;
    if (visto) return;
    visto = 1;
    e = getenv("SCON4_TIC_DIAG");
    if (!e || !*e || strcmp(e, "0") == 0) return;
    td = calloc(1, sizeof(*td));
    if (!td) abort();
    td->modo = strcmp(e, "sin_aux") == 0 ? 2 : strcmp(e, "tiempo") == 0 ? 3 : strcmp(e, "aux_diferido") == 0 ? 4 : 1;
    e = getenv("SCON4_TIC_DIAG_LOG");
    if (e && strcmp(e, "auto") == 0) {
        const char* pl = getenv("SCON4_PAD_LOG");
        static char ruta[4096]; /* T9.12b-1 (B): solo con la variable (herramienta) */
        e = NULL;
        if (pl && *pl && strlen(pl) + 8 < sizeof(ruta)) snprintf(ruta, sizeof(ruta), "%s.tic", pl), e = ruta;
    }
    if (e && *e) {
        td->log = fopen(e, "w");
        if (td->log) atexit(td_al_salir);
    }
    if (td->modo == 1 && !(td->ram0 = malloc(DC_MEM1))) abort();
    if (gos_musyx_tic_gancho != dc_tic) {
        if (dc) dc->tic_prev = gos_musyx_tic_gancho;
        else if (gos_musyx_tic_gancho) fprintf(stderr, "SCON4_TIC_DIAG: el gancho del tic ya estaba puesto: no se cronometra el tic entero\n");
        if (!gos_musyx_tic_gancho || dc) gos_musyx_tic_gancho = dc_tic;
    }
    if (td->modo == 4 && gos_pad_replay_hook) td->pad_prev = gos_pad_replay_hook, gos_pad_replay_hook = td_pad_gancho;
    if (td->modo == 4 && !td->pad_prev) fprintf(stderr, "SCON4_TIC_DIAG: aux_diferido sin gancho del mando (sin SCON4_PAD_REPLAY/LOG): se juntan en el tic siguiente\n");
    fprintf(stderr, "SCON4_TIC_DIAG: %s (diagnóstico de T9.12b-1)\n", TD_NOMBRE(td->modo));
}

static void td_tic(int fin) {
    if (!td) return;
    if (!fin) td->t_tic0 = td_ns();
    else if (td->t_tic0) td->ns_tic += td_ns() - td->t_tic0, td->n_tic++, td->t_tic0 = 0;
}

void __wrap_salCtrlDsp(void* dest) {
    uint64_t t;
    td_iniciar();
    if (!td) {
        __real_salCtrlDsp(dest);
        return;
    }
    t = td_ns();
    __real_salCtrlDsp(dest);
    td->ns_ctrl += td_ns() - t, td->n_ctrl++;
}

void __wrap_salHandleAuxProcessing(void) {
    uint64_t t;
    td_iniciar();
    if (!td) {
        __real_salHandleAuxProcessing();
        return;
    }
    if (td->modo == 2) {
        td->n_aux++;
        return;
    }
    if (td->modo == 4) { /* se apunta; si se llenara (nunca: ≈ 4 por frame), se juntan antes */
        if (td->npend == sizeof(td->pend)) td_juntar();
        td->pend[td->npend++] = salAuxFrame.v, td->n_aux++;
        if (td->npend > td->max_pend) td->max_pend = td->npend;
        if (!td->pad_prev && td->npend > 1) { /* sin gancho del mando: la anterior se junta ya (un tic de retraso) */
            uint8_t ult = td->pend[--td->npend];
            td_juntar();
            td->pend[td->npend++] = ult;
        }
        return;
    }
    if (td->modo == 3) {
        t = td_ns();
        __real_salHandleAuxProcessing();
        td->ns_aux += td_ns() - t, td->n_aux++;
        return;
    }
    memcpy(td->ram0, GMEM_HOST_BASE, DC_MEM1);
    t = td_ns();
    __real_salHandleAuxProcessing();
    td->ns_aux += td_ns() - t, td->n_aux++;
    {
        uint64_t b = 0;
        for (uint32_t p = 0; p < DC_MEM1; p += DC_PAG) {
            const unsigned char *x = GMEM_HOST_BASE + p, *y = td->ram0 + p;
            if (memcmp(x, y, DC_PAG) == 0) continue;
            for (uint32_t k = 0; k < DC_PAG; k++) b += x[k] != y[k];
        }
        td->aux_bytes += b, td->aux_con_cambios += b != 0;
    }
}

/* RKO (03/12/26 10:56) — T9.12b-1 (B): aux_diferido: lo apuntado se junta antes de que el juego cambie los auxiliares (como haría el hilo de la reverb) */
void __real_sndSetAuxProcessingCallbacks(u8 studio, void* auxA, void* userA, u8 midiA, u32 seqIdA, void* auxB, void* userB, u8 midiB, u32 seqIdB);
void __wrap_sndSetAuxProcessingCallbacks(u8 studio, void* auxA, void* userA, u8 midiA, u32 seqIdA, void* auxB, void* userB, u8 midiB, u32 seqIdB);
void __wrap_sndSetAuxProcessingCallbacks(u8 studio, void* auxA, void* userA, u8 midiA, u32 seqIdA, void* auxB, void* userB, u8 midiB, u32 seqIdB) {
    if (td) td->juntes_juego++, td_juntar();
    __real_sndSetAuxProcessingCallbacks(studio, auxA, userA, midiA, seqIdA, auxB, userB, midiB, seqIdB);
}
#define TD_JUNTAR_ANTES(nombre)                  \
    u32 __real_##nombre(void* x);                \
    u32 __wrap_##nombre(void* x);                \
    u32 __wrap_##nombre(void* x) {               \
        if (td) td->juntes_juego++, td_juntar(); \
        return __real_##nombre(x);               \
    }
TD_JUNTAR_ANTES(sndAuxCallbackPrepareReverbHI)
TD_JUNTAR_ANTES(sndAuxCallbackPrepareDelay)
TD_JUNTAR_ANTES(sndAuxCallbackUpdateSettingsReverbHI)
