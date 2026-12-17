/* RKO (23/10/26 19:29) — T7.7: la FIFO de GX del port (include/guest/gxfifo.h) desde scon4-core: SCON4_GXFIFO y
 * SCON4_GXFIFO_LOG, y el límite de frame. No es parte del contrato de gxfifo.h (la API de escritura no cambia): son las
 * funciones que usan scon4-core (main), pad.c (el límite de frame) y la prueba «gxfifo». C99, en libscon4_os
 * (port/src/os/gxfifo.c).
 *
 * Límite de frame de hoy (T7.7): el gancho de HSD_PadRenewMasterStatus (pad.c, padr_hook), el mismo punto en que
 * SCON4_PAD_LOG escribe su fila, una vez por frame lógico. En T7.10 pasará a la copia de pantalla (GXCopyDisp).
 * RKO (24/10/26 19:21) — T7.10 (A1): hecho; por defecto, la copia (SCON4_GXFIFO_LIMITE, al final de este fichero). */
#ifndef PORT_OS_GXFIFO_ENTORNO_H
#define PORT_OS_GXFIFO_ENTORNO_H

#include <stddef.h> /* size_t (T7.8) */
#include <stdint.h>

/* Lee SCON4_GXFIFO (descartar | bufer; sin la variable, descartar: nada cambia) y SCON4_GXFIFO_LOG (fichero). Devuelve 0,
 * o 2 con un mensaje en stderr si el valor no vale o el fichero no se puede crear. Se puede volver a llamar (cierra el
 * registro anterior). */
int gxfifo_entorno(void);
/* Distinto de 0 si hay que llamar a gxfifo_limite en cada frame (modo búfer o registro abierto). */
int gxfifo_por_frame(void);
/* Límite de frame: escribe la línea del frame que se cierra («frame bytes hash») y llama a gxfifo_nuevo_frame().
 * `frame` es el número del frame que empieza (en scon4-core, el frame lógico de 0x80223460, como SCON4_PAD_LOG). */
void gxfifo_limite(uint32_t frame);
/* Cierra el registro y vuelve al modo descartar (pruebas). */
void gxfifo_entorno_cerrar(void);
/* FNV-1a de 64 bits (base 0xCBF29CE484222325, primo 0x100000001B3) de n bytes. */
uint64_t gxfifo_fnv1a64(const uint8_t* p, uint32_t n);

/* RKO (23/10/26 21:10) — T7.8: diagnóstico por frame (lo pone scon4-core con SCON4_GXFIFO_GXDEC=1,
 * port/src/core/gxdiag.c). Si hay uno, gxfifo_limite lo llama con el frame que se cierra (`inicio` = 1 para lo escrito
 * antes del primer límite) y sus bytes (modo búfer; n = 0 en los otros), ANTES de vaciar el búfer. Lo que deje en
 * `extra` (texto de una línea, sin «\n», hasta cap bytes; vacío = nada) va al final de la línea del frame en
 * SCON4_GXFIFO_LOG o, sin registro, a stderr («scon4: gxfifo frame N: …»). Sin diagnóstico (NULL, por defecto) la
 * salida es la de T7.7 byte a byte. Se quita con gxfifo_diag(NULL) (también lo quita gxfifo_entorno_cerrar). */
typedef void (*GxFifoDiag)(uint32_t frame, int inicio, const uint8_t* p, uint32_t n, char* extra, size_t cap);
void gxfifo_diag(GxFifoDiag f);
/* Una línea de comentario: «# texto» en SCON4_GXFIFO_LOG o, sin registro, «scon4: texto» en stderr (cabecera y resumen
 * del diagnóstico). */
void gxfifo_nota(const char* texto);

/* RKO (24/10/26 19:21) — T7.10 (A1): el límite de frame en la copia de pantalla, varios diagnósticos a la vez y el
 * contexto de cada línea.
 *
 * SCON4_GXFIFO_LIMITE (la lee gxfifo_entorno) = copia (por defecto) | pad:
 *   copia  el límite va en la copia del EFB al XFB: GXCopyDisp (os/gx/gx_framebuf.c) llama a gxfifo_copia_xfb al
 *          terminar, después de su BP 0x52 (bit 14 = 1) y de lo que repone tras él. Es el corte del grabador de Dolphin
 *          (FifoRecorder: EndFrame va en el after_frame_event, que dispara el BP 0x52 de una copia al XFB con paso ≠ 0
 *          y rectángulo dentro del EFB, BPStructs.cpp; como OnBP va antes que OnCommand, el BP de la copia cierra su
 *          frame). frame = número de copia desde 0: el frame N va de la copia N a la N+1, y lo de antes de la primera
 *          (incluida) es «# inicio». Hay una diferencia a propósito con Dolphin: los BP que GXCopyDisp escribe DESPUÉS
 *          del BP 0x52 (con borrado, zmode y cmode0 de vuelta; peCtrl si lo tocó: la «cola», 0, 5, 10 o 15 bytes)
 *          cierran aquí el frame, y en Dolphin abren el siguiente. Así el registro y los diagnósticos ven el frame tras
 *          una función del SDK entera (con la sombra de __GXData al día: SCON4_GXFIFO_GXDEC=2 sigue sin diferencias;
 *          justo tras el BP 0x52, zmode y cmode0 de la FIFO son los provisionales del borrado). Quien necesite el corte
 *          exacto de Dolphin (el volcado .dff, port/src/core/gxdff.c) pasa la cola al frame siguiente: gxfifo_cola().
 *   pad    el de T7.7-T7.9: el gancho de HSD_PadRenewMasterStatus (pad.c), frame = frame lógico (0x80223460). La
 *          salida de SCON4_GXFIFO_LOG es la de T7.9 byte a byte (sin contexto).
 * El límite solo lee: no escribe en la FIFO ni en la RAM de consola, y sin modo búfer ni registro (gxfifo_por_frame()
 * a 0, como en ppcdiff) vuelve sin hacer nada. */
enum { GXFIFO_LIMITE_COPIA = 0, GXFIFO_LIMITE_PAD = 1 };
int gxfifo_limite_modo(void);
/* Lo llama GXCopyDisp al acabar, con los registros de la copia tal como los mandó (BP 0x49 origen, 0x4A tamaño y 0x4D
 * paso, con el id en el byte alto) y los bytes de la cola. Con el límite de copia y gxfifo_por_frame(), si Dolphin
 * daría la copia por fin de frame (paso ≠ 0; si el rectángulo se sale del EFB de 640×528, que al menos el origen caiga
 * dentro), llama a gxfifo_limite con el número de copia. */
void gxfifo_copia_xfb(uint32_t src, uint32_t size, uint32_t stride, uint32_t cola);
/* Copias que han cerrado un frame desde gxfifo_entorno (con el límite de copia, el número del frame en curso + 1). */
uint32_t gxfifo_copias(void);
/* Durante las llamadas a los diagnósticos: bytes del final del frame que se cierra que van después del BP 0x52 de la copia
 * (la cola de arriba; comprobada en modo búfer: si no son BP enteros detrás de un BP 0x52, 0 y un aviso). 0 con el límite
 * del mando o fuera de un límite de copia. */
uint32_t gxfifo_cola(void);
/* Diagnósticos además del de gxfifo_diag (que sigue siendo la ranura 0, la de gxdiag): hasta GXFIFO_DIAG_MAX - 1 más, en
 * orden de alta, cada uno con los mismos argumentos y su texto tras el anterior (separado por un espacio; uno vacío no
 * añade nada: con un solo diagnóstico, o con otros que no escriben, la línea es la de T7.8-T7.9). Devuelve 0, o -1 si
 * no caben. gxfifo_entorno_cerrar los quita todos. */
#define GXFIFO_DIAG_MAX 4
int gxfifo_diag_anadir(GxFifoDiag f);
/* Contexto de la línea (lo pone scon4-core, solo con el límite de copia): texto de una línea que va justo detrás del hash
 * (y del «# inicio»), antes de los diagnósticos; se calcula al cerrar el frame. NULL (por defecto) = nada. */
typedef void (*GxFifoContexto)(char* txt, size_t cap);
void gxfifo_contexto(GxFifoContexto f);

#endif
