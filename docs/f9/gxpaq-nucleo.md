<!-- RKO (04/12/26 16:27) — T9.13b-1: gxpaq en su propio núcleo con un frame de cola (barrera c1), arena estable, decodificador propio y una sola pasada con gxtex -->
# F9 · gxpaq en su núcleo (T9.13b-1)

Hecho el 04/12/26 con la **PSTV** (banco principal), orquestador + A (coste de gxpaq), B (la cola en otro núcleo) y revisor R (semáforo 10;
`build/t913b/`). **13b partido por el usuario (04/12/26 13:30): 13b-1 = gxpaq (este), 13b-2 = backend vitaGL/sceGxm.** Informes:
`build/t913b/orq/informe_{a,b,r}.md`; cifras crudas en `build/t913b/orq/pstv*/` (datos del juego: nunca al repo).

## 1. Puerta y resultado
**Puerta (usuario):** gxpaq en su núcleo, CON carga en el bus (memcpy continuo en otro núcleo), **p99 ≤ 16,7 ms** en vscom y ver_1v1. **No se alcanza.**
| PSTV, con carga, ms p50 / p95 / p99 | al empezar 13b-1 | final (árbol cerrado, 8 vueltas = 420 muestras) |
|---|---|---|
| vscom, hilo del trabajador (gxpaq + gxtex) | **70,5 / 74,7 / 75,9** (dos pasadas) | **32,1 / 33,9 / 34,9** (máx 46,4: frame 0 de la vuelta) |
| ver_1v1, ídem | 63,4 / 83,2 / 85,9 | **30,5 / 37,7 / 42,5** |
| vscom / ver_1v1, solo gxpaq en un hilo (referencia de 13a) | 33,0 / 28,4 p50 · 44,2 / 47,0 p99 | 28,8 / 26,6 p50 · 32,4 / 38,0 p99 |
Sin carga (serie): vscom 17,5 / 19,5, ver_1v1 14,8 / 21,8 (p50 / p99). Fases con carga (p50): validar 7,2 / 6,6 · repetir 6,5 / 10,0 (p99 9,2 / 18,1)
· frescos 5,1 / 1,9 · abrir lotes 1,5 / 1,9 · resto ≈ 8-6. **Decisión del usuario (04/12/26 16:15): cerrar 13b-1 con esto y pasar a 13b-2**; la
puerta se reevalúa con el render real (el tráfico verdadero del juego, no el memcpy continuo, y lo que pueda ir a la GPU).

## 2. Lo que cambia (salida idéntica)
- **La segunda pasada de gxtex** (B, encontrado al medir la cola): gxtex necesitaba otra decodificación de la FIFO (`gxestado_frame`, con el gxdec
  CON hash) que el pase G **dejaba fuera de us_tex** desde T9.9b: ≈ 35 ms con carga en vscom. Ahora gxtex va **dentro de la pasada de gxpaq** (gancho
  `cb_dibujo` al final de `GxPaqConfig`; a cero, todo como antes): −33,6 ms. Corrección publicada en `coste-gx-aparato.md` y en la ADR.
- **Arena estable** (A): cada lote se escribe en la zona de su clave del frame anterior (si no la tiene, un hueco o el final; si crece, se muda);
  el «ya está» por tramo y por dibujo (también en la vía lenta, hasta 8 veces por DL y frame). p99 de gxpaq con carga 44,2 → 33,5.
- **Recorrido propio de la FIFO** (A): NOP/CP/XF/BP y los CALL_DL con acierto, sin GxCmd ni gxdec ni visitante; lo raro, por gxdec una orden. ≈ −3 ms.
- **Barrido de la validación** al empezar el frame, en orden de dirección (exacta): −0,2 ms (la PSTV con carga está limitada por el ancho de banda).
- **gxcola** (B, `port/src/gfx/gxcola.{c,h}`): un frame de cola, productor/trabajador con dos contadores seq_cst (Dekker, como aux_hilo), el
  trabajador con el FPSCR del productor; **sincronía c1 (decisión del usuario)**: el juego junta al SALIR del dibujo N+1, antes de su lógica.
  Estudio de M1 (54 549 frames, 5 escenarios): de C(N) a la salida de D(N+1) no cambia ni un byte de lo leído; en la lógica de N+1 cambian 23
  frames (texturas/TLUT en cambios de escena). **Modo «comprobar»** (`gxlee.{c,h}`): foto de lo leído en meter y comparación en la barrera.
- **Validación de texturas en otro núcleo** (≈ −4 ms): el usuario decidió esperar (sin hacer).

## 3. Pruebas
Redes de triángulos y texturas «líneas malas: 0»; `gxpaq_medir --comprobar` IGUAL; oráculos nuevos: `gxcola_oraculo` (cola = serie, frame a frame;
mutantes «pisar»/«escribir»/«gancho» vistos), `gxpaq_dec_propio` (propio = viejo en 5 modos), `gxpaq_gancho_tex`; R los pasó sobre las 45 .dff
de la red (225 + 45 + 45 IGUAL); TSan limpio (y ve un mutante con atómicas relajadas); ctest `gxcola` y `gxlee`. Parches de R aplicados: 01 gxlee
ve los índices 0xFF/0xFFFF, 02 gxlee ve los mapas indirectos que gxtex convierte (huecos del modo «comprobar», con demo). Cierre completo:
`build/t913b/orq/cierre.out`.

## 4. Contratos para 13b-2 (en `gxcola.h`)
Barrera de reserva en los frames sin dibujo (arranque); «liberado por el render» antes de meter el N+1 (el render lee arenas y caché de texturas
que el trabajador reescribe); FIFO con doble búfer; la expansión de O1 diferido NO en otro hilo (`gx_fifo`, `gos_fp_ni` globales); vídeos en serie;
las arenas solo de gxpaq (el «ya está»).

## 5. Para llegar a la puerta (estimaciones; las decide el usuario)
A: apurando en un núcleo (validar en bloques de 256 B, memo de gxdec_vtx, tocar_xf rápido, coste fijo por tramo) ≈ 26-29 / 31-36 ms p99 con carga.
Para 16,7 harían falta dos de: otro núcleo para las validaciones (A ≈ −11; R: optimista, es ancho de banda y el núcleo es el del render), validación
no exacta (≈ −5-7), menos carga que el memcpy continuo (el peor caso), trabajo por vértice en la GPU (13b-2). R: la red no ejercita las guardas
de la arena (falta una prueba sintética); el barrido se realimenta tras un cambio de escena (rendimiento, no salida); fallo de 13a solo sin memoria
(dl_plan a medias); medir la puerta con más vueltas (hecho: 8).

## 6. Incidencias
Reglas: B y R lanzaron una compilación con `cd … && … &`; A dejó un `pgrep` inofensivo en un bucle de espera; B escribió dos horas a mano
(corregidas). Nada fuera del repo, sin Vita/PSTV, sin commits ni rm.
