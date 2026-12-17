/* RKO (26/11/26 16:42) — T9.4 (A): el fuzz de O2 (ver ppcfp_lote_fuzz.h). */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "guest/gmem.h"
#include "guest/ppcfp.h"
#include "guest/ppcfp_lote.h"
#include "ppcfp_lote_fuzz.h"

#pragma GCC diagnostic ignored "-Wscalar-storage-order"

/* la vía lenta (y, con el lote encendido, la función de siempre) */
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
u32 PSMTXInverse(const f32* src, f32* inv);
u32 PSMTXInvXpose(const f32* src, f32* dst);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
void GXProject(f32 x, f32 y, f32 z, const void* mtx, const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz);

static const char* const nombres[6] = {"concat", "inverse", "invxpose", "multvec", "multvecsr", "project"};
const char* ppcfp_lote_fuzz_nombre(int i) { return i >= 0 && i < 6 ? nombres[i] : "?"; }

/* ---- azar: splitmix64 ---- */
static uint64_t st;
static uint64_t r64(void) {
    uint64_t z = (st += 0x9E3779B97F4A7C15ull);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}
static u32 r32(void) { return (u32)(r64() >> 32); }
static u32 fb(f32 f) {
    u32 w;
    memcpy(&w, &f, 4);
    return w;
}
static f32 bf(u32 w) {
    f32 f;
    memcpy(&f, &w, 4);
    return f;
}
static u32 hacer(int e, u32 mant, u32 s) { return (s << 31) | ((u32)(e + 127) << 23) | (mant & 0x7FFFFFu); }

/* valores sin especiales: los que recorren las cuentas del lote */
static u32 val_limpio(void) {
    u32 k = r32() % 100, s = r32() & 1, m = r32();
    static const f32 T[] = {0.0f, 1.0f, 2.0f, 3.0f, 0.5f, 0.25f, 4.0f, 1.5f, 0.75f, 8.0f, 16.0f, 10.0f, 100.0f, 0.125f, 5.0f, 7.0f};

    if (k < 40) return hacer((int)(r32() % 17) - 8, m, s);    /* lo típico de una matriz: 2^-8 .. 2^8 */
    if (k < 52) return hacer((int)(r32() % 254) - 126, m, s); /* todo el rango normal */
    if (k < 66) return fb(s ? -T[r32() % 16] : T[r32() % 16]); /* enteros pequeños y ceros: cancelaciones exactas */
    if (k < 78) {                                              /* los que fabrican empates: 1+2^-23, 1-2^-24, 2^e */
        int e = (int)(r32() % 61) - 30;
        u32 q = r32() % 3;
        return q == 0 ? hacer(e, 1, s) : q == 1 ? hacer(e - 1, 0x7FFFFF, s) : hacer(e, 0, s);
    }
    if (k < 90) return hacer((int)(r32() % 24) - 75, m, s);   /* productos alrededor de 2^-126 (la franja de «diminuto») */
    if (k < 95) return hacer((int)(r32() % 20) + 108, m, s);  /* cerca del desbordamiento */
    return hacer(-126 + (int)(r32() % 3), m & (r32() % 2 ? 0xF : 0x7FFFFF), s); /* los menores normales */
}
static u32 val_especial(void) {
    u32 s = (r32() & 1) << 31;

    switch (r32() % 6) {
    case 0: return s;                                         /* ±0 */
    case 1: return s | (1 + r32() % 0x7FFFFF);                /* subnormal */
    case 2: return s | 0x7F800000u;                           /* ±inf */
    case 3: return s | 0x7FC00000u | (r32() & 0x3FFFFF);      /* NaN silencioso */
    case 4: return s | 0x7F800000u | (1 + r32() % 0x3FFFFF);  /* NaN señalizador */
    default: return 0x7FC00000u;
    }
}
/* una matriz «de verdad»: giro (Euler) · escala + traslación, en float */
static void mat_real(gu32* m) {
    double ax = (r32() / 4294967296.0) * 6.283185307179586, ay = (r32() / 4294967296.0) * 6.283185307179586;
    double az = (r32() / 4294967296.0) * 6.283185307179586;
    double cx = cos(ax), sx = sin(ax), cy = cos(ay), sy = sin(ay), cz = cos(az), sz = sin(az);
    double s[3], R[9];
    int i;

    for (i = 0; i < 3; i++) s[i] = r32() % 4 == 0 ? 1.0 : 0.1 + 3.0 * (r32() / 4294967296.0);
    R[0] = cy * cz, R[1] = sx * sy * cz - cx * sz, R[2] = cx * sy * cz + sx * sz;
    R[3] = cy * sz, R[4] = sx * sy * sz + cx * cz, R[5] = cx * sy * sz - sx * cz;
    R[6] = -sy, R[7] = sx * cy, R[8] = cx * cy;
    for (i = 0; i < 3; i++) {
        m[i * 4 + 0].v = fb((f32)(R[i * 3 + 0] * s[0]));
        m[i * 4 + 1].v = fb((f32)(R[i * 3 + 1] * s[1]));
        m[i * 4 + 2].v = fb((f32)(R[i * 3 + 2] * s[2]));
        m[i * 4 + 3].v = fb(r32() % 4 == 0 ? 0.0f : (f32)((r32() / 4294967296.0) * 1000.0 - 500.0));
    }
}
/* n palabras: perfil limpio (70 %) o sucio (cada palabra, 12 % de especial) */
static void llenar(gu32* p, int n, int sucio) {
    int i;

    for (i = 0; i < n; i++) p[i].v = (sucio && r32() % 100 < 12) ? val_especial() : val_limpio();
}
static void entradas(gu32* p, int n, int matriz) {
    u32 k = r32() % 100;

    if (matriz && k < 15) mat_real(p);
    else llenar(p, n, k >= 70);
}

/* a·c = ±(medio ulp de v)·(1 − 2^-46): v ± eso queda a 2^-70 relativo del punto medio entre dos floats; la fma en doble
 * redondea AL punto medio (empate a simple) sin ser exacta. Devuelve 0 si v no sirve. */
static int empatador(f32 v, f32* a, f32* c) {
    u32 w = fb(v);
    int e = (int)((w >> 23) & 0xFF) - 127;

    if (e < -100 || e > 120) return 0;
    *a = bf(hacer(e - 24, 1, r32() & 1)); /* ±2^(e-24)·(1 + 2^-23) */
    *c = bf(hacer(-1, 0x7FFFFE, 0));      /* 1 − 2^-23 */
    return 1;
}
/* a·c en la franja de «diminuto»: ±2^(-63+d)·(1 + 2^-23) · 2^(-63-d)·(1 − 2^-23) = ±2^-126·(1 − 2^-46). Con NI = 1, la vía
 * lenta da ±0 y el host (SSE: «diminuto» tras redondear) FLT_MIN: lo que caza la prueba entera de l_s. */
static void franja(f32* a, f32* c) {
    int d = (int)(r32() % 41) - 20;

    *a = bf(hacer(-63 + d, 1, r32() & 1));
    *c = bf(hacer(-64 - d, 0x7FFFFE, r32() & 1));
}
/* ¿redondear dos veces (fma en doble y luego a simple) da otro float que la vía lenta? */
static int empate_real(f32 a, f32 c, f32 b) { return fb((f32)((f64)a * c + (f64)b)) != fb(PPC_FMADDS(a, c, b)); }

/* ---- la comparación de un caso: tres copias de la misma memoria ---- */
enum { NW = 40 }; /* concat: a, b y ab = 36 palabras */
typedef struct {
    gu32 m[NW];
} Mem;
static Mem ini, lenta, rapida, junta;

static uint64_t n_distintos;
static void (*fz_msg)(const char*);
static void distinto(int f, uint64_t caso, const char* que, const Mem* x, const Mem* y) {
    char b[200];
    int i;

    n_distintos++;
    if (!fz_msg || n_distintos > 8) return;
    for (i = 0; i < NW; i++)
        if (x->m[i].v != y->m[i].v) break;
    snprintf(b, sizeof b, "DISTINTO %s caso %llu NI %d (%s) palabra %d: %08lx frente a %08lx", nombres[f],
             (unsigned long long)caso, PPC_GET_NI(), que, i, (unsigned long)(i < NW ? x->m[i].v : 0),
             (unsigned long)(i < NW ? y->m[i].v : 0));
    fz_msg(b);
}
static int igual(const Mem* x, const Mem* y) { return memcmp(x, y, sizeof(Mem)) == 0; }
#define P(M, i) ((f32*)(void*)&(M).m[i])

uint64_t ppcfp_lote_fuzz(uint64_t casos, uint64_t semilla, unsigned mascara, FuzzCuenta cuentas[6], void (*msg)(const char*)) {
    int modo0 = ppcfp_lote_modo, ni0 = PPC_GET_NI();
    int f;

    fz_msg = msg;
    n_distintos = 0;
    for (f = 0; f < 6; f++) {
        FuzzCuenta* cu = &cuentas[f];
        uint64_t k;

        memset(cu, 0, sizeof *cu);
        if (!(mascara & (1u << f))) continue;
        st = semilla * 0x100000001B3ull + (uint64_t)f * 0x9E3779B97F4A7C15ull + 1;
        for (k = 0; k < casos; k++) {
            uint64_t d0 = n_distintos;
            u32 rl = 0, rr = 0, rj = 0, al = r32();
            int ok = 0, plantar = r32() % 100 < 20 ? 1 + (r32() % 5 < 2) : 0, integrar = (k & 15) == 0;
            f32 x = 0, y = 0, z = 0;

            if ((k & 1023) == 0) PPC_SET_NI((int)((k >> 10) & 1) ^ 1);
            for (int i = 0; i < NW; i++) ini.m[i].v = r32(); /* destinos con basura: si el lote cae, debe seguir ahí */
            switch (f) {
            case 0: { /* concat: a en 0, b en 12, ab en 24 (o a, o b) */
                entradas(ini.m, 12, 1);
                entradas(ini.m + 12, 12, 1);
                if (plantar == 2) { /* fmuls(b[0][j], a[i][0]) en la franja */
                    f32 a, c;

                    franja(&a, &c);
                    ini.m[(r32() % 3) * 4].v = fb(a);
                    ini.m[12 + r32() % 4].v = fb(c);
                    cu->franjas += PPC_GET_NI();
                } else if (plantar) {
                    int i = (int)(r32() % 3), j = (int)(r32() % 4);
                    f32 v = PPC_FMULS(bf(ini.m[12 + j].v), bf(ini.m[i * 4].v)), a, c;

                    if (empatador(v, &a, &c)) {
                        ini.m[i * 4 + 1].v = fb(a);
                        ini.m[12 + 4 + j].v = fb(c);
                        ini.m[i * 4 + 2].v = 0;
                        if (j == 3) ini.m[i * 4 + 3].v = 0;
                        cu->empates += empate_real(c, a, v);
                    }
                }
                int d = al % 8 == 0 ? 0 : al % 8 == 1 ? 12 : 24;
                lenta = rapida = junta = ini;
                ppcfp_lote_fijar(0);
                PSMTXConcat(P(lenta, 0), P(lenta, 12), P(lenta, d));
                ok = ppcfp_lote_concat(P(rapida, 0), P(rapida, 12), P(rapida, d));
                if (integrar) {
                    ppcfp_lote_fijar(1);
                    PSMTXConcat(P(junta, 0), P(junta, 12), P(junta, d));
                }
                break;
            }
            case 1:
            case 2: { /* inverse / invxpose: src en 0, dst en 12 (o 0) */
                entradas(ini.m, 12, 1);
                if (plantar == 2) { /* fmuls(m21, m12) en la franja */
                    f32 a, c;

                    franja(&a, &c);
                    ini.m[9].v = fb(a);
                    ini.m[6].v = fb(c);
                    cu->franjas += PPC_GET_NI();
                } else if (plantar) {
                    f32 v = PPC_FMULS(bf(ini.m[9].v), bf(ini.m[6].v)), a, c; /* c00 = m11·m22 − m21·m12 */

                    if (empatador(v, &a, &c)) {
                        ini.m[5].v = fb(a);
                        ini.m[10].v = fb(c);
                        cu->empates += fb((f32)((f64)a * c + -(f64)v)) != fb(PPC_FMSUBS(a, c, v));
                    }
                }
                if (r32() % 16 == 0) { /* singular: det = 0 exacto */
                    ini.m[8].v = ini.m[9].v = ini.m[10].v = 0;
                }
                int d = al % 8 == 0 ? 0 : 12;
                lenta = rapida = junta = ini;
                ppcfp_lote_fijar(0);
                rl = f == 1 ? PSMTXInverse(P(lenta, 0), P(lenta, d)) : PSMTXInvXpose(P(lenta, 0), P(lenta, d));
                ok = f == 1 ? ppcfp_lote_inverse(P(rapida, 0), P(rapida, d), &rr)
                            : ppcfp_lote_invxpose(P(rapida, 0), P(rapida, d), &rr);
                if (integrar) {
                    ppcfp_lote_fijar(1);
                    rj = f == 1 ? PSMTXInverse(P(junta, 0), P(junta, d)) : PSMTXInvXpose(P(junta, 0), P(junta, d));
                }
                break;
            }
            case 3:
            case 4: { /* multvec / multvecsr: m en 0, v en 12, dst en 16 (o v, o dentro de m) */
                entradas(ini.m, 12, 1);
                entradas(ini.m + 12, 3, 0);
                if (plantar == 2) { /* fmuls(m00, x) en la franja */
                    f32 a, c;

                    franja(&a, &c);
                    ini.m[0].v = fb(a);
                    ini.m[12].v = fb(c);
                    cu->franjas += PPC_GET_NI();
                } else if (plantar) {
                    f32 v, a, c;

                    if (f == 3) v = PPC_FMULS(bf(ini.m[0].v), bf(ini.m[12].v));
                    else v = PPC_FADDS(PPC_FMULS(bf(ini.m[0].v), bf(ini.m[12].v)), PPC_FMULS(bf(ini.m[1].v), bf(ini.m[13].v)));
                    if (empatador(v, &a, &c)) {
                        ini.m[2].v = fb(a);
                        ini.m[14].v = fb(c);
                        cu->empates += empate_real(a, c, v);
                    }
                }
                int d = al % 8 == 0 ? 12 : al % 8 == 1 ? (int)(r32() % 10) : 16;
                lenta = rapida = junta = ini;
                ppcfp_lote_fijar(0);
                if (f == 3) PSMTXMultVec(P(lenta, 0), P(lenta, 12), P(lenta, d));
                else PSMTXMultVecSR(P(lenta, 0), P(lenta, 12), P(lenta, d));
                ok = f == 3 ? ppcfp_lote_multvec(P(rapida, 0), P(rapida, 12), P(rapida, d))
                            : ppcfp_lote_multvecsr(P(rapida, 0), P(rapida, 12), P(rapida, d));
                if (integrar) {
                    ppcfp_lote_fijar(1);
                    if (f == 3) PSMTXMultVec(P(junta, 0), P(junta, 12), P(junta, d));
                    else PSMTXMultVecSR(P(junta, 0), P(junta, 12), P(junta, d));
                }
                break;
            }
            default: { /* project: m en 0, pm en 12, vp en 19, sx/sy/sz en 25..27 (a veces encima de vp) */
                gu32 t[3];

                entradas(ini.m, 12, 1);
                llenar(ini.m + 12, 7, r32() % 100 >= 80);
                if (r32() % 2) ini.m[12].v = r32() % 8 ? 0 : 0x3F800000u; /* perspectiva u ortográfica */
                if (r32() % 2) {
                    static const f32 V[6] = {0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f};
                    for (int i = 0; i < 6; i++) ini.m[19 + i].v = fb(V[i]);
                } else {
                    llenar(ini.m + 19, 6, r32() % 100 >= 80);
                }
                llenar(t, 3, r32() % 100 >= 80);
                x = bf(t[0].v), y = bf(t[1].v), z = bf(t[2].v);
                if (plantar) { /* fmuls(m00, x) en la franja (aquí no hay fmadds: ni empates) */
                    f32 a;

                    franja(&a, &x);
                    ini.m[0].v = fb(a);
                    cu->franjas += PPC_GET_NI();
                }
                int sx = 25, sy = 26, sz = 27;
                if (al % 16 == 0) sx = 19 + (int)(r32() % 6);
                if (al % 16 == 1) sy = 19 + (int)(r32() % 6);
                if (al % 16 == 2) sz = sx;
                lenta = rapida = junta = ini;
                ppcfp_lote_fijar(0);
                GXProject(x, y, z, P(lenta, 0), P(lenta, 12), P(lenta, 19), P(lenta, sx), P(lenta, sy), P(lenta, sz));
                ok = ppcfp_lote_project(x, y, z, P(rapida, 0), P(rapida, 12), P(rapida, 19), P(rapida, sx), P(rapida, sy),
                                        P(rapida, sz));
                if (integrar) {
                    ppcfp_lote_fijar(1);
                    GXProject(x, y, z, P(junta, 0), P(junta, 12), P(junta, 19), P(junta, sx), P(junta, sy), P(junta, sz));
                }
                break;
            }
            }
            cu->casos++;
            if (ok) {
                cu->lotes++;
                if (!igual(&rapida, &lenta) || rr != rl) distinto(f, k, "lote", &rapida, &lenta);
            } else if (!igual(&rapida, &ini)) {
                distinto(f, k, "escribió al caer", &rapida, &ini);
            }
            if (integrar && (!igual(&junta, &lenta) || rj != rl)) distinto(f, k, "función con O2", &junta, &lenta);
            cu->distintos += n_distintos - d0;
        }
    }
    ppcfp_lote_modo = modo0;
    PPC_SET_NI(ni0);
    return n_distintos;
}
