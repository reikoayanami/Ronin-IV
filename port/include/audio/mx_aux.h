/* RKO (20/11/26 07:03) — T8.17 (A): LOS AUXILIARES DE MUSYX EN EL HOST (port/src/audio/mx_aux.c; ADR 007, decisión técnica 7): la reverb HI del
 * auxiliar A y el eco (delay) del auxiliar B que GNT4 instala en el estudio 0 (code_800cf300.c, fn_800D01C4: sndAuxCallbackPrepareReverbHI,
 * sndAuxCallbackPrepareDelay y sndSetAuxProcessingCallbacks; fn_800D0010, la orden SEQ 0x0C: sndAuxCallbackUpdateSettingsReverbHI a mitad de
 * partida). Interno del módulo de audio (efectos.c y las pruebas), C99, sin hilos ni reloj: con las mismas fotos, las mismas muestras.
 *
 * ---- El camino en la consola (salBuildCommandList, salHandleAuxProcessing, snd_handle_irq y el microcódigo) ----
 * Tic N (5 ms; f = salAuxFrame en ese tic, 0-2; el estudio tiene auxA[3]/auxB[3], búferes de 0x780 B = L, R, S de 160 s32 big-endian):
 *   1. la DSP (la lista de este tic, tras PROCESS): MIX_AUXA (µc 0x509) ESCRIBE por DMA los buses AL/AR/AS del estudio (DRAM 0x400, 960
 *      palabras) en auxA[f] y luego (0x57A) LEE auxA[(f + 1) % 3] por trozos de 0xC0 B y lo SUMA a los buses L/R/S (DRAM 0x000: suma de
 *      40 bits con SET40; al guardar la parte media satura a 0x7FFF/0x8000 si no cabe en 32 bits, la baja va tal cual). MIX_AUXB (0x51D),
 *      igual con BL/BR/BS (0x7C0) y auxB. Después UPLOAD_LRS, la salida, etc. (B).
 *   2. la CPU, en el mismo tic y después de mandar la lista (snd_handle_irq: salCtrlDsp → salHandleAuxProcessing): si el estudio está
 *      activo (state 1), el callback del auxiliar A sobre auxA[(f + 2) % 3] (el que la DSP escribió en el tic N − 1), en el sitio; el del B
 *      solo en estudios STD (type 0). Luego salAuxFrame = f + 1.
 *   ⇒ un envío del tic N − 1 pasa por el efecto en el tic N y VUELVE a la mezcla (L/R/S del estudio) en el tic N + 1: 2 tics = 320 muestras a
 *     32 029 Hz = 10 ms después. Los tres búferes empiezan a cero (salActivateStudio).
 * En el port la DSP virtual no escribe nada: la simulación ejecuta los callbacks sobre búferes a cero (decisión 7). Lo que hace el efecto
 * con muestras lo hace este módulo, con SU estado (líneas de retardo, filtros) y los PARÁMETROS DE LA COPIA: salCtrlDsp copia a la foto el
 * DSPstudioinfo (trozo DSP_TROZO_ESTUDIO) y la estructura «user» de cada auxiliar (DSP_TROZO_AUX: SND_AUX_REVERBHI o SND_AUX_DELAY) justo
 * antes de salHandleAuxProcessing, así que la foto N trae lo que verá el callback del tic N.
 *
 * ---- El estado de los efectos ----
 * La simulación avanza los punteros de la reverb y del eco igual que la consola (no dependen de las muestras) y deja a 0 los valores de las
 * líneas (búferes a cero). mxa_tic toma de la foto los parámetros (coeficientes ya calculados por ReverbHICreate: combCoef con el pow de MSL,
 * allPassCoeff, damping, level, crosstalk, preDelayTime; currentSize/Feedback/Output del eco) y COMPRUEBA que los punteros de la foto
 * (inPoint/outPoint de las 18 líneas y preDelayPtr de la reverb; currentPos del eco) y los parámetros son los que el host tiene tras sus
 * propios tics: si no (sndAuxCallbackUpdateSettings* / ReverbHIModify entre dos tics, que vuelve a crear las líneas a cero; o una foto
 * perdida), el efecto del host vuelve a empezar desde la foto con las líneas a cero, como la consola tras Modify («reinicios»).
 *
 * ---- La aritmética (bit a bit la del C de la simulación, comprobado en ctest «mx_aux») ----
 *  - la reverb HI: port/src/musyx/reverb.c (desde el asm de GNT4): DoCrossTalk (ps_mul + ps_sum0 + fctiw al par) y HandleReverb (160
 *    muestras, simple precisión: fmadds/fnmsubs con un solo redondeo, fmuls, fadds, fctiwz), con FPSCR.NI = 1 (lo que deja OSInit: lo que
 *    no llega a 2^-126 antes de redondear es ±0). Aquí con aritmética propia en doble + redondeo a simple, sin fma de la libm ni contracción
 *    (-ffp-contract=off): el producto de dos float es exacto en doble, así que da lo mismo en x86 y en la Vita (la fma de la newlib no vale).
 *  - el eco: port/src/musyx/delay_fx.c (AxioDL MIT, comprobado contra el asm), en enteros: (s32)((u32)x·fb) >> 7.
 * Ningún estado global; la memoria de cada efecto (≈ 330-500 KB) se reserva al verlo por primera vez (mxa_cerrar la libera).
 *
 * RKO (06/12/26 17:35) — T9.14 (B): EL SALTO (decisión del usuario 24/11/26: saltar la reverb/eco sin envíos SOLO si sale bit a bit). Un callback
 * cuyo búfer de entrada (los envíos del tic anterior) es todo 0 y cuyo efecto está «quieto» no se calcula: solo avanzan los punteros (lo único
 * que cambia en ese caso), y el estado y la salida quedan EXACTAMENTE como si se hubiera calculado. «Quieto»:
 *  - el eco (enteros): los tam bloques de cada canal a 0 (0·fb >> 7 = 0: entra 0, sale 0). Se sabe sin recorrerlos: tras cada tic calculado con
 *    la entrada a 0 se mira el bloque recién escrito (160 s32 por canal) y se cuentan los bloques a 0 seguidos (cero[]); tras Create/Modify, todos.
 *  - la reverb (coma flotante): las 18 líneas, el retardo previo, lastOutput y lpLastout con TODOS sus bits a 0 (+0,0: un −0 no vale), contado
 *    igual (tras un tic calculado con la entrada a 0, las 160 posiciones recién escritas de cada línea), y además «fija»: la primera vez que se
 *    cumple con unos parámetros, el tic SE CALCULA y solo si deja la salida a 0 y el estado otra vez quieto se marca fija (con todo a +0 el tic
 *    no depende de los punteros —solo eligen qué +0 se lee—, así que lo que dio una vez lo da siempre con esos parámetros: así quedan cubiertos
 *    los −0 de fnmsubs, una amortiguación negativa o el FZ del host, sin razonarlos uno a uno; la diafonía NaN/±Inf, que convierte la
 *    entrada 0 en 0x80000000 antes de la reverb, no cuenta como entrada a 0: hallazgo 1 de R, T9.14). Un
 *    Create/Modify (mxa_reverb_foto con las líneas a cero) quita la marca si cambia algún parámetro (longitudes, coeficientes, nivel,
 *    amortiguación, diafonía, retardo previo; las direcciones y los punteros no cuentan).
 * Las cuentas de quietud (cero[], fija) van detrás del estado en cada estructura: NO son estado del efecto (la prueba de la sombra compara
 * hasta ahí). Modos (SCON4_AUDIO_AUX_SALTO; opción salto= del pase M): 0 = sin salto (lo de antes), 1 = con salto (por defecto), 2 = con salto
 * y con SOMBRA (otro estado del efecto, siempre calculado, con la misma entrada: tras cada callback se compara el estado entero y la salida bit
 * a bit; cuenta sombra_distintos), 3 = MUTANTE (salta con la entrada a 0 sin mirar el estado; con sombra: tiene que salir distinto),
 * 4 y 5 = MUTANTES de la cola (con sombra): dan por «a cero» lo que aún no lo es —reverb |v| < 1e-30 (4) o < 1,0 (5), eco |v| ≤ 1 (4) o ≤ 4
 * (5)— y saltan sin la marca fija: la sombra tiene que verlo distinto. */
#ifndef PORT_AUDIO_MX_AUX_H
#define PORT_AUDIO_MX_AUX_H

#include <stdint.h>

#include "audio/mx_lista.h"
#include "audio/mx_voz.h"
#include "os/dsp_cola.h"

#define MXA_TIC          160u   /* muestras por canal y tic */
#define MXA_LINEA_MAX    4096u  /* floats de una línea de la reverb (GNT4: ≤ 0x91D + 2 = 2335; lbl_802229C0) */
#define MXA_PREVIO_MAX   3200u  /* el retardo previo: ≤ 0,1 s · 32 000 (rv_rango de ReverbHICreate) */
#define MXA_ECO_BLOQUES  512u   /* bloques de 160 del eco por canal (GNT4: 49, 49 y 1 = 250, 250 y 10 ms) */

/* el estado de una reverb HI del host (el _SND_REVHI_WORK de la consola con sus líneas en la memoria del host) */
typedef struct MxaReverb {
    /* de la foto (los parámetros y el estado de los punteros, en bytes como en la consola) */
    int32_t in[18], out[18], len[18];     /* AP[0..8] y C[0..8] (el orden de _SND_REVHI_WORK) */
    uint32_t dir_linea[18];               /* inputs (identifican la línea: Modify las vuelve a reservar) */
    float coef_ap, comb[9], level, damping, crosstalk;
    int32_t previo;                       /* preDelayTime (muestras) */
    uint32_t dir_previo[3];               /* preDelayLine */
    int32_t pos_previo[3];                /* preDelayPtr − preDelayLine (bytes) */
    uint8_t desactivada;                  /* tempDisableFX */
    /* del host: los valores */
    float last[18];                       /* lastOutput de cada línea */
    float lp[3];                          /* lpLastout */
    float linea[18][MXA_LINEA_MAX];
    float linea_previo[3][MXA_PREVIO_MAX];
    /* RKO (06/12/26 17:35) — T9.14 (B): las cuentas del salto (NO son estado del efecto; van al final: la sombra compara hasta cero) */
    uint32_t cero[18];                    /* escrituras seguidas a +0 de cada línea (≥ len/4: la línea entera a +0) */
    uint32_t cero_previo[3];              /* lo mismo del retardo previo (≥ previo) */
    uint8_t fija;                         /* con estos parámetros, un tic quieto con la entrada a 0 deja el estado quieto y la salida a 0 */
} MxaReverb;

/* el estado de un eco del host (SND_AUX_DELAY con sus búferes en la memoria del host) */
typedef struct MxaEco {
    uint32_t tam[3], pos[3], fb[3], salida[3]; /* currentSize/Pos/Feedback/Output de la foto (pos: el del host tras sus tics) */
    uint32_t dir[3];                      /* left/right/sur (identifican los búferes) */
    int32_t buf[3][MXA_ECO_BLOQUES * MXA_TIC];
    uint32_t cero[3];                     /* RKO (06/12/26 17:35) — T9.14 (B): bloques seguidos escritos a 0 (≥ tam: el canal entero a 0; no es estado) */
} MxaEco;

/* un auxiliar (A o B) de un estudio */
typedef struct MxaAux {
    uint8_t visto;                        /* la DSP lo ha mezclado alguna vez (hay búferes) */
    uint8_t tipo;                         /* DSP_AUX_* del último callback visto */
    uint8_t efecto_ok;                    /* el estado del efecto vale (si no, se toma de la siguiente foto con las líneas a cero) */
    uint32_t user;                        /* dirección de consola de la estructura del callback */
    uint32_t dir[3];                      /* auxA[0..2] / auxB[0..2] del estudio */
    int32_t buf[3][3][MXA_TIC];           /* los tres búferes de 0x780 B: [búfer][L R S][muestra] */
    MxaReverb* reverb;                    /* según tipo (reservado al primer uso) */
    MxaEco* eco;
    MxaReverb* sombra_reverb;             /* RKO (06/12/26 17:35) — T9.14 (B): la sombra (modos 2 y 3 del salto): el efecto siempre calculado */
    MxaEco* sombra_eco;
} MxaAux;

typedef struct MxaCuentas {
    uint64_t tics, envios, vueltas, callbacks, reinicios, sin_estudio, efecto_raro, sin_memoria, dir_desconocida, dpl2, saturados;
    uint64_t muestras_envio_no0, muestras_vuelta_no0;
    int64_t pico_envio, pico_vuelta;      /* |valor| más grande enviado / devuelto */
    /* RKO (06/12/26 17:35) — T9.14 (B): el salto. cb_efecto = callbacks que llegan a calcular el efecto (reverb o eco); cb_cero = de ellos, con
     * la entrada a 0; saltados = los que no se calculan; fijas = marcas «fija» puestas; tics_con_cb / tics_saltados = tics con algún callback
     * de efecto / con todos saltados; sombra_cb / sombra_distintos = callbacks comparados con la sombra / con el estado o la salida distintos */
    uint64_t cb_efecto, cb_cero, saltados, fijas, tics_con_cb, tics_saltados, sombra_cb, sombra_distintos;
} MxaCuentas;

typedef struct MxaEstado {
    MxaAux aux[MXL_ESTUDIOS][2];          /* [estudio][0 A, 1 B] */
    int apagado;                          /* 1 = sin auxiliares (SCON4_AUDIO_AUX=0): no se suma la vuelta ni se hace el efecto */
    int salto;                            /* RKO (06/12/26 17:35) — T9.14 (B): 0-3 (arriba); mxa_iniciar lo toma de SCON4_AUDIO_AUX_SALTO (1 sin ella) */
    MxaCuentas c;
} MxaEstado;

/* a cero; apagado = 1 para no hacer nada (opción del port, no la de la consola) */
void mxa_iniciar(MxaEstado* a, int apagado);
/* libera la memoria de los efectos */
void mxa_cerrar(MxaEstado* a);
/* RKO (08/12/26 15:57) — T9.16a (B): apaga (1) o enciende (0) los auxiliares EN CALIENTE («sonido reducido» del menú de la Vita, au_fx_sin_aux). Si cambia,
 * los auxiliares quedan como recién iniciados (mxa_iniciar: sin la memoria de los efectos, búferes a cero; el salto y las cuentas se quedan): al volver a
 * encender, el estado y la salida son bit a bit los de un MxaEstado recién creado en ese tic (test_mx_aux, «reencender») */
void mxa_apagar(MxaEstado* a, int apagado);
/* RKO (06/12/26 17:35) — T9.14 (B): cambia el modo del salto (0-5; otro valor = 1). Olvida lo que se sabía de la quietud (empieza a contar). */
void mxa_salto(MxaEstado* a, int modo);
/* EL TIC, justo DESPUÉS de mxv_tic(m, t, …) con la misma foto f (la que interpretó mxl_tic en t): para cada estudio activo con MIX_AUXA/B,
 * guarda los envíos (m->estudio[s] AL/AR/AS, BL/BR/BS) en el búfer que escribe la DSP, suma a L/R/S de m->estudio[s] y de m->salida (si
 * ese estudio entra en la salida: la regla de mxv_tic) el búfer que lee, y hace el callback de la CPU (reverb HI o eco con los parámetros
 * de la foto) sobre el tercero. Determinista. */
void mxa_tic(MxaEstado* a, const DspFoto* f, const MxlTic* t, MxvMezcla* m);

/* --- las piezas (pruebas) --- */
/* toma de una SND_AUX_REVERBHI big-endian (0x1E0 B, tal cual en la RAM de consola) los parámetros y los punteros; con reiniciar, las líneas,
 * lastOutput y lpLastout a 0. Devuelve 1 si la foto coincide con el estado del host (mismos punteros y parámetros), 0 si no. -1 si la
 * estructura no vale (longitudes fuera de MXA_LINEA_MAX / MXA_PREVIO_MAX: el efecto se apaga). */
int mxa_reverb_foto(MxaReverb* r, const uint8_t* user, int reiniciar);
/* el callback de la reverb (ReverbHICallback): l, r, s de 160 s32, en el sitio */
void mxa_reverb_tic(MxaReverb* r, int32_t* l, int32_t* rr, int32_t* s);
/* lo mismo con una SND_AUX_DELAY big-endian (0x60 B) */
int mxa_eco_foto(MxaEco* e, const uint8_t* user, int reiniciar);
void mxa_eco_tic(MxaEco* e, int32_t* l, int32_t* r, int32_t* s);

#endif
