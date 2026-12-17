/* RKO (19/11/26 13:14) — T8.14 (D): LA COLA DE LA DSP PARA EL HOST (ADR 007, decisión técnica 7: «frontera en el buzón de la DSP»).
 *
 * Cada vez que MusyX manda una lista de órdenes a la DSP (salStartDsp, en línea en salCtrlDsp de port/src/musyx/hw_dolphin.c: el correo
 * 0xBABE0000 | tamaño y la dirección), además de mandarla a la DSP virtual (os/dsp.h, que no la lee), la simulación COPIA a esta cola
 * numerada lo que leería la DSP de verdad en ese tic: la lista de órdenes y los bloques de parámetros (los _PB de las voces y los _SPB de los
 * estudios), ≈ 11-14 KB por tic, con su dirección de consola. La leerá el renderizador AX del host (T8.16-T8.17) desde su propio hilo.
 *
 * Reglas (las de la ADR):
 *  - la SIMULACIÓN NUNCA LEE de la cola: solo escribe (y lo que copia es su propia RAM de consola). Nada de la cola vuelve al juego;
 *  - el HILO DEL HOST NUNCA ESCRIBE en la RAM de consola: solo lee de la cola, y a una copia suya;
 *  - NUNCA SE ESPERA: con la cola llena, la foto nueva pisa la más vieja (la que no se haya leído, se pierde y el lector lo sabe por el
 *    número). Un productor (el hilo de la simulación), uno o varios lectores; sin cerrojos: un contador de versión por hueco (seqlock).
 *  - Estado del host (tools/estado_host.tsv: presentación, «no»): no entra en GOS_STATE ni en el estado guardado; con el sonido apagado nadie
 *    la llama y no reserva nada. La numeración sigue tras un reinicio en caliente (es del host).
 * C99 + <stdatomic.h>, en libscon4_os. */
#ifndef PORT_OS_DSP_COLA_H
#define PORT_OS_DSP_COLA_H
#include "guest/gmem.h"

#define DSP_COLA_HUECOS 32       /* fotos que caben (≈ 160 ms de tics de 5 ms) */
#define DSP_COLA_TROZOS 80       /* trozos por foto: la lista + 64 PB + 8 SPB caben */
#define DSP_COLA_DATOS  0x6000   /* bytes de datos por foto (24 KiB) */

/* qué es cada trozo */
enum { DSP_TROZO_LISTA = 1, DSP_TROZO_PB = 2, DSP_TROZO_SPB = 3,
       /* RKO (20/11/26 01:20) — T8.16 (A): el array dspVoice entero (indice 0; changed[0]: el corte 0x20 de un re-arranque, el 0x400 del filtro) y
        * los datos de parche de una voz (dsp_vptr->patchData: las órdenes de actualización de sus subtramas; indice = nº de voz) */
       DSP_TROZO_VOCES = 4, DSP_TROZO_PARCHE = 5,
       /* RKO (20/11/26 07:01) — T8.17 (A): los auxiliares (audio/mx_aux.h). ESTUDIO: el DSPstudioinfo de un estudio con _SPB (indice = nº de estudio;
        * el host lee state +0x50 (u8), type +0x54 (u32), auxA[3] +0x30 y auxB[3] +0x3C). AUX: la estructura «user» del callback auxiliar de un estudio
        * (dir = auxAUser/auxBUser; indice = DSP_AUX_INDICE(estudio, b, tipo), b = 0 auxiliar A, 1 auxiliar B; bytes = 0x1E0 la reverb HI
        * SND_AUX_REVERBHI, 0x60 el eco SND_AUX_DELAY, 0 otro callback). Se copian antes de salHandleAuxProcessing: lo que ve el callback. */
       DSP_TROZO_ESTUDIO = 6, DSP_TROZO_AUX = 7 };
/* RKO (20/11/26 07:01) — T8.17 (A): el callback del trozo AUX (lo decide salCtrlDsp comparando auxAHandler/auxBHandler con las funciones de MusyX) */
enum { DSP_AUX_OTRO = 0, DSP_AUX_REVERB_HI = 1, DSP_AUX_DELAY = 2 };
#define DSP_AUX_INDICE(estudio, b, tipo) (((u32)(estudio) << 8) | ((u32)(b) << 4) | (u32)(tipo))

typedef struct DspColaTrozo {
    u32 tipo;   /* DSP_TROZO_* */
    u32 indice; /* nº de voz (PB) o de estudio (SPB); 0 en la lista */
    u32 dir;    /* dirección de consola de donde se copió */
    u32 bytes;  /* cuántos (al pedirlo); en la foto, los copiados */
    u32 off;    /* en la foto: desplazamiento en datos[] (al pedirlo, no se usa) */
} DspColaTrozo;

typedef struct DspFoto {
    u64 numero;      /* 1, 2, 3… (una por lista de órdenes mandada) */
    s64 tiempo;      /* OSGetTime() virtual del envío */
    u32 lista;       /* dirección de consola de la lista de órdenes (dspCmdList; la del correo) */
    u32 tam_primera; /* el tamaño del correo 0xBABE0000 | tamaño (dspCmdFirstSize) */
    u32 n_trozos;
    u32 bytes;       /* bytes usados de datos[] */
    u32 recortada;   /* 1 si algún trozo no cabía o no estaba en la RAM de consola (se omite o se corta) */
    DspColaTrozo trozo[DSP_COLA_TROZOS];
    u8 datos[DSP_COLA_DATOS]; /* los trozos, seguidos, tal cual están en la RAM de consola (big-endian) */
} DspFoto;

/* ---- productor: el hilo de la simulación (salCtrlDsp) ---- */
/* Copia los n trozos (dir, bytes) de la RAM de consola a una foto nueva con el número siguiente y la hora virtual (OSGetTime, que no tiene
 * efectos) y la publica. Nunca espera ni lee nada de la cola; los trozos fuera de MEM1 se omiten (recortada = 1); si no hay memoria para la
 * cola, no hace nada (el juego no lo nota). Devuelve el número de la foto (0 si no se pudo). */
u64 gos_dsp_cola_meter(u32 lista, u32 tam_primera, u32 n, const DspColaTrozo* trozos);
/* ¿[dir, dir + bytes) está dentro de MEM1 (0x80000000-0x81800000)? Para el productor, antes de seguir un puntero de consola. */
int gos_dsp_cola_en_mem1(u32 dir, u32 bytes);

/* ---- lector: el hilo del host (el renderizador, T8.16) ---- */
/* el número de la última foto publicada (0: ninguna todavía) */
u64 gos_dsp_cola_ultima(void);
/* Copia la foto «numero» en *f. 1 = copiada entera y coherente; 0 = aún no existe; -1 = ya se pisó (perdida: con la cola llena se descarta
 * lo más viejo). Nunca espera ni escribe fuera de *f. */
int gos_dsp_cola_leer(u64 numero, DspFoto* f);

/* RKO (20/11/26 01:18) — T8.16 (C): EL FLUJO SIN PÉRDIDAS PARA EL RENDERIZADOR DEL HOST.
 * El anillo de arriba pisa lo más viejo: sirve para mirar, no para un WAV repetible (sin ventana la simulación corre más que el reloj y
 * un tirón del planificador perdería fotos). Mientras el host tenga abierta su salida de sonido (audio/salida.c: au_abrir con WAV o SDL),
 * la simulación mete ADEMÁS en este flujo, en el orden en que ocurren:
 *   - cada foto de la DSP (la misma que el anillo: gos_dsp_cola_meter),
 *   - cada escritura en la ARAM (ARStartDMA de RAM a ARAM en os/aram.c: por ahí pasan las subidas de MusyX por ARQ, aramStoreData, y la
 *     caché de SLIB; con el sonido encendido nada más escribe en la ARAM), con su destino y sus bytes,
 * y cada evento lleva un NÚMERO DE SECUENCIA común con las fotos de la música (au_frame lo pide con gos_dsp_flujo_secuencia): así el hilo
 * del host junta las dos colas en el orden exacto de la simulación, sin mirar relojes.
 * Reglas: la simulación nunca espera ni lee nada del flujo (solo una cuenta atómica de bytes pendientes, para el tope); el host nunca
 * escribe en la RAM de consola. Sin pérdidas salvo el tope (DSP_FLUJO_TOPE bytes sin leer): pasado, el evento se sustituye por uno
 * DSP_EV_PERDIDO del mismo número (el host lo sabe y lo cuenta: una foto perdida es silencio; una escritura perdida deja su ARAM sucia).
 * Cerrado (lo normal: sonido apagado, lockstep, o sin WAV ni SDL), las llamadas del productor vuelven al instante sin reservar nada.
 * Un productor (el hilo de la simulación) y un consumidor (el hilo de audio): lista enlazada con un nodo de guarda (SPSC sin cerrojos). */
#define DSP_FLUJO_TOPE (512u << 20)   /* bytes sin leer como mucho (≈ 3 min de tics a 2,8 MB/s) */

enum { DSP_EV_FOTO = 1, DSP_EV_ARAM = 2, DSP_EV_PERDIDO = 3 };

typedef struct DspEvento {
    struct DspEvento* _Atomic sig; /* (interno) */
    u64 secuencia;  /* 1, 2, 3… común con las fotos de la música */
    u32 tipo;       /* DSP_EV_* */
    u32 aram;       /* ARAM: dirección de destino en la ARAM; PERDIDO: el tipo que se perdió */
    u32 bytes;      /* ARAM: cuántos bytes trae datos[] */
    u32 tam;        /* (interno) bytes reservados */
    _Alignas(8) u8 datos[]; /* ARAM: los bytes escritos; FOTO: una DspFoto (gos_dsp_evento_foto; válidos trozo[0..n_trozos) y
                             * datos[0..bytes): el resto no se reserva) */
} DspEvento;
static inline const DspFoto* gos_dsp_evento_foto(const DspEvento* e) { return (const DspFoto*)(const void*)e->datos; }

/* hilo principal, antes de que corra la simulación (au_abrir) / al cerrar, con la simulación parada (au_cerrar): libera lo que quede */
void gos_dsp_flujo_abrir(void);
void gos_dsp_flujo_cerrar(void);
int gos_dsp_flujo_abierto(void);
/* productor (hilo de la simulación): la escritura [aram, aram + bytes) que acaba de hacerse con los bytes de src (os/aram.c) */
void gos_dsp_flujo_aram(u32 aram, const u8* src, u32 bytes);
/* productor: el número de secuencia siguiente para un evento de otra cola (la foto de la música); 0 con el flujo cerrado */
u64 gos_dsp_flujo_secuencia(void);
/* consumidor: el evento siguiente sin quitarlo (NULL: no hay) y quitarlo. El puntero de mirar vale hasta la segunda llamada a avanzar */
const DspEvento* gos_dsp_flujo_mirar(void);
void gos_dsp_flujo_avanzar(void);
/* cuentas (cualquier hilo): eventos metidos, perdidos por el tope (fotos, escrituras) y bytes sin leer ahora */
typedef struct DspFlujoCuentas { u64 eventos, fotos, escrituras, bytes_aram; u32 perdidas_fotos, perdidas_aram; u64 pendientes, max_pendientes; } DspFlujoCuentas;
void gos_dsp_flujo_cuentas(DspFlujoCuentas* c);
/* pruebas (RKO 20/11/26 01:35): cambia el tope de bytes sin leer (0 = DSP_FLUJO_TOPE) */
void gos_dsp_flujo_fijar_tope(u64 bytes);

#endif
