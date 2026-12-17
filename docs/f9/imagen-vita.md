<!-- RKO (06/12/26 16:30) — T9.13c (orq): H3, la imagen en la Vita con copias del EFB/XFB y la presentación a 960×544 (ss=2 como opción) -->
# F9 · La imagen en la Vita: copias, XFB y presentación (T9.13c, **H3**)

Hecho el 06/12/26 con el usuario y su **PSTV** (<IP de la LAN> por WiFi). Orquestador + A (ss como opción, copias y presentación en la Vita,
contrato (1) y rc −100), B (emulación en el PC, oráculo, juicio) y revisor R; semáforo 10; `build/t913c/`. Informes: `build/t913c/orq/informe_{a,b,r}.md`.
Tope 5 h ampliado por el usuario a las 17:30. Datos del juego: nunca al repo.

**Decisiones del usuario (06/12/26):** (1) **ss=2 como opción** (`cfg.ss` = 1 por defecto o 2; el defecto definitivo, en T9.19); (2) muestra de 20
escenas pequeñas en lugar de las 47 (las otras 27, para una tanda corta); (3) al cierre, todas las recomendadas: COLOR **con la base del PC** en el
frame del fundido; los píxeles que leen una copia (C) **aparte, sin umbral** (pendiente); **parche 01 de R** aplicado; **ss=3/4 rechazados** en la
Vita (como en el PC); los 2-3 frames de `sg4_modo_1p_score` (raster de personajes diminutos) = «no pasa estricto, con causa», no bloquean H3.

## 1. Resultado: H3 pasa (con las decisiones del usuario)
Puerta en la PSTV con `ss=2 copias=1 hilos=3` (`build/t913c/b/juicio/puerta_final/resumen.txt`): 28 escenas (3 + muestra de 20 + 5 grandes; 8 en la presentación).

| parte | personajes | escenario | COLOR máx | veredicto |
|---|---|---|---|---|
| (i) EFB sin copias | 140/140, mín 0,9861 | 140/140, mín 0,9819 | 1,49 | pasa |
| (ii) EFB con copias, frente a aurora con copias | 139/140, mín 0,9795 | 140/140, mín 0,9763 | 2,04 (base del PC: 0,37) | pasa con causa |
| (iii) presentación 960×544 (16:9) | 54/54, mín 0,9807 | 54/54, mín 0,9802 | 1,44 | pasa |
| (iii) presentación 725×544 (4:3, barras) | 52/54, mín 0,9692 | 54/54, mín 0,9806 | 1,56 | pasa con causa |
| (iv) compilaciones en los frames / subidas fallidas / rc ≠ 0 | 0 / 0 / 0 (1015 programas de la caché) | | | pasa |
| (v) tandas largas (vscom 6 vueltas, dinl_vscom 3, con y sin carga) | 5/5, sin fuga de VRAM ni montón, 0 cortes | | | pasa |

Los píxeles C (los que leen una copia), aparte: 109 frames, mín 0,9368, 28 < 0,96 (panoramica_vscom y v2combate: §3). Entrega 6 (el árbol final, con el
parche 01 y ss=3/4 rechazados): la línea de control da los 10 .efb **byte a byte** iguales a la puerta.

## 2. Lo hecho
- **ss como opción** (`GXGL_SS`, siempre en la Vita; en el PC con la macro o `GXGL_SS=K`): gxgl escala por dentro (FBO ×K, `u_proy`, LOD) y
  `gxgl_leer` devuelve ya el tamaño sin ss (la muestra (K/2, K/2)). Control: la L1 de la entrega 2 = 2b byte a byte. ss=3/4: el control de memoria
  de A (montón + FBO de prueba) daba por buena K = 4 y el frame salía negro (el FBO de prueba se libera en diferido) → **rechazados** (aviso y ss=1).
- **Los 3 latentes de R de 2a2**: (a) ½ píxel en «y» al bajar de K× a 1× (se lee la muestra, sin blit); (b) **las copias se hacen a 1×** (destino del
  tamaño de GX, LOD corregido, borrado al rect ×K; 72/72 tamaños iguales a ss=1); (c) ss=3/4 (arriba).
- **El ancho impar en vitaGL**: vitaGL parte por la mitad EN ENTERO el ancho del viewport → con w impar pinta w − 1 columnas escaladas. Afectaba al XFB
  de 725, a la copia de pantalla de 363, al cuadro de la presentación y, con ss=1, al EFB de 725 (una cuña del suelo oscura). Arreglo (solo `__vita__`):
  viewport de ancho par y geometría encogida w/(w+1) (R: exacto en bordes, copias y borrado; el scissor de GX recorta la columna de más).
- **Sombreadores de copia y presentación en la preparación**: `gxgl_vita_preparar_copias` antes de los frames (4 programas; de la caché en 36 ms);
  0 compilaciones en los frames.
- **Contrato (1) de gxcola**: `gxcola_reserva` (barrera de reserva en los frames sin dibujo; parche 01 de R: si el trabajador ya acabó, no pierde su rc).
  El juego aún no la llama (gancho del mando: T9.16+).
- **rc −100 tratado**: foto del GxEstado, se suelta la caché de DL y se repite el frame; si vuelve a fallar («perdido») se pinta lo descrito y el estado
  avanza por la FIFO entera. Contado (mem_cortes/recuperados/perdidos) y trazado; `g->error` ya no se queda puesto (F1 de B, arreglado).
- **Varias vueltas sobre el mismo GxGl** (`doble=1`): `gxgl_copias_olvidar` marca las copias y `hacer_copia` reutiliza la del mismo tamaño. Borrarlas
  tumbaba la app (vitaGL libera en diferido → `gpu_alloc` NULL en la copia siguiente; volcado de la entrega 3).

## 3. Cifras y hallazgos
- **Coste de las copias** (vscom, ss=2, 3 vueltas, p50 de 40 frames): periodo **186 → 247 ms** (+61); GPU (glFinish) 173 → 234; CPU de las copias
  +1 ms. **≈ 15 ms por copia**: cada una parte la escena de GXM (guarda y recarga el EFB interno de 1280×1056 con su Z). Lo grave es la base: 186 ms sin
  copias con ss=2 (T9.19; medir también con ss=1).
- **La C del suelo** (panoramica_vscom, v2combate): las copias son fieles a su EFB (XFB = EFB byte a byte; sombras R4 = PC salvo 2-4 texeles); lo que difiere
  es el EFB (GXM frente a Mesa: 51 % de píxeles a ±1), y el suelo pinta la copia de pantalla del frame anterior → la diferencia se **realimenta** y crece
  frame a frame (0,97 → 0,94 en 19 frames). No es el sombreador de copia.
- **El arnés y los mutantes** (R): 8 de 9 mutantes caen; pasa «C con bilineal de ½ px» (por eso la C sin umbral es un pendiente). La presentación no
  distingue XFB de EFB (la copia al XFB es la identidad en todo el corpus: gamma y escala Y del XFB sin medir).

## 4. Incidentes
- La sonda de la entrega 1 caducó sin lecturas: faltaba `tri.json` (la pulsación de △) en `build/t913c/orq/` (fallo del orquestador).
- La entrega 3 (la puerta) cayó en la línea 1 al pasar a la vuelta 1 de `doble=1` (§2); se rehízo como 3b.
- A las 15:46 el agente de vita-agent-use dejó de responder (la PSTV no estaba colgada; la app había acabado); el usuario la reinició y las líneas 33-34
  estaban bien. `medir2.sh`: con `SIN_INSTALAR=1` no reinstala el vpk entre líneas (≈ 40 s menos por línea).

## 5. El PC no cambia
`gxgl.c` del PC = HEAD (md5 8a50b6bc…) en sus dos variantes (A y R, objcmp propio); solo cambia `gxcola.o` (contrato (1): el juego del PC no lo enlaza).
Cierre (`build/t913c/orq/cierre.out`, CIERRE_VEN=1 por ser hito): lockstep 75 IGUAL en sin0/sin/nulo/ven y en diferido, vídeos iguales, check.sh OK,
builds de la Vita (vita, -o2, -o3a), redes de texturas y triángulos con 0 líneas malas, red de flujo IGUAL (31 880 líneas), gxtev y banco de sombreadores
(llvmpipe y radeonsi) con los mismos totales que 2b, oráculo de estado de gxgl igual que 2b, copias (200 000 al azar, 0 diferencias), envoltorios LIMPIO frente a 2b
(0 ABS nuevos) y los oráculos de gxcola/gxpaq IGUAL. Tras el parche 01 de R: ctest 135/135 y 158/158; objeto de gxgl.c del PC = HEAD.

## 6. Pendientes (T9.16-T9.19)
- **Coste**: 186 ms/frame con ss=2 sin copias y ≈ 15 ms por copia; **los relojes** (el banco solo pide CPU 444; ¿GPU a 111 MHz?) → T9.19 primero.
- La C sin umbral (pasa un mutante de ½ px); el raster de personajes diminutos; la realimentación del suelo.
- F2 (dos frames seguidos sin montón: 5 escenas no vuelven a la pasada limpia; falta la memo de gxtex/arenas de gxpaq en la foto).
- Alto impar en vitaGL (probablemente igual que el ancho) y `gxgl_peekz` (viewport n×1) sin probar en la Vita; la autoprueba de orientación del banco
  dice MAL con ss=2 (no afecta a las lecturas).
- La preparación de copias en el pase S de B (`banco_somb.c`, `ss_prep`) no se corrió en la PSTV (la hizo `banco_gl`): T9.17.
- 27 escenas pequeñas y las líneas de ss=1 sin correr (tanda corta, PSTV).
