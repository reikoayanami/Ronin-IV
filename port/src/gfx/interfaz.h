/* RKO (11/11/26 19:49) — T7.21a (B): lo interno de la capa de interfaz (interfaz.cpp) que usan ventana.c y ventana_aurora.cpp. El contrato
 * con A y C es sobre.h (iz_iniciar, iz_frame, iz_capas, sm_tarjetas_alto, iz_terminar, iz_fuente); esto es solo de B. Todo corre en
 * el hilo principal y en la pila del host; nada escribe en la RAM de consola ni en el tiempo virtual. */
#ifndef SCON4_GFX_INTERFAZ_H
#define SCON4_GFX_INTERFAZ_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Las variables de sobre.h (SCON4_VENTANA_VISOR, _TARJETAS, _SOBRE_CAPTURAS, _SOBRE_TAM) y las de aquí (_FUENTE, _PAUSA_IMAGEN, _PAUSA_CERRAR),
 * validadas ANTES de cualquier efecto: lo llama ventana_abrir junto a las demás y antes de cambiar el monitor. `capturas` = hay
 * SCON4_VENTANA_CAPTURAS. 0 = valen (o no están); -1 con el mensaje en stderr. iz_iniciar usa lo leído aquí. */
int iz_leer_entorno(int vivo, int oculta, int capturas);

/* El frame lógico (gos_host_call desde el gancho del mando, una vez por frame lógico, después de consumir la fila y de la pausa
 * del port: gos_visor_despues, os/pad.c): visor_leer y
 * vp_logico. `arg` sin usar. No hace nada si la capa no está activa. */
void iz_logico(void* arg);

/* ¿Hay que guardar la copia de pantalla de cada frame (ac::guardar_copia) para que la pausa la vuelva a presentar? Con la capa
 * activa, fuente «vivo» y la ventana visible (o SCON4_VENTANA_PAUSA_IMAGEN=1, que lo fuerza con la oculta: pruebas). */
int iz_pausa_imagen(void);
/* Los dibujos de un frame de pausa (va_pausa, con el frame de aurora empezado): el marco con pausado = 1, el visor y los paneles
 * de la última imagen, las tarjetas y el rótulo «PAUSA». */
void iz_pausa_dibujar(void);

/* SCON4_VENTANA_SOBRE_CAPTURAS. iz_guardar_dibujos: después de aurora_end_frame (ImGui::Render ya hecho) del frame en que se
 * pidió la captura de la copia `frame` (`pausa` = es la lectura de la copia guardada, en un frame de pausa): guarda lo dibujado
 * (ss_guardar) y su marco hasta que lleguen los píxeles. iz_captura: los píxeles (RGBA8 de GX, 640×480 en teselas de 4×4) →
 * DIR/<base>_fNNN_sobre.png (o _pausa_sobre.png). iz_sobre_capturas: ¿está pedida? */
int iz_sobre_capturas(void);
/* RKO (12/11/26 18:48) — T7.21b (A): con composiciones pedidas, 1 (una vez) si el menú de entrenamiento ha cambiado desde la última composición
 * de pausa: va_pausa vuelve a leer la copia guardada y sale <base>_fNNN_pausa_mKK_sobre.png (KK = 01, 02…). */
int iz_pausa_releer(void);
void iz_guardar_dibujos(uint32_t frame, int pausa);
void iz_captura(uint32_t frame, int pausa, const uint8_t* gx, const char* dir, const char* base);
/* RKO (13/11/26 07:34) — T7.22b (C): lo mismo con el tamaño de la captura (ac::Captura: ancho × alto; 853×480 la canónica 16:9). iz_captura =
 * iz_captura_tam con 640×480. */
void iz_captura_tam(uint32_t frame, int pausa, const uint8_t* gx, uint32_t ancho, uint32_t alto, const char* dir, const char* base);

/* Con la oculta y la capa activa: el tamaño de ventana fingido para ImGui (SCON4_VENTANA_SOBRE_TAM); 0 si no toca. */
int iz_tam_fingido(uint32_t* w, uint32_t* h);

/* Cifras para el informe de la ventana: frames con dibujos, µs de CPU acumulados de la capa en los frames (iz_frame) y en el
 * gancho lógico (iz_logico), y las llamadas a este. */
void iz_cifras(uint32_t* frames, uint64_t* us_frame, uint32_t* logicos, uint64_t* us_logico);

#ifdef __cplusplus
}
#endif
#endif
