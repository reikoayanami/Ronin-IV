/* RKO (20/11/26 07:09) — T8.17 (A): ctest «mx_aux», los auxiliares del host (audio/mx_aux.h) frente al C de la simulación, sobre el DOL de la ISO (las
 * constantes de la reverb y su tabla de líneas, lbl_802229C0, son las de su .data/.sdata2) con el sonido encendido y FPSCR.NI = 1 (OSInit):
 *   1. la reverb HI: la misma entrada (impulso, ruido de varios niveles, silencio) por sndAuxCallbackReverbHI (reverb_fx.c/reverb.c, búferes
 *      en la RAM de consola) y por mxa_reverb_tic, bit a bit, 1500 tics, con los parámetros de fn_800D01C4 y dos UpdateSettings a mitad (los
 *      modos 2 y 3 de fn_800D0010: diafonía 0,55 y retardo previo de 0,025 s); antes de cada tic, mxa_reverb_foto dice si el host sigue
 *      igual que la estructura de la consola (1) o la ve rehecha (0: justo tras cada UpdateSettings);
 *   2. el eco: lo mismo con sndAuxCallbackDelay (delay_fx.c) y mxa_eco_tic (250/250/10 ms; luego los de fn_800D0010);
 *   3. el camino entero (mxa_tic con fotos como las de dsp_cola_foto): la estructura de la «simulación» recibe búferes a CERO (como en el port)
 *      y el host hace el efecto con los punteros y parámetros de su foto; la referencia es el C de la simulación con DATOS en otra estructura
 *      creada igual, con el anillo de 3 búferes de la DSP a mano (escribe f, lee f + 1, la CPU procesa f + 2): la vuelta a L/R/S, bit a bit, y
 *      el retraso (un envío del tic N vuelve en el N + 2), con UpdateSettings a mitad en las dos;
 *   4. la respuesta al impulso (informativa, a la salida): el seco, el primer eco de la reverb, su caída (RT60) y los ecos del delay.
 * RKO (06/12/26 17:52) — T9.14 (B): el 3 se hace con cada modo del salto (mx_aux.h): 0 (sin), 1 (con), 2 (con y la sombra: 0 distintos) y 3 (el
 * mutante: tiene que salir distinto de la referencia o de la sombra); 3000 tics para que la cola llegue a cero y haya saltos. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio/mx_aux.h"
#include "boot.h"
#include "guest/ppcfp.h"
#include "guestfn.h"
#include "guestmem.h"
#include "musyx/mx_hw.h"
#include "musyx/mx_port.h"
#include "musyx/mx_s3d.h"
#include "os/gos.h"
#include "os/sonido.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

#define HOOKS 0x806FF000u
#define REV1  0x80700000u  /* SND_AUX_REVERBHI (0x1E0) */
#define REV2  0x80700200u
#define DEL1  0x80700400u  /* SND_AUX_DELAY (0x60) */
#define DEL2  0x80700480u
#define INFO  0x80700500u  /* SND_AUX_INFO */
#define BUF   0x80701000u  /* L, R, S de 160 s32 (0x780) */
#define ZBUF  0x80702000u  /* búfer a cero (el de la simulación) */
#define AUXA  0x80710000u  /* auxA[3] del estudio de la prueba 3 (solo direcciones) */
#define AUXB  0x80712000u
#define HEAP  0x80800000u
#define HEAP_FIN 0x81700000u

static u32 heap_top = HEAP;
static void* t_malloc(u32 len) {
    u32 a = heap_top;
    heap_top += (len + 31) & ~31u;
    if (heap_top > HEAP_FIN) { fprintf(stderr, "montón de la prueba lleno\n"); exit(1); }
    return gmem_host(a);
}
static void t_free(void* p) { (void)p; } /* sin reutilizar: cada Modify da líneas en otra dirección */

static u32 lcg = 12345;
static int32_t ruido(int32_t amp) {
    lcg = lcg * 1103515245u + 12345u;
    return amp ? (int32_t)((int64_t)(int32_t)lcg * amp >> 31) : 0;
}
/* la entrada del tic n: impulso al principio, ruido de varios niveles, silencio, valores grandes */
static void entrada(unsigned n, int32_t (*x)[160]) {
    unsigned c, i;
    int32_t amp = n < 100 ? 0 : n < 300 ? 1 << 22 : n < 350 ? 0 : n < 500 ? 3000 : n < 520 ? 0x3FFFFFFF : n < 700 ? 0 : 1 << 16;
    for (c = 0; c < 3; c++)
        for (i = 0; i < 160; i++) x[c][i] = ruido(amp);
    if (n == 0 || n == 410 || n == 810) x[0][0] = 1 << 20, x[1][5] = -(1 << 19), x[2][9] = 1 << 18;
}

static void consola_poner(u32 dir, int32_t (*x)[160]) {
    unsigned c, i;
    for (c = 0; c < 3; c++)
        for (i = 0; i < 160; i++) DP(gs32, dir + c * 0x280 + i * 4)->v = x[c][i];
}
static void consola_leer(u32 dir, int32_t (*x)[160]) {
    unsigned c, i;
    for (c = 0; c < 3; c++)
        for (i = 0; i < 160; i++) x[c][i] = DP(gs32, dir + c * 0x280 + i * 4)->v;
}
static void info_poner(u32 buf) {
    SND_AUX_INFO* in = (SND_AUX_INFO*)gmem_host(INFO);
    in->data.bufferUpdate.left = buf;
    in->data.bufferUpdate.right = buf + 0x280;
    in->data.bufferUpdate.surround = buf + 0x500;
}

static void rev_param(u32 dir, f32 time, f32 pre, f32 damp, f32 col, f32 ct, f32 mix) {
    SND_AUX_REVERBHI* r = (SND_AUX_REVERBHI*)gmem_host(dir);
    r->time = time, r->preDelay = pre, r->damping = damp, r->coloration = col, r->crosstalk = ct, r->mix = mix;
}
static void del_param(u32 dir, u32 d0, u32 d1, u32 d2, u32 f0, u32 f1, u32 f2, u32 o0, u32 o1, u32 o2) {
    SND_AUX_DELAY* d = (SND_AUX_DELAY*)gmem_host(dir);
    d->delay[0] = d0, d->delay[1] = d1, d->delay[2] = d2, d->feedback[0] = f0, d->feedback[1] = f1, d->feedback[2] = f2;
    d->output[0] = o0, d->output[1] = o1, d->output[2] = o2;
}
/* fn_800D01C4 (el arranque) y los modos 2 y 3 de fn_800D0010 */
static void rev_arranque(u32 d) { rev_param(d, 5.0f, 0.1f, 0.6f, 0.9f, 0.0f, 0.5f); }
static void rev_modo2(u32 d) { rev_param(d, 0.5f, 0.01f, 0.5f, 1.0f, 0.55f, 1.0f); }
static void rev_modo3(u32 d) { rev_param(d, 1.0f, 0.025f, 1.0f, 1.0f, 0.0f, 0.7f); }
static void del_arranque(u32 d) { del_param(d, 250, 250, 10, 45, 45, 0, 30, 30, 0); }
static void del_otro(u32 d) { del_param(d, 170, 185, 190, 65, 60, 60, 70, 70, 40); }

static MxaReverb rh;
static MxaEco eh;

/* 1 y 2: el callback de la consola frente al del host, bit a bit */
static void prueba_efecto(int eco) {
    static int32_t x[3][160], hx[3][160], cx[3][160];
    unsigned n, c, i, dif = 0, no0 = 0, foto_mal = 0;
    u32 user = eco ? DEL1 : REV1;

    if (eco) {
        del_arranque(DEL1);
        CHECK(sndAuxCallbackPrepareDelay((SND_AUX_DELAY*)gmem_host(DEL1)));
    } else {
        rev_arranque(REV1);
        CHECK(sndAuxCallbackPrepareReverbHI((SND_AUX_REVERBHI*)gmem_host(REV1)));
    }
    CHECK((eco ? mxa_eco_foto(&eh, gmem_host(user), 1) : mxa_reverb_foto(&rh, gmem_host(user), 1)) == 0);
    for (n = 0; n < 1500; n++) {
        int esperado = 1, f;
        if (n == 400 || n == 800) {
            if (eco) del_otro(DEL1), sndAuxCallbackUpdateSettingsDelay((SND_AUX_DELAY*)gmem_host(DEL1));
            else (n == 400 ? rev_modo2 : rev_modo3)(REV1), sndAuxCallbackUpdateSettingsReverbHI((SND_AUX_REVERBHI*)gmem_host(REV1));
            esperado = 0;
        }
        f = eco ? mxa_eco_foto(&eh, gmem_host(user), 0) : mxa_reverb_foto(&rh, gmem_host(user), 0);
        if (f != esperado) foto_mal++;
        entrada(n, x);
        memcpy(hx, x, sizeof x);
        consola_poner(BUF, x);
        info_poner(BUF);
        if (eco) sndAuxCallbackDelay(0, (SND_AUX_INFO*)gmem_host(INFO), DEL1);
        else sndAuxCallbackReverbHI(0, (SND_AUX_INFO*)gmem_host(INFO), REV1);
        if (eco) mxa_eco_tic(&eh, hx[0], hx[1], hx[2]);
        else mxa_reverb_tic(&rh, hx[0], hx[1], hx[2]);
        consola_leer(BUF, cx);
        for (c = 0; c < 3; c++)
            for (i = 0; i < 160; i++) {
                if (cx[c][i] != hx[c][i] && dif++ < 5)
                    fprintf(stderr, "  %s tic %u canal %u muestra %u: consola %d host %d\n", eco ? "eco" : "reverb", n, c, i, cx[c][i], hx[c][i]);
                no0 += cx[c][i] != 0;
            }
    }
    printf("%s: 1500 tics × 480 muestras, %u distintas (no cero: %u); fotos que no dicen lo esperado: %u\n", eco ? "eco" : "reverb HI", dif,
           no0, foto_mal);
    CHECK(dif == 0);
    CHECK(no0 > 100000);
    CHECK(foto_mal == 0);
}

/* 3: el camino entero con mxa_tic */
static DspFoto foto;
static MxlTic tic;
static MxvMezcla mez;
static MxaEstado aux;
static int32_t envA[3][160], envB[3][160], refA[3][3][160], refB[3][3][160];

static void foto_hacer(void) {
    uint8_t* d = foto.datos;
    unsigned i;
    memset(&foto, 0, offsetof(DspFoto, datos));
    memset(d, 0, 0xBC);
    for (i = 0; i < 3; i++) {
        u32 a = AUXA + i * 0x780, b = AUXB + i * 0x780;
        d[0x30 + 4 * i] = (uint8_t)(a >> 24), d[0x31 + 4 * i] = (uint8_t)(a >> 16), d[0x32 + 4 * i] = (uint8_t)(a >> 8), d[0x33 + 4 * i] = (uint8_t)a;
        d[0x3C + 4 * i] = (uint8_t)(b >> 24), d[0x3D + 4 * i] = (uint8_t)(b >> 16), d[0x3E + 4 * i] = (uint8_t)(b >> 8), d[0x3F + 4 * i] = (uint8_t)b;
    }
    d[0x50] = 1; /* state; type (0x54) = 0: STD */
    foto.trozo[0] = (DspColaTrozo){DSP_TROZO_ESTUDIO, 0, 0x80300000u, 0xBC, 0};
    memcpy(d + 0xC0, gmem_host(REV1), 0x1E0);
    foto.trozo[1] = (DspColaTrozo){DSP_TROZO_AUX, DSP_AUX_INDICE(0, 0, DSP_AUX_REVERB_HI), REV1, 0x1E0, 0xC0};
    memcpy(d + 0x2A0, gmem_host(DEL1), 0x60);
    foto.trozo[2] = (DspColaTrozo){DSP_TROZO_AUX, DSP_AUX_INDICE(0, 1, DSP_AUX_DELAY), DEL1, 0x60, 0x2A0};
    foto.n_trozos = 3;
    foto.bytes = 0x300;
}

static void prueba_camino(int modo) {
    unsigned n, c, i, dif = 0, f, primera_l = 0, no0 = 0;
    static int32_t tmp[3][160];

    /* la «simulación» (REV1/DEL1, búferes a cero) y la referencia con datos (REV2/DEL2), creadas igual */
    heap_top = HEAP;
    rev_arranque(REV1), rev_arranque(REV2), del_arranque(DEL1), del_arranque(DEL2);
    sndAuxCallbackPrepareReverbHI((SND_AUX_REVERBHI*)gmem_host(REV1));
    sndAuxCallbackPrepareReverbHI((SND_AUX_REVERBHI*)gmem_host(REV2));
    sndAuxCallbackPrepareDelay((SND_AUX_DELAY*)gmem_host(DEL1));
    sndAuxCallbackPrepareDelay((SND_AUX_DELAY*)gmem_host(DEL2));
    memset(refA, 0, sizeof refA), memset(refB, 0, sizeof refB);
    mxa_iniciar(&aux, 0);
    mxa_salto(&aux, modo); /* T9.14 (B) */
    memset(gmem_host(ZBUF), 0, 0x780);
    for (n = 0; n < 3000; n++) {
        f = n % 3;
        if (n == 500) { /* el modo 2 a mitad, en las dos */
            rev_modo2(REV1), rev_modo2(REV2);
            sndAuxCallbackUpdateSettingsReverbHI((SND_AUX_REVERBHI*)gmem_host(REV1));
            sndAuxCallbackUpdateSettingsReverbHI((SND_AUX_REVERBHI*)gmem_host(REV2));
            del_otro(DEL1), del_otro(DEL2);
            sndAuxCallbackUpdateSettingsDelay((SND_AUX_DELAY*)gmem_host(DEL1));
            sndAuxCallbackUpdateSettingsDelay((SND_AUX_DELAY*)gmem_host(DEL2));
        }
        /* los envíos del tic: un impulso solo en AL en el tic 0, luego ruido en A y en B */
        memset(envA, 0, sizeof envA), memset(envB, 0, sizeof envB);
        if (n == 0) envA[0][0] = 1 << 20;
        else if (n >= 100 && n < 400)
            for (c = 0; c < 2; c++)
                for (i = 0; i < 160; i++) envA[c][i] = ruido(1 << 21), envB[c][i] = ruido(1 << 19);
        /* la lista de este tic y la foto (antes del callback de la simulación) */
        memset(&tic, 0, sizeof tic);
        tic.estudio[0].activo = 1, tic.estudio[0].maestro = 1, tic.estudio[0].aux_a = 1, tic.estudio[0].aux_b = 1;
        tic.estudio[0].aux_a_esc = AUXA + f * 0x780, tic.estudio[0].aux_a_lee = AUXA + ((f + 1) % 3) * 0x780;
        tic.estudio[0].aux_b_esc = AUXB + f * 0x780, tic.estudio[0].aux_b_lee = AUXB + ((f + 1) % 3) * 0x780;
        foto_hacer();
        memset(mez.estudio, 0, sizeof mez.estudio), memset(&mez.salida, 0, sizeof mez.salida);
        for (c = 0; c < 3; c++)
            for (i = 0; i < 160; i++) {
                mez.estudio[0].m[MXL_BUS_AL + c][i] = envA[c][i], mez.estudio[0].m[MXL_BUS_BL + c][i] = envB[c][i];
                mez.salida.m[MXL_BUS_AL + c][i] = envA[c][i], mez.salida.m[MXL_BUS_BL + c][i] = envB[c][i];
            }
        mxa_tic(&aux, &foto, &tic, &mez);
        /* la simulación: sus callbacks sobre búferes a cero */
        info_poner(ZBUF);
        sndAuxCallbackReverbHI(0, (SND_AUX_INFO*)gmem_host(INFO), REV1);
        memset(gmem_host(ZBUF), 0, 0x780);
        sndAuxCallbackDelay(0, (SND_AUX_INFO*)gmem_host(INFO), DEL1);
        memset(gmem_host(ZBUF), 0, 0x780);
        /* la referencia: la DSP (escribe f, lee f + 1 y lo suma a L/R/S) y la CPU (el C de la simulación con datos sobre f + 2) */
        memcpy(refA[f], envA, sizeof envA), memcpy(refB[f], envB, sizeof envB);
        for (c = 0; c < 3; c++)
            for (i = 0; i < 160; i++) {
                int32_t e = refA[(f + 1) % 3][c][i] + refB[(f + 1) % 3][c][i];
                if (mez.estudio[0].m[MXL_BUS_L + c][i] != e || mez.salida.m[MXL_BUS_L + c][i] != e) {
                    if (dif++ < 5)
                        fprintf(stderr, "  camino tic %u canal %u muestra %u: esperado %d host %d/%d\n", n, c, i, e,
                                mez.estudio[0].m[MXL_BUS_L + c][i], mez.salida.m[MXL_BUS_L + c][i]);
                }
                if (e) no0++;
                if (c == 0 && e && !primera_l) primera_l = n + 1;
                if (mez.estudio[0].m[MXL_BUS_AL + c][i] != envA[c][i] || mez.estudio[0].m[MXL_BUS_BL + c][i] != envB[c][i]) dif++;
            }
        consola_poner(BUF, refA[(f + 2) % 3]);
        info_poner(BUF);
        sndAuxCallbackReverbHI(0, (SND_AUX_INFO*)gmem_host(INFO), REV2);
        consola_leer(BUF, tmp);
        memcpy(refA[(f + 2) % 3], tmp, sizeof tmp);
        consola_poner(BUF, refB[(f + 2) % 3]);
        sndAuxCallbackDelay(0, (SND_AUX_INFO*)gmem_host(INFO), DEL2);
        consola_leer(BUF, tmp);
        memcpy(refB[(f + 2) % 3], tmp, sizeof tmp);
    }
    printf("camino (mxa_tic, salto %d): 3000 tics, %u muestras distintas de la referencia (no cero: %u); primer tic con vuelta en L: %u (el impulso "
           "va en el 0); callbacks %llu, reinicios %llu, raros %llu, desconocidas %llu, pico de la vuelta %lld; saltados %llu, sombra %llu/%llu\n",
           modo, dif, no0, primera_l ? primera_l - 1 : 0, (unsigned long long)aux.c.callbacks, (unsigned long long)aux.c.reinicios,
           (unsigned long long)aux.c.efecto_raro, (unsigned long long)aux.c.dir_desconocida, (long long)aux.c.pico_vuelta,
           (unsigned long long)aux.c.saltados, (unsigned long long)aux.c.sombra_distintos, (unsigned long long)aux.c.sombra_cb);
    if (modo == 3) { /* el mutante */
        CHECK(dif > 0 && aux.c.sombra_distintos > 0);
    } else {
        CHECK(dif == 0);
        CHECK(aux.c.sombra_distintos == 0);
        CHECK(modo == 0 ? aux.c.saltados == 0 : aux.c.saltados > 0);
        CHECK(modo != 2 || aux.c.sombra_cb == 6000);
    }
    CHECK(no0 > 50000);
    CHECK(primera_l == 3); /* el tic 2 */
    CHECK(aux.c.callbacks == 6000 && aux.c.reinicios == 2 && aux.c.efecto_raro == 0 && aux.c.dir_desconocida == 0);
    mxa_cerrar(&aux);
    /* apagado: nada */
    mxa_iniciar(&aux, 1);
    memset(&mez.salida, 0, sizeof mez.salida);
    mxa_tic(&aux, &foto, &tic, &mez);
    CHECK(aux.c.tics == 0 && aux.c.callbacks == 0);
    mxa_cerrar(&aux);
}

/* RKO (08/12/26 15:57) — T9.16a (B): 5, «REENCENDER» (pendiente de T9.14; «sonido reducido» del menú de la Vita): un MxaEstado X que se apaga en el tic 450
 * y se vuelve a encender en el 700 con mxa_apagar (lo que hace au_fx_sin_aux) frente a F, uno RECIÉN CREADO en el 700, con las mismas fotos y envíos
 * (ruido en 100-399 y 800-999; UpdateSettings de la estructura en el 500, con X apagado): desde el 700, la mezcla de cada tic y el estado de los
 * auxiliares (búferes, marcas, y la reverb y el eco hasta sus cuentas del salto) BIT A BIT iguales. El MUTANTE (mutante = 1) apaga y enciende tocando
 * solo a->apagado (lo de antes): tiene que salir distinto. Devuelve cuántas cosas distintas */
static MxaEstado ax, af;
static MxvMezcla mx, mf;
static unsigned aux_distinto(const MxaEstado* a, const MxaEstado* b) {
    unsigned s, k, d = 0;
    for (s = 0; s < MXL_ESTUDIOS; s++)
        for (k = 0; k < 2; k++) {
            const MxaAux *x = &a->aux[s][k], *y = &b->aux[s][k];
            d += x->visto != y->visto || x->tipo != y->tipo || x->efecto_ok != y->efecto_ok || x->user != y->user;
            d += memcmp(x->dir, y->dir, sizeof x->dir) != 0 || memcmp(x->buf, y->buf, sizeof x->buf) != 0;
            d += (x->reverb == NULL) != (y->reverb == NULL) || (x->eco == NULL) != (y->eco == NULL);
            if (x->reverb && y->reverb) d += memcmp(x->reverb, y->reverb, offsetof(MxaReverb, cero)) != 0;
            if (x->eco && y->eco) d += memcmp(x->eco, y->eco, offsetof(MxaEco, cero)) != 0;
        }
    return d;
}
static unsigned prueba_reencender(int modo, int mutante) {
    unsigned n, c, i, f, dif_mez = 0, dif_est = 0, no0 = 0, libres = 1;
    heap_top = HEAP;
    rev_arranque(REV1), del_arranque(DEL1);
    sndAuxCallbackPrepareReverbHI((SND_AUX_REVERBHI*)gmem_host(REV1));
    sndAuxCallbackPrepareDelay((SND_AUX_DELAY*)gmem_host(DEL1));
    mxa_iniciar(&ax, 0), mxa_salto(&ax, modo);
    memset(&af, 0, sizeof af);
    memset(gmem_host(ZBUF), 0, 0x780);
    lcg = 777;
    for (n = 0; n < 1500; n++) {
        f = n % 3;
        if (n == 500) { /* con X apagado */
            rev_modo2(REV1), del_otro(DEL1);
            sndAuxCallbackUpdateSettingsReverbHI((SND_AUX_REVERBHI*)gmem_host(REV1));
            sndAuxCallbackUpdateSettingsDelay((SND_AUX_DELAY*)gmem_host(DEL1));
        }
        if (n == 450) {
            if (mutante) ax.apagado = 1;
            else mxa_apagar(&ax, 1);
            libres = ax.aux[0][0].reverb == NULL && ax.aux[0][1].eco == NULL;
        }
        if (n == 700) {
            if (mutante) ax.apagado = 0;
            else mxa_apagar(&ax, 0);
            mxa_iniciar(&af, 0), mxa_salto(&af, modo); /* el recién creado */
        }
        memset(envA, 0, sizeof envA), memset(envB, 0, sizeof envB);
        if ((n >= 100 && n < 400) || (n >= 800 && n < 1000))
            for (c = 0; c < 2; c++)
                for (i = 0; i < 160; i++) envA[c][i] = ruido(1 << 21), envB[c][i] = ruido(1 << 19);
        memset(&tic, 0, sizeof tic);
        tic.estudio[0].activo = 1, tic.estudio[0].maestro = 1, tic.estudio[0].aux_a = 1, tic.estudio[0].aux_b = 1;
        tic.estudio[0].aux_a_esc = AUXA + f * 0x780, tic.estudio[0].aux_a_lee = AUXA + ((f + 1) % 3) * 0x780;
        tic.estudio[0].aux_b_esc = AUXB + f * 0x780, tic.estudio[0].aux_b_lee = AUXB + ((f + 1) % 3) * 0x780;
        foto_hacer();
        memset(mx.estudio, 0, sizeof mx.estudio), memset(&mx.salida, 0, sizeof mx.salida);
        for (c = 0; c < 3; c++)
            for (i = 0; i < 160; i++) {
                mx.estudio[0].m[MXL_BUS_AL + c][i] = envA[c][i], mx.estudio[0].m[MXL_BUS_BL + c][i] = envB[c][i];
                mx.salida.m[MXL_BUS_AL + c][i] = envA[c][i], mx.salida.m[MXL_BUS_BL + c][i] = envB[c][i];
            }
        memcpy(mf.estudio, mx.estudio, sizeof mx.estudio), memcpy(&mf.salida, &mx.salida, sizeof mx.salida);
        mxa_tic(&ax, &foto, &tic, &mx);
        if (n >= 700) {
            mxa_tic(&af, &foto, &tic, &mf);
            for (c = 0; c < 3; c++)
                for (i = 0; i < 160; i++) {
                    no0 += mx.salida.m[MXL_BUS_L + c][i] != 0;
                    dif_mez += mx.salida.m[MXL_BUS_L + c][i] != mf.salida.m[MXL_BUS_L + c][i] ||
                               mx.estudio[0].m[MXL_BUS_L + c][i] != mf.estudio[0].m[MXL_BUS_L + c][i];
                }
            dif_est += aux_distinto(&ax, &af) != 0;
        }
        /* la simulación: sus callbacks sobre búferes a cero (avanzan los punteros como la consola) */
        info_poner(ZBUF);
        sndAuxCallbackReverbHI(0, (SND_AUX_INFO*)gmem_host(INFO), REV1);
        memset(gmem_host(ZBUF), 0, 0x780);
        sndAuxCallbackDelay(0, (SND_AUX_INFO*)gmem_host(INFO), DEL1);
        memset(gmem_host(ZBUF), 0, 0x780);
    }
    printf("reencender (salto %d%s): apagado en el tic 450 y encendido en el 700 frente a uno recién creado en el 700: %u muestras de la mezcla y %u tics "
           "con el estado distintos (800 tics; mezcla no cero en %u muestras); memoria de los efectos suelta al apagar: %s\n",
           modo, mutante ? ", MUTANTE sin el reinicio" : "", dif_mez, dif_est, no0, mutante ? "no aplica" : libres ? "sí" : "NO");
    if (!mutante) {
        CHECK(dif_mez == 0 && dif_est == 0);
        CHECK(libres);
        CHECK(no0 > 10000);
    }
    mxa_cerrar(&ax), mxa_cerrar(&af);
    return dif_mez + dif_est;
}

/* 4: la respuesta al impulso con los parámetros del juego (informativa) */
static void respuesta(void) {
    static int32_t x[3][160];
    static double env[2000];
    unsigned n, i, primera = 0, pico_n = 0, rt = 0;
    double pico = 0;
    int32_t seco = 0;
    long long ecos[4] = {0};
    unsigned ecos_n[4] = {0}, ne = 0;

    heap_top = HEAP;
    rev_arranque(REV1);
    sndAuxCallbackPrepareReverbHI((SND_AUX_REVERBHI*)gmem_host(REV1));
    mxa_reverb_foto(&rh, gmem_host(REV1), 1);
    for (n = 0; n < 2000; n++) { /* 10 s */
        memset(x, 0, sizeof x);
        if (n == 0) x[0][0] = 1 << 24;
        mxa_reverb_tic(&rh, x[0], x[1], x[2]);
        env[n] = 0;
        for (i = 0; i < 160; i++) {
            double v = (double)x[0][i];
            if (n == 0 && i == 0) { seco = x[0][0]; continue; }
            if (!primera && x[0][i]) primera = n * 160 + i;
            env[n] += v * v;
        }
        if (env[n] > pico) pico = env[n], pico_n = n;
    }
    for (n = pico_n; n < 2000; n++)
        if (env[n] < pico * 1e-6) { rt = n; break; }
    printf("respuesta de la reverb HI (fn_800D01C4: tiempo 5 s, retardo previo 0,1 s, mezcla 0,5): seco %.4f; primer mojado en la muestra %u "
           "(%.1f ms); energía máxima en el tic %u; -60 dB a %.2f s del máximo (RT60)\n",
           seco / 16777216.0, primera, primera / 32.029, pico_n, rt ? (rt - pico_n) * 0.005 : -1.0);
    CHECK(primera >= 3199 && primera < 3199 + 2400); /* el retardo previo (pdt − 1 muestras: el anillo vuelve en (pdt − 1)·4) y una línea en serie */
    CHECK(rt != 0);
    /* el eco: un impulso en L, ecos a los tam tics y cada tam con feedback */
    del_arranque(DEL1);
    sndAuxCallbackPrepareDelay((SND_AUX_DELAY*)gmem_host(DEL1));
    mxa_eco_foto(&eh, gmem_host(DEL1), 1);
    for (n = 0; n < 400; n++) {
        memset(x, 0, sizeof x);
        if (n == 0) x[0][0] = 1 << 20;
        mxa_eco_tic(&eh, x[0], x[1], x[2]);
        for (i = 0; i < 160; i++)
            if (x[0][i] && ne < 4) ecos[ne] = x[0][i], ecos_n[ne++] = n * 160 + i;
    }
    printf("respuesta del eco (250/250/10 ms, feedback 45, salida 30): tam %u bloques; ecos en las muestras %u %u %u %u (%.1f ms el primero) "
           "con %.4f %.4f %.4f %.4f\n",
           eh.tam[0], ecos_n[0], ecos_n[1], ecos_n[2], ecos_n[3], ecos_n[0] / 32.029, ecos[0] / 1048576.0, ecos[1] / 1048576.0,
           ecos[2] / 1048576.0, ecos[3] / 1048576.0);
    CHECK(eh.tam[0] == 49 && ecos_n[0] == 49 * 160 && ecos_n[1] == 98 * 160 && ecos[0] == (1 << 20) * 38 / 128);
}

int main(int argc, char** argv) {
    BootState bs;
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    PPC_SET_NI(1); /* OSInit: PPCSetFpNonIEEEMode */
    gos_sonido_fijar(1);
    gos_musyx_fijar(1);
    DP(gu32, HOOKS)->v = gfn_guest_of((void*)t_malloc);
    DP(gu32, HOOKS + 4)->v = gfn_guest_of((void*)t_free);
    sndSetHooks(gmem_host(HOOKS));
    prueba_efecto(0);
    prueba_efecto(1);
    prueba_camino(0), prueba_camino(1), prueba_camino(2), prueba_camino(3); /* T9.14 (B): los modos del salto */
    respuesta();
    /* RKO (08/12/26 15:57) — T9.16a (B): reencender (salto 0 y 1) y el mutante sin el reinicio, que tiene que salir distinto */
    prueba_reencender(0, 0), prueba_reencender(1, 0);
    CHECK(prueba_reencender(1, 1) > 0);
    if (fails) fprintf(stderr, "mx_aux: %d fallos\n", fails);
    else printf("mx_aux: OK\n");
    return fails != 0;
}
