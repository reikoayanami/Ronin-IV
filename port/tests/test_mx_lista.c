/* RKO (20/11/26 01:25) — T8.16 (A): la lista de órdenes de la DSP de MusyX con fotos sintéticas (audio/mx_lista.h):
 *   - las órdenes de un tic completo (SETUP, PB_ADDR + cadena, PROCESS, MIX_AUXA/B, UPLOAD_LRS, SET_OPPOSITE_LR, MIX_AUXB_NOWRITE,
 *     OUTPUT, END) y un MORE en medio; el depop del SPB;
 *   - una voz que arranca en la subtrama 2 (state 0 + orden de actualización 7 = 1): arranca, ms_arranque 2, suena de 2 a 4;
 *   - la rampa de volumen (vDelta con el bit de rampa) sigue de un tic a otro sobre la copia de la DSP; sin el bit, delta 0; un v* que
 *     la CPU cambia (a 0) se toma de la foto;
 *   - el tono de una subtrama (0x53/0x54) se queda en la DSP al tic siguiente si la CPU no lo vuelve a escribir (changed & 8);
 *   - la envolvente por subtrama (0x32/0x33) y su avance de 32 muestras;
 *   - la parada por la envolvente (7 = 0 en la subtrama 4): ms_parada 4 y al tic siguiente, fuera de la cadena, no hay corte;
 *   - el re-arranque en el mismo hueco (changed[0] & 0x20) con la voz sonando: arranca y corta; la voz que desaparece sonando: corta;
 *   - una foto perdida: MXL_ERR_SALTO y las voces que seguían, mudas hasta que vuelven a arrancar;
 *   - la misma secuencia dos veces da lo mismo (determinista). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio/mx_lista.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

#define LISTA  0x80900000u
#define SPB0   0x80901000u
#define PBDIR  0x80902000u   /* PB de la voz v en PBDIR + v·0x100 */
#define PARCHE 0x80904000u   /* parche de la voz v en PARCHE + v·0x80 */
#define VOCES  0x80906000u
#define NV     4

static DspFoto foto;
static MxlTic tic, tic2;
static MxlEstado est, est2;

/* el estado sintético de la «RAM de consola» */
static uint16_t lista[1024];
static uint16_t pb[NV][98];
static uint16_t parche[NV][64];
static uint32_t changed0[NV];
static uint8_t estado[NV];   /* RKO (20/11/26 01:57) — T8.16 (R): DSPvoice.state (+240); 2 = sonando */
static uint16_t spb[27];

static void put16(uint8_t* p, uint16_t v) { p[0] = (uint8_t)(v >> 8); p[1] = (uint8_t)v; }
static void put32(uint8_t* p, uint32_t v) { put16(p, (uint16_t)(v >> 16)); put16(p + 2, (uint16_t)v); }

static void trozo(uint32_t tipo, uint32_t indice, uint32_t dir, const uint16_t* w, uint32_t n16) {
    DspColaTrozo* t = &foto.trozo[foto.n_trozos++];
    uint32_t i;
    t->tipo = tipo; t->indice = indice; t->dir = dir; t->bytes = n16 * 2; t->off = foto.bytes;
    for (i = 0; i < n16; i++) put16(foto.datos + foto.bytes + i * 2, w[i]);
    foto.bytes += n16 * 2;
}

/* arma la foto número n con lo que haya en lista/pb/parche/changed0/spb */
static void armar(uint64_t n) {
    uint32_t v, k, nu;
    memset(&foto, 0, sizeof foto);
    foto.numero = n;
    foto.tiempo = (int64_t)n * 202500;
    foto.lista = LISTA;
    trozo(DSP_TROZO_LISTA, 0, LISTA, lista, 1024);
    for (v = 0; v < NV; v++) trozo(DSP_TROZO_PB, v, PBDIR + v * 0x100, pb[v], 98);
    trozo(DSP_TROZO_SPB, 0, SPB0, spb, 27);
    {   /* dspVoice: 248 B por voz, changed[0] en +36 */
        DspColaTrozo* t = &foto.trozo[foto.n_trozos++];
        t->tipo = DSP_TROZO_VOCES; t->dir = VOCES; t->bytes = NV * 248; t->off = foto.bytes;
        memset(foto.datos + foto.bytes, 0, NV * 248);
        for (v = 0; v < NV; v++) put32(foto.datos + foto.bytes + v * 248 + 36, changed0[v]);
        for (v = 0; v < NV; v++) foto.datos[foto.bytes + v * 248 + 240] = estado[v]; /* RKO (20/11/26 01:57) — T8.16 (R) */
        foto.bytes += NV * 248;
    }
    for (v = 0; v < NV; v++) {
        for (k = 0, nu = 0; k < 5; k++) nu += pb[v][34 + k];
        if (nu) trozo(DSP_TROZO_PARCHE, v, PARCHE + v * 0x80, parche[v], nu * 2);
    }
}

/* la lista: un estudio con las voces vs[0..n) encadenadas (los next de los PB), y un MORE tras el SETUP */
static void hacer_lista(const int* vs, int n) {
    uint32_t i = 0, j;
    int k;
    memset(lista, 0, sizeof lista);
    lista[i++] = 0; lista[i++] = SPB0 >> 16; lista[i++] = (uint16_t)SPB0;
    lista[i++] = 13; lista[i++] = (LISTA + 0x180) >> 16; lista[i++] = (uint16_t)(LISTA + 0x180); lista[i++] = 0x40;   /* MORE */
    i = 0xC0;
    if (n > 0) {
        lista[i++] = 2; lista[i++] = (uint16_t)((PBDIR + vs[0] * 0x100) >> 16); lista[i++] = (uint16_t)(PBDIR + vs[0] * 0x100);
        lista[i++] = 3;
    }
    for (k = 0; k < NV; k++) pb[k][0] = pb[k][1] = 0;
    for (k = 0; k + 1 < n; k++) {
        pb[vs[k]][0] = (uint16_t)((PBDIR + vs[k + 1] * 0x100) >> 16);
        pb[vs[k]][1] = (uint16_t)(PBDIR + vs[k + 1] * 0x100);
    }
    lista[i++] = 4; lista[i++] = 0x8095; lista[i++] = 0; lista[i++] = 0x8095; lista[i++] = 0x0280;
    lista[i++] = 5; lista[i++] = 0x8096; lista[i++] = 0; lista[i++] = 0x8096; lista[i++] = 0x0280;
    lista[i++] = 6; lista[i++] = 0x8097; lista[i++] = 0;
    lista[i++] = 17; lista[i++] = 0x8098; lista[i++] = 0;
    lista[i++] = 9; lista[i++] = 0x8097; lista[i++] = 0;
    lista[i++] = 14; lista[i++] = 0x8098; lista[i++] = 0; lista[i++] = 0x8099; lista[i++] = 0x1234;
    lista[i++] = 15;
    for (j = 0; j < NV; j++) {
        pb[j][39] = (uint16_t)((PARCHE + j * 0x80) >> 16);
        pb[j][40] = (uint16_t)(PARCHE + j * 0x80);
    }
}

static void sin_parches(int v) { memset(&pb[v][34], 0, 5 * 2); }
static void parche_en(int v, int s, const uint16_t* pares, int npares, int* pos) {
    int k;
    pb[v][34 + s] = (uint16_t)(pb[v][34 + s] + npares);
    for (k = 0; k < npares * 2; k++) parche[v][(*pos)++] = pares[k];
}

static const MxlVoz* buscar(const MxlTic* t, int v) {
    int i;
    for (i = 0; i < t->n_voces; i++)
        if (t->voz[i].indice == v) return &t->voz[i];
    return NULL;
}

/* la secuencia de 7 tics; devuelve en t el último y comprueba por el camino si chk */
static void secuencia(MxlEstado* e, MxlTic* t, int chk) {
    const MxlVoz* z;
    int vs[2], pos;
    uint16_t p7[2] = {7, 1};

    mxl_iniciar(e);
    memset(pb, 0, sizeof pb); memset(parche, 0, sizeof parche); memset(changed0, 0, sizeof changed0); memset(spb, 0, sizeof spb);
    memset(estado, 2, sizeof estado); /* RKO (20/11/26 01:57) — T8.16 (R) */
    spb[0] = 0xFFFF; spb[1] = 0xFF00; spb[2] = 0x0014;   /* depop L: -256, delta 20 */

    /* tic 1: la voz 1 arranca en la subtrama 2 (ADPCM con bucle, ratio 1.0, L/R a 1000 sin rampa, envolvente 0x4000) */
    vs[0] = 1; hacer_lista(vs, 1);
    pb[1][7] = 0; pb[1][6] = 0x3; pb[1][9] = 1000; pb[1][11] = 1000; pb[1][83] = 1; pb[1][84] = 0;
    pb[1][55] = 1; pb[1][56] = 0; pb[1][61] = 0x0010; pb[1][62] = 0x0042; pb[1][57] = 0x0010; pb[1][58] = 0x0002; pb[1][59] = 0x0011;
    pb[1][60] = 0x0000; pb[1][80] = 0x27; pb[1][50] = 0x4000; pb[1][51] = 0; pb[1][63] = 0x0800; pb[1][64] = (uint16_t)-0x0400;
    sin_parches(1); pos = 0; parche_en(1, 2, p7, 1, &pos);
    armar(1);
    CHECK(mxl_tic(e, &foto, t) == 0);
    if (chk) {
        CHECK(t->errores == 0);
        CHECK(t->n_estudios == 1 && t->estudio[0].activo && t->estudio[0].n_voces == 1);
        CHECK(t->estudio[0].aux_a && t->estudio[0].aux_b && t->estudio[0].maestro && !t->estudio[0].dpl2);
        CHECK(t->estudio[0].main_dir == 0x80970000u && t->salida_dir == 0x80991234u && t->surround_dir == 0x80980000u);
        CHECK(t->estudio[0].depop_inicio[MXL_BUS_L] == -256 && t->estudio[0].depop_delta[MXL_BUS_L] == 20);
        z = buscar(t, 1);
        CHECK(z && z->en_cadena && z->arranca && z->ms_arranque == 2 && !z->corta && !z->muda);
        CHECK(z && !z->ms[0].suena && !z->ms[1].suena && z->ms[2].suena && z->ms[3].suena && z->ms[4].suena);
        CHECK(z && z->ms[2].ratio == 0x10000u && z->ms[2].buses == 0x3 && z->ms[2].vol[MXL_BUS_L].v0 == 1000 &&
              z->ms[2].vol[MXL_BUS_L].delta == 0);
        CHECK(z && z->fuente.dir_actual == 0x00100042u && z->fuente.dir_bucle == 0x00100002u && z->fuente.dir_fin == 0x00110000u &&
              z->fuente.bucle == 1 && z->fuente.ps == 0x27 && z->fuente.coef[0] == 0x800 && z->fuente.coef[1] == -0x400);
    }

    /* tic 2: rampa de L/R (+10 por muestra, bit 0x8), tono nuevo en la subtrama 3 y envolvente con delta por subtrama */
    pb[1][7] = 1;   /* lo que dejó la CPU (no importa: la voz ya suena en la DSP) */
    pb[1][6] = 0xB; pb[1][10] = 10; pb[1][12] = 10;
    sin_parches(1); pos = 0;
    { uint16_t pr[4] = {0x53, 2, 0x54, 0x8000}; parche_en(1, 3, pr, 2, &pos); }
    { uint16_t pe[4] = {0x32, 0x5000, 0x33, (uint16_t)-16}; parche_en(1, 4, pe, 2, &pos); }
    pb[1][50] = 0x4000; pb[1][51] = 8;
    armar(2);
    CHECK(mxl_tic(e, &foto, t) == 0);
    if (chk) {
        z = buscar(t, 1);
        CHECK(t->errores == 0);
        CHECK(z && !z->arranca && !z->corta && z->ms[0].suena);
        CHECK(z && z->ms[0].vol[MXL_BUS_L].v0 == 1000 && z->ms[0].vol[MXL_BUS_L].delta == 10 && z->ms[1].vol[MXL_BUS_L].v0 == 1320 &&
              z->ms[4].vol[MXL_BUS_R].v0 == 1000 + 4 * 320);
        CHECK(z && z->ms[2].ratio == 0x10000u && z->ms[3].ratio == 0x28000u && z->ms[4].ratio == 0x28000u);
        CHECK(z && z->ms[0].env.v0 == 0x4000 && z->ms[0].env.delta == 8 && z->ms[1].env.v0 == 0x4000 + 256 &&
              z->ms[4].env.v0 == 0x5000 && z->ms[4].env.delta == -16);
        CHECK(z && z->n_parches == 4);
    }

    /* tic 3: sin rampa (bit 0x8 fuera): el volumen se queda donde lo dejó la DSP; el tono sigue en 2.5 (la CPU no escribe ratio); la
     * envolvente acaba: 7 = 0 en la subtrama 4 */
    pb[1][6] = 0x3; pb[1][10] = 0; pb[1][12] = 0;
    pb[1][11] = 0;   /* la CPU pone vR a 0 (salCheckVolErrorAndResetDelta con destino 0): la copia de la DSP lo toma */
    sin_parches(1); pos = 0;
    { uint16_t p0[2] = {7, 0}; parche_en(1, 4, p0, 1, &pos); }
    armar(3);
    CHECK(mxl_tic(e, &foto, t) == 0);
    if (chk) {
        z = buscar(t, 1);
        CHECK(z && z->ms[0].vol[MXL_BUS_L].v0 == 1000 + 5 * 320 && z->ms[0].vol[MXL_BUS_L].delta == 0);
        CHECK(z && z->ms[0].vol[MXL_BUS_R].v0 == 0);
        CHECK(z && z->ms[0].ratio == 0x28000u);
        CHECK(z && z->ms[3].suena && !z->ms[4].suena && z->ms_parada == 4);
    }

    /* tic 4: la voz 1 ya no está (paró sola: no hay corte); arranca la 2 sonando desde la subtrama 0, y la 3 */
    vs[0] = 2; vs[1] = 3; hacer_lista(vs, 2);
    sin_parches(1); sin_parches(2); sin_parches(3);
    pb[2][7] = 1; pb[2][6] = 0x3; pb[2][9] = 500; pb[2][83] = 1;
    pb[3][7] = 1; pb[3][6] = 0x3; pb[3][9] = 600; pb[3][83] = 1;
    armar(4);
    CHECK(mxl_tic(e, &foto, t) == 0);
    if (chk) {
        CHECK(buscar(t, 1) == NULL);
        z = buscar(t, 2);
        CHECK(z && z->arranca && z->ms_arranque == 0 && z->ms[0].suena);
        CHECK(t->estudio[0].n_voces == 2 && t->voz[t->estudio[0].voces[0]].indice == 2 && t->voz[t->estudio[0].voces[1]].indice == 3);
    }

    /* tic 5: la 2 se re-arranca en su hueco (0x20) y la 3 desaparece sonando */
    vs[0] = 2; hacer_lista(vs, 1);
    changed0[2] = 0x20; pb[2][9] = 700;
    armar(5);
    CHECK(mxl_tic(e, &foto, t) == 0);
    changed0[2] = 0;
    if (chk) {
        z = buscar(t, 2);
        CHECK(z && z->arranca && z->corta && z->ms[0].vol[MXL_BUS_L].v0 == 700);
        z = buscar(t, 3);
        CHECK(z && !z->en_cadena && z->corta && !z->ms[0].suena);
    }

    /* tic 7 (la 6 se pierde): la 2 sigue en la cadena → muda; tic 8: sigue muda; tic 9: re-arranca (0x20) → vuelve a sonar */
    armar(7);
    CHECK(mxl_tic(e, &foto, t) == 0);
    if (chk) {
        z = buscar(t, 2);
        CHECK((t->errores & MXL_ERR_SALTO) && z && z->muda && z->corta && !z->ms[0].suena && !z->ms[4].suena);
    }
    armar(8);
    CHECK(mxl_tic(e, &foto, t) == 0);
    if (chk) {
        z = buscar(t, 2);
        CHECK(!(t->errores & MXL_ERR_SALTO) && z && z->muda && !z->corta);
    }
    changed0[2] = 0x20;
    armar(9);
    CHECK(mxl_tic(e, &foto, t) == 0);
    changed0[2] = 0;
    if (chk) {
        z = buscar(t, 2);
        CHECK(z && !z->muda && z->arranca && !z->corta && z->ms[0].suena);
    }
    /* RKO (20/11/26 01:57) — T8.16 (R): la envolvente acaba (VoiceDone): 7 = 0 en la subtrama 3 y salDeactivateVoice en el mismo tic (DSPvoice.state
     * = 0 en la foto); en el tic siguiente la voz vuelve a la cadena SIN el corte 0x20 (salActivateVoice sobre una voz inactiva): arranca */
    estado[2] = 0;
    sin_parches(2); pos = 0;
    { uint16_t p0[2] = {7, 0}; parche_en(2, 3, p0, 1, &pos); }
    armar(10);
    CHECK(mxl_tic(e, &foto, t) == 0);
    if (chk) {
        z = buscar(t, 2);
        CHECK(z && !z->arranca && z->ms[2].suena && !z->ms[3].suena && z->ms_parada == 3);
    }
    estado[2] = 2;
    sin_parches(2);
    armar(11);
    CHECK(mxl_tic(e, &foto, t) == 0);
    if (chk) {
        z = buscar(t, 2);
        CHECK(z && z->arranca && !z->corta && z->ms[0].suena);
    }
}

int main(void) {
    secuencia(&est, &tic, 1);
    secuencia(&est2, &tic2, 0);
    CHECK(memcmp(&tic, &tic2, sizeof tic) == 0 && memcmp(&est, &est2, sizeof est) == 0);
    /* una foto sin lista */
    memset(&foto, 0, sizeof foto);
    foto.numero = 1;
    mxl_iniciar(&est);
    CHECK(mxl_tic(&est, &foto, &tic) == -1);
    if (fails) {
        fprintf(stderr, "mx_lista: %d fallos\n", fails);
        return 1;
    }
    printf("mx_lista: bien\n");
    return 0;
}
