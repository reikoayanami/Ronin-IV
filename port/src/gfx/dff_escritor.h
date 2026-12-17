/* RKO (24/10/26 19:11) — T7.10: escritor de FIFO logs de Dolphin (.dff) desde la FIFO del port (docs/f7/imagen.md §14, ADR 006).
 * CONTRATO del orquestador, escrito antes de repartir el tramo: no cambiar la API sin avisar en build/t710/AVISOS.md.
 * C99 puro, sin nada del host salvo stdio y malloc (vale para Windows y la Vita), en scon4_gx (junto a gxdec y dff.c).
 *
 * Qué escribe: un .dff que leen el lector del repo (port/src/gfx/dff.h, que describe el formato) y, si se puede, el FIFO Player de
 * Dolphin (el del oráculo, 2606, y el del usuario, 2609). Semántica = la del grabador de Dolphin (FifoRecorder/FifoRecordAnalyzer;
 * comprobarla en su código, GPL-2.0+, sin copiarlo):
 *  - Por frame, la FIFO tal como la mandó el juego entre dos límites de frame. Con dl_en_linea (por defecto, como el grabador),
 *    el CALL_DL no se escribe: va en línea el contenido de la DL (dirección y tamaño & ~31, como gxdec).
 *  - Actualizaciones de memoria, cada una en la posición del primer byte de la orden que lee esa memoria (en la FIFO ya con las DL
 *    en línea): arrays de vértices de cada dibujo indexado (el rango que lee el hardware: gxdec da idx_min/idx_max y el paso),
 *    LOAD_INDX de XF (DFF_ACT_XF), texturas (al usarlas un dibujo, con su tamaño según formato, ancho, alto y mipmaps;
 *    DFF_ACT_TEXTURA) y el origen en RAM de las cargas de TLUT (BP 0x64/0x65; DFF_ACT_TMEM). Como el grabador, solo se apunta lo que
 *    CAMBIA respecto a la copia del escritor, que empieza a cero en el primer frame grabado (la memoria que vale 0 no se graba).
 *  - Estado inicial (en el primer frame grabado): BP, CP, XF y regs de XF del registro de gxdec justo antes de ese frame, y la TMEM
 *    sombra (las TLUT cargadas desde el arranque) si con_tmem.
 *  - Texturas que son destino de una copia del EFB (GXCopyTex): la RAM del port no tiene la copia (no hay GPU). Seguir lo que haga
 *    el grabador de Dolphin con ellas y documentarlo; si Dolphin las graba desde su RAM, aquí no se graban (la reproducción rehace
 *    la copia).
 * El escritor lleva su propio GxDec (registro persistente) y la TMEM sombra, así que necesita TODOS los frames desde el arranque
 * en orden, también los que no graba (grabar = 0): solo así el estado inicial es el de la GPU en ese momento.
 *
 * Límite conocido: la RAM que se pasa es la del momento del límite (la copia de pantalla, al final del frame). Si el juego reescribe
 * a mitad de frame memoria que un dibujo anterior ya leyó, el .dff lleva el valor final (en la consola la GPU podría haber visto
 * el anterior). Hay que medir si pasa (comparar la RAM en el dibujo con la del límite en unos frames). */
#ifndef SCON4_GFX_DFF_ESCRITOR_H
#define SCON4_GFX_DFF_ESCRITOR_H

#include <stddef.h>
#include <stdint.h>

#include "dff.h"   /* DFF_*: firma, tamaños, tipos de actualización */
#include "gxdec.h" /* GxMemView */

#ifdef __cplusplus
extern "C" {
#endif

#define DFFW_VERSION_POR_DEFECTO 6u /* la del lector del repo y Dolphin 2609; si el 2606 del oráculo no lee la 6, decidir y avisar */

enum {
    DFFW_ERR_ES = -1,          /* no se pudo crear o escribir el fichero */
    DFFW_ERR_ARG = -2,         /* argumento no válido (escritor cerrado, versión desconocida…) */
    DFFW_ERR_SIN_MEMORIA = -3, /* malloc */
    DFFW_ERR_GXDEC = -4        /* gxdec no entendió la FIFO del frame (el detalle, en dffw_error) */
};

typedef struct DffwOpciones {
    uint32_t version;    /* 0 = DFFW_VERSION_POR_DEFECTO; si no, 5 o 6 */
    const char* juego;   /* id del juego para la cabecera (versión 6): "G4NJDA" o "SG4JDA"; NULL = vacío */
    int dl_en_linea;     /* 1 = como el grabador de Dolphin (lo normal); 0 = el CALL_DL tal cual y la DL como actualización */
    int con_tmem;        /* 1 = graba la TMEM sombra en la cabecera */
} DffwOpciones;
/* opciones por defecto: versión 0 (= la por defecto), juego NULL, dl_en_linea 1, con_tmem 1 */
void dffw_opciones_defecto(DffwOpciones* op);

typedef struct DffwEstad {
    uint32_t frames_vistos, frames_grabados;
    uint32_t n_act, act_por_tipo[4];   /* [0] textura, [1] XF, [2] vértices, [3] TMEM */
    uint64_t bytes_fifo, bytes_act;
    /* RKO (06/11/26 11:02) — T7.17 (B): campos nuevos (al final). frames_prologo: frames grabados con DFFW_PROLOGO (fundidos en el
     * frame siguiente; no cuentan en frames_grabados). lect_copia_previa: lecturas de textura (un mapa de un dibujo grabado) que caen
     * en el destino de una copia del EFB a textura hecha ANTES del primer frame grabado (prólogo incluido) y que la CPU no ha
     * reescrito desde entonces: el .dff no lleva esa copia (la RAM del port no la tiene) y dffview y el FIFO Player leen la RAM tal
     * cual (casi siempre a cero). copia_previa_dist: de esas, la más antigua, en frames antes del primer frame grabado (= cuántos
     * frames más de prólogo harían falta). Las dos, 0 si no pasa. RKO (06/11/26 11:27) — T7.17 (B): lect_copia_prologo, cuántas de esas
     * lecturas están en frames del prólogo: si son todas, es una realimentación (cada frame lee la copia del anterior: auras,
     * estelas) que el prólogo no corta nunca del todo; solo se diluye frame a frame dentro de él. */
    uint32_t frames_prologo, lect_copia_previa, copia_previa_dist, lect_copia_prologo;
} DffwEstad;

typedef struct DffEscritor DffEscritor; /* opaco */

/* Crea el fichero (lo sobrescribe). NULL si falla, con el motivo en err (si no es NULL). */
DffEscritor* dffw_abrir(const char* ruta, const DffwOpciones* op, char* err, size_t errcap);
/* Un frame, desde el límite anterior hasta este, en orden y sin saltarse ninguno desde el arranque. mem: la RAM de consola en este
 * momento (la física 0 en mem->base, MEM1 = 0x01800000 bytes). grabar != 0: el frame va al fichero. Devuelve 0 o un DFFW_ERR_*.
 * RKO (06/11/26 11:02) — T7.17 (B): grabar = DFFW_PROLOGO: el frame se graba pero NO se cierra: su FIFO y sus actualizaciones
 * (en su posición) van delante de las del frame siguiente, en el mismo frame del fichero (si no llega ninguno, al cerrar sale
 * como un frame más). Sirve para que el .dff lleve las copias del EFB a textura que hace el juego antes del rango y lee dentro
 * de él (el vuelo de cámara de 1v1 Fight: la copia de pantalla de la copia 7538, leída hasta la 7590) sin mover la numeración
 * de los frames. Para que el prólogo no sea un frame más ni para el FIFO Player de Dolphin (cuenta las copias al XFB) ni para
 * dffview, su copia de pantalla (BP 0x52 con el bit 14) se escribe como copia a TEXTURA con el mismo rectángulo, el mismo
 * destino (el XFB, que nada lee como textura) y el mismo bit de borrado: el EFB queda borrado igual que entre dos frames.
 * Formato RGB565, sin gamma, sin escala vertical, y con la marca DFF_BP52_PROLOGO (dff.h: Dolphin no la mira; dffview corta ahí
 * el frame de aurora, como en directo). Límite: una copia de pantalla con una máscara de BP pendiente (BP 0xFE)
 * no se convierte bien (el SDK no la usa).
 * Un error de gxdec deja el escritor usable (el frame se graba hasta la orden que falla y se cuenta) pero se devuelve DFFW_ERR_GXDEC. */
#define DFFW_PROLOGO 2
int dffw_frame(DffEscritor* w, const uint8_t* fifo, uint32_t len, const GxMemView* mem, int grabar);
/* Termina el fichero (cabecera, lista de frames, estado inicial, TMEM), lo cierra y libera w. est puede ser NULL.
 * Sin ningún frame grabado escribe un .dff válido con 0 frames. Devuelve 0 o un DFFW_ERR_*. */
int dffw_cerrar(DffEscritor* w, DffwEstad* est);
/* detalle del último error de w ("" si no hay) */
const char* dffw_error(const DffEscritor* w);

#ifdef __cplusplus
}
#endif
#endif
