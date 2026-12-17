<!-- RKO (28/11/26 00:11) — T9.9a: la geometría de la Vita (gxpaq: vértices canónicos, lotes por estado, caché de mallas de las DL) -->
# F9 · La geometría en paquetes de dibujo: `gxpaq` (T9.9a)

Hecho el 28/11/26 en el PC (orquestador + A, B y revisor R; semáforo 10; `build/t99a/`). ADR 008, fila T9.9a (T9.9 partido en dos a petición del
usuario: 9a geometría, 9b texturas). **Aurora no cambia** (gxpaq solo lee `gxestado` + `gxdec`).

## 1. Qué hace
`port/src/gfx/gxpaq.{h,c}` (C99, solo libc, 26 KB en Thumb -O3): por frame, sobre `gxestado` (los pasos de T9.8) y `gxdec`:
- **Vértices des-indexados en un formato canónico little-endian** (posición, normal/NBT/NBT3, CLR0/1 RGBA8, 8 coordenadas de textura en f32; las
  conversiones de GX —s8/u8/s16/u16 con frac, 565/RGBA4/RGBA6/RGB8/RGBX8 por replicación de bits— citadas en el código).
- **Primitivos a listas de índices u16** que conservan el giro de GX (tira par/impar, abanico, quad (0,1,2)+(0,2,3), líneas, puntos; los degenerados
  se quedan).
- **Lotes por estado**: un lote junta dibujos cuyo registro de GX es igual salvo la lista blanca **W1-W8** (matrices, MATINDEX, VCD/VAT, bases y
  pasos, máscara de BP, testigos de DrawDone; cada porqué en gxpaq.h); las matrices van **por valor** a una paleta por lote (64 por defecto; la misma
  matriz reescrita no gasta ranura) y cada vértice lleva su ranura. Cortan el lote los sucesos 0x52 (copia del EFB), 0x60-0x63 (precarga), 0x66 y una
  carga de TLUT 0x65 que cambia algo (**S2**: recargar lo mismo en la misma ranura dentro del frame no corta; 0x64 solo es la dirección).
- **Caché de mallas de las DL** (CALL_DL), validada **por contenido**: los bytes de la DL, el estado de CP y los rangos de array usados, por bloques de
  512 B alineados hasheados como mucho una vez por frame (más estricto que el rango exacto). Tope de memoria configurable (32 MiB por defecto).
- `gxpaq_canonico`: la forma canónica para comparar con un oráculo (vértices con las matrices efectivas por valor, FNV-1a 64).

API: `gxpaq_iniciar` / `gxpaq_frame(p, es, fifo, len, mem)` (deja `gxestado` igual que `gxestado_frame`) / `p->lotes`, `p->st` /
`gxpaq_cache_vaciar` / `gxpaq_cerrar` / `gxpaq_lista_blanca`.

## 2. La validación
- **Oráculo independiente de B** (`port/tests/gxpaq_oraculo.{h,c}`, escrito y probado antes de abrir gxpaq.c): su propio VAT, conversión en double,
  primitivos y hash de matrices; ctest `gxpaq_oraculo` con respuestas a mano.
- **Red de triángulos** `port/tests/gxpaq_red.c` + `build/t99a/b/red.sh` (≈ 75 s): 42 .dff + **3 regrabadas con CALL_DL** (las de `build/` llevan
  las DL en línea y no ejercitan la caché): 47 825 908 primitivos y 143 477 724 vértices por pasada × 7 pasadas (fría, caliente, sin caché, estrés con
  603 mutaciones de RAM/DL/VAT/VCD/bases, paleta de 8, con hash, 16:9): **0 diferencias, 0 lotes mal**, el estado = `gxestado_frame`. Modo
  `--sintetico` (ctest `gxpaq_red_sintetico`) con todos los formatos y primitivos que el corpus no tiene (fans, líneas, puntos, NBT/NBT3…).
- Mutantes de una línea: B 37/37; R 15 más (47/52 vistos; 3 los ven los tests nuevos de R, 1 equivalente, 1 sin cobertura: las uv del 16:9).
- `test_gxpaq` (+ 3 pruebas de R: tope u16, rango que acaba en el primer byte de un bloque, TLUT fuera de ranura que olvida).
- Red de flujo de T9.8 IGUAL; ASan+UBSan limpio; las regresiones de siempre en el cierre.

## 3. Las cifras (PC, sin el hash de gxdec, caché caliente, mediana de 3)
| .dff (CALL_DL) | lotes/frame (censo T9.0) | dibujos desde la caché | gxpaq µs | sin caché | gxestado_frame |
|---|---|---|---|---|---|
| vscom | 125 (89) | 82,6 % | 695-721 | 1163 | 519 |
| ver_1v1 | 154 (109) | 93,1 % | 639-663 | 1119 | 507 |
| 4p_3mc | 314 (215) | 99,7 % | 1329-1405 | 2380 | 1041 |

Memoria: ≈ 6,5-6,9 MiB en 1v1 (≈ 13,6 en 4p, 6,1 de caché). Los lotes salen 1,3-1,45× el censo de T9.0 (que no partía por todo lo que parte gxpaq).

**Riesgo:** con el ×45 de T9.2 para gxdec, la Vita daría ≈ 29-30 ms en 1v1 frente a los ≈ 14 ms del núcleo del render: **no cabe tal cual**. Es una
estimación (el coste es de memoria y bucles cortos); la medida real es la columna `us_paq` del banco (`banco_gx.c`, con `paq_lotes`, `paq_aciertos`).
Vías: subir las mallas guardadas a la GPU una vez (hoy ≈ 1,2 MB/frame de copia), NEON en ranuras e índices, memoizar `gxdec_vtx` por (VCD, VAT) (15 %),
validar por versión de memoria en vez de por contenido (11 %).

## 4. Pendientes para T9.9b-T9.13
- **Medir `us_paq` en la Vita** con las 3 .dff de `build/t99a/b/dffdl/` y abaratar si no cabe.
- **M1 (R): `gxpaq_frame` exige la RAM quieta** mientras corre (S2, los bloques una vez por frame): en el PC se cumple (la FIFO se drena con el juego
  parado; las copias del EFB no escriben la RAM). En la Vita, con el dibujo en el 4.º núcleo (T9.12b), debe correr con el juego parado y el backend no
  puede escribir las copias del EFB en la RAM; lo mismo para las texturas.
- T9.9b: rehacer el recuento de lotes con la clave de textura (`build/t99a/a/diag.c`, `-DGXPAQ_DIAG`); la clave podría ignorar mapas/etapas no usados.
- Tope de la paleta con la Vita (128 quitaba ≈ 13 % de lotes); caché ≈ 8 MiB en la Vita y adelgazar `DlDib` (256 B) y `GxPaqEstado` (2916 B).
- Exportar las luces también con texgens EMBOSS (`hay_luces` solo mira los canales; la clave ya las compara).
- Una prueba de las uv del 16:9 (con y sin caché); que el sintético varíe XF dentro de un lote; NBT3, normales u8/u16 y el índice 0xFFFF sin
  verificar contra hardware; una lista oficial de .dff con CALL_DL.
