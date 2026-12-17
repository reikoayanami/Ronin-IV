/* RKO (09/10/26 22:17) — T5.58: shims de la API de MusyX que llama el juego (el port aún no suena: F8).
 *
 * En el DOL, MusyX (libs/musyx, objetivo Dolphin, 2.0.3) va entero en su asm; en el port sus funciones eran stubs UNIMPL
 * que devuelven 0, y 0 no es «sin sonido»: sndFXStartPara daba la voz 0 a todos los efectos y sndFXCheck(0) = 0 decía
 * que esa voz seguía sonando para siempre. Aquí van shims propios (escritos desde el asm de GNT4, con libs/musyx solo
 * como referencia de la semántica) con este modelo:
 *   - CADA EFECTO TERMINA EN CUANTO EMPIEZA: sndFXStartPara da un id de voz nuevo, como MusyX con una voz libre, y
 *     sndFXCheck dice de cualquier id que ya no existe (SND_ID_ERROR); sndFXKeyOff/sndFXCtrl sobre una voz que no
 *     existe devuelven FALSE. Es lo que ve el juego en la consola cuando el sonido ya ha acabado.
 *   - Lo que MusyX hace con memoria DEL JUEGO sí es fiel: las reservas y liberaciones que pasa por los ganchos de
 *     sndSetHooks (salMalloc/salFree, musyx_mem.c; en GNT4 van al heap de HSD), con los mismos tamaños y en el mismo
 *     orden, y lo que escribe en las estructuras de los efectos auxiliares que el juego le da (reverberación en
 *     lbl_80241CC8, eco en lbl_80241A78): esas funciones (prepare/update/shutdown, ReverbHICreate/Modify) son C completo
 *     del asm. En la consola sndInit y los dos «prepare» se quedan unos 370 KB del heap de HSD; sin ellos el port
 *     tendría ese margen de más y todas las direcciones de después movidas.
 *   - El resto del estado de MusyX (voces, tablas de datos, DSP, ARAM, AI) no se reproduce, salvo las variables del
 *     DOL que necesitan los shims y que significan lo mismo que en MusyX: salHooks, sndActive y vidCurrentId.
 * Firmas: las de MusyX (u8/u16 como en libs/musyx/include/musyx/musyx.h); los llamadores del port declaran s32/u32 en
 * su TU y el ABI del host es compatible (el shim solo mira los bits bajos, como el clrlwi del asm). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* RKO (22/10/26 11:20) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
double msl_pow(double x, double y);

#include "game/sdk.h"
#include "guest/ppcfp.h"
/* RKO (18/11/26 20:16) — T8.9 (orq): sndSetHooks, sndInit, sndPushGroup y sndPopGroup pasan a port/src/musyx/ (el C del port, con
 * el sonido encendido; hasta T8.14, SCON4_MUSYX=c); aquí quedan sus shims como mxs_* (los llaman esas funciones con gos_musyx() == 0: lo de siempre). */
#include "musyx/mx_port.h"
/* RKO (18/11/26 20:34) — T8.9 (C): con gos_musyx() == 1 (el sonido encendido; hasta T8.14, SCON4_SONIDO=1 SCON4_MUSYX=c) las entradas de la API que aún no tienen C (sndVolume,
 * sndMasterVolume, sndOutputMode, sndSetAuxProcessingCallbacks y las cuatro sndFX*) NO usan su shim: el juego tiene que ver el MusyX del asm.
 * Se comportan como su stub UNIMPL: mx_asm avisa y devuelve 0 (tolerante) o aborta (estricto) con su dirección del DOL, como gunimpl_hit. El
 * árbol híbrido privado (build/t89/c) cambia el cuerpo de mx_asm por el intérprete del asm con estos argumentos (enteros; los variádicos de
 * sndFXStartPara incluidos), por eso cada entrada los pasa todos. Las de reverb/eco (C completo desde T5.58) no cambian. Con gos_musyx() == 0,
 * lo de siempre. */
#include "guestfn.h"
#include <stdarg.h>
u32 mx_asm(u32 addr, const char* name, void* caller, u32 n, const u32* a);
u32 mx_asm(u32 addr, const char* name, void* caller, u32 n, const u32* a) {
    (void)n, (void)a;
    return (u32)gunimpl_hit(addr, name, caller);
}
#define MX_ASM(addr, name, n, a) mx_asm(addr, name, __builtin_return_address(0), n, a)

#ifndef SND_ID_ERROR /* RKO (18/11/26 20:36) — T8.9 (C): ya la trae mx_tipos.h (mx_port.h) */
#define SND_ID_ERROR 0xFFFFFFFFu
#endif

#define MX_U8(b, o)  (((gu8*)((u8*)(b) + (o)))->v)
#define MX_U16(b, o) (((gu16*)((u8*)(b) + (o)))->v)
#define MX_U32(b, o) (((gu32*)((u8*)(b) + (o)))->v)
#define MX_S32(b, o) (((gs32*)((u8*)(b) + (o)))->v)
#define MX_F32(b, o) (((gf32*)((u8*)(b) + (o)))->v)

void* salMalloc(u32 len);           /* musyx_mem.c */
void* salMallocPhysical(u32 len);
void salFree(void* addr);

/* variables de MusyX en el DOL (las locales llevan la dirección en el nombre: tools/gen_guest.py) */
extern gu32 salHooks[3];                 /* SND_HOOKS_EX: malloc, mallocPhysical, free (direcciones de consola) */
extern gu8 sndActive;                    /* 1 tras sndInit */
extern gu32 vidCurrentId_80277BB8;       /* siguiente id público de voz (synthvoice.c, get_newvid) */
/* constantes de reverb.c y tabla de longitudes de sus líneas de retardo */
extern gf32 lbl_8027C518;                /* 0.0 */
extern gf32 lbl_8027C51C;                /* 1.0 */
extern gf32 lbl_8027C520;                /* 0.01: tiempo mínimo */
extern gf32 lbl_8027C524;                /* 10.0: tiempo máximo */
extern gf32 lbl_8027C528;                /* 0.1: retardo previo máximo */
extern gf32 lbl_8027C52C;                /* 32000.0: frecuencia de mezcla */
extern gf64 lbl_8027C530;                /* 10.0 (base de pow) */
extern gf32 lbl_8027C538;                /* 0.05: amortiguación mínima */
extern gf32 lbl_8027C53C;                /* 0.8 */
extern gu32 lbl_802229C0[8];             /* 0x6FD, 0x7CF, 0x91D (paso total), 0x1B1, 0x95 y 0x2F/0x49/0x43 (por canal) */

/* profundidad de la pila de grupos (en MusyX, gsCurrent->sp sobre gsDefault; el shim no monta la pila) */
static s16 group_sp;

#ifdef SCON4_MUSYX_STATS
/* solo depuración (compilar con -DSCON4_MUSYX_STATS): recuento de llamadas al salir */
enum { ST_START, ST_CHECK, ST_KEYOFF, ST_CTRL, ST_PUSH, ST_POP, ST_N };
static const char* const st_name[ST_N] = {"sndFXStartPara", "sndFXCheck", "sndFXKeyOff", "sndFXCtrl", "sndPushGroup",
                                          "sndPopGroup"};
static unsigned long st_count[ST_N];
static void st_report(void) {
    fprintf(stderr, "MUSYX:");
    for (int i = 0; i < ST_N; i++) fprintf(stderr, " %s=%lu", st_name[i], st_count[i]);
    fprintf(stderr, " vid=%u\n", vidCurrentId_80277BB8.v);
}
static void st_hit(int i) {
    static int reg;
    if (!reg++) atexit(st_report);
    st_count[i]++;
}
#define ST(i) st_hit(i)
#else
#define ST(i) ((void)0)
#endif

/* sndSetHooks (HARDWARE.C): copia {malloc, free}; en 2.0.3 sin la variante Ex, mallocPhysical = malloc. Lo leen
 * salMalloc/salMallocPhysical/salFree. */
void mxs_sndSetHooks(void* hooks) {
    gu32* h = (gu32*)hooks;

    salHooks[0].v = h[0].v;
    salHooks[1].v = h[0].v;
    salHooks[2].v = h[1].v;
}

/* ---- sndInit (snd_init.c) ----
 * MusyX: voces y estudios con tope (64, 8), hwInit (AI, control de la DSP, DSP) y, si va bien, DoInit (pila de grupos,
 * datos/ARAM, secuenciador, sintetizador, streaming, muestras virtuales, 3D), sndActive = 1 y devuelve 0; si hwInit
 * falla, -1 sin activar. Shim: solo el tráfico de memoria de esas fases, en el orden del asm:
 *   salInitAi           0xA00 (búfer de la AI; sin él, fallo)
 *   salInitDspCtrl      0x800 (lista de órdenes), 0x280 (surround), voces·0xF8 (dspVoice, el único con salMalloc),
 *                       voces·0x40 (ITD): sin cualquiera de ellos, fallo; por voz 0xC4 y 0x80 (sin comprobar); por
 *                       estudio 0x36 y 0x3C00 y al final 0x100 (historial HRTF), con fallo si alguno es NULL
 *   aramInit (dataInit) 0x500 de ceros para limpiar la ARAM por DMA, liberados al acabar
 *   synthInit           voces·0x458 (synthVoice)
 * y el estado que usan los demás shims: vidCurrentId = 0 (vidInit), pila de grupos vacía, sndActive. Lo demás (tablas,
 * registros de la DSP, contenido de los búferes, AI/ARAM del SDK) es interno de MusyX y no lo relee el juego. GNT4 la
 * llama una vez desde AudioInit con (0x20, 0, 0x20, 8, 0, 0x600000) y no mira el resultado. */
static s32 musyx_hw_init(u32 nv, u32 ns) {
    u32 i;

    if (salMallocPhysical(0xA00) == NULL) return -1;
    if (salMallocPhysical(0x800) == NULL) return -1;
    if (salMallocPhysical(0x280) == NULL) return -1;
    if (salMalloc(nv * 0xF8) == NULL) return -1;
    if (salMallocPhysical(nv << 6) == NULL) return -1;
    for (i = 0; i < nv; i++) {
        salMallocPhysical(0xC4);
        salMallocPhysical(0x80);
    }
    for (i = 0; i < ns; i++) {
        if (salMallocPhysical(0x36) == NULL) return -1;
        if (salMallocPhysical(0x3C00) == NULL) return -1;
    }
    if (salMallocPhysical(0x100) == NULL) return -1;
    return 0;
}

s32 mxs_sndInit(u8 voices, u8 music, u8 sfx, u8 studios, u32 flags, u32 aramSize) {
    u32 nv = voices <= 0x40 ? voices : 0x40;
    u32 ns = studios <= 8 ? studios : 8;

    (void)music, (void)sfx, (void)flags, (void)aramSize;
    sndActive.v = 0;
    if (musyx_hw_init(nv, ns) != 0) return -1;
    salFree(salMallocPhysical(0x500));
    salMalloc(nv * 0x458);
    vidCurrentId_80277BB8.v = 0;
    group_sp = 0;
    sndActive.v = 1;
    return 0;
}

/* ---- volumen y salida (snd_synthapi.c): void, solo cambian el estado del sintetizador (synthVolume, synthFlags,
 * HRTF) que no relee el juego. Sin efecto en el port. ---- */
/* RKO (19/11/26 07:23) — T8.12 (B): las 8 entradas de snd_synthapi.c (sndVolume, sndMasterVolume, sndOutputMode,
 * sndSetAuxProcessingCallbacks y las cuatro sndFX*) pasan a port/src/musyx/snd_synthapi.c (el C del port, con el sonido encendido); aquí quedan
 * sus shims como mxs_*, sin la rama de gos_musyx() (las llaman esas entradas con gos_musyx() == 0: lo de siempre). mx_asm/MX_ASM se quedan
 * sin uso en este fichero (los parchea el oráculo, tools/musyx/oraculo/hib_prep.py). */
void mxs_sndVolume(u8 volume, u16 time, u8 volgroup) {
    (void)volume, (void)time, (void)volgroup;
}

void mxs_sndMasterVolume(u8 volume, u16 time, u8 music, u8 fx) {
    (void)volume, (void)time, (void)music, (void)fx;
}

void mxs_sndOutputMode(u32 mode) {
    (void)mode;
}

/* sndSetAuxProcessingCallbacks: MusyX anota los callbacks del estudio (synthAuxA/B…) y los llama en cada frame de la
 * DSP (5 ms) con los búferes de mezcla. Sin DSP en el port no se llaman nunca; void. */
void mxs_sndSetAuxProcessingCallbacks(u8 studio, void* auxA, void* userA, u8 midiA, u32 seqIdA, void* auxB, void* userB,
                                      u8 midiB, u32 seqIdB) {
    (void)studio, (void)auxA, (void)userA, (void)midiA, (void)seqIdA, (void)auxB, (void)userB, (void)midiB,
        (void)seqIdB;
}

/* ---- efectos (snd_synthapi.c) ---- */

/* sndFXStartPara: MusyX busca el efecto en las tablas de los grupos cargados (dataGetFX), reserva una voz
 * (synthStartSound) y le aplica numPara pares (controlador, valor) de los variádicos; devuelve el id público de la voz,
 * un contador que empieza en 0 y salta SND_ID_ERROR, o SND_ID_ERROR si no hay efecto o voz libre. Shim: con sndActive,
 * un id nuevo del mismo contador (la voz «acaba» al momento: los controladores no tienen a quién aplicarse); sin
 * sndInit, SND_ID_ERROR (sin datos no hay efecto). No mira si fid está en un grupo cargado: en la consola los grupos
 * del sistema y de los personajes sí lo están. El juego guarda el id en la lista de voces (fn_800D0604) o en el
 * destino de sound_play (p. ej. el personaje +0x840) y solo lo compara con -1. */
u32 mxs_sndFXStartPara(u16 fid, u8 vol, u8 pan, u8 studio, u8 numPara) {   /* T8.12 (B): sin los variádicos (no los mira) */
    u32 v;

    (void)fid, (void)vol, (void)pan, (void)studio, (void)numPara;
    ST(ST_START);
    if (!sndActive.v) return SND_ID_ERROR;
    do {
        v = vidCurrentId_80277BB8.v++;
    } while (v == SND_ID_ERROR);
    return v;
}

/* sndFXCheck: el mismo id si la voz sigue viva (vidGetInternalId != -1) y SND_ID_ERROR si ya no existe. Shim: siempre
 * SND_ID_ERROR (todas han terminado). Los llamadores (fn_800D0680, fn_801A7898/7950, fn_800D059C, chr_act +0x840)
 * devuelven entonces los nodos de la lista de voces a la libre y dejan el personaje sin voz pendiente (-1), en vez de
 * creer que la voz 0 suena siempre (que agotaba los 0x21 nodos y recorría la lista en cada sonido nuevo). */
u32 mxs_sndFXCheck(u32 vid) {
    (void)vid;
    ST(ST_CHECK);
    return SND_ID_ERROR;
}

/* sndFXKeyOff (synthSendKeyOff) y sndFXCtrl (synthFXSetCtrl): TRUE si alguna voz de la cadena del id existía. Shim:
 * FALSE (no hay voces). El juego no mira el resultado y solo los llama tras un sndFXCheck != -1. */
u32 mxs_sndFXKeyOff(u32 vid) {
    (void)vid;
    ST(ST_KEYOFF);
    return 0;
}

u32 mxs_sndFXCtrl(u32 vid, u8 ctrl, u8 value) {
    (void)vid, (void)ctrl, (void)value;
    ST(ST_CTRL);
    return 0;
}

/* ---- grupos de sonido (s_data.c) ----
 * sndPushGroup: con sndActive y menos de 0x80 grupos apilados, busca gid en la cadena de GROUP_DATA del proyecto
 * (+0x0 desplazamiento al siguiente, -1 = fin; +0x4 id, u16); si está, registra sus muestras, macros, curvas, mapas,
 * capas y tabla de efectos (MusyX escribe recuentos y direcciones de ARAM en el directorio de muestras que le da el
 * juego, que el juego no interpreta), apila el grupo y devuelve TRUE; si no, FALSE. Shim: el mismo resultado y la
 * misma profundidad, sin registrar nada (ninguna voz va a usar los datos). Lo llama fn_800D0794 (code_800cf300.c),
 * con C desde T5.59 (RKO 10/10/26 15:48). */
u32 mxs_sndPushGroup(void* prj_data, u16 gid, void* samples, void* sdir, void* pool) {
    const u8* g = (const u8*)prj_data;
    u32 next;

    (void)samples, (void)sdir, (void)pool;
    ST(ST_PUSH);
    if (!sndActive.v || group_sp >= 0x80) return 0;
    while ((next = MX_U32(g, 0x0)) != 0xFFFFFFFFu) {
        if (MX_U16(g, 0x4) == gid) {
            group_sp++;
            return 1;
        }
        g = DP(u8, GADDR(prj_data) + next);   /* add en 32 bits */
    }
    return 0;
}

/* sndPopGroup: desapila el último grupo (sin comprobar que haya), mata sus voces y emisores, quita sus datos y devuelve
 * siempre TRUE. Shim: lo mismo con la profundidad. El juego (fn_800D0720) solo desapila si cargó más de uno. */
u32 mxs_sndPopGroup(void) {
    ST(ST_POP);
    group_sp--;
    return 1;
}

/* ---- efectos auxiliares: reverberación HI (reverb.c, reverb_fx.c) ----
 * SND_AUX_REVERBHI (0x1E0 B, en lbl_80241CC8). Trabajo de MusyX (+0x0-0x1C3): 9 líneas en serie de 0x14 B en +0x0 y 9
 * de paso total en +0xB4 (n = canal·3 + j; cada una: +0x0 posición de entrada, +0x4 de salida, +0x8 tamaño en bytes,
 * +0xC búfer, +0x10 último valor), +0x168 coloración, +0x16C coeficientes de las de paso total (9), +0x190 valor de
 * paso bajo por canal (3), +0x19C mezcla, +0x1A0 amortiguación ya convertida, +0x1A4 retardo previo en muestras,
 * +0x1A8 diafonía, +0x1AC y +0x1B8 búferes del retardo previo (3 y 3, los mismos). Parámetros del juego: +0x1C4
 * tempDisableFX (u8), +0x1C8 coloración, +0x1CC mezcla, +0x1D0 tiempo, +0x1D4 amortiguación, +0x1D8 retardo previo,
 * +0x1DC diafonía. reverb.c de GNT4 no casa con libs/musyx: esto sale del asm. */

/* parámetros en rango (fcmpo con blt/bgt; el último, ble a «válido»): un NaN pasa todos */
static s32 revhi_params_ok(f32 col, f32 time, f32 mix, f32 damp, f32 pre, f32 cross) {
    f32 lo = lbl_8027C518.v, hi = lbl_8027C51C.v;

    if (col < lo || col > hi) return 0;
    if (time < lbl_8027C520.v || time > lbl_8027C524.v) return 0;
    if (mix < lo || mix > hi) return 0;
    if (cross < lo || cross > hi) return 0;
    if (damp < lo || damp > hi) return 0;
    if (pre < lo || pre > lbl_8027C528.v) return 0;
    return 1;
}

/* línea de retardo de n muestras en rv + off: (n + 2)·4 B a 0, último valor 0.0; la salida se coloca primero media
 * línea por detrás de la entrada y luego, con las dos a 0, n muestras por detrás (las vueltas con signo, como el asm) */
static void revhi_line(u8* rv, u32 off, u32 n) {
    u32 len = n + 2, size = len << 2;
    void* p = salMalloc(size);

    MX_U32(rv, off + 0x8) = size;
    MX_U32(rv, off + 0xC) = GADDR(p);
    memset(DP(void, MX_U32(rv, off + 0xC)), 0, size);
    MX_F32(rv, off + 0x10) = lbl_8027C518.v;
    MX_S32(rv, off + 0x4) = MX_S32(rv, off + 0x0) - (((s32)len >> 1) << 2);
    while (MX_S32(rv, off + 0x4) < 0) MX_S32(rv, off + 0x4) += MX_S32(rv, off + 0x8);
    MX_S32(rv, off + 0x0) = 0;
    MX_S32(rv, off + 0x4) = 0;
    MX_S32(rv, off + 0x4) = MX_S32(rv, off + 0x0) - (s32)(n << 2);
    while (MX_S32(rv, off + 0x4) < 0) MX_S32(rv, off + 0x4) += MX_S32(rv, off + 0x8);
}

/* ReverbHICreate: fuera de rango, FALSE sin tocar nada. Si no, el trabajo a 0 y, por canal, las 3 líneas de paso total
 * (tabla[0..2], con su coeficiente 10^(-3·n / (32000·tiempo)) por pow de MSL, como float) y las 3 en serie (tabla[3],
 * tabla[4] y tabla[5 + canal]); luego coloración, mezcla, diafonía y la amortiguación (con suelo 0.05) convertida a
 * 1 - (0.05 + 0.8·a); el retardo previo fctiwz(32000·retardo) y, si no es 0, sus tres búferes de retardo·4 B a 0 (si es 0,
 * sus campos a 0). Devuelve TRUE.
 * RKO (19/11/26 13:24) — T8.14 (C): estas 7 (ReverbHICreate/Modify, Prepare/UpdateSettings de la reverb HI y Shutdown/UpdateSettings/
 * Prepare del eco) pasan a port/src/musyx/{reverb,reverb_fx,delay_fx}.c (el C de MusyX); aquí quedan sus shims como mxs_* (mx_port.h),
 * llamándose entre ellos: los llama esa entrada con gos_musyx() == 0 (lo de siempre). */
u32 mxs_ReverbHICreate(void* rev, f32 col, f32 time, f32 mix, f32 damp, f32 pre, f32 cross) {
    u8* rv = (u8*)rev;
    f32 st, d;
    u32 c, j, i;

    if (!revhi_params_ok(col, time, mix, damp, pre, cross)) return 0;
    memset(rv, 0, 0x1C4);
    st = PPC_FMULS(lbl_8027C52C.v, time);
    for (c = 0; c < 3; c++) {
        for (j = 0; j < 3; j++) {
            u32 n = c * 3 + j;
            f32 e;

            revhi_line(rv, 0xB4 + n * 0x14, lbl_802229C0[j].v);
            e = (f32)(s32)(lbl_802229C0[j].v * (u32)-3) / st;   /* fsubs del entero (exacto) y fdivs */
            MX_F32(rv, 0x16C + n * 4) = PPC_FRSP(msl_pow(lbl_8027C530.v, (f64)e));   /* T5.73: pow de MSL */
        }
        for (j = 0; j < 2; j++) revhi_line(rv, (c * 3 + j) * 0x14, lbl_802229C0[3 + j].v);
        revhi_line(rv, c * 0x3C + 0x28, lbl_802229C0[5 + c].v);
        MX_F32(rv, 0x190 + c * 4) = lbl_8027C518.v;
    }
    MX_F32(rv, 0x168) = col;
    MX_F32(rv, 0x19C) = mix;
    MX_F32(rv, 0x1A8) = cross;
    MX_F32(rv, 0x1A0) = damp;
    if (MX_F32(rv, 0x1A0) < lbl_8027C538.v) MX_F32(rv, 0x1A0) = lbl_8027C538.v;
    d = PPC_FMULS(lbl_8027C53C.v, MX_F32(rv, 0x1A0));
    d = lbl_8027C538.v + d;                 /* fadds: frA es la constante (sin NaN) */
    MX_F32(rv, 0x1A0) = lbl_8027C51C.v - d;
    MX_S32(rv, 0x1A4) = PPC_FCTIWZ(PPC_FMULS(lbl_8027C52C.v, pre));
    if (MX_S32(rv, 0x1A4) != 0) {
        for (i = 0; i < 3; i++) {
            void* p = salMalloc(MX_U32(rv, 0x1A4) << 2);

            MX_U32(rv, 0x1AC + i * 4) = GADDR(p);
            MX_U32(rv, 0x1B8 + i * 4) = GADDR(p);
            memset(DP(void, MX_U32(rv, 0x1AC + i * 4)), 0, MX_U32(rv, 0x1A4) << 2);
        }
    } else {
        MX_S32(rv, 0x1A4) = 0;
        MX_U32(rv, 0x1B8) = 0;
        MX_U32(rv, 0x1AC) = 0;
        MX_U32(rv, 0x1BC) = 0;
        MX_U32(rv, 0x1B0) = 0;
        MX_U32(rv, 0x1C0) = 0;
        MX_U32(rv, 0x1B4) = 0;
    }
    return 1;
}

/* ReverbHIModify: con los parámetros en rango, libera los búferes de las 9 líneas en serie, los de las 9 de paso total
 * y, con retardo previo, sus 3, y vuelve a crear (devuelve lo de ReverbHICreate); fuera de rango, FALSE sin tocar nada. */
u32 mxs_ReverbHIModify(void* rev, f32 col, f32 time, f32 mix, f32 damp, f32 pre, f32 cross) {
    u8* rv = (u8*)rev;
    u32 i;

    if (!revhi_params_ok(col, time, mix, damp, pre, cross)) return 0;
    for (i = 0; i < 9; i++) salFree(DP(void, MX_U32(rv, i * 0x14 + 0xC)));
    for (i = 0; i < 9; i++) salFree(DP(void, MX_U32(rv, i * 0x14 + 0xC0)));
    if (MX_S32(rv, 0x1A4) != 0) {
        for (i = 0; i < 3; i++) salFree(DP(void, MX_U32(rv, 0x1AC + i * 4)));
    }
    return mxs_ReverbHICreate(rev, col, time, mix, damp, pre, cross);
}

/* sndAuxCallbackPrepareReverbHI: tempDisableFX = 0 y ReverbHICreate(coloración, tiempo, mezcla, amortiguación,
 * retardo previo, diafonía); devuelve lo que devuelva. GNT4 la llama una vez (fn_800D01C4) y no mira el resultado. */
u32 mxs_sndAuxCallbackPrepareReverbHI(void* rev) {
    u8* r = (u8*)rev;

    MX_U8(r, 0x1C4) = 0;
    return mxs_ReverbHICreate(rev, MX_F32(r, 0x1C8), MX_F32(r, 0x1D0), MX_F32(r, 0x1CC), MX_F32(r, 0x1D4), MX_F32(r, 0x1D8),
                          MX_F32(r, 0x1DC));
}

/* sndAuxCallbackUpdateSettingsReverbHI: tempDisableFX = 1, ReverbHIModify y tempDisableFX = 0; devuelve TRUE. La llama
 * la VM (fn_800D0010, preajustes 1-4); sin alcanzar en la ejecución larga de T5.58. */
u32 mxs_sndAuxCallbackUpdateSettingsReverbHI(void* rev) {
    u8* r = (u8*)rev;

    MX_U8(r, 0x1C4) = 1;
    mxs_ReverbHIModify(rev, MX_F32(r, 0x1C8), MX_F32(r, 0x1D0), MX_F32(r, 0x1CC), MX_F32(r, 0x1D4), MX_F32(r, 0x1D8),
                   MX_F32(r, 0x1DC));
    MX_U8(r, 0x1C4) = 0;
    return 1;
}

/* ---- efectos auxiliares: eco (delay_fx.c) ----
 * SND_AUX_DELAY (0x60 B, en lbl_80241A78): +0x0 currentSize[3], +0xC currentPos[3], +0x18 currentFeedback[3], +0x24
 * currentOutput[3], +0x30/+0x34/+0x38 búferes izquierdo, derecho y surround, +0x3C delay[3] (ms), +0x48 feedback[3] y
 * +0x54 output[3] (%), los que rellena el juego. */

/* sndAuxCallbackShutdownDelay: si hay búfer izquierdo, libera los tres; TRUE */
u32 mxs_sndAuxCallbackShutdownDelay(void* del) {
    u8* d = (u8*)del;

    if (MX_U32(d, 0x30) != 0) {
        salFree(DP(void, MX_U32(d, 0x30)));
        salFree(DP(void, MX_U32(d, 0x34)));
        salFree(DP(void, MX_U32(d, 0x38)));
    }
    return 1;
}

/* sndAuxCallbackUpdateSettingsDelay: Shutdown y, por canal, tamaño = ((delay - 5)·32 + 0x9F) / 160 bloques de 5 ms
 * (mulhwu por 0xCCCCCCCD y >> 7: división sin signo exacta, en 32 bits), posición 0, feedback·128/100 y output·128/100
 * (mulhwu por 0x51EB851F y >> 5); reserva tamaño·0x280 B por canal (izquierdo, derecho, surround), los pone a 0 (de
 * palabra en palabra, tamaño·0xA0, releyendo el tamaño) y devuelve TRUE. */
u32 mxs_sndAuxCallbackUpdateSettingsDelay(void* del) {
    u8* d = (u8*)del;
    u32 c, i;

    mxs_sndAuxCallbackShutdownDelay(del);
    for (c = 0; c < 3; c++) {
        MX_U32(d, c * 4) = ((MX_U32(d, 0x3C + c * 4) - 5u) * 32u + 0x9Fu) / 160u;
        MX_U32(d, 0xC + c * 4) = 0;
        MX_U32(d, 0x18 + c * 4) = (MX_U32(d, 0x48 + c * 4) << 7) / 100u;
        MX_U32(d, 0x24 + c * 4) = (MX_U32(d, 0x54 + c * 4) << 7) / 100u;
    }
    MX_U32(d, 0x30) = GADDR(salMalloc(MX_U32(d, 0x0) * 0x280u));
    MX_U32(d, 0x34) = GADDR(salMalloc(MX_U32(d, 0x4) * 0x280u));
    MX_U32(d, 0x38) = GADDR(salMalloc(MX_U32(d, 0x8) * 0x280u));
    {
        gu32* b[3];   /* los tres punteros se leen antes de los bucles */

        for (c = 0; c < 3; c++) b[c] = DP(gu32, MX_U32(d, 0x30 + c * 4));
        for (c = 0; c < 3; c++) {
            for (i = 0; i < MX_U32(d, c * 4) * 0xA0u; i++) b[c][i].v = 0;
        }
    }
    return 1;
}

/* sndAuxCallbackPrepareDelay: búfer izquierdo a 0 (nada que liberar) y UpdateSettings; TRUE. GNT4 la llama una vez
 * (fn_800D01C4) con delay 250/250/10 ms: 49, 49 y 1 bloques. */
u32 mxs_sndAuxCallbackPrepareDelay(void* del) {
    MX_U32((u8*)del, 0x30) = 0;
    return mxs_sndAuxCallbackUpdateSettingsDelay(del);
}
