/* RKO (27/11/26 10:39) — T9.6 (A): O7 (ADR 008), la reverb HI de MusyX (HandleReverb, port/src/musyx/reverb.c) en lote exacto: interfaz. */
/* HandleReverb es lo único de MusyX que pesa en la CPU del juego con el sonido encendido (perfil de T9.6: ≈ 85-90 % de la zona
 * «musyx»; el synth no llega al 0,2 %). Con O7 encendido, cada muestra se calcula con las l_* de los lotes de T9.4
 * (include/guest/ppcfp_lote_ops.h: las mismas operaciones en doble que ppcfp.h con operandos float, en el mismo orden, y pruebas
 * ENTERAS en vez de las comprobaciones de cada macro) y se escribe al final de la muestra; si una prueba salta, esa muestra y las
 * que quedan siguen por la vía de siempre desde el mismo estado. Antes, una guarda por llamada (búferes disjuntos y en MEM1,
 * índices en rango, valores acotados); si no se cumple, la llamada entera va por la vía de siempre.
 * Interruptor: SCON4_O7=rapido (por defecto) | lento, leído una vez; solo «rapido» o vacío lo encienden. SCON4_O7_CUENTAS=1:
 * los contadores a stderr al salir. */
#ifndef SCON4_MUSYX_MX_O7_H
#define SCON4_MUSYX_MX_O7_H

#include "guest/gtypes.h"

/* -1 = sin leer SCON4_O7; 0 = lento; 1 = rápido */
extern int mx_o7_modo;
int mx_o7_iniciar(void);
static inline int mx_o7_on(void) {
    int m = mx_o7_modo;
    return m >= 0 ? m : mx_o7_iniciar();
}
/* pruebas y banco: fija el modo sin mirar SCON4_O7 */
void mx_o7_fijar(int on);

/* contadores (u32; los suma HandleReverb):
 *   LLAMADAS         llamadas a HandleReverb (con O7 encendido)
 *   RAPIDAS          las 160 muestras por el lote
 *   GUARDA           la guarda no se cumplió: la llamada entera por la vía de siempre
 *   CAIDAS           el lote paró a mitad (una prueba saltó en una muestra) y siguió la vía de siempre
 *   MUESTRAS_LENTAS  muestras por la vía de siempre en GUARDA y CAIDAS */
enum { MX_O7_LLAMADAS, MX_O7_RAPIDAS, MX_O7_GUARDA, MX_O7_CAIDAS, MX_O7_MUESTRAS_LENTAS, MX_O7_CN };
extern u32 mx_o7_cuenta[MX_O7_CN];
extern const char* const mx_o7_nombre[MX_O7_CN];
void mx_o7_cuentas_cero(void);

#endif /* SCON4_MUSYX_MX_O7_H */
