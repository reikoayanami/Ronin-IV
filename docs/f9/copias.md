<!-- RKO (03/12/26 03:20) — T9.11: copias del EFB, escala y aspecto, presentación, ritmo y GXPeekZ en gxgl; SSIM con copias (H2) -->
# F9 · Copias del EFB, resoluciones de la Vita y presentación en `gxgl` (T9.11, H2)

Hecho la noche del 02→03/12/26 en el PC (orquestador + A, B y revisor R; semáforo 10; `build/t911/`). ADR 008, fila T9.11 — **H2: la imagen en
el PC por el camino de la Vita**. El usuario no podía contestar esa noche (permiso puntual: opción recomendada solo si es reversible y no cambia
aurora ni el criterio, apuntada como «PENDIENTE DE CONFIRMAR»; lo demás, PARADO). **Aurora no cambia** (flujo de T9.8 IGUAL).

## 1. Copias del EFB (A)
- Cada copia (BP 0x49-0x54) se hace **dibujando un cuadro con un sombreador de copia** en el FBO de su destino; nunca `glCopyTexSubImage2D`
  (decisión de T9.2). El color del EFB es una textura RGBA8; cada dirección física de destino, una textura RGBA8 + FBO del tamaño de aurora.
- Rect físico = `map_logical_copy_rect` de aurora (con el 1/12 de píxel); caja de aurora (n×n tomas, n = 1-8); **bilineal a mano en float32**
  por defecto (`--bilineal-gpu` = el de la GPU, como aurora); formato **como GX** y expandido como lo lee gxtex (R4/I4, 565, 5A3, RGBA8,
  intensidad); `copia_aurora` deja el modo de aurora como diagnóstico. Filtro vertical (BP 0x53/0x54) solo con antiparpadeo, apagado por
  defecto (como aurora; decisión del usuario de T7.17). Gamma y escala Y solo al XFB. Borrado en el rect físico.
- `gxtex` sirve la última copia a esa dirección cuando el juego la muestrea; sin copia, la RAM (como aurora).
- **Censo (120 escenas, 3 660 frames):** 7 633 copias = 3 660 al XFB (una por frame, siempre), 2 573 RGB565 640×480→320×240 con caja (la copia de
  pantalla 0x010B1D80), 1 389 R4 256×256 (sombras del suelo, 51 escenas), 11 RGB565 sin caja; **0 de Z, 0 con gamma, 0 con escala Y**; ≤ 4 vivas.
- Coste en la CPU del PC: 1-2,4 µs por frame en las copias y +3-15 µs en el bucle de GL; ≈ 31 llamadas de GL por copia; 1,5-3,9 MB de copias
  vivas. En la Vita el coste real es partir la escena de GXM por cada copia (R): se mide en T9.13.

## 2. Escala y aspecto
EFB lógico 640×480 → físico W×H (ex = W/640, ey = H/480), como aurora. **4:3** = 544×408 y 725×544; **16:9** = el aspecto de la pantalla, 960:544
(720×408 y 960×544), con las clases de dibujo de `gxestado` (como aurora con una ventana de ese aspecto, T8.27). Sesgo de LOD +log2(K) como aurora
(texturas de un nivel con filtros distintos y, parche 02 de R, mips arbitrarios). Los frames con prólogo se parten como `dffview --entero`.
MSAA: no (GLES2 no tiene FBO multimuestra en el núcleo; vitaGL lo pone en la pantalla): T9.13/T9.19.

## 3. Presentación y ritmo
`gxgl_presentar`: el XFB centrado con barras (725×544 en 960×544) o 1:1 en 16:9, filtro lineal o por punto. El ritmo solo está **simulado**
(`gxgl_render --ritmo`): con el reloj de GX (59,94) frente a 60 Hz se repite un frame cada 1001 vblanks (≈ 16,7 s). La Vita real, en T9.13.

## 4. GXPeekZ
Solo lo usa el **destello de lente** (fn_800E494C, 13 lecturas por destello): 7 de los 75 escenarios, 103 325 llamadas. Hoy el port devuelve la Z de
borrado (ningún destello se tapa). `gxgl` ya tiene la Z legible (`gxgl_peekz`, `gxgl_peekz_pedir` en un punto del frame). Hallazgo: al final del
frame la Z no sirve (el juego la reinicia antes del HUD): hay que leerla en su punto de la FIFO, un frame tarde (como el camino asíncrono de aurora).

## 5. El juicio (B) y la revisión (R)
- Referencias de aurora **con copias, sin quitar dibujos**: 934 frames × 6 resoluciones (640×480; 960×544, 720×408, 853×480 en 16:9; 725×544,
  544×408 en 4:3) = 5 604 capturas (`dffview --oculta`, opción nueva `--aspecto W:H`; sin ella dffview no cambia).
- **H2: ningún frame bajo el criterio en ninguna resolución.** Personajes ≥ 0,98 en todos (mín. 0,9913 a 960×544); escenario ≥ 0,96 en 934/934
  (mín. 0,9811 a 853×480). Los píxeles que leen una copia: SSIM media 0,995-0,998. gxgl de 10c (sin copias) pasaba el escenario en 718/934.
- **Oráculo independiente de las copias** (`port/tests/gxcopia_ref.{h,c}`, `gxcopia_red.c`): bit a bit con gxgl a escala 1 y 2 (corpus y
  sintético); a escala no entera, ≤ 2·10⁻⁵ de los texeles a 1 nivel de 8 bits por el ulp de la coordenada (fma/rcp de la GPU; R lo explicó y
  acotó con el parche 01). Cazó tres fallos de A: **sampler2D lowp** (fp16, k−1 en el 42 % de los texeles), IA4 en modo aurora y el filtro en
  copias 1:1. 10 mutantes, todos vistos.
- R: las copias coinciden con aurora y GX en todo; parche 02 (log2(K) también en mips arbitrarios, 0 en el corpus). Queda baja: una columna
  de escena de más en los frames de MENÚ a 853×480 y 720×408 (dentro del criterio); un literal de 5 888 caracteres en gxgl.c (C99 garantiza 4 095)
  y un `getenv` en código que irá a la Vita.

## 6. Decisiones del usuario (03/12/26) <!-- RKO (03/12/26 07:12) -->
Tomadas de noche como provisionales; el 03/12/26 el usuario decide: (1) **544×408 contra la referencia exacta** y 720×408 contra la captura de
aurora (no hay exacta); (2) **ritmo anclado al vblank, confirmado**; (3) **GXPeekZ real sigue PARADO** (no se enciende). Lo que se planteó:
- **Referencias a K < 1:** a 720×408 se juzga contra la *captura* de aurora (su EFB reducido y ampliado por punto) por el mismo camino en gxgl
  (`--captura-aurora`): prueba más débil. A 544×408 R encontró una referencia **exacta** sin tocar aurora (`dffview --escala 0.85 --reduccion punto`
  + `build/t911/r/inv_punto.py`): gxgl pasa igual (personajes 489/489, mín. 0,9947; escenario 934/934, mín. 0,9910). Recomendado: adoptarla.
- **Ritmo:** anclar el juego al vblank de la Vita (un frame por vblank). R: si la Vita refresca a ≈ 59,94 Hz, da lo mismo que el reloj de GX (medir en T9.13).
- **PARADO: GXPeekZ real en el port** (oclusión de los destellos, `SCON4_PEEKZ`, en el PC y la Vita a la vez): cambia la imagen y lo que va a aurora.

## 7. Pendientes para T9.12-T9.13
Copias en U8/U5U6U5 en la Vita; el coste de partir la escena de GXM; quitar la copia al XFB cuando no hay filtro ni gamma; salida (o + 0,25)/255
para que valga si GXM trunca o redondea; n y lineal en la clave del programa de copia; la lectura de la CPU de los destinos de copia (sin contar);
el fundido cruzado entre rondas (ninguna .dff lo tiene); el vblank real; la columna de más del 16:9 en los menús.
