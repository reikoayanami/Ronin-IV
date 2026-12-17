/* RKO (20/11/26 01:29) — T8.16 (B): la síntesis y la mezcla del renderizador AX del host (port/src/audio/mx_voz.c, audio/mx_voz.h):
 *   - EL ADPCM BIT A BIT: 24 vectores sintéticos (mx_voz_vectores.inc, de tools/musyx/adpcm_ref.py: datos al azar con semilla fija y la
 *     salida del decodificador de referencia en Python, que cuenta por índices de muestra y no por direcciones) por el acelerador del C con
 *     las direcciones que escribe salBuildCommandList (base + 2, bucle y fin inclusivo por tramas de 16 nibbles, búfer de ceros sin bucle);
 *     con bucle, tres vueltas; sin él, 40 muestras de ceros detrás;
 *   - PCM16 y PCM8 con su ganancia (0x800 y 0x100: las muestras tal cual) y su bucle;
 *   - la TABLA del remuestreo: cada fase suma 16384; con la tabla 2 la fase 0 es [0, 16384, 0, 0] (relación 1,0 = las muestras con 3 de
 *     retardo); la lineal; srcSelect 2;
 *   - la ENVOLVENTE y la MEZCLA con rampas por muestra (valores esperados calculados aquí aparte), los buses que no reciben, ultimo[];
 *   - el DEPOP del host (DoDepopFade: arranque, delta ±20 y por debajo de 160) y el tope de HandleDepopVoice;
 *   - mxv_tic con un tic sintético (dos voces en un estudio maestro) y el determinismo (dos pasadas, el mismo resultado);
 *   - modo `--decodifica X.mxv X.c`: decodifica un contenedor de adpcm_ref.py (muestras reales de los bancos, fuera del repo). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio/mx_voz.h"

#include "mx_voz_vectores.inc"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

#define ARAM_BYTES 0x40000u
static uint8_t aram_m[ARAM_BYTES];
static const MxvAram aram = {aram_m, ARAM_BYTES};
#define ZERO_BYTE 0x0000u /* el búfer de ceros (dspARAMZeroBuffer) */
#define SMP_BYTE  0x1000u /* la muestra */

/* la voz ADPCM recién arrancada como la deja salBuildCommandList (port/src/musyx/hw_dspctrl.c) para una muestra en SMP_BYTE */
static void voz_adpcm(MxvVoz* v, uint32_t length, uint32_t loop, uint32_t looplen, uint8_t ips, uint8_t lps, int16_t ly0, int16_t ly1,
                      const int16_t coef[16]) {
    MxlFuente f;
    uint32_t base = SMP_BYTE * 2u, bn, bo, e;
    unsigned i;

    memset(&f, 0, sizeof f);
    f.formato = MXL_FMT_ADPCM;
    f.ps = ips;
    for (i = 0; i < 16; i++) f.coef[i] = coef[i];
    f.dir_actual = base + 2u;
    f.loop_ps = lps;
    f.loop_yn1 = ly1;   /* loop_yn1 = loopY1, loop_yn2 = loopY0 */
    f.loop_yn2 = ly0;
    if (looplen) {
        f.bucle = 1;
        bn = loop / 14u;
        bo = loop - bn * 14u;
        f.dir_bucle = base + bn * 16u + 2u + bo;
        e = loop + looplen - 1u;
    } else {
        f.dir_bucle = ZERO_BYTE * 2u + 2u;
        e = length - 1u;
    }
    bn = e / 14u;
    bo = e - bn * 14u;
    f.dir_fin = base + bn * 16u + 2u + bo;
    memset(v, 0, sizeof *v);
    mxv_voz_arrancar(v, &f);
}

static void probar_vectores(void) {
    unsigned i, k, malos = 0;

    for (i = 0; i < sizeof mxv_vectores / sizeof mxv_vectores[0]; i++) {
        const MxvVector* t = &mxv_vectores[i];
        MxvVoz v;

        memset(aram_m, 0, sizeof aram_m);
        memcpy(aram_m + SMP_BYTE, t->sam, t->n_sam);
        voz_adpcm(&v, t->length, t->loop, t->looplen, t->ips, t->lps, t->ly0, t->ly1, t->coef);
        for (k = 0; k < t->n_out; k++) {
            int16_t s = mxv_acelerador(&v, &aram);
            if (s != t->out[k]) {
                if (malos++ < 5) fprintf(stderr, "vector %u: muestra %u: %d y la referencia %d\n", i, k, s, t->out[k]);
                break;
            }
        }
        CHECK(k == t->n_out);
        CHECK(v.raros == 0);
        if (t->looplen) CHECK(v.fines >= 2);
    }
    printf("ADPCM: %u vectores, %u distintos\n", i, malos);
}

static void probar_pcm(void) {
    MxlFuente f;
    MxvVoz v;
    int16_t s;
    unsigned k;

    memset(aram_m, 0, sizeof aram_m);
    /* PCM16 en palabras: 6 muestras big-endian en SMP_BYTE, bucle de la 2 a la 5 */
    {
        static const int16_t x[6] = {100, -200, 32767, -32768, 7, -1};
        for (k = 0; k < 6; k++) {
            aram_m[SMP_BYTE + 2 * k] = (uint8_t)((uint16_t)x[k] >> 8);
            aram_m[SMP_BYTE + 2 * k + 1] = (uint8_t)x[k];
        }
        memset(&f, 0, sizeof f);
        f.formato = MXL_FMT_PCM16;
        f.ganancia = 0x800;
        f.bucle = 1;
        f.dir_actual = SMP_BYTE / 2u;
        f.dir_bucle = SMP_BYTE / 2u + 2u;
        f.dir_fin = SMP_BYTE / 2u + 5u;
        memset(&v, 0, sizeof v);
        mxv_voz_arrancar(&v, &f);
        for (k = 0; k < 14; k++) {
            s = mxv_acelerador(&v, &aram);
            CHECK(s == x[k < 6 ? k : 2 + (k - 6) % 4]);
        }
        CHECK(v.fines == 3);
    }
    /* PCM8 en bytes, sin bucle: al búfer de ceros */
    {
        static const int8_t x[4] = {1, -128, 127, -3};
        for (k = 0; k < 4; k++) aram_m[SMP_BYTE + k] = (uint8_t)x[k];
        memset(&f, 0, sizeof f);
        f.formato = MXL_FMT_PCM8;
        f.ganancia = 0x100;
        f.dir_actual = SMP_BYTE;
        f.dir_bucle = ZERO_BYTE;
        f.dir_fin = SMP_BYTE + 3u;
        memset(&v, 0, sizeof v);
        mxv_voz_arrancar(&v, &f);
        for (k = 0; k < 10; k++) {
            s = mxv_acelerador(&v, &aram);
            CHECK(s == (k < 4 ? x[k] * 256 : 0));
        }
    }
    /* fuera de la ARAM: 0 y se cuenta */
    memset(&f, 0, sizeof f);
    f.formato = MXL_FMT_PCM16;
    f.ganancia = 0x800;
    f.dir_actual = ARAM_BYTES;
    f.dir_fin = 0xFFFFFFFFu;
    memset(&v, 0, sizeof v);
    mxv_voz_arrancar(&v, &f);
    CHECK(mxv_acelerador(&v, &aram) == 0 && v.raros == 1);
}

static void probar_src(void) {
    int16_t h[4] = {0, 1000, -2000, 0};
    unsigned c, p;

    CHECK(mxv_src(h, 0, 0, 2) == 1000);
    CHECK(mxv_src(h, 0, 1, 0) == 1000);
    CHECK(mxv_src(h, 0x8000, 1, 0) == -500);
    CHECK(mxv_src(h, 0x4000, 1, 0) == 250);
    /* cada fase suma 1,0: una entrada constante sale igual en todas las fases y tablas */
    for (c = 0; c < 3; c++)
        for (p = 0; p < 256; p++) {
            int16_t k[4] = {-12345, -12345, -12345, -12345};
            CHECK(mxv_src(k, (uint16_t)(p << 8), 0, c) == -12345);
        }
    CHECK(mxv_asr(-1, 1) == -1 && mxv_asr(-3, 1) == -2 && mxv_asr(3, 1) == 1 && mxv_asr(-32768, 15) == -1);
    {
        /* RKO (22/11/26 21:33) — T8.18 (D): la tabla 1 (la de GNT4, β = 7,1 ajustado a Dolphin) deja pasar un seno a 0,45·Fin con
         * −8,2 dB y su imagen a 0,55·Fin con −13,1 (con el β = 5 de T8.16, −9,2 y −15,6: faltaban agudos). Relación 0,5 como las muestras
         * de 16 kHz del juego; el RMS de la salida (seno + imagen) frente al de la entrada: −7,0 dB (con β = 5, −8,3). */
        static int16_t x[4096];
        int16_t hh[4] = {0, 0, 0, 0};
        double ex = 0.0, ey = 0.0, s1, s2, r;   /* sin libm (el test no la enlaza): el seno por la recurrencia de Chebyshev */
        const double c2 = 2.0 * -0.95105651629515357212;   /* 2·cos(2π·0,45) */
        uint32_t frac = 0;
        unsigned n = 0, k, cuenta = 0;

        s1 = -12000.0 * 0.30901699437494742410;   /* x[−1] = 12000·sen(−2π·0,45) */
        s2 = 12000.0 * 0.58778525229247312917;    /* x[−2] = 12000·sen(−4π·0,45) */
        for (k = 0; k < 4096; k++) {
            double v = c2 * s1 - s2;

            s2 = s1;
            s1 = v;
            x[k] = (int16_t)(v >= 0.0 ? v + 0.5 : v - 0.5);
        }
        for (k = 64; k < 4000; k++) ex += (double)x[k] * x[k];
        ex /= 4000 - 64;
        while (n < 4000) {
            int16_t y = mxv_src(hh, (uint16_t)frac, 0, 1);

            if (n >= 64) {
                ey += (double)y * y;
                cuenta++;
            }
            frac += 0x8000u;
            while (frac >= 0x10000u) {
                frac -= 0x10000u;
                hh[0] = hh[1];
                hh[1] = hh[2];
                hh[2] = hh[3];
                hh[3] = x[n++];
            }
        }
        r = ey / cuenta / ex;   /* entre −7,4 y −6,6 dB */
        CHECK(r > 0.18197 && r < 0.21878);
    }
}

/* una subtrama con volumen fijo o en rampa */
static void ms_fijo(MxlVozMs* ms, uint32_t ratio, unsigned src, uint16_t env, int16_t edelta, uint16_t buses) {
    unsigned i;
    memset(ms, 0, sizeof *ms);
    ms->suena = 1;
    ms->src_select = (uint8_t)src;
    ms->coef_select = 2;
    ms->ratio = ratio;
    ms->buses = buses;
    ms->env.v0 = env;
    ms->env.delta = edelta;
    for (i = 0; i < MXV_BUSES; i++) ms->vol[i].v0 = 0x7FFF;
}

static void probar_mezcla(void) {
    static MxvBuses b;
    MxlFuente f;
    MxlVozMs ms;
    MxvVoz v;
    MxvDepop d;
    unsigned k;

    /* PCM16 constante 20000 en bucle; sin SRC; envolvente en rampa 0x4000 + 16·k; L a 0x7FFF fijo; R en rampa 0x2000 - 64·k; S nada */
    memset(aram_m, 0, sizeof aram_m);
    aram_m[SMP_BYTE] = (uint8_t)(20000 >> 8);
    aram_m[SMP_BYTE + 1] = (uint8_t)(20000 & 0xFF);
    memset(&f, 0, sizeof f);
    f.formato = MXL_FMT_PCM16;
    f.ganancia = 0x800;
    f.bucle = 1;
    f.dir_actual = f.dir_bucle = f.dir_fin = SMP_BYTE / 2u;
    memset(&v, 0, sizeof v);
    mxv_voz_arrancar(&v, &f);
    ms_fijo(&ms, 0x10000, 2, 0x4000, 16, (1u << MXL_BUS_L) | (1u << MXL_BUS_R));
    ms.vol[MXL_BUS_R].v0 = 0x2000;
    ms.vol[MXL_BUS_R].delta = -64;
    memset(&b, 0, sizeof b);
    mxv_voz_ms(&v, &ms, &aram, &b, 2);
    for (k = 0; k < 32; k++) {
        int32_t e = mxv_asr(20000 * (int32_t)(0x4000 + 16 * k), 15);
        CHECK(b.m[MXL_BUS_L][64 + k] == mxv_asr(e * 0x7FFF, 15));
        CHECK(b.m[MXL_BUS_R][64 + k] == mxv_asr(e * (int32_t)(0x2000 - 64 * (int32_t)k), 15));
        CHECK(b.m[MXL_BUS_S][64 + k] == 0 && b.m[MXL_BUS_L][k] == 0);
    }
    CHECK(v.ultimo[MXL_BUS_L] == b.m[MXL_BUS_L][95] && v.ultimo[MXL_BUS_R] == b.m[MXL_BUS_R][95] && v.ultimo[MXL_BUS_S] == 0);
    CHECK(v.ultimo_buses == ((1u << MXL_BUS_L) | (1u << MXL_BUS_R)));
    /* relación 1,0 con la polifase de la tabla 2: las muestras exactas tras 3 de retardo (la historia empieza a 0; la salida va antes de
     * meter la muestra nueva) */
    memset(&v, 0, sizeof v);
    mxv_voz_arrancar(&v, &f);
    ms_fijo(&ms, 0x10000, 0, 0x7FFF, 0, 1u << MXL_BUS_L);
    memset(&b, 0, sizeof b);
    mxv_voz_ms(&v, &ms, &aram, &b, 0);
    CHECK(b.m[MXL_BUS_L][0] == 0 && b.m[MXL_BUS_L][1] == 0 && b.m[MXL_BUS_L][2] == 0);
    CHECK(b.m[MXL_BUS_L][3] == mxv_asr(mxv_asr(20000 * 0x7FFF, 15) * 0x7FFF, 15));
    /* RKO (20/11/26 01:57) — T8.16 (R): la envolvente CON SIGNO (MUL/MULMV; el SET15 solo afecta a MULX): 0xC000 = -0,5 y 0xFFFF = -1/32768
     * (la historia ya es 20000) */
    ms_fijo(&ms, 0x10000, 2, 0xC000, 0x3FFF, 1u << MXL_BUS_L);
    memset(&b, 0, sizeof b);
    mxv_voz_ms(&v, &ms, &aram, &b, 3);
    CHECK(b.m[MXL_BUS_L][96] == mxv_asr(-10000 * 0x7FFF, 15));
    CHECK(b.m[MXL_BUS_L][97] == mxv_asr(-1 * 0x7FFF, 15));   /* 0xFFFF: 20000·(-1) >> 15 = -1 (suelo) */
    /* una voz que no suena no avanza ni mezcla */
    {
        uint32_t cur = v.cur;
        ms.suena = 0;
        mxv_voz_ms(&v, &ms, &aram, &b, 1);
        CHECK(v.cur == cur && b.m[MXL_BUS_L][40] == 0 && v.ultimo_buses == 0);
    }
    /* el depop: 5000 en L → delta -20 hasta bajar de 3200, luego -suma/160; por debajo de 160 se queda */
    memset(&d, 0, sizeof d);
    v.ultimo[MXL_BUS_L] = 5000;
    v.ultimo[MXL_BUS_R] = 77;
    v.ultimo_buses = 1u << MXL_BUS_L;
    mxv_depop_voz(&d, &v);
    CHECK(d.suma[MXL_BUS_L] == 5000 && d.suma[MXL_BUS_R] == 0 && v.ultimo[MXL_BUS_L] == 0);
    memset(&b, 0, sizeof b);
    mxv_depop_tic(&d, &b);
    CHECK(b.m[MXL_BUS_L][0] == 5000 && b.m[MXL_BUS_L][159] == 5000 - 20 * 159 && d.suma[MXL_BUS_L] == 5000 - 3200);
    memset(&b, 0, sizeof b);
    mxv_depop_tic(&d, &b);   /* 1800: delta = -11 */
    CHECK(b.m[MXL_BUS_L][1] == 1800 - 11 && d.suma[MXL_BUS_L] == 1800 - 11 * 160);
    memset(&b, 0, sizeof b);
    mxv_depop_tic(&d, &b);   /* 40: se queda */
    CHECK(d.suma[MXL_BUS_L] == 40 && b.m[MXL_BUS_L][100] == 40);
    /* el tope de HandleDepopVoice */
    d.suma[MXL_BUS_R] = 0x7FFFF0;
    v.ultimo[MXL_BUS_R] = 0x7FFF;
    v.ultimo_buses = 1u << MXL_BUS_R;
    mxv_depop_voz(&d, &v);
    CHECK(d.suma[MXL_BUS_R] == 0x7FFFFF);
}

/* un tic sintético: dos voces ADPCM del vector 1 (con bucle) en el estudio 0, una arranca en la subtrama 2 */
static uint64_t pasada(void) {
    static MxlTic t;
    static MxvMezcla m;
    const MxvVector* vec = &mxv_vectores[1];
    MxvVoz tmp;
    uint64_t h = 1469598103934665603ull;
    unsigned tic, i, s, k;

    memset(aram_m, 0, sizeof aram_m);
    memcpy(aram_m + SMP_BYTE, vec->sam, vec->n_sam);
    voz_adpcm(&tmp, vec->length, vec->loop, vec->looplen, vec->ips, vec->lps, vec->ly0, vec->ly1, vec->coef);
    mxv_iniciar(&m);
    for (tic = 0; tic < 20; tic++) {
        memset(&t, 0, sizeof t);
        t.numero = tic + 1;
        t.n_voces = 2;
        t.estudio[0].activo = 1;
        t.estudio[0].maestro = 1;
        t.estudio[0].n_voces = 2;
        t.estudio[0].voces[0] = 0;
        t.estudio[0].voces[1] = 1;
        for (i = 0; i < 2; i++) {
            MxlVoz* lv = &t.voz[i];
            lv->indice = (uint8_t)(3 + i);
            lv->en_cadena = 1;
            lv->arranca = tic == 0;
            lv->ms_arranque = (uint8_t)(i ? 2 : 0);
            lv->fuente.formato = MXL_FMT_ADPCM;
            lv->fuente.bucle = 1;
            lv->fuente.ps = vec->ips;
            lv->fuente.dir_actual = tmp.cur;
            lv->fuente.dir_bucle = tmp.loop;
            lv->fuente.dir_fin = tmp.end;
            for (k = 0; k < 16; k++) lv->fuente.coef[k] = vec->coef[k];
            lv->fuente.loop_ps = vec->lps;
            lv->fuente.loop_yn1 = vec->ly1;
            lv->fuente.loop_yn2 = vec->ly0;
            for (s = 0; s < 5; s++) {
                ms_fijo(&lv->ms[s], i ? 0xC000u : 0x14000u, i, (uint16_t)(0x6000 - 0x100 * tic), -8,
                        (1u << MXL_BUS_L) | (1u << MXL_BUS_R) | (1u << MXL_BUS_AL));
                lv->ms[s].coef_select = 1;
                lv->ms[s].suena = !(tic == 0 && i == 1 && s < 2);
                lv->ms[s].vol[MXL_BUS_L].v0 = (uint16_t)(0x3000 + 0x40 * tic);
                lv->ms[s].vol[MXL_BUS_R].delta = 1;
            }
            if (tic == 15) {   /* la 2 se corta en el tic 15 y ya no está */
                if (i == 1) {
                    lv->en_cadena = 0;
                    lv->corta = 1;
                    for (s = 0; s < 5; s++) lv->ms[s].suena = 0;
                    t.estudio[0].n_voces = 1;
                }
            }
            if (tic > 15 && i == 1) t.n_voces = 1;
        }
        mxv_tic(&m, &t, &aram);
        for (s = 0; s < MXV_BUSES; s++)
            for (k = 0; k < MXV_TIC; k++) h = (h ^ (uint32_t)m.salida.m[s][k]) * 1099511628211ull;
        if (tic == 0) {
            /* la voz 2 calla en las subtramas 0-1: lo de la 1 sola está en las primeras 64 muestras; la AL recibe y la S no */
            CHECK(m.salida.m[MXL_BUS_S][10] == 0);
            CHECK(m.voz[4].conocida == 1);
        }
        if (tic == 15) CHECK(m.voz[4].ultimo_buses == 0 && m.voz[4].ultimo[MXL_BUS_L] == 0);   /* su último valor pasó al depop */
    }
    CHECK(m.voz[3].raros == 0 && m.voz[3].fines > 0);
    return h;
}

static int decodifica(const char* ent, const char* sal) {
    FILE* f = fopen(ent, "rb");
    uint8_t cab[4 + 20 + 6 + 32 + 4];
    uint32_t fmt, n_out, length, loop, looplen, nb, k;
    int16_t coef[16], ly0, ly1;
    uint8_t ips, lps;
    MxvVoz v;
    int16_t* out;

    if (!f || fread(cab, 1, sizeof cab, f) != sizeof cab || memcmp(cab, "MXV1", 4) != 0) {
        fprintf(stderr, "no es un .mxv: %s\n", ent);
        return 2;
    }
#define LE32(o) ((uint32_t)cab[o] | (uint32_t)cab[(o) + 1] << 8 | (uint32_t)cab[(o) + 2] << 16 | (uint32_t)cab[(o) + 3] << 24)
#define LE16(o) ((int16_t)(uint16_t)((uint32_t)cab[o] | (uint32_t)cab[(o) + 1] << 8))
    fmt = LE32(4);
    n_out = LE32(8);
    length = LE32(12);
    loop = LE32(16);
    looplen = LE32(20);
    ips = cab[24];
    lps = cab[25];
    ly0 = LE16(26);
    ly1 = LE16(28);
    for (k = 0; k < 16; k++) coef[k] = LE16(30 + 2 * k);
    nb = LE32(62);
    if (fmt != 0 || nb > ARAM_BYTES - SMP_BYTE) {
        fclose(f);
        fprintf(stderr, "formato o tamaño no admitido: %s\n", ent);
        return 2;
    }
    memset(aram_m, 0, sizeof aram_m);
    if (fread(aram_m + SMP_BYTE, 1, nb, f) != nb) {
        fclose(f);
        return 2;
    }
    fclose(f);
    voz_adpcm(&v, length, loop, looplen, ips, lps, ly0, ly1, coef);
    out = malloc(n_out * sizeof *out);
    if (!out) return 2;
    for (k = 0; k < n_out; k++) {
        int16_t s = mxv_acelerador(&v, &aram);
        {   /* little-endian en cualquier host */
            uint8_t* p = (uint8_t*)&out[k];
            p[0] = (uint8_t)((uint16_t)s & 0xFF);
            p[1] = (uint8_t)((uint16_t)s >> 8);
        }
    }
    f = fopen(sal, "wb");
    if (!f || fwrite(out, sizeof *out, n_out, f) != n_out) return 2;
    fclose(f);
    free(out);
    return 0;
}

int main(int argc, char** argv) {
    uint64_t h1, h2;

    if (argc == 4 && strcmp(argv[1], "--decodifica") == 0) return decodifica(argv[2], argv[3]);
    probar_vectores();
    probar_pcm();
    probar_src();
    probar_mezcla();
    h1 = pasada();
    h2 = pasada();
    CHECK(h1 == h2);
    printf("mx_voz: %s (%d fallos; tic sintético %016llx)\n", fails ? "MAL" : "bien", fails, (unsigned long long)h1);
    return fails ? 1 : 0;
}
