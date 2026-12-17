/* RKO (22/11/26 20:13) — T8.18 (B): la traza «SV1» del sonido frente a Dolphin (herramienta). Con SCON4_SONIDO_TRAZA=FICHERO, una línea por
 * evento con el MISMO texto que sacan los ganchos del T-DOL en Dolphin (formato pactado en build/t818/AVISOS.md; comparador
 * tools/verify/sontraza_cmp.py):
 *     SV1 <EV> <f> <rt> <tb> <a> [<b> [<c> [<d>]]]
 * f = frame lógico (GameState+0x34, decimal); rt = palabra baja de synthRealTime (+256 por ms de audio); tb = 32 bits bajos de
 * OSGetTime (el time base en la consola); a-d = argumentos del evento en hexadecimal de 8 cifras. Eventos: VS hwStart, VE
 * salDeactivateVoice, VB hwBreak, VK hwKeyOff, SP hwInitSamplePlayback, FX sndFXStartPara, FK sndFXKeyOff; DTK: DP/DX/DE/DS/DA al
 * EMITIR cada orden del DVD-stream (DVDPrepareStreamAsync, Cancel, StopAtEnd, ErrorStatus, PlayAddr), DC al llamar al callback del
 * DTK que la termina, DF (solo el port: a = orden 6-10, b = resultado) al terminar cada orden en la unidad virtual (lo que en Dolphin
 * da el gancho DI) y AI al llamar al callback del AI-stream; AV/AR/AP (volumen y estado del AI-stream) y MV/MM (sndVolume, sndMasterVolume).
 * Solo escribe en el fichero: no lee el reloj del host ni cambia nada de la simulación (sin la variable, una comprobación y vuelve). */
#ifndef SCON4_OS_SONTRAZA_H
#define SCON4_OS_SONTRAZA_H

#include "game/sdk.h"

#ifdef __cplusplus
extern "C" {
#endif

/* n = cuántos de a-d se escriben (1-4) */
void gos_sontraza(const char* ev, int n, u32 a, u32 b, u32 c, u32 d);
/* 1 si SCON4_SONIDO_TRAZA está puesta (para no calcular argumentos en vano) */
int gos_sontraza_activa(void);

#ifdef __cplusplus
}
#endif

#endif
