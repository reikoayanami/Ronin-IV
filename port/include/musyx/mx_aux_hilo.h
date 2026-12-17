/* RKO (03/12/26 14:43) — T9.12b-2 (B): D4 (ADR 008, T9.12b; docs/f9/dibujo-estudio.md §7): los auxiliares de MusyX (salHandleAuxProcessing: la reverb HI
 * del auxiliar A y el eco del B sobre los búferes auxA/auxB de MEM1, ≈ 72 % del tic en el PC, ≈ 2 ms por frame en la Vita) en un HILO PROPIO.
 *
 * Interruptor: SCON4_MUSYX_AUX = hilo | hilo_estres (vacía, sin definir, 0 u otra cosa = apagado; leída una vez). Apagado, nada cambia: el tic llama a
 * salHandleAuxProcessing como siempre y las juntas son una comparación con 0.
 * RKO (03/12/26 20:19) — T9.12b-3 (orq): EN LA VITA, sin definir o vacía = «hilo» (encendido por defecto, decisión del usuario tras medirlo en el
 * aparato: −1,45 ms por frame en combate); «0» lo apaga. En Linux, como arriba (apagado por defecto: las referencias no cambian).
 *
 * Encendido (port/src/musyx/aux_hilo.c):
 *  - APUNTAR (en el tic, en el sitio de salHandleAuxProcessing, hardware.c): el hilo del juego hace el PLAN de la llamada (salAuxPlan, hw_dspctrl.c:
 *    las mismas condiciones que salHandleAuxProcessing, con salAuxFrame de ese tic: qué callback, sobre qué búfer y con qué «user») y lo deja en la
 *    cola; el hilo «scon4-aux» lo EJECUTA (salAuxEjecutar), en orden. El plan es lo que leería salHandleAuxProcessing en el tic; el callback sigue
 *    leyendo y escribiendo la RAM de consola (la estructura «user», las líneas de la reverb y del eco, los búferes auxA/auxB).
 *  - JUNTAR (esperar a que la cola se vacíe) antes de TODA lectura de lo que escribe el callback:
 *      · en cada tic, dentro de salCtrlDsp (hw_dolphin.c) justo antes de su foto para el mezclador del host (dsp_cola_foto; salBuildCommandList,
 *        que solo lee las direcciones de dspStudio, corre a la par): la foto COPIA la estructura «user»
 *        (DSP_TROZO_AUX) que el callback del tic anterior avanza; sin esta junta el mezclador vería punteros viejos y se reiniciaría (el WAV cambia,
 *        aunque el lockstep —SCON4_PAD_LOG— no lo vería). Por eso como mucho hay UNA llamada pendiente: la del tic en curso, que corre a la par
 *        que el resto del tic (synth/seq, 3D, streams) y que el juego hasta el tic siguiente;
 *      · en el gancho del mando (os/pad.c, padr_hook: los hashes de SCON4_PAD_LOG, columnas 6 y 7);
 *      · en las llamadas del juego que cambian los auxiliares (sndSetAuxProcessingCallbacks, sndAuxCallbackPrepareReverbHI/PrepareDelay, UpdateSettingsReverbHI/Delay, ShutdownDelay,
 *        salActivateStudio) y en OSResetSystem (el reinicio en caliente vuelve a cargar MEM1);
 *      · al salir (atexit: junta y para el hilo).
 *    Nada más lee esa memoria (comprobado con lockstep --sonido, el WAV y el volcado de la DSP; informe de B de T9.12b-2). La llamada de
 *    PARAMETERUPDATE que synth.c hace a los mismos callbacks (motivo 1) no lee nada (vuelven antes): no se junta.
 *  - En el hilo: el entorno de coma flotante ENTERO del hilo del juego (MXCSR / FPCR / FPSCR, leído en el tic que crea el hilo): el «flush to zero»
 *    del modo NI y, en ARM, DN = 0 (la trampa de la Vita: un hilo nuevo nace con DN = 1),
 *    y SCON4_O7/SCON4_O4 ya leídos por el hilo del juego antes de crearlo (nada se lee con prisas desde dos hilos). Carrera conocida y sin
 *    efecto en la simulación: los contadores de diagnóstico de O4 (ppcfp_o4_cuenta, solo con PPCFP_FMA_SOFT: la Vita, i686) los suman los dos
 *    hilos sin atómicas (con SCON4_O4_CUENTAS=1 puede faltar alguna); los de O7 (mx_o7_cuenta), con el hilo encendido, solo los suma el hilo.
 *  - hilo_estres: lo mismo con un retraso al azar (0-2 ms) antes de cada llamada y sin espera activa en las juntas: para sacar carreras.
 *  - El hilo se crea con la primera llamada apuntada: plat_hilo_crear en la Vita (registra el trampolín; núcleos con mx_aux_hilo_nucleos), pthread en
 *    Linux. Sincronía: índices atómicos (seq_cst) y, si hay que dormir, dos semáforos (sem_t / SceKernelSema; espera activa corta antes).
 * Estado del host (tools/estado_host.tsv, «presentacion», no): la cola está vacía tras cada junta; una instantánea (L3) tiene que juntar antes. */
#ifndef SCON4_MUSYX_MX_AUX_HILO_H
#define SCON4_MUSYX_MX_AUX_HILO_H

#include "guest/gtypes.h"

/* una llamada del plan: el callback (puntero del host, ya resuelto con GFNCALL en el hilo del juego), su búfer (dirección de consola de los 0x780 B
 * L/R/S) y su «user» (palabra de consola) */
typedef void (*MxAuxCallback)(u8 reason, void* info, u32 user);
typedef struct MxAuxLlamada {
    MxAuxCallback fn;
    u32 work, user;
} MxAuxLlamada;
#define MX_AUX_LLAMADAS_MAX 16u /* 8 estudios × 2 auxiliares */

/* hw_dspctrl.c: el plan de salHandleAuxProcessing con el salAuxFrame dado (como mucho max llamadas; devuelve cuántas) y su ejecución */
u32 salAuxPlan(MxAuxLlamada* l, u32 max, u8 aux_frame);
void salAuxEjecutar(const MxAuxLlamada* l, u32 n);

/* -1 = sin leer SCON4_MUSYX_AUX; 0 = apagado; 1 = hilo; 2 = hilo_estres */
extern int mx_aux_hilo_modo;
int mx_aux_hilo_iniciar(void);
static inline int mx_aux_hilo_on(void) {
    int m = mx_aux_hilo_modo;
    return (m >= 0 ? m : mx_aux_hilo_iniciar()) > 0;
}
/* banco y pruebas: fija el modo sin mirar SCON4_MUSYX_AUX (junta antes; el hilo, si ya existe, sigue; 0 = apagado) */
void mx_aux_hilo_fijar(int modo);
/* núcleos del hilo (máscara de plat_hilo_crear: bit k = núcleo k; 0 = cualquiera); solo antes de que se cree. Linux: sin efecto */
void mx_aux_hilo_nucleos(unsigned mascara);
/* RKO (11/12/26 11:51) — T9.19 (C): la prioridad del hilo en la Vita (la de plat_hilo_crear; 0 = la de serie); solo antes de que se cree. Linux: sin efecto */
void mx_aux_hilo_prioridad(int prioridad);

/* el tic (hardware.c), en el sitio de salHandleAuxProcessing, con el modo encendido.
 * RKO (03/12/26 15:17) — T9.12b-2 (B): el plan y la ejecución van como punteros desde aquí (en línea, en hardware.c) y no los nombra aux_hilo.c: si
 * no, quien enlaza aux_hilo.o (salCtrlDsp → la junta del tic) arrastra hw_dspctrl.o del archivo y choca con los dobles de las pruebas (test_dsp
 * define su salBuildCommandList) */
typedef u32 (*MxAuxPlanFn)(MxAuxLlamada* l, u32 max, u8 aux_frame);
typedef void (*MxAuxEjecutarFn)(const MxAuxLlamada* l, u32 n);
void mx_aux_hilo_apuntar_con(MxAuxPlanFn plan, MxAuxEjecutarFn ejecutar);
static inline void mx_aux_hilo_apuntar(void) { mx_aux_hilo_apuntar_con(salAuxPlan, salAuxEjecutar); }
/* junta: vuelve cuando no queda nada pendiente. Sin nada pendiente (siempre con el modo apagado), una comparación */
extern int mx_aux_hilo_pend; /* solo el hilo del juego: 1 = hay algo apuntado sin juntar */
void mx_aux_hilo_juntar_lento(void);
/* RKO (03/12/26 14:49) — T9.12b-2 (B): mutantes para comprobar que las pruebas ven la falta de una junta (-DMX_AUX_HILO_MUTANTE=n, solo en builds
 * privadas de prueba; el informe de B dice qué sale DISTINTO): 1 sin la junta del tic (en salCtrlDsp) (la foto de la DSP copia la «user» vieja: el WAV y
 * SCON4_DSP_VOLCAR cambian; el SCON4_PAD_LOG no), 2 sin las demás juntas (gancho del mando, ajustes de los auxiliares, reinicio; se ve con
 * hilo_estres en las columnas 6/7 del SCON4_PAD_LOG) */
#ifndef MX_AUX_HILO_MUTANTE
#define MX_AUX_HILO_MUTANTE 0
#endif
static inline void mx_aux_hilo_juntar(void) {
#if MX_AUX_HILO_MUTANTE != 2
    if (mx_aux_hilo_pend) mx_aux_hilo_juntar_lento();
#endif
}
/* la del tic (hw_dolphin.c, en salCtrlDsp antes de la foto de la DSP) */
static inline void mx_aux_hilo_juntar_tic(void) {
#if MX_AUX_HILO_MUTANTE != 1
    if (mx_aux_hilo_pend) mx_aux_hilo_juntar_lento();
#endif
}
/* junta y para el hilo (atexit; se puede llamar más veces) */
void mx_aux_hilo_parar(void);

/* cuentas (para el banco y el resumen): llamadas al plan, callbacks ejecutados, juntas con algo pendiente, de ellas las que encontraron el hilo
 * sin acabar (espera) y las que tuvieron que dormir; como mucho pendientes a la vez */
typedef struct MxAuxHiloCuentas {
    u64 apuntadas, callbacks, juntas, esperas, dormidas;
    u32 max_pend, hilo_vivo;
} MxAuxHiloCuentas;
void mx_aux_hilo_cuentas(MxAuxHiloCuentas* c);
void mx_aux_hilo_cuentas_cero(void);

#endif
