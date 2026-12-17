<!-- RKO (03/12/26 01:20) — T9.10c: el render GLES2 de frames enteros (gxgl), SSIM frente a aurora y la logic op reescrita -->
# F9 · El render GLES2 de frames enteros: `gxgl` (T9.10c)

Hecho el 02-03/12/26 en el PC (orquestador + A, B y revisor R; semáforo 10; `build/t910c/`). ADR 008, fila T9.10c (T9.10 en tres por el usuario:
10a `docs/f9/tev.md`, 10b `docs/f9/sombreadores.md`, **10c esto**). Las copias del EFB a textura quedan para T9.11.

Decisiones del usuario:
- **Logic op (opción b):** tabla nueva derivada de la semántica de GX, sin Dolphin, **una sola** para aurora, PC y Vita (`gxestado_logicop_aprox`).
  Desempate de B (exacta en las 4 esquinas > más pares exactos > menor error medio) **en gxgl y en aurora**.
- **Criterio de personajes:** el ORIGINAL de la ADR (≥ 0,98 sin filtro, 4p incluido). «Sin motas» queda solo como diagnóstico, con tope del 0,2 %.

## 1. `gxgl` (A)
- `port/src/gfx/gxgl_estado.c` (puro, en `scon4_gx`): `gxgl_traducir(r, ancho, alto, GxGlEstado*)` pasa los registros de GX a GLES2: mezcla
  (factores y ecuación «Separate»), máscaras, Z (compare && update; `glDepthRangef((oz−sz)/M, oz/M)` con M = 2²⁴−1), cull con
  **`glFrontFace(GL_CW)`** (la imagen no se da la vuelta: la línea 0 del EFB queda arriba), scissor siempre + BP 0x59, viewport de GX dentro de
  `u_proy` (z' = 2·zc + w) y el **centro de píxel de la GC: 7/12** (`GXGL_CENTRO_PX = 1/12`, como `kPixelCenterOffset` de aurora desde T7.16).
- `port/src/gfx/gxgl.c` (GL; hoy solo en la herramienta): sobre gxpaq + gxtex + gxsomb (prólogo de producción) + gxestado; FBO RGBA8 + Z24.
  API: `gxgl_iniciar`, `gxgl_frame`, `gxgl_quitar`, `gxgl_leer` (en orden del EFB), `gxgl_dibujos`, `gxgl_claves`, `GxGlStats`.
- Prólogo de producción (gxsomb): la z sale de un varying (`v_zw` + `u_zr`) porque **`gl_FragCoord` es mediump en GLSL ES 1.00** (§7.2: Mesa lo
  baja a 16 bits); LOD bias de GX como 3.er argumento de `texture2D`; mips cortos completados hasta 1×1 (GLES2 no tiene MAX_LEVEL).
- gxpaq: bit de paleta (8 o 64 matrices) en la clave (8 en el 70 % de los lotes); `tev_cambia` por lote y ganchos `cb_lote`/`cb_suceso` (NULL = nada cambia).
- Herramienta `port/tests/gxgl_render.c` (EGL sin superficie): `--lote --png --ids --z --dibujos --coste --claves --censo --quitar-dibujos --tsv`.

Fallos encontrados y arreglados: cull al revés; z a 0 por mediump; la copia al XFB borraba el EFB antes de leerlo; resta sin ONE/ONE; BP 0x59 fuera
del viewport; LOD bias; mips cortos; atributos de otro contexto; (R) el 1/12 de píxel y los códigos 2/5 del filtro de reducción cambiados.

## 2. La logic op
GXLogicOp en el orden de glLogicOp, bit a bit; búsqueda exhaustiva de salida × ecuación × factores en los 65 536 pares unorm8 (A:
`build/t910c/a/logicop/derivar.py`; B independiente: `port/tests/gxgl_ref.c`). Exactas CLEAR, COPY, NOOP, INV, INVCOPY, SET; AND, OR, etc.
exactas en binario (suma/resta saturada, ONE·ONE); XOR/EQUIV aproximadas; **REVOR/NAND imposibles en una pasada** (demostrado) → COPY/INVCOPY.
En aurora (solo lo que la mezcla de GX expresa) cambian 2 filas: 4 INVAND = d − s (GX_BM_SUBTRACT) y 7 OR = ONE·ONE; AND/REVAND siguen con
producto. **Censo: 0 dibujos lógicos en las 120 .dff**; flujo de T9.8 IGUAL. La demo de G4NJDA (REVOR) sale COPY: misma imagen, otros bytes.

## 3. El juicio (B)
- Referencias de aurora sin ventana de **120 escenas, 934 frames** (45 .dff de la red + los 75). Arnés `tools/verify/gxgl_ssim.py` con la métrica
  de ssim.py **por zonas de dibujo** (`--ids`): P personajes (perspectiva con PNMTXIDX), E escenario, C lee una copia del EFB.
- Los dibujos C (**35 297 en 299 frames**: sombras I8 del suelo, copia de pantalla de 4p_3mc) se **quitan en los dos lados** (no por máscara).
- **Resultado (árbol final, pasada 5): personajes 495/495 ≥ 0,98 (media 0,9988, mín. 0,9941); escenario 934/934 ≥ 0,96 (media 0,9994).
  1v1: 223/223 (mín. 0,9966).**
- Oráculo de estado independiente (`gxgl_ref`, `gxgl_red`): **0 diferencias en 2 645 853 dibujos** (15,9 M sondas de proyección); sintético
  200 000: 0 salvo alfa de destino + SRC_ALPHA (0 en el juego).
- Las «motas» de personajes (≈ 1 % de sus píxeles) no eran empates de Z: eran el 1/12 de píxel que faltaba en gxgl **y en el oráculo de B**,
  que tomó las convenciones de A. Lo cazó R midiendo desplazamientos subpíxel.

## 4. Cifras
- Coste en el PC (gxpaq + ganchos + bucle GL en radeonsi): ≈ **1,4 / 1,4 / 2,6 ms por frame** (vscom / ver_1v1 / 4p); 125 / 154 / 314 dibujos.
- Memo por lote: describe 43-45 de 125-154 lotes por frame (memo_mal 0 en 188 646 lotes).
- **195 programas** (clave × paleta) en el corpus; mediana 16 por escena (máx. 72) → `build/t910c/orq/claves_precalentar.tsv` (1895 filas).

## 5. Pendientes para la Vita (T9.13)
Varyings hasta 9 (GLES2 garantiza 8, GXM 10); 17 vec4 de uniformes de fragmento (GLES2 garantiza 16): empaquetar o aceptar el tope de GXM;
`glBlendColor` no existe en vitaGL (0 usos); bias_clamp, min_lod y edge LOD sin hacer; dither y RGBA6 sin hacer (no salen); mips nativos en GXM;
la memo depende de que `es_tev()` de gxpaq siga igual que la foto de `GxTevMemo`; dffview no quita dibujos dentro de una DL.

## 6. Cierre
75 ×3 (apagado, diferido, ven) IGUAL, vídeos, DOL, check.sh OK, builds vita/vita-o2/vita-o3a, ctest 131/131 y i686, redes de texturas, triángulos,
flujo T9.8 (31 880 líneas), gxtev, banco gxsomb (radeonsi y llvmpipe) y oráculo de estado: todo igual (`build/t910c/orq/cierre.out`).
