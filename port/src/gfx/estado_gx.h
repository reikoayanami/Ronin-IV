/* RKO (07/11/26 08:08) — T7.19 (B): el estado de GX serializable (ADR 006 punto 5; docs/f7/imagen.md §3.6). HSD cachea el estado de GX y no
 * lo reenvía, así que el estado de la «GPU» forma parte del estado guardado del juego, como en los savestates de Dolphin (memorias
 * BP, CP y XF). Aquí: qué es, cómo se toma del traductor, cómo se guarda en bytes y cómo se restaura en un traductor (nuevo o el
 * mismo) con la reemisión a aurora. C99 puro: nada de x86 ni del host; el formato no lleva punteros del host y va en BE, así que un
 * estado guardado en Linux vale en Windows y en la Vita (ADR 005).
 *
 * Qué entra (EstadoGx):
 *  - el registro de gxdec (GxRegFile: BP con la máscara pendiente, CP y XF) — estado del juego tal como lo ve el hardware;
 *  - el mapa de TLUT de TMEM (las 20 ranuras del SDK: física y entradas de la última carga) — también del juego: la paleta vive en
 *    TMEM y HSD no la vuelve a cargar; y, por ranura, el formato con el que se emitió a aurora (no es del hardware: es lo que hace
 *    falta para que la salida a aurora tras restaurar sea la misma, byte a byte, que la de una ejecución seguida);
 *  - tex_vista: los mapas de textura cuyo image3 se ha escrito alguna vez (como el formato: para la misma salida).
 * Qué NO entra (cachés del render, se rehacen por contenido): los ids y versiones de texturas y TLUT, los arrays emitidos en el
 * frame, el búfer de salida, las estadísticas y el contador de frames. Y lo que vive solo en aurora: las copias del EFB a textura
 * (claves por destino en la GPU; la RAM del port no las tiene) — un frame que lea una copia hecha antes de restaurar la lee vacía
 * (límite escrito en el informe de T7.19; para L3).
 *
 * Uso en un rollback (imagen.md §3.6):
 *   guardar en el frame N:   estado_gx_tomar(&tr.es, &e); estado_gx_guardar(&e, buf, ESTADO_GX_TAM);
 *   restaurar y resimular:   estado_gx_cargar(&e, buf, n); [traductor nuevo: gxtrad_iniciar]; estado_gx_poner(&tr.es, &e);
 *                            gxtrad_analizar(&tr, fifo_k, len_k, &mem) por cada frame resimulado (sin dibujar); y, dentro de un frame
 *                            de aurora ANTERIOR al primero que se presenta (al final del último o en uno propio: aurora toma el color
 *                            y la Z de borrado al empezar el frame), estado_gx_tomar(&tr.es, &e2); estado_gx_restaurar(&tr, &e2, &mem).
 *                            Sin resimular, estado_gx_restaurar(&tr, &e, &mem) directamente (en ese mismo sitio).
 *
 * Formato (versión 1; ESTADO_GX_TAM = 9400 bytes; todo en u32 BE):
 *   +0  «GXES» (47 58 45 53) · +4 u16 versión (1) · +6 u16 bytes de cabecera (16) · +8 u32 bytes totales · +12 u32 FNV-1a de 32
 *       bits de la carga (+16 hasta el final)
 *   +16 carga: bp[256], bp_mascara, cp[256], xf_mem[0x680], xf_reg[0x58], 20 × (dir, entradas, fmt, cargada), tex_vista.
 * Una versión nueva añade campos al final y sube la versión; estado_gx_cargar rechaza una versión que no conoce.
 * RKO (27/11/26 16:50) — T9.8 (A): el estado es el de gxestado (GxEstado: registro, mapa de TLUT y tex_vista; tomar y poner no necesitan gxtrad y
 * valen para cualquier backend); restaurar sigue con el traductor porque reemite a aurora. El formato no cambia (los 9400 bytes). */
#ifndef SCON4_GFX_ESTADO_GX_H
#define SCON4_GFX_ESTADO_GX_H

#include "gxestado.h"
#include "gxtrad.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ESTADO_GX_VERSION 1u
#define ESTADO_GX_CABECERA 16u
#define ESTADO_GX_PALABRAS (256u + 1u + 256u + GXDEC_XF_MEM + GXDEC_XF_REG + 4u * GXESTADO_NTLUT + 1u)
#define ESTADO_GX_TAM (ESTADO_GX_CABECERA + 4u * ESTADO_GX_PALABRAS)

typedef struct EstadoGx {
    GxRegFile r;
    GxEstTlut tlut[GXESTADO_NTLUT];
    uint8_t tex_vista;
} EstadoGx;

enum {
    ESTADO_GX_OK = 0,
    ESTADO_GX_ERR_CORTO = -1,    /* menos bytes que la cabecera o que el total que dice */
    ESTADO_GX_ERR_MAGIA = -2,    /* no empieza por «GXES» */
    ESTADO_GX_ERR_VERSION = -3,  /* versión que no se conoce */
    ESTADO_GX_ERR_TAM = -4,      /* cabecera o total que no casan con la versión */
    ESTADO_GX_ERR_SUMA = -5      /* la suma de la carga no casa (fichero estropeado) */
};

/* el estado de GX (registro de gxdec, mapa de TLUT, mapas vistos); el de un traductor es &tr.es */
void estado_gx_tomar(const GxEstado* es, EstadoGx* e);
/* pone el estado SIN emitir nada (para resimular con gxtrad_analizar / gxestado_analizar antes de estado_gx_restaurar) */
void estado_gx_poner(GxEstado* es, const EstadoGx* e);
/* pone el estado en el traductor y lo reemite a aurora (gxtrad_restaurar_todo; dentro de un frame de aurora) */
void estado_gx_restaurar(GxTrad* t, const EstadoGx* e, const GxMemView* mem);
/* a bytes: escribe ESTADO_GX_TAM bytes en out y los devuelve; 0 si cap es menor */
uint32_t estado_gx_guardar(const EstadoGx* e, uint8_t* out, uint32_t cap);
/* de bytes: ESTADO_GX_OK o un ESTADO_GX_ERR_* (e solo cambia si va bien) */
int estado_gx_cargar(EstadoGx* e, const uint8_t* in, uint32_t n);
/* 1 si los dos estados son el mismo (campo a campo, no memcmp: sin depender del relleno) */
int estado_gx_igual(const EstadoGx* a, const EstadoGx* b);

#ifdef __cplusplus
}
#endif
#endif
