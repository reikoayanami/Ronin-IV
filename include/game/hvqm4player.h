/* RKO (23/11/26 13:43) — T8.22 (C): contrato del reproductor HVQM4 del juego (game/HVQM4PlayerEx.c, 0x800C9DCC-0x800CC43C de G4NJDA) para el
 * C del port. Cabecera de include/ (no del port): la incluyen el #else de src/game/HVQM4PlayerEx.c y de src/game/movie_sub_HVQM.c, y el
 * port (video_repro.c de D); check.sh la compila sola con -Iinclude, así que no incluye nada de port/include.
 *
 * - DECISIÓN 16 (ADR 007): el reproductor vive en la RAM de consola (lo reserva fn_800CAC08 con fn_800CA154, 0x460 B), solo enteros, en
 *   big-endian (DISC_STRUCT); los punteros de dentro son gmem_u32 (DP()/DP_SET()/GADDR()), nunca del host. Nada de `long`.
 * - Las funciones reciben punteros del host a la RAM de consola (como el C del decodificador, port/include/hvqm4/hvqm4_port.h) y los
 *   enteros como u32/s32 (el registro, como lo ve el asm); las truncaciones, donde las haga el asm.
 * - Los desplazamientos salen del asm del DOL (build/G4NJDA/asm/game/HVQM4PlayerEx.s): fn_800CAC08 (abrir), fn_800CB000 (cerrar),
 *   fn_800CB120 (el hilo), fn_800CB378, fn_800CB8CC, fn_800CBA88, devc_open, fn_800CBCF8, fn_800CA3F8/fn_800CA7A8 (las dos colas).
 *   Nombres de los campos de la cabecera del fichero, de Tilka/hvqm4 (LGPL: solo los nombres); el resto, propios.
 * - El SeqObj (+0x48, 0xC), el OSThread (+0x78, 0x318) y la VideoInfo (+0x38) van como bytes: sus tipos son del port
 *   (hvqm4_port.h, os/gos.h) y esta cabecera no los incluye; el C hace el cast (`(HVQM4SeqObj*)p->seq`).
 * - Cambios a este contrato: solo avisando en build/t822/AVISOS.md (A, B, C y D compilan contra él). */
#ifndef GAME_HVQM4PLAYER_H
#define GAME_HVQM4PLAYER_H
#include "game/cxx.h"
#include "guest/gtypes.h"
#include "guest/gmem.h"

EXTERN_C_BEGIN

/* ---- Cola de PCM (fn_800CA3F8(tam, n): un bloque de 0x20 + n nodos de 0x10 + n búferes alineados a 64). Dos listas simples con
 * candado (OSDisableInterrupts): la LIBRE por nodo+0 (fn_800CA2FC sacar, fn_800CA36C meter) y la LLENA por nodo+4 con contador
 * (fn_800CA20C sacar, fn_800CA288 meter, fn_800CA1D4 mirar la cabeza, fn_800CA1CC contar). Al crearla, todos en la libre. */
typedef struct DISC_STRUCT H4PcmNodo {
    gmem_u32 sig_libre;    /* 0x0: H4PcmNodo* de consola (0 = último) */
    gmem_u32 sig_llena;    /* 0x4 */
    u32 bytes;             /* 0x8: fn_800CB644: muestras de la trama × 4 (estéreo s16) */
    gmem_u32 buf;          /* 0xC: el búfer (alineado a 64) */
} H4PcmNodo;
GMEM_ASSERT_SIZE(H4PcmNodo, 0x10);

typedef struct DISC_STRUCT H4PcmCola {
    gmem_u32 libre;        /* 0x00: H4PcmNodo* (cabeza de la libre) */
    gmem_u32 libre_fin;    /* 0x04 */
    gmem_u32 llena;        /* 0x08: cabeza de la llena */
    gmem_u32 llena_fin;    /* 0x0C */
    u32 n_llena;           /* 0x10 */
} H4PcmCola;               /* en el bloque, +0x20 = el primer nodo */
GMEM_ASSERT_SIZE(H4PcmCola, 0x14);

/* ---- Cola de fotogramas (fn_800CA7A8(tam, n): un bloque de 0x20 + n nodos de 0x18 + n búferes alineados a 64). Un ANILLO doble
 * (nodo+0/+4, circular) de todos los búferes, del que fn_800CA644 saca el primero con `en_uso` = 0 y fn_800CA718 mete al final; y la
 * cola de MOSTRAR por nodo+8 con contador (fn_800CA554 sacar, fn_800CA5D0 meter, fn_800CA51C mirar, fn_800CA514 contar). */
typedef struct DISC_STRUCT H4ImgNodo {
    gmem_u32 sig;          /* 0x00: H4ImgNodo* (anillo) */
    gmem_u32 ant;          /* 0x04 */
    gmem_u32 sig_mostrar;  /* 0x08 */
    u32 tam;               /* 0x0C: el `tam` de fn_800CA7A8 (= +0x3F0 del reproductor) */
    gmem_u32 buf;          /* 0x10: Y, U y V seguidos (lo que decodifica HVQM4Decode*pic) */
    u32 en_uso;            /* 0x14: 1 = en la cola de mostrar o mostrándose; fn_800CAB14(nodo, 0) lo libera */
} H4ImgNodo;
GMEM_ASSERT_SIZE(H4ImgNodo, 0x18);

typedef struct DISC_STRUCT H4ImgCola {
    gmem_u32 anillo;       /* 0x0: H4ImgNodo* */
    gmem_u32 mostrar;      /* 0x4: cabeza de la de mostrar */
    gmem_u32 mostrar_fin;  /* 0x8 */
    u32 n_mostrar;         /* 0xC */
} H4ImgCola;
GMEM_ASSERT_SIZE(H4ImgCola, 0x10);

/* ---- Imagen de trabajo del decodificador (3 en +0x400/+0x414/+0x428; +0x3F4/+0x3F8/+0x3FC = pasada, presente y futura). fn_800CB8CC
 * decodifica en la presente (+0x3F8) y pone hecha = pendiente = 1 y marca = el u32 de +0 del fotograma; fn_800CB7DC la manda a la cola
 * de mostrar (pendiente = 0, nodo->en_uso = 1); fn_800CBA88 le da un búfer nuevo del anillo. */
typedef struct DISC_STRUCT H4Imagen {
    s32 hecha;             /* 0x00: 1 = tiene fotograma (la pasada vale de referencia) */
    s32 pendiente;         /* 0x04: 1 = falta mandarla a mostrar; devc_open la deja en −1 */
    u32 marca;             /* 0x08: el u32 de +0 del registro del fotograma */
    gmem_u32 buf;          /* 0x0C: = nodo->buf */
    gmem_u32 nodo;         /* 0x10: H4ImgNodo* */
} H4Imagen;
GMEM_ASSERT_SIZE(H4Imagen, 0x14);

/* ---- El reproductor (fn_800CAC08, 0x460 B; lo usado llega a 0x448). */
typedef struct DISC_STRUCT HVQM4Player {
    gmem_u32 dvd;          /* 0x000: el objeto de lectura de movie_sub (fn_800CD708; 0x80 B, anillo de 0x210000 en +0x3C) */
    /* 0x004: cabecera del fichero (0x44 B, fn_800CD4F0; magia «HVQM4 1.5», lbl_8021BBB0) */
    char magia[0x10];      /* 0x004 */
    u32 header_size;       /* 0x014 */
    u32 body_size;         /* 0x018 */
    u32 blocks;            /* 0x01C: GOP del fichero (el bucle de fn_800CB120) */
    u32 video_frames;      /* 0x020 */
    u32 audio_frames;      /* 0x024 */
    u32 usec_per_frame;    /* 0x028: 0x8256/0x8257 (29,97) o 0x9C40 (25) → paso por campos de VI; copia en +0x3E4 */
    u32 max_frame_size;    /* 0x02C: fn_800CB540 asegura el búfer de registro (+0x398) de este tamaño */
    u32 max_sp_size;       /* 0x030 */
    u32 max_audio_size;    /* 0x034: HVQM4DecSoundMaxDecodeSize */
    u8 video_info[8];      /* 0x038: HVQM4VideoInfo (ancho u16, alto u16, h_samp, v_samp; +0x3E: bits 0-1 = entrelazado/campo) */
    u8 audio_info[8];      /* 0x040: info de HVQM4DecSoundCreate (canales u8 +0x40, +0x43 nibble bajo = pistas − 1; +0x44 samples_per_sec u32) */
    u8 seq[0xC];           /* 0x048: HVQM4SeqObj (ws, ancho u16 +0x4C, alto u16 +0x4E, h_samp +0x50, v_samp +0x51) */
    u32 ancho;             /* 0x054: lhz +0x4C */
    u32 alto;              /* 0x058: lhz +0x4E */
    u32 nbuf;              /* 0x05C: 2.º arg. de fn_800CAC08 (13): fotogramas en la cola; la de PCM lleva 2·nbuf */
    gmem_u32 workbuff;     /* 0x060: HVQM4BuffSize, alineado a 32 */
    gmem_u32 imgs;         /* 0x064: H4ImgCola* (devc_open) */
    gmem_u32 pcm;          /* 0x068: H4PcmCola* (fn_800CB6E0; 0 sin audio) */
    gmem_u32 snd;          /* 0x06C: HVQM4DecSound* */
    u32 pista;             /* 0x070: pista de audio de HVQM4DecSoundDecode (0) */
    u32 pad_074;           /* 0x074 */
    u8 hilo[0x318];        /* 0x078: OSThread del decodificador (fn_800CB120) */
    gmem_u32 pila;         /* 0x390: la pila del hilo (4.º arg. de fn_800CAC08, alineado a 32) */
    u32 reg_tam;           /* 0x394: tamaño del búfer de registro (múltiplo de 0x8000) */
    gmem_u32 reg_buf;      /* 0x398: el búfer de registro (fn_800CB540) */
    s32 listo;             /* 0x39C: 1 = el primer fotograma ya está (fn_800CBA88, que llama a +0x3E8) */
    s32 vivo;              /* 0x3A0: 1 desde abrir; 0 al acabar el hilo (fn_800CAB3C) */
    s32 llenando;          /* 0x3A4: 1 desde abrir hasta que hay sitio en la cola (fn_800CBA88) o acaba el hilo */
    s32 bucle;             /* 0x3A8: fn_800CAC00: repetir el fichero */
    u32 modo;              /* 0x3AC: 0 normal, 1 paso a paso, 2 pausa, 3/4 avance/retroceso por GOP (fn_800CB120/fn_800CB378) */
    s32 paso;              /* 0x3B0 */
    s32 fin_gop;           /* 0x3B4: fn_800CB378 (1 con modo 2-4 o parada) */
    s32 esperas;           /* 0x3B8: fn_800CB5D0 (cuenta de VIWaitForRetrace pendientes) */
    s32 saltar;            /* 0x3BC: fn_800CA924/fn_800CAA34: tirar los que sobran y quedarse con el último */
    s32 parar;             /* 0x3C0: fn_800CA904 (y +0x3B4 = 1) */
    u32 por_campo;         /* 0x3C4: 1 = el ritmo cuenta campos con VIGetNextField (fichero de 29,97 en NTSC/MPAL o 25 en PAL) */
    u32 campo;             /* 0x3C8: el campo que cuenta (5.º arg. de fn_800CAC08; −1 = bit 0 de +0x3E) */
    u32 pad_3cc;           /* 0x3CC */
    u32 reloj_hi, reloj_lo;     /* 0x3D0: µs del reproductor (u64; fn_800CBCF8 suma +0x3E4 o lbl_802769A8 por campo) */
    u32 proximo_hi, proximo_lo; /* 0x3D8: µs del próximo fotograma (u64) */
    u32 sync_audio;        /* 0x3E0: 0 = al paso, 1 = ×0,9 (vídeo atrasado), 2 = ×10/9 (fn_800CBCF8) */
    u32 paso_us;           /* 0x3E4: = usec_per_frame */
    gmem_u32 al_listo;     /* 0x3E8: función de consola (fn_800CAB6C); fn_800CBA88 la llama (reproductor, +0x3EC) */
    u32 al_listo_arg;      /* 0x3EC */
    u32 img_tam;           /* 0x3F0: ancho·alto·(h·v + 2)/(h·v) (devc_open) */
    gmem_u32 pasada;       /* 0x3F4: H4Imagen* */
    gmem_u32 presente;     /* 0x3F8: H4Imagen* */
    gmem_u32 futura;       /* 0x3FC: H4Imagen* */
    H4Imagen img[3];       /* 0x400, 0x414, 0x428 */
    u32 n_mostrar_fin;     /* 0x43C: fn_800CB120 al acabar: fn_800CA514(imgs) */
    u32 n_pcm_fin;         /* 0x440: fn_800CA1CC(pcm) o 0 */
    u32 faltas;            /* 0x444: fn_800CAA34 sin fotograma que dar */
    u8 pad_448[0x18];      /* 0x448-0x45F: sin uso */
} HVQM4Player;
GMEM_ASSERT_SIZE(HVQM4Player, 0x460);

typedef struct DISC_STRUCT H4mPlayArgs {
    s32 movie;             /* 0x0: índice en lbl_80210578 (Tomy, opening, ending, 8ing) */
    s32 a;                 /* 0x4: 1 = no se salta con START (fn_800CC43C) */
} H4mPlayArgs;
GMEM_ASSERT_SIZE(H4mPlayArgs, 8);

/* ---- h4m_play: bloque de 0x2638 B (F_LoadMalloc + memset): dos OSThread, los argumentos y las dos pilas de 0x1000. */
typedef struct DISC_STRUCT H4mPlayBloque {
    u8 hilo_juego[0x318];  /* 0x0000: fn_800CC1B8, prioridad 14 (el bucle del juego durante el vídeo) */
    u8 hilo_video[0x318];  /* 0x0318: fn_800CC2E8, prioridad 15 (máquina de estados de GameState+0x4C) */
    H4mPlayArgs args;      /* 0x0630: el parámetro de los DOS hilos (OSCreateThread r5 = bloque + 0x630) */
    u8 pila_juego[0x1000]; /* 0x0638: su tope = +0x1638 */
    u8 pila_video[0x1000]; /* 0x1638: su tope = +0x2638 */
} H4mPlayBloque;
GMEM_ASSERT_SIZE(H4mPlayBloque, 0x2638);

/* ---- Las 60 de HVQM4PlayerEx.c (firmas del C del port; en el DOL, asm). Pieza: C, A o B (REGLAS de T8.22). */
void fn_800C9DCC(const u8* src, u8* dst, u32 ancho, u32 alto);   /* C: Y/UV en teselas (8×4 de I8 e IA8) para GX */
/* A: memoria (por los punteros de consola lbl_802769A0/A4) */
void fn_800CA11C(u32 fn_liberar);                                 /* lbl_802769A4 = fn */
void fn_800CA124(u32 fn_reservar);                                /* lbl_802769A0 = fn */
void fn_800CA12C(void* p);                                        /* liberar: (*lbl_802769A4)(p) */
void* fn_800CA154(u32 tam);                                       /* reservar: (*lbl_802769A0)(tam) */
void fn_800CA17C(void* p);                                        /* OSFreeToHeap(__OSCurrHeap, p) */
void* fn_800CA1A4(u32 tam);                                       /* OSAllocFromHeap(__OSCurrHeap, tam) */
/* A: cola de PCM */
u32 fn_800CA1CC(H4PcmCola* q);                                    /* n_llena */
H4PcmNodo* fn_800CA1D4(H4PcmCola* q);                             /* mirar la llena */
H4PcmNodo* fn_800CA20C(H4PcmCola* q);                             /* sacar de la llena */
void fn_800CA288(H4PcmCola* q, H4PcmNodo* n);                     /* meter en la llena */
H4PcmNodo* fn_800CA2FC(H4PcmCola* q);                             /* sacar de la libre */
void fn_800CA36C(H4PcmCola* q, H4PcmNodo* n);                     /* meter en la libre */
u32 call_zz_800ca12c_1(void* q);                                  /* liberar la cola de PCM; devuelve 1 */
H4PcmCola* fn_800CA3F8(u32 tam, u32 n);                           /* crear la cola de PCM (0 + OSReport si no hay memoria) */
/* A: cola de fotogramas */
u32 fn_800CA514(H4ImgCola* q);                                    /* n_mostrar */
H4ImgNodo* fn_800CA51C(H4ImgCola* q);                             /* mirar la de mostrar */
H4ImgNodo* fn_800CA554(H4ImgCola* q);                             /* sacar de la de mostrar */
void fn_800CA5D0(H4ImgCola* q, H4ImgNodo* n);                     /* meter en la de mostrar */
H4ImgNodo* fn_800CA644(H4ImgCola* q);                             /* sacar del anillo el primero libre */
void fn_800CA718(H4ImgCola* q, H4ImgNodo* n);                     /* meter en el anillo (al final) */
u32 call_zz_800ca12c_2(void* q);                                  /* liberar la cola de fotogramas; devuelve 1 */
H4ImgCola* fn_800CA7A8(u32 tam, u32 n);                           /* crear la cola de fotogramas */
/* A: accesores */
u32 fn_800CA904(HVQM4Player* p);                                  /* parar: +0x3C0 = +0x3B4 = 1; devuelve 1 */
u32 fn_800CA918(HVQM4Player* p);                                  /* +0x43 & 0xF */
H4PcmNodo* fn_800CA924(HVQM4Player* p);                           /* sacar PCM para el AI (T8.23: fn_800CC97C) */
void fn_800CAA00(HVQM4Player* p, H4PcmNodo* n);                   /* devolver PCM a la libre */
u32 fn_800CAA24(H4PcmNodo* n);                                    /* n->bytes */
u32 fn_800CAA2C(H4PcmNodo* n);                                    /* n->buf (dirección de consola) */
H4ImgNodo* fn_800CAA34(HVQM4Player* p);                           /* sacar el fotograma a mostrar (T8.23: fn_800CCC20) */
void fn_800CAB14(H4ImgNodo* n, u32 en_uso);
u32 fn_800CAB1C(H4ImgNodo* n);                                    /* n->buf */
u32 fn_800CAB24(HVQM4Player* p);                                  /* +0x44 samples_per_sec */
u32 fn_800CAB2C(HVQM4Player* p);                                  /* alto */
u32 fn_800CAB34(HVQM4Player* p);                                  /* ancho */
u32 fn_800CAB3C(HVQM4Player* p);                                  /* vivo */
u32 fn_800CAB44(HVQM4Player* p);                                  /* OSResumeThread(hilo); devuelve 1 */
void fn_800CAB6C(HVQM4Player* p, u32 fn, u32 arg);                /* al_listo */
u32 fn_800CAB78(HVQM4Player* p, gs32* err);                        /* OSJoinThread + cerrar */
void fn_800CAC00(HVQM4Player* p, u32 bucle);
/* B: el hilo decodificador */
HVQM4Player* fn_800CAC08(const char* path, u32 nbuf, u32 prio, u32 pila_tam, u32 campo, u32 dvd_cb, u32 dvd_arg, gs32* err);
u32 fn_800CB000(HVQM4Player* p, gs32* err);                        /* cerrar y liberar todo */
void* fn_800CB120(void* p);                                       /* el hilo (OSCreateThread: p = HVQM4Player*); devuelve 0 */
u32 fn_800CB378(HVQM4Player* p, const u8* gop);                   /* los registros de un GOP (cabecera de 0x14 en la pila) */
u32 fn_800CB540(HVQM4Player* p, u32 tam);                         /* asegurar el búfer de registro */
void fn_800CB5D0(HVQM4Player* p);                                 /* esperar (modo paso a paso) */
void fn_800CB644(HVQM4Player* p, const u8* cab, const u8* datos); /* audio a la cola de PCM */
u32 fn_800CB6E0(HVQM4Player* p, gs32* err);                        /* crear el audio */
u32 fn_800CB7DC(HVQM4Player* p);                                  /* mandar a mostrar */
u32 fn_800CB8CC(HVQM4Player* p, u32 tipo, const u8* fotograma);   /* I/P/B (0x10/0x20/0x30) con las 3 imágenes */
void fn_800CBA88(HVQM4Player* p);                                 /* búfer nuevo para la presente */
u32 devc_open(HVQM4Player* p, gs32* err);                          /* cola de fotogramas y las 3 imágenes */
/* C: el ritmo, el contador global y el bucle del juego */
u32 fn_800CBCF8(HVQM4Player* p);                                  /* 1 = toca fotograma en este campo */
void fn_800CBFE8(void);                                           /* --lbl_80277264 (si > 0) */
void fn_800CC024(void);                                           /* ++lbl_80277264 */
void h4m_play(int movie, int a, int b);                           /* game/game.h; el valor (GameState+0x4C) no lo usa nadie */
void* fn_800CC1B8(void* args);                                    /* hilo del juego (prioridad 14; args = H4mPlayArgs*); devuelve 0 */
u32 fn_800CC298(void);                                            /* 0 = hay mensaje del disco en pantalla */
void* fn_800CC2E8(void* args);                                    /* hilo del vídeo (prioridad 15; args = H4mPlayArgs*); devuelve 0 */
u32 fn_800CC344(s32 estado, s32 movie, s32 a);                    /* un paso de GameState+0x4C; devuelve 0 (a no se usa) */

/* ---- De movie_sub_HVQM.c que llama el bucle de h4m_play (T8.23; hoy, stubs débiles). Firmas del asm de movie_sub. */
s32 fn_800CC43C(s32 a, gs32* estado);                             /* START: 1 = saltado (++*estado) */
s32 fn_800CCD04(void);
s32 fn_800CCD40(void);                                            /* estado de movie_sub (9 = …, fn_800CC344) */
void fn_800CCD50(void);
/* RKO (23/11/26 18:31) — T8.23 (B): firmas del asm: h4m_load_ recibe también el movie (r4 de fn_800CC344, intacto) y las cuatro devuelven 0/1. */
s32 fn_800CCDB0(void);                                            /* parar (1) */
s32 h4m_load_(const char* nombre, s32 movie);                     /* abrir (nombre = lbl_80210578[movie]); 0 si fn_800CAC08 falla */
s32 fn_800CD0AC(void);                                            /* liberar (1) */
s32 fn_800CD17C(void);                                            /* montar (1) */

/* ---- Del anillo de DVD de movie_sub_HVQM.c (D) que usa el reproductor (objeto de 0x80 B: +0x54 posición, +0x64 estado). */
s32 call_DVDGetCommandBlockStatus(void* dvd);
u32 fn_800CD398(void* dvd);                                       /* posición */
u32 fn_800CD3A0(void* dvd, u32 pos);                              /* ir a pos (1 = bien) */
s32 fn_800CD4F0(void* dst, u32 n, void* dvd);                     /* leer n (lo leído, ≤ 0 = error) */
u32 fn_800CD654(void* dvd);                                       /* 1 = ocupado (estado == 0) */
u32 fn_800CD68C(void* dvd);                                       /* cerrar */
void* fn_800CD708(const char* path, u32 cb, HVQM4Player* p, u32 arg);  /* abrir */

EXTERN_C_END
#endif
