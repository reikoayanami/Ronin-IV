<!-- RKO (28/11/26 08:36) — T9.9b: las texturas de GameCube en formatos de la Vita (gxtex), los mips en gxestado y la caché de texturas -->
# F9 · Las texturas: `gxtex` (T9.9b)

Hecho el 28/11/26 en el PC (orquestador + A, B y revisor R; semáforo 10; `build/t99b/`). ADR 008, fila T9.9b. **Aurora no cambia** (red de flujo de
T9.8 IGUAL; los 75 ×4, `--sonido`, diferido y vídeos IGUAL). Dos decisiones del usuario (28/11/26), abajo.

## 1. Qué hace
`port/src/gfx/gxtex.{h,c}` (C99, solo libc, 14 KB en Thumb -O3): de una textura de GX (formato, tamaño, niveles, bytes de la RAM, TLUT) a una textura de
la Vita descrita sin GXM (formato con su `SCE_GXM_TEXTURE_FORMAT_*`, paso y desplazamiento por nivel, paleta). Disposición **lineal** (en gxm.h el
swizzle exige potencias de 2), paso de 8 texeles y niveles alineados a 16 (configurables).

| GX | Vita | Nota |
|---|---|---|
| I4, I8 | U8_RRRR | GX pone la intensidad también en el alfa (L8 lo dejaría a 1); I4 por réplica de bits |
| IA4, IA8 | U8U8_GRRR | |
| RGB565, RGB5A3 | **U8U8U8U8 (RGBA8)** | decisión del usuario: exacto (16 bits difería < 0,72/255 si GXM expande con v/(2ⁿ−1)); +2 KiB por combate |
| RGBA8 | U8U8U8U8_ABGR | |
| CMPR | **UBC1 transcodificado** (bloques y bits reordenados, sin descomprimir) | salvo las texturas con transparencia de 3 colores → RGBA8 (abajo) |
| C4, C8 | P4, P8 + paleta RGBA8 | TLUT RGB565/RGB5A3/IA8 |
| C14X2 | RGBA8 vía TLUT | no sale en el corpus |

**CMPR → UBC1 frente a GX** (B y R, comprobado en todos los pares de 5/6 bits; fuentes: YAGCD «como DXT1», Khronos Data Format Spec 1.3 §20.1, y la
mezcla 3/8-5/8 de GX solo contrastada con aurora): (a) índices 2/3 con c0 > c1, GX ⌊(5a+3b)/8⌋ frente a 1/3-2/3 de BC1: hasta 11/255 (el 44 % de los
texeles CMPR, casi todos 1-3; invisible); (b) índice 3 con c0 ≤ c1: GX da el color medio con alfa 0 y BC1 negro con alfa 0; (c) ±1. **(b) se veía**:
21 de 272 CMPR (2-5 por escena de combate), con bilineal + alpha compare > 0 + blend, dibujaban un anillo oscuro de 1 texel (≈ 25-50/255).
**Decisión del usuario (opción 2b de R):** esas texturas, enteras, van a RGBA8 decodificadas como GX (sin halo, exactas); las demás siguen en UBC1.

## 2. Los mips, en gxestado
`GxEstTex` + `gxestado_tex_desc`: filtro con mips, niveles = max_lod/16 + 1, recorte al nivel 1×1, «los mips no caben». gxtrad los toma de ahí; el
min_lod ≤ max_lod que solo exige WebGPU se queda en gxtrad. El flujo a aurora, byte a byte igual.

## 3. La caché de texturas
Clave (id, versión) de textura y de TLUT de `gxestado`; LRU, sin expulsar lo usado en el frame; tope por defecto 8 MiB. Medido: pico 1,1-2,2 MiB por
escena tras las decisiones (sg4_vscom entero necesitaría ≈ 12 MiB: la LRU expulsa lo de escenas pasadas). B encontró un uso tras liberar (punteros
devueltos dentro de un array que crecía): arreglado; ASan limpio. La clave de textura en `gxpaq` no quita lotes (cada corte por textura coincide con otro
registro): gxpaq sin tocar.

## 4. La validación
- **Referencia independiente de B** (`port/tests/gxtex_ref.{h,c}`, ctest `gxtex_ref`): GX → RGBA8 por texel y un modelo del muestreo de la Vita.
- **Red de texturas** `port/tests/gxtex_red.c` + `build/t99b/b/red.sh` (≈ 35 s): las 45 .dff (1718 texturas distintas, 1897 niveles, 41 M texeles por
  pasada) en sin caché, fría, caliente, estrés (≈ 4700 mutaciones de bytes, TLUT, formato, tamaño y niveles), tope de 64 KiB y alin1: **0 diferencias**;
  sintético (todos los formatos, 1×1, 3×5, 1024×4, mips, las 4 TLUT) en ctest.
- Censo: CMPR 725, C4 433, C8 303, RGBA8 83, RGB565 68, IA8 58, RGB5A3 28, I4 15, I8 5; solo CMPR con mips (30); TLUT RGB565/RGB5A3 de 256.
- Mutantes: B 45/48 (3 equivalentes o vistos por test_gxtex) + los de las decisiones; R: parche de test para `gxtex_mapas_usados`.
- Red de triángulos de T9.9a 0 diferencias; red de flujo de T9.8 IGUAL.

## 5. Las cifras (PC, mediana de 3, 10 .dff, tras las decisiones)
44-63 texturas por frame; fría 612-897 µs, caliente 93-136 µs (100 % aciertos); 905-2006 KB de la Vita por frame. El caliente es casi todo el hash
de versiones de `gxestado` (600-780 KB/frame): con el ×45 de T9.2, ≈ 4-6 ms en la Vita. Columna `us_tex` (+ `tex_conv`, `tex_kb`) en el banco.

## 6. Pendientes para T9.10-T9.13
- **En la Vita (T9.13):** que UBC1 acepte disposición lineal (vitaGL reordena los comprimidos), la regla implícita de paso/alineación de los niveles
  (30 CMPR con mips), el índice 3 transparente de UBC1_ABGR, el nibble de P4, los swizzles GRRR/RRRR; medir `us_tex` y `us_paq`.
- El hash de versiones de gxestado: coste en la Vita (validar por escrituras de memoria del port) y colisiones de 32 bits (una textura vieja en caché).
- Tope de la caché (8 MiB → ≈ 12 para un modo entero) con la memoria real de la Vita.
