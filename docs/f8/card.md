<!-- RKO (15/11/26 15:43) — T8.4: la tarjeta de memoria en el port, por debajo del juego (el CARD del SDK, la tarjeta virtual, SCON4_TARJETA) -->
# F8 · La tarjeta de memoria en el port (T8.4-)

Plan en la ADR 007 (decisiones 12-15); inventario en `docs/f8/tarjeta.md`. Datos de trabajo en `build/t84/`. En T8.4 **el juego todavía no
usa la tarjeta** (sus 146 funciones llegan en T8.5-T8.6): se prueba con la API del SDK directamente.

## 1. El interruptor: `SCON4_TARJETA`

| Valor | Qué hace |
|---|---|
| sin definir o `no` | **lo de siempre**: la «bomba nula» (`fn_80089244` devuelve 0 a la primera), nada del CARD se toca; el lockstep es igual a T5.80 (`lockstep.sh` quita la variable) |
| `ninguna` | sin tarjeta, como una consola de verdad (el SDK ve NOCARD) |
| `ref` | la **tarjeta de referencia**, en memoria y sin escribir nada al host: 2043 bloques, Shift-JIS, flashID «SCON4 REF 01», hora de formateo 0, DTV 0x0002 (NTSC-J) |
| `gci:DIR` | una carpeta de `.gci` (como Dolphin), cargada al arrancar |
| `raw:RUTA` | una imagen entera (`.raw`), cargada al arrancar |

Lo que se escribe se queda en memoria: la persistencia atómica en el host es de T8.7. Un valor mal escrito sale con 2.

## 2. El CARD del SDK (`port/src/os/card/`, `port/include/os/card.h`)
- <!-- RKO (24/11/26 16:12) — T8.26: corregido (portcov da 83/88) -->**83 de las 88 funciones** del CARD del DOL (0x801797EC-0x80180170) con C (las 5 de `CARDUnlock.c` no: las sustituye la tarjeta virtual): 81 desde tp (CC0), un fichero por TU del DOL, con las llamadas y lo
  metido en línea como el DOL; las 7 bajas son el dispositivo (§3). Las «3 que tp no trae» sí estaban con otro nombre
  (`CARDGetWorkArea` = CARDGetEncoding, `CARDGetSize` = CARDGetMemSize, `fn_8017AD68` = OnReset).
- **ppcdiff:** 1000 casos por función, 0 DISTINTOS en todas (CARDInit, tras el arreglo del revisor; `__CARDFormatRegionAsync` solo difiere en
  el registro DTV, que el intérprete lee a 0). 11 funciones tienen poca cobertura de ppcdiff (VerifyID/Dir/FAT, `__CARDVerify`, Retry,
  CARDCheckExAsync): las cubre `test_card` con imágenes dañadas a propósito.
- **`OSInitAlarm` es ahora una no-operación** (como en la consola tras OSInit); `gos_init` vacía la cola con `alarm_reset()`. Así
  `CARDInit` la llama como el asm y ninguna función del SDK que se porte después puede vaciar la cola con alarmas armadas.
- Callbacks como en aram.c (punteros del host en la API, GFNU/GFNCALL en la RAM de consola); la hora, como el asm: OSGetTime virtual entre el
  reloj de bus / 4.

## 3. La tarjeta virtual (`port/src/os/card_dispositivo.c`, `tarjeta.c`, `sram.c`)
- Un **aparato EXI a nivel de órdenes** (las de la tarjeta de Dolphin: 0x00 id, 0x52 leer, 0x81, 0x83 estado, 0x85 fabricante 0xC221, 0x89,
  0xF1 borrar, 0xF2 programar) sobre un EXI mínimo con su estado en el `Ecb` del DOL (0x8024A3B0); el del aparato, en GOS_STATE
  0x480-0x4FF. Las 7 funciones bajas del CARD (`__CARDStart`, `ReadSegment`, `WritePage`, `EraseSector`, `ReadStatus`, `ClearStatus`,
  `Unlock`) y `EXIProbe/GetID/Lock/Attach`. Hacerlo por órdenes dejó funcionando sin casos especiales el Retry y la lectura del fabricante.
- **Tiempos virtuales** (los de Dolphin, `EXI_DeviceMemoryCard.cpp`, solo leído: 926 y 4937 ciclos por byte y 5000 de fin de orden, entre 12):
  lectura de segmento de 512 B, 39 509 ticks; página de 128 B, 52 661 + 417; borrado de sector, 417; desbloqueo, 81 000 (2 ms, **estimación**:
  Dolphin arranca la tarjeta desbloqueada). Fin con OSAlarm, rearme atómico, en contexto de interrupción.
- **La SRAM** (`Scb`, el flashID que hace válida la serie de la tarjeta, como `SetCardFlashID` de Dolphin) y **`OSGetFontEncode`**
  (Shift-JIS), desde el asm (`__OSUnlockSram` difiere de tp).
- **Errores reales:** sin tarjeta → NOCARD, otro aparato → WRONGDEVICE, cabecera dañada → BROKEN, formateada en ANSI → ENCODING, sacarla
  montada → callback de extracción.

## 4. `tools/tarjeta.py`
`ref` (genera la imagen de referencia), `construir` (una imagen desde una carpeta `.gci`), `listar` y `comprobar` (cabecera, directorio,
FAT, sumas; elige la copia vigente por el checkCode mayor, como el SDK). Su imagen `ref` y la de una carpeta GCI son **iguales byte a byte** a
las que construye el C.

## 5. Validación
- `test_card` (A, B y R): montar con desbloqueo, crear (y sus errores), escribir y leer, Get/SetStatus, abrir/cerrar/NOFILE, CARDCheck (que
  repara una copia dañada del directorio o de la FAT y libera un bloque huérfano), llenar (INSSPACE, NOENT), borrar, formatear y remontar, los
  permisos GLOBAL/COMPANY/PUBLIC, un borrado que falla siempre (3 intentos e IOERROR). **Dos pasadas iguales byte a byte** (imagen, área de
  trabajo y las horas virtuales de 140 callbacks). `test_tarjeta` (horas exactas de cada orden, errores) y `tools/test_tarjeta.py`.
- Mutaciones: A 16/21, B 22/22, R 9/10 (la que falta, en `__CARDAllocBlock`, es equivalente).
- **Sin variable:** regresión 75 × 4 al cierre (§6); vscom con `ref`, `ninguna` y `gci:` da el mismo SCON4_PAD_LOG que sin variable (el juego
  aún no toca la tarjeta).

<!-- RKO (15/11/26 16:42) — T8.4: resultados del cierre -->
## 6. Resultados del cierre (15/11/26)
- **Regresión 75 × 4 sin la variable** (de 8 en 8, ≈ 58 min de reloj): **75 IGUAL, 0 DISTINTO**; sin0 75/75 (byte a byte), sin 75/75,
  nulo 75/75, ven 75/75 frente a T5.80, con las mismas `--unimpl-portadas` de siempre (el arranque del juego no llama a nada del CARD/EXI
  que haya pasado a tener C).
- ctest 87/87 (linux-gcc) y 102/102 (linux-gcc-ventana); `tools/check.sh` OK (con UBSan: obligó a dar alineación 4 a `CardS64`/`CardU64`,
  como en la consola, donde `CARDID.formatTime` está en +12). Commit 4d6dfba.


<!-- RKO (16/11/26 16:09) — T8.5: la capa baja del código de tarjeta del juego -->
## 7. T8.5: la capa baja del juego (16/11/26)
Datos de trabajo en `build/t85/` (informes de A, B y R en `build/t85/orq/`).
- **82 funciones del juego con C del port** (15 900 B): las 21 de `memory_card.c` (TU nueva, `Matching`: la capa fina sobre el CARD, que
  guarda el resultado por canal), 22 auxiliares de `code_80088390.c` (cabecera del fichero, TPL del banner y del icono, envoltorios con
  reintento, `CARDProbeAndSet[2]`, la suma propia `fn_8008D480`, la serie `fn_8008D504`) y las 39 que faltaban de `code_8008eba0.c` (sondeo e
  inicio, búsqueda de la partida, lectura con suma, la bonificación G3NJDA, el cursor de las preguntas, el dibujo de los mensajes). **Siguen
  sin C** la bomba `fn_80089244` y los 52 estados de la máquina (T8.6). Ninguna de las 82 la alcanza un escenario con la tarjeta apagada.
- **ppcdiff:** 0 DISTINTOS en las 82, cobertura del 100 % (salvo un `b` muerto de `fn_8008F288`); el revisor repitió las 89 órdenes con el
  árbol integrado. **Mutaciones:** A 54/55, B 119/122 (las que no salen son equivalentes), R 12/13 en las ramas de error.
- **El modo dirigido `--mode card` de ppcdiff** (docs/ppcdiff.md, «T8.5»): monta el estado de la operación, el bloque por canal, los
  CARDStat/CARDFileInfo y los búferes de la partida coherentes, y sustituye el CARD por stubs con **guiones de resultados** (BUSY × n, READY,
  NOCARD, BROKEN, INSSPACE…). Sin él, las mutaciones de las ramas de error no se detectan.
- **El arranque, medido en el modo híbrido** (la bomba y la máquina interpretadas desde el asm, sobre el CARD del port):

  | Caso | Vueltas de `fn_8009BA2C` | Estados / mensajes | ¿Espera al jugador? | Título |
  |---|---|---|---|---|
  | G4NJDA y SG4JDA con `ref` | 7 | 0, 1, 2, 4, 5, 6, 23; ningún mensaje (luego «チェック中です…» / «Checking data…» en `fn_8009B90C`, 6 vueltas) | no | frame 88 (73 con la bomba nula) |
  | G4NJDA con `ninguna` | ∞ | 30 sondeos y el estado 21 «メモリーカードが差さっていません» | **sí** | — |
  | G4NJDA con `ninguna` + A, ↑, A | 176 | 21 → 11 «ゲームを進めますか？» (el cursor empieza en «いいえ») → 23 | sí | frame 282 |
  | SG4JDA con `ninguna` | 37 | «Memory Card is not inserted» y «continue without saving?», un frame cada uno | **no** (el parche de SCON4) | frame 143 |

  Dos pasadas iguales (área de trabajo D7CDA86F con `ref`, 159D9DC5 sin tarjeta); con el C de B dentro, igual que el asm interpretado.
- **El juego espera sondeando `CARDGetResultCode`** en un bucle sin tocar las interrupciones (montar, guardar el estado, borrar, crear,
  comprobar, formatear y leer/escribir con el bit 1); en el port el tiempo virtual no avanzaba y el arranque se colgaba. Ahora un sondeo que
  da BUSY gasta los busy ticks de una espera activa (`gos_espera_activa`), como el resto del CARD al rehabilitar interrupciones; el
  revisor dejó **una sola lectura** del resultado (como el asm) con su prueba.
- **El CARD/EXI del port se enlaza entero** en `scon4-core` (`-Wl,--undefined=`): lo que el C del juego no nombraba se quedaba en el stub
  débil.
- Pendientes de T8.4 cerrados: una sola alarma de vencimiento (`card_alarma_vencimiento`); `DCStoreRange` (sin caché: nada), `DSPInit`
  (como el asm, sin manejador) y `OSRegisterVersion` (OSReport, mudo) con C. **`OSRegisterVersion` la alcanza el arranque de los 75: entra
  en `--unimpl-portadas`** (`AIInit,AISetDSPSampleRate,ARAlloc,ARInit,ARQInit,OSRegisterVersion`).
<!-- RKO (16/11/26 17:09) — T8.5: resultados del cierre -->
- **Cierre:** regresión 75 × 4 sin la variable (de 8 en 8, ≈ 59 min): **75 IGUAL**, sin0 75/75 (byte a byte), sin, nulo y ven 75/75 frente a
  T5.80. Los dos DOL OK; ctest 87/87 y 102/102; `tools/check.sh` OK. Portcov: **85,0 % del DOL** y 97,8 % del juego. Commit 2bbedea.

<!-- RKO (16/11/26 18:36) — T8.6: la máquina de guardar y cargar -->
## 8. T8.6: la máquina de guardar y cargar (16/11/26)
Datos de trabajo en `build/t86/` (informes de A, B, C y R en `build/t86/orq/`).
- **64 funciones del juego con C del port** (≈ 18 KB): los 25 estados de lógica y la bomba `fn_80089244` (A); los 25 de dibujo,
  `fn_8008A054`, `language_related_print`, `camera.c` (la partida leída → la memoria del juego y al revés), `save_data.c` (las opciones
  guardadas) y las 7 primitivas de depuración de `code_801d5ed8.c` (B). **El código del juego queda al 100 % en C salvo el vídeo** (las 89
  del reproductor HVQM4, `set_system_message_type` incluida). Portcov: 85,9 % del DOL, 99,0 % del juego.
- **La bomba sin la tarjeta** devuelve 0 a la primera sin tocar nada (`gos_tarjeta() == 0`), como el stub: entra en `--unimpl-portadas`
  (`AIInit,AISetDSPSampleRate,ARAlloc,ARInit,ARQInit,OSRegisterVersion,fn_80089244`). Las dos tablas de estados se recorren con GFNCALL
  sobre la propia tabla de la RAM de consola, como el asm.
- **SCON4:** `if (SCON4())` en `fn_8008A09C` y `_queryContinueWithoutSaving` (el cursor, la espera de 0x14 frames y `MsgMoveCursor`). Medido en el
  híbrido y comprobado en el asm (R): el parche del **21** solo actúa con la bandera 0x20, que pone el arranque (desde el menú, el 21 espera
  igual que en GNT4); los del **11 y el 12** son incondicionales (en SCON4 no esperan nunca); el 13, 14, 16 y 19 esperan en las dos.
- **ppcdiff:** 0 DISTINTOS en las 64 (A con 3000 casos por función y un módulo primo por campo dirigido; `--version SG4JDA` en las que
  cambian). **Mutaciones:** A 64/66, B 78/82 (las que faltan, equivalentes o inalcanzables).
- **`OSResetSystem`** (la opción «本体メモリーカード画面へ»): de momento **acaba el port limpiamente con el código 5** y un mensaje (antes se
  colgaba en el `for (;;)` de detrás). Volver al arranque sin cerrar la ventana es de T8.7.
- **Los escenarios con la tarjeta encendida** (C, `tools/pad/tarjeta_{g4,sg4}_*.pad`, 18; y 2 de R): arranque con `ref` y con `ninguna`, guardar y
  cargar desde ゲーム設定 → メモリーカード, autoguardado, y con imágenes de error generadas (rota, ANSI, llena, partida mala, con partida y la
  bonificación G3NJDA). **Oráculo:** el modo híbrido con la máquina interpretada desde el asm, dos veces igual. **El port con el C final: 18/18
  IGUAL** (frames, hash por frame de .data..bss y del montón, anclas, área de trabajo, partida e imagen de la tarjeta). Batería:
  `build/t86/c/bateria.sh BIN SALIDA [--hib] [--solo …] [--imagen]`; referencia en `build/t86/c/ref`.
- **El autoguardado** salta al salir de GAME_Battle (m_game.c), no al acabar el combate, y solo si la partida ya existe (+0x20 ≠ 0).
- **La depuración, en contexto** (R, `tools/pad/tarjeta_{g4,sg4}_depuracion.pad`): una partida con la clave de `lbl_80276950` en los 16
  primeros bytes pone el nivel de depuración a 1 y el juego dibuja su HUD de depuración cada frame (6 de las 7 primitivas); 693 frames iguales
  al híbrido. Su referencia, con los `HSD_Perf*` fuera del híbrido (leen `mftb`); el híbrido no ve lo que el asm escribe directo en el
  WGPipe, así que el dibujo de esas 7 lo valida ppcdiff `--fifo`.
- **Inalcanzables** (solo ppcdiff, al 100 %): los estados 3 (ninguna operación sin la bandera 0x80), 8 y `language_related_print` (n = 0 en
  todos los llamadores), 20 (nadie pone 0x20000), 22 (nadie pide 0x16) y 24.
<!-- RKO (16/11/26 19:48) — T8.6: resultados del cierre -->
- **Cierre:** regresión 75 × 4 sin la variable (de 8 en 8, ≈ 59 min): **75 IGUAL**, sin0 75/75 (byte a byte), sin, nulo y ven 75/75 frente a
  T5.80, con `fn_80089244` en `--unimpl-portadas`. Los dos DOL OK; ctest 87/87 y 102/102; `tools/check.sh` OK. Commit 6ca0fa3.

<!-- RKO (17/11/26 15:35) — T8.7: las partidas en el disco -->
## 9. T8.7: las partidas en el disco (17/11/26)
Datos de trabajo en `build/t87/` (informes de A, B, C y R en `build/t87/orq/`).
- **Encendida al jugar** (decisión del usuario «Valores por defecto»): sin `SCON4_TARJETA` y con la ventana **visible**, la tarjeta es
  `gci:` de **`$XDG_DATA_HOME/scon4/tarjeta/A/`** (si no, `~/.local/share/scon4/tarjeta/A/`), creada si no existe; en la Vita
  `ux0:data/scon4/tarjeta/A/` con 251 bloques; en Windows `%APPDATA%\scon4\tarjeta\A\`. Sin ventana o con la oculta (ctest, lockstep,
  baterías), apagada como siempre; `SCON4_TARJETA=no` la apaga también al jugar (`gos_tarjeta_arranque`, como `gos_sonido_arranque`).
- **Escritura al disco** (`gci:` y `raw:`): al acabar cada operación del CARD que cambia la imagen (crear, escribir, borrar, SetStatus,
  formatear; renombrar, por diferencias), el `.gci` de cada fichero cambiado con el nombre de Dolphin (`DA-G4NJ-NARUTO4_DATA_sys.gci`) o la
  `.raw` entera. **Atómica**: temporal + fsync + `rename` + fsync de la carpeta (Windows `MoveFileEx` y Vita con `.bak`, escritas sin probar).
  Un fichero borrado pasa a `X.gci.deleted` (como Dolphin). Un fallo de E/S solo avisa y se reintenta. **Nunca a medias** (R): si el port
  sale con una operación del CARD en curso (tope de frames, reinicio, cerrar la ventana durante «セーブ中»), no se vuelca y queda la última
  operación completa. Una carpeta o `.raw` sin permiso de escritura es de solo lectura.
- **Un `.gci` malo en la carpeta por defecto** (corto, repetido, más de 127…) se salta con un aviso, como Dolphin, y se queda intacto (R);
  con `gci:` explícito, el error de siempre (sale con 2).
- **La huella de la tarjeta** («no», «ninguna» o `fnv=…`) va en el registro de arranque y en las grabaciones (`# tarjeta: …` en
  `SCON4_PAD_RECORD` y en el atajo grabar); al reproducir con otra tarjeta, un aviso.
- **`scon4-core tarjeta listar|exportar|importar|convertir|crear-ref`** (B) y su gemela en `tools/tarjeta.py`, iguales byte a byte.
  `exportar` pone la hora real del host en el `.gci` exportado (solo ahí: decisión 14); `convertir` pasa una partida G4NJDA ↔ SCON4 leyendo
  de la ISO de destino el nombre, la cabecera, el banner y el icono, y rehace el bloque 0 como el juego (igual byte a byte al que escribe el
  juego de destino; la suma propia, recalculada). Las imágenes de error de T8.6 salen de `tools/tarjeta.py imagen` (iguales byte a byte).
  **La partida de SCON4 trae todo desbloqueado**: convertida a GNT4, el menú principal tiene más filas.
- **Volver al arranque** (C, `port/src/core/reinicio.c`): cualquier `OSResetSystem` (el «本体メモリーカード画面へ» del estado 11, que solo
  sale con una tarjeta puesta; o B+X+START) reinicia la simulación **dentro del proceso, sin cerrar la ventana**: se abandonan las
  corrutinas, la RAM de consola vuelve a la del arranque en frío (byte a byte), se repone el SO y los estáticos del juego
  (`tools/estado_host.tsv`) y se conservan la tarjeta (volcada antes), la ARAM y el reloj virtual, como la consola. `OSGetResetCode` da
  código | 0x80000000. Con una tabla de mando, los frames siguen contando y queda `# REINICIO` en `SCON4_PAD_LOG`. 8 reinicios seguidos sin
  fugas (R).
- **Escenarios:** `tarjeta_{g4,sg4}_cargar.pad` y `tarjeta_g4_convertida.pad` (B: guardar en una ejecución y cargar en otra; el autoguardado
  llega al disco; la partida convertida carga), `tarjeta_g4_reinicio{,_partida}.pad` (C). Baterías en `build/t87/b/` y `build/t87/c/`, dos
  pasadas iguales; la de T8.6 sigue 18/18.
<!-- RKO (17/11/26 16:33) — T8.7: resultados del cierre -->
- **Cierre:** regresión 75 × 4 sin la variable (de 8 en 8, ≈ 56 min): **75 IGUAL**, sin0 75/75 (byte a byte), sin, nulo y ven 75/75 frente a
  T5.80 (la ventana oculta deja la tarjeta apagada). ctest 93/93 y 108/108; `tools/check.sh` OK; `estado_host` PASA. Commit 155f9f1.

<!-- RKO (18/11/26 19:57) — T8.8: la tarjeta frente a Dolphin y con el usuario: LA TARJETA, CERRADA -->
## 10. T8.8: el port frente a Dolphin y la sesión con el usuario (18/11/26)
Datos de trabajo en `build/t88/` (informes de A, B y R en `build/t88/orq/`; la sesión en `build/t88/orq/sesion/`). **El código del port no
cambió en este tramo.**
- **Dolphin con la misma tarjeta** (A, Dolphin 2606 sin ventana y con perfil aislado; T-DOL anclado con la misma semilla): con la `ref` y el
  mismo guion de guardar, **las dos `.raw` de 16 MiB salen iguales byte a byte** salvo tres campos explicados y las sumas que los cubren:
  la hora del DEntry (+0x28: virtual en el port, RTC + tiempo emulado en Dolphin), **partida+0xB0** (el modo de sonido de `OSGetSoundMode`:
  0 en el port, cuya SRAM empieza a cero; 1 estéreo en Dolphin; el juego lo reescribe al cargar) y **partida+0x1604** (un contador de
  frames que nadie lee: en G4NJDA, Dolphin suma los frames de los vídeos). **El área de trabajo del CARD (0x8022C2C0) es idéntica** tras el
  montaje. Cada ancla cae a la misma distancia en frames en los dos.
- **Lo que T8.0 dejó abierto** (tarjeta.md §5.4): **no hay raw ANSI**; Dolphin pone la región en el nombre (`card_a.raw` → `card_a.JAP.raw`)
  y la formatea en Shift-JIS; la hora de formateo es la local del host en segundos desde 2000 y el flashID «DOLPHINSLOTA». La `ref` del port
  sirve como `MemcardAPath` si se llama `*.JAP.raw`.
- **Modo carpeta GCI de Dolphin:** `GCIFolderAPath=DIR` usa `DIR/JPN`; `GCIFolderAPathOverride=DIR`, la ruta tal cual. Inventa la cabecera
  en cada arranque (por eso su área de trabajo no se parece) y escribe el `.gci` ≈ 1 s después de la última escritura y al parar, **sin
  rename atómico**: el port y Dolphin no deben abrir la misma carpeta a la vez. Al solo cargar, ninguno de los dos reescribe el `.gci`.
- **Las partidas pasan en los dos sentidos**, en raw y en carpeta GCI, en G4NJDA y en SG4JDA, y la convertida GNT4 → SCON4 la cargan los dos.
- **La sesión con el usuario** (lanzadores `build/t88/orq/sesion/{preparar,port,dolphin}.sh` y `GUIA.md`: una carpeta GCI de la sesión
  compartida, el port con ventana y Dolphin 2609 con su interfaz y perfil aislado, un cerrojo por PID): **los nueve pasos, bien.**

  | Paso | Resultado |
  |---|---|
  | 1. Guardar en el port (GNT4) | sin avisos al arrancar; el `.gci` en el disco (2 bloques, suma bien, hora virtual) |
  | 2. Cargar en Dolphin y guardar | salieron los valores del port, sin avisos; Dolphin guardó con su hora real |
  | 3. Volver al port | el cambio hecho en Dolphin, cargado sin error |
  | 4. つづきから | no hace nada ni en el port ni en Dolphin (la partida no tiene progreso de historia): igual |
  | 5. Autoguardado | «セーブ中です» sin preguntar al salir del VS COM; la partida, al disco |
  | 6. SCON4 | guardada en el port y cargada en Dolphin sin avisos; la de GNT4, intacta |
  | 7. Sin tarjeta | SCON4: los avisos del arranque pasan solos y el del menú espera; GNT4 se para y pregunta con dos opciones |
  | 8. Tarjeta llena | 本体メモリーカード画面へ → **el juego vuelve a arrancar en la misma ventana** → はい → título; la imagen, intacta |
  | 9. Convertir | la partida de GNT4 convertida a SCON4 carga en el port y en Dolphin con sus valores |
- **Observaciones de la sesión:** con オートセーブ あり, el juego **guarda solo al cambiar opciones** (en el port y en Dolphin: «Wrote save
  contents to GCI Folder»). En ゲーム設定 → サウンド no se distingue la opción elegida (ステレオ/モノラル, あり/なし), **también en Dolphin**:
  es el juego, no el port. Sin pasar por el título, el mando necesita START para unirse antes de contestar el aviso.
- **El modo de sonido** (R, desde el asm): el port enseña モノラル y no lo puede cambiar (SRAM a cero; `OSSetSoundMode` en stub;
  `sndOutputMode` sin efecto en el shim). Arreglo propuesto para un tramo de sonido (cambia el lockstep): la SRAM inicial con el bit de
  estéreo, como Dolphin, y un `OSSetSoundMode` que la escriba sin guardarla entre ejecuciones.

**La tarjeta de memoria queda cerrada (T8.4-T8.8).**

## Pendientes (tras la tarjeta)
- **`OSGetFontEncode` tiene C también sin la variable:** el juego la llama en `fn_8007B890` (la fuente del sistema). Ningún escenario de los
  75 la alcanza; fuera de ellos ahora da Shift-JIS (lo fiel) en vez del 0 del stub.
- Con la tarjeta, `OSRegisterResetFunction` sigue como stub (su cola cambiaría el hash de .bss de los 75). El bit 0x40 de la SRAM («al
  menú») no se modela; el banco de la Vita no tiene el bucle del reinicio. <!-- RKO (17/11/26 15:35) -->
- No modelados: la espera de 300 ms del sondeo (0x800030C0), las máscaras de interrupción del EXI, el RTC (la SRAM no se guarda entre
  ejecuciones) y el `scramble` del desbloqueo real. Con Dolphin (T8.8): su montaje no desbloquea y tarda 81 000 ticks menos.
- (Hechos en T8.5 y T8.6: la alarma unificada; la bomba y los 52 estados.) `fn_80089374` compara pocos casos completos en ppcdiff (236 de
  1000: el TPL sale al azar). <!-- RKO (17/11/26 15:35) -->Tras T8.7: las
  imágenes de prueba dependen de su `chmod a-w` (un modo `raw-ro:` explícito sería más robusto); `exportar`/`importar` sobrescriben sin
  avisar; el volcado hace la E/S en la pila de la corrutina del juego (mejor `gos_host_call`); `SCON4_FRAMEDATA` vuelve al frame 0 tras un
  reinicio; Windows y la Vita, sin compilar. **Ojo:** con `XDG_DATA_HOME` definido, un `--ventana` visible escribe en la carpeta real.
