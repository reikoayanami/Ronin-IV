/* RKO (20/11/26 01:25) — T8.16 (C): los efectos de MusyX en la salida del host: el flujo sin pérdidas de la DSP (os/dsp_cola.h, gos_dsp_flujo_*),
 * la ARAM del host y la colocación y mezcla de los bloques (audio/efectos.h). Sin hilos del juego ni dispositivo:
 *   1. CERRADO (lo de siempre: sin au_abrir), ni ARStartDMA ni una foto meten nada en el flujo y la secuencia es 0;
 *   2. ABIERTO, 400 operaciones al azar (escrituras en la ARAM por ARStartDMA de verdad, fotos de la DSP y números para fotos de la música):
 *      el consumidor las ve TODAS, en orden, con la numeración seguida y en su sitio las de la música; la ARAM del host (au_fx_aram) es
 *      igual a la de la consola EN CADA FOTO (cada foto lleva en su trozo la suma de la ARAM de la consola al meterla: punto de control) y
 *      entera al final (16 MiB);
 *   3. CON UN HILO CONSUMIDOR a la vez (40 000 eventos): nada se pierde ni se desordena, y el productor no espera; y CON EL TOPE (bajado
 *      para la prueba, sin consumidor) cada evento de más se sustituye por un PERDIDO con su número, que el host cuenta;
 *   4. LA COLOCACIÓN: el bloque de una foto de hora t cae en la muestra (t − t0)·2/1686 + 720; los seguidos se pegan (también con unos
 *      ticks de desfase); tras un hueco, donde dice su hora (un salto); el remuestreo 2 → 3 da los valores de la interpolación lineal
 *      exacta; la mezcla con la música satura a 16 bits y cuenta los recortes; consumir por trozos da lo mismo que de una vez.
 *   5. RKO (20/11/26 07:06) — T8.17 (B): EL FIR 2 → 3 (por defecto): igual, muestra a muestra, a la convolución directa con el prototipo (otra forma de
 *      escribirla) en 4 bloques seguidos de ruido; la continua sale exacta; un impulso cae en 720 + 1,5·k (el retardo compensado); un
 *      bloque a cero tras uno con sonido deja la cola; LA SALIDA FINAL DE LA DSP (SET_OPPOSITE_LR/OUTPUT): S en contrafase en L/R un tic
 *      después, sat16 y sat32; LA RAMPA del deslizador «efectos» (segunda salida) sin tocar la primera; y EL ANILLO DE SDL tras la pausa
 *      del port (el pendiente de T8.3): con un primer frame lento tras la pausa, 0 subflujos y vuelve a sonar con el objetivo lleno.
 *   6. RKO (23/11/26 21:44) — T8.24 (D): LO QUE LA AI DMA LEE DE LA RAM (el vídeo, au_fx_ai): el mismo FIR seguido, en su hora sin compensar el retardo
 *      (0,5 ms), L y R cada uno en su canal; la transición MusyX → vídeo tira los efectos desde ahí; las ganancias (1,0, sin «efectos»);
 *      48 kHz tal cual; tramos, tarde y raros. RKO (24/11/26 13:33) — T8.26 (B): y LA VUELTA DEL VÍDEO (los 2 búferes viejos y la foto nueva a fin + 480).
 * Uso: test_efectos ISO (sin la ISO, solo 3, 4, 5 y 6). */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio/efectos.h"
#include "audio/salida.h"
#include "audio/salida_prueba.h"
#include "boot.h"
#include "game/sdk.h"
#include "guestmem.h"
#include "os/dsp_cola.h"
#include "os/gos.h"
#include "os/sonido.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

void ARStartDMA(u32 type, u32 mainmem_addr, u32 aram_addr, u32 length);

#define BUF   0x80900000u /* origen de las escrituras en MEM1 */
#define LISTA 0x80920000u /* el trozo de cada foto: la suma de la ARAM de la consola */
#define ZONA  0x20000u    /* las escrituras caen en [0, ZONA) de la ARAM */

static u32 semilla = 12345;
static u32 azar(void) { return semilla = semilla * 1103515245u + 12345u, semilla >> 8; }
static u32 suma(const u8* p, u32 n) {
    u32 h = 2166136261u, i;
    for (i = 0; i < n; i++) h = (h ^ p[i]) * 16777619u;
    return h;
}

static AuEfectos fx;

/* ---- 1 y 2: con el AR del port de verdad ---- */
static void flujo_orden(void) {
    enum { N = 400 };
    static u64 esperado_tipo[N + 8], musica[N];
    u32 nm = 0, k, nev = 0, fotos = 0, malas = 0;
    DspColaTrozo t = {DSP_TROZO_LISTA, 0, LISTA, 4, 0};
    const DspEvento* e;
    u64 sec = 0;

    gos_sonido_fijar(1);
    /* 1. cerrado */
    memset(gmem_host(BUF), 0x5A, 0x100);
    ARStartDMA(ARQ_TYPE_MRAM_TO_ARAM, BUF, 0x100, 0x40);
    gos_dsp_cola_meter(LISTA, 4, 1, &t);
    CHECK(!gos_dsp_flujo_abierto() && gos_dsp_flujo_mirar() == NULL && gos_dsp_flujo_secuencia() == 0);

    /* 2. abierto */
    CHECK(au_fx_iniciar(&fx, 1) == 0);
    memcpy(fx.aram, gos_aram_host(0), AU_FX_ARAM); /* el host empieza donde está la consola (en el juego, las dos a cero) */
    gos_dsp_flujo_abrir();
    CHECK(gos_dsp_flujo_abierto());
    for (k = 0; k < N; k++) {
        u32 op = azar() % 4;
        if (op <= 1) { /* escritura */
            u32 n = 1 + azar() % 0x1000, a = azar() % (ZONA - n), i;
            u8* b = gmem_host(BUF);
            for (i = 0; i < n; i++) b[i] = (u8)azar();
            ARStartDMA(ARQ_TYPE_MRAM_TO_ARAM, BUF, a, n);
            esperado_tipo[++sec] = DSP_EV_ARAM;
        } else if (op == 2) { /* foto de la DSP con la suma de la consola */
            u32 h = suma(gos_aram_host(0), ZONA);
            DP(gu32, LISTA)->v = h;
            gos_dsp_cola_meter(LISTA, 4, 1, &t);
            esperado_tipo[++sec] = DSP_EV_FOTO;
        } else { /* una foto de la música */
            musica[nm++] = gos_dsp_flujo_secuencia();
            esperado_tipo[++sec] = 99;
            CHECK(musica[nm - 1] == sec);
        }
        if (k == N / 2) ARStartDMA(ARQ_TYPE_ARAM_TO_MRAM, BUF, 0x200, 0x40); /* una lectura: no es una escritura, no va */
    }
    /* el consumidor: el orden y las sumas */
    sec = 1;
    for (;;) {
        u32 i;
        for (i = 0; i < nm && musica[i] != sec; i++) {}
        if (i < nm) { /* el número de una foto de la música: no está en el flujo */
            sec++;
            continue;
        }
        e = gos_dsp_flujo_mirar();
        if (e == NULL) break;
        nev++;
        CHECK(e->secuencia == sec && e->tipo == esperado_tipo[sec]);
        if (e->tipo == DSP_EV_ARAM) au_fx_aram(&fx, e->aram, e->datos, e->bytes);
        if (e->tipo == DSP_EV_FOTO) {
            u32 h = (u32)gos_dsp_evento_foto(e)->datos[0] << 24 | (u32)gos_dsp_evento_foto(e)->datos[1] << 16 | (u32)gos_dsp_evento_foto(e)->datos[2] << 8 | gos_dsp_evento_foto(e)->datos[3];
            fotos++;
            if (h != suma(fx.aram, ZONA)) malas++;
        }
        gos_dsp_flujo_avanzar();
        sec++;
    }
    {
        DspFlujoCuentas c;
        gos_dsp_flujo_cuentas(&c);
        CHECK(c.eventos == nev && c.perdidas_fotos == 0 && c.perdidas_aram == 0 && c.pendientes < 4096);
    }
    CHECK(sec == N + 1);
    CHECK(fotos > 50 && malas == 0);
    CHECK(memcmp(fx.aram, gos_aram_host(0), AU_FX_ARAM) == 0);
    printf("test_efectos: flujo en orden: %u eventos (%u fotos, %u de la música aparte), ARAM del host = consola en las %u fotos y al final\n",
           nev, fotos, nm, fotos);
    gos_dsp_flujo_cerrar();
    CHECK(!gos_dsp_flujo_abierto() && gos_dsp_flujo_mirar() == NULL);
    au_fx_cerrar(&fx);
}

/* ---- 3: un hilo consumidor a la vez ---- */
#define NC 40000u
static volatile int listo;
static u8 espejo[ZONA], host[ZONA];
static u32 c_malas, c_vistos;
static void* consumidor(void* arg) {
    u64 sec = 1;
    (void)arg;
    while (c_vistos < NC) {
        const DspEvento* e = gos_dsp_flujo_mirar();
        if (e == NULL) continue;
        if (e->secuencia != sec) c_malas++;
        if (e->tipo == DSP_EV_ARAM) memcpy(host + e->aram, e->datos, e->bytes);
        else if (e->tipo == DSP_EV_FOTO) {
            u32 h = (u32)gos_dsp_evento_foto(e)->datos[0] << 24 | (u32)gos_dsp_evento_foto(e)->datos[1] << 16 | (u32)gos_dsp_evento_foto(e)->datos[2] << 8 | gos_dsp_evento_foto(e)->datos[3];
            if (h != suma(host, 4096)) c_malas++;
        } else c_malas++;
        gos_dsp_flujo_avanzar();
        sec++, c_vistos++;
    }
    return NULL;
}

static void flujo_hilo(void) {
    pthread_t h;
    DspColaTrozo t = {DSP_TROZO_LISTA, 0, LISTA, 4, 0};
    u32 k;

    memset(espejo, 0, sizeof espejo), memset(host, 0, sizeof host);
    gos_dsp_flujo_abrir();
    pthread_create(&h, NULL, consumidor, NULL);
    for (k = 0; k < NC; k++) {
        if (azar() % 3) {
            u32 n = 1 + azar() % 256, a = azar() % (4096 - n), i;
            u8* b = gmem_host(BUF);
            for (i = 0; i < n; i++) b[i] = (u8)azar();
            memcpy(espejo + a, b, n);
            gos_dsp_flujo_aram(a, b, n);
        } else {
            DP(gu32, LISTA)->v = suma(espejo, 4096);
            gos_dsp_cola_meter(LISTA, 4, 1, &t);
        }
    }
    pthread_join(h, NULL);
    CHECK(c_vistos == NC && c_malas == 0);
    CHECK(memcmp(espejo, host, 4096) == 0);
    CHECK(gos_dsp_flujo_mirar() == NULL);
    printf("test_efectos: con un hilo consumidor, %u eventos en orden y sin pérdidas\n", c_vistos);
    gos_dsp_flujo_cerrar();

    /* el tope: sin consumidor, pasado el tope cada evento se sustituye por un PERDIDO con su número (y el host lo cuenta) */
    {
        u32 i, perd_f = 0, perd_a = 0, buenos = 0;
        u64 sec = 1;
        DspFlujoCuentas c;
        const DspEvento* e;

        CHECK(au_fx_iniciar(&fx, 1) == 0);
        gos_dsp_flujo_fijar_tope(64 * 1024);
        gos_dsp_flujo_abrir();
        for (i = 0; i < 200; i++) {
            if (i % 2) gos_dsp_flujo_aram(i, gmem_host(BUF), 1000);
            else gos_dsp_cola_meter(LISTA, 4, 1, &t);
        }
        gos_dsp_flujo_cuentas(&c);
        CHECK(c.perdidas_fotos > 0 && c.perdidas_aram > 0 && c.max_pendientes <= 64 * 1024 + 200 * 48);
        while ((e = gos_dsp_flujo_mirar()) != NULL) {
            CHECK(e->secuencia == sec);
            if (e->tipo == DSP_EV_PERDIDO) {
                au_fx_perdido(&fx, e->aram);
                if (e->aram == DSP_EV_FOTO) perd_f++;
                else perd_a++;
            } else buenos++;
            gos_dsp_flujo_avanzar();
            sec++;
        }
        CHECK(sec == 201 && perd_f == c.perdidas_fotos && perd_a == c.perdidas_aram && buenos + perd_f + perd_a == 200);
        CHECK(fx.perdidas_fotos == perd_f && fx.perdidas_aram == perd_a);
        printf("test_efectos: con el tope (64 KiB, sin leer), %u eventos enteros y %u + %u perdidos con su número\n", buenos, perd_f, perd_a);
        gos_dsp_flujo_cerrar();
        gos_dsp_flujo_fijar_tope(0);
        au_fx_cerrar(&fx);
    }
}

/* ---- 4: la colocación, el remuestreo y la mezcla ---- */
static void colocacion(void) {
    int32_t l[AU_FX_TIC_32K], r[AU_FX_TIC_32K];
    static int16_t mus[2 * 4000], sal[2 * 4000], sal2[2 * 4000], cero[2 * 4000];
    const int64_t t0 = 1000, tic = 202320; /* 160 muestras × 1264,5 ticks */
    u32 i;

    CHECK(au_fx_iniciar(&fx, 0) == 0);
    fx.lineal = 1; /* T8.17: la lineal de T8.16 (SCON4_AUDIO_REMUESTREO=lineal); el FIR, en fir() */
    for (i = 0; i < AU_FX_TIC_32K; i++) l[i] = 3000, r[i] = -(int32_t)(i * 10);
    au_fx_bloque_prueba(&fx, t0, t0, l, r);            /* cae en 720 */
    au_fx_bloque_prueba(&fx, t0 + tic + 37, t0, l, r); /* desfase de 37 ticks: pegado en 960 */
    au_fx_bloque_prueba(&fx, t0 + 2 * tic - 60000, t0, l, r); /* −71 muestras: pegado en 1200 */
    CHECK(fx.saltos == 0 && fx.sig == 1440);
    au_fx_bloque_prueba(&fx, t0 + 10 * tic, t0, l, r); /* tras un hueco: donde dice su hora, 720 + 2400 */
    CHECK(fx.saltos == 1 && fx.sig == 3120 + 240);
    au_fx_mezclar(&fx, 0, 4000, 65536, cero, sal, NULL, NULL);
    for (i = 0; i < 720; i++) CHECK(sal[2 * i] == 0 && sal[2 * i + 1] == 0);
    CHECK(sal[2 * 720] == 0 && sal[2 * 721] == 2000 && sal[2 * 722] == 3000); /* x_ant = 0; (0 + 2·3000)/3; x0 + (x1 − x0)/3 */
    for (i = 722; i < 1440; i++) CHECK(sal[2 * i] == 3000);
    /* R: entrada j = 10·j con signo menos; la salida m del bloque está en −1 + 2m/3 */
    for (i = 3; i < 240; i++) {
        int32_t k = (int32_t)(2 * i) / 3 - 1, fr = (int32_t)(2 * i) % 3; /* entrada k (desde 0) y fracción */
        int32_t a = -10 * k, b = -10 * (k + 1), y = fr == 0 ? a : (a * (3 - fr) + b * fr) / 3;
        CHECK(sal[2 * (720 + i) + 1] == y);
    }
    CHECK(sal[2 * 960 + 1] == -1590); /* el bloque siguiente empieza con la última del anterior (x_ant = −1590) */
    for (i = 1440; i < 3120; i++) CHECK(sal[2 * i] == 0);
    CHECK(sal[2 * 3121] == 3000); /* tras el hueco, x_ant es la del bloque anterior (3000): sin escalón */
    /* lo consumido ya no está */
    au_fx_mezclar(&fx, 0, 4000, 65536, cero, sal2, NULL, NULL);
    for (i = 0; i < 4000; i++) CHECK(sal2[2 * i] == 0);
    au_fx_cerrar(&fx);

    /* por trozos = de una vez; saturación con la música; ganancia 0 = solo música; la segunda salida */
    CHECK(au_fx_iniciar(&fx, 0) == 0);
    fx.lineal = 1;
    for (i = 0; i < 4000; i++) mus[2 * i] = 32000, mus[2 * i + 1] = (int16_t)(-32000);
    for (i = 0; i < AU_FX_TIC_32K; i++) l[i] = 3000, r[i] = -3000;
    au_fx_bloque_prueba(&fx, t0, t0, l, r);
    au_fx_mezclar(&fx, 0, 700, 65536, mus, sal, mus, sal2);
    au_fx_mezclar(&fx, 700, 300, 65536, mus + 1400, sal + 1400, cero, sal2 + 1400);
    CHECK(sal[2 * 719] == 32000 && sal[2 * 722] == 32767 && sal[2 * 722 + 1] == -32768 && fx.recortes_salida > 200);
    CHECK(sal2[2 * 699] == 32000 && sal2[2 * 722] == 3000 && sal2[2 * 722 + 1] == -3000);
    au_fx_cerrar(&fx);
    printf("test_efectos: colocación, remuestreo 2 → 3 y mezcla bien\n");
}


/* ---- 5: RKO (20/11/26 07:06) — T8.17 (B): el FIR, la salida final de la DSP, la rampa de «efectos» y el anillo tras la pausa ---- */
#include "../src/audio/efectos_2a3.inc"

/* la referencia: y[m] = suelo((16384 + Σ_k hq[2m − 3k]·x[k]) / 32768) con hq[j] = tabla[j mod 3][j div 3] (el prototipo entero) */
static int32_t fir_ref(const int32_t* x, int n, int m) {
    int64_t acc = 16384;
    int k;

    for (k = 0; k < n; k++) {
        int j = 2 * m - 3 * k;
        if (j >= 0 && j < 3 * AU_FX_2A3_TAPS && j / 3 < AU_FX_2A3_TAPS) acc += (int64_t)au_fx_2a3_tabla[j % 3][j / 3] * x[k];
    }
    return (int32_t)(acc >= 0 ? acc / 32768 : -((-acc + 32767) / 32768));
}

static void fir(void) {
    enum { NB = 4 };
    static int32_t xl[NB * AU_FX_TIC_32K], xr[NB * AU_FX_TIC_32K];
    static int16_t cero[2 * 3000], sal[2 * 3000];
    int32_t bs[AU_FX_TIC_32K], l[AU_FX_TIC_32K], r[AU_FX_TIC_32K], bl[AU_FX_TIC_32K], br[AU_FX_TIC_32K];
    const int64_t t0 = 1000, tic = 202320;
    int b, m, malas = 0, i;

    /* 4 bloques seguidos de ruido de 16 bits (con fondos de escala): igual a la referencia en las 960 salidas, en 720 − 24 + m */
    for (i = 0; i < NB * (int)AU_FX_TIC_32K; i++) {
        xl[i] = (int32_t)(azar() % 65536) - 32768, xr[i] = (i % 37 == 0) ? 32767 : (int32_t)(azar() % 20001) - 10000;
    }
    CHECK(au_fx_iniciar(&fx, 0) == 0 && fx.lineal == 0);
    for (b = 0; b < NB; b++) au_fx_bloque_prueba(&fx, t0 + b * tic, t0, xl + b * AU_FX_TIC_32K, xr + b * AU_FX_TIC_32K);
    au_fx_mezclar(&fx, 0, 3000, 65536, cero, sal, NULL, NULL);
    for (m = 0; m < NB * (int)AU_FX_TIC_48K; m++) {
        int32_t a = fir_ref(xl, NB * AU_FX_TIC_32K, m), c = fir_ref(xr, NB * AU_FX_TIC_32K, m);
        a = a > 32767 ? 32767 : a < -32768 ? -32768 : a, c = c > 32767 ? 32767 : c < -32768 ? -32768 : c;
        if (sal[2 * (720 - 24 + m)] != a || sal[2 * (720 - 24 + m) + 1] != c) malas++;
    }
    CHECK(malas == 0);
    for (i = 0; i < 720 - 24; i++) CHECK(sal[2 * i] == 0 && sal[2 * i + 1] == 0);
    CHECK(fx.sobre16 > 0); /* el ruido de fondo de escala pasa de 16 bits en el FIR (lo satura la mezcla) */
    au_fx_cerrar(&fx);
    printf("test_efectos: FIR 2 → 3 igual a la convolución directa en %d salidas (%d distintas)\n", NB * (int)AU_FX_TIC_48K, malas);

    /* la continua sale exacta (cada fase suma 32768) tras la historia; un impulso en la entrada k = 100 cae en 720 + 150 (sin retardo) */
    CHECK(au_fx_iniciar(&fx, 0) == 0);
    for (i = 0; i < (int)AU_FX_TIC_32K; i++) l[i] = -1234, r[i] = i == 100 ? 30000 : 0;
    au_fx_bloque_prueba(&fx, t0, t0, l, r);
    memset(bs, 0, sizeof bs);
    au_fx_bloque_prueba(&fx, t0 + tic, t0, l, bs); /* el R del bloque 2 a cero: la cola del impulso */
    au_fx_mezclar(&fx, 0, 1300, 65536, cero, sal, NULL, NULL);
    for (i = 720 + 24; i < 720 + 480 - 24; i++) CHECK(sal[2 * i] == -1234);
    {
        int pico = 0;
        for (i = 0; i < 1300; i++) if (abs(sal[2 * i + 1]) > abs(sal[2 * pico + 1])) pico = i;
        CHECK(pico == 720 + 150 && sal[2 * pico + 1] > 27000);
        CHECK(sal[2 * (720 + 240 + 10) + 1] == 0); /* la cola del impulso acaba antes del bloque 2 (+33 entradas · 1,5) */
    }
    au_fx_cerrar(&fx);

    /* un bloque con sonido y luego uno a cero: la cola del primero (24 muestras) cae al principio del segundo; no se descarta */
    CHECK(au_fx_iniciar(&fx, 0) == 0);
    for (i = 0; i < (int)AU_FX_TIC_32K; i++) l[i] = i == AU_FX_TIC_32K - 1 ? 20000 : 0, r[i] = 0;
    au_fx_bloque_prueba(&fx, t0, t0, l, r);
    memset(l, 0, sizeof l);
    au_fx_bloque_prueba(&fx, t0 + tic, t0, l, r);
    au_fx_mezclar(&fx, 0, 1300, 65536, cero, sal, NULL, NULL);
    CHECK(sal[2 * (720 + 239)] > 12000 && sal[2 * (720 + 238)] > 12000); /* la última entrada (k = 159) cae en 720 + 238,5 */
    {
        int cola = 0;
        for (i = 720 + 240; i < 720 + 264; i++) cola |= sal[2 * i];
        CHECK(cola != 0);
    }
    au_fx_cerrar(&fx);

    /* LA SALIDA FINAL DE LA DSP: tic 1 con S = 1000 y L/R = 0 → L/R = 0 (S va al tic siguiente); tic 2 sin S → L = −1000, R = +1000;
     * tic 3 → 0. Saturación a 16 bits (y a 32 en la resta) */
    CHECK(au_fx_iniciar(&fx, 0) == 0);
    for (i = 0; i < (int)AU_FX_TIC_32K; i++) bl[i] = br[i] = 0, bs[i] = 1000 + i;
    CHECK(au_fx_salida_dsp(&fx, bl, br, bs, l, r) == 0);
    for (i = 0; i < (int)AU_FX_TIC_32K; i++) CHECK(l[i] == 0 && r[i] == 0);
    for (i = 0; i < (int)AU_FX_TIC_32K; i++) bl[i] = 500, br[i] = 32767, bs[i] = 0;
    CHECK(au_fx_salida_dsp(&fx, bl, br, bs, l, r) == AU_FX_TIC_32K); /* R satura en todas */
    for (i = 0; i < (int)AU_FX_TIC_32K; i++) CHECK(l[i] == 500 - 1000 - i && r[i] == 32767);
    for (i = 0; i < (int)AU_FX_TIC_32K; i++) bl[i] = br[i] = 7, bs[i] = i == 0 ? INT32_MIN : 0;
    CHECK(au_fx_salida_dsp(&fx, bl, br, bs, l, r) == 0);
    for (i = 0; i < (int)AU_FX_TIC_32K; i++) CHECK(l[i] == 7 && r[i] == 7);
    CHECK(au_fx_salida_dsp(&fx, bl, br, bs, l, r) == 1 && l[0] == 32767 && r[0] == -32768 && fx.recortes_32 == 2); /* −(−2^31) satura (y otra vez al sumar) */
    au_fx_cerrar(&fx);

    /* LA RAMPA de «efectos» en la segunda salida (0 → 65536 en el trozo), la primera tal cual */
    CHECK(au_fx_iniciar(&fx, 0) == 0);
    fx.lineal = 1;
    for (i = 0; i < (int)AU_FX_TIC_32K; i++) l[i] = 6000, r[i] = -6000;
    au_fx_bloque_prueba(&fx, t0, t0, l, r);
    {
        static int16_t s1[2 * 1000], s2[2 * 1000];
        au_fx_mezclar_g(&fx, 0, 800, 65536, cero, s1, 0, 65536, cero, s2);
        CHECK(s1[2 * 750] == 6000 && s1[2 * 750 + 1] == -6000);
        CHECK(s2[2 * 750] == (int16_t)((int64_t)6000 * (65536 * 751 / 800) / 65536) && s2[2 * 799] == 6000 && s2[2 * 799 + 1] == -6000);
    }
    au_fx_cerrar(&fx);
    printf("test_efectos: salida final de la DSP (S en contrafase un tic después, sat16/sat32) y rampa de «efectos» bien\n");
}

/* EL ANILLO tras la pausa del port: el productor mete 801 o 802 muestras por frame (59,94 Hz), el dispositivo pide 1024 cada 1024 muestras
 * de tiempo; pausa de 2 s (la simulación parada) y, al quitarla, el primer frame tarda «lento» muestras. Devuelve los subflujos tras la
 * pausa; *sordo = muestras de tiempo en silencio tras quitar la pausa */
static uint32_t anillo_pausa(uint32_t lento, uint32_t* sordo) {
    static int16_t pcm[2 * 1024], b[2 * 1024];
    uint64_t t, sig_frame = 0, sig_pide = 0, quitar = 4u * 48043u, fin = 8u * 48043u, sub0 = 0;
    uint32_t fr = 0, i;
    int pausa = 0, sonando_tras = 0;
    AuCuentas c;

    for (i = 0; i < 2 * 1024; i++) pcm[i] = 1000;
    au_prueba_anillo_reiniciar(1024);
    au_volumen(100, 100), au_silencio(0), au_pausa(0);
    *sordo = 0;
    for (t = 0; t < fin; t++) {
        if (!pausa && t >= 2u * 48043u && t < quitar) pausa = 1, au_pausa(1), au_prueba_cuentas(&c), sub0 = c.subflujos;
        if (pausa && t >= quitar) pausa = 0, au_pausa(0), sig_frame = t + lento;
        if (!pausa && t >= sig_frame) {
            au_prueba_meter(pcm, 801 + (fr++ % 2));
            sig_frame += 48043u * 1000u / 59940u;
        }
        if (t >= sig_pide) {
            au_prueba_pedir(b, 1024);
            sig_pide += 1024;
            if (t >= quitar && !sonando_tras) {
                if (b[2 * 1023] == 0) *sordo += 1024;
                else sonando_tras = 1;
            }
        }
    }
    au_prueba_cuentas(&c);
    return c.subflujos - (uint32_t)sub0;
}

/* ---- 6: RKO (23/11/26 21:44) — T8.24 (D): LO QUE LA AI DMA LEE DE LA RAM (el vídeo: au_fx_ai, AuFxAi en audio/efectos.h) ---- */
static void ai_ram(void) {
    enum { NB = 4, NA = 240 };
    static int16_t lr[NB][2 * NA], cero[2 * 4000], sal[2 * 4000], sal2[2 * 4000];
    static int32_t xl[NB * NA], xr[NB * NA];
    int32_t l[AU_FX_TIC_32K], r[AU_FX_TIC_32K];
    const int64_t t0 = 1000, blq = 303480; /* 240 muestras a 32 029 Hz = 360 a 48 043 */
    int b, i, m, malas = 0;

    /* 4 bloques seguidos de ruido (pares L, R): el MISMO FIR que los efectos, seguido, en (t − t0)·2/1686 + m SIN compensar el retardo */
    for (b = 0; b < NB; b++)
        for (i = 0; i < NA; i++) {
            lr[b][2 * i] = (int16_t)((int32_t)(azar() % 65536) - 32768), lr[b][2 * i + 1] = (int16_t)((int32_t)(azar() % 20001) - 10000);
            xl[b * NA + i] = lr[b][2 * i], xr[b * NA + i] = lr[b][2 * i + 1];
        }
    CHECK(au_fx_iniciar(&fx, 0) == 0);
    for (b = 0; b < NB; b++) au_fx_ai(&fx, t0 + 50 * 843 + b * blq, 1, t0, lr[b], NA, AI_MEDIOS_TICKS_32K);
    CHECK(fx.ai.colocados == NB && fx.ai.tramos == 1 && fx.ai.tarde == 0 && fx.ai.raros == 0 && fx.ai.sig == 50 + NB * 360);
    au_fx_mezclar(&fx, 0, 2000, 65536, cero, sal, NULL, NULL);
    for (m = 0; m < NB * 360; m++) {
        int32_t a = fir_ref(xl, NB * NA, m), c = fir_ref(xr, NB * NA, m);
        a = a > 32767 ? 32767 : a < -32768 ? -32768 : a, c = c > 32767 ? 32767 : c < -32768 ? -32768 : c;
        if (sal[2 * (50 + m)] != a || sal[2 * (50 + m) + 1] != c) malas++;
    }
    CHECK(malas == 0);
    for (i = 0; i < 50; i++) CHECK(sal[2 * i] == 0 && sal[2 * i + 1] == 0);
    au_fx_cerrar(&fx);
    printf("test_efectos: AI DMA desde la RAM: FIR 2 → 3 igual a la convolución directa en %d salidas (%d distintas)\n", NB * 360, malas);

    /* un impulso en la entrada k = 0 del bloque cae 24 muestras (0,5 ms) después de su hora; L y R, cada uno en su canal */
    CHECK(au_fx_iniciar(&fx, 0) == 0);
    memset(lr[0], 0, sizeof lr[0]);
    lr[0][0] = 30000, lr[0][2 * 100 + 1] = -30000;
    au_fx_ai(&fx, t0 + 10 * 843, 1, t0, lr[0], NA, AI_MEDIOS_TICKS_32K);
    au_fx_mezclar(&fx, 0, 1000, 65536, cero, sal, NULL, NULL);
    {
        int pl = 0, pr = 0;
        for (i = 0; i < 1000; i++) {
            if (abs(sal[2 * i]) > abs(sal[2 * pl])) pl = i;
            if (abs(sal[2 * i + 1]) > abs(sal[2 * pr + 1])) pr = i;
        }
        CHECK(pl == 10 + 24 && sal[2 * pl] > 27000 && pr == 10 + 150 + 24 && sal[2 * pr + 1] < -27000);
    }
    au_fx_cerrar(&fx);

    /* LA TRANSICIÓN MusyX → vídeo: los efectos colocados desde la muestra del bloque se tiran (antes, no), y los de MusyX empiezan de cero */
    CHECK(au_fx_iniciar(&fx, 0) == 0);
    for (i = 0; i < (int)AU_FX_TIC_32K; i++) l[i] = 5000, r[i] = -5000;
    au_fx_bloque_prueba(&fx, t0, t0, l, r);                 /* cae en 720 − 24 … 960 − 24 */
    au_fx_bloque_prueba(&fx, t0 + 202320, t0, l, r);        /* 960 − 24 … 1200 − 24 */
    memset(lr[0], 0, sizeof lr[0]);
    au_fx_ai(&fx, t0 + 800 * 843, 1, t0, lr[0], NA, AI_MEDIOS_TICKS_32K); /* el vídeo (mudo) desde 800 */
    CHECK(fx.ai.cortes == 1 && fx.ai.tiradas == 1200 - 24 - 800 && fx.hay_sig == 0);
    au_fx_mezclar(&fx, 0, 1500, 65536, cero, sal, NULL, NULL);
    for (i = 720 + 24; i < 800; i++) CHECK(sal[2 * i] == 5000 && sal[2 * i + 1] == -5000);
    for (i = 800; i < 1500; i++) CHECK(sal[2 * i] == 0 && sal[2 * i + 1] == 0);
    /* y la foto siguiente de MusyX (al volver) va a su hora, no pegada a la de antes del vídeo */
    au_fx_bloque_prueba(&fx, t0 + 3000 * 843, t0, l, r);
    CHECK(fx.sig == 3000 + 720 + 240);
    CHECK(fx.vueltas == 0 && fx.viejos_sonados == 0); /* RKO (24/11/26 13:33) — T8.26 (B): lejos de fin + 360: no es la vuelta del tic del vídeo */
    au_fx_cerrar(&fx);

    /* RKO (24/11/26 13:33) — T8.26 (B): LA VUELTA DEL VÍDEO COMO LA CONSOLA (efectos.h; medido en Dolphin, build/t826/orq/informe_b.md). Fotos A-D
     * (continuas 1000…4000) en 720, 960, 1200 y 1440; el vídeo (mudo) empieza en 960 (la AI deja de tocar MusyX en el hueco de B): C y D son los
     * búferes VIEJOS. 4 bloques de 360 → fin = 2400. La foto E, del tic que cae al empezar el último bloque (su hora: fin + 360), va a fin + 480 y
     * delante suenan C en [fin, fin + 240) y D en [fin + 240, fin + 480); la F, pegada detrás, sin salto. SCON4_AUDIO_WAV_DSP también los lleva. */
    {
        const int64_t tic = 202320;
        int k;

        CHECK(au_fx_iniciar(&fx, 0) == 0);
        fx.wav_dsp = tmpfile();
        memset(lr[0], 0, sizeof lr[0]);
        for (k = 0; k < 4; k++) {
            for (i = 0; i < (int)AU_FX_TIC_32K; i++) l[i] = 1000 * (k + 1), r[i] = -1000 * (k + 1);
            au_fx_bloque_prueba(&fx, t0 + k * tic, t0, l, r);
        }
        for (k = 0; k < 4; k++) au_fx_ai(&fx, t0 + (960 + 360 * k) * 843, 1, t0, lr[0], NA, AI_MEDIOS_TICKS_32K);
        CHECK(fx.ai.sig == 2400 && fx.n_viejos == 2 && fx.viejos[0][0][1] == 3000 && fx.viejos[1][0][1] == 4000);
        for (i = 0; i < (int)AU_FX_TIC_32K; i++) l[i] = 5000, r[i] = -5000;
        au_fx_bloque_prueba(&fx, t0 + 2040 * 843, t0, l, r); /* E: su hora + 720 = 2760 = fin + 360 */
        CHECK(fx.vueltas == 1 && fx.viejos_sonados == 2 && fx.n_viejos == 0 && fx.sig == 2400 + 480 + 240);
        for (i = 0; i < (int)AU_FX_TIC_32K; i++) l[i] = 6000, r[i] = -6000;
        au_fx_bloque_prueba(&fx, t0 + 2400 * 843, t0, l, r); /* F: su hora + 720 = 3120: pegada */
        CHECK(fx.saltos == 0 && fx.sig == 3120 + 240);
        CHECK(fx.wav_dsp_muestras == 4 * 240 + 2 * 160); /* los bloques del vídeo y los 2 viejos (au_fx_bloque_prueba no vuelca sus fotos) */
        fclose(fx.wav_dsp), fx.wav_dsp = NULL;
        au_fx_mezclar(&fx, 0, 3400, 65536, cero, sal, NULL, NULL);
        for (i = 960; i < 2400 - 24; i++) CHECK(sal[2 * i] == 0); /* el vídeo, mudo; nada de MusyX (el FIR de C empieza 24 antes: va compensado) */
        for (i = 2400 + 48; i < 2640 - 24; i++) CHECK(sal[2 * i] == 3000 && sal[2 * i + 1] == -3000);
        for (i = 2640 + 24; i < 2880 - 24; i++) CHECK(sal[2 * i] == 4000 && sal[2 * i + 1] == -4000);
        for (i = 2880 + 24; i < 3120 - 24; i++) CHECK(sal[2 * i] == 5000 && sal[2 * i + 1] == -5000);
        for (i = 3120 + 24; i < 3360 - 24; i++) CHECK(sal[2 * i] == 6000);
        au_fx_cerrar(&fx);
        printf("test_efectos: la vuelta del vídeo: los 2 búferes viejos en [fin, fin + 480) y la foto nueva en fin + 480, como la consola\n");
    }

    /* LAS GANANCIAS: el vídeo suena a 1,0 en el WAV aunque los efectos vayan a 0 (SCON4_AUDIO_EFECTOS=0) y en SDL sin el deslizador
     * «efectos»; la suma satura a 16 bits como la de los efectos; a 48 043 Hz el bloque va tal cual */
    CHECK(au_fx_iniciar(&fx, 0) == 0);
    for (i = 0; i < NA; i++) lr[0][2 * i] = 1000, lr[0][2 * i + 1] = -2000;
    au_fx_ai(&fx, t0, 1, t0, lr[0], NA, AI_MEDIOS_TICKS_48K);
    for (i = 0; i < (int)AU_FX_TIC_32K; i++) l[i] = 7000, r[i] = 7000;
    au_fx_bloque_prueba(&fx, t0, t0, l, r); /* los efectos en 720 − 24 … */
    for (i = 0; i < 4000; i++) cero[2 * i] = 32000, cero[2 * i + 1] = 0;
    au_fx_mezclar_g(&fx, 0, 1000, 0, cero, sal, 0, 0, cero, sal2);
    for (i = 0; i < NA; i++) CHECK(sal[2 * i] == 32767 && sal[2 * i + 1] == -2000 && sal2[2 * i] == 32767 && sal2[2 * i + 1] == -2000);
    CHECK(sal[2 * NA] == 32000 && sal[2 * 800 + 1] == 0 && sal2[2 * 800 + 1] == 0); /* los efectos, a 0 en las dos */
    memset(cero, 0, sizeof cero);
    au_fx_cerrar(&fx);

    /* tramos: tras un hueco, uno nuevo con la historia a cero; tarde (la música ya pasó): se escribe desde donde va; los raros, fuera */
    CHECK(au_fx_iniciar(&fx, 0) == 0);
    for (i = 0; i < NA; i++) lr[0][2 * i] = 3000, lr[0][2 * i + 1] = 3000;
    au_fx_mezclar(&fx, 0, 100, 65536, cero, sal, NULL, NULL); /* la música va por 100 */
    au_fx_ai(&fx, t0 + 90 * 843, 1, t0, lr[0], NA, AI_MEDIOS_TICKS_32K);
    CHECK(fx.ai.tarde == 1 && fx.ai.tramos == 1);
    au_fx_ai(&fx, t0 + 90 * 843 + blq, 1, t0, lr[0], NA, AI_MEDIOS_TICKS_32K);       /* pegado */
    au_fx_ai(&fx, t0 + 90 * 843 + 5 * blq, 1, t0, lr[0], NA, AI_MEDIOS_TICKS_32K);   /* tras un hueco */
    CHECK(fx.ai.tramos == 2 && fx.ai.colocados == 3);
    au_fx_mezclar(&fx, 100, 2400, 65536, cero, sal, NULL, NULL);
    CHECK(sal[2 * 0] != 0 && sal[2 * (90 + 360 + 100 - 100)] == 3000);          /* lo de 100 en adelante sí suena; en medio, la continua */
    CHECK(abs(sal[2 * (90 + 5 * 360 - 100)]) < 300 && sal[2 * (90 + 5 * 360 + 200 - 100)] == 3000); /* tras el hueco, la historia a cero: sube desde ≈ 0 */
    au_fx_ai(&fx, t0, 1, t0, lr[0], 3, AI_MEDIOS_TICKS_32K);
    au_fx_ai(&fx, t0, 1, t0, lr[0], 10, 2000);
    CHECK(fx.ai.raros == 2);
    au_fx_cerrar(&fx);
}

static void anillo(void) {
    uint32_t sordo, s;
    uint32_t lentos[] = {0, 2400, 4800, 9600};
    unsigned k;

    for (k = 0; k < sizeof lentos / sizeof lentos[0]; k++) {
        s = anillo_pausa(lentos[k], &sordo);
        printf("test_efectos: anillo tras la pausa, primer frame a %u ms: %u subflujos, %u ms en silencio al reanudar\n", lentos[k] * 1000 / 48043,
               s, sordo * 1000 / 48043);
        CHECK(s == 0);
        CHECK(sordo <= lentos[k] + 2626 + 2 * 1024);
    }
    au_pausa(0);
}

int main(int argc, char** argv) {
    if (gmem_init() != 0) return 1;
    if (argc >= 2) {
        BootState bs;
        FILE* f = fopen(argv[1], "rb");
        if (f != NULL) {
            fclose(f);
            if (boot_from_iso(argv[1], &bs) != 0) return 1;
            flujo_orden();
        } else {
            printf("test_efectos: sin la ISO (%s): se omite la parte del AR\n", argv[1]);
        }
    }
    flujo_hilo();
    colocacion();
    fir();
    ai_ram(); /* T8.24 (D) */
    anillo();
    if (fails) {
        fprintf(stderr, "test_efectos: %d fallos\n", fails);
        return 1;
    }
    printf("test_efectos: OK\n");
    return 0;
}
