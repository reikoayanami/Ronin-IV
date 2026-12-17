/* RKO (06/12/26 17:36) — T9.14 (A): el remuestreo 48 043 → 48 000 y el control de deriva del dispositivo propio (audio/salida_disp.h). Funciones
 * puras, sin estado global (el estado va en la estructura de quien llama): las usa el hilo del dispositivo de salida.c y las prueba
 * test_salida_disp con un reloj simulado. Código propio (nada copiado de SDL ni de otros). */
#include "audio/salida_disp.h"

#include <math.h>
#include <string.h>

#define HZ_ENTRADA 48043u /* el juego: 54 MHz / 1124 */

/* ---------------------------------------------------------------------------------------------------------- remuestreo ---- */
void au_rem_iniciar(AuRemuestreo* r) { memset(r, 0, sizeof *r); }

uint64_t au_rem_paso(double razon) {
    /* 2^32 · 48 043 / 48 000 · razón, redondeado (razón en [0,995, 1,005]: el paso cabe de sobra en 33 bits) */
    double p = 4294967296.0 * (double)HZ_ENTRADA / (double)AU_DISP_HZ * razon;
    return (uint64_t)(p + 0.5);
}

uint32_t au_rem_necesita(const AuRemuestreo* r, uint32_t n, uint64_t paso) {
    /* cada salida avanza la fase un paso; cada vez que pasa de 1 entra una muestra nueva */
    return (uint32_t)((r->fase + (uint64_t)n * paso) >> 32);
}

static int16_t sat16(int64_t v) { return (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v); }

/* Catmull-Rom entre p1 y p2 con t en Q16: p1 + t·(c + t·(b + t·a)) / 2, con a = 3(p1 − p2) + p3 − p0, b = 2p0 − 5p1 + 4p2 − p3, c = p2 − p0 */
static int16_t cubica(int32_t p0, int32_t p1, int32_t p2, int32_t p3, int64_t t) {
    int64_t a = 3 * (int64_t)(p1 - p2) + p3 - p0;
    int64_t b = 2 * (int64_t)p0 - 5 * (int64_t)p1 + 4 * (int64_t)p2 - p3;
    int64_t c = (int64_t)p2 - p0;
    int64_t v = ((a * t) >> 16) + b;
    v = ((v * t) >> 16) + c;
    v = (v * t) >> 16;
    return sat16((int64_t)p1 + (v >> 1));
}

void au_rem_hacer(AuRemuestreo* r, const int16_t* ent, int16_t* sal, uint32_t n, uint64_t paso) {
    uint32_t i;

    for (i = 0; i < n; i++) {
        int64_t t = (int64_t)(r->fase >> 16); /* Q16 */
        sal[2 * i] = cubica(r->h[0][0], r->h[1][0], r->h[2][0], r->h[3][0], t);
        sal[2 * i + 1] = cubica(r->h[0][1], r->h[1][1], r->h[2][1], r->h[3][1], t);
        r->fase += paso;
        while (r->fase >= (1ull << 32)) { /* entra una muestra: la historia corre una posición */
            r->fase -= 1ull << 32;
            memmove(r->h[0], r->h[1], sizeof r->h[0] * 3);
            r->h[3][0] = ent[0], r->h[3][1] = ent[1];
            ent += 2;
        }
    }
}

/* -------------------------------------------------------------------------------------------------- control de deriva ---- */
void au_deriva_iniciar(AuDeriva* d) {
    d->media = -1, d->integral = 0;
    d->razon = d->razon_min = d->razon_max = 1.0;
}

/* El PI de la sincronía de SDL de salida.c (sdl_sincronizar), escrito con dt: la media móvil del nivel con constante de ≈ 1,07 s (la de 1/64 por
 * foto a 59,94 Hz), el error en segundos frente al objetivo + media foto (el productor mete de foto en foto, ≈ 801 muestras: medido a una
 * hora cualquiera, el nivel medio está media foto por encima del mínimo), proporcional 0,05 e integral 0,025 (la integral, en ±0,2 s·s), y la
 * razón en 1 ± 0,005. */
double au_deriva_paso(AuDeriva* d, double nivel, double objetivo, double dt) {
    double err, c, a;

    if (dt <= 0) return d->razon;
    if (d->media < 0) d->media = nivel;
    else {
        a = 1.0 - exp(-dt / 1.0678);
        d->media += (nivel - d->media) * a;
    }
    err = (d->media - (objetivo + 400.0)) / (double)HZ_ENTRADA;
    d->integral += err * dt;
    if (d->integral > 0.2) d->integral = 0.2;
    if (d->integral < -0.2) d->integral = -0.2;
    c = err * 0.05 + d->integral * 0.025;
    if (c > 0.005) c = 0.005;
    if (c < -0.005) c = -0.005;
    d->razon = 1.0 + c;
    if (d->razon < d->razon_min) d->razon_min = d->razon;
    if (d->razon > d->razon_max) d->razon_max = d->razon;
    return d->razon;
}

/* RKO (11/12/26 10:54) — T9.19 (C): ------------------------------------------------------------------------ estirado del tiempo (WSOLA) ---- */
/* Ver audio/salida_disp.h. Un PASO: con el solape guardado (mid, O muestras: la cola del paso anterior que aún no ha sonado) se busca en ent[0, W)
 * el desplazamiento cuyo trozo de O muestras mejor encaja (correlación normalizada en mono, de 4 en 4 y luego ±3 de 1 en 1, muestreando de 2 en 2);
 * la salida del paso es el fundido mid → ent[off, off + O) y luego ent[off + O, off + S − O) tal cual; el solape nuevo, ent[off + S − O, off + S);
 * la entrada avanza tempo · (S − O) (con la parte fraccionaria acumulada). Sin solape (el primer paso), off = 0 y sin fundido. */
void au_est_iniciar(AuEstirar* e, uint32_t s, uint32_t o, uint32_t w) {
    if (s > AU_EST_SEC_MAX) s = AU_EST_SEC_MAX;
    if (s < 256) s = 256;
    if (o > AU_EST_SOL_MAX) o = AU_EST_SOL_MAX;
    if (o * 2 >= s) o = s / 4;
    if (o < 16) o = 16;
    if (w + s > AU_EST_CAP / 2) w = AU_EST_CAP / 2 - s;
    e->s = s, e->o = o, e->w = w;
    e->n_ent = e->n_sal = e->i_sal = e->i_mid = 0;
    e->fin_mid = 0, e->con_mid = 0, e->drenando = 0;
    e->frac = 0;
    e->pasos = 0;
}

uint32_t au_est_libre(const AuEstirar* e) { return AU_EST_CAP - e->n_ent; }

void au_est_meter(AuEstirar* e, const int16_t* pcm, uint32_t n) {
    if (n > AU_EST_CAP - e->n_ent) n = AU_EST_CAP - e->n_ent;
    memcpy(e->ent + 2 * e->n_ent, pcm, (size_t)n * 4u);
    e->n_ent += n;
}

uint32_t au_est_guardado(const AuEstirar* e) { return e->n_ent + (e->n_sal - e->i_sal); }

/* correlación normalizada (mono = L + R) de mid con ent[off, off + O), muestreando de 2 en 2 */
static float est_corr(const AuEstirar* e, uint32_t off) {
    const int16_t* x = e->ent + 2 * off;
    float c = 0, en = 1e-3f;
    uint32_t j;

    for (j = 0; j < e->o; j += 2) {
        float m = (float)e->mid[2 * j] + (float)e->mid[2 * j + 1];
        float v = (float)x[2 * j] + (float)x[2 * j + 1];
        c += m * v;
        en += v * v;
    }
    return c / sqrtf(en);
}

/* RKO (11/12/26 11:29) — T9.19 (C): la búsqueda gruesa (desplazamientos de 4 en 4) con la señal en mono float diezmada de 4 en 4, una sola conversión
 * por paso y la energía deslizante: ≈ 8 veces menos trabajo que est_corr en cada candidato (en la PSTV costaba casi un bloque por paso). El afinado
 * (±3) sigue con est_corr entero. */
static uint32_t est_buscar(AuEstirar* e) {
    const uint32_t o4 = e->o / 4 ? e->o / 4 : 1, nc = (e->w + 3) / 4, nb = nc + o4;
    uint32_t i, k, off, mejor = 0, a, b;
    float mc = -3.4e38f, en = 1e-3f;

    for (i = 0; i < o4; i++) e->bm[i] = (float)e->mid[8 * i] + (float)e->mid[8 * i + 1];
    for (i = 0; i < nb && 4 * i < e->n_ent; i++) e->be[i] = (float)e->ent[8 * i] + (float)e->ent[8 * i + 1];
    for (; i < nb; i++) e->be[i] = 0;
    for (i = 0; i < o4; i++) en += e->be[i] * e->be[i];
    for (k = 0; k < nc; k++) {
        const float* x = e->be + k;
        float c = 0;
        for (i = 0; i < o4; i++) c += e->bm[i] * x[i];
        c /= sqrtf(en);
        if (c > mc) mc = c, mejor = 4 * k;
        en += x[o4] * x[o4] - x[0] * x[0];
        if (en < 1e-3f) en = 1e-3f;
    }
    if (mejor >= e->w) mejor = e->w ? e->w - 1 : 0;
    mc = est_corr(e, mejor); /* en la escala del afinado */
    a = mejor >= 3 ? mejor - 3 : 0;
    b = mejor + 3 < e->w ? mejor + 3 : (e->w ? e->w - 1 : 0);
    for (off = a; off <= b; off++) {
        float c;
        if (off == mejor) continue;
        c = est_corr(e, off);
        if (c > mc) mc = c, mejor = off;
    }
    return mejor;
}

static int est_paso(AuEstirar* e, double tempo) {
    uint32_t off = 0, j, k = 0, salto;
    const uint32_t s = e->s, o = e->o;

    if (e->n_ent < s + e->w) return 0;
    if (e->con_mid) {
        off = est_buscar(e);
        for (j = 0; j < o; j++, k++) { /* fundido lineal: mid baja, la entrada sube */
            int32_t f = (int32_t)((j << 15) / o);
            e->sal[2 * k] = (int16_t)(((int32_t)e->mid[2 * j] * (32768 - f) + (int32_t)e->ent[2 * (off + j)] * f) >> 15);
            e->sal[2 * k + 1] = (int16_t)(((int32_t)e->mid[2 * j + 1] * (32768 - f) + (int32_t)e->ent[2 * (off + j) + 1] * f) >> 15);
        }
    } else {
        memcpy(e->sal, e->ent, (size_t)o * 4u), k = o;
    }
    memcpy(e->sal + 2 * k, e->ent + 2 * (off + o), (size_t)(s - 2 * o) * 4u);
    k += s - 2 * o;
    memcpy(e->mid, e->ent + 2 * (off + s - o), (size_t)o * 4u);
    e->con_mid = 1;
    e->n_sal = k, e->i_sal = 0;
    if (tempo < 0.05) tempo = 0.05;
    if (tempo > 1.2) tempo = 1.2;
    e->frac += tempo * (double)(s - o);
    salto = (uint32_t)e->frac;
    e->frac -= salto;
    if (salto > e->n_ent) salto = e->n_ent;
    e->fin_mid = (int32_t)(off + s) - (int32_t)salto;
    memmove(e->ent, e->ent + 2 * salto, (size_t)(e->n_ent - salto) * 4u);
    e->n_ent -= salto;
    e->pasos++;
    return 1;
}

uint32_t au_est_sacar(AuEstirar* e, int16_t* sal, uint32_t n, double tempo) {
    uint32_t h = 0;

    while (h < n) {
        uint32_t q;
        if (e->i_sal == e->n_sal && !est_paso(e, tempo)) break;
        q = e->n_sal - e->i_sal;
        if (q > n - h) q = n - h;
        memcpy(sal + 2 * h, e->sal + 2 * e->i_sal, (size_t)q * 4u);
        e->i_sal += q, h += q;
    }
    return h;
}

uint32_t au_est_drenar(AuEstirar* e, int16_t* sal, uint32_t n) {
    uint32_t h = 0, q;

    if (!e->drenando) { /* la entrada ya sonada (hasta el final del solape) fuera, una vez */
        uint32_t t = e->con_mid && e->fin_mid > 0 ? (uint32_t)e->fin_mid : 0;
        if (t > e->n_ent) t = e->n_ent;
        memmove(e->ent, e->ent + 2 * t, (size_t)(e->n_ent - t) * 4u);
        e->n_ent -= t;
        e->drenando = 1, e->i_mid = 0;
    }
    q = e->n_sal - e->i_sal; /* lo que queda del paso */
    if (q > n) q = n;
    memcpy(sal, e->sal + 2 * e->i_sal, (size_t)q * 4u);
    e->i_sal += q, h += q;
    if (e->con_mid && h < n) { /* el solape */
        q = e->o - e->i_mid;
        if (q > n - h) q = n - h;
        memcpy(sal + 2 * h, e->mid + 2 * e->i_mid, (size_t)q * 4u);
        e->i_mid += q, h += q;
        if (e->i_mid == e->o) e->con_mid = 0;
    }
    if (!e->con_mid && h < n) { /* la entrada, tal cual */
        q = e->n_ent < n - h ? e->n_ent : n - h;
        memcpy(sal + 2 * h, e->ent, (size_t)q * 4u);
        memmove(e->ent, e->ent + 2 * q, (size_t)(e->n_ent - q) * 4u);
        e->n_ent -= q, h += q;
    }
    return h;
}
