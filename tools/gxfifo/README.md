<!-- RKO (23/10/26 16:56) — T7.5: oráculo de gxdec y corpus de FIFO de GX -->
# gxfifo: oráculo de gxdec en Python

`tools/gxfifo.py` decodifica la FIFO de GX de un frame (bytes de hardware, BE, direcciones físicas) con una vista de la RAM de
consola, igual que `port/src/gfx/gxdec.c`, pero escrito aparte: solo a partir del contrato (`port/src/gfx/gxdec.h` y su texto
canónico) y del hardware (SDK casado en `libs/dolphin/src/gx`, aurora y Dolphin como referencia de lectura). Solo usa la
biblioteca estándar de Python 3.

## Órdenes

| Orden | Qué hace |
|---|---|
| `gxfifo.py texto CASO.fifo [CASO.ram]` | El texto canónico del frame, línea a línea igual que `gxdec_volcar` (sangría de 2 espacios en las DL, `ERROR <código> @<pos hex>` al final si falla, sangrado como la orden que falla: dentro de una DL, la posición es de la DL) |
| `gxfifo.py desensamblar CASO.fifo [CASO.ram]` | Para personas: desplazamiento de cada orden, nombre del registro BP/CP/XF, VCD y VAT desglosados, palabras de XF (con su valor en coma flotante en la memoria de matrices y luces) y cada vértice decodificado por atributo (los indexados, con el elemento leído del array si la RAM lo tiene) |
| `gxfifo.py comparar DIR BIN` | Ejecuta `BIN caso.fifo caso.ram` por cada caso de `DIR/casos.lst` (si no está, cada `DIR/*.fifo`), compara su salida con `DIR/caso.txt` y da el resumen (iguales, distintos y la primera línea distinta de cada uno). rc 0 si todos son iguales |
| `gxfifo/corpus.py DIR` | Escribe el corpus en DIR (`.fifo`, `.ram` y `.txt` de cada caso, y la lista `casos.lst`, para que los casos que queden de otra versión en el mismo DIR no cuenten). rc 1 si un caso calculado a mano no da su texto o un aleatorio no es válido |

`CASO.ram`: trozos seguidos de `[u32 BE dirección física][u32 BE longitud][bytes]` sobre una vista de 0x01800000 bytes a cero
(MEM1). Sin `.ram`, la vista está entera a cero.

<!-- RKO (23/10/26 19:01) — T7.6 (R): la orden «dff» -->
## FIFO logs de Dolphin (`gxfifo.py dff`, T7.6)

| Orden | Qué hace |
|---|---|
| `gxfifo.py dff info F.dff` | Cabecera (orden de bytes, versión, lector mínimo, banderas, MEM1/MEM2, id del juego), el estado grabado (BP, CP, XF 0x000-0xFFF y registros de XF, 16 palabras por línea), el crc32 de la TMEM y, por frame, tamaño, fifoStart/fifoEnd, crc32 de la FIFO y cada actualización (posición, dirección, tamaño, tipo y crc32) en el orden del fichero |
| `gxfifo.py dff texto F.dff N` | El texto canónico de gxdec del frame N. Registro = el grabado tal cual (BP con 24 bits y la máscara a 0xFFFFFF); los frames anteriores pasan por el decodificador (el registro y la RAM se arrastran); las actualizaciones se aplican antes de la orden que contiene su posición. Con `-` en lugar de N, todos los frames, con `FRAME n` delante de cada uno |

Es el oráculo del lector de `port/src/gfx/dff.c`, escrito solo desde Dolphin 2609 (`FifoDataFile`, `FifoPlayer` y
`FifoRecorder`), sin mirar el C: estructuras empaquetadas en el orden del host que grabó (la firma lo dice); BP, CP, XF y
registros de XF con `min(n, 256/256/4096/88)` palabras; la TMEM, siempre 1 MiB desde su desplazamiento; actualizaciones en el
orden del fichero, nunca las de posición ≥ tamaño de la FIFO, escritas en `dir & 0x01FFFFFF` (las de MEM2 se saltan; lo que pasa
de 24 MiB no lo ve gxdec). En T7.6 dio las mismas líneas que el lector de C (`dff_estado_regfile` + `dff_repro_trozo` + gxdec)
en los 60 frames de las dos grabaciones del usuario (título y combate de SG4JDA, 1,3 millones de órdenes) y en 72 de 81 `.dff`
sintéticos. Los 9 restantes son decisiones del lector, escritas en `dff.h`:
- rechaza la versión 0, Wii y MEM1 distinta de 24 MiB;
- ordena las actualizaciones por posición;
- con una posición a mitad de una orden, gxdec da GXDEC_ERR_CORTA;
- un id del juego con bytes altos sale con otro texto, pero es solo cómo se imprime.

## El corpus

Se genera al vuelo (nada binario en el repo) y es determinista (`random.Random(semilla)`):

- `m_*` (8): texto calculado a mano y comprobado en cada generación: máscara BP, XF, dibujo directo, dibujo indexado con
  NBT3, CALL_DL, DL anidada, orden cortada y LOAD_INDX (incluido uno fuera de la vista).
- `h_*` (58): uno por cosa que prueban: cada orden, máscara BP (persiste, cruza a una DL, queda pendiente al final), XF de 1 y
  de 16 palabras y fuera de rango, LOAD_INDX A-D (base virtual, paso 0, borde exacto y fuera), CALL_DL (vacía, virtual, en el
  borde de la vista, fuera, con dibujos, dos seguidas, cortada dentro, anidada), órdenes cortadas de cada tipo, opcodes
  desconocidos, los 8 prims y los 8 VAT, cada formato de POS/NRM/CLR/TEX con cada cnt, índices de 8 y 16 bits en todos los
  atributos, MTXIDX, NBT y NBT3, dibujos con 0 vértices o sin atributos, y un índice o un array fuera de la vista.
- `d_*` (11): lo que el contrato no fija (abajo).
- `r_*` (300): aleatorios válidos: VCD y VAT al azar (formatos válidos), arrays dentro de la vista, dibujos con índices al
  azar, XF, LOAD_INDX con datos en la RAM, máscaras BP y DL con todo eso dentro.

## Comparar con gxdec

```sh
python3 tools/gxfifo/corpus.py build/…/corpus
python3 tools/gxfifo.py comparar build/…/corpus build/…/gxdec_volcar
```

Lo registra el ctest `gxdec_oraculo`. Ante una diferencia, `gxfifo.py desensamblar` del caso enseña la orden en cuestión.

## Lo que el contrato no fija (casos `d_*`)

El oráculo sigue al hardware (Dolphin y el SDK) en cada punto y gxdec da lo mismo, así que 11 de los 12 casos `d_*` van en el
corpus para que no se muevan sin querer; `d_color6` (formato de color 6-7, sin comprobar en el hardware) solo sale con
`corpus.py DIR --dudosos`, que escribe solo los `d_*`. Si se decide otra cosa, se cambian los dos y el contrato.

- XF: 4 bits de longitud (`((w >> 16) & 0xF) + 1`, como Dolphin; aurora usa 16).
- Dos BP 0xFE seguidas: la segunda se enmascara con la primera (en Dolphin la máscara es `bpmem[0xFE]`).
- NBT3 (bit 31 de VAT_A) sin NBT (bit 9): se ignora, como en Dolphin (aurora lo toma por NBT3). El SDK pone los dos.
- Índices 0xFF/0xFFFF cuentan en mín-máx (Dolphin salta el vértice si es el de POS; el texto no lo refleja).
- Formatos inválidos: componente 5-7 como f32 (Dolphin, comprobado en hardware); color 6-7 de 4 bytes (sin comprobar).
- Paso de los arrays de 8 bits (`& 0xFF`, el `u8 stride` de GXSetArray y Dolphin).
- Comprobación de un array en un dibujo: `[base + mín·paso, base + máx·paso + tamaño del elemento)`, lo que lee el hardware
  (con paso 0 y la base 4 bytes antes del final, un POS f32 XYZ se sale; con paso 16 y elemento de 12, el último cabe).
- Un dibujo sin vértices no comprueba sus arrays; una DL anidada da -4 aunque además apunte fuera; `0x4…` se traduce con
  `& 0x3FFFFFFF`, como `0x8…` y `0xC…`.
<!-- RKO (23/10/26 17:25) — T7.5 (R1) -->
- CALL_DL: dirección y tamaño con los 5 bits bajos a cero (`& ~31`, Dolphin: «Force 32-byte alignment»; el SDK los exige
  alineados). `CALLDL` lleva los valores efectivos: `CALL_DL 0x00500010, 0x3F` sale `CALLDL 00500000 32`
  (`h_calldl_desalineada`).
- `comparar` solo da por bueno un caso si `gxdec_volcar` sale con 0 (antes, `h_vacio` pasaba con cualquier binario que no
  escribiera nada).
