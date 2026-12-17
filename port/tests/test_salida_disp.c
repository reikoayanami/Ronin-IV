/* RKO (06/12/26 17:36) — T9.14 (A): el dispositivo propio de la salida (audio/salida_disp.h: lo de la Vita) en el PC, sin sonido ni SDL:
 *   1. EL REMUESTREO 48 043 → 48 000: la continua sale exacta; un seno de 1 kHz sale a 1 kHz en la rejilla de 48 000 (error frente al seno ideal
 *      < −60 dB tras el arranque); lo consumido = n · 48 043 / 48 000 (± 1) con razón 1; por trozos = de una vez (bit a bit);
 *   2. EL CONTROL DE DERIVA con un RELOJ SIMULADO (sin hilos): el productor mete fotos de ≈ 801,5 muestras a 59,94 Hz (con un tirón de 1-2 fotos
 *      cada 10 s) y el dispositivo saca bloques de 256 a 48 000 Hz con su reloj desviado −300, 0 y +300 ppm: 120 s sin faltas después del arranque,
 *      la razón dentro de 1 ± 0,005 y, en los últimos 30 s, el nivel medio cerca del objetivo (± 600 muestras) y la razón cerca de lo que pide la
 *      deriva; con una ráfaga de 300 ms de más, un recorte y vuelve al objetivo; con el productor parado, faltas y el silencio sin basura;
 *   3. EL HILO con el dispositivo NULO (reloj de pared, nada suena): 1,5 s con un productor a su ritmo; bloques, cuentas y cierre (sin exigir 0
 *      faltas: depende de la carga de la máquina);
 *   4. «SONIDO REDUCIDO» apagado por defecto. */
#include <math.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "audio/salida.h"
#include "audio/salida_disp.h"
#include "audio/salida_prueba.h"

static int fallos;
#define CHECK(c)                                                                 \
    do {                                                                         \
        if (!(c)) {                                                              \
            fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c);        \
            fallos++;                                                            \
        }                                                                        \
    } while (0)

/* ------------------------------------------------------------------------------------------------------------------ 1 ---- */
static void prueba_remuestreo(void) {
    enum { N = 48000 };
    static int16_t ent[2 * 50000], sal[2 * N], sal2[2 * N];
    AuRemuestreo r, r2;
    uint64_t paso = au_rem_paso(1.0);
    uint32_t k, i, usadas;
    double err = 0, pot = 0;
    int asim = 0;

    /* la continua */
    for (i = 0; i < 2 * 50000; i++) ent[i] = 1000;
    au_rem_iniciar(&r);
    k = au_rem_necesita(&r, N, paso);
    CHECK(k >= 48043 - 1 && k <= 48043 + 1);
    au_rem_hacer(&r, ent, sal, N, paso);
    for (i = 8; i < N; i++) CHECK(sal[2 * i] == 1000 && sal[2 * i + 1] == 1000);
    /* el seno de 1 kHz: la muestra de entrada j es la hora j/48043; la de salida i, con la historia de 4 la salida va tres de entrada por detrás */
    for (i = 0; i < 50000; i++) {
        double v = 20000.0 * sin(2 * M_PI * 1000.0 * i / 48043.0);
        ent[2 * i] = (int16_t)lrint(v), ent[2 * i + 1] = (int16_t)lrint(-v);
    }
    au_rem_iniciar(&r);
    k = au_rem_necesita(&r, N, paso);
    au_rem_hacer(&r, ent, sal, N, paso);
    for (i = 100; i < N; i++) {
        /* la salida i interpola entre h[1] y h[2] en la fase φ_i = i·paso/2^32 (h[2] es la entrada que entró la última): hora (⌊φ⌋ − 3 + frac)/48043 */
        double fi = (double)i * (double)paso / 4294967296.0;
        double t = (fi - 3.0) / 48043.0;
        double ideal = 20000.0 * sin(2 * M_PI * 1000.0 * t);
        double d = sal[2 * i] - ideal;
        err += d * d, pot += ideal * ideal;
        if (abs(sal[2 * i + 1] + sal[2 * i]) > asim) asim = abs(sal[2 * i + 1] + sal[2 * i]);
    }
    CHECK(asim <= 3); /* R = −L: los desplazamientos redondean hacia −∞, unas unidades de asimetría como mucho */
    {
        double db = 10 * log10(err / pot);
        printf("remuestreo: seno de 1 kHz, error frente al ideal %.1f dB; %u entradas para %u salidas\n", db, k, N);
        CHECK(db < -60);
    }
    /* por trozos = de una vez */
    au_rem_iniciar(&r2);
    usadas = 0;
    for (i = 0; i < N;) {
        uint32_t m = (i * 7 + 13) % 300 + 1, kk;
        if (m > N - i) m = N - i;
        kk = au_rem_necesita(&r2, m, paso);
        au_rem_hacer(&r2, ent + 2 * usadas, sal2 + 2 * i, m, paso);
        usadas += kk, i += m;
    }
    CHECK(usadas == k);
    CHECK(memcmp(sal, sal2, sizeof sal) == 0);
    /* RKO (06/12/26 18:30) — T9.14 (A): (lo pidió orq por los chasquidos de la entrega 5) el seno en bloques de 256 con la RAZÓN CAMBIANDO en cada
     * bloque (rampa 0,995 → 1,0035 y saltos bruscos 0,995 ↔ 1,005): frente al ideal con la fase acumulada, sin saltos en los bordes */
    {
        double fi = 0, emax = 0;
        uint32_t b, en = 0;
        err = pot = 0;
        au_rem_iniciar(&r);
        for (b = 0; b < (N - 300) / 256; b++) {
            double raz = 0.995 + 0.0085 * (double)(b % 40) / 40.0;
            uint64_t p;
            if (b % 13 == 0) raz = (b / 13) % 2 ? 0.995 : 1.005;
            p = au_rem_paso(raz);
            k = au_rem_necesita(&r, 256, p);
            if (en + k > 50000) break;
            au_rem_hacer(&r, ent + 2 * en, sal, 256, p);
            for (i = 0; i < 256; i++) {
                double ideal = 20000.0 * sin(2 * M_PI * 1000.0 * (fi - 3.0) / 48043.0), d = sal[2 * i] - ideal;
                if (b > 2) {
                    err += d * d, pot += ideal * ideal;
                    if (fabs(d) > emax) emax = fabs(d);
                }
                fi += (double)p / 4294967296.0;
            }
            en += k;
        }
        printf("remuestreo: seno con la razón cambiando en cada bloque de 256: error %.1f dB, máx %.1f LSB\n", 10 * log10(err / pot), emax);
        CHECK(10 * log10(err / pot) < -60);
        CHECK(emax < 40);
    }
}

/* ------------------------------------------------------------------------------------------------------------------ 2 ---- */
/* simula S segundos: el productor (fotos a 59,94 Hz de 48 043/59,94 muestras, con el resto acumulado; tirón cada 10 s) y el dispositivo (bloques de
 * 256 a 48 000·(1 + ppm·1e-6) Hz). Devuelve las faltas tras el arranque; *nivel y *razon = medias de los últimos 30 s */
typedef struct Sim { double nivel, razon; uint32_t faltas, recortes, faltas_ini; double rmin, rmax; } Sim;
static Sim simular(double segundos, int ppm, int rafaga_s, int parar_s) {
    static int16_t foto[2 * 4000], blq[2 * AU_DISP_GRANO]; /* T9.14 (A, 18:58): 4000 (UBSan en check.sh: tras un tirón llegan 2-3 fotos de golpe, > 2000) */
    double t_foto = 0, t_blq = 0, resto = 0, per_blq = AU_DISP_GRANO / (48000.0 * (1.0 + ppm * 1e-6));
    double sn = 0, sr = 0;
    uint64_t nn = 0, sec = 0;
    AuDispCuentas c;
    Sim s;
    int ini_hecho = 0;

    memset(&s, 0, sizeof s);
    au_disp_prueba_reiniciar(0);
    while (t_blq < segundos) {
        if (t_foto <= t_blq) { /* le toca al productor */
            double want = 48043.0 / 59.94 + resto;
            uint32_t n = (uint32_t)want, i;
            int tiron = fmod(t_foto, 10.0) < 0.025 && t_foto > 1.0; /* 1-2 fotos (hasta ≈ 50 ms entre dos) sin llegar cada 10 s: luego llegan dos de golpe */
            resto = want - n;
            if (parar_s && t_foto >= parar_s && t_foto < parar_s + 2) { t_foto += 1 / 59.94; continue; } /* parado 2 s (se pierde lo que no metió) */
            for (i = 0; i < n; i++) foto[2 * i] = foto[2 * i + 1] = (int16_t)((sec++ % 200) * 100 - 10000);
            if (!tiron) au_prueba_meter(foto, n);
            else resto += n; /* lo de esta foto llega con la siguiente */
            if (rafaga_s && fabs(t_foto - rafaga_s) < 0.5 / 59.94) { /* 300 ms de más de golpe */
                uint32_t k;
                for (k = 0; k < 18; k++) au_prueba_meter(foto, 801);
            }
            t_foto += 1 / 59.94;
        } else {
            uint32_t i;
            au_disp_prueba_bloque(blq, AU_DISP_GRANO);
            if (parar_s && t_blq > parar_s + 0.3 && t_blq < parar_s + 1.9) /* parado: silencio sin basura */
                for (i = 0; i < 2 * AU_DISP_GRANO; i++) CHECK(blq[i] == 0);
            t_blq += per_blq;
            if (!ini_hecho && t_blq > 1.0) {
                au_disp_cuentas(&c);
                s.faltas_ini = c.faltas, ini_hecho = 1;
            }
            if (t_blq > segundos - 30) {
                au_disp_cuentas(&c);
                sn += au_prueba_nivel(), sr += c.razon, nn++;
            }
        }
    }
    au_disp_cuentas(&c);
    s.faltas = c.faltas - s.faltas_ini, s.recortes = c.recortes;
    s.nivel = nn ? sn / nn : 0, s.razon = nn ? sr / nn : 0, s.rmin = c.razon_min, s.rmax = c.razon_max;
    printf("deriva: %+d ppm, %.0f s%s%s: faltas %u (+%u al arrancar), recortes %u, nivel medio %.0f (objetivo 2400 + 400), razón media %.5f "
           "(%.5f..%.5f), latencia %.1f ms (máx %.1f)\n", ppm, segundos, rafaga_s ? ", ráfaga" : "", parar_s ? ", parado 2 s" : "", s.faltas,
           s.faltas_ini, s.recortes, s.nivel, s.razon, s.rmin, s.rmax, c.lat_media_ms, c.lat_max_ms);
    return s;
}

static void prueba_deriva(void) {
    static const int PPM[] = {-300, 0, 300};
    unsigned k;
    Sim s;

    double niv[3];

    for (k = 0; k < 3; k++) {
        s = simular(120, PPM[k], 0, 0);
        niv[k] = s.nivel;
        CHECK(s.faltas == 0);
        CHECK(s.recortes == 0);
        CHECK(s.rmin >= 0.995 - 1e-9 && s.rmax <= 1.005 + 1e-9);
        CHECK(fabs(s.nivel - 2800) < 600);
        /* el dispositivo va (1 + ppm) más rápido: para no vaciar el anillo tiene que consumir menos por bloque, razón ≈ 1/(1 + ppm) */
        CHECK(fabs(s.razon - 1.0 / (1.0 + PPM[k] * 1e-6)) < 4e-4); /* el PI es lento (periodo de decenas de s): media de 30 s, ± 4e-4 */
    }
    /* RKO (06/12/26 18:05) — T9.14 (A): (lo pidió R: el mutante «sin integral» solo caía por una falta suelta) la integral quita el error estacionario: el
     * nivel medio NO depende de la deriva del reloj. Solo con la proporcional (0,05) haría falta un error de 3e-4 / 0,05 s ≈ 288 muestras para
     * compensar 300 ppm: de −300 a +300 el nivel se movería ≈ 576; con la integral, < 150 */
    printf("deriva: nivel medio a -300/0/+300 ppm: %.0f / %.0f / %.0f (diferencia extrema %.0f; sin integral serían ≈ 576)\n", niv[0], niv[1], niv[2],
           fabs(niv[0] - niv[2]));
    CHECK(fabs(niv[0] - niv[2]) < 150 && fabs(niv[0] - niv[1]) < 150 && fabs(niv[1] - niv[2]) < 150);
    s = simular(60, 0, 20, 0); /* la ráfaga: un recorte y vuelve */
    CHECK(s.recortes >= 1);
    CHECK(s.faltas == 0);
    CHECK(fabs(s.nivel - 2800) < 600);
    s = simular(60, 0, 0, 20); /* el productor se para 2 s: faltas (1 al menos) y vuelve */
    CHECK(s.faltas >= 1);
    CHECK(fabs(s.nivel - 2800) < 600);
}

/* ------------------------------------------------------------------------------------------------------------------ 3 ---- */
static volatile int prod_fin;
static void* productor(void* a) {
    static int16_t foto[2 * 1000];
    struct timespec ts = {0, 16683000};
    int i;
    (void)a;
    memset(foto, 0, sizeof foto);
    for (i = 0; i < 90 && !prod_fin; i++) { /* 1,5 s */
        au_disp_meter(foto, 801);
        nanosleep(&ts, NULL);
    }
    return NULL;
}
static void prueba_hilo(void) {
    AuDispCfg cfg;
    AuDispCuentas c;
    pthread_t p;

    memset(&cfg, 0, sizeof cfg);
    au_disp_hilos(NULL);
    CHECK(au_disp_abrir(&cfg) == 0);
    pthread_create(&p, NULL, productor, NULL);
    pthread_join(p, NULL);
    au_disp_cerrar();
    au_disp_cerrar(); /* idempotente */
    au_disp_cuentas(&c);
    printf("hilo (dispositivo nulo, 1,5 s): %llu bloques, %u faltas, %u recortes, latencia %.1f ms (máx %.1f), razón %.5f, bloque %.1f µs, "
           "espera %.0f µs\n", (unsigned long long)c.bloques, c.faltas, c.recortes, c.lat_media_ms, c.lat_max_ms, c.razon, c.bloque_us_media,
           c.espera_us_media);
    CHECK(c.abierto == 1);
    CHECK(c.bloques > 200 && c.bloques < 400);
    CHECK(c.razon >= 0.995 && c.razon <= 1.005);
}

int main(void) {
    CHECK(au_sonido_reducido_vale() == 0);
    prueba_remuestreo();
    prueba_deriva();
    prueba_hilo();
    printf("%s (%d fallos)\n", fallos ? "FALLA" : "BIEN", fallos);
    return fallos ? 1 : 0;
}
