/* RKO (20/11/26 01:20) — T8.16 (B): LA SÍNTESIS DE CADA VOZ Y LA MEZCLA del renderizador AX del host (port/src/audio/mx_voz.c; ADR 007,
 * decisiones técnicas 7 y 9). Con el estado de cada voz y de cada estudio que da A (audio/mx_lista.h: MxlTic), las muestras de cada
 * subtrama de 1 ms (32 muestras a 32 029 Hz; 5 subtramas = el tic de 5 ms = 160 muestras = el bloque de 0x280 B de la AI DMA de
 * hw_dolphin.c) mezcladas en los 9 buses de la DSP de MusyX: L, R, S, y los envíos a los auxiliares A (L/R/S) y B (L/R/S). Interno del módulo de audio, C99, sin hilos ni reloj.
 *
 * DETERMINISTA E IGUAL EN LA VITA: todo en ENTEROS (s16 las muestras y los volúmenes, s32 los acumuladores; como la DSP, que es de coma
 * fija de 16 bits con acumuladores de 40). Nada de coma flotante (ni fma, ni el modo de redondeo del host), los desplazamientos a la
 * derecha de un negativo con suelo explícito (mxv_asr) y los desbordes de u16 como la DSP (envueltos), no por el C del host.
 *
 * LA CADENA DE UNA VOZ (por muestra de salida; el orden del microcódigo de MusyX, ver abajo: acelerador → SRC → envolvente → filtro →
 * mezcla):
 *  1. EL ACELERADOR (lectura de la ARAM del host, la que mantiene C): direcciones como las del _PB que escribe salBuildCommandList:
 *     - ADPCM (format 0): en NIBBLES. Si (cur & 15) == 0, el byte de cabecera de la trama (cur >> 1) es el nuevo pred_scale y cur += 2;
 *       luego el nibble cur (alto si cur es par), con signo, y la muestra
 *           s = sat16( nib·2^(ps & 15) + ((1024 + c[ps>>4][0]·yn1 + c[ps>>4][1]·yn2) >> 11) )   (>> con suelo; c en s16)
 *       yn2 = yn1, yn1 = s. Es la fórmula del acelerador de la DSP de GC (la de los decodificadores DSP-ADPCM: AxioDL hw_pc_decode.c,
 *       vgmstream, Dolphin Accelerator.cpp —GPL, solo leído—): igual a (nib·2^ps·2048 + 1024 + Σ) >> 11, porque nib·2^ps·2048 es
 *       múltiplo de 2048. El gain del _PB no entra en ADPCM (MusyX lo pone a 0).
 *     - PCM16 (format 0x0A): en MUESTRAS de 16 bits (big-endian en la ARAM): s = sat16((x·gain) >> 11); MusyX pone gain 0x800 → x.
 *     - PCM8 (format 0x19): en BYTES: s = sat16(x8·gain); MusyX pone gain 0x100 → x8 << 8.
 *     - otro formato: 0 (y avanza igual; se cuenta en MxvVoz.raros).
 *     Tras leer la muestra de la dirección cur: si cur == end (end es INCLUSIVO: la última muestra, como la calcula salBuildCommandList),
 *     cur = loop y el contexto de bucle: pred_scale = loop_pred_scale siempre, y yn1/yn2 = loop_yn1/loop_yn2 si loopType == 0 (muestra
 *     normal; con 1, stream o virtual, la historia sigue, como el backend de PC de AxioDL); si no, cur + 1. SIN BUCLE (loopFlag 0) es
 *     igual: MusyX apunta loop al búfer de ceros de la ARAM (dspARAMZeroBuffer) y es la CPU la que para la voz (posHi ≥ length); la DSP
 *     sigue leyendo ceros. Lo que cae fuera de la ARAM del host lee 0 (se cuenta en raros).
 *  2. EL REMUESTREO (srcSelect): historia de 4 muestras h[0..3] (las last_samples del _PB; h[3] la más nueva) y fracción de 16 bits;
 *     la relación es ratioHi:ratioLo en 16.16 (muestras de entrada por muestra de salida). Por muestra de salida: primero la salida, luego
 *     frac += ratio y, por cada unidad entera, la siguiente muestra del acelerador entra en la historia.
 *     - 0, POLIFASE DE 4 TAPS con la TABLA PROPIA (decisión 9: la ROM de la DSP no se usa): mx_voz_tabla.inc, generada por
 *       tools/musyx/tabla_src.py: 256 fases (frac >> 8), una tabla por coefSelect (0-2; MusyX usa 1 por defecto), Q14 con cada fase sumando
 *       exactamente 16384, y = sat16((Σ c[t]·h[t] + 8192) >> 14). La salida cae entre h[1] y h[2] (con la salida antes de meter la
 *       muestra nueva: 3 muestras de retardo a relación 1; con la tabla 2 y relación 1,0, las muestras exactas). Kaiser β = 5 / 7,1 / 5
 *       sobre un sinc de corte fc = 0,5 / 0,75 / 1,0 de la Nyquist de la entrada; la respuesta medida, en la cabecera del guion
 *       (--medir): SINAD ≥ 62 dB con un seno de 1 kHz a relaciones 0,5-2; rechazo de imágenes ≥ 47 dB en [0,9;1,1]·Fin.
 *       RKO (22/11/26 21:31) — T8.18 (D): la tabla 1 (la de GNT4) con β = 7,1, ajustado a la respuesta medida de la tabla de Dolphin (con β = 5
 *       faltaban agudos de 8 a 13 kHz); por qué y cómo, en tools/musyx/tabla_src.py.
 *     - 1, LINEAL: y = h[1] + ((h[2] - h[1])·frac >> 16) (el mismo punto que la polifase).
 *     - 2, NINGUNO: cada muestra de salida es la siguiente del acelerador (entra también en la historia; la relación no cuenta).
 *  3. LA ENVOLVENTE (_PBVE): e = sat16((y·env_k) >> 15) con env_k = (u16)(env.v0 + k·env.delta) SIN SIGNO en la muestra k (0-31) de
 *     la subtrama (la rampa la calcula A, MxlVozMs.env: lo que escribe adsrHandle, inicio de la subtrama y delta por muestra = delta por
 *     ms >> 21).
 *  4. EL FILTRO (lpf.flag): un polo sobre la salida de la envolvente, e = sat16((e·a0 + yn1·b0) >> 15), yn1 = e, a0 y b0 sin signo.
 *     GNT4 no lo usa nunca (censo de T8.13 y de B en T8.16).
 *  5. LA MEZCLA: para cada bus con su bit en MxlVozMs.buses (de mixerCtrl), bus[i] += (e·vol_k) >> 15 con vol_k = (u16)(v0 + k·delta)
 *     (MxlVozMs.vol[]: A pone delta 0 si el bus no tiene su bit de rampa). Lo último que dejó en cada bus queda en MxvVoz.ultimo[] (el
 *     dpop.a* que la DSP de verdad escribiría en el _PB para que la CPU haga el depop; aquí lo usa el host: mxv_depop_*). DPL2 (0x4000)
 *     no se usa en GNT4 (el estudio es STD): se mezcla como STD.
 * Los volúmenes de la mezcla se multiplican como s16 (0x7FFF = 1,0; MusyX no pasa de 0x7FFF).
 *
 * LO QUE SALE DEL MICROCÓDIGO de MusyX 2.0.3 (libs/musyx/.../dsp_import.c; desensamblado de A en T8.16, tools/musyx/dsp_dis.py; el
 * _PB se copia a la DMEM 0x0B80): por subtrama (bucle de 5 en 0x02F8-0x042D) aplica las órdenes de actualización (0x0303), el SRC según
 * srcSelect (tabla 0x0D0A; la polifase en 0x069E: pide al acelerador ((frac + 32·ratio) >> 16) muestras, filtra 4 taps con la historia
 * last_samples y la fracción de entrada, salida primero; fase = (frac >> 9), 128 fases de la ROM de coeficientes, suelo y saturación
 * con SET40; srcSelect 2 en 0x0835: 32 muestras del acelerador tal cual), la envolvente (rampa v0 + k·δ en 0x032F, guardada sin
 * saturar; producto CON SIGNO (MUL/MULMV: el SET15 solo afecta a MULX; R, 20/11/26 01:57) y M2, suelo y saturación en 0x0359), el filtro (0x039A, si lpf.flag) y la
 * mezcla con tres llamadas por mixerCtrl (bits 0-3 → tabla 0x0C9A, bits 4-8 → 0x0CAA, bits 9-13 → 0x0CCA), que saltan a rutinas de la
 * ROM de la DSP (0x80E7, 0x81F9, 0x8282…; no están en el microcódigo y la ROM no se usa: los redondeos de la MEZCLA no se pueden ver;
 * aquí suelo de >> 15). Al acabar devuelve dirección, contexto del ADPCM y last_samples al _PB, y en dpop.aL/aR (0x0BA9/0x0BAC) lo último
 * de cada bus. El remuestreo es propio por decisión (la tabla propia de 256 fases con redondeo). Lo exacto que importa bit a bit es el
 * ADPCM (el acelerador, hardware): comprobado con 5067 muestras reales. Lo demás se compara de forma espectral con Dolphin (T8.18). */
#ifndef PORT_AUDIO_MX_VOZ_H
#define PORT_AUDIO_MX_VOZ_H

#include <stdint.h>

#include "audio/mx_lista.h"

#define MXV_HZ   32029u /* la DSP de MusyX: AISetDSPSampleRate(32 kHz) de AIInit = 54 MHz / 1686 (os/ai.h) */
#define MXV_MS   32u    /* muestras por subtrama de 1 ms (MXL_MUESTRAS_MS) */
#define MXV_SUB  5u     /* subtramas por tic (MXL_MS) */
#define MXV_TIC  160u   /* muestras por tic de 5 ms (DMA_BUFFER_LEN 0x280 / 4 de hw_dolphin.c) */

/* los 9 buses (el orden de MXL_BUS_*: L, R, S, AL, AR, AS, BL, BR, BS) */
#define MXV_BUSES MXL_BUSES

/* los acumuladores de un tic: 9 buses × 160 muestras (s32; la salida a s16 la satura quien mezcla, mxv_a_s16) */
typedef struct MxvBuses {
    int32_t m[MXV_BUSES][MXV_TIC];
} MxvBuses;

/* LA FUENTE DE UNA VOZ del lado de la DSP: lo que la DSP avanza y devolvería al _PB (y en el port no vuelve: decisión 7). Al arrancar
 * se carga de MxlVoz.fuente; después solo la avanza B (de la foto se toman cada tic el bucle, el fin y el contexto de bucle, que la CPU
 * puede cambiar en los streams). */
typedef struct MxvVoz {
    /* el acelerador (_PBADDR, _PBADPCM, _PBADPCMLOOP, _PB.loopType) */
    uint8_t formato;     /* MXL_FMT_* */
    uint8_t bucle;       /* loopFlag (informativo: sin bucle, loop apunta al búfer de ceros y se lee igual) */
    uint8_t tipo_bucle;  /* 0 muestra, 1 stream/virtual */
    uint8_t conocida;    /* 1 = arrancó con una foto que vimos (si no, en silencio y sin avanzar) */
    uint32_t cur, loop, end;
    int16_t coef[8][2];
    uint16_t gain;
    uint16_t ps;
    int16_t yn1, yn2;
    uint16_t loop_ps;
    int16_t loop_yn1, loop_yn2;
    /* el remuestreo (_PBSRC) */
    uint16_t frac;       /* currentAddressFrac */
    int16_t hist[4];     /* last_samples (hist[3] la más nueva) */
    /* el filtro (_PBLPF.yn1) */
    int16_t lpf_yn1;
    /* lo que deja la mezcla (dpop.a*, en el orden de bus): la contribución de la última muestra mezclada a cada bus, y los buses
     * que recibían la voz en esa subtrama */
    int16_t ultimo[MXV_BUSES];
    uint16_t ultimo_buses;
    /* contadores informativos (no cambian el sonido): vueltas por el fin de la muestra, lecturas fuera de la ARAM o de formato raro */
    uint32_t fines, raros;
} MxvVoz;

/* la ARAM del host (de C): base y bytes; lo que cae fuera lee 0 */
typedef struct MxvAram {
    const uint8_t* m;
    uint32_t bytes;
} MxvAram;

/* EL DEPOP DEL HOST, por estudio (la mitad del de MusyX que necesita la vuelta de la DSP: hostDPopSum de DSPstudioinfo). La DSP de
 * verdad escribe dpop.a* en el _PB y, al cortar una voz, HandleDepopVoice los suma a hostDPopSum (con tope ±0x7FFFFF, solo los buses de
 * mixerCtrl); cada tic DoDepopFade los convierte en un arranque y un delta por muestra (delta = -suma/160 con tope ±20, 0 si
 * |suma| < 160) que la DSP suma al bus desde el _SPB. En el port la DSP no escribe la RAM (los dpop de la foto valen 0), así que lo
 * hace el host con MxvVoz.ultimo[]. */
typedef struct MxvDepop {
    int32_t suma[MXV_BUSES];
} MxvDepop;

/* EL MEZCLADOR ENTERO (≈ 50 KB; del llamador: estático o en el montón del host): las fuentes de las 64 voces, el depop y los buses de
 * cada estudio, y la salida del tic. */
typedef struct MxvMezcla {
    MxvVoz voz[MXL_VOCES];
    MxvDepop depop[MXL_ESTUDIOS];
    MxvBuses estudio[MXL_ESTUDIOS]; /* lo que mezcló cada estudio en el último tic (con su depop) */
    MxvBuses salida;                /* la suma de los estudios maestros (L/R/S y los envíos A/B, que se quedan para T8.17) */
    uint64_t tics, voces_ms;        /* informativos */
} MxvMezcla;

/* a cero (todas las voces desconocidas y calladas) */
void mxv_iniciar(MxvMezcla* m);

/* EL TIC: con el tic interpretado por A (mxl_tic), los depop de las voces que se cortan, el arranque de las que arrancan, las 5
 * subtramas de cada voz en su estudio (en el orden de la cadena), el depop de cada estudio, y la salida = la suma de los estudios con
 * SETUP que son maestros (o, si ninguno lo es, de todos: un solo estudio STD en GNT4). Determinista. */
void mxv_tic(MxvMezcla* m, const MxlTic* t, const MxvAram* aram);

/* --- las piezas (para las pruebas y por si C las quiere sueltas) --- */
/* carga la fuente de una voz que arranca (MxlVoz.arranca: el _PB entero de la CPU) */
void mxv_voz_arrancar(MxvVoz* v, const MxlFuente* f);
/* LA SÍNTESIS de una subtrama: suma a b las 32 muestras de la subtrama sub (0-4) de la voz (si ms->suena; si no, nada) y avanza su
 * fuente. */
void mxv_voz_ms(MxvVoz* v, const MxlVozMs* ms, const MxvAram* aram, MxvBuses* b, unsigned sub);
/* El acelerador solo (el ADPCM bit a bit): la siguiente muestra de la voz desde v->cur, avanzando dirección, pred_scale, historia y
 * bucle. */
int16_t mxv_acelerador(MxvVoz* v, const MxvAram* aram);
/* Un nibble ADPCM con los coeficientes y la historia dados (la fórmula de 1.). */
int16_t mxv_adpcm_nibble(unsigned nib, unsigned ps, const int16_t coef[8][2], int16_t* yn1, int16_t* yn2);
/* el remuestreo de una muestra de salida desde la historia (src 1 lineal; cualquier otro, la polifase con la tabla coef_sel) */
int16_t mxv_src(const int16_t h[4], uint16_t frac, unsigned src, unsigned coef_sel);
/* una voz que se corta: suma su ultimo[] de los buses que recibía (como HandleDepopVoice, con su tope) y lo pone a 0 */
void mxv_depop_voz(MxvDepop* d, MxvVoz* v);
/* el tic de un estudio: suma a cada bus el desvanecimiento de DoDepopFade (arranque = suma, delta por muestra) y avanza la suma */
void mxv_depop_tic(MxvDepop* d, MxvBuses* b);
/* un bus a s16 saturado; n muestras con paso «paso» en out (2 = estéreo intercalado) */
void mxv_a_s16(const int32_t* bus, unsigned n, int16_t* out, unsigned paso);

/* el suelo de x / 2^n (n 0-31) sin depender del >> del compilador con negativos */
static inline int32_t mxv_asr(int32_t x, unsigned n) {
    return x >= 0 ? (int32_t)((uint32_t)x >> n) : (int32_t)~(~(uint32_t)x >> n);
}

#endif
