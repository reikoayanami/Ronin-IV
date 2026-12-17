<!-- RKO (02/12/26 21:36) — T9.10b: los generadores de sombreadores (gxsomb) y el banco GLES2 -->
# F9 · Los sombreadores del TEV: `gxsomb` y el banco GLES2 (T9.10b)

Hecho el 02/12/26 en el PC (orquestador + A, B y revisor R; semáforo 10; `build/t910b/`). ADR 008, fila T9.10b (T9.10 partido en tres por el
usuario: 10a descripción, `docs/f9/tev.md`; **10b esto**; 10c render de frames + SSIM + logic op). **Aurora no cambia.**
Decisiones del usuario: luces y texgens en el **sombreador de vértices**; indirectas y texturas Z solo marcadas; **paleta de la Vita (02/12/26):
64 matrices, medir en T9.13 si cabe, y dos tamaños de paleta (8 y 64) como bit de la clave** (31 o búfer de uniformes si no cabe).

## 1. `gxsomb` (A)
`port/src/gfx/gxsomb.{h,c}` (C99, solo libc; 27,5 KB en Thumb): desde la **forma** de `GxTevDesc` genera 4 textos — vértice y fragmento en
**GLSL ES 1.00** (`#version 100`, lo de GLES2) y en **CG de vitaGL** (el dialecto de T9.2). Misma forma ⇒ mismo texto.
- **Fragmento:** el TEV de §P en **aritmética entera emulada con floats exactos** (`& 255` = x − 256·floor(x/256), `>> n` = floor(x·2⁻ⁿ), clamps con
  min/max sobre enteros), swaps, ksel/konst, s11, alfa sin clamp intermedio, alpha compare con `discard`, niebla §P9, alfa de destino. Las entradas
  salen de **funciones de entrada** (`gx_tex<s>`, `gx_ras<c>`, `gx_z`, `gx_x`): un **prólogo de producción** (muestreo, varyings, `gl_FragCoord`) y
  uno de **banco** (textura de datos). El cuerpo `gx_tev` es **el mismo texto** en los dos (`gxsomb_cuerpo` lo comprueba).
- **Vértice:** §V entero (posición y normal de vista, texgens 2×4/3×4/SRTG, post-matriz, canales con luces, atenuación, especular) con la paleta
  de matrices de `gxpaq` por valor (índices por vértice como atributos).
- **Uniformes:** `u_f[14]` en el fragmento (registros, konst, alpha compare, niebla) y `u_v[nv]` + paleta en el vértice, con disposición fija
  (`gxsomb_unif_frag`, `gxsomb_unif_vert`, `gxsomb_paleta`, `gxsomb_disposicion`). El CG es el mismo texto con su sintaxis (`float4`, `tex2D`…).
- **`GxTevMemo`** (añadida a `gxtev`): describir solo si cambian los registros que lee `gxtev_describir` (incluido el banco 0xE0-0xE7; 8 entradas).
  Igual a describir siempre en los 2 086 499 dibujos; describe en el 28 % de los lotes, pero el frame solo baja 5-15 % (manda leer los registros en
  frío): para ahorrar de verdad, gxpaq tendría que marcar por lote si cambió algo del TEV.
- Coste: 47 µs por clave (los 4 textos); fragmento GLSL 2,0-3,8 KB de 1 a 4 etapas; ≈ 35 ALU por etapa + ≈ 20 de la niebla EXP (vía SPIR-V,
  aproximado). glslangValidator: 2600 textos sin errores (el CG, como HLSL). Claves por escena: vscom 17, ver_1v1 20, 4p 23
  (`build/t910b/orq/claves_por_escena.tsv`, base del precalentado).

## 2. El banco GLES2 (B, sin leer gxsomb.c hasta entregar)
`port/tests/gxsomb_banco.c`: **EGL sin superficie** (Mesa da ES 3.2; los sombreadores ES 1.00 corren igual), en **radeonsi y llvmpipe**. Píxel: una
fila del FBO RGBA8 por dibujo (32 casos: 16 al azar + bordes de 0/255, z, den de la niebla, x) + 2 bancos s11/konst mutados, 3 pasadas (rgba;
descarte + alfa de destino; `discard` real sobre un centinela). Vértice: **transform feedback** con los vértices reales (≤ 64 por dibujo).
- **Píxel: 162 746 922 por GPU, 0 diferencias** en las dos. Niebla ±1 (la única excepción admitida, con la mezcla de §P9 y q a ±1, tope 1e-5):
  5 casos en llvmpipe (vscom, EXP en perspectiva junto al plano lejano), 0 en radeonsi en el corpus (R vio 1 en el sintético).
- **Vértice: 45 215 764, dentro del criterio.** llvmpipe: posición, normal y texcoords bit a bit; colores 1 ULP en 4,1 M floats (b·(1/255)), 0 en
  8 bits. radeonsi fusiona fma (21 %) y aproxima división y raíz: colores en 8 bits Δ1 en 122 de 161 M (ninguno Δ > 1), texcoords ≤ 0,000977 texel
  (< 1/256), posición ≤ 0,00063 px.
- Sintético 2 × 1500 formas por GPU: 0. 125 claves compiladas; textos distintos: 33 de vértice y 120 de fragmento. Mutantes 68/69 (el que falta
  está en el prólogo de producción, que el banco no ejecuta). ctest `gxsomb_banco` (llvmpipe, opcional, 77 sin EGL).

## 3. Lo que encontró R
- **Arreglado:** el banco no enlazaba juntos el vértice y el fragmento de producción (un desajuste de varyings no se habría visto); parche 01.
- Revisado regla a regla frente a §P/§V: sin errores de exactitud; el CG deshecho palabra a palabra = el GLSL (800 pares); literales exactos en
  f32; la memo cubre todo lo que lee describir.
- **Riesgos de la Vita (T9.13):** compilar con `fastmath`/`fastprecision`/`fastint` apagados y sin `SHARK_OPT_UNSAFE` (si el fragmento va en half,
  el TEV se rompe); ver si GXM redondea o trunca la salida a 8 bits (si trunca: sacar (s + 0,25)/255); probar en CG la paleta indexada por atributo,
  WPOS y las globales `static`; niebla con a = 0 y den = 0.

## 4. Pendientes para T9.10c-T9.13
- El prólogo de producción (muestreo con st/q, cuantización e interpolación de los colores, z desde `gl_FragCoord`, x con escala, blend/PE) se
  prueba en T9.10c con el SSIM frente a aurora.
- Dos tamaños de paleta (8 y 64) como bit de la clave (decisión del usuario); medir en el aparato si caben 226 vec4 (máximo real 215).
- El banco necesita ES 3 para el transform feedback (los sombreadores siguen siendo ES 1.00).
