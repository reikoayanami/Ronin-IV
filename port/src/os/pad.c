/* RKO (26/09/26 21:49) — T5.14: PAD del SDK en el port. De momento, como la receta de determinismo de Dolphin
 * (docs/oracles.md): canal 0 = mando estándar conectado y en reposo, 1-3 sin mando. La entrada real (SDL3) llega en F7;
 * gos_pad_set() permite inyectar estados (tests, películas). */
#include <string.h>

#include "game/sdk.h"

static PADStatus current[4];

void gos_pad_set(int chan, u16 buttons, s8 x, s8 y) {
    current[chan].button = buttons;
    current[chan].stickX = x;
    current[chan].stickY = y;
}

u32 PADRead(PADStatus* status) {
    for (int i = 0; i < 4; i++) {
        status[i] = current[i];
        status[i].err = i == 0 ? 0 : -1; /* PAD_ERR_NONE / PAD_ERR_NO_CONTROLLER */
    }
    return 0;
}

BOOL PADReset(u32 mask) { return (void)mask, TRUE; }
/* RKO (04/11/26 18:11) — T5.80 (P4): como PADReset, sin hardware (la llama HSD_PadReset con los 4 mandos) */
BOOL PADRecalibrate(u32 mask) { return (void)mask, TRUE; }
BOOL OSGetResetSwitchState(void) { return FALSE; }
static void padr_init(void);
void PADInit(void) {
    memset(current, 0, sizeof(current));
    padr_init(); /* T5.66: SCON4_PAD_REPLAY / SCON4_PAD_LOG */
}

/* RKO (27/09/26 15:47) — T5.39: motor de vibración (HSD_PadRumbleInterpret). Sin hardware: se guarda la última orden por mando
 * (0 parar, 1 vibrar, 2 parar en seco) para los tests y, en F7, para SDL. */
static u32 motor_state[4];
void PADControlMotor(s32 chan, u32 cmd) {
    if (chan >= 0 && chan < 4) motor_state[chan] = cmd;
}
u32 gos_pad_motor(int chan) { return (chan >= 0 && chan < 4) ? motor_state[chan] : 0; }

/* RKO (15/10/26 19:56) — T5.66: reproducir el mando en el port (SCON4_PAD_REPLAY=tabla.tsv) y traza (SCON4_PAD_LOG).
 * La tabla tiene el formato de tools/tdol/padlog.py: una fila por frame lógico, «FRAME w0 .. w12» en hexadecimal, las 13
 * palabras big-endian de una entrada de la cola de HSD_PadLibData (PADStatus[4] + la palabra que devuelve PADRead); # comenta.
 * Se inyecta en el mismo punto que @pad_replay del T-DOL (docs/oracles.md, «Grabar y reproducir el pad»): al entrar en
 * HSD_PadRenewMasterStatus, si la cola no está vacía, la entrada que va a consumir (la de qread) pasa a ser la fila del frame
 * lógico actual (contador de handle_controller_inputs, 0x80223460). Sin fila para ese frame o con la cola vacía no se toca
 * nada; el juego calcula él mismo trigger/release/repeat. Sin ninguna de las dos variables, gos_pad_replay_hook queda a NULL
 * y el port no cambia.
 * SCON4_PAD_LOG=fichero escribe una línea por frame consumido («frame qcount fila escena botones hash»: hash rotl5-xor de
 * .data..fin de .bss, como @state_hash del T-DOL) para comprobar que dos reproducciones son idénticas (desde T5.72, una
 * 7.ª columna con el hash del montón: ver padr_heap_hash). Con cualquiera de las
 * dos variables, stderr lleva una línea «PAD-ESCENA» en cada cambio de escena o de personajes (para ver hasta dónde llega). */
#include <stdio.h>
#include <stdlib.h>

#include "entrada.h"   /* T7.3: port/src/input (fuentes «guion», «vivo» y «nada»; grabación) */

void (*gos_pad_replay_hook)(void);   /* lo llama HSD_PadRenewMasterStatus (controller3.c) si no es NULL */
/* RKO (05/11/26 21:52) — T7.15 (A): semilla forzada (SCON4_SEED; tools/pad/ANCLAS.md §1). Lo llama seed_random (src/game/m_sys.c, solo
 * en el port) a la entrada, como el gancho seed_random@seed del T-DOL fija r3: devuelve la semilla que se usa. NULL sin
 * SCON4_SEED ni tabla anclada: el port no cambia. */
u32 (*gos_seed_hook)(u32);

#define PADR_LIB     0x8024C7C0u     /* HSD_PadLibData: +0 qnum, +1 qread, +3 qcount, +8 cola (entradas de 0x34 B) */
#define PADR_FRAME   0x80223460u     /* GameState+0x34: frames lógicos (handle_controller_inputs) */
#define PADR_SCENE   0x80223470u     /* GameState+0x44: escena del bucle de main (game.h) */
#define PADR_CFG     0x802261D8u     /* GameCfg: +0x14 modo de combate, +0x2220 ChrP*[12] (+0x1C personaje) */
#define PADR_MENU    0x80243160u     /* estado de menú (s16[0x38], seq_scene.c): [0] opción del menú principal… */
#define PADR_HASH_LO 0x80205C40u     /* .data .. fin de .bss (HASH_RANGE de tools/hookpatch.py) */
#define PADR_HASH_HI 0x8027C578u
/* RKO (21/10/26 19:17) — T5.71 s2: huecos del hash, palabras que dependen del tamaño de los marcos del host y no del
 * juego (en el modo híbrido, el C y el asm interpretado dejan ahí valores distintos aunque el juego se comporte igual):
 * - las regiones de TLUT de __GXData (GXTlutRegion[20], +0x388..+0x4C8): GXLoadTlut copia en la región las tres palabras
 *   del objeto TLUT, que suele ser una local del llamador;
 * - DTKTrack de la música (lbl_80241FC8, sound_song.c) +0x8: fileName, la dirección del búfer local con la ruta
 *   «audio/bgm/….trk» del llamador de DTKQueueTrack (dtk.c la guarda y no la vuelve a leer). En vscom con la entrada
 *   interpretada era la única palabra distinta del frame 202 al 12000.
 * El resto del rango no cambia. En orden de dirección. */
static const u32 padr_skip[][2] = {
    {0x80241FD0u, 0x80241FD4u},   /* lbl_80241FC8+0x8 */
    {0x80245B88u, 0x80245CC8u},   /* __GXData+0x388..+0x4C8 */
};
#define PADR_NSKIP (sizeof(padr_skip) / sizeof(padr_skip[0]))

/* RKO (21/10/26 22:33) — T5.72 (herramientas): 7.ª columna de SCON4_PAD_LOG, hash del MONTÓN, lo que el de .data..bss no
 * ve: del fin de .bss al fin de MEM1 (0x8027C578-0x81800000; la arena de OSAlloc con los montones de HSD: ChrP, GameModel,
 * cámara, efectos, modelos y texturas cargados…). Viene de los árboles privados de T5.71 s2 (build/t571/combate/hashpatch.py,
 * todo el rango cada 120 frames; build/t571/entrada/tools/dumppatch.py, los ChrP vivos y sus GameModel en cada frame).
 * Lo que depende del host y no del juego:
 *  - las pilas de las corrutinas y el estado del port (0x81800000-0x82000000, coro.h y GOS_STATE) quedan fuera del rango;
 *  - una palabra del montón que APUNTA a esa ventana (la dirección de una local guardada en una estructura: depende del
 *    tamaño de los marcos del host y, en el modo híbrido, de si la función corre en C o en el intérprete) entra en el hash
 *    como 0x81800000 (PADR_STK_LO). En el juego no hay otros valores en ese intervalo salvo floats de −4,7e-38 a −9,4e-38;
 *  - no hay búferes del host dentro: el audio no escribe en la RAM (ai.c, musyx_shim.c), el vídeo y GX tampoco en el XFB.
 * Mismo rotl5-xor por palabra big-endian que el de .data..bss, pero en 8 carriles independientes (la palabra i va al carril
 * i % 8; al final se combinan con rotl5-xor en orden): son 5,6 M palabras (22 MB) y una sola cadena iría más lenta.
 * Cuesta unos 2,5 ms (medido en build/t572/herramientas/bench): en cada frame, una ejecución de 36 000 frames pasa de 45 a
 * ~140 s. Por eso SCON4_PAD_HEAP=N: se calcula en los frames lógicos múltiplos de N (en los otros la columna es «-»); sin la
 * variable, N = 60 (un segundo de juego); 0 lo quita («-» siempre). Para la comparación en contexto, SCON4_PAD_HEAP=1.
 * SCON4_PAD_DUMP=F1,F2,… (con SCON4_PAD_LOG) vuelca en esos frames la RAM de .data al fin de MEM1, tal cual (big-endian),
 * en «SCON4_PAD_LOG.<frame>.ram» (desplazamiento = dirección − 0x80205C40, 22,5 MB cada uno): para saber qué palabras
 * cambian el hash, con `cmp -l A.ram B.ram`. */
#define PADR_HEAP_LO PADR_HASH_HI
#define PADR_HEAP_HI 0x81800000u
#define PADR_STK_LO  0x81800000u
#define PADR_STK_HI  0x82000000u
static int padr_heap_every = 60;    /* SCON4_PAD_HEAP */
static int padr_cjuego;             /* SCON4_PAD_JUEGO (T8.15 B; ver padr_audio) */
int gos_sal_bloques(const u32 (**b)[2], int* desborde); /* os/musyx_mem.c (T8.15 B) */
#define PADR_NLIBRES 16384 /* T8.15 (B2): celdas de OSAlloc (libres y ocupadas) que caben en la nota (más: «desborde») */
#define PADR_NBLOQ (1024 + 3 * 256 + PADR_NLIBRES) /* SAL_NOTA_MAX de musyx_mem.c + 3 por grupo (256 grupos) + celdas libres */
static u32 padr_bloq[PADR_NBLOQ][2];
static int padr_bloques(int* desborde);
static const char* padr_dump_at;    /* SCON4_PAD_DUMP */
static const char* padr_log_path;

static inline u32 padr_hstep(u32 l, u32 w) {
    if (w - PADR_STK_LO < PADR_STK_HI - PADR_STK_LO) w = PADR_STK_LO;   /* puntero a una pila */
    return ((l << 5) | (l >> 27)) ^ w;
}

static u32 padr_heap_hash(void) {
    const gu32* p = DP(gu32, PADR_HEAP_LO);
    const u32 n = (PADR_HEAP_HI - PADR_HEAP_LO) / 4;
    u32 l0 = 0, l1 = 0, l2 = 0, l3 = 0, l4 = 0, l5 = 0, l6 = 0, l7 = 0, h = 0, i;

    /* carriles en variables sueltas: con un array, GCC no los deja en registros (4,1 ms frente a 2,5) */
    for (i = 0; i + 8 <= n; i += 8, p += 8) {
        l0 = padr_hstep(l0, p[0].v), l1 = padr_hstep(l1, p[1].v), l2 = padr_hstep(l2, p[2].v);
        l3 = padr_hstep(l3, p[3].v), l4 = padr_hstep(l4, p[4].v), l5 = padr_hstep(l5, p[5].v);
        l6 = padr_hstep(l6, p[6].v), l7 = padr_hstep(l7, p[7].v);
    }
    {
        u32 lane[8] = {l0, l1, l2, l3, l4, l5, l6, l7};

        for (int k = 0; i < n; i++, k++) lane[k] = padr_hstep(lane[k], p[k].v);   /* las n % 8 últimas */
        for (int k = 0; k < 8; k++) h = ((h << 5) | (h >> 27)) ^ lane[k];
    }
    return h;
}

static void padr_dump(u32 frame) {
    const char* q = padr_dump_at;
    char nm[1024];
    FILE* f;

    while (*q) {
        char* e;
        unsigned long v = strtoul(q, &e, 10);

        if (e == q) break;
        if (v == frame) {
            snprintf(nm, sizeof nm, "%s.%u.ram", padr_log_path, frame);
            f = fopen(nm, "wb");
            if (!f || fwrite(DP(u8, PADR_HASH_LO), 1, PADR_HEAP_HI - PADR_HASH_LO, f) != PADR_HEAP_HI - PADR_HASH_LO)
                fprintf(stderr, "scon4: SCON4_PAD_DUMP: no se puede escribir %s\n", nm);
            if (f) fclose(f);
            if (padr_cjuego) { /* T8.15 (B): con SCON4_PAD_JUEGO, los bloques de MusyX del montón en «….ram.sal» (tools/verify/juego_ram.py) */
                const u32(*b)[2] = padr_bloq;
                int desborde, nb = padr_bloques(&desborde);

                snprintf(nm, sizeof nm, "%s.%u.ram.sal", padr_log_path, frame);
                if ((f = fopen(nm, "w")) != NULL) {
                    fprintf(f, "# RKO — bloques de MusyX vivos (salMalloc y ficheros de los grupos) y celdas libres (y restos de cabecera de las ocupadas) de OSAlloc (T8.15 B2), ordenados y fusionados, en el frame %u: dirección bytes%s\n", frame, desborde ? " (DESBORDE: faltan)" : "");
                    for (int k = 0; k < nb; k++) fprintf(f, "%08x %x\n", b[k][0], b[k][1]);
                    fclose(f);
                }
            }
            return;
        }
        if (*e != ',') break;
        q = e + 1;
    }
}

/* RKO (19/11/26 17:26) — T8.15 (B): las columnas «juego» de SCON4_PAD_LOG (SCON4_PAD_JUEGO=1): los hashes de la PARTE DE JUEGO, sin MusyX ni
 * el audio, para comparar el sonido encendido con el apagado (con el sonido encendido el juego ve voces vivas; las variables de MusyX
 * difieren desde el arranque, a propósito, y el hash de .data..bss de la 6.ª columna no sirve para eso). Van al final de la fila (tras
 * la de la FIFO, si está):
 *  - juego: el hash de .data..bss de la 6.ª columna (mismo rotl5-xor, mismos huecos de padr_skip) saltándose además padr_audio;
 *  - juego_monton: el de la 7.ª (mismos 8 carriles, misma regla de las pilas, mismos frames: SCON4_PAD_HEAP) con las palabras de los
 *    bloques que MusyX pide al montón (salMalloc/salMallocPhysical, anotados en os/musyx_mem.c: gos_sal_bloques) contadas como 0.
 * padr_audio = las secciones de datos de MusyX y del SDK de audio según config/G4NJDA/splits.txt (en SG4JDA son las MISMAS direcciones:
 * las 168 secciones de datos de los dos splits.txt coinciden), con los huecos sin nombre de entre ellas que solo usa MusyX (los ficheros
 * de port/src/musyx los nombran: synthmacros 0x80269770 y 0x80277B90-BA8, hw_volconv 0x80220038; seq.c, la parte baja de synthmacros y
 * reverb.c no tienen secciones en splits.txt: sus símbolos, los que nombran los .c de port/src/musyx), Scb de OSRtc (la copia de la SRAM:
 * con el sonido encendido gos_sram_arranque la pone en estéreo al arrancar, os/sram.c; es el modo de sonido, no estado del juego) y, en
 * variables del juego, lo que es de MusyX o del SDK: la parte de trabajo de los efectos auxiliares (musyx_shim.c: SND_AUX_DELAY y
 * SND_AUX_REVERBHI), la tabla de ARAlloc que el juego da a ARInit y el ARQRequest de SLIB (os/aram.c). Lista sacada cruzando config/G4NJDA/symbols.txt con
 * los nombres que usan los .c de port/src/musyx y os/{ai,aram,dsp,musyx_shim}.c.
 * El código de sonido del JUEGO (game/sound_*.c, dtk.c, code_800cf300.c: la lista de voces, los ids…) SÍ entra: es lo que se mide.
 * RKO (19/11/26 20:58) — T8.15 (B2): «juego» salta además padr_arranque (3 palabras del juego que copian el modo de sonido y ARAlloc al
 * arrancar; ver abajo); con SCON4_PAD_JUEGO=2 va una 3.ª columna, juego_sin_dtk (padr_dtk). Ojo con juego_monton: la memoria que sueltan
 * los grupos descargados (fn_800D0720) conserva lo que MusyX escribió en sus ficheros hasta que otro la reutiliza; esas palabras ya no son
 * de ningún bloque vivo y SÍ cuentan (sale distinto unos frames tras cada descarga; tools/verify/juego_ram.py lo enseña).
 * Sin SCON4_PAD_JUEGO (o con 0) no se calcula nada y la fila sale byte a byte como antes. Estado de herramienta: padr_cjuego. */
static const u32 padr_audio[][2] = {
    {0x80214DA8u, 0x80214E28u},   /* OSAudioSystem.c .data (DSPInitCode) */
    {0x80216BE8u, 0x80216E7Cu},   /* ai.c, ar.c, arq.c, dsp.c, dsp_task.c .data */
    {0x8021D608u, 0x802229E0u},   /* MusyX .data: synthmacros (0x8021D608-0x8021DA50, sin nombre en splits) … snd_service, dspSlave y reverb */
    {0x80222A30u, 0x80222A50u},   /* el ARQRequest de SLIB (lbl_80222A30, slib_ram.c): lo rellena ARQPostRequest (encendido; apagado no) */
    {0x80241A78u, 0x80241AB4u},   /* SND_AUX_DELAY del juego (lbl_80241A78), +0x0..+0x3C: el trabajo de MusyX (los parámetros, desde +0x3C, sí entran) */
    {0x80241CC8u, 0x80241E8Cu},   /* SND_AUX_REVERBHI del juego (lbl_80241CC8), +0x0..+0x1C4: el trabajo de MusyX (los parámetros, desde +0x1C4, sí) */
    {0x80241EA8u, 0x80241EC8u},   /* la tabla de ARAlloc que el juego pasa a ARInit (lbl_80241A78 + 0x430, 8 longitudes) */
    {0x80244760u, 0x802447B4u},   /* OSRtc.c .bss: Scb (SRAM; modo de sonido) */
    {0x8024E610u, 0x80276920u},   /* MusyX .bss: seq (0x8024E610-0x8025BF50, sin nombre en splits), synth … hw_dolphin */
    {0x80276AE0u, 0x80276AFCu},   /* ai.c … dsp.c .sdata */
    {0x80276FB8u, 0x80276FD4u},   /* MusyX .sdata (snd_service, HARDWARE) y dspSlaveLength */
    {0x80277680u, 0x80277728u},   /* ai.c … dsp_task.c .sbss */
    {0x80277AC8u, 0x80277C98u},   /* MusyX .sbss: seq (0x80277AC8-0x80277AE8, sin nombre en splits), synth … hw_dolphin */
    {0x8027C368u, 0x8027C55Cu},   /* MusyX .sdata2 (constantes; seq y reverb, sin nombre en splits, en los extremos) */
};
#define PADR_NAUDIO (sizeof(padr_audio) / sizeof(padr_audio[0]))

/* RKO (19/11/26 20:45) — T8.15 (B2): variables DEL JUEGO que copian, una vez al arrancar, algo del sonido encendido (en fd_aire, las
 * únicas palabras distintas del frame 1 fuera de padr_audio): sin excluirlas, la columna «juego» saldría distinta desde el frame 1 en
 * todos los escenarios y no localizaría nada. Solo se escriben en SOUND_Init y en las opciones (comprobado en el C del juego):
 *  - lbl_80277018/lbl_8027701C (slib_ram.c, fn_80010BF8 desde SOUND_Init): tamaño y base de la FDB de SLIB en la ARAM = lo que da
 *    ARAlloc(0x100000) (os/aram.c: encendido 0x9FC000 y 0x604000; apagado, ARAlloc da 0 y quedan 0x1000000 y 0);
 *  - la media palabra alta de lbl_802231E8+0x8 (s16 +0x8 = el modo de sonido de las opciones = OSGetSoundMode(): fn_8000B154 de
 *    save_data.c y update_sound_mode; encendido la SRAM arranca en estéreo, os/sram.c gos_sram_arranque). La baja (+0xA) sí entra. */
static const u32 padr_arranque[][2] = { /* [dirección, máscara de lo que SÍ entra] */
    {0x802231F0u, 0x0000FFFFu},
    {0x80277018u, 0},
    {0x8027701Cu, 0},
};
#define PADR_NARRANQUE (sizeof(padr_arranque) / sizeof(padr_arranque[0]))

/* RKO (19/11/26 20:45) — T8.15 (B2): con SCON4_PAD_JUEGO=2, una 3.ª columna «juego_sin_dtk»: la de «juego» sin además las variables
 * estáticas del DTK del juego (dtk.c: el streaming de pistas del disco, que encendido recibe la interrupción de la AI y las respuestas del
 * DVD-stream de os/ai.c, decisión 10 de la ADR 007; apagado nunca: «una pista suena para siempre»): los 6 bloques de orden de DVD (.bss),
 * su .sbss y el DVDFileInfo de la pista de la música (sound_song.c), cuyo bloque de orden (+0xC estado) acaba encendido y no apagado.
 * Sirve para ver lo que cambia por MusyX cuando la música del disco ya ha hecho distinto el DTK (en fd_aire, desde el frame 263). */
static const u32 padr_dtk[][2] = {
    {0x80241958u, 0x80241A78u},   /* lbl_80241958 … lbl_80241A48 (0x30 B cada uno) */
    {0x80241FDCu, 0x80242018u},   /* lbl_80241FC8 (DTKTrack de la música) +0x14..+0x50: su DVDFileInfo */
    {0x80277280u, 0x802772B0u},   /* lbl_80277280 … lbl_802772A8 (+8) */
};
#define PADR_NDTK (sizeof(padr_dtk) / sizeof(padr_dtk[0]))

/* hash de .data..bss sin padr_skip ni padr_audio (tramos: el siguiente límite de cualquiera de las dos listas) */
static u32 padr_juego_hash(int dtk) {
    u32 h = 0, a = PADR_HASH_LO;

    while (a < PADR_HASH_HI) {
        u32 fin = PADR_HASH_HI, salto = 0;

        for (size_t k = 0; k < PADR_NSKIP; k++)
            if (padr_skip[k][1] > a && padr_skip[k][0] < fin) fin = padr_skip[k][0] > a ? padr_skip[k][0] : a, salto = padr_skip[k][1];
        for (size_t k = 0; k < PADR_NAUDIO; k++)
            if (padr_audio[k][1] > a && padr_audio[k][0] < fin) fin = padr_audio[k][0] > a ? padr_audio[k][0] : a, salto = padr_audio[k][1];
        if (dtk) /* T8.15 (B2) */
            for (size_t k = 0; k < PADR_NDTK; k++)
                if (padr_dtk[k][1] > a && padr_dtk[k][0] < fin) fin = padr_dtk[k][0] > a ? padr_dtk[k][0] : a, salto = padr_dtk[k][1];
        for (; a < fin; a += 4) {
            u32 v = DP(gu32, a)->v;

            for (size_t k = 0; k < PADR_NARRANQUE; k++) /* T8.15 (B2) */
                if (a == padr_arranque[k][0]) v &= padr_arranque[k][1];
            h = ((h << 5) | (h >> 27)) ^ v;
        }
        if (fin == PADR_HASH_HI) break;
        a = salto; /* la región que empieza en fin (las de las listas no se solapan) */
    }
    return h;
}

/* Los bloques de MusyX en el montón: los de salMalloc (os/musyx_mem.c) y los ficheros de los grupos que el juego le da (sndPushGroup:
 * proyecto, directorio de muestras y pool, cargados por fn_800D0794 en el montón de HSD con AudioMalloc), donde MusyX escribe (las cuentas
 * de referencias y las direcciones de la ARAM del directorio, dataInsertSDir/dataAddSampleReference; la tabla de efectos del proyecto,
 * dataInsertFX) y el shim apagado no. Los grupos vivos se leen de la lista DEL JUEGO, la misma en los dos modos: lbl_802772B4 (.sbss),
 * nodos de 0x10 B (+0 siguiente, +4 pool, +8 proyecto, +0xC directorio) que fn_800D0794 encadena tras cada sndPushGroup y fn_800D0720
 * suelta. De cada fichero, el bloque ENTERO: la celda de OSAlloc 0x20 B antes del puntero (+0x8, tamaño con la cabecera; el montón de HSD
 * sale de OSAllocFromHeap). Una celda no creíble marca el desborde (la columna dice «desborde»). */
#define PADR_GRUPOS 0x802772B4u
static inline u32 padr_rd32_j(u32 a) { return DP(gu32, a)->v; }

static int padr_cmp_bloq(const void* x, const void* y) {
    u32 a = ((const u32*)x)[0], b = ((const u32*)y)[0];

    return a < b ? -1 : a > b;
}

static int padr_bloques(int* desborde) {
    const u32(*b)[2];
    int n = gos_sal_bloques(&b, desborde), g = 0;
    u32 nodo = padr_rd32_j(PADR_GRUPOS);

    memcpy(padr_bloq, b, (size_t)n * sizeof(padr_bloq[0]));
    while (nodo != 0 && g++ < 256 && n + 3 <= PADR_NBLOQ) {
        if (nodo < 0x80000000u || nodo >= 0x81800000u) {
            *desborde = 1;
            break;
        }
        for (u32 k = 4; k <= 0xC; k += 4) {
            u32 a = padr_rd32_j(nodo + k), sz = a >= 0x80000020u && a < 0x81800000u ? padr_rd32_j(a - 0x20u + 0x8u) : 0;

            if (sz <= 0x20u || sz > 0x01800000u || a - 0x20u + sz > 0x81800000u) {
                *desborde = 1;
                continue;
            }
            padr_bloq[n][0] = a, padr_bloq[n][1] = sz - 0x20u, n++;
        }
        nodo = padr_rd32_j(nodo);
    }
    if (nodo != 0) *desborde = 1; /* RKO (19/11/26 23:36) — T8.15 (R): más de 256 grupos (¿lista en ciclo?) o la nota llena: sin esto, la columna saldría sin avisar */
    /* RKO (19/11/26 21:22) — T8.15 (B2): las celdas LIBRES de OSAlloc (payload, desde +0xC: prev/next/size sí entran), en todos los montones
     * (HeapArray/NumHeaps; HeapDesc 0xC B: tamaño, libres, ocupadas; tamaño < 0 = sin usar). Lo que queda en la memoria suelta es
     * basura que el juego no lee (OSAllocFromHeap no la borra: si un bloque nuevo la deja sin escribir, entra al volver a estar
     * ocupado). Sin esto, lo que MusyX escribió en los ficheros de un grupo descargado (fn_800D0720 → AudioFree) seguía contando
     * hasta que otro reutilizaba esa memoria (en sg4_modo20, desde el frame 612 hasta el final). Y de las OCUPADAS, el resto de su
     * cabecera (+0xC..+0x20: el OSAlloc de release solo usa prev/next/size; lo demás es lo que hubiera ahí antes: en sg4_modo20,
     * frame 631, la tabla de efectos del grupo descargado asomaba por la cabecera del proyecto del grupo nuevo). */
    {
        u32 ha = padr_rd32_j(0x80277478u), nh = padr_rd32_j(0x8027747Cu), libres = 0;

        for (u32 hp = 0; ha >= 0x80000000u && ha < 0x81800000u && hp < nh && hp < 64; hp++) {
            u32 hd = ha + hp * 0xCu, c;

            if ((s32)padr_rd32_j(hd) < 0) continue;
            for (int lista = 0; lista < 2; lista++) /* 0 = libres (todo desde +0xC), 1 = ocupadas (solo +0xC..+0x20) */
                for (c = padr_rd32_j(hd + 4 + 4 * (u32)lista); c != 0; c = padr_rd32_j(c + 4)) {
                    u32 sz = padr_rd32_j(c + 8);

                    if (c < 0x80000000u || c >= 0x81800000u || sz < 0x20u || sz > 0x01800000u || n >= PADR_NBLOQ || ++libres > PADR_NLIBRES) {
                        *desborde = 1;
                        break;
                    }
                    padr_bloq[n][0] = c + 0xCu, padr_bloq[n][1] = lista ? 0x14u : sz - 0xCu, n++;
                }
        }
    }
    /* ordenados por dirección y fusionados (los solapes, si los hubiera, se unen): padr_juego_monton los recorre en una pasada */
    qsort(padr_bloq, (size_t)n, sizeof(padr_bloq[0]), padr_cmp_bloq);
    {
        int m = 0;

        for (int k = 0; k < n; k++) {
            if (m > 0 && padr_bloq[k][0] <= padr_bloq[m - 1][0] + padr_bloq[m - 1][1]) {
                u32 fin = padr_bloq[k][0] + padr_bloq[k][1];

                if (fin > padr_bloq[m - 1][0] + padr_bloq[m - 1][1]) padr_bloq[m - 1][1] = fin - padr_bloq[m - 1][0];
            } else
                padr_bloq[m][0] = padr_bloq[k][0], padr_bloq[m][1] = padr_bloq[k][1], m++;
        }
        n = m;
    }
    return n;
}

/* el montón como padr_heap_hash, con las palabras de los bloques de MusyX a 0 (mismo resultado que padr_heap_hash si no hay bloques) */
static u32 padr_juego_monton(int* desborde) {
    const u32(*b)[2] = padr_bloq;
    const int nb = padr_bloques(desborde);
    u32 lane[8] = {0}, h = 0, a = PADR_HEAP_LO, i = 0;

    int kb = 0; /* T8.15 (B2): bloques ordenados y sin solapes (padr_bloques): una sola pasada */

    while (a < PADR_HEAP_HI) {
        u32 fin = PADR_HEAP_HI, cero = 0;

        while (kb < nb && b[kb][0] + b[kb][1] <= a) kb++;
        if (kb < nb) {
            if (a >= b[kb][0]) fin = b[kb][0] + b[kb][1], cero = 1; /* dentro: hasta su final, a 0 */
            else fin = b[kb][0];                                     /* fuera: hasta el siguiente */
        }
        if (fin > PADR_HEAP_HI) fin = PADR_HEAP_HI;
        if (cero) {
            for (; a < fin; a += 4, i++) lane[i & 7] = padr_hstep(lane[i & 7], 0);
        } else {
            const gu32* p = DP(gu32, a);

            for (; a < fin && (i & 7); a += 4, i++, p++) lane[i & 7] = padr_hstep(lane[i & 7], p->v);
            {
                u32 l0 = lane[0], l1 = lane[1], l2 = lane[2], l3 = lane[3], l4 = lane[4], l5 = lane[5], l6 = lane[6], l7 = lane[7];

                for (; a + 32 <= fin; a += 32, i += 8, p += 8) {
                    l0 = padr_hstep(l0, p[0].v), l1 = padr_hstep(l1, p[1].v), l2 = padr_hstep(l2, p[2].v);
                    l3 = padr_hstep(l3, p[3].v), l4 = padr_hstep(l4, p[4].v), l5 = padr_hstep(l5, p[5].v);
                    l6 = padr_hstep(l6, p[6].v), l7 = padr_hstep(l7, p[7].v);
                }
                lane[0] = l0, lane[1] = l1, lane[2] = l2, lane[3] = l3, lane[4] = l4, lane[5] = l5, lane[6] = l6, lane[7] = l7;
            }
            for (; a < fin; a += 4, i++, p++) lane[i & 7] = padr_hstep(lane[i & 7], p->v);
        }
    }
    for (int k = 0; k < 8; k++) h = ((h << 5) | (h >> 27)) ^ lane[k];
    return h;
}

/* RKO (07/11/26 08:05) — T7.19 (A): 8.ª columna de SCON4_PAD_LOG, el hash de la FIFO de GX por frame (docs/f7/imagen.md §3.6 y
 * verificacion.md §4.1, lockstep L1 con imagen): con SCON4_PAD_FIFO=1, cada fila lleva al final el FNV-1a de 64 bits (16 cifras
 * hexadecimales, como SCON4_GXFIFO_LOG) de TODOS los bytes que el juego ha escrito en la FIFO desde la fila anterior (la primera:
 * desde el arranque), tal cual (big-endian, con direcciones físicas: sale igual en Linux, Windows y la Vita). Así una diferencia de
 * imagen que venga del juego se ve en el frame lógico exacto, en la misma tabla que las columnas 6 y 7. En m_frame.c el render va
 * antes del sondeo del mando: la fila N lleva el render de la lógica del frame N−1.
 * No depende del límite de frame de la FIFO (SCON4_GXFIFO_LIMITE): el hash es de un flujo de bytes, que se va acumulando por
 * tramos. El búfer se vacía en cada límite (copia al XFB o, con SCON4_GXFIFO_LIMITE=pad, este gancho); padr_fifo_cierre, un
 * diagnóstico más de gxfifo (gxfifo_diag_anadir), suma lo que quede del frame que se cierra justo antes de que se vacíe, y la fila
 * suma lo escrito hasta ella. Con el límite pad, la columna de la fila N es el hash de la línea de SCON4_GXFIFO_LOG que cierra ese
 * gancho (la del frame de la fila anterior; «# inicio» para la primera fila).
 * Necesita SCON4_GXFIFO=bufer (--ventana ya lo pone): sin los bytes no hay hash, y sale con 2 y un mensaje. Sin SCON4_PAD_FIFO (o
 * con 0) no se registra nada y SCON4_PAD_LOG sale byte a byte como antes (7 columnas, la misma cabecera). Solo lee el búfer del
 * host: nada escribe en la RAM de consola. Estado de herramienta (no del juego): padr_fifo, padr_fifo_h, padr_fifo_pos. */
#include <inttypes.h> /* PRIx64 */

#include "guest/gxfifo.h" /* gx_fifo (modo, búfer y longitud) */
#include "os/gxfifo_entorno.h" /* gxfifo_diag_anadir */

#define PADR_FNV_BASE UINT64_C(0xCBF29CE484222325)
static int padr_fifo;                            /* SCON4_PAD_FIFO */
static uint64_t padr_fifo_h = PADR_FNV_BASE;     /* FNV-1a de lo escrito desde la fila anterior */
static u32 padr_fifo_pos;                        /* bytes del búfer en curso ya sumados */

/* suma al hash lo escrito en el búfer desde padr_fifo_pos */
static void padr_fifo_sumar(void) {
    uint32_t n;
    const uint8_t* p = gxfifo_frame(&n);
    uint64_t h = padr_fifo_h;

    if (padr_fifo_pos > n) padr_fifo_pos = 0; /* alguien vació el búfer sin límite (no pasa en scon4-core): desde el principio */
    for (uint32_t i = padr_fifo_pos; i < n; i++) h = (h ^ p[i]) * UINT64_C(0x100000001B3);
    padr_fifo_h = h;
    padr_fifo_pos = n;
}

/* diagnóstico de gxfifo: el frame se cierra y el búfer se vacía al volver */
static void padr_fifo_cierre(uint32_t frame, int inicio, const uint8_t* p, uint32_t n, char* extra, size_t cap) {
    (void)frame, (void)inicio, (void)p, (void)n, (void)extra, (void)cap; /* no escribe nada en la línea de SCON4_GXFIFO_LOG */
    padr_fifo_sumar();
    padr_fifo_pos = 0;
}

/* RKO (23/11/26 18:35) — T8.23 (A): última columna de SCON4_PAD_LOG, el hash de lo que el VÍDEO entrega (ADR 007, decisión 19: el hash de la FIFO de
 * T7.19 ve las órdenes y las direcciones, no los téxeles ni las muestras). Con SCON4_PAD_VIDEO=1, cada fila lleva al final
 * «I/HI/A/HA»: I = fotogramas mostrados desde la fila anterior (cada vez que el hilo de muestra fn_800CCC20 sube lbl_80240358+0x44) y HI el
 * FNV-1a de 64 bits (16 cifras hexadecimales) de sus teselas (+0x288: Y en I8 de ancho·alto B y UV en IA8 de (ancho/2)·(alto/2)·2 B, lo
 * que escribe fn_800C9DCC y pinta d_put), seguidas; A = búferes que el callback de AI DMA del vídeo (fn_800CC97C) entrega a AIInitDMA y HA
 * el FNV-1a de 64 bits de sus 0x3C0 B, seguidos, en el orden en que los entrega. Bytes tal cual en la RAM de consola (big-endian): sale
 * igual en Linux, Windows y la Vita. Sin nada que contar, «0/cbf29ce484222325/0/cbf29ce484222325». Lo de antes de la primera fila va
 * en ella. Los dos ganchos están en el C del port de game/movie_sub_HVQM.c (gos_video_hook, como gos_seed_hook en m_sys.c: NULL salvo con
 * la columna; ppcdiff lo ve NULL) y solo leen la RAM de consola. Sin SCON4_PAD_VIDEO (o con 0) el gancho sigue a NULL y SCON4_PAD_LOG sale
 * byte a byte como antes (mismas columnas, la misma cabecera). Estado de herramienta: padr_video, padr_vid_n, padr_vid_h. */
void (*gos_video_hook)(u32 tipo, u32 dir, u32 bytes);  /* tipo 0 = teselas de un fotograma mostrado, 1 = búfer de AI DMA */
static int padr_video;                                 /* SCON4_PAD_VIDEO */
static u32 padr_vid_n[2];                              /* fotogramas / búferes desde la fila anterior */
static uint64_t padr_vid_h[2] = {PADR_FNV_BASE, PADR_FNV_BASE};

static void padr_video_hook(u32 tipo, u32 dir, u32 bytes) {
    const u8* q;
    uint64_t h;

    if (tipo > 1 || bytes == 0) return;
    q = DP(u8, dir);
    (void)DP(u8, dir + bytes - 1);   /* el búfer entero en la ventana */
    h = padr_vid_h[tipo];
    for (u32 i = 0; i < bytes; i++) h = (h ^ q[i]) * UINT64_C(0x100000001B3);
    padr_vid_h[tipo] = h;
    padr_vid_n[tipo]++;
}

/* RKO (22/10/26 20:22) — T7.3: la tabla (SCON4_PAD_REPLAY) y la fuente viva están en el módulo de entrada
 * (port/src/input/entrada.h): aquí quedan la cola de HSD en la RAM de consola, la traza y los volcados. */
static FILE* padr_log;
static u32 padr_last_sig[12];
static int padr_have_sig;

static u32 padr_rd32(u32 a) { return DP(gu32, a)->v; }

/* RKO (12/12/26 07:51) — T10.8 (F10, red local): el hash del estado para el arranque sincronizado (y el detector de T10.9): los de las columnas 6
 * y 7 de SCON4_PAD_LOG (.data..bss con los huecos de padr_skip, que dependen de los marcos del host y no son iguales en Linux y en Windows, y el
 * montón), juntos en 64 bits. Solo lee la RAM de consola; lo llama la red desde la pila del host. No cambia nada de SCON4_PAD_LOG. */
unsigned long long gos_estado_hash(void) {
    u32 h = 0, a = PADR_HASH_LO;

    for (size_t k = 0; k <= PADR_NSKIP; k++) { /* como en la fila del registro */
        u32 end = k < PADR_NSKIP ? padr_skip[k][0] : PADR_HASH_HI;

        for (; a < end; a += 4) h = ((h << 5) | (h >> 27)) ^ padr_rd32(a);
        if (k < PADR_NSKIP) a = padr_skip[k][1];
    }
    return (unsigned long long)h << 32 | padr_heap_hash();
}

/* RKO (12/12/26 09:47) — T10.9 (red, el detector de desincronías): la RAM de consola de .data al fin de MEM1, como SCON4_PAD_DUMP (mismo
 * formato, big-endian, desplazamiento = dirección − 0x80205C40), a `ruta`. La llama la red (red.c) en el frame de la parada, al principio
 * del frame (antes de la fila), donde va también el hash. 0, o -1. */
int gos_estado_volcar(const char* ruta) {
    FILE* f = fopen(ruta, "wb");
    const size_t n = PADR_HEAP_HI - PADR_HASH_LO;
    int r = f && fwrite(DP(u8, PADR_HASH_LO), 1, n, f) == n ? 0 : -1;

    if (f && fclose(f) != 0) r = -1;
    return r;
}

/* T10.9, pruebas (SCON4_RED_PRUEBA_DESINC_FRAME): una desincronía de verdad, el estado del generador aleatorio del juego (get_random,
 * game/m_sys.c: lbl_80277030) con el bit 0 cambiado. El generador es biyectivo: las dos partidas ya no vuelven a coincidir. */
void gos_estado_alterar(void) {
    gu32* p = DP(gu32, 0x80277030u);

    p->v ^= 1u;
}

/* T10.9: SCON4_ESTADO_VOLCAR=F:RUTA vuelca con gos_estado_volcar al principio del frame lógico F (en el mismo punto que la red) y sale con 0:
 * la repetición sin red de tools/verify/red_desinc.sh. Sin la variable, nada. Estado de herramienta: padr_volcar_f, padr_volcar_ruta. */
static u32 padr_volcar_f;
static const char* padr_volcar_ruta;

/* RKO (05/11/26 21:52) — T7.15 (A): lo que miran las anclas de la tabla anclada (input/anclada.h): las variables de PAD-ESCENA */
static int32_t padr_j_escena(void) { return (s32)padr_rd32(PADR_SCENE); }
static int32_t padr_j_modo(void) { return (s32)padr_rd32(PADR_CFG + 0x14); }
static int16_t padr_j_menu(int i) { return (s16)DP(gu16, PADR_MENU + 2u * (u32)i)->v; }
static uint32_t padr_j_mem(uint32_t a) { return padr_rd32(a); } /* v2: mem=0xADDR,V (anclada.c la comprueba: alineada y en MEM1) */
static const AncladaJuego padr_juego = {padr_j_escena, padr_j_modo, padr_j_menu, padr_j_mem};
static u32 padr_seed(u32 s) { return entrada_semilla(s); }

static void padr_scene(u32 frame) {
    u32 sig[12];
    int i;

    sig[0] = padr_rd32(PADR_SCENE);
    sig[1] = padr_rd32(PADR_CFG + 0x14);
    for (i = 0; i < 6; i++) {
        u32 c = padr_rd32(PADR_CFG + 0x2220 + 4 * i);

        sig[2 + i] = c >= 0x80000000u && c < 0x81800000u ? padr_rd32(c + 0x1C) : 0xFFFFFFFFu;
    }
    for (i = 0; i < 4; i++) sig[8 + i] = padr_rd32(PADR_MENU + 4 * i);  /* menú [0..7] (s16 por pares) */
    if (padr_have_sig && !memcmp(sig, padr_last_sig, sizeof(sig))) return;
    padr_have_sig = 1;
    memcpy(padr_last_sig, sig, sizeof(sig));
    fprintf(stderr, "PAD-ESCENA f=%u escena=%d modo=%d chr=", frame, (s32)sig[0], (s32)sig[1]);
    for (i = 0; i < 6; i++) fprintf(stderr, i ? ",%d" : "%d", (s32)sig[2 + i]);
    fprintf(stderr, " menu=");
    for (i = 0; i < 8; i++) fprintf(stderr, i ? ",%d" : "%d", (s16)(sig[8 + i / 2] >> (i & 1 ? 0 : 16)));
    fputc('\n', stderr);
}

/* RKO (17/11/26 14:44) — T8.7 (C): el FRAME LÓGICO CONTINUO. Tras un reinicio en caliente (OSResetSystem, osinit.c) el contador del juego
 * (0x80223460, .bss del DOL) vuelve a empezar; la tabla (SCON4_PAD_REPLAY, también la anclada), la grabación, SCON4_PAD_LOG, PAD-ESCENA y el
 * límite de la FIFO siguen contando: el primer frame tras el reinicio es el siguiente al último de antes, y desde ahí avanzan con el del
 * juego. Sin reinicio, base = g0 = 0: el mismo número de siempre. Estado de herramienta (tools/estado_host.tsv). */
static u32 padr_base, padr_g0, padr_ultimo;
static int padr_tras_reinicio, padr_visto;

static u32 padr_frame(void) {
    u32 g = padr_rd32(PADR_FRAME);

    if (padr_tras_reinicio) padr_g0 = g, padr_tras_reinicio = 0;
    return padr_base + (g - padr_g0);
}

/* lo llama OSResetSystem antes de abandonar el juego: deja la base para el arranque siguiente, apunta el reinicio en SCON4_PAD_LOG (una
 * línea «#»: los lectores las saltan) y para los motores (en la consola, el reinicio los apaga). Devuelve el último frame continuo. */
u32 gos_pad_reinicio(void) {
    if (padr_visto) padr_base = padr_ultimo + 1;
    padr_tras_reinicio = 1;
    memset(motor_state, 0, sizeof(motor_state));
    if (padr_log) {
        fprintf(padr_log, "# REINICIO tras el frame %u: vuelta al arranque (el frame sigue en %u)\n", padr_ultimo, padr_base);
        fflush(padr_log);
    }
    return padr_ultimo;
}

static void padr_consume(u32 frame) {
    u8* lib = DP(u8, PADR_LIB);
    u32 qcount = lib[3];
    /* RKO (06/11/26 07:40) — T7.16 (B): estática, no local: padr_consume corre en la corrutina del juego (pila en la RAM de
     * consola) y, con el mando en vivo, el host la rellena dentro de gos_host_call (entrada.c, llamar_fila → backend->fila).
     * Como el VaFrame de ventana.c (T7.14): nada del host escribe en la RAM de consola. Un solo hilo del juego la usa. */
    static EntradaFila fila;
    char r = entrada_fila(frame, motor_state, &fila); /* T7.3: 'R' tabla, 'V' vivo, 0 nada */

    if (r) {
        if (qcount != 0) {
            u32 q = padr_rd32(PADR_LIB + 8) + lib[1] * 0x34u;

            for (int k = 0; k < 13; k++) DP(gu32, q + 4 * k)->v = fila.w[k];
            entrada_inyectada(frame, &fila, r);
        } else {
            entrada_perdida(frame, r);
            r = 0;
        }
    }
    padr_scene(frame);
    if (padr_log) {
        u32 h = 0, btn = 0, a = PADR_HASH_LO;

        for (size_t k = 0; k <= PADR_NSKIP; k++) {   /* tramos entre huecos; el último acaba en PADR_HASH_HI */
            u32 end = k < PADR_NSKIP ? padr_skip[k][0] : PADR_HASH_HI;

            for (; a < end; a += 4) h = ((h << 5) | (h >> 27)) ^ padr_rd32(a);
            if (k < PADR_NSKIP) a = padr_skip[k][1];
        }
        if (qcount) btn = padr_rd32(padr_rd32(PADR_LIB + 8) + lib[1] * 0x34u);
        fprintf(padr_log, "%u %u %c %d %08x %08x", frame, qcount, r ? r : '-', (s32)padr_rd32(PADR_SCENE), btn, h);
        if (padr_heap_every > 0 && frame % (u32)padr_heap_every == 0) fprintf(padr_log, " %08x", padr_heap_hash());
        else fputs(" -", padr_log);   /* T5.72: 7.ª columna, hash del montón */
        if (padr_fifo) { /* T7.19 (A): 8.ª columna, la FIFO desde la fila anterior */
            padr_fifo_sumar();
            fprintf(padr_log, " %016" PRIx64, padr_fifo_h);
            padr_fifo_h = PADR_FNV_BASE;
        }
        if (padr_cjuego) { /* T8.15 (B): las columnas «juego», al final */
            fprintf(padr_log, " %08x", padr_juego_hash(0));
            if (padr_heap_every > 0 && frame % (u32)padr_heap_every == 0) {
                int desborde;
                u32 hm = padr_juego_monton(&desborde);

                if (desborde) fputs(" desborde", padr_log); /* más bloques de MusyX que SAL_NOTA_MAX: no vale */
                else fprintf(padr_log, " %08x", hm);
            } else
                fputs(" -", padr_log);
            if (padr_cjuego == 2) fprintf(padr_log, " %08x", padr_juego_hash(1)); /* T8.15 (B2): juego_sin_dtk */
        }
        if (padr_video) { /* T8.23 (A): la del vídeo, la última */
            fprintf(padr_log, " %u/%016" PRIx64 "/%u/%016" PRIx64, padr_vid_n[0], padr_vid_h[0], padr_vid_n[1], padr_vid_h[1]);
            padr_vid_n[0] = padr_vid_n[1] = 0;
            padr_vid_h[0] = padr_vid_h[1] = PADR_FNV_BASE;
        }
        fputc('\n', padr_log);
        /* RKO (10/12/26 18:40) — T9.18a (C), decisión del usuario: la fila de cada frame se vacía al disco en el acto. Si el port se cae
         * (sg4_modo_3mc_score, rc 139 desde T5.80), el búfer de stdio cortaba el registro en una fila distinta en cada variante del lockstep.
         * Solo con SCON4_PAD_LOG; el juego no cambia. */
        fflush(padr_log);
        if (padr_dump_at) padr_dump(frame);
    }
}

/* RKO (16/10/26 18:15) — T5.68: el volcado de frame data (SCON4_FRAMEDATA, port/src/os/framedata.c) va en este mismo
 * gancho, una vez por frame lógico y después de inyectar la fila del mando; solo lee la RAM de consola. Sin ninguna de
 * las tres variables el gancho sigue a NULL. */
int gos_framedata_init(void);
void gos_framedata_frame(void);

/* RKO (23/10/26 19:31) — T7.7: límite de frame de la FIFO de GX del port (SCON4_GXFIFO=bufer y SCON4_GXFIFO_LOG,
 * os/gxfifo_entorno.h): aquí, al empezar cada frame lógico y antes de inyectar la fila del mando, se cierra el frame
 * anterior (su lógica y el render que la sigue: en m_frame.c el render va antes del sondeo del mando) y empieza el de este
 * número. Mejor que el retrace de vi.c: con las esperas activas del tiempo virtual (gos_set_busy_ticks), el retrace llega
 * en cualquier OSRestoreInterrupts y puede partir un render; este punto del bucle, no. En T7.10 pasará a GXCopyDisp. */
#include "os/gxfifo_entorno.h"

/* RKO (24/10/26 19:23) — T7.10 (A1): hecho; este límite solo vale con SCON4_GXFIFO_LIMITE=pad (por defecto, la copia de
 * GXCopyDisp, os/gxfifo_entorno.h) */
/* RKO (24/10/26 21:15) — T7.11 (V2): el visor 2D (port/src/visor, scon4-core --visor o SCON4_VISOR_CAPTURAS) toma aquí su
 * instantánea, una vez por frame lógico (el estado tras el frame N-1, como el TSV de framedata.c) y ANTES de consumir la fila: la
 * pausa del port (la de entrada_sdl, dentro de entrada_fila, o la del propio visor, dentro de esta llamada) se ve con el estado
 * del frame en que se para. Solo lee la RAM de consola; NULL = sin visor (scon4-core lo pone). */
void (*gos_visor_frame)(void);
/* RKO (11/11/26 20:05) — T7.21a (B): la capa de interfaz de la ventana del juego (port/src/gfx/sobre.h) toma su instantánea en el mismo gancho,
 * pero DESPUÉS de consumir la fila, es decir, después de la pausa del port (que ocurre dentro de entrada_fila). El juego dibuja
 * antes de la lógica en cada vuelta (dibujar → este gancho + lógica → copia: medido por A en T7.21a), así que la ventana enseña
 * durante la pausa la imagen de la copia ANTERIOR, la del estado que se leyó en el gancho anterior: leyendo después de la pausa,
 * los paneles enseñan mientras dura el estado de la imagen que se ve, no el del frame siguiente (el visor 2D, que lee antes, enseña
 * el estado en que se ha parado el juego). El estado que lee visor_leer es el mismo antes y después de consumir la fila (la fila
 * va a la cola del mando de HSD, no a los luchadores). Solo lee la RAM de consola; NULL = sin capa (scon4-core lo pone). */
void (*gos_visor_despues)(void);
/* RKO (15/11/26 08:22) — T8.3 (A): la salida de sonido del host (port/src/audio/salida.c, au_frame): una vez por frame lógico, al final del
 * gancho, copia a su cola la foto del DVD-stream (solo lee; no bloquea). NULL = sin salida de sonido (la pone au_abrir). */
void (*gos_audio_frame)(void);
#include "musyx/mx_aux_hilo.h" /* RKO (03/12/26 14:45) — T9.12b-2 (B): D4 (SCON4_MUSYX_AUX): la junta del hilo de los auxiliares de MusyX */

static void padr_hook(void) {
    const u32 frame = padr_frame(); /* T8.7 (C): continuo tras un reinicio */

    mx_aux_hilo_juntar(); /* T9.12b-2 (B): lo que escribe el hilo de los auxiliares (reverb/eco en MEM1) entra en los hashes de esta fila; apagado, nada */
    padr_ultimo = frame, padr_visto = 1;
    if (gxfifo_por_frame() && gxfifo_limite_modo() == GXFIFO_LIMITE_PAD) gxfifo_limite(frame);
    if (gos_visor_frame) gos_visor_frame(); /* T7.11 (V2) */
    if (padr_volcar_ruta && frame == padr_volcar_f) { /* T10.9 */
        const int r = gos_estado_volcar(padr_volcar_ruta);

        fprintf(stderr, "scon4: SCON4_ESTADO_VOLCAR: %s el estado del frame %u en %s; se sale\n", r == 0 ? "volcado" : "NO se ha podido volcar",
                frame, padr_volcar_ruta);
        exit(r == 0 ? 0 : 2);
    }
    if (entrada_activa() || padr_log) padr_consume(frame);
    if (gos_visor_despues) gos_visor_despues(); /* T7.21a (B) */
    gos_framedata_frame();
    if (gos_audio_frame) gos_audio_frame(); /* T8.3 (A) */
}

/* lee el entorno una vez (desde PADInit, antes del primer frame del juego) */
static void padr_init(void) {
    static int done;
    const char* path;

    if (done++) return;
    entrada_juego(&padr_juego); /* T7.15 (A): antes de entrada_init (la tabla anclada lo necesita) */
    entrada_init(); /* T7.3: SCON4_PAD_REPLAY (tabla), SCON4_PAD_LIVE (vivo, SDL3), SCON4_PAD_RECORD (grabación) */
    if (entrada_semilla_activa()) gos_seed_hook = padr_seed; /* T7.15 (A): SCON4_SEED o tabla anclada */
    if ((path = getenv("SCON4_ESTADO_VOLCAR")) != NULL && *path) { /* T10.9: F:RUTA */
        char* e;
        unsigned long f = strtoul(path, &e, 10);

        if (e == path || *e != ':' || !e[1]) {
            fprintf(stderr, "scon4: SCON4_ESTADO_VOLCAR=%s: FRAME:RUTA\n", path);
            exit(2);
        }
        padr_volcar_f = (u32)f, padr_volcar_ruta = e + 1;
    }
    if ((path = getenv("SCON4_PAD_LOG")) != NULL && *path) {
        padr_log = fopen(path, "w");
        if (!padr_log) {
            fprintf(stderr, "scon4: SCON4_PAD_LOG: no se puede crear %s\n", path);
            exit(2);
        }
        padr_log_path = path;
        /* T5.72: SCON4_PAD_HEAP (cada cuántos frames va el hash del montón) y SCON4_PAD_DUMP (volcados) */
        if ((path = getenv("SCON4_PAD_HEAP")) != NULL && *path) {
            char* e;
            long v = strtol(path, &e, 10);

            if (*e || v < 0 || v > 0x7FFFFFFF) {
                fprintf(stderr, "scon4: SCON4_PAD_HEAP: «%s» no es un número de frames (0 = sin hash del montón)\n", path);
                exit(2);
            }
            padr_heap_every = (int)v;
        }
        if ((path = getenv("SCON4_PAD_DUMP")) != NULL && *path) padr_dump_at = path;
        /* T7.19 (A): SCON4_PAD_FIFO (8.ª columna); el diagnóstico se da de alta después de gxfifo_entorno (scon4-core lo llama
         * antes de arrancar el juego) y de los de gxdiag, gxdff y la ventana */
        if ((path = getenv("SCON4_PAD_FIFO")) != NULL && *path && strcmp(path, "0") != 0) {
            if (strcmp(path, "1") != 0) {
                fprintf(stderr, "scon4: SCON4_PAD_FIFO: «%s» no vale (1 = columna del hash de la FIFO; 0 o vacía = sin ella)\n", path);
                exit(2);
            }
            if (gx_fifo.modo != GXFIFO_BUFER) {
                fprintf(stderr, "scon4: SCON4_PAD_FIFO=1 necesita SCON4_GXFIFO=bufer (o --ventana)\n");
                exit(2);
            }
            if (gxfifo_diag_anadir(padr_fifo_cierre) != 0) {
                fprintf(stderr, "scon4: SCON4_PAD_FIFO: no quedan ranuras de diagnóstico en gxfifo (GXFIFO_DIAG_MAX)\n");
                exit(2);
            }
            padr_fifo = 1;
            padr_fifo_h = PADR_FNV_BASE;
            padr_fifo_pos = 0;
            padr_fifo_sumar(); /* lo escrito antes de PADInit va a la primera fila */
        }
        /* T8.15 (B): SCON4_PAD_JUEGO (las dos columnas de la parte de juego, sin MusyX ni el audio) */
        if ((path = getenv("SCON4_PAD_JUEGO")) != NULL && *path && strcmp(path, "0") != 0) {
            if (strcmp(path, "1") != 0 && strcmp(path, "2") != 0) { /* T8.15 (B2): + 2 = también sin el DTK */
                fprintf(stderr, "scon4: SCON4_PAD_JUEGO: «%s» no vale (1 = columnas de la parte de juego; 2 = y una 3.ª sin el DTK; 0 o vacía = sin ellas)\n", path);
                exit(2);
            }
            padr_cjuego = path[0] - '0';
        }
        /* T8.23 (A): SCON4_PAD_VIDEO (la columna del vídeo: teselas mostradas y búferes de AI DMA) */
        if ((path = getenv("SCON4_PAD_VIDEO")) != NULL && *path && strcmp(path, "0") != 0) {
            if (strcmp(path, "1") != 0) {
                fprintf(stderr, "scon4: SCON4_PAD_VIDEO: «%s» no vale (1 = columna del hash del vídeo; 0 o vacía = sin ella)\n", path);
                exit(2);
            }
            padr_video = 1;
            gos_video_hook = padr_video_hook;
        }
        fprintf(padr_log, "# RKO — SCON4_PAD_LOG: frame qcount fila(R=reproducida) escena botones(palabra 0) hash(.data..bss) "
                          "hash(montón; - = no calculado)%s%s%s%s\n",
                padr_fifo ? " fifo(FNV-1a 64 de los bytes de la FIFO de GX desde la fila anterior)" : "",
                padr_cjuego ? " juego(.data..bss sin MusyX, audio ni arranque) juego_monton(montón sin los bloques de MusyX ni la basura de OSAlloc; - = no calculado)" : "",
                padr_cjuego == 2 ? " juego_sin_dtk(como juego y sin el DTK)" : "",
                padr_video ? " video(fotogramas mostrados/FNV-1a 64 de sus teselas/búferes de AI DMA del vídeo/FNV-1a 64 de sus bytes, desde la fila anterior)" : "");
    }
    if (gos_framedata_init() || entrada_activa() || padr_log || gxfifo_por_frame() || gos_visor_frame ||
        gos_visor_despues || gos_audio_frame) /* T7.11: + el visor; T7.21a (B): + la capa de interfaz de la ventana; T8.3 (A): + el audio */
        gos_pad_replay_hook = padr_hook;
}
