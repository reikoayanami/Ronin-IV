/* RKO (20/11/26 01:20) — T8.16 (A): LA LISTA DE ÓRDENES DE LA DSP DE MUSYX Y EL ESTADO DE CADA VOZ, MS A MS (port/src/audio/mx_lista.c).
 *
 * De una foto de la cola de la DSP (os/dsp_cola.h: la lista de órdenes, los _PB, los _SPB, el array dspVoice y los datos de parche de un tic
 * de 5 ms, copiados por salCtrlDsp tras salBuildCommandList) al estado de cada voz y de cada estudio en las 5 subtramas de 1 ms del tic, lo
 * que haría el microcódigo de MusyX en la DSP. Lo usan la síntesis y la mezcla (B, audio/mx_voz.h) y el hilo del host (C, salida.c). Sin
 * hilos, sin reloj, sin memoria dinámica: con las mismas fotos en el mismo orden, el mismo resultado (el WAV repetible). C99, del host:
 * NUNCA lee la RAM de consola (solo la foto) ni escribe en ella.
 *
 * ---- El modelo: el PB de la DSP es de los dos ----
 * En la consola la CPU y la DSP comparten el _PB de cada voz en la RAM: la CPU lo escribe en salBuildCommandList y la DSP, en cada PROCESS,
 * lo lee, mezcla 5 ms y DEVUELVE a la RAM lo que ha avanzado (posición, historia del ADPCM, fracción y últimas muestras del SRC, volúmenes
 * tras las rampas, la envolvente, los dpop de las salidas, lpf.yn1). En el port la DSP virtual no devuelve nada, así que el PB de la foto
 * solo tiene lo que escribe la CPU; mx_lista lleva por cada voz SU copia «del lado de la DSP» (MxlEstado.pb) y en cada tic le aplica solo
 * lo que la CPU ha escrito de verdad en ese tic, con las reglas de salBuildCommandList (port/src/musyx/hw_dspctrl.c):
 *   - ARRANQUE (la voz estaba en STARTING): la CPU escribe el PB entero (dirección actual, bucle y fin, formato, coeficientes, historia y
 *     ganancia del ADPCM, fracción y últimas muestras del SRC a 0, filtro, volúmenes con deltas a 0, mixerCtrl, state) → la copia de la DSP
 *     se sustituye por el PB de la foto. Cómo se sabe (la foto no lleva el estado de antes de la lista): la voz está en la cadena de PB de
 *     este tic y (no estaba en la del tic anterior, o changed[0] & 0x20 —salActivateVoice sobre una voz activa marca el corte 0x20, y una voz
 *     en la cadena con 0x20 solo puede ser una que arranca: si no, salBuildCommandList la desactiva—).
 *   - VOZ QUE YA SUENA: la CPU escribe siempre srcSelect/coefSelect (solo si changed 0x100/0x80, pero el valor de la foto es el bueno),
 *     mixerCtrl, los 9 vDelta*, src.ratio, ve.currentVolume/currentDelta (adsrHandle en block_186, cada tic), update.updNum, next, lpf
 *     flag/a0/b0, itd.target*, el bucle de los streams (adpcmLoop.loop_pred_scale, endAddress de las virtuales): esos campos se toman de la
 *     foto. lpf.yn1 = 0 solo con changed[0] & 0x400. Los volúmenes v* son de la DSP (ella los rampa y los devuelve); la CPU solo los pone
 *     a 0 en salCheckVolErrorAndResetDelta (destino 0 y |d| < 32): se toman de la foto cuando cambian respecto a la foto anterior. La
 *     posición, la historia del ADPCM, el SRC y los dpop son solo de la DSP (mx_lista no los toca: la síntesis de B los lleva).
 *   - CORTE (HandleDepopVoice: muerte, postBreak, el corte 0x20 del re-arranque, los ciclos): la voz deja de sonar al principio del tic y lo
 *     que quedaba en cada salida pasa al depop del estudio. En el port los dpop del PB y de las sumas del estudio son SIEMPRE 0 (los devuelve
 *     la DSP), así que el depop lo hace el host (B) con sus propias últimas muestras: mx_lista solo dice qué voz se corta y cuándo.
 *
 * ---- Las órdenes (u16, big-endian, en dspCmdList; salBuildCommandList las escribe así) ----
 *   0  SETUP            dirHi dirLo           empieza un estudio: su _SPB (depop: 9 × (inicioHi, inicioLo, delta)). Abre MxlEstudio.
 *   1  DL_AND_VOL_MIX   dirHi dirLo vol volA volB   mezcla el búfer principal (de la trama anterior) de otro estudio en este, con 3
 *                                         volúmenes (entradas de estudio; GNT4 no las usa: se anotan y no se mezclan, T8.17).
 *   2  PB_ADDR          dirHi dirLo           el primer _PB de la cadena del estudio; los siguientes, por pb.nextHi/Lo (0 = fin).
 *   3  PROCESS                                mezcla las voces de la cadena (5 ms, 160 muestras a 32 029 Hz) en los búferes del estudio.
 *   4  MIX_AUXA         escHi escLo leeHi leeLo   el auxiliar A: escribe los buses AL/AR/AS en auxA[salAuxFrame] y lee auxA[(salAuxFrame
 *                                         + 1) % 3] (la DSP lo escribió hace dos tics y el callback del juego lo procesó en el tic anterior)
 *                                         y lo suma a los buses L/R/S del estudio (µc 0x509 + 0x57A; RKO 20/11/26 07:10 — T8.17 (A): audio/mx_aux.h).
 *   5  MIX_AUXB         escHi escLo leeHi leeLo   lo mismo con el auxiliar B y BL/BR/BS (µc 0x51D; el callback, solo en estudios STD).
 *   16 MIX_AUXB_LR      escHi escLo leeHi leeLo   auxiliar B en DPL2 (con salFrame / salFrame ^ 1).
 *   6  UPLOAD_LRS       dirHi dirLo           sube L/R/S del estudio al búfer principal (main[salFrame]).
 *   17 SET_OPPOSITE_LR  dirHi dirLo           dspSurround (búfer de 0x280 B: L/R de la salida, 160 + 160 s32).
 *   9  MIX_AUXB_NOWRITE dirHi dirLo           por cada estudio maestro: su principal se suma a la salida.
 *   18 COMPRESSOR       0x8000 10 tabHi tabLo     el compresor (dspCompressorOn; GNT4 no lo enciende).
 *   13 MORE             dirHi dirLo           el trozo siguiente de la lista (sigue la lectura allí; el tamaño va en el u16 [3] del MORE).
 *   14 OUTPUT           surHi surLo destHi destLo   la salida final al búfer de la AI DMA (dest).
 *   15 END                                    fin.
 *   Cualquier otro valor: MXL_ERR_ORDEN y se deja de leer la lista (lo leído vale).
 *
 * ---- Las órdenes de actualización (update / patchData, una lista por voz) ----
 * pb.update.updNum[s] = cuántos pares (desplazamiento en u16 dentro del _PB, valor) aplica la DSP al principio de la subtrama s (0-4),
 * leídos seguidos desde pb.update.dataHi/Lo (los de la subtrama 0 primero). salBuildCommandList emite: 7 (state: 1 = empieza a sonar en
 * la subtrama de arranque singleOffset, 0 = para: la envolvente acabó), 10/12/24/14/16/26/18/20/22 (los vDelta* a 0: fin de una rampa
 * corta de salCheckVolErrorAndResetDelta), 0x53/0x54 (src.ratioHi/Lo: el tono por ms), 0x32/0x33 (ve.currentVolume/currentDelta: la
 * envolvente por ms). mx_lista aplica cualquier desplazamiento < 98 (los demás: MXL_ERR_PARCHE).
 *
 * ---- Una subtrama (1 ms = 32 muestras) en la DSP, como la modela mx_lista ----
 *   1. aplica las órdenes de actualización de la subtrama;
 *   2. si state == 1 la voz suena: 32 muestras de la fuente (posición/SRC/ratio: B), por la envolvente y por cada bus activo de mixerCtrl
 *      con su volumen; en la muestra k (0-31) de la subtrama: volumen = v0 + k·delta y envolvente = e0 + k·edelta (16 bits con vuelta);
 *   3. al final, la DSP deja v = v0 + 32·delta en cada bus con rampa (bits 0x8 L/R/S, 0x40 AuxA L/R, 0x100 AuxA S, 0x800 AuxB L/R,
 *      0x2000 AuxB S) y e = e0 + 32·edelta; los volúmenes sin rampa no cambian.
 *   Un bus sin su bit en mixerCtrl (0x1 L, 0x2 R, 0x4 S, 0x10 AL, 0x20 AR, 0x80 AS, 0x200 BL, 0x400 BR, 0x1000 BS) no recibe nada.
 *   Si la voz no suena (state 0), nada avanza (ni la fuente ni los volúmenes).
 *
 * ---- Lo que dice el microcódigo (RKO 20/11/26 01:31 — T8.16 (A)) ----
 * dsp_import.c 2.0.3 (igual byte a byte al del DOL de G4NJDA en 0x21DB00), desensamblado con tools/musyx/dsp_dis.py (direcciones en palabras):
 *   - el bucle de órdenes (0x0066): lee la orden, 0-0x13 (si no, correo 0xBAAD y HALT) y salta por la tabla de la IRAM 0x0C86: SETUP 0x118,
 *     DL_AND_VOL_MIX 0x1D4, PB_ADDR 0x252, PROCESS 0x2F8, MIX_AUXA 0x509, MIX_AUXB 0x51D, UPLOAD_LRS 0x1FB, MIX_AUXB_NOWRITE 0x1F5, MORE 0x23F,
 *     OUTPUT 0x531, END 0x570, MIX_AUXB_LR 0xD8A, SET_OPPOSITE_LR 0x20B, COMPRESSOR 0x082 (7, 8, 10-12 y 19 existen y salBuildCommandList no
 *     las emite);
 *   - SETUP (0x118) trae el _SPB y LLENA los 9 búferes de bus del estudio (160 s32 cada uno, en la DRAM 0x000, 0x140, 0x280, 0x400, 0x540,
 *     0x680, 0x7C0, 0x900, 0xA40: L R S AL AR AS BL BR BS) con la rampa del depop: bus[n] = inicio + n·delta (32 bits);
 *   - PB_ADDR (0x252) trae el PB (0xC4 B a la DRAM 0x0B80), sus datos de parche (0x80 B a 0x03C0), elige el SRC por srcSelect (tabla 0x0D0A:
 *     0x69E, 0x753, 0x7FD), los coeficientes por coefSelect (0x0D0D: ROM 0x1000/0x1200/0x1400, no se usan: decisión 9) y los mezcladores por
 *     mixerCtrl & 0xF (0x0C9A), (>> 4) & 0x1F (0x0CAA) y >> 9 (0x0CCA);
 *   - PROCESS (0x2F8), por cada PB de la cadena, 5 veces: aplica las updNum[s] órdenes de actualización (0x303-0x30B: PB[desp] = valor, seguidas
 *     desde 0x03C0); si state != 1 salta al final de la subtrama (0x310 → 0x40E: nada suena ni avanza salvo los punteros de bus); si suena:
 *     SRC de 32 muestras, la envolvente (0x31E: e0 + k·delta, devuelve e0 + 32·delta), el filtro (0x39B, con lpf.flag), los tres mezcladores
 *     (0x3C0: llaman a la ROM 0x80E7/0x81F9/0x8282, que escriben las rampas y los dpop —la última muestra por bus, 0x0BA9…—), el ITD (±1 por
 *     subtrama hacia el objetivo); los punteros de bus avanzan 32 muestras (0x40E). Al acabar, el PB vuelve ENTERO a la RAM (0x446, a currHi/Lo)
 *     y sigue por nextHi/Lo (0 = vuelve al bucle de órdenes).
 */
#ifndef PORT_AUDIO_MX_LISTA_H
#define PORT_AUDIO_MX_LISTA_H

#include <stdint.h>

#include "os/dsp_cola.h"

#define MXL_MS          5u    /* subtramas por tic */
#define MXL_MUESTRAS_MS 32u   /* muestras por subtrama (a 32 029 Hz: 160 por tic de 5 ms) */
#define MXL_VOCES       64u   /* voces de la DSP como mucho (salNumVoices; GNT4 usa 32) */
#define MXL_ESTUDIOS    8u
#define MXL_PB_U16      98u   /* el _PB: 196 B */
#define MXL_SPB_U16     27u   /* el _SPB: 54 B */

/* los 9 buses de una voz y de un estudio, en el orden de _SPB y DSPhostDPop */
enum { MXL_BUS_L, MXL_BUS_R, MXL_BUS_S, MXL_BUS_AL, MXL_BUS_AR, MXL_BUS_AS, MXL_BUS_BL, MXL_BUS_BR, MXL_BUS_BS, MXL_BUSES };

/* formato de la muestra (pb.addr.format) */
enum { MXL_FMT_ADPCM = 0x00, MXL_FMT_PCM16 = 0x0A, MXL_FMT_PCM8 = 0x19 };

/* errores de un tic (MxlTic.errores, bits); el tic se interpreta igual hasta donde se pueda */
enum {
    MXL_ERR_RECORTADA = 1u << 0,  /* la foto venía recortada (algún trozo no cupo) */
    MXL_ERR_ORDEN     = 1u << 1,  /* orden desconocida o la lista se sale de su trozo: se deja de leer */
    MXL_ERR_PB        = 1u << 2,  /* un PB de la cadena no está en la foto, o la cadena da vueltas */
    MXL_ERR_PARCHE    = 1u << 3,  /* datos de parche ausentes o desplazamiento fuera del PB */
    MXL_ERR_VOCES     = 1u << 4,  /* la foto no trae el array dspVoice (no se ven los re-arranques ni el reinicio del filtro) */
    MXL_ERR_SALTO     = 1u << 5,  /* la foto no es la siguiente a la anterior (perdida): las voces que seguían se callan */
    MXL_ERR_SIN_FIN   = 1u << 6,  /* la lista no acaba en END */
};

/* un volumen o la envolvente en una subtrama: en la muestra k (0-31), (uint16_t)(v0 + k·delta) */
typedef struct MxlRampa {
    uint16_t v0;
    int16_t delta;   /* por muestra; 0 si el bus no tiene rampa en esta subtrama */
} MxlRampa;

/* una voz en una subtrama */
typedef struct MxlVozMs {
    uint8_t suena;         /* state == 1 tras las actualizaciones de la subtrama: la DSP la mezcla en este ms */
    uint8_t src_select;    /* pb.srcSelect: 0 polifase de 4 taps, 1 lineal, 2 sin SRC (una muestra por salida) */
    uint8_t coef_select;   /* pb.coefSelect: juego de coeficientes del polifase (B decide con su tabla propia) */
    uint8_t lpf_on;        /* pb.lpf.flag */
    uint16_t mixer_ctrl;   /* pb.mixerCtrl de la subtrama (bits arriba) */
    uint16_t buses;        /* bit b = el bus b recibe la voz (de mixerCtrl) */
    uint32_t ratio;        /* src.ratioHi:ratioLo, 16.16 (avance de la fuente por muestra de salida) */
    uint16_t lpf_a0, lpf_b0;
    MxlRampa vol[MXL_BUSES]; /* volumen de cada bus (v0 del bus aunque no reciba; delta 0 sin rampa) */
    MxlRampa env;          /* la envolvente (ve.currentVolume / currentDelta) */
} MxlVozMs;

/* la fuente de una voz tal como la ve la DSP en este tic (las direcciones, en las unidades de la DSP: medias palabras de 4 bits para
 * ADPCM, bytes para PCM8, palabras de 16 bits para PCM16; la ARAM la lleva C) */
typedef struct MxlFuente {
    uint8_t formato;       /* MXL_FMT_* (pb.addr.format) */
    uint8_t bucle;         /* pb.addr.loopFlag (sin bucle, loop = el búfer de ceros de la ARAM: la DSP sigue sonando ceros) */
    uint8_t loop_type;     /* pb.loopType: 0 al volver al bucle carga loop_ps/yn1/yn2; 1 (streams) solo loop_ps */
    uint8_t ps;            /* pb.adpcm.pred_scale (al arrancar) */
    uint32_t dir_actual;   /* pb.addr.currentAddress: al arrancar, de dónde empieza; si no, el de la CPU (no avanza en el port) */
    uint32_t dir_bucle;    /* pb.addr.loopAddress */
    uint32_t dir_fin;      /* pb.addr.endAddress (la última muestra, incluida) */
    int16_t coef[16];      /* pb.adpcm.a[8][2] */
    uint16_t ganancia;     /* pb.adpcm.gain (0 ADPCM, 0x100 PCM8, 0x800 PCM16) */
    int16_t yn1, yn2;      /* pb.adpcm.yn1/yn2 (al arrancar) */
    uint8_t loop_ps;       /* pb.adpcmLoop.loop_pred_scale */
    int16_t loop_yn1, loop_yn2;
    uint16_t frac;         /* pb.src.currentAddressFrac (al arrancar: 0) */
    int16_t ult[4];        /* pb.src.last_samples (al arrancar: 0) */
} MxlFuente;

typedef struct MxlVoz {
    uint8_t indice;        /* nº de voz de la DSP (el del trozo PB) */
    uint8_t estudio;       /* el estudio en cuya cadena va */
    uint8_t en_cadena;     /* 1 = la DSP la procesa en este tic (está en la cadena de un PROCESS) */
    uint8_t arranca;       /* 1 = la CPU escribió el PB entero antes de este tic: B toma de fuente posición, historia, SRC y filtro */
    uint8_t ms_arranque;   /* con arranca: la subtrama en que empieza a sonar (singleOffset; 0-4) */
    uint8_t corta;         /* 1 = sonaba al final del tic anterior y la DSP la deja de oír al principio de este (muerte, corte 0x20
                            *     del re-arranque o fuera de la cadena): B hace el depop con su última muestra de cada bus */
    uint8_t ms_parada;     /* primera subtrama en que deja de sonar tras haber sonado en este tic (5 = no para en este tic) */
    uint8_t lpf_reset;     /* 1 = lpf.yn1 a 0 al principio del tic (arranque o changed[0] & 0x400) */
    uint8_t muda;          /* 1 = sigue en la cadena pero no se sabe dónde va (foto perdida o primera foto leída): todo el tic en
                            *     silencio, hasta que vuelva a arrancar */
    uint8_t n_parches;     /* órdenes de actualización aplicadas en el tic (informativo) */
    uint32_t pb_dir;       /* dirección de consola del _PB (identifica la voz) */
    MxlFuente fuente;
    MxlVozMs ms[MXL_MS];
    uint16_t pb[MXL_PB_U16]; /* la copia del lado de la DSP al empezar el tic (tras las escrituras de la CPU; antes de las subtramas) */
} MxlVoz;

typedef struct MxlEstudio {
    uint8_t activo;        /* tuvo SETUP en este tic */
    uint8_t dpl2;          /* usa MIX_AUXB_LR */
    uint8_t aux_a, aux_b;  /* tiene MIX_AUXA / MIX_AUXB (o _LR) */
    uint8_t maestro;       /* MIX_AUXB_NOWRITE con su principal */
    uint8_t n_entradas;    /* DL_AND_VOL_MIX */
    uint8_t n_voces;
    uint8_t voces[MXL_VOCES]; /* índices de MxlTic.voz en el orden de la cadena (el orden de mezcla de la DSP) */
    uint32_t spb_dir;
    uint32_t main_dir;     /* UPLOAD_LRS */
    uint32_t aux_a_esc, aux_a_lee, aux_b_esc, aux_b_lee;
    struct { uint32_t dir; uint16_t vol, vol_a, vol_b; } entrada[4];
    /* depop del _SPB (inicio s32 y delta por muestra de cada bus; en el port siempre 0, ver arriba) */
    int32_t depop_inicio[MXL_BUSES];
    int16_t depop_delta[MXL_BUSES];
} MxlEstudio;

/* un tic interpretado */
typedef struct MxlTic {
    uint64_t numero;       /* el de la foto */
    int64_t tiempo;        /* hora virtual del envío (OSGetTime) */
    uint32_t errores;      /* MXL_ERR_* */
    uint32_t salida_dir;   /* OUTPUT: el búfer de la AI DMA */
    uint32_t surround_dir; /* SET_OPPOSITE_LR / OUTPUT */
    uint8_t compresor;     /* hubo orden 18 */
    uint8_t n_ordenes;     /* órdenes leídas (informativo; satura en 255) */
    uint8_t n_estudios;    /* estudios con SETUP */
    uint8_t n_voces;       /* voces en voz[] (en cadena + cortadas) */
    MxlEstudio estudio[MXL_ESTUDIOS]; /* por nº de estudio (el índice del SPB); activo = 0 si no tuvo SETUP */
    MxlVoz voz[MXL_VOCES]; /* las n_voces: primero las de las cadenas (en orden de estudios y de cadena), luego las cortadas que ya no
                            * están en ninguna (en_cadena = 0, corta = 1, sin subtramas que suenen) */
} MxlTic;

/* lo que se arrastra de un tic al siguiente (≈ 30 KB; del llamador: estático o en el montón del host) */
typedef struct MxlEstado {
    uint64_t ultimo;                 /* número de la última foto interpretada (0 = ninguna) */
    uint8_t conocida[MXL_VOCES];     /* 1 = la copia de la DSP de esta voz es válida (arrancó con una foto que vimos) */
    uint8_t en_cadena[MXL_VOCES];    /* estaba en la cadena del tic anterior */
    uint8_t sonando[MXL_VOCES];      /* sonaba al final del tic anterior (state == 1 tras la subtrama 4) */
    uint8_t estudio[MXL_VOCES];
    uint32_t pb_dir[MXL_VOCES];
    uint16_t pb[MXL_VOCES][MXL_PB_U16];     /* la copia del lado de la DSP (al final del tic anterior) */
    uint16_t pb_cpu[MXL_VOCES][MXL_PB_U16]; /* el PB de la foto anterior (para ver qué escribió la CPU) */
    /* RKO (20/11/26 01:55) — T8.16 (R): la voz iba en la cadena de la foto anterior con DSPvoice.state == 0 (salDeactivateVoice durante
     * salBuildCommandList: VoiceDone de la envolvente; ya no está en la lista del estudio): si vuelve a una cadena, es que ha re-arrancado sin
     * el corte 0x20 (salActivateVoice sobre una voz ya inactiva no lo marca) */
    uint8_t desactivada[MXL_VOCES];
} MxlEstado;

/* a cero: ninguna foto vista */
void mxl_iniciar(MxlEstado* e);
/* interpreta la foto f (la siguiente en orden de número; si falta alguna, MXL_ERR_SALTO y las voces que seguían quedan mudas hasta que
 * vuelvan a arrancar) y deja en *t el estado del tic. Devuelve 0 si se pudo leer algo, -1 si la foto no tiene lista. Determinista. */
int mxl_tic(MxlEstado* e, const DspFoto* f, MxlTic* t);
/* nombre corto de una orden (para volcados y pruebas) */
const char* mxl_nombre_orden(uint16_t orden);

#endif
