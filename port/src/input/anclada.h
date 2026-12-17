/* RKO (05/11/26 21:50) — T7.15 (A): tabla de mando ANCLADA (contrato: tools/pad/ANCLAS.md; la genera tools/pad/padgen.py
 * --anclada). La entrada se escribe relativa a anclas (cambios de escena, de modo o de menú) en vez de a frames absolutos,
 * para que el mismo guion valga en el port y en Dolphin (el @pad_replay anclado del T-DOL hace lo mismo con la forma binaria).
 *
 * Texto (una línea por registro; # comenta; la primera línea es «# anclada v1»):
 *   P puertos w2_p0 w2_p1 w2_p2 w2_p3 w12        palabras constantes (analógicos+err de cada puerto; canales)
 *   A k opcional tope escena modo menu_i menu_v mem_addr mem_val
 *                                                un ancla; -1 = no se mira (menu_i -1 = sin condición de menú;
 *                                                mem_addr 0 = sin condición de memoria)
 * RKO (05/11/26 22:28) — T7.15 (A): contrato v2: la condición mem=0xADDR,V (la u32 en ADDR, alineada y en MEM1, igual a V; p. ej.
 * 0x80243A20 = 1, los luchadores ya libres) y sus dos campos en la línea A (el binario del T-DOL pasa a ANC2).
 *   S k desde hasta mask w0 w1 [w0 w1]…          frames [F+desde, F+hasta] del ancla k (-1 = la implícita, F = 0)
 * Las palabras de 32 bits van en hexadecimal sin prefijo; los demás números, con prefijo (0x…) o en decimal.
 *
 * Semántica (ANCLAS.md §2 y lo acordado con el T-DOL en build/t715/AVISOS.md): una vez por frame lógico, en el gancho de
 * HSD_PadRenewMasterStatus, se miran las anclas y después se da la fila.
 *  - armado del ancla k = F(k-1) + fin(k-1), fin = máx(desde + largo) de los segmentos del ancla anterior (0 si no tiene;
 *    una espera «-» final deja un segmento de mask 0 que lo marca). Se dispara en el primer frame f ≥ armado en que se
 *    cumplen todas sus condiciones; tras dispararse, la siguiente se mira en el mismo frame (si ya está armada).
 *  - tope T: si en f = armado + T no se ha disparado, ANCLA-FALLO k (se para: no se inyecta nada más) o, si es opcional,
 *    ANCLA-SALTADA k y la siguiente se mira en ese mismo frame con el mismo armado.
 *  - opcional k con sus condiciones falsas y las de k+1 ciertas: ANCLA-SALTADA k y k+1 se mira en ese frame.
 *  - la fila: la del segmento del último ancla disparada que cubre f − F; si no, reposo (w0 = w1 = 0 y las palabras de P).
 *    Tras el último segmento, reposo para siempre.
 * Registro (el mismo texto que el T-DOL): «ANCLA k f=F escena=E modo=M», «ANCLA-SALTADA k», «ANCLA-FALLO k».
 *
 * C puro, sin RAM de consola: el estado del juego llega por AncladaJuego (pad.c lo lee de la RAM; las pruebas, de una tabla). */
#ifndef SCON4_INPUT_ANCLADA_H
#define SCON4_INPUT_ANCLADA_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "gcpad.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ANCLADA_CABECERA "# anclada v1"

typedef struct AncladaAncla {
    int32_t escena, modo;   /* -1 = no se mira */
    int32_t menu_i;         /* -1 = sin condición de menú; 0-127 */
    int32_t menu_v;
    uint32_t mem_addr, mem_val; /* v2: mem_addr 0 = sin condición */
    uint32_t tope;          /* 0 = sin tope */
    int opcional;
    size_t seg0, nseg;      /* sus segmentos en Anclada.s */
    uint32_t fin;           /* máx(desde + largo) de sus segmentos */
} AncladaAncla;

typedef struct AncladaSeg {
    int32_t ancla;          /* -1 = la implícita */
    uint32_t desde, hasta;
    uint32_t mask;
    uint32_t w[4][2];       /* w0, w1 de cada puerto de mask */
} AncladaSeg;

/* Lo que se mira del juego: escena (s32 en 0x80223470), modo (GameCfg+0x14, 0x802261EC), el s16 i del estado de menú
 * (0x80243160 + 2·i) y (v2) la u32 de una dirección de MEM1. */
typedef struct AncladaJuego {
    int32_t (*escena)(void);
    int32_t (*modo)(void);
    int16_t (*menu)(int i);
    uint32_t (*mem)(uint32_t addr);
} AncladaJuego;

typedef struct Anclada {
    uint32_t puertos, w2[4], w12;
    AncladaAncla* a;
    size_t na;
    AncladaSeg* s;
    size_t ns;
    AncladaAncla impl;      /* el ancla implícita (-1): F = 0 */
    /* estado de la reproducción */
    int ultima;             /* última disparada (-1 = la implícita) */
    uint32_t F;             /* frame en que se disparó */
    size_t espera;          /* siguiente ancla por mirar (na = ninguna) */
    uint32_t armado;
    int parada;             /* tras ANCLA-FALLO */
    int visto;
    uint32_t ult_frame;     /* el último frame mirado (un frame repetido no vuelve a mirar las anclas) */
    FILE* log;              /* registro ANCLA… (stderr en el port; NULL = sin registro) */
} Anclada;

/* ¿empieza el fichero por «# anclada v1»? */
int anclada_es(const char* ruta);
/* Lee la tabla. 0 = bien; si no, -1 y el motivo (con la línea) en err. */
int anclada_leer(Anclada* t, FILE* f, char* err, size_t nerr);
/* Como guion_cargar: si no se puede abrir o está mal, lo dice y sale con 2. */
void anclada_cargar(Anclada* t, const char* ruta, const char* var);
void anclada_liberar(Anclada* t);
/* vuelve al principio de la reproducción */
void anclada_reiniciar(Anclada* t);
/* La fila del frame lógico `frame` (mira antes las anclas). 1 = hay fila; 0 = parada (ANCLA-FALLO): no se inyecta. */
int anclada_fila(Anclada* t, uint32_t frame, const AncladaJuego* j, EntradaFila* out);
/* ¿acabó? (todas las anclas disparadas o saltadas y pasado el último segmento): «guion y después vivo» */
int anclada_terminada(const Anclada* t, uint32_t frame);

#ifdef __cplusplus
}
#endif
#endif
