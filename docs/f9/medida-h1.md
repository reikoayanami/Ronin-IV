<!-- RKO (27/11/26 16:08) — T9.7: la medida tras O1-O7 en la Vita del usuario (H1): no cabe todavía; plan B decidido con el usuario -->
# F9 · H1: la medida tras optimizar, en la Vita (T9.7)

Hecho el 27/11/26 con el usuario y su Vita (HENkaku Ensō 3.65, 444 MHz pedidos → 436 MHz medidos). Lote: `build/t96/b/t97/` (16 pases en o3t;
1, 2 y 15 en o2t y o3a). Resultados crudos y resúmenes en `build/t97/` (`res/`, `resumen_todo.txt`; datos del juego: nunca al repo).
Resumen: `python3 -I tools/vita/resumir.py build/t97/res --ref build/t91/orq/vita/scon4/ref`.

## 1. Lo que tiene que dar igual: da igual
- **Autopruebas en el A9** (FPSCR de verdad, FZ/DN), en **o3t, o2t y o3a**: O2 (200 000 casos por función), O4 (200 000) y O7 (20 000
  llamadas con y sin FZ): **0 distintos** en las tres builds; `scalar_storage_order` bien.
- **Lockstep en el aparato** (heap 60, O1 diferido): sin sonido (`L`) y con sonido (`LS`): **columnas 1-6 iguales** en 2992 filas; la 7 (montón)
  difiere en 7 frames desde el 2580: la diferencia del DAZ aceptada en T7.12b.
- **Caídas a la vía lenta en partida**: O2 0 de 2,56 M lotes; O4 0 de 7,33 M fma de doble; O7 0.
- Ni volcados ni desbordes de pila; 54 MiB libres de usuario constantes; montón de newlib ≤ 3 MiB.

## 2. ¿Cabe? No todavía (escena 6 = combate, con sonido, todo encendido, o3t; ms)
| escenario | media | p50 | p95 | p99 | lógica p50 | dibujo p50 | MusyX p50 | resto p50 |
|---|---|---|---|---|---|---|---|---|
| 1v1 contra la CPU | 25,17 | 27,49 | 34,35 | 38,12 | 10,01 | 11,95 | 3,36 | 1,36 |
| «Ver» 1v1 | 23,95 | 24,22 | 28,56 | 31,68 | 11,88 | 7,25 | 3,21 | 1,40 |
| entrenamiento | 21,60 | 22,62 | 28,51 | 33,19 | 10,03 | 7,87 | 3,23 | 1,37 |
| 3 contra 3 | 33,05 | 34,31 | 53,01 | 60,75 | 13,90 | 15,61 | 3,22 | 1,03 |

Criterio de la ADR: p50 ≤ 12, p99 ≤ 14,5, < 1 % de frames > 16,68 ms → **no se cumple** (85-96 % de los frames de combate pasan de 16,68).
Frente a T9.1 (o2t sin O1-O7, 1v1 46,2 ms de media) **−45 %**; la estimación de T9.6 (≈ 23-25 ms) acertó; el riesgo de «≈ 20-22 ms» se confirmó
y quedó algo peor. Los ganchos de las zonas cuestan ≈ 0,4 % (TS 25,07 frente a PS 25,17). El sonido entero en el hilo ≈ 4,9 ms (P sin sonido 20,29).

## 3. Lo que gana cada optimización en ARM (1v1, media de la escena 6; o3t)
| apagada | media | diferencia |
|---|---|---|
| ninguna (todo encendido) | 25,17 | — |
| O7 (reverb en lote) | 25,75 | O7 gana 0,58 ms (MusyX p50 3,88 → 3,36) |
| O4 (fma de doble rápida) | 26,83 | O4 gana 1,66 ms |
| O2 (lotes de matrices) | 26,26 | O2 gana 1,09 ms |
| O1 (inmediato) | 38,24 | O1 gana 13,07 ms (dibujo 23,5 → 10,7) |
| todas (O1 inmediato, O2/O4/O7 lentas), -O3 | 43,98 | el punto de partida a -O3 |
| 3 contra 3 con O2/O4/O7 apagadas | 36,27 | frente a 33,05: ganan 3,2 ms con 6 personajes |

Micro de las autopruebas (o3t): fma de doble 2,18×; HandleReverb 1,29×; **O2 Concat 1,08×, pero Inverse 0,84×, InvXpose 0,85× y MultVec 0,65×**
(en ARM el lote de esas tres es más lento que la vía exacta; Concat, con 1,67 M llamadas por pase, es lo que hace ganar a O2). Pendiente menor:
dejar en lote solo Concat (y MultVecSR/GXProject si el micro lo dice) en la Vita; ≈ 0,1-0,2 ms.

## 4. O6: -O3 Thumb, la principal (decisión del usuario, 27/11/26)
| build | 1v1 PS media / p50 | TS media | frente a o3t |
|---|---|---|---|
| o3t (`vita`, -O3 Thumb, SCON40001) | 25,17 / 27,49 | 25,07 | — |
| o3a (`vita-o3a`, -O3 ARM) | 25,46 / 27,82 | 25,30 | +1,2 % |
| o2t (`vita-o2`, -O2 Thumb) | 26,72 / 29,32 | 26,64 | +6,2 % |

## 5. Decisiones del usuario (27/11/26)
- **Plan B de 1v1: el dibujo y el sonido fuera del hilo de la simulación.** El dibujo del juego (HSD generando la FIFO, ≈ 12 ms p50) del frame N
  en el 4.º núcleo (CapUnlocker) mientras la lógica calcula el N+1, sobre una copia del estado que lee el dibujo, con +1 frame de cola; y **estudiar**
  sacar el tic de MusyX (≈ 3,4 ms) al núcleo del mezclador sin romper el lockstep `--sonido`. Quedaría lógica + resto ≈ 11,4 ms p50 (p99 ≈ 15-16:
  justo). Tramo nuevo **T9.12b** (tras el trampolín por hilo de T9.12, que es su requisito), con nueva medida en el aparato.
- **3-4 jugadores: se decide tras el plan B** con la cifra nueva (hoy 34,3 ms p50; con el plan B ≈ 18 ms: ralentizado ≈ 10 % u oculto).
- **Build principal: -O3 Thumb** (`vita`).

## 6. Incidencias
- Las builds de T9.6 se compilaron **sin `SCON4_LIBPERF`**: sin contadores PMU; el pase 16 (`pmu=2`) repite el 14. Para T9.12b: compilar con libperf.
- Al acabar el pase 16 el banco se quedó parado al cerrar (el .log quedó a 0 B y se escribió después, 5081 B); sin volcado. El usuario lo cerró.
- El reloj de la Vita va 1 h por detrás del PC (las horas de `res/`).
