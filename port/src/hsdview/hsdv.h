/* RKO (05/11/26 14:28) — T7.13: hsdview, el spike de ADR 006 (docs/f7/imagen.md §4.2). CONTRATO del orquestador: no cambiar la API
 * sin avisar en build/t713/AVISOS.md.
 *
 * hsdview dibuja en directo un modelo .dat de HSD sacado de la ISO, con el C del port de punta a punta: el cargador del juego
 * (FPK, LoadObj, model_new), HSD (CObj, LObj, JObj, MObj/TObj/PObj), gx.c y la FIFO del port, y después gxdec → gxtrad → aurora.
 * Dos mitades:
 *   - el lado del juego (hsdv.c y lo que necesite, C99, librería scon4_hsdv en TODOS los presets): arranca la RAM de consola, el
 *     DOL y el SO del port como scon4-core, inicializa lo que hace falta del juego (lo que hace main antes del bucle de escenas),
 *     carga un modelo del catálogo con el cargador del juego y lo dibuja cada frame con HSD;
 *   - el lado del host (port/src/gfx/hsdview.cpp, solo en el preset linux-gcc-ventana): la ventana de aurora, ImGui y los modos
 *     por lotes (capturas sin ventana visible para el oráculo de imagen).
 *
 * El patrón, que T7.14 generaliza con gos_host_call: el juego corre en sus corrutinas (pilas en la RAM de consola); al cerrar cada
 * frame (el límite de copia de T7.10: GXCopyDisp) el lado del juego llama a la función del host EN LA PILA DEL HOST (hoy,
 * gos_host_call por hsdv_pila_llamar; RKO (05/11/26 19:53) — T7.14 (R): antes decía pila_host_llamar) con la FIFO del frame y la
 * vista de la RAM. El host dibuja, atiende la interfaz y devuelve lo
 * que quiere para el frame siguiente. Nada del host escribe en la RAM de consola ni en el tiempo virtual: lo único que entra en el
 * juego es la HsdvOrden, leída siempre en el mismo punto (el principio del frame siguiente). Con las mismas órdenes, la FIFO de
 * cada frame es la misma con ventana y sin ella.
 *
 * C99 y sin nada de aurora ni de SDL: el lado del juego vale igual para Windows y la Vita (ADR 005). */
#ifndef SCON4_HSDVIEW_HSDV_H
#define SCON4_HSDVIEW_HSDV_H

#include <stdint.h>

#include "gxdec.h" /* GxMemView (port/src/gfx) */

#ifdef __cplusplus
extern "C" {
#endif

/* Una entrada del catálogo de modelos (hsdv.c). */
typedef struct HsdvModelo {
    const char* nombre;  /* para la interfaz, p. ej. "Naruto" */
    const char* fpk;     /* paquete del disco, p. ej. "fpack/chr/nar0000.fpk" */
    const char* dat;     /* el .dat como lo pide el juego (ruta de LoadObj) */
    int indice;          /* modelo dentro de su scene_data */
    int version;         /* 0 = las dos ISO; 1 = solo G4NJDA; 2 = solo SG4JDA (el que no corresponde a la ISO no se ofrece) */
} HsdvModelo;

/* Lo que el host pide para el frame siguiente. */
typedef struct HsdvOrden {
    int salir;           /* ≠ 0: terminar después de este frame */
    int modelo;          /* índice del catálogo; si cambia, se libera el actual y se carga el nuevo */
    int animacion;       /* -1 = pose de reposo; 0..num_animaciones-1 */
    float velocidad;     /* frames de animación por frame (1 = normal; 0 = parada) */
    int paso;            /* con velocidad 0: ≠ 0 avanza un frame de animación */
    float giro;          /* cámara orbital alrededor del centro del modelo: giro e inclinación en grados */
    float inclinacion;
    float distancia;     /* 0 = encuadre automático */
} HsdvOrden;

/* Lo que el juego entrega al cerrar cada frame. Los punteros valen solo durante la llamada al host. */
typedef struct HsdvFrame {
    uint32_t n;            /* frames cerrados desde el arranque (0, 1, 2…) */
    const uint8_t* fifo;   /* FIFO de hardware del frame, en big-endian */
    uint32_t len;
    GxMemView mem;         /* la RAM de consola para gxdec/gxtrad */
    int modelo;            /* lo que se ha dibujado en este frame (-1 = nada) */
    int animacion;
    int num_animaciones;   /* del modelo cargado (0 si no tiene) */
    float anim_frame;      /* frame de animación dibujado y su final */
    float anim_fin;
    const char* error;     /* NULL, o por qué el modelo pedido no se pudo cargar (la pantalla sigue, vacía) */
} HsdvFrame;

typedef void (*HsdvHost)(const HsdvFrame* f, HsdvOrden* o, void* usuario);

typedef struct HsdvOpciones {
    const char* iso;          /* G4NJDA o SG4JDA (la versión sale del DOL, como en scon4-core) */
    const char* volcado_dff;  /* NULL, o un .dff de la sesión entera (dff_escritor: el FIFO Player de Dolphin lo reproduce) */
} HsdvOpciones;

/* El catálogo entero (las dos versiones). */
int hsdv_num_modelos(void);
const HsdvModelo* hsdv_modelo(int i);

/* Arranca, aplica `inicial` antes del primer frame y llama a `host` al cerrar cada frame hasta que pone salir. Devuelve 0, o
 * ≠ 0 con un mensaje en stderr. Una sola vez por proceso (la RAM de consola y el SO del port son globales). */
int hsdv_ejecutar(const HsdvOpciones* op, const HsdvOrden* inicial, HsdvHost host, void* usuario);

#ifdef __cplusplus
}
#endif
#endif
