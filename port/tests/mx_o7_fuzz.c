/* RKO (27/11/26 10:44) — T9.6 (A): el fuzz de O7 y su microbanco (ver mx_o7_fuzz.h). */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "guest/gmem.h"
#include "guest/ppcfp.h"
#include "musyx/mx_o7.h"
#include "musyx/mx_port.h"
#include "musyx/mx_s3d.h"
#include "mx_o7_fuzz.h"

#pragma GCC diagnostic ignored "-Wscalar-storage-order"

extern gf32 lbl_8027C550; /* 0,3 */
extern gf32 lbl_8027C554; /* 0,6 */

/* las longitudes reales (lbl_802229C0 del DOL): 3 en serie, 2 de paso total y la tercera de cada canal */
static const u32 N_REAL[8] = {0x6FD, 0x7CF, 0x91D, 0x1B1, 0x95, 0x2F, 0x49, 0x43};

/* ---- azar: splitmix64 ---- */
static uint64_t st;
static uint64_t r64(void) {
    uint64_t z = (st += 0x9E3779B97F4A7C15ull);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}
static u32 r32(void) { return (u32)(r64() >> 32); }
static u32 rn(u32 n) { return n ? r32() % n : 0; }
static f32 bf(u32 w) {
    f32 f;
    memcpy(&f, &w, 4);
    return f;
}
static u32 fb(f32 f) {
    u32 w;
    memcpy(&w, &f, 4);
    return w;
}
static u32 hacer(int e, u32 mant, u32 s) { return (s << 31) | ((u32)(e + 127) << 23) | (mant & 0x7FFFFFu); }
static void w32(u32 a, u32 v) { DP(gu32, a)->v = v; }
static u32 l32(u32 a) { return DP(gu32, a)->v; }

static u32 especial(void) {
    u32 s = (r32() & 1) << 31;

    switch (rn(5)) {
    case 0: return s | (1 + rn(0x7FFFFF));               /* subnormal */
    case 1: return s | 0x7F800000u;                      /* ±inf */
    case 2: return s | 0x7FC00000u | (r32() & 0x3FFFFF); /* NaN silencioso */
    case 3: return s | 0x7F800000u | (1 + rn(0x3FFFFF)); /* NaN señalizador */
    default: return 0x7FC00000u;
    }
}
/* un valor de una línea o del estado. Limpio: casi todo dentro de las cotas del lote (las 160 muestras por él), con un 0,4 % alrededor
 * de 2^100 (caídas a mitad); sucio: todas las clases, cotas y especiales a menudo */
static int solo_audio; /* el caso: solo ±0, audio y enteros (lo de una partida: la llamada entera por el lote) */
static int grande;     /* el caso (sucio): la mitad de los valores en [2^120, 2^128) y coeficientes 0 o en [1, 2): desbordes a ±inf que,
                        * sin la cota 2^100 del lote, acaban en NaN (0·inf, inf − inf) con otra carga que la de Gekko */
static u32 val_linea(int sucio) {
    u32 k = rn(1000), s = r32() & 1, m = r32();

    if (sucio && grande && rn(2)) return hacer(120 + (int)rn(8), m, s);

    if (!sucio && solo_audio) k = k < 300 ? 0 : k < 900 ? 300 : 960;
    if (!sucio) {
        if (k < 200) return s << 31;                                   /* ±0 */
        if (k < 650) return hacer((int)rn(32), m, s);                  /* audio: 2^0 .. 2^31 */
        if (k < 750) return hacer(-126 + (int)rn(67), m, s);           /* pequeños: 2^-126 .. 2^-60 */
        if (k < 900) return hacer(-60 + (int)rn(61), m, s);            /* 2^-60 .. 2^0 */
        if (k < 950) return hacer(-126, m & (rn(2) ? 0xF : 0x7FFFFF), s); /* los menores normales */
        if (k < 996) return fb((f32)(s ? -1.0 : 1.0) * (f32)(rn(1u << 24))); /* enteros exactos */
        return hacer(98 + (int)rn(4), m, s);                           /* 2^98 .. 2^101: la cota */
    }
    k /= 10;
    if (k < 4) return especial();
    if (k < 20) return s << 31;
    if (k < 60) return hacer((int)rn(32), m, s);
    if (k < 70) return hacer(-126 + (int)rn(67), m, s);
    if (k < 82) return hacer(-60 + (int)rn(61), m, s);
    if (k < 90) return hacer(95 + (int)rn(7), m, s);              /* alrededor de la cota 2^100 */
    if (k < 94) return hacer(101 + (int)rn(27), m, s);            /* hasta 2^127 */
    if (k < 97) return hacer(-126, m & (rn(2) ? 0xF : 0x7FFFFF), s);
    return fb((f32)(s ? -1.0 : 1.0) * (f32)(rn(1u << 24)));
}
/* un coeficiente: real (0,5 .. 1) o de todas las clases */
static u32 val_coef(int sucio) {
    u32 k = rn(100), s = r32() & 1, m = r32();

    if (sucio && grande && rn(2)) return rn(3) ? hacer(0, m, s) : s << 31;

    if (!sucio || k < 60) return fb(0.5f + (f32)(r32() >> 9) * (1.0f / 16777216.0f) * 0.5f);
    if (k < 66) return especial();
    if (k < 72) return s << 31;
    if (k < 80) return hacer(0, m, s);                                     /* 1 .. 2 */
    if (k < 86) return rn(2) ? hacer(0, 0x7FFFFF, s) : hacer(1, rn(4), s); /* justo por debajo y por encima de 2 */
    if (k < 92) return hacer(-126 + (int)rn(126), m, s);
    return hacer(1 + (int)rn(126), m, s);
}
/* una muestra de entrada (s32) */
static s32 val_entrada(void) {
    u32 k = rn(100);
    s32 v;

    if (k < 10) return 0;
    if (k < 40) v = (s32)rn(1u << 15);
    else if (k < 85) v = (s32)rn(1u << 27);
    else if (k < 95) v = (s32)r32();
    else return rn(2) ? 0x7FFFFFFF : (s32)0x80000000u;
    return rn(2) ? -v : v;
}

/* el estado de un caso */
typedef struct {
    u32 z, used, ra, sp, k, buf[3], len[3], ab[3], alen[3], pdline, pdt;
    s32 in[3], out[3], ain[3], aout[3];
} Caso;

/* una línea de n muestras (longitud (n + 2)·4) en cur, con holgura detrás */
static u32 linea(u32* cur, u32 n, int sucio, u32* len) {
    u32 a = *cur + rn(16) * 4, i;

    *len = (n + 2) * 4;
    for (i = 0; i < n + 2; i++) w32(a + i * 4, val_linea(sucio));
    *cur = a + *len + 1024;
    return a;
}
/* índices: el desfase real (sal = en + 8) o al azar; raros: fuera de rango o iguales */
static void indices(u32 len, int raro, s32* in, s32* out) {
    u32 sl = len / 4;

    *in = (s32)(rn(sl) * 4);
    *out = (s32)(((u32)*in + 8) % len);
    if (raro) switch (rn(4)) {
        case 0: *out = (s32)(rn(sl) * 4); break;
        case 1: *out = *in; break;
        case 2: *in = (s32)(len + rn(64) * 4); break;
        default: *out = (s32)(rn(len + 256) & ~3u); break;
        }
}

/* empate: un a con c·a = ±(medio ulp de v)·(1 − 2^-46) para c = 1 − 2^-23 (v normal); 0 si no vale */
static int partner(f32 v, u32* a) {
    u32 w = fb(v);
    int e = (int)((w >> 23) & 0xFF) - 127;

    if (v == 0.0f || e < -100 || e > 99) return 0;
    *a = hacer(e - 24, 1, r32() & 1);
    return 1;
}
static int es_empate(f32 c, f32 a, f32 b) {
    double r = (double)c * (double)a + (double)b;
    uint64_t u;

    memcpy(&u, &r, 8);
    return (u & 0x1FFFFFFFull) == 0x10000000ull;
}

#define C_EMP 0x3F7FFFFEu /* 1 − 2^-23 */

static void montar(Caso* c, Mxo7FuzzCuenta* cu) {
    SND_AUX_REVERBHI* rv = DP(SND_AUX_REVERBHI, c->z);
    u32 perfil = rn(100), cur = c->z + 0x2000, i, j, k = rn(3);
    int real = perfil < 45, raro = perfil >= 85, sucio = perfil >= 70, empate = !sucio && rn(100) < 35;

    c->k = k;
    c->ra = c->z;
    solo_audio = !sucio && rn(100) < 40;
    grande = sucio && rn(100) < 30;
    memset(DP(void, c->z), 0, 0x2000);
    for (i = 0; i < 0x1E0; i += 4) w32(c->z + i, r32()); /* lo que no se lee, con basura */
    /* las líneas del canal k: C[3k..3k+2] y AP[3k..3k+2] */
    for (j = 0; j < 3; j++) {
        u32 n = real ? N_REAL[j] : 1 + rn(rn(2) ? 64 : 300);
        c->buf[j] = linea(&cur, n, sucio, &c->len[j]);
        indices(c->len[j], raro && rn(4) == 0, &c->in[j], &c->out[j]);
    }
    for (j = 0; j < 3; j++) {
        u32 n = real ? N_REAL[j < 2 ? 3 + j : 5 + k] : 1 + rn(rn(2) ? 64 : 300);
        c->ab[j] = linea(&cur, n, sucio, &c->alen[j]);
        indices(c->alen[j], raro && rn(4) == 0, &c->ain[j], &c->aout[j]);
    }
    c->sp = c->z + 0x400;
    for (i = 0; i < 160; i++) DP(gs32, c->sp + i * 4)->v = val_entrada();
    /* retardo previo */
    c->pdt = 0;
    c->pdline = c->z + 0x1400;
    if (rn(100) < 35) {
        c->pdt = 2 + rn(300);
        for (i = 0; i < c->pdt; i++) w32(c->pdline + i * 4, val_linea(sucio));
    }
    /* raros: solapes y punteros que la guarda tiene que rechazar (sin tocar lo que el bucle relee de la estructura) */
    if (raro) switch (rn(7)) {
        case 0: c->ab[rn(3)] = c->buf[rn(3)] + rn(8) * 4; break;                  /* dos líneas solapadas */
        case 1: c->sp = c->buf[rn(3)] + rn(16) * 4; break;                        /* sptr dentro de una línea */
        case 2: c->ab[0] = c->z + 0x1C4, c->alen[0] = 0x40 + rn(0x70) * 4, c->ain[0] = 0, c->aout[0] = 8; break; /* la cola de la estructura */
        case 3: c->len[rn(3)] = rn(2) ? 0 : (u32)-(s32)(4 * (1 + rn(4))); break; /* longitud 0 o negativa */
        case 4: c->sp = c->sp - 0x80000000u + 0xC0000000u; break;                /* el alias sin caché */
        case 5: if (c->pdt) c->pdt = rn(2) ? 1 : (u32)-(s32)rn(8); else c->pdt = 2 + rn(100); break;
        default: c->pdline = c->buf[0] + rn(8) * 4, c->pdt = 2 + rn(50); break;   /* el retardo previo dentro de una línea */
        }
    /* la estructura */
    for (j = 0; j < 3; j++) {
        _SND_REVHI_DELAYLINE* cl = &rv->rv.C[3 * k + j];
        _SND_REVHI_DELAYLINE* al = &rv->rv.AP[3 * k + j];

        cl->inputs = c->buf[j], cl->length = (s32)c->len[j], cl->inPoint = c->in[j], cl->outPoint = c->out[j];
        cl->lastOutput = bf(val_linea(sucio));
        al->inputs = c->ab[j], al->length = (s32)c->alen[j], al->inPoint = c->ain[j], al->outPoint = c->aout[j];
        al->lastOutput = bf(val_linea(sucio));
        DP(gu32, c->z + 0x16C + k * 12 + j * 4)->v = val_coef(sucio); /* combCoef[3k + j] */
    }
    rv->rv.allPassCoeff = bf(rn(100) < 80 && !sucio ? fb((f32)(r32() >> 8) * (1.0f / 16777216.0f)) : val_coef(sucio));
    rv->rv.damping = bf(!sucio ? fb(0.15f + 0.8f * (f32)(r32() >> 8) * (1.0f / 16777216.0f)) : val_coef(sucio));
    rv->rv.level = bf(!sucio ? fb((f32)(r32() >> 8) * (1.0f / 16777216.0f)) : val_coef(sucio));
    rv->rv.lpLastout[k] = bf(val_linea(sucio));
    rv->rv.preDelayTime = (s32)c->pdt;
    rv->rv.preDelayLine[k] = c->pdline;
    {
        u32 p = c->pdline + rn(c->pdt > 1 && c->pdt < 0x1000 ? c->pdt - 1 : 1) * 4;

        if (raro && rn(4) == 0) p = c->pdline + (rn(2) ? (u32)-(s32)(rn(64) * 4) : (c->pdt & 0x3FF) * 4 + rn(64) * 4);
        rv->rv.preDelayPtr[k] = p;
    }
    /* empates y franjas construidos (sin retardo previo, con las líneas reales: lo plantado se lee antes de que el bucle lo pise) */
    if (empate && real && c->pdt == 0 && !raro) {
        DP(gu32, c->z + 0x16C + k * 12)->v = C_EMP; /* combCoef[3k] */
        rv->rv.allPassCoeff = bf(C_EMP);
        for (i = 1; i < 160; i += 2 + rn(3)) {
            u32 o0p = ((u32)c->out[0] + 4 * (i - 1)) % c->len[0], o0 = ((u32)c->out[0] + 4 * i) % c->len[0];
            u32 o1 = ((u32)c->out[1] + 4 * i) % c->len[1], o2 = ((u32)c->out[2] + 4 * i) % c->len[2];
            u32 ap = ((u32)c->aout[0] + 4 * (i - 1)) % c->alen[0], a;
            f32 x;

            if (i - 1 >= c->alen[0] / 4 - 2) break; /* la línea AP[3k] de 433 muestras ya se habría pisado */
            switch (rn(4)) {
            case 0: /* fmadds(c0, last0, in): in = x_i, last0 = lo que se lee en la muestra i − 1 */
                x = (f32)(double)DP(gs32, c->sp + i * 4)->v;
                if (partner(x, &a)) {
                    w32(c->buf[0] + o0p, a);
                    cu->empates += (u64)es_empate(bf(C_EMP), bf(a), x);
                }
                break;
            case 1: /* fmadds(coef, alast0, t) con t = b0 (b1 = b2 = 0) */
                w32(c->buf[1] + o1, 0), w32(c->buf[2] + o2, 0);
                x = bf(l32(c->buf[0] + o0));
                if (partner(x, &a)) {
                    w32(c->ab[0] + ap, a);
                    cu->empates += (u64)es_empate(bf(C_EMP), bf(a), x);
                }
                break;
            case 2: /* franja: c0·last0 con in = 0 */
                DP(gs32, c->sp + i * 4)->v = 0;
                w32(c->buf[0] + o0p, hacer(-126, 1, r32() & 1));
                cu->franjas++;
                break;
            default: /* franja: coef·alast0 con t = 0 */
                w32(c->buf[0] + o0, 0), w32(c->buf[1] + o1, 0), w32(c->buf[2] + o2, 0);
                w32(c->ab[0] + ap, hacer(-126, 1, r32() & 1));
                cu->franjas++;
                break;
            }
        }
    }
    c->used = cur + 2048 - c->z;
}

static unsigned char foto[512 * 1024], tras[512 * 1024];

uint64_t mx_o7_fuzz(uint64_t casos, uint64_t semilla, uint32_t zona, Mxo7FuzzCuenta* cu, void (*msg)(const char* texto)) {
    int modo = mx_o7_modo;
    u32 k03 = fb(lbl_8027C550.v), k06 = fb(lbl_8027C554.v);
    uint64_t n;
    char t[256];

    memset(cu, 0, sizeof(*cu));
    st = semilla * 0x2545F4914F6CDD1Dull + 7;
    for (n = 0; n < casos; n++) {
        Caso c;
        u32 a[MX_O7_CN], ni = (u32)(n & 1);
        gs32* sp;
        SND_AUX_REVERBHI* rv;

        c.z = zona;
        PPC_SET_NI((int)ni);
        lbl_8027C550.v = rn(10) ? 0.3f : bf(val_coef(1));
        lbl_8027C554.v = rn(10) ? 0.6f : bf(val_coef(1));
        montar(&c, cu);
        if (c.used > sizeof(foto)) {
            if (msg) msg("mx_o7_fuzz: el caso no cabe en la zona");
            cu->distintos++;
            break;
        }
        sp = DP(gs32, c.sp);
        rv = DP(SND_AUX_REVERBHI, c.ra);
        memcpy(foto, DP(void, c.z), c.used);
        mx_o7_fijar(0);
        HandleReverb(sp, rv, (s32)c.k);
        memcpy(tras, DP(void, c.z), c.used);
        memcpy(DP(void, c.z), foto, c.used);
        mx_o7_fijar(1);
        memcpy(a, mx_o7_cuenta, sizeof(a));
        HandleReverb(sp, rv, (s32)c.k);
        cu->casos++;
        if (mx_o7_cuenta[MX_O7_RAPIDAS] != a[MX_O7_RAPIDAS]) cu->enteras++;
        if (mx_o7_cuenta[MX_O7_CAIDAS] != a[MX_O7_CAIDAS]) cu->caidas++;
        if (mx_o7_cuenta[MX_O7_GUARDA] != a[MX_O7_GUARDA]) cu->guarda++;
        cu->muestras += 160 - (mx_o7_cuenta[MX_O7_MUESTRAS_LENTAS] - a[MX_O7_MUESTRAS_LENTAS]);
        if (memcmp(tras, DP(void, c.z), c.used) != 0) {
            u32 i;

            for (i = 0; i < c.used && tras[i] == ((unsigned char*)DP(void, c.z))[i]; i++) {}
            if (cu->distintos < 8 && msg) {
                snprintf(t, sizeof t, "DISTINTO caso %llu (semilla %llu) NI=%u k=%u: primer byte +0x%x (lento %02x, lote %02x)",
                         (unsigned long long)n, (unsigned long long)semilla, (unsigned)ni, (unsigned)c.k, (unsigned)i, tras[i],
                         ((unsigned char*)DP(void, c.z))[i]);
                msg(t);
            }
            cu->distintos++;
        }
    }
    lbl_8027C550.v = bf(k03);
    lbl_8027C554.v = bf(k06);
    PPC_SET_NI(1);
    mx_o7_modo = modo;
    return cu->distintos;
}

uint32_t mx_o7_micro(uint32_t zona, uint32_t llamadas, int modo) {
    SND_AUX_REVERBHI* rv = DP(SND_AUX_REVERBHI, zona);
    int modo0 = mx_o7_modo;
    u32 k03 = fb(lbl_8027C550.v), k06 = fb(lbl_8027C554.v), cur = zona + 0x2000, sp = zona + 0x400, i, j, n, suma = 0, lcg = 12345;

    PPC_SET_NI(1);
    lbl_8027C550.v = 0.3f;
    lbl_8027C554.v = 0.6f;
    memset(DP(void, zona), 0, 0x2000);
    for (j = 0; j < 9; j++) { /* ReverbHICreate: líneas a cero, sal = en + 8 */
        _SND_REVHI_DELAYLINE* cl = &rv->rv.C[j];
        _SND_REVHI_DELAYLINE* al = &rv->rv.AP[j];
        u32 c = j / 3, jj = j % 3, na = jj < 2 ? N_REAL[3 + jj] : N_REAL[5 + c];

        cl->length = (s32)((N_REAL[jj] + 2) * 4), cl->inputs = cur, cl->inPoint = 0, cl->outPoint = 8, cl->lastOutput = 0.0f;
        memset(DP(void, cur), 0, (u32)cl->length), cur += (u32)cl->length + 64;
        al->length = (s32)((na + 2) * 4), al->inputs = cur, al->inPoint = 0, al->outPoint = 8, al->lastOutput = 0.0f;
        memset(DP(void, cur), 0, (u32)al->length), cur += (u32)al->length + 64;
        rv->rv.combCoef[j] = (f32)pow(10.0, -3.0 * (double)N_REAL[jj] / (32000.0 * 2.5));
    }
    rv->rv.allPassCoeff = 0.5f;
    rv->rv.level = 0.6f;
    rv->rv.damping = 0.53f;
    rv->rv.preDelayTime = 0;
    mx_o7_fijar(modo);
    for (n = 0; n < llamadas; n++) {
        gs32* s = DP(gs32, sp);

        for (i = 0; i < 160; i++) lcg = lcg * 1103515245u + 12345u, s[i].v = (s32)lcg >> 10;
        HandleReverb(s, rv, (s32)(n % 3));
        for (i = 0; i < 160; i++) suma = suma * 31u + (u32)s[i].v;
    }
    lbl_8027C550.v = bf(k03);
    lbl_8027C554.v = bf(k06);
    mx_o7_modo = modo0;
    return suma;
}
