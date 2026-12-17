/* RKO (10/12/26 08:03) — T9.16b (A): el VISOR DE ENTRENAMIENTO del PC (sobre.h: visor_sobre.cpp, cajas y esferas; visor_paneles.cpp, panel e historial) en
 * el banco de la Vita y en el banco de Linux (el mismo código, para el oráculo), SIN tocar visor_*.cpp. Diseño aprobado por el orq (build/t916b/AVISOS.md,
 * 10/12/26 07:58):
 *  - la CÁMARA sale como en el PC: un diagnóstico de gxfifo en la copia al XFB (como ventana.c) pasa la FIFO del frame por gxtrad_frame (sumidero que
 *    descarta; el mismo recorrido que la ventana: GxTrad.es = gxestado, la tabla de perspectivas) o por gxestado_frame sin visitante (más barato), y
 *    luego vs_cierre(&tr, mem): la vista de la RAM (CObj) y la proyección/viewport de la FIFO (VsCamara.origen 1);
 *  - el panel: visor_leer + vp_logico una vez por frame lógico (gos_visor_despues, como iz_logico del PC);
 *  - el dibujo: vs_dibujar y vp_dibujar en un frame de ImGui (menu_vita.cpp) con el SobreMarco de la presentación de la Vita (960×544: 16:9 entero o
 *    4:3 con bandas);
 *  - el ORÁCULO (SCON4_VISOR_ORACULO=RUTA o la opción oraculo=1 del pase VV): por imagen, la cámara y cada esfera/caja proyectada a píxeles lógicos
 *    del EFB (640×480) en bits de float; por frame lógico, los textos del panel e historial. Solo usa la API pública de sobre.h: el mismo fichero
 *    sale byte a byte en la PSTV y en el banco de Linux.
 * C por fuera (lo llama banco_visor.c). */
#ifndef SCON4_VITA_VISOR_VITA_H
#define SCON4_VITA_VISOR_VITA_H
#include <stdint.h>
#include <stdio.h>

#include "gxtrad.h"
#include "sobre.h"

#ifdef __cplusplus
extern "C" {
#endif

/* las capas encendidas (VISOR_CAPA_* de visor2d.h: 1 cajas, 2 panel, 4 historial) */
extern unsigned vvv_capas;

/* en cada copia, con la FIFO ya pasada por el estado (tr->es al día): vs_cierre (siempre que el visor esté activo: así encender las cajas en el menú
 * las enseña al momento y el rastro sigue al día, como el PC con fuente «vivo») */
void vvv_cierre(const GxTrad* tr, const GxMemView* mem);
/* una vez por frame lógico (gos_visor_despues): visor_leer + vp_logico */
void vvv_logico(void);
/* el marco de la presentación de la Vita (960×544; ancho169 = 1: la imagen entera, 0: 4:3 centrado con bandas negras) */
void vvv_marco(SobreMarco* m, int ancho169, int pausado, uint32_t logico, int32_t escena);
/* DENTRO de un frame de ImGui: las capas encendidas (cajas debajo, paneles encima; la lista de fondo, como dibujar() de interfaz.cpp) */
void vvv_dibujar(const SobreMarco* m);
/* RKO (10/12/26 09:54) — T9.16b (A), e3: un aviso de una línea abajo, centrado, sobre fondo oscuro (la pausa de congelar=); dentro del frame de ImGui */
void vvv_aviso(const char* t);

/* el oráculo: f abierto por quien llama (NULL = nada). vvo_imagen tras cada vvv_cierre; vvo_logico tras cada vvv_logico */
void vvo_cabecera(FILE* f);
void vvo_imagen(FILE* f, int64_t copia, uint32_t logico);
void vvo_logico(FILE* f, uint32_t logico);

#ifdef __cplusplus
}
#endif
#endif
