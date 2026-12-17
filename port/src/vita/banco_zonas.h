/* RKO (25/11/26 20:16) — T9.1 (A): el pase P de scon4-banco (ADR 008, T9.1: el perfil en el aparato): dónde se va el tiempo de cada frame lógico,
 * por zonas EXCLUSIVAS que suman el frame, y, con libperf, los contadores PMU del A9 por zona; y el pase MHZ (la frecuencia real de la CPU).
 * Los ganchos NO están en el código del juego ni en scon4-core: son envoltorios de enlazador (-Wl,--wrap=X, solo en el enlace de scon4-banco;
 * port/src/vita/CMakeLists.txt) que llaman a la función de verdad (__real_X) y, si el pase no es P, no hacen nada más. Zonas:
 *   logica   TsksExec y wP_RunObjectFrameFunctions llamadas fuera de toda zona (el bucle de GAME_Main/SCENE_LOOP: TsksExec(0,5),
 *            wP_RunObjectFrameFunctions, TsksExec(5,0x19)); el TsksExec(0x19,0x1E) de dentro del dibujo es dibujo
 *   dibujo   fn_80011884 (HSD_StartRender + fn_80011B58 + HSD_EndRender + TsksExec(0x19,0x1E) + fn_80086A60), SIN lo solo-GX
 *   solo_gx  PSMTXConcat, PSMTXInvXpose y HSD_MtxScaledAdd llamadas dentro de SetupEnvelopeModelMtx (el método +0x40 de hsdPObj, que llama a
 *            SetupRigid/SharedVtxModelMtx y pobj_load_nrm_tex; se entra por gfn_host_of: banco_zonas.c) y no desde HSD_JObjSetupMatrixSub (la
 *            matriz del JObj: estado); con «fino», cronometradas una a una; sin él, solo contadas (y su tiempo queda en dibujo)
 *   musyx    el tic de MusyX (gos_musyx_tic_gancho, con sonido: pases PS)
 *   resto    lo demás (la cola de handle_controller_inputs, fn_80011804, TskSendMsg, fn_801078D8, la espera del retrace en tiempo virtual…)
 * Salida: <base>.zonas.tsv (una fila por frame) y una sección en <base>.resumen.txt (p50/p95/p99 por zona y escena; PMU por zona y escena).
 * RKO (26/11/26 13:04) — T9.3 (B): O1 (ADR 008; port/src/gfx/gxmtx.h). Las Setup*ModelMtx ya no calculan: emiten órdenes (gxmtx_emitir) y el
 * ejecutor hace la cuenta (en inmediato, dentro de la emisión: sus hojas PSMTXConcat/InvXpose/ScaledAdd siguen en solo_gx; en diferido, al
 * expandir la pseudo-orden en el lado de GX: fuera del hilo de la simulación). Zona nueva, al final de las columnas:
 *   o1       gxmtx_emitir sin las hojas solo-GX (con fino; sin él, solo se cuentan las órdenes): en inmediato, las cargas de GX y lo que el
 *            ejecutor hace aparte de las hojas (PSMTXInverse, HSD_MtxInverseConcat, la copia «no invertible»); en diferido, escribir la pseudo-orden.
 *            gx_sim = solo_gx + o1 = lo de O1 que queda en el hilo de la simulación.
 * Opción gx=1 (con SCON4_GXFIFO=bufer): en cada límite de la FIFO, gxdec recorre el frame con la expansión (el trabajo del hilo de render), cronometrado
 * FUERA de las zonas: columnas lado_gx (gxdec entero) y expandir (dentro, las expansiones) y pseudo (las expandidas). */
#ifndef SCON4_VITA_BANCO_ZONAS_H
#define SCON4_VITA_BANCO_ZONAS_H
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "banco_ext.h"

typedef void (*ZonasPant)(const char* fmt, ...) __attribute__((format(printf, 1, 2)));

/* Prepara un pase con zonas (antes de arrancar el juego, en el hilo del juego): ARG = las opciones de escenarios.txt («pmu=1..4», «fino=0|1»),
 * BASE = <dir>/res/<nombre>.<pase>.<variante>, FRAMES = el tope. Abre <base>.zonas.tsv, elige el reloj y lo calibra (≈ 0,2 s), carga libperf
 * si está y programa los eventos. 0 = bien. */
int zonas_preparar(const char* arg, const char* base, unsigned frames, int con_sonido, ZonasPant pant);
/* En el gancho de frame del banco (banco_frame): zonas_corte lo PRIMERO, luego _ini (si VALIDO, escribe la fila del frame anterior; US = su
 * tiempo de pared, el del .tiempos.tsv) y _fin lo ÚLTIMO (lo que pasa entre zonas_corte y _fin no cuenta, como en banco_frame). */
void zonas_corte(void); /* lo primero del gancho: cierra las cuentas del frame hasta aquí (el resto de _ini puede ir después) */
void zonas_gancho_ini(uint32_t frame, int32_t escena, uint32_t us, int valido);
void zonas_gancho_fin(void);
/* el tic de MusyX (desde banco_tic): fin = 0 al entrar, 1 al salir */
void zonas_tic(int fin);
/* la sección de zonas del resumen (en fin(), con F abierto o NULL) */
void zonas_resumen(FILE* f, ZonasPant pant);
int zonas_activas(void);

/* libperf (si el banco se compiló con SCON4_LIBPERF): el estado de la carga y, la 1.ª vez en el hilo, arranca sus contadores. 1 = la PMU es accesible desde este proceso; 0 = no
 * (sin el plugin de kernel, sin el módulo o en Linux); msg explica. */
int zonas_libperf(char* msg, size_t len);
/* RKO (25/11/26 21:05) — T9.1 (A): carga en caliente: _cargar en el hilo principal ANTES de crear el hilo del juego (<dir>/libperf.skprx con taiHEN y
 * app0:libperf.suprx; deja plat_al_salir = _descargar, que para y descarga los dos en orden inverso). Sin SCON4_LIBPERF, nada. */
void zonas_libperf_cargar(void);
void zonas_libperf_descargar(void);

/* El pase MHZ (banco.c lo trata como una pieza: «mhz - N MHZ», N = millones de sumas dependientes por repetición) */
int banco_mhz(const BancoCtx* ctx);
/* RKO (03/12/26 18:59) — T9.12b-3 (B): el pase D7 (banco_d7.c, solo con SCON4_BANCO_D7): el gancho del dibujo (NULL = lo de siempre) y la pausa de las
 * zonas (1 = lo que pase hasta zonas_pausa(0) no cuenta en ninguna zona) */
#if defined(SCON4_BANCO_D7)
extern void (*zonas_d7_gancho)(void (*dibujar)(void));
void zonas_pausa(int si);
#endif
#endif
