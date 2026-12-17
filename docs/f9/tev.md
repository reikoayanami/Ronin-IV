<!-- RKO (28/11/26 22:09) — T9.10a: censo del TEV, la descripción del material (gxtev) y su referencia en C -->
# F9 · El TEV: censo, descripción y referencia en C (`gxtev`, T9.10a)

Hecho el 28/11/26 en el PC (orquestador + A, B y revisor R; semáforo 10; `build/t910a/`). ADR 008, filas T9.10a-c (**T9.10 partido en tres por el
usuario**: 10a esto; 10b generadores GLSL ES/CG + banco GLES2; 10c render de frames + SSIM + logic op reescrita). **Aurora no cambia.**
Decisiones del usuario: luces y texgens en el **sombreador de vértices** (10b); **indirectas y texturas Z solo se marcan y cuentan**.

## 1. El censo (`build/t910a/orq/censo_tev.md`, B)
45 .dff, 3360 frames, 2 086 499 dibujos, **125 materiales** (claves de A; 126 con la de B, que no quita los texgens que nadie lee).
- TEV: **1-4 etapas**, destino siempre PREV; sin COMP, sin bias, sin escala; SUB sí; **alfa sin clamp en etapas intermedias en el 28 %** de los dibujos
  (la última etapa siempre con clamp). Konst K0, K1_A, K2_A y 1 (ninguna fracción 1-7). Swaps siempre la identidad.
- **Niebla EXP en perspectiva en el 69 %** de los dibujos (tiene que ser exacta); ningún dibujo con rango.
- Texgens normales y SRTG desde COLOR0 (el sombreado toon); canales: COLOR0 con 1-3 luces CLAMP+SPOT, COLOR1 especular.
- **0** indirectas, texturas Z, alfa de destino y EMBOSS. Claves por escena: 16-18 en 1v1, 20 en ver_1v1, 23 en 4p, 4-6 en menús.

## 2. `gxtev` (A)
`port/src/gfx/gxtev.{h,c}` (C99, libc + sqrtf/exp2f; 15 KB en Thumb). La cabecera es el contrato, cada regla con su fuente (YAGCD, el SDK y su C en
`port/src/os/gx`, aurora citada, Dolphin descrito): §P el píxel con la aritmética entera de GX (fórmula y redondeo, bias, escala, clamp, s11, COMP,
konst, swaps, alpha compare, niebla con z y rango, alfa de destino); §V el vértice en f32 con el orden de operaciones escrito (texgens, SRTG,
emboss, post-matriz, canales y luces).
- `gxtev_describir(GxRegFile, GxTevBanco) → GxTevDesc`: **forma** (la clave: 540 B de u8, normalizada), **valores** (los uniformes) y **marcas**
  (indirecta, textura Z, alfa de bump, rarezas; fuera de la clave). `gxtev_clave` (FNV-1a 64), `gxtev_forma_igual`, `gxtev_pixel`, `gxtev_vertice`,
  `gxtev_texto`.
- **`GxTevBanco`**: los registros TEV y las konst comparten BP 0xE0-0xE7 (bit 23); el registro solo guarda la última escritura, así que el banco lleva
  las dos mitades (propuesta de B).
- Coste (PC, mediana de 3): 210-270 ns por describir + clave; 1v1 ≈ 120 lotes, 29-31 µs/frame (Vita ≈ 1,3-1,8 ms con el ×45 de T9.2: **en 10b,
  describir solo cuando cambien los registros del TEV**).

## 3. La validación
- **Evaluador independiente de B** (`port/tests/gxtev_ref.{h,c}`, ctest `gxtev_ref`), desde los registros crudos, escrito antes de abrir gxtev.c.
- **Red** `port/tests/gxtev_red.c`: 75 113 464 píxeles y 56 557 894 vértices del corpus, **0 diferencias bit a bit**; 125 claves sin colisiones;
  misma clave ⇒ mismo resultado (10,4 M); sintético 3 semillas × 100 000 registros y 59,6 M mutaciones de una palabra: 0 (ctest `gxtev_red_sintetico`).
  La red encontró un error de A (bit de forma de entrada con filas raras) y dos de B; arreglados. Mutantes 55/55 (R: 56 vistos).
- `test_gxtev` (61 casos a mano); ASan+UBSan limpio; redes de flujo (T9.8), triángulos (T9.9a) y texturas (T9.9b) iguales.

## 4. Lo que encontró R
- **Fallo latente de `gxpaq` (T9.9a), arreglado:** la clave del lote comparaba bp[0xE0..0xE7] y no veía un cambio de konst si la última escritura
  coincidía. Parches de R: `GxTevBanco` en `GxPaqEstado`, corte `corte_banco` y la comprobación del banco en `gxpaq_red`, con pruebas que lo ven sin el
  arreglo. En el corpus no pasaba (0 lotes cambian); la red de triángulos sigue a 0.
- **Reglas sin hardware que las confirme** (medidas sobre el corpus, ninguna cambia la imagen hoy): salida `& 255` y ±1024 sin clamp (forzar clamp en
  todas las etapas da 0 diferencias en 9,46 M píxeles); konst 128/96/64/32 (= round(k·255/8)); textura apagada = 255; rango de niebla interpolado (sin uso);
  umbral 1e-10 de la normal; k normalizado en SPEC (la más dudosa; sin uso).
- El rollback (GXES) no guarda la otra mitad de 0xE0-0xE7: hoy no afecta (0 lecturas antes de escritura); para F11, un GXES v2 con el banco.

## 5. Pendientes para T9.10b-c
- Describir por lote solo cuando cambien los registros del TEV (coste en la Vita).
- **Color de vértice ausente = 0** (contrato y aurora) frente a blanco en Dolphin: 180 dibujos de sg4_modo_4p_3mc; mirarlo en el SSIM de 10c.
- `exp2f` de glibc frente a newlib: la niebla puede salir ±1 entre PC y Vita (10c/T9.13 lo tienen que admitir).
- Post-matriz en SRTG, denominador de SPEC/SPOT con k negativos, q del emboss: inertes en el corpus; anotados.
