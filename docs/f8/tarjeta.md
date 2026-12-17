<!-- RKO (14/11/26 08:19) — T8.0 (B): inventario técnico de la tarjeta de memoria y el guardado para la ADR 007 (solo lectura; datos medidos en el repo, los DOL y las ISO) -->
# T8.0 (B) · Tarjeta de memoria y guardado: inventario para F8

Guiones de esta carpeta (solo lectura, no escriben nada fuera de ella): `dolrd.py` (bytes y cadenas del main.dol por
dirección), `fst.py` (FST de la ISO) y `tplinfo.py` (cabeceras TPL del banner y el icono dentro de `cmn0000.fpk`, sin extraer).
No se extrajo ningún dato del juego: solo tamaños, hashes y cabeceras.

## 0. Resumen

- **146 funciones del juego, 34 084 B** (lista_f8.tsv); **19 de ≥ 0x200 B** y 45 de ≥ 0x100 B. Ninguna tiene C del port; los 75
  escenarios solo pasan por **una**: el stub `fn_80089244` (la bomba de la máquina de la tarjeta), 2 llamadas por escenario (5 en
  `modo_reglas_tarjeta`). El stub devuelve 0 = «operación acabada», así que hoy el juego cree que cada operación termina en 1 frame
  sin haber mirado la tarjeta.
- **7 de las 146 no son de la tarjeta:** `code_801d5ed8.c` son primitivas de depuración (puntos, líneas y texto con GXBegin), que
  `fn_80011A58` (m_frame.c) solo dibuja con la bandera de depuración 0x40 de `lbl_802233A8.flags4`; nada del juego pone esa bandera,
  pero el bloque de 0x84 B de `lbl_802233A8` **se restaura desde la partida** (`save_data_process`), y por eso cayeron en «tarjeta».
- **CARD del SDK:** 88 funciones en 0x801797EC-0x80180170 (27 012 B). `libs/dolphin/src/card` (zeldaret/tp, **CC0**) casa: 13 TU al
  100 %, `CARDBios.c` 93,8 % (le faltan `CARDGetWorkArea`, `CARDGetSize` y `fn_8017AD68`, que el DOL tiene y tp no) y `CARDOpen.c`
  97,4 % (2 funciones casi). **EXIBios.c** no casa (68 % difuso, 1 de 22). En el port **no hay nada** de CARD ni EXI (todo stub UNIMPL;
  aurora se compila con `AURORA_ENABLE_CARD=OFF`), y tampoco `OSGetFontEncode`, `OSResetSystem` ni la SRAM (`Scb` a cero).
- **La partida:** un fichero `NARUTO4_DATA_sys` (G4NJDA) / **`SNARUTO4_DATA_sys`** (SCON4) de **2 bloques (16 KiB)**, gamecode del
  disco (`G4NJ`/`SG4J` + `DA`): bloque 0 = comentario + banner CI8 96×32 + icono CI8 32×32; bloque 1 = los **0x166C B** de
  `lbl_80224B58`; **suma de bytes de 32 bits propia** en el último u32 (0x3FFC). Dolphin la llamaría `DA-G4NJ-NARUTO4_DATA_sys.gci`.
- **Las dos versiones no comparten partida:** SCON4 cambia el nombre del fichero, el comentario (al inglés), el banner, el icono y el
  gamecode; el SDK no abre un fichero de otro gamecode. El formato de datos es el mismo código, así que **convertir** es posible
  (renombrar, gamecode, comentario/banner/icono y recalcular la suma).
- **El juego mira las partidas de otros juegos:** `fn_8008EF94` recorre las 127 entradas del directorio y, si hay un fichero de
  **`G3NJDA`** (Gekitou Ninja Taisen! 3), pone la bandera 0x40 de la partida (+0x100): una bonificación por tener la partida del 3.
  El contenido de la tarjeta entera entra en la simulación (como en la consola).
- **Recomendación:** opción **C**: el CARD del SDK de alto y medio nivel portado desde tp (CC0, casa con el DOL) sobre un
  **dispositivo de tarjeta virtual a nivel de sector** con tiempos virtuales fijos (OSAlarm, como el DVD-stream de `ai.c`),
  guardado en una **carpeta GCI** (un `.gci` por fichero, intercambiable con Dolphin y con la consola vía GCMM) y `.raw` como
  opción; por defecto **apagada** en las pruebas (los 75 siguen IGUAL a T5.80) y una **tarjeta de referencia fija** (vacía,
  formateada con serie y hora fijas) para los escenarios de tarjeta y para Dolphin. **≈ 13-15 h en 5 tramos.**

## 1. Qué hace el juego

### 1.1 Las 146 funciones por bloque

| Bloque | Funciones | Bytes | Qué es |
|---|---:|---:|---|
| Máquina de estados: lógica (code_80088390.c, tabla `lbl_8020C010`) | 25 | 0x279C (10 140) | un estado por función (0-24); 24 = hecho |
| Máquina de estados: dibujo (code_80088390.c, tabla `lbl_8020C074` + `fn_8008A054` + `language_related_print`) | 27 | 0xAD4 (2 772) | el mensaje de cada estado (texto, cursor) |
| Resto de code_80088390.c | 23 | 0xDBC (3 516) | bomba `fn_80089244`, cabecera del fichero (`fn_80089374`), TPL del banner/icono, envoltorios de lectura/escritura/creación/apertura/formateo/montaje con reintento, `CARDProbeAndSet[2]`, suma `fn_8008D480`, serie `fn_8008D504` |
| memory_card.c | 21 | 0x15F4 (5 620) | capa fina sobre CARD: `memory_card_mount/check/format/open/create/read/write/delete/close/unmount/set_status/get_status/free_blocks…` (cada una guarda el resultado por canal y llama a `CARDGetResultCode`); `fn_8008D70C/7B4/950` montan la cabecera (comentario, banner, iconos) |
| code_8008eba0.c (las 39 sin C) | 39 | 0x1B30 (6 960) | sondeo e inicio (`_CARDProbeAndSet[2]`, `fn_8008ED54` → `CARDInit`), búsqueda de la partida en el directorio (`fn_8008F070`: `sprintf("%s%s", nombre, "sys")`, `strcmp/strstr`), lectura con suma (`fn_8008F288`), la bonificación G3NJDA (`fn_8008EF94`), el cursor de las preguntas (`MsgMoveCursor`), el dibujo de mensajes (`fn_8008FBFC…fn_80090290`), liberar/reservar búferes |
| camera.c | 3 | 0x200 | `save_data_process` (búfer leído → `lbl_80224B58`, +0xA8 → `lbl_802231E8` 0x1C0 B, +0x24 → `lbl_802233A8` 0x84 B, y aplica opciones), `fn_8001B6CC` (lo contrario antes de guardar), `fn_8001B5C8` |
| save_data.c | 1 | 0x94 | `fn_8000B154`: aplica las opciones cargadas (vibración, volúmenes, modo de sonido) |
| code_801d5ed8.c | 7 | 0x1140 (4 416) | **no es tarjeta**: primitivas de depuración (ver §0) |
| **Total** | **146** | **34 084** | 19 funciones ≥ 0x200 B (la mayor, `fn_8008A09C`, 0x498) |

Ya con C del port en esas TU (y validado con ppcdiff en F5): de code_80088390.c, 12 (`fn_80089308` parámetros del fichero,
`call_zz_80090800_` cierre, `fn_8008C7F4` carga de los TPL en el arranque…); de code_8008eba0.c, 15 (`fn_800908C8` y `fn_80090A84`
preparan la operación, `fn_80090800` libera, `fn_80090320` con `SCON4()`…). Lo que llama a la máquina **ya está en C** (code_8009a044.c):

| Quién | Cuándo | Qué pide |
|---|---|---|
| `fn_8009BA2C(0x10)` (m_boot.c) | **arranque**, siempre | orden 0x20 (0x21 con el bit 2), bandera 0x80: comprobar y cargar la partida; bucle de frames propio hasta que la bomba devuelve 0 |
| `fn_8009B90C(0)` (m_boot.c) | arranque, si faltan las banderas 0x40 u 0x80 de la partida (+0x100) | comprobación con la bandera 0x4000000 (el recorrido del directorio de la bonificación) |
| `fn_8009B514` / `fn_8009B58C` (tareas de prioridad 0xF) | ゲーム設定 → メモリーカード → ロード / セーブ (VM 0x40/0C y 0x40/0B, seq5.c) | cargar / guardar (con el bit 4: bandera 0x800) |
| `fn_8009B7DC(0x10)` (GAME_Battle) | tras cada combate si オートセーブ (partida +0x1E) y `lbl_80224B58+0x20` ≠ 0 | guardado automático |
| つづきから (historia) | — | no llama a la tarjeta: lee la partida ya cargada (T5.76: «sin partida guardada la A no hace nada») — **hipótesis**, a confirmar |

Estados de la máquina (por sus llamadas): 0 `fn_8008C788` (CARDInit), 1 `C6FC`, 2 `C4FC` y 3 `C358` (sondeo), 4 `C1CC` (montaje),
5 `C064` (serie, búsqueda de la partida, bonificación), 6 `BE00` (bloques libres), 7 `BC04` / 8 `B9F4` (preparar cabecera),
9 `B6BC` (**leer** con suma: si no casa, mensaje 8 «セーブデータが壊れています»), 10 `B3D8` (**escribir**: cabecera, datos, suma,
`CARDSetStatus`), 11-12 `_queryContinueWithoutSaving` («このまま進めた場合セーブできません / ゲームを進めますか？»; la opción
«本体メモリーカード画面へ» llama a **`OSResetSystem(1, 0, 1)`**: vuelve al menú de la consola), 13-20 crear/abrir/borrar/formatear y sus
preguntas, 21 `fn_8008A09C` (mensaje de error y espera de botón), 22-24 fin.

**SCON4** solo cambia código en dos de las 146 (inventory.csv, «Skip Memory Card Warning Message»): `fn_8008A09C` (+0x19C espera
0x14 → 0; +0x244 `bl MsgMoveCursor` → `li r3, 0xA`) y `_queryContinueWithoutSaving` (+0x2C, +0x80, +0x184, lo mismo): en SCON4 los
avisos de la tarjeta **no esperan al jugador**. En el port: `if (SCON4())` en esas dos (convención de las TU). Además cambia datos:
los 87 textos de `lbl_8020C4E8` (casi todos al inglés; quedan en japonés los de fallo de carga/guardado y los de bloques libres),
el nombre del fichero y el comentario.

### 1.2 Datos del DOL y de la ISO

| Dato | G4NJDA | SG4JDA |
|---|---|---|
| ID del disco (ISO 0x0) → gamecode/company del fichero | `G4NJ` `DA` | `SG4J` `DA` |
| Nombre (0x802017B0 + «sys», `fn_8008F070`) | `NARUTO4_DATA_sys` (16) | `SNARUTO4_DATA_sys` (17) |
| Comentario (0x8020BE90, 2 × 32 B) | `NARUTO -ﾅﾙﾄ- 激闘忍者大戦！４` / `忍者格闘ゲーム` (Shift-JIS) | `NARUTO Gekitou Ninja Taisen 4` / `Ninja Combat!!` |
| Banner `cmn/bannerj.tpl` (en `fpack/cmn0000.fpk`) | 96×32 CI8, paleta 256 RGB5A3; 3680 B, FNV 3E501532 | igual de formato; FNV BA9A9D65 |
| Icono `cmn/icon.tpl` | 32×32 CI8, 1 imagen (sin animación), paleta 256 RGB5A3; 1632 B, FNV 57E59347 | FNV CDD4EDC7 |
| Textos de la tarjeta (0x8020C4E8, 0x890 B) | 87 cadenas | traducidas (723 B distintos) |

Parámetros (`fn_80089308`, ya en C): 2 bloques, sector 0x2000, datos 0x166C desde `lbl_80224B58` (0x1670 B), 0 ficheros extra.
Estructura del fichero (de `fn_8008B3D8`/`fn_8008B6BC`/`fn_8008D70C`): cabecera en el bloque 0 (0x1C0 B base + banner CI8 0xC00 + paleta
0x200 + icono CI8 0x400 + paleta 0x200 = 0x15C0 ≤ 0x2000), datos en 0x2000, **u32 en 0x3FFC = suma de los bytes 0..0x3FFB** (cubre
también la cabecera: cambiar el comentario obliga a recalcularla). Datos (0x166C): +0x20 bandera (a 0 al cargar; la mira el
autoguardado), +0x24 el bloque de opciones/menú `lbl_802233A8` (0x84 B), +0xA8 la partida `lbl_802231E8` (0x1C0 B: desbloqueos,
banderas +0x100, opciones +0x1E…), +0x268… contadores, récords y lo demás. El número de serie de la tarjeta **no se guarda** en la
partida (`fn_8008D504` solo guarda el resultado por canal), así que la partida no está atada a una tarjeta física.

Área de trabajo CARD: `lbl_8022C2C0` (0x14000 = 2 × 40 KiB, canales A y B, en .bss: entra en el hash de estado y en el estado
serializable). Bloque por canal del juego: `lbl_8022C1E8` (2 × 0x6C). Estado de la operación: `lbl_8020CD78` (`lbl_8020C4E8` + 0x890).

### 1.3 CARD/EXI del SDK que usa el DOL

Llamadas directas del juego (22 distintas): `CARDInit`, `CARDProbe`, `CARDMountAsync`, `CARDUnmount`, `CARDCheckAsync`,
`CARDFormatAsync`, `CARDOpen`, `CARDClose`, `CARDCreateAsync`, `CARDReadAsync`, `CARDWriteAsync`, `CARDDeleteAsync`,
`CARDGetStatus`, `CARDSetStatusAsync`, `CARDFreeBlocks`, `CARDGetResultCode` (8 sitios: el juego **sondea cada frame** el resultado
de las asíncronas), `CARDGetXferredBytes`, `CARDGetSectorSize`, `CARDGetSize`, `CARDGetWorkArea`, `CARDGetSerialNo`, `DCStoreRange`.
Debajo: las 88 funciones de CARD (0x801797EC-0x80180170: CARDBios 28, CARDUnlock 6 —**usa una tarea del DSP**—, Rdwr 5, Block 6,
Dir 4, Check 7, Mount 7, Format 3, Open 8, Create 2, Read 3, Write 3, Delete 2, Stat 3, Net 1) y EXIBios (22, 0x801972DC-0x80198D90).
Lo que mira el montaje (tp `CARDCheck.c` `VerifyID`): `deviceID == 0`, tamaño, suma de la cabecera, **serie = flashID de la SRAM +
LCG de la hora de formateo** (si no casa → BROKEN) y **codificación = la de la consola** (Shift-JIS en una japonesa; si no →
`CARD_RESULT_ENCODING`). `DoMount` copia el ID de la tarjeta al flashID de la SRAM tras el desbloqueo.

## 2. Referencias externas

| Referencia | Licencia (comprobada) | Uso |
|---|---|---|
| zeldaret/tp `libs/dolphin/src/card`, `include/dolphin/card.h` (ya en el repo, PROVENANCE fila 33) | CC0-1.0 | **código**: CARD del SDK de 2004, casa con el DOL salvo 3+2 funciones; base de la opción C, como `gos.c` lo es de OSThread |
| encounter/aurora `lib/card/*`, `lib/dolphin/card.cpp` (espejo, 8e356df) | MIT (LICENSE de aurora; el código de tarjeta viene de kabufuda/AxioDL, MIT) | **referencia** (o código para el formato .gci/.raw): API CARD de alto nivel síncrona con estructuras del host, carpeta GCI y `.raw`. **No determinista tal cual:** hora del host (`getGCTime`) en el formateo y en `m_modifiedTime`; la serie de la carpeta GCI es 0 («TODO») |
| Dolphin `Source/Core/Core/HW/GCMemcard/{GCMemcard,GCMemcardRaw,GCMemcardDirectory}.cpp`, `HW/EXI/EXI_DeviceMemoryCard.cpp` (consultado en la web, rama master y etiqueta 2606) | GPL-2.0-or-later (cabecera SPDX) → compatible | **oráculo** y referencia: formato GCI (DEntry de 0x40 + bloques de 0x2000, nombre `MAKER-GAME-fichero.gci`, carga solo de los del juego actual y, si se permite, de otros hasta 112 ficheros), sumas de directorio/BAT (`CalculateMemcardChecksums`), tiempos de EXI (lectura 512 KiB/s, escritura 96,125 KiB/s, `CmdDoneLater(5000)` tras borrar/programar) |
| doldecomp/gnt4 | sin licencia | solo referencia (nombres); nada de código |

## 3. Opciones de diseño

| | A · API CARD de alto nivel sobre ficheros (como aurora) | B · SDK CARD entero + tarjeta EXI emulada (como Dolphin) | **C · SDK CARD de tp + dispositivo virtual de sectores** |
|---|---|---|---|
| Qué se escribe | ~22 funciones públicas en `port/src/os/card.c`, con sus propias reglas de errores, `CARDStat`/`CARDFileInfo` en RAM de consola | las 88 de CARD + EXIBios (sin casar) + un dispositivo EXI a nivel de órdenes y bytes, el desbloqueo con el DSP (el port no tiene DSP) | las capas de tp (Bios, Rdwr, Block, Dir, Check, Mount, Format, Open, Create, Read, Write, Delete, Stat, Net) en C del port con DP/GADDR; se sustituyen solo `__CARDStart/ReadSegment/WritePage/EraseSector/ReadStatus/ClearStatus/Unlock`, `EXIProbe/GetID/Lock/Attach` por un dispositivo sobre una imagen en memoria |
| Área de trabajo (0x8022C2C0) | no es la de la consola (o hay que rellenarla a mano) | idéntica | **idéntica** (la escribe el SDK) |
| Fidelidad de errores (BROKEN, ENCODING, NOCARD, INSSPACE, reparación de CARDCheck) | a mano, aproximada | total | total (es el código del SDK) |
| Tiempos | arbitrarios | los de Dolphin (EXI) | virtuales por orden (segmento 512 B, página 128 B, borrado 8 KiB), con los ritmos de Dolphin |
| Validación | contra Dolphin solo por comportamiento | ppcdiff del SDK + Dolphin | **ppcdiff del SDK contra el asm del DOL** (es el código del DOL) + Dolphin con la misma imagen |
| Coste | 8-10 h | 20-25 h | **13-15 h** (con las 146 del juego) |
| Windows / Vita | sin problema | sin problema, más código que mantener | sin problema: C portable, estado en RAM de consola + una imagen de 0,5-16 MB en el host; E/S de ficheros fuera de la simulación |

**Recomendación: C.** Reutiliza código CC0 que ya casa con el DOL, da la misma área de trabajo que la consola (comparable con el
hash de estado de Dolphin) y todos los mensajes de error salen solos. B no aporta nada visible al juego frente a C y obliga a
emular el desbloqueo del DSP; A obliga a reinventar la semántica que el juego sondea cada frame.

**Almacenamiento** (por encima del dispositivo, fuera de la simulación):
- **Carpeta GCI por defecto:** al arrancar se construye la imagen de forma **determinista** (cabecera con flashID y hora de
  formateo fijas → serie fija; los `.gci` en orden de nombre, bloques asignados en ese orden). Al acabar cada escritura virtual
  (`CARDWrite/Create/Delete/SetStatus` completada), se vuelca el `.gci` afectado (escritura a temporal + `rename`). Se cargan
  todos los `.gci` de la carpeta (los de otros juegos también, para la bonificación G3NJDA), como Dolphin sin «solo el juego actual».
- **`.raw` opcional** (`SCON4_TARJETA=raw:RUTA`): imagen entera compatible con Dolphin y con Nintendont.
- **Rutas:** Linux `$XDG_DATA_HOME/scon4/tarjeta/A/` (si no, `~/.local/share/scon4/…`); Windows `%APPDATA%\scon4\tarjeta\A\`
  (`SDL_GetPrefPath`); Vita `ux0:data/scon4/tarjeta/A/` (el `ux0:data/scon4` que ya usa `port/src/vita/plataforma.c`). Una sola
  carpeta para las dos versiones: los nombres no chocan (`DA-G4NJ-…` y `DA-SG4J-…`). En la Vita `sceIoRename` no sobrescribe:
  borrar y renombrar con copia `.bak`.
- **Herramienta** `scon4-core tarjeta listar|exportar|importar|convertir|crear-ref` (y su gemela independiente en Python para
  las pruebas): `.gci` ↔ `.raw`, y `convertir` G4NJDA ↔ SCON4 (gamecode, nombre, comentario, banner e icono de la versión de
  destino, suma recalculada).

## 4. Determinismo

**Lo que ve el juego** (todo reproducible con imágenes de prueba):

| Caso | Resultado CARD | G4NJDA | SCON4 |
|---|---|---|---|
| sin tarjeta | `CARDProbe` = 0 → NOCARD (-3) | «メモリーカードが差さっていません» y «このまま進めた場合セーブできません / ゲームを進めますか？» (**espera al jugador**) | lo mismo sin esperar (parche) |
| tarjeta vacía bien formateada | READY, NOFILE | sin partida: sigue (así arrancan los oráculos de Dolphin con la raw nueva) — **a medir** si pregunta «セーブデータを作成しますか？» al guardar | igual |
| llena (< 2 bloques o 127 ficheros) | INSSPACE / NOENT | «空き容量がないか…», «セーブするには最低 2 ブロック，１ファイルの空きが必要です» | en inglés |
| dañada (sumas del sistema) | BROKEN | «メモリーカードは壊れています / 初期化が必要です» → formatear | |
| codificación ANSI | ENCODING | «使用できません» | |
| partida con la suma propia mal | READY, suma ≠ | «セーブデータが壊れています» | |
| otro aparato en el puerto | WRONGDEVICE | «メモリーカード以外のものが差さっています» | |

**Modelo propuesto:**
- El dispositivo virtual completa cada orden con una **OSAlarm del port a tiempo virtual fijo**, como el DVD-stream de `ai.c`:
  lectura 512 B → 512/(512 KiB/s), página de 128 B → 128/(96,125 KiB/s), borrado de sector y fin de programación con el retardo
  fijo de Dolphin; desbloqueo y montaje con un retardo fijo. Las callbacks se llaman desde el manejador de la alarma (contexto
  de interrupción, como el SDK). Nada depende del reloj del host ni de lo que tarde el disco del host: la E/S real va después,
  fuera del tiempo virtual.
- La **hora** que el SDK escribe en el directorio (`CARDSetStatus`/`CARDCreate`: `OSGetTime`) es la virtual del port
  (01/01/2000 + tiempo desde el arranque): determinista. Si el usuario quiere la fecha real en el menú de la consola, se
  puede poner **solo al exportar** el `.gci` (decisión 5).
- **Por defecto, sin tarjeta y con la bomba nula** (`SCON4_TARJETA` sin definir = el comportamiento de hoy: `fn_80089244`
  devuelve 0 a la primera y CARD no se toca): los 75 escenarios × 4 siguen IGUAL a T5.80. **Ojo:** eso no es lo que ve ninguna
  consola; la variante fiel «sin tarjeta» (`SCON4_TARJETA=ninguna`) bloquea G4NJDA en el aviso del arranque y cambiaría los 75.
- `SCON4_TARJETA=ref`: la **tarjeta de referencia** (imagen fija generada por la herramienta: vacía, formateada en Shift-JIS,
  flashID y hora fijos, 2043 bloques como la raw nueva de Dolphin), en memoria y **sin escribir nada al host**: para los
  escenarios de tarjeta y para dar la **misma imagen** a Dolphin (copia por ejecución en `MemcardAPath`).
- Con la tarjeta del usuario, el port escribe en el log de arranque y en las grabaciones (`SCON4_PAD_RECORD`) el **hash de la
  imagen inicial**: una repetición comprueba que arranca con la misma tarjeta (o usa `ref`).
- **Rollback / red:** la imagen del host es estado fuera de la RAM de consola. Propuesta (como el netplay de Dolphin): en
  partida en red, tarjeta de sesión en memoria (copia de la del anfitrión o `ref`) que no se vuelca a disco; los cambios a la
  imagen se guardan como diario de sectores escritos por frame para poder deshacerlos. El área de trabajo y el estado del SDK
  ya están en la RAM de consola.
- **Extracción en caliente:** no se emula salvo que el usuario lo pida con un atajo del port, que entraría como un evento más
  de la entrada grabada (determinista). Prioridad baja.
- `OSResetSystem` («本体メモリーカード画面へ»): no hay menú de consola; el port acaba limpiamente o vuelve al arranque (decisión 4).
- Hace falta portar `OSGetFontEncode` (Shift-JIS en estas ISO) y la parte de SRAM que toca CARD (flashID por canal y su suma).

## 5. Oráculos y validación

1. **ppcdiff de las 146** con un modo dirigido nuevo `--mode card`: estado de la operación (`lbl_8020CD78`), bloque por canal
   (`lbl_8022C1E8`) y búfer de la partida coherentes; las CARD sustituidas por stubs con secuencias de resultados guionizadas
   (BUSY×n, READY, NOCARD, BROKEN, INSSPACE…, como `--retfix`). Las dos de SCON4 con `--version SG4JDA`. Mutaciones como en F5.
2. **ppcdiff del CARD de tp contra el asm del DOL** (0x801797EC-0x80180170) con el dispositivo como stub (como se validó `gos.c`).
   `CARDGetWorkArea`, `CARDGetSize` y `fn_8017AD68` (no están en tp) se escriben desde el asm.
3. **Referencia independiente en Python** (`tools/tarjeta.py`): formato de la cabecera (serie desde flashID + LCG), directorio y
   BAT con sus sumas (el algoritmo de Dolphin), DEntry, la suma propia del juego; comprueba las imágenes y los `.gci` del port.
4. **Dolphin** (receta de `tdol_run.sh`, perfil aislado, nunca `~/.config` ni la carpeta del usuario): con la **misma tarjeta de
   referencia** (copia por ejecución), guardar en los dos (escenario anclado) y comparar: (a) el hash de estado del área de
   trabajo tras el montaje (debe ser idéntico, es el mismo SDK sobre la misma imagen); (b) el `.gci` byte a byte **salvo** la hora
   del DEntry (+0x28; Dolphin la saca del RTC fijo + tiempo emulado, que incluye las cargas que el port no tiene) y lo que el
   juego guarde de la fecha (a localizar); (c) la imagen entera con las mismas máscaras. Luego al revés: el `.gci` de Dolphin
   cargado en el port.
   **Por qué la carpeta GCI «inventa serie y hora»:** Dolphin construye la cabecera de la tarjeta virtual en cada arranque
   (`_WRITE_MC_HEADER` está apagado, `MC_SYSTEM_AREA` no se guarda) con la hora **local del host** y una serie derivada de ella;
   el SDK la copia al área de trabajo (0x8022C2C0, .bss) y el hash diverge en el frame 18. **Contradicción a medir:** en el
   código de 2606 la raw *nueva* también toma la hora local (`GCMemcardRaw.cpp`), y T4.6 la midió reproducible; con la tarjeta de
   referencia en fichero el problema desaparece de todos modos. Además, `tdol_run.sh` llama a la raw `card_a.raw`: Dolphin solo
   la formatea en **Shift-JIS si el nombre contiene `.JAP.raw`**, así que la tarjeta de los oráculos actuales probablemente es
   **ANSI** y el juego japonés la ve como ENCODING («使用できません»), no como una tarjeta vacía. Hay que comprobarlo antes de
   usarla como referencia.
5. **Lockstep:** en cada tramo, los 75 × 4 con la tarjeta apagada IGUAL a T5.80 (obligatorio). Con `ref`, una referencia nueva de
   los escenarios de tarjeta, repetida 2 veces igual y en Linux/i686/base variable.
6. **Escenarios .pad nuevos** (padgen, anclados): arranque con `ref`, con tarjeta llena, rota, ANSI, con partida corrupta y con un
   `.gci` sintético de gamecode `G3NJDA` (solo DEntry y bloques vacíos: sin datos del 3) para la bonificación; ゲーム設定 →
   メモリーカード guardar / cargar / オートセーブ y un combate con autoguardado; つづきから con partida; las dos versiones.
   `modo_reglas_tarjeta.pad` y `sg4_…` ya recorren el menú (hoy con 5 llamadas a la bomba).
7. **Antes de portar la máquina**, el modo híbrido (`tools/pad/hibrido.patch`, ejecuta el asm sin portar con el intérprete de
   ppcdiff) con el CARD del port debajo permite medir pronto qué hace el arranque de G4NJDA con cada tarjeta.

## 6. Decisiones para el usuario

1. **¿Opción C (SDK de tp + dispositivo virtual)?** Recomendada: fiel, validable contra el DOL y Dolphin, coste medio.
2. **Tarjeta por defecto:** en el núcleo y las pruebas, apagada (bomba nula, los 75 IGUAL a T5.80); en el lanzador de juego
   (`jugar.sh`/ventana), **la carpeta GCI del usuario encendida**. Recomendado así: cumple «una opción nueva no cambia nada si no
   se activa» y el usuario guarda sin pensar. Alternativa: pasar los 75 a `ref` al cerrar F8 (más cerca de Dolphin, pero hay que
   recalibrar los guiones y rehacer la referencia).
3. **Formato:** carpeta GCI por defecto (un `.gci` por partida, se copia tal cual a `GC/JAP/Card A/` de Dolphin o a la consola con
   GCMM/Swiss) y `.raw` opcional. Recomendado: GCI, por portabilidad y porque no ata a una serie.
4. **«本体メモリーカード画面へ» (OSResetSystem):** ¿salir del juego o volver al arranque? Recomendado: volver al arranque (en la consola
   se reinicia; el usuario no pierde la sesión del port).
5. **Hora del `.gci`:** ¿hora virtual (01/01/2000 + tiempo de juego, determinista) o la real del host solo al exportar? Recomendado:
   la virtual dentro del juego y la real solo en el `.gci` volcado (no la ve la simulación).
6. **Conversión entre versiones:** ¿ofrecer `tarjeta convertir` G4NJDA ↔ SCON4? Recomendado sí, como herramienta aparte (el juego
   no lo hace solo).
7. **Las 7 de `code_801d5ed8.c`** (primitivas de depuración): ¿se portan en F8 con la tarjeta (≈ 1 h, se llegan a ver si una
   partida trae la bandera 0x40) o se quedan sin C? Recomendado: portarlas en el tramo de la máquina.
8. **Tamaño de la tarjeta virtual:** 2043 bloques (como Dolphin, para compartir la imagen de referencia) o 59/251 (las oficiales).
   Recomendado 2043 en `ref` y en la carpeta GCI (no cambia nada del juego salvo «bloques libres»).

## 7. Tramos propuestos (≤ 3 h)

| Tramo | Contenido | h | Depende de | Usuario delante |
|---|---|---:|---|---|
| T8.c1 | CARD del SDK en el port desde tp (CC0, fila de PROVENANCE) + las 3 funciones que faltan desde el asm; dispositivo virtual de sectores con OSAlarm; `OSGetFontEncode`, flashID de la SRAM; `SCON4_TARJETA=no|ninguna|ref|gci:DIR|raw:RUTA` (por defecto `no`); `tools/tarjeta.py` y la imagen `ref`; ppcdiff del SDK contra el DOL; 75 × 4 IGUAL | 3 | — | no |
| T8.c2 | Lado del juego, capa baja: memory_card.c (21), las 39 de code_8008eba0.c, los 23 auxiliares de code_80088390.c; `--mode card` de ppcdiff; modo híbrido para medir el arranque de G4NJDA con `ref`/`ninguna` | 3 | c1 | no |
| T8.c3 | La máquina: 25 estados de lógica + 27 de dibujo (con `SCON4()` en `fn_8008A09C` y `_queryContinueWithoutSaving`), camera.c (3), `fn_8000B154`, `fn_80089244` fuera de stub (solo si `SCON4_TARJETA` ≠ `no`); `code_801d5ed8.c` (7) si se decide; escenarios de arranque, guardar, cargar y autoguardado con `ref` en las dos versiones; portcov de la tarjeta al 100 % | 3 | c2 | no |
| T8.c4 | Persistencia: carpeta GCI y `.raw`, escritura atómica, rutas Linux/Windows/Vita, hash de la tarjeta en el log y las grabaciones, `scon4-core tarjeta …` (listar, exportar, importar, convertir); imágenes de error (llena, rota, ANSI, partida corrupta, G3NJDA sintético) y sus escenarios | 2,5 | c3 | no |
| T8.c5 | Dolphin: tarjeta de referencia en Dolphin (aclarar la raw ANSI y la hora local), hash del área de trabajo, `.gci` byte a byte con máscaras; **sesión con el usuario**: guardar en el port y cargar en Dolphin y al revés, つづきから, autoguardado, avisos de SCON4; decisión final de la tarjeta por defecto | 2-3 | c4 | **sí** (guardar y cargar) |

Total ≈ 13,5-14,5 h. c1 se puede adelantar en paralelo al sonido (no comparte ficheros); c2-c3 no tocan el combate.

## 8. Riesgos y lo que no se ha averiguado

- **Qué hace G4NJDA en el arranque** sin tarjeta y con una vacía (¿espera al jugador?, ¿cuántos frames consume el bucle de
  `fn_8009BA2C`?). Cualquier tarjeta «de verdad» cambia los frames del arranque, por eso la bomba nula por defecto. Se mide en c2
  con el híbrido y en c5 con Dolphin.
- **La tarjeta de los oráculos de Dolphin** (`card_a.raw` sin `.JAP`) seguramente es ANSI → el juego no la ve como vacía; y la
  contradicción de la hora local en la raw nueva de 2606 frente a la reproducibilidad de T4.6 (§5.4). Sin verificar (no se podía
  ejecutar Dolphin en este tramo).
- **Campos de fecha dentro de la partida:** no localizados; si el juego guarda fechas (`OSTicksToCalendarTime`, p. ej. en récords),
  el `.gci` del port y el de Dolphin diferirán ahí y hay que enmascararlos.
- **Interacción con otros ficheros de la tarjeta:** la bonificación G3NJDA hace que el contenido entero de la carpeta del usuario
  entre en la simulación; sin datos reales de GNT3 para probar (el `.gci` sintético basta para la bandera). La bandera 0x80 de la
  partida (la otra condición de `fn_8009B90C`) no se ha localizado.
- **`lbl_80224B58+0x20`** (condición del autoguardado): quién la pone a 1 no se ha seguido.
- **Rollback:** la imagen del host fuera de la RAM de consola necesita diario o tarjeta de sesión; no se ha medido el coste.
- **Consola real:** el intercambio por `.gci` depende de herramientas de terceros (GCMM/Swiss); una `.raw` volcada de una tarjeta
  física no sirve en otra (la serie va atada al flashID de esa tarjeta: VerifyID → BROKEN). Los atributos de permiso que pone el
  juego (copiar/mover) no se han mirado.
- **Vita:** E/S de 16 KiB por guardado, despreciable; la imagen de 2043 bloques son 16 MB de RAM: en la Vita, mejor 251 bloques
  (2 MB) o construirla dispersa.
- Usuario: la carpeta `GC/JAP/Card A/` de su Dolphin está **vacía** (y la de USA también): no hay partidas suyas que importar.
