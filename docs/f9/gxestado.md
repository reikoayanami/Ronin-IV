<!-- RKO (27/11/26 20:24) — T9.8: gxestado fuera de gxtrad (el estado de GX que compartirán aurora y el backend de la Vita) -->
# F9 · `gxestado` fuera de `gxtrad` (T9.8)

Hecho el 27/11/26 en el PC (orquestador + A, B, A2 y revisor R; semáforo 10; `build/t98/`). ADR 008, fila T9.8 y «Imagen: backend propio sobre
vitaGL». **Lo que ve aurora no cambia ni un byte.**

## 1. El corte
- `port/src/gfx/gxestado.{h,c}` (C99 puro, 285 + 839 líneas): el estado del dibujo de GX que vale para cualquier backend. El registro de gxdec
  entre frames; el mapa de TLUT de TMEM; los mapas de textura vistos/sucios; ids estables y versiones de contenido (la clave la compone el backend);
  las copias del EFB y las «copias de pantalla»; la tabla de perspectivas; el 16:9 y el marcador estirado (clases de dibujo y de frame, proyección,
  viewport y scissor en valores del juego, uv corregidas); lo que necesita cada array indexado; los vértices efectivos de cada primitivo; la
  aproximación de las operaciones lógicas; el análisis sin dibujar y lo que entra en el GXES (T7.19). Nada de aurora (compila con
  `arm-vita-eabi-gcc -std=c99 -pedantic -Wall -Wextra` sin avisos).
- `gxtrad.c` (1409 → 833 líneas) se queda como **el emisor de aurora**: la salida 0x50 y sus subórdenes, el BP 0x59 negado, el −2,0 del viewport,
  la XF por bloques, QUADS2 → QUADS, los primitivos recortados, los formatos de VAT inválidos… (cada porqué en el código).
- `estado_gx_tomar/poner` reciben el `GxEstado` (`&tr.es`); los usuarios pasan de `tr.dec` a `tr.es.dec`.

## 2. La API para un segundo backend
- **De una vez:** `gxestado_frame(es, fifo, visitante)` recorre la FIFO con gxdec, aplica cada orden al estado y llama al visitante (`GxEstOrden`).
- **Por pasos** (A2, la que usa gxtrad): `gxestado_frame_empezar` → por orden `gxestado_orden` / `gxestado_orden_aplicar` / `gxestado_orden_fin` →
  `gxestado_frame_acabar`; `gxestado_bp_textura` y `gxestado_tex_resolver` en línea. `gxestado_frame` está escrito con esos mismos pasos.
- `test_gxestado` (ctest; solo gxestado.c + gxdec.c, sin aurora) prueba las dos vías, el análisis de 201 frames y lo que un BP de textura hace a
  los mapas (parche de R: la red de .dff no ve la TLUT sola porque HSD escribe el texobj entero).

## 3. La red: el flujo a aurora, byte a byte
- **`port/tests/gxtrad_flujo.c`** (no ctest; ≈ 10 s): repite las .dff de `build/` por gxtrad con la RAM en dirección fija y saca, por unidad, el hash
  del flujo, el de las llamadas y el del GXES. 42 .dff distintas por contenido, 3180 frames, 9 modos (normal, trozos, 16:9, 16:10, marcador,
  arrays_exactos, alterna, rollback, rollback a 16:9): **31 502 unidades, 3 556 989 874 bytes. HEAD 8256192 = A = A2 = final.**
  Uso: `bash build/t98/b/red.sh BIN SAL && bash build/t98/b/compara.sh build/t98/b/ref SAL`.
- **Gancho `SCON4_GXTRAD_HASH=ruta`** (aurora_comun / ventana_aurora): hash del flujo por copia de la FIFO; apagado = un puntero nulo, sin coste.
  Los 75 con ventana oculta (nulo) con el gancho, versión final: **75/75 IGUAL a T5.80 y flujo 75/75 igual al de HEAD** (1 106 580 copias,
  ≈ 508 GB de flujo); en 16:9 + marcador estirado, lo mismo (el único camino de las uv corregidas, que ninguna .dff pisa).
- Puerta golden: 64 IGUAL + 4 vídeos sin referencia, igual que HEAD; las 68 PNG, byte a byte.
- Mutantes de una línea: 5/6 de B y los de R sobre el código de A2 (atajo de `asegurar_array`, mapas vistos) los ve la red; el de las uv del 16:9,
  test_gxtrad y la pasada de 16:9; el de la TLUT sola, el test nuevo; `>=` en el borde de `sal()` es equivalente (solo trocea distinto).

## 4. El coste
Corte de A: gxtrad_frame +4,0 % (dos llamadas indirectas por orden y `s32`/`sal_bp` sin integrar). A2: un solo bucle con los pasos en línea,
`sal()` en línea con el camino lento aparte y `asegurar_array` que sale antes si el array ya se emitió con lo que necesita (equivalente: R lo
comprobó caso por caso). **−2,1 % frente a HEAD** (7 .dff de combate, rondas alternas; `build/t98/a2/medir.sh`). Comparar columnas de la misma
pasada: la carga de la máquina mueve el absoluto ≈ 4-5 %.

## 5. Pendientes para T9.9-T9.13
- La elección de mips según el filtro y su recorte (gxtrad.c, `resolver`) es resolución de texturas, no aurora: subirla a gxestado en T9.9.
- **Licencia:** `gxestado_logicop_aprox` (tabla citada de Dolphin, GPL-2.0+, desde T7.14) irá ahora a la Vita: decidir si se reescribe.
- Ninguna .dff lee la copia de pantalla a 16:9: grabar una cubriría ese camino en la red sin el port.
- `sg4_modo_3mc_score` acaba en rc=139 en f=2904 también en HEAD (antes de T9.8): sin tocar.
