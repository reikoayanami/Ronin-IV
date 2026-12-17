<!-- RKO (03/12/26 20:20) — T9.12b-3: la medida en la Vita: la reverb en su hilo (D4) y la puerta del plan B (D2 y D7); el plan B se aparca -->
# F9 · La puerta del plan B, medida en la Vita (T9.12b-3)

Hecho el 03/12/26 con el usuario y su Vita (HENkaku Ensō 3.65, 444 MHz), orquestador + A, B y revisor R (semáforo 10; `build/t912b3/`).
Decisión previa del usuario (03/12/26 18:31): el plan B sigue **solo si pasa una puerta** en el aparato: (a) la instrumentación de stores (D2) cuesta
≤ 1,5 ms por frame y (b) el dibujo de la 2.ª instancia del juego (D7) en otro núcleo no se encarece más del 15 %. **Resultado: (a) NO pasa, (b) sí.
El plan B se aparca; sigue T9.13 (el backend vitaGL y el render en su núcleo).** Además, la reverb de MusyX en su hilo (D4) queda **encendida por defecto en la Vita**.
Resultados crudos en `build/t912b3/orq/vita{,_d2,_d7}/res` (datos del juego: nunca al repo). Informes: `build/t912b3/orq/informe_{a,b,r}.md`.

## 1. D4: la reverb/eco de MusyX en el hilo «scon4-aux» (banco o3t de HEAD, b71176b)
Combate (escena 6), ms por frame (`tools/vita/resumir.py`):
| pase | frame p50 | p99 | MusyX p50 |
|---|---|---|---|
| sg4_vscom PS aux=0 (apagado) | 27,84 | 37,20 | 3,33 |
| sg4_vscom PS aux=1 (cualquier núcleo) | **26,40** | 35,58 | 1,83 |
| sg4_vscom aux=1 auxn=2 / auxn=4 (núcleo 1 / 2) | 26,38 / 26,39 | 35,42 / 35,47 | 1,85 / 1,86 |
| sg4_vscom aux=1 auxn=8 (4.º núcleo, CapUnlocker) | 26,64 | 35,68 | 2,22 |
| sg4_modo_ver_1v1 aux=0 / aux=1 | 24,62 / **23,17** | 31,99 / 30,26 | 3,18 / 1,80 |
- **−1,45 ms por frame** (R estimaba 1-1,4). El hilo hace todo el trabajo (19 790 callbacks en 2996 frames); ≈ 70 % de las juntas esperan, como en el PC.
- **Lockstep con sonido en el aparato con el hilo (LS, `SCON4_MUSYX_AUX=hilo`)**: columnas 1-6 iguales a la referencia; la 7 (montón), las 7 de
  siempre desde el frame 2580 (DAZ, T7.12b). El hilo no cambia la simulación en el A9 (FPSCR/DN bien puestos).
- **Decisión del usuario:** encendido por defecto en la Vita, en cualquier núcleo (`aux_hilo.c`: sin la variable = «hilo» con `__vita__`; «0» lo
  apaga). En Linux sigue apagado por defecto (las referencias no cambian). El 4.º núcleo no conviene para este hilo.

## 2. Puerta (a): D2, la instrumentación de stores (A; R revisa) — NO pasa
- `SCON4_D2=ON` (CMake, apagado): `scon4_game` + `scon4_os` con `-fsanitize=kernel-address -fsanitize-recover=kernel-address` y `asan-instrument-reads=0
  asan-stack=0 asan-globals=1 asan-instrumentation-with-call-threshold=0 asan-kernel-mem-intrinsic-prefix=1`; `port/src/d2_marca.c` marca el bloque de 64 B
  de MEM1 en un mapa de bytes (store4 = 12 instrucciones Thumb). 46 951 stores instrumentados; .text +9 %. **`asan-globals=0` no instrumenta los stores a
  variables con nombre (todas las del DOL)**: lo vio la cobertura del PC, no objdump.
- PC: regresión corta 6 IGUAL y `--sonido` IGUAL con D2; cobertura en combate: 0 bloques cambiados sin marca (p50) salvo el pread del DVD y str*/snprintf
  de la libc (fáciles de marcar); ≈ 200-230 k llamadas por frame; se marcan ≈ 5 200 bloques/frame de los que cambian ≈ 1 000 (copiar lo marcado ≈ 330 KB).
- **Vita** (banco d2 SCON40004 frente al o3t SCON40001 del MISMO árbol; R lo comprobó objeto a objeto), combate p50:
| | frame o3t | frame d2 | **frame − dibujo: d2 − o3t** (la puerta, R) | frame entero: d2 − o3t | solo la llamada (d2=0) |
|---|---|---|---|---|---|
| sg4_vscom | 27,90 | 38,11 | **+4,18 ms** | +10,21 | +3,25 |
| sg4_modo_ver_1v1 | 24,57 | 33,75 | **+4,87 ms** | +9,17 | +3,83 |
  Ruido: el o3t repetido da ±0,06 ms. **El coste es la llamada por store**, no la marca: para quedarse en 1,5 ms haría falta ≤ ≈ 6 ciclos por llamada (R).

## 3. Puerta (b): D7, la 2.ª instancia en el banco de la Vita (B; R revisa) — pasa
- Banco d7 (SCON40005): `arm-vita-eabi-ld -r` + `objcopy --redefine-syms` (i2_, 12 872 símbolos; 0 ABS; envoltorios LIMPIO, las importadas de la 2.ª
  por el mismo trampolín); pase `D7`: por dibujo copia MEM1, pilas y estáticos (fuera de la medida), la 2.ª dibuja en el hilo «scon4-d7» (su ventana de
  pilas DENTRO de la pila real del hilo) en otro núcleo, en serie; luego la 1.ª; FIFO comparadas. Montón de newlib a 64 MiB para que quepa (no sesga:
  el control va en el mismo .vpk).
- **Vita, sg4_vscom, combate (escena 6), ms por dibujo p50:** 1.ª sola (control `i2=0`) 14,51; **2.ª en otro núcleo 14,96 → razón 1,03** (umbral 1,15);
  en el mismo pase 2.ª/1.ª = 0,975. **FIFO iguales en los 2988 dibujos** del aparato. Copia de 32 MiB ≈ 183 ms por dibujo (solo de la prueba).
  El dibujo sale más caro que en el pase P (12,2) porque aquí las FIFO van a búfer para compararlas.
- Lo que no se midió: `sinc=1` (cortado al cerrar el banco) y ver_1v1 (lote corto por decisión del usuario, ya sin efecto en la puerta).
  El aserto «la 2.ª cedió» marca 2988 con las FIFO iguales: casi seguro, mal contado (revisar si se retoma).

## 4. Qué queda
- **Plan B aparcado.** La 2.ª instancia funciona y no se encarece en otro núcleo; lo que no cabe es saber qué cambió la lógica por instrumentación de
  stores. Si se retoma: otra forma de seguir lo sucio (por página, por zonas conocidas del juego, o una copia acotada) —a medir antes que nada—.
  El código de D2 y D7 queda en el árbol, apagado (`SCON4_D2`, `SCON4_BANCO_D7`), con su .vpk reproducible.
- **T9.13** (backend vitaGL, el render de la FIFO en su núcleo, O1 en el hilo de render; H3) es lo siguiente; abaratar el propio dibujo (matrices de JObj…) sigue pendiente. Hoy, en la Vita con la reverb en su hilo: 1v1
  p50 ≈ 23,2-26,4 ms frente al criterio 12 / 14,5.
