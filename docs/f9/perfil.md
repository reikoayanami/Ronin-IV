<!-- RKO (25/11/26 22:58) — T9.1: el perfil de SCON4 en la Vita real del usuario (zonas, PMU con libperf en caliente, MHz, lockstep, -O3/ARM) -->
# F9 · El perfil de SCON4 en la Vita (T9.1)

Medido el 25/11/26 en la Vita del usuario (PCH, HENkaku Ensō 3.65, SD2Vita, CapUnlocker cargado) con `scon4-banco` y la ISO de SCON4 2.1.0
(`ux0:data/scon4/SG4JDA.iso`). Kit, LEEME y resultados crudos en `build/t91/orq/vita/` (`res/`, `resumen.txt`; datos del juego: nunca en el repo).
Tabla completa: `python3 -I tools/vita/resumir.py build/t91/orq/vita/res --ref build/t91/orq/vita/scon4/ref`.

## 1. Qué se midió y cómo

- **Pases nuevos del banco** (`port/src/vita/banco_zonas.{h,c}`, `banco.c`): `P`/`PS` (la simulación sin/con sonido, partida en **zonas exclusivas**
  que suman el frame: lógica = TsksExec + wP_RunObjectFrameFunctions; dibujo = fn_80011884 sin lo solo-GX; **solo-GX** = PSMTXConcat, InvXpose y
  HSD_MtxScaledAdd dentro de SetupEnvelopeModelMtx/HSD_JObjSetupMatrixSub; musyx = el tic; resto), con opciones `pmu=1..4` (4 juegos de 6 eventos del
  A9) y `fino=0|1`; `MHZ` (la frecuencia real). Los ganchos son **envoltorios del enlazador** (`-Wl,--wrap=`) solo en el enlace del banco: ni
  `src/` ni `scon4-core` cambian (regresión IGUAL). Con las zonas encendidas el lockstep sigue IGUAL (PC, i686, Vita3K y la Vita).
- **libperf** (shoui520/libperf @3905aa16, MIT) **cargado en caliente** por el banco (`taiLoadStartKernelModule` antes de crear el hilo del juego,
  `libperf.suprx` del vpk; banco «unsafe»), **sin tocar `ur0:tai/config.txt`** (decisión del usuario): en el aparato, «PMU accesible sí». Reloj de las
  zonas = PMCCNTR: un par de lecturas 54-57 ns (plat_us: 1,5 µs).
- **Autoprueba SSO** en el aparato (`banco_sso.c` con `tests/guest/sso_test.c`): «scalar_storage_order bien» con el gcc 15.2 de VitaSDK en o2t, o3t y o2a.

## 2. La frecuencia

| Pedido | `scePowerGetArmClockFrequency` | Bucle de 10⁸ sumas dependientes | Ciclos de la PMU |
|---|---|---|---|
| 444 MHz | 444 | 435,6 MHz | **436,9 MHz** (1,003 ciclos por suma) |
| 333 MHz | 333 | 325,1 MHz | 326,1 MHz |

El reloj real a «444» es **≈ 437 MHz** (−1,6 %); en los pases, 440-442 ticks/µs. CapUnlocker no cambia la frecuencia (da el 4.º núcleo).

## 3. Tiempos por frame en combate (escena 6, o2t = -O2 Thumb; ms)

| Escenario | Pase | media | **p50** | p95 | p99 | > 16,68 ms | Estimado en T9.0 |
|---|---|---|---|---|---|---|---|
| sg4_vscom (1v1) | T | 39,6 | 44,6 | 62,9 | 65,3 | 85 % | 41-46 |
| sg4_vscom (1v1) | TS (sonido) | 45,2 | **50,2** | 68,9 | 72,0 | 85 % | 46-51 |
| sg4_modo_ver_1v1 | PS | 50,0 | **50,9** | 65,4 | 69,7 | 96 % | ≈ 46 (+ sonido) |
| sg4_entreno | PS | 41,8 | 45,9 | 52,2 | 56,1 | 87 % | ≈ 41 (+ sonido) |
| sg4_modo_4p_3mc (6 personajes) | PS | 59,2 | **62,5** | 80,3 | 126,2 | 88 % | ≈ 73 |
| menús (sg4_modo_reglas_opciones, todas las escenas) | P | 19,3 | 19,6 | 20,3 | 20,6 | 95 % | ≈ 19 |

**El estimado de T9.0 (PC base × 37,5) acertó en el 1v1** (≈ 3× de mejora necesaria) y **se pasó en el de 6 personajes**: 62,5 ms = **1,2× el 1v1**,
no 1,5×. MusyX dentro de la simulación: ≈ 3,8-4,2 ms por frame (con sonido).

## 4. Las zonas (combate, media por frame, ms)

| Escenario | Total | Lógica | Dibujo (sin solo-GX) | **Solo-GX** | MusyX | Resto | Llamadas solo-GX |
|---|---|---|---|---|---|---|---|
| sg4_vscom PS | 46,2 | 11,7 (25 %) | 12,9 (28 %) | **15,3 (33 %)** | 4,2 (9 %) | 1,5 | 5345 |
| sg4_modo_ver_1v1 PS | 50,0 | 15,0 (30 %) | 8,8 (18 %) | **20,0 (40 %)** | 4,2 (8 %) | 1,6 | 7096 |
| sg4_entreno PS | 41,8 | 11,6 (28 %) | 8,9 (21 %) | **15,1 (36 %)** | 4,2 (10 %) | 1,5 | 5295 |
| sg4_modo_4p_3mc PS | 59,2 | 17,0 (29 %) | 16,4 (28 %) | **19,7 (33 %)** | 4,2 (7 %) | 1,2 | 6984 |

**Dibujo + solo-GX = 46-61 % del frame**; lo solo-GX sólo, **33-40 %**: el reparto del A9 coincide con el del i686 de T9.0 (37 %). **El orden de la
ADR 008 se mantiene: O1 (sacar lo solo-GX de la simulación) primero.** Con 6 personajes crecen la lógica (×1,45) y el dibujo; lo solo-GX, ×1,3.

## 5. La PMU (sg4_vscom P, combate; media por frame)

| Medida | Valor | Lectura |
|---|---|---|
| Ciclos / instrucciones | 17,7 M / 16,0 M | **IPC ≈ 0,90** |
| Emisión sin despacho | 7,27 M ciclos (**41 %**) | paradas por dependencias: la cadena de la emulación de coma flotante (vmrs/vmov de `ppcfp.h`) |
| Emisión vacía | 1,87 M (11 %) | |
| Paradas por caché I / D | 0,38 M (2,2 %) / 0,67 M (3,8 %) | **la memoria no es el cuello** |
| Fallos de predicción | 148 k (≈ 7 % a ~8 ciclos) | |
| Instrucciones VFP / NEON | 3,30 M (21 %) / 40 k | casi nada de NEON hoy |
| Fallos de µTLB D / I | 2,9 k / 0,35 k | despreciables |

Conclusión: el A9 no espera a la memoria, espera **a sí mismo** (dependencias en la coma flotante emulada). Confirma O1 (quitar trabajo) y O2/O4
(caminos rápidos exactos que eviten las comprobaciones `vmrs` encadenadas) como las palancas; las optimizaciones de caché, secundarias.

## 6. Opciones de compilación (fila 99; sg4_vscom T, combate, p50)

| Variante | p50 | Diferencia |
|---|---|---|
| o2t (-O2, Thumb) | 44,63 ms | — |
| **o3t (-O3, Thumb)** | **42,57 ms** | **−4,6 %** |
| o2a (-O2, ARM) | 43,90 ms | −1,6 % |

Como en T7.12b: `-O3` vale ≈ 5 %; ARM, poco. O6 (ADR 008) pasa el preset de la Vita a -O3.

## 7. Lockstep en el aparato

`sg4_vscom` L y LS (sin y con sonido, 2992 filas): **columnas 1-6 IGUALES al PC**; la 7 (montón) difiere en 7 filas desde el frame 2580 (el DAZ de
ARM, aceptado en T7.12b). La ISO subida (verificada por SHA-256 en la subida) da los mismos hashes de juego que el PC.

## 8. Memoria

120 MiB libres de usuario durante todos los pases (el banco no lleva aún `ATTRIBUTE2=12`: T9.17); montón de newlib en uso 0,6-2,9 MiB.

## 9. Lo que cambia para el plan

- El objetivo sigue siendo **≈ 3× en 1v1** (≈ 50 ms con sonido → ≤ 16,68; criterio «cabe» de la ADR 008: p50 ≤ 12 ms y p99 ≤ 14,5 ms en el hilo de la
  simulación, con MusyX fuera de él o dentro de esa cifra).
- **6 personajes ≈ 1,2× el 1v1** (no 1,5×): si el 1v1 llega a ≈ 15 ms, el 3 contra 3 quedaría en ≈ 18-20 ms; la decisión de T9.7 parte de aquí.
- La frecuencia real es 437 MHz: todos los tiempos de la Vita ya la llevan dentro.
- Herramientas para T9.7: el mismo kit (pases P/PS con zonas y PMU) mide cada optimización en el aparato.
