<!-- RKO (07/11/26 10:59) — T7.19: el estado de GX serializable (orquestador, a partir del informe de B y de la revisión de R) -->
# El estado de GX serializable (T7.19)

HSD cachea el estado de GX y no lo reenvía si cree que ya está puesto, así que el estado de la «GPU» forma parte del estado guardado
del juego (ADR 006 punto 5; docs/f7/imagen.md §3.6), igual que en los savestates de Dolphin (memorias BP, CP y XF). Desde T7.19 se
puede **guardar, restaurar en un traductor nuevo, resimular sin dibujar y reemitir a aurora**, con un formato versionado, en
big-endian y sin punteros del host (vale igual en Linux, Windows y la Vita: ADR 005). Código en `port/src/gfx/estado_gx.{h,c}` (en
`scon4_gx`, C99 puro) y en `gxtrad.{h,c}`.

**Hallazgo del tramo:** en combate, título y efectos, SCON4 **reenvía casi todo el estado de GX en cada frame**. Restaurar el registro
a cero, sin TLUT o el de otro frame da la misma imagen en esos .dff. Lo que de verdad pone a prueba el rollback es lo que se consume
en el **límite de frame** (el color y la Z de borrado del EFB, §4) y las **copias del EFB a textura** (§7), no los registros cacheados.

## 1. Qué entra y qué no
- **Entra** (`EstadoGx`):
  - el registro de gxdec (`GxRegFile`: BP con la máscara pendiente, CP y XF): el estado del juego tal como lo ve el hardware;
  - el **mapa de TLUT de TMEM** (las 20 ranuras del SDK: física y entradas de la última carga; HSD no vuelve a cargar una paleta que
    cree cargada) y, por ranura, el formato con el que se emitió a aurora;
  - `tex_vista`: los mapas de textura cuyo image3 se ha escrito alguna vez.

  El formato de las TLUT y `tex_vista` no son del hardware: hacen falta para que la salida a aurora tras restaurar sea, byte a byte,
  la de una ejecución seguida.
- **No entra** (cachés del render; se rehacen por contenido): los ids y versiones de texturas y TLUT, los arrays emitidos en el frame,
  el búfer de salida, las estadísticas y el contador de frames. Tampoco lo que vive solo en aurora: las copias del EFB a textura (§7).
- En el host, el registro de los backends (`nulo_dec`, `g_trad` y el `GxTrad` de la `g` de ventana_aurora.cpp) es la única fila
  presentacion/guardar del inventario (docs/f7/estado_host.md).

## 2. Formato GXES v1 (`ESTADO_GX_TAM` = 9400 bytes)
| desplazamiento | campo |
|---|---|
| +0 | «GXES» (47 58 45 53) |
| +4 | u16 versión (1) |
| +6 | u16 bytes de cabecera (16) |
| +8 | u32 bytes totales (9400) |
| +12 | u32 FNV-1a de 32 bits de la carga (de +16 al final) |
| +16 | carga, todo en u32 BE: `bp[256]`, `bp_mascara`, `cp[256]`, `xf_mem[0x680]`, `xf_reg[0x58]`, 20 × (`dir`, `entradas`, `fmt`, `cargada`), `tex_vista` |

2346 palabras + 16 B de cabecera = 9400 B, escritos a mano con desplazamientos (sin relleno ni punteros). Una versión nueva añade
campos al final y sube la versión. `estado_gx_cargar` devuelve `ESTADO_GX_OK` (0) o un código, y **no toca `e` si falla**:

| código | valor | cuándo |
|---|---|---|
| `ESTADO_GX_ERR_CORTO` | −1 | menos bytes que la cabecera o que el total que dice |
| `ESTADO_GX_ERR_MAGIA` | −2 | no empieza por «GXES» |
| `ESTADO_GX_ERR_VERSION` | −3 | una versión que no se conoce |
| `ESTADO_GX_ERR_TAM` | −4 | cabecera o total que no casan con la versión |
| `ESTADO_GX_ERR_SUMA` | −5 | la suma de la carga no casa (fichero estropeado) |

R los reprodujo todos con .gxe estropeados a mano (magia −2, versión −3, suma −5, corto y corto en la cabecera −1, total y cabecera
−4): dffview sale con 1 y un mensaje, sin llegar a abrir aurora.

## 3. API
`estado_gx.h`:
- `estado_gx_tomar(const GxTrad*, EstadoGx*)`: el estado del traductor.
- `estado_gx_poner(GxTrad*, const EstadoGx*)`: lo pone en el traductor **sin emitir nada** (para resimular antes de restaurar).
- `estado_gx_restaurar(GxTrad*, const EstadoGx*, const GxMemView*)`: lo pone y lo reemite a aurora (`gxtrad_restaurar_todo`); va
  dentro de un frame de aurora.
- `estado_gx_guardar(e, out, cap)` → `ESTADO_GX_TAM` bytes (0 si `cap` no llega); `estado_gx_cargar(e, in, n)` → código de §2.
- `estado_gx_igual(a, b)`: campo a campo (no `memcmp`: sin depender del relleno).

`gxtrad.h` (lo existente no cambia de firma ni de comportamiento):
- `GxTradTlut`: el struct anónimo de `GxTrad.tlut[]` con nombre (mismos campos).
- `gxtrad_analizar(t, fifo, len, mem)`: el modo **«análisis sin dibujar»**. Recorre la FIFO con gxdec y deja en el traductor lo
  mismo que `gxtrad_frame` (registro, mapa de TLUT con su formato, mapas vistos y pendientes, `fin_frame`), sin salida, sin hashes
  de contenido y sin tocar ids ni arrays. Devuelve el código de gxdec.
- `gxtrad_restaurar_todo(t, r, tlut, tex_vista, mem)`: `gxtrad_restaurar` (BP salvo disparadores, CP salvo bases, XF por bloques)
  más cada ranura de TLUT cargada (BP 0x64 + 0x65 en el dialecto de aurora, LOAD_TLUT con la paleta de la RAM de `mem` y su
  versión; al final, el BP 0x64 del registro). Las versiones de contenido se recalculan. Nada se escribe en la RAM de consola.

## 4. Orden en un rollback
1. `estado_gx_cargar` (de los bytes guardados en el frame N).
2. `estado_gx_poner` en el traductor (nuevo, con `gxtrad_iniciar`, o el mismo).
3. `gxtrad_analizar` por cada uno de los K frames que se resimulan (registro y TLUT; nada a aurora).
4. `estado_gx_tomar` + `estado_gx_restaurar`, **dentro de un frame de aurora ANTERIOR al que se presenta** (al final del último
   resimulado o en uno propio). Sin resimular, `estado_gx_restaurar` directamente, en ese mismo sitio.

**Por qué antes:** aurora toma el color y la Z de borrado del EFB al EMPEZAR el frame (`lib/gfx/recording.cpp`, `begin_recording`,
líneas 591-592, desde `g_gxState`; confirmado por R). Reemitido dentro del frame presentado llega tarde: ese frame se borra con lo
que aurora tuviera. Probado: con el BP 0x51 (Z de borrado) a 0 en el estado restaurado, la reemisión previa estropea el frame 11 de
la selección (191 726 píxeles, como debe) y la reemisión dentro del frame no lo ve.

## 5. Herramientas
- **dffview** (`port/src/gfx/dffview.cpp`), sobre .dff reales:
  - `--estado-guardar N:FICH`: al terminar el frame N (primera pasada), el estado a FICH (9400 B).
  - `--estado-cargar N:FICH`: empieza con un traductor NUEVO (y una aurora nueva: otro proceso) en ese estado; la RAM del visor se
    rehace hasta el frame N, un frame de aurora propio reemite el estado y se presenta desde el N+1. No va con `--frame`.
  - `--resimular K` (con `--estado-cargar`): los frames N+1..N+K pasan por `gxtrad_analizar`; se presenta desde el N+K+1.
  - `--dibujar-ultimos R` (con `--resimular K`, R ≤ K): los R últimos frames resimulados se DIBUJAN en vez de analizarse, para
    rehacer las copias del EFB que lee el N+K+1 (§7). Si están en `--lote`, también se capturan (hoy solo lo dice un comentario).
  - `--reemitir-en-frame` (diagnóstico): la reemisión dentro del primer frame presentado, para medir lo de §4.
  - `--estado-medir`: por frame, el coste de tomar + guardar, de cargar + restaurar en un traductor nuevo (sumidero nulo) y de
    analizar; y si el estado que deja el análisis es el mismo que el del dibujo (con `--entero`).
  - Prueba bit a bit: `dffview X.dff --entero --oculta --lote 0-60 --capturas D1 --estado-guardar 10:n10.gxe` y, en otro proceso,
    `dffview X.dff --entero --oculta --lote 16-60 --capturas D2 --estado-cargar 10:n10.gxe --resimular 5`; las capturas de los frames
    > N+K salen iguales píxel a píxel. Recetas en build/t719/b/ (`prueba_dff.sh`, `cmp_cap.py`, `gxe.py`, que lee y modifica un .gxe).
- **En directo:** `SCON4_VENTANA_ESTADO_PRUEBA=N:K[:P]` (scon4-core `--ventana`; sin la variable nada cambia). En la copia P (opcional,
  P < N) guarda un estado «viejo». Al terminar la copia N guarda su estado en bytes y cambia a un traductor NUEVO; con P reemite antes el
  estado viejo (aurora queda «envenenada» con otro registro y otras TLUT) y pone el de N leído de los bytes, sin emitir. Las copias
  N+1..N+K van en modo análisis (salen sin dibujos, a propósito) y al terminar la N+K reemite el estado alcanzado. Desde la N+K+1 la
  imagen tiene que salir bit a bit como sin la variable (con `SCON4_VENTANA_CAPTURAS`/`LOTE`). No toca la RAM ni el tiempo virtual.
- **ctest `estado_gx`** (`port/tests/test_estado_gx.c`, todos los presets, sin datos del juego): FIFO sintética de varios frames
  (39 casos de restaurar y resimular) y al azar (14): salida igual byte a byte a la seguida, con los ids renumerados, y el modelo de
  aurora al empezar el frame N+1 igual; análisis = dibujo en 14/14 y 12/12 frames; y cuatro mutaciones (no guardar las TLUT, la
  máscara, el formato o `tex_vista`) se detectan.

## 6. Tiempos (por frame)
| | |
|---|---|
| tomar + guardar | 10 µs (máx. 13-33) |
| cargar + restaurar en un traductor nuevo, sin aurora (`--estado-medir`, 244 frames) | 14,5-14,9 µs (máx. 19) |
| reemitir a aurora | 5-7 µs, 4984 bytes |
| analizar: título / selección / cerezos / efectos | 271 / 254 / 493 / 756 µs |
| traducir (para comparar): título / selección / cerezos / efectos | 413 / 481 / 815 / 1201 µs |
| directo: guardar / cargar | 14 / 9,4 µs |
| directo: analizar (cerezos) | 493 µs por copia |

El análisis cuesta ~60 % de traducir: dominan el FNV de cada byte y el recorrido de índices de gxdec, que no se quitan sin cambiar
los errores de gxdec ni el hash del lockstep. R midió 13,1 µs al guardar y 250 µs por frame analizado en la selección.

## 7. Pruebas bit a bit
Frames N+K+1..60; IGUAL = píxel a píxel; traductor y aurora nuevos en otro proceso.

| .dff | seguida 10 = 30 | N10 K0 | N10 K5 | N30 K0 | N30 K1 | N10 K5 R1/R2 | cero | sin TLUT | otro frame |
|---|---|---|---|---|---|---|---|---|---|
| cerezos (combate) | 61/61 | 50/50 | 45/45 | – | – | – | 50/50 | 50/50 | 50/50 |
| título | 61/61 | 50/50 | 45/45 | 30/30 | 29/29 | 45/45 | 50/50 | 50/50 | 50/50 |
| selección | 61/61 | 50/50 | 45/45 | 30/30 | 29/29 | 45/45 | **49/50 (frame 11: BP 0x51)** | 50/50 | 50/50 |
| efectos (aura) | 61/61 | 50/50 | 45/45 | **10/30** (31-50, copias) | 10/29 | 45/45 | 50/50 | 50/50 | 50/50 |

- **«cero», «sin TLUT» y «otro frame» son los controles negativos** (estado restaurado a cero, sin las TLUT o el de otro frame). Que
  casi todos den IGUAL es el hallazgo de arriba: SCON4 lo reenvía todo. **El que discrimina es la selección a cero:** solo el frame 11
  sale distinto (191 726 px), porque el BP 0x51 (Z de borrado) es justo lo que la selección cachea entre frames. R lo reprodujo con sus
  propios .gxe y comparador: K=0 20/20 y K=3 17/17 iguales; a cero, 19/20 con solo f11 distinto y los mismos 191 726 px.
- `--reemitir-en-frame` da 50/50 en todos: el estado real casa con el valor inicial de aurora, y con la Z = 0 forzada no ve el cambio.
- **Directo** (cerezos, aurora envenenada con el estado de 300 copias antes): K=0, 61/61; K=5, 56/61, y las 5 distintas son las
  copias analizadas (sin dibujos); las 45 desde la N+K+1, iguales. SCON4_PAD_LOG (8 columnas) y la FIFO por frame salen idénticos con y
  sin la variable (lockstep de 4 escenarios, variante ven, con `SCON4_VENTANA_ESTADO_PRUEBA=600:5:300`).

## 8. Límites y pendiente
- **Copias del EFB a textura** (aura del 4X, estela, fundidos, el título con copias de 31 frames antes): viven solo en aurora y no están
  en el estado. Tras restaurar en N=30 (efectos), el aura sale distinta: el error **se divide por 2 por frame** (media RGB 38 → 19 →
  9,4 → 4,8 → …, la realimentación con la copia de pantalla) y desaparece a los **~20 frames**; `--dibujar-ultimos R` lo divide por
  2^R (K=3, R=1: 41,3 → 20,5). Para L3, tres salidas: guardarlas en el host como estado de presentación (lectura de la GPU),
  redibujar ~20 frames al resimular o aceptar el transitorio (en el mismo proceso aurora conserva las copias de la predicción, así que
  el error sería menor).
- **Versión de las TLUT:** al restaurar se recalcula con la RAM de ese momento. Si el juego cambiara la RAM de una paleta cargada sin
  volver a cargarla, aurora vería la nueva. No pasa en ningún .dff visto.
- **`estado_gx_cargar` no valida rangos semánticos** (R): comprueba corto, magia, versión, tamaño y suma, pero no `tlut.entradas`
  (≤ 0x7FF0 y múltiplo de 16), `dir` (alineado a 32), `fmt` (≤ 3), `cargada` (0 o 1), `tex_vista` (≤ 0xFF) ni `bp` (≤ 0xFFFFFF). Sin
  riesgo de memoria (`gxdec_host` acota), pero un .gxe con la suma bien y valores absurdos daría una imagen mala, y con entradas
  ≥ 2^31 el `2u*n` de `emitir_tlut` se desborda. **Pendiente para L3 o estados que lleguen por red: `ESTADO_GX_ERR_CAMPO`.**
- **dffview:** `--resimular` y `--dibujar-ultimos` usan `strtol` sin validar («abc» da 0); si falla el `fwrite` de `--estado-guardar`
  no se cierra el FILE; si el lote no llega a N, `--estado-guardar N` no escribe nada y no avisa.
- **Abaratar el análisis** pediría un modo de gxdec sin hash ni índices, que cambiaría los códigos de error y el hash del lockstep.
- **Para la sesión con ventana:** mirar en vivo `SCON4_VENTANA_ESTADO_PRUEBA=N:5` en un combate (5 frames sin dibujos y luego la imagen
  normal) y el aura del 4X tras restaurar.
