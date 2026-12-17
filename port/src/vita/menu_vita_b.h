/* RKO (10/12/26 08:02) — T9.16b (B): la pestaña «Mandos» del menú de la Vita (menu_vita.cpp la engancha): la lista acción → botón de la Vita, «asignar» una
 * acción o todas pulsando (el asistente de vita_mandos.h) y «restablecer». Solo la Vita (ImGui). */
#ifndef SCON4_VITA_MENU_VITA_B_H
#define SCON4_VITA_MENU_VITA_B_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* en mv_entrada, con el menú abierto, cada frame, con los botones de sceCtrl TAL CUAL (en el modo de vm_modo_ext2): 1 = son del asistente (que espera un
 * botón o se está soltando el último): ni ImGui ni L1/R1 los ven */
int mvb_entrada(uint32_t botones, uint64_t ahora_us);
/* dentro de la pestaña VO_PEST_MANDOS (entre BeginTabItem y EndTabItem). recien: 1 = el foco a la 1.ª fila (y lo pone a 0); ayuda: el texto de abajo
 * de la fila con el foco; fx = fuente_px / 13 (como menu_vita.cpp); foco: el texto del elemento con el foco, si es de esta pestaña (mv_foco, para el
 * guion de pulsaciones del banco; con el asistente en marcha, «asistente: A 1/7 armado» y similares) */
void mvb_mandos_dibujar(int* recien, const char** ayuda, float fx, char* foco, unsigned nfoco);
/* al cerrar el menú (mv_cerrado): un asistente a medias se cancela (todo como estaba) */
void mvb_cerrado(void);

#ifdef __cplusplus
}
#endif
#endif
