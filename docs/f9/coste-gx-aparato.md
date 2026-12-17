<!-- RKO (04/12/26 11:27) — T9.13a: gxpaq y gxtex medidos en el aparato (PSTV) y abaratados con la salida idéntica; plan de 13b -->
<!-- RKO (04/12/26 16:21) — T9.13b-1 (orq): CORRECCIÓN de las cifras de gxtex (aviso abajo); lo de 13b-1 en docs/f9/gxpaq-nucleo.md -->
# F9 · gxpaq y gxtex en el aparato: medidos y abaratados (T9.13a)

> **Corrección (T9.13b-1, 04/12/26; encontrada por B y confirmada por el revisor R).** Hasta T9.13a el pase G dejaba FUERA de `us_tex` la pasada
> de `gxestado_frame` que alimenta a gxtex (otra decodificación de la FIFO, con el gxdec CON hash): en la PSTV ≈ **35,4 ms en vscom y 29,3 en
> ver_1v1 con carga** (sin carga ≈ 24, estimado). Las cifras de gxtex de abajo (8,9 → 2,5 / 3,0; 5,0 / 5,6 con carga) son solo lo de DENTRO de
> gxtex, y el total «gxpaq + gxtex» de 13a era ≈ 47 ms en vscom sin carga, no 23,5. En T9.13b-1 esa pasada desaparece (gxtex va dentro de la de
> gxpaq: ≈ +1 ms): ver `docs/f9/gxpaq-nucleo.md`.

Hecho el 04/12/26 con el usuario y su **PSTV** (HENkaku Ensō 3.65, 444 MHz, Ethernet <IP de la LAN>; banco principal de T9.13 por decisión del usuario),
orquestador + A (gxpaq), B (gxtex) y revisor R (semáforo 10; `build/t913a/`). T9.13 partido en tres por el usuario (13a / 13b / 13c).
Resultados crudos en `build/t913a/orq/pstv*/` (datos del juego: nunca al repo). Informes: `build/t913a/orq/informe_{a,b,r}.md`.

## 0. La PSTV como banco (calibración)
Mismo lote que la Vita en T9.12b-3 (banco o3t de cb01b01): la PSTV mide **0,4-0,5 ms por frame más** que la Vita en todo, de forma constante
(sg4_vscom aux=0/1 28,38 / 26,91 frente a 27,84 / 26,40; ver_1v1 24,98 / 23,62 frente a 24,62 / 23,17); la reverb en su hilo ahorra lo mismo (1,47
ms); lockstep LS con columnas 1-6 iguales y las 7 de siempre en la 7; autopruebas de hilos (4.º núcleo visto) y MHZ bien; 54 MiB libres.

## 1. La medida que cambió el plan (pase G, .dff con CALL_DL de `build/t99a/b/dffdl`)
gxpaq (`us_paq`) **41,7 ms p50 en vscom y 34,8 en ver_1v1** (≈ 60× el PC; T9.9a estimaba ≈ 29 con 45×), gxtex 8,9 / 9,8; con tráfico de memoria
en otro núcleo, +50 %. El núcleo del render tiene ≈ 14 ms para todo. **Decisión del usuario (04/12/26 09:29): 13a = abaratar gxpaq y gxtex en el
aparato primero, con la salida idéntica** (objetivo gxpaq + gxtex ≤ 8 ms); el backend vitaGL pasa a 13b.

## 2. Resultado (PSTV, cachés calientes, ms por frame p50 (p99))
| | al empezar | final |
|---|---|---|
| gxpaq vscom (con el hash de gxdec / sin él) | 41,7 / 36,6 | 27,3 / **21,0 (26,8)** |
| gxpaq ver_1v1 sin hash | 31,7 | **17,5 (28,5)** |
| gxtex vscom / ver_1v1 | 8,9 / 9,8 | **2,5 (3,1) / 3,0 (3,7)** |
| **gxpaq sin hash + gxtex, vscom / ver_1v1** | 45,5 / 41,5 | **23,5 / 20,5** (sin la pasada de gxestado_frame de gxtex: ver la corrección arriba) |
Con carga en el bus (memcpy en otro núcleo): gxtex 5,0 / 5,6; gxpaq ×1,45. **El objetivo (≤ 8, aceptable ≤ 10) no se alcanza.** El hash de gxdec
(≈ 6 ms) no hace falta en la Vita (salvo en lockstep): no es ahorro de este tramo, ya estaba decidido en T9.2.

## 3. gxtex (B)
- Causa: el hash de las versiones (`gxestado_hash`, multiplicaciones de 64 bits) era ≈ 80 %: en el A9 va a **80 MB/s**; leer con NEON, a ≈ 900.
- Hecho: memo de versiones por id; validación en lote al empezar el frame (`gxtex_cache_validar`); `gxtex_suma` (16 carriles, xorshift + polinomio,
  NEON, pld cada 32 B a 256) y `gxtex_iguales` (comparación exacta NEON, la usa también gxpaq); atajo de ids exacto. Modos (`ver_modo`): 0 suma en
  lote, 1 hash (T9.9b), 2 memcmp, 3 ablación, 4 memo en lote exacta, 5 suma en el dibujo, 6 memo en el dibujo exacta.
- **Decisiones del usuario (04/12/26):** en la Vita, por defecto la **suma NEON** (modo 0; clase hash); **fuera de la Vita, la exacta en el dibujo**
  (modo 6, `GXTEX_VER_DEF`). Clase de la suma (gxtex.h; R la comprobó, también por fuerza bruta): detecta siempre el cambio de una palabra de un carril,
  cualquier cambio dentro de un bloque de 64 B y los pares de cambios del mismo bit a < 1 MiB; lo demás ≈ 2^-32 por carril tocado; es lineal (un
  cambio construido a propósito puede cancelarse). La versión ya era un hash de 32 bits: la clase práctica pasa de ≈ 2^-32 a ≈ 2^-31.
- Lo que queda: leer los bytes una vez por frame (≈ 2 ms en el frame; 0,73 aislado) y 0,6 ms por id (0,18 son el reloj de la medida).

## 4. gxpaq (A)
- Desglose en el aparato (fases y ablaciones en el pase G): el hash de gxdec 6 ms; con TODO lo propio de gxpaq apagado quedaban 17,7 ms frente a 4,4
  de la cota de decodificar: **≈ 13 ms de coste fijo por dibujo** (2580 dibujos) en la vía de los aciertos.
- Hecho (salida idéntica): validar la caché de DL **por bloques de 512 B contra copia** (con `gxtex_iguales`, sello monótono: exacta; A→B→A invalida);
  **aciertos en bloque** (plan por DL: tramos con una decisión de lote, una copia y un rebasar; `gxestado_dibujos` una vez por DL; «parcial» y 16:9 por
  la vía de siempre); **«la salida ya está ahí»** (no se recopia lo que el frame anterior dejó en la misma posición de la arena); `tocar_xf` por tramos;
  en gxdec.c, el memset por orden sin idx_min/idx_max y `xf_escribir` directo (us_cache 4,4 → 3,6). **Tope y liberación de las copias** (decisión del
  usuario: la validación se queda EXACTA): cuenta por bloque, poda con histéresis y compactación. PC: 741 → 389 µs (vscom). Memoria de la caché ×2.
- Final, vscom con fases: validar 3,5 (434 KB comparados contra copia = 869 KB leídos: memoria, no llamadas) · repetir 6,0 (p95 10: frames en que la
  arena se corre) · frescos 3,8 · fuera de fases ≈ 7,7 (gxdec ≈ 3,6 + visitante por orden ≈ 4).
- Parches de R aplicados: 01 `gxestado_orden_fin` tras cada dibujo del tramo parcial (leve; ninguna red lo ejercitaba); 02 contratos en gxpaq.h.

## 5. Pruebas
Red de triángulos y de texturas «líneas malas: 0» (con los modos nuevos), `gxpaq_medir --comprobar` IGUAL (también con tope 512 KB), oráculo de
estado de gxgl (120 .dff) 0 diferencias, red de flujo de T9.8 IGUAL, regresión corta 6/6 (gxdec cambió), ctest 133/133, autoprueba NEON en el
aparato 27036 pruebas / 0 fallos; mutantes: B 8/8, A 12/14 (2 explicados) + 4/4 del tope. Cierre completo: `build/t913a/orq/cierre.out`.

## 6. Para 13b (decisión del usuario, 04/12/26)
Con todo lo que se puede abaratar, gxpaq quedaría en ≈ 10-12 ms (A) / hasta ≈ 17 (R: las mallas en la GPU no quitan el coste por tramo y dibujo, y
los arrays de GX son big-endian e indexados por atributo, que sceGxm no tiene); con el bus cargado ×1,45. **No cabe en el núcleo del render.**
**Decisión: gxpaq en su propio núcleo con un frame de cola + decodificador propio (fundir gxdec y visitante) + posiciones estables en la arena
(el p99), y medir SIEMPRE con carga.** Tres núcleos: juego, gxpaq, render (el hilo aux de MusyX, «cualquiera»).
Contratos para 13b: RAM quieta de `gxpaq_frame`/`gxtex_cache_validar` al último `gxtex_mapa` (M1); las arenas de gxpaq son solo suyas (nada de doble
búfer de la GPU sobre ellas: rompe el «ya está»); el lote de gxtex solo acierta con la RAM en la misma dirección cada frame.

## 7. Incidencias
- Reglas: A y B lanzaron compilaciones con `cd X && … &` (prohibido); A dejó `(fichero local)` (1 línea de error), fuera del repo:
  se lo dijo el orquestador al usuario. Cabeceras RKO con la hora a mano (B, corregidas); B tocó gxgl.c con python en vez de Edit (1 línea).
- La build `vita` con `--target all` falla en `test_gos_host.c` (timespec_get/TIME_UTC): de antes; el banco se compila con su objetivo.
