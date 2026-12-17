<!-- RKO (30/09/26 21:50) — T5.44b -->
# Validación diferencial y frontera estática

Dos herramientas para portar más deprisa (T5.44b):

- **`tools/ppcdiff.py`**: ejecuta el asm original de una función frente a su C del port y compara lo que hacen.
  Sustituye a la mayoría de las verificaciones «leyendo el asm».
- **`tools/callgraph.py`**: frontera estática (qué hay que portar a continuación y cuánto ocupa), registros de
  argumento de cada función y comprobación de prototipos.

## `tools/ppcdiff.py FUNC`

```
tools/ppcdiff.py seq_opcode_group_22            # grupo de la VM: todos los subopcodes
tools/ppcdiff.py fn_80030E48 --cases 2000 -v    # función normal; -v lista lo no cubierto
tools/ppcdiff.py FUNC --list                    # solo los callees sustituidos (? = argumento que el callee no lee)
tools/ppcdiff.py FUNC --tu copia_mutada.c       # otra versión de la TU (pruebas de mutación)
tools/ppcdiff.py fn_8001DE8C --mode chr -v      # modo dirigido: estructuras coherentes (ver «Modos dirigidos»)
tools/ppcdiff.py HSD_MtxInverseConcat --alias   # T5.49: a veces un puntero repite otro (ramas «dest == src»)
tools/ppcdiff.py fn_80073F1C --tu src/game/modeldyn.c --mode dyn        # T5.51: estado de hueso de modeldyn
tools/ppcdiff.py GXLoadTlut --tu port/src/os/gx.c \
    --poke lbl_80245800+0x4CC:__GXDefaultTlutRegionCallback:8           # T5.51: palabra fija en 7 de cada 8 casos
tools/ppcdiff.py FUNC --arg flags:10 --arg 0:lbl_80245800               # T5.51: argumentos fijos
tools/ppcdiff.py fn_800380BC --mode team -v                             # T5.53: listas de equipo
tools/ppcdiff.py FUNC --retfix fn_8002B498:1:4                          # T5.53: retorno fijo de un stub
tools/ppcdiff.py FUNC --hard-floats --strict-nan                        # T5.53: floats de mantisa completa, NaN estrictos
tools/mut.py FUNC --tu src/game/x.c "a - b" "a + b" -- --mode gen       # T5.53: prueba de mutación
```

<!-- RKO (04/10/26 09:54) — T5.53 -->
Las novedades de T5.53 (modos team, col, bytecode, vmchr, gen y ptcl; `--retfix`, `--strict-nan`, `--hard-floats`,
`--logs`, `--mode-opt`, `--poke @FICHERO`, más de 8 argumentos float y `tools/mut.py`) están en «Cambios de T5.53», al final.

<!-- RKO (03/10/26 17:14) — T5.51 -->
Las opciones `--poke` y `--arg` se explican en «Memoria y argumentos fijos», y el modo `dyn` en «Modos dirigidos».

Requisitos: el port compilado (`build/port-linux-gcc`) y la ISO en `orig/G4NJDA/G4NJDA.iso`. Si se cambia C que
no es la TU bajo prueba (por ejemplo `seq_main.c`), hay que recompilar el port antes, porque se enlaza con
`libscon4_game.a`.

**Qué hace, por caso:**

1. Parte de la memoria de consola con el DOL cargado. Rellena `.bss` y la zona de pruebas (0x80A00000-0x80E00000)
   con palabras «punteriles» deterministas: enteros pequeños, punteros a la zona de pruebas, floats sencillos,
   constantes con las que compara el asm de la función y algo de ruido.
2. **Asm**: lo ejecuta el intérprete Gekko (`tools/ppcdiff/ppc_interp.c`), que lee las instrucciones de la propia
   memoria. La coma flotante usa `guest/ppcfp.h`, la misma semántica que el C del port.
3. **C**: la función del port, compilada aparte con `-aux-info` para sacar los prototipos.
4. **Callees.** Los llamados directamente por la TU se sustituyen en los dos lados por stubs deterministas: en C,
   envoltorios `-Wl,--wrap`; en el asm, el gancho del intérprete. Los stubs registran la llamada y devuelven el mismo
   valor (enteros, floats o bloques nuevos de datos). El resto se ejecuta de verdad: en C, el del port; en el asm,
   su asm.
   - Esto incluye `SEQ_RegCMD1/2`, `SEQ_RegGP`, `TCGRead*` y las funciones de la TU.
   - Las de libc (memcpy, strlen…) se ejecutan con el asm de MSL.
   - Los stubs UNIMPL del port se emulan en el asm devolviendo 0.
5. **Compara**:
   - el retorno;
   - la secuencia de llamadas a stubs, solo con los argumentos que el callee lee según `callgraph argregs`;
   - los stubs UNIMPL alcanzados;
   - las salidas `T**`;
   - toda la MEM1 escrita, salvo la pila del intérprete.

**Grupos de la VM.** Se detectan por el nombre (`seq_opcode_group_XX`, `SEQ_Cmd*`). El caso de prueba incluye:
- `_SEQ_T` coherente, con 3 hilos, registros, pila y script;
- una palabra de opcode con el subopcode recorrido de 0 al último de la tabla de salto (+1 para el default);
- descriptores de operando aleatorios: registros del hilo, globales, `[reg + imm32]` y especiales definidos de
  RegGP;
- palabras en línea.

**Cómo leer la salida:**

| Categoría | Significado |
|---|---|
| iguales | mismo comportamiento |
| fallan los dos | una entrada aleatoria lleva a un puntero inválido en los dos lados (caso perdido, no es error) |
| ventana (solo C) | el C comprueba con `DP`/`GADDR` un valor que el asm no desreferencia (o no en esa rama): el port es más estricto a propósito. `--strict-dp` lo cuenta como distinto |
| ventana (solo asm) | el asm lee una dirección basura que en el proceso del port está mapeada (heap del host) y el C la lee sin `DP`: artefacto de las entradas |
| subopcodes inexistentes | el asm devuelve el mismo pc; el port avisa con `SEQ_CASE_UNIMPL` y devuelve NULL (convención) |
| **DISTINTOS** | retorno, llamada, salida o memoria distintos: hay que mirarlo |
| no soportados | el intérprete no conoce una instrucción (solo `rfi`/`mfsr` del arranque del SO en todo el DOL) |
| cobertura | instrucciones de la función ejecutadas por algún caso; con `-v`, los rangos sin cubrir |

**Convenciones de la comparación:**
- Los punteros a la pila (host en C, pila del intérprete en el asm) se comparan como marca, sin contenido.
- Los datos estáticos o el heap del host (literales del port) casan con cualquier valor.
- Un NaN casa con cualquier NaN. En memoria, con `--strict-nan` (T5.53), solo si difieren como mucho en el signo y en el
  bit de NaN silencioso: así -1 frente a -2 en un campo entero ya no pasa.
  <!-- RKO (14/10/26 21:27) — T5.64 --> Desde T5.64, con `--strict-nan` también casan así los argumentos float que van a un stub o a un
  callback y el retorno float (antes, `same_val` dejaba casar cualquier NaN con cualquiera). Sin la opción, nada cambia.

**Pruebas de mutación** hechas al montarla:
- `fn_80030E48`: el fichero extra 0x29 → 0x2A y `mode >= 6` → `mode > 6`.
- Las dos se detectaron.

**Limitaciones:**
- Punteros a la pila pasados a stubs: solo se compara que lo sean, no a qué apuntan.
- Argumentos de 64 bits y structs por valor: no se soportan (el script avisa).
- Más de 8 floats: soportados desde T5.53 (van a la pila del llamador; ver «Cambios de T5.53»).
- Estado del host: lo que el port guarda fuera de la memoria de consola (estáticos del host) no se rellena ni se
  compara.
- Callees ejecutados de verdad: una diferencia entre su C y su asm aparece atribuida a la función bajo prueba.
- La cobertura depende de las entradas aleatorias. Si una rama necesita una estructura coherente (un modelo con sus
  huecos), sale sin cubrir y hay que revisarla a mano o con un modo dirigido (`--mode`, ver «Modos dirigidos»).

**Lo que ya encontró** (T5.44b; todo corregido):
- **`SEQ_RegCMD1/2`**: `[reg + imm32]` con `imm` negativo sumaba 4 GB al puntero del host. La consola da la vuelta
  en 32 bits. Corregido con `SEQ_PTR_ADD`, que en el DOL deja la expresión original y sigue casando.
- **`SEQ_CmdI`/`SEQ_CmdIS`/`SEQ_CmdIC`**: `/` y `%` entre 0 o 0x80000000/-1 daban SIGFPE. Además, `<<`/`>>` con
  desplazamiento ≥ 32 es comportamiento indefinido en C. Ahora usan `guest/ppcint.h` (`PPC_DIVW`, `PPC_MODW`,
  `PPC_SLW`, `PPC_SRAW`), con la semántica de Gekko.
- **`SEQ_CmdIS`/0x15** (aleatorio en un rango): la versión de medias palabras lee el tope de la pila como s16 (`lha`).
- **`SEQ_CmdF`/0x01**: el asm convierte float → entero (`fctiwz`); el port hacía lo contrario.
- **`SEQ_CmdF`/0x11**: `(u32)f` en x86 no es `__cvt_fp2unsigned` → `PPC_FP2U`.
- **`PPC_FP2U(NaN)`**: devolvía 0 y el DOL devuelve 0xFFFFFFFF. Lo encontró la prueba del intérprete.
- **Grupo 0x14** (con `protocheck`): cuatro funciones declaradas `s32` devuelven float. El resultado va a r19 como
  bits y a r21 truncado.

Estado de toda la VM: **`docs/scon4/vm_ppcdiff.md`**, generado con `tools/ppcdiff_all.py -j 7 --out …`. Recoge
casos, distintos, cobertura, subopcodes que existen en el asm y el port aún no tiene, y la primera diferencia de cada
función.

Otras dos categorías de la salida:
- **«SIN PORTAR»**: subopcode que existe en el asm (no devuelve el mismo pc) y que el C resuelve con
  `SEQ_CASE_UNIMPL`. Grupo portado solo en parte.
- **«el C falla > 4 GB»**: aritmética de punteros del host sin la vuelta de 32 bits, con un índice basura (enorme o
  negativo). Se muestra el primer caso para revisarlo, porque puede ser del mismo tipo que el bug de `SEQ_RegCMD`.

`tools/check.sh` [7] compila y pasa la prueba del intérprete (`tools/ppcdiff/test_interp.c`: 6665 comprobaciones)
y dos `ppcdiff` de humo.

## `tools/callgraph.py`

```
tools/callgraph.py frontier [--tsv build/frontier-G4NJDA.tsv] [--objetivo 0x3000 --tope 0x4000] [--out F.md]
tools/callgraph.py argregs FUNC…
tools/callgraph.py protocheck src/game/x.c [--all] [--cabeceras]
```

- **`frontier`**: para cada stub UNIMPL que alcanzó `tools/frontier.sh` (primero los más recientes), calcula su
  cierre de callees sin C del port y propone un **lote** de un tamaño dado, agrupado por TU.
  - Recorre `bl`, saltos de cola, punteros a función y tablas.
  - Corta en las funciones con C y en las de biblioteca del host.
  - Sirve para planificar un tramo entero de una vez en vez de descubrir un fallo por ejecución.
- **`argregs`**: qué registros de argumento lee una función antes de escribirlos, con análisis de flujo sobre el CFG.
  - Distingue lecturas fuertes y dudosas.
  - Informa de si lee la pila del llamador, de si devuelve valor y de si es «hoja que devuelve su argumento».
- **`protocheck`**: compara los prototipos declarados en un `.c` (con `gcc -aux-info`) con el asm de cada función.
  - **FALTA ARG**: el asm lee un argumento que el prototipo no pasa.
  - **SOBRA ARG** (leve): el prototipo pasa un argumento que el callee nunca lee.
  - **RETORNO**: `void` pero los llamadores usan r3/f1, o un entero cuando es float.
  - En T5.44b encontró que el grupo 0x14 declaraba `s32` cuatro funciones que devuelven float. Corregido.
  - Los avisos pendientes del resto del port están en `docs/scon4/protocheck_pendiente.md`.

## Flujo recomendado en F5

1. `tools/frontier.sh`, y después `tools/callgraph.py frontier` para elegir el lote del tramo.
2. Portar.
3. `tools/callgraph.py protocheck` del fichero.
4. `tools/ppcdiff.py FUNC` hasta **0 DISTINTOS** con cobertura alta.
5. Verificador de LLM solo para lo que `ppcdiff` no cubre: ramas sin cubrir, funciones con estado del host o tipos
   no soportados.

## Cambios de T5.45 (RKO 01/10/26 07:31)

Los encontraron los agentes del primer workflow:
- **Enlace**: `libscon4_game.a` va con `--whole-archive` + `--allow-multiple-definition` (gana la TU bajo prueba),
  como scon4-core. Antes, los callees con C en otro fichero se resolvían con el stub débil de fntable.
- **`GFN(X)` de un callee sustituido**: `gfn_guest_of` se envuelve para que `&__wrap_X` dé la dirección del DOL
  (antes salía la sintética 0xFFF00000).
- **Structs de 4 B por valor (`GXColor`)**: clase `PK_SBV4`. En x86 van en un registro; MWCC pasa un puntero a una
  copia. Se compara la palabra big-endian de los 4 bytes.
- **«el asm agota el límite de pasos y el C termina»**: categoría aparte (bucles legítimos muy largos con entradas
  aleatorias); se enseña el primero para revisarlo.
- **Un directorio de compilación por ejecución** (`build/ppcdiff/FUNC/rPID`, que se borra salvo con `--keep`): varias
  ejecuciones a la vez sobre la misma función ya no chocan.
- **`--sub` se lee en hexadecimal** (`--sub 15` = 0x15).

Limitación conocida: una dirección generada que cae en el espejo sin caché de la pila del intérprete
(0xC0E00000-0xC0F00000) lee contenidos distintos en los dos lados. Es un falso DISTINTO raro (visto en 0x27/0x18).

## Modos dirigidos (T5.47)

<!-- RKO (02/10/26 16:06) — T5.47 -->

Las entradas aleatorias casi nunca forman estructuras coherentes: un personaje con su modelo y sus huecos, un flujo de
claves de FObj o una lista de luces. Por eso las ramas que las necesitan se quedaban sin cubrir. En T5.45 y T5.46 los
agentes montaron casos dirigidos en copias privadas del arnés (`PD_FOBJ`, `PD_LOBJ`/`shape_lobj`, `PD_DIRECTED`/
`directed()`). Ahora están en `tools/ppcdiff` como modos:

```
tools/ppcdiff.py fn_8001DE8C --mode chr -v
tools/ppcdiff.py HSD_FObjInterpretAnim --mode fobj -v
tools/ppcdiff.py HSD_LObjSetupInit --mode lobj -v
tools/ppcdiff.py fn_80070D54 --mode gobj -v
tools/ppcdiff.py fn_80073F1C --tu src/game/modeldyn.c --mode dyn -v   # T5.51
tools/ppcdiff.py FUNC --mode chr --mode-args=cam,_,chr   # papeles explícitos por posición
```

**Sin `--mode` no cambia nada.** El modo se aplica después de generar el caso aleatorio, así que la misma semilla da
los mismos casos que antes. Comprobado byte a byte con `fn_80030E48`, `SEQ_RegCMD1`, `fn_8001DE8C`,
`HSD_FObjInterpretAnim`, `HSD_LObjDeleteCurrent`, `fn_80070D54` y los grupos 0x22/0x46.

No se aplica a los grupos de la VM, que ya tienen su propio caso dirigido.

**Qué hace por caso:**
1. Genera el caso aleatorio de siempre.
2. Monta el «mundo» del modo con los structs de `include/`:
   - en 0x80D00000-0x80E00000, dentro de la zona de pruebas; los campos que no rellena conservan las palabras
     aleatorias;
   - y en los globales que lo enlazan.
3. Da un valor a cada **papel**: un puntero o, en `rate`, un float.
4. Pone esos valores en los argumentos que tienen papel. El resto sigue aleatorio.

**Cómo se asignan los papeles.** El arnés imprime la asignación al empezar (`modo chr: arg0 (cam) ← cam, …`):
1. **`--mode-args r0,r1,…`**, por posición:
   - `ROL` pone ese papel, también en un argumento entero (handles u32); desde T5.51 vale también un nombre
     automático del modo (`--mode-args=e,slots,i,v` en `dyn`);
   - `_` (o `-`) lo deja aleatorio;
   - vacío lo deja en automático.
   - Si la lista empieza por `-`, se escribe `--mode-args=…`.
2. **Automático**, por el nombre del parámetro en la definición (`gcc -aux-info`, que ahora llega a `gen.c` como
   `pd_target_argnames`):
   - solo en argumentos puntero;
   - los papeles float, solo en floats;
   - `cb` también en enteros, porque `HSD_ObjUpdateFunc` se clasifica como entero.
3. **Papel principal**: el primer argumento puntero que siga libre recibe el papel principal del modo (`chr`, `fobj`,
   `lobj`, `gobj` o, en `dyn`, `dyne`).

**Callbacks sintéticos.** `cb1`, `cb2` y `cb3` son funciones del arnés con dirección de consola sintética (0xFFF0xxxx).
Los modos las guardan en los métodos de clase, `render_cb`, `on_invoke`, `user_data_remove` y la tabla de liberación
por tipo, o las pasan como `obj_update`.
- En C las llama el port con `GFNCALL`; en el asm, el gancho las atrapa antes de saltar.
- Los dos lados registran la llamada, que se compara como una llamada a un stub:
  - `cb1`: `(obj)`;
  - `cb2`: `(obj, x)`;
  - `cb3`: `(obj, type, *val)`, con la palabra a la que apunta `val`, que es el valor que entrega un
    `HSD_ObjUpdateFunc` desde la pila de cada lado.
- Devuelven 0.

### Papeles de cada modo

Comunes a todos:

| Papel | Qué es | Nombres automáticos |
|---|---|---|
| `mtx` | matriz 3×4 (0x30 B) de coordenadas ±15.6 | `mtx`, `mat`, `matrix` |
| `vec` | `HSD_Vec3` | `vec`, `pos`, `at`, `dir`, `axis` |
| `cb` / `cb1` / `cb2` | callbacks sintéticos | `cb`, `callback`, `obj_update`, `update` (→ `cb`) |

**`chr`**: un personaje (`include/game/chr.h`, `model.h`; `sysdolphin/jobj.h`). Principal: `chr`.

| Papel | Qué es | Nombres |
|---|---|---|
| `chr` | `ChrP` (NULL 1/12) | `chr`, `chrp`, `chr_p`, `ch`, `c1` |
| `chr2` | segundo personaje (`chr+0x40`) | `chr2`, `c2`, `rival`, `other` |
| `model` | `GameModel` de `chr+0x110` | `model`, `mdl`, `gm`, `m`, `m1` |
| `twin` | gemelo del modelo (`+0x124`) | `twin`, `m2` |
| `slot` | un `ModelSlot` del modelo | `slot`, `ms` |
| `jobj` | el `HSD_JObj` de ese hueco | `jobj`, `joint` |
| `cam` | cámara del juego: flags en `+0x50`, CObj en `+0x670` | `cam`, `camera` |
| `cobj` / `vmtx` | CObj con la matriz de vista en `+0x54` / esa matriz | `cobj` / `vmtx`, `view` |
| `player` | `PlayerCfg` de `chr+0x34` | `player`, `pl` |

Qué rellena el mundo `chr`:
- **Personaje** (`ChrP`):
  - flags `+0x0` (bits 0x81000000, 0x10, 0x4, 0x1);
  - `slot` 0-11;
  - `+0x110` el modelo;
  - `+0x114` un bloque de flags: `+0x0` con el bit 4 de espejo y `+0xC0` la palabra del gemelo;
  - `+0x124`, `flags154`;
  - `player`;
  - segundo personaje en `+0x40` (NULL 1/10) y tercero en `+0x954` (1/2), cada uno con su modelo.
- **Modelo** (`GameModel`):
  - de 1 a 6 huecos `ModelSlot` en `+0x3C`, más uno delante, porque el asm lee el `+0xA8` del hueco -1;
  - cada hueco con su `HSD_JObj` (matriz en `+0x44`), sus matrices y su flag;
  - tablas `.jcv` `animA`/`animB` con la cuenta s16 (a veces 0 o NULL);
  - `nslots`, `jobj`;
  - gemelo en `+0x124` (NULL 1/8).
- **`GameCfg.chr[]`**: queda a 0 salvo los personajes montados.
- **Cámara**: `+0x50` con los bits 0x2000, 0x4000, 0x08000000 y 0x100.

**`fobj`**: curvas de animación (`include/sysdolphin/fobj.h`). Principal: `fobj`.

| Papel | Qué es | Nombres |
|---|---|---|
| `fobj` | cadena de 1 a 4 `HSD_FObj` (hasta 14 en 1/4 de los casos; NULL 1/16) | `fobj` |
| `fobjdesc` | cadena de `HSD_FObjDesc` (igual de larga) con su flujo | `desc`, `fobjdesc` |
| `rate` (float) | 0, 0.25, 0.5, 1, 2, 5, 10, 60, 100 o -1 | `rate`, `frame`, `startframe` |

Cada FObj lleva un flujo de claves coherente:
- paquetes con byte op y número de claves en varint, floats LE, varints de duración y bytes sueltos;
- `ad` dentro del flujo, `length` (a veces 0xFFFFFFFF);
- estado 0-6 y bits altos;
- `op`/`op_intrp` válidos (1-6);
- `frac_value`/`frac_slope` de todos los tipos (float, s16, u16, s8, u8 y uno desconocido);
- `nb_pack`, `startframe`, `fterm`, `time` y p0/p1/d0/d1.

**`lobj`**: luces (`include/sysdolphin/lobj.h`). Principal: `lobj`.

| Papel | Qué es | Nombres |
|---|---|---|
| `lobj` | una `HSD_LObj` de la cadena (NULL 1/10) | `lobj`, `light` |
| `color` | `GXColor*`: `+0x10` o `+0x14` de esa LObj | `color`, `col` |
| `ldesc` | cadena de `HSD_LightDesc` (con `u` de 6 floats) | `desc`, `ldesc` |
| `lanim` | cadena de `HSD_LightAnim` | `anim`, `lanim` |
| `linfo` | `hsdLObj`, la clase por defecto o la sintética | `info`, `linfo` |
| `cobj` / `vmtx` | CObj con matriz de vista (NaN de vez en cuando; a veces sin traslación) | `cobj` / `vmtx`, `view` |

Qué rellena el mundo `lobj`:
- **Clase sintética**: release, destroy, amnesia e init = `cb1`; load = `cb2`; update = `cb3`. Es el padre de
  `hsdLObj` (`lbl_80219A58+0x14`, que en el DOL cargado está a 0).
- **Cadena de 1 a 10 LObj**:
  - `ref_count` (0xFFFF 1/4);
  - flags de tipo, difusa, especular, alfa, oculta, crudo y sucias;
  - prioridad, colores;
  - WObj de posición y objetivo;
  - parámetros con NaN, brillo, `lvec`, AObj;
  - `id`/`spec_id` de un bit.
- **Lista actual** `lbl_80277954`: hasta 14 nodos `HSD_SList`, con repetidas y algún dato NULL.
- **Activas**: `lbl_8024B100[9]` y `lbl_80277958`.
- **Clase por defecto**: `lbl_80277950`.

**`gobj`**: GObj (`include/game/gobj.h`). Monta también el mundo `lobj`. Principal: `gobj`.

| Papel | Qué es | Nombres |
|---|---|---|
| `gobj` | un `HSD_GObj` de las listas (la mitad de las veces uno de luces; NULL 1/16) | `gobj` |
| `proc` | su primer `HSD_GObjProc` | `proc` |
| los de `lobj` | si el GObj elegido es de luces, `lobj` es su LObj | |

Qué rellena el mundo `gobj`:
- **Máximos** en `lbl_80277A80`: p_link 0-7, gx_link 0-7 y s_link 0-7.
- **De 1 a 12 GObj**:
  - clasificador 0x6000 (luces, con una LObj de la cadena como `hsd_obj`) 1/3, una constante del asm, uno pequeño
    o uno cualquiera;
  - el resto con un JObj o NULL;
  - `obj_kind`, `user_data_kind`, `user_data`, `render_cb`, `user_data_remove`, `gxlink_prios`.
- **Listas de p_link**: `lbl_80277AA4` (primero) y `lbl_80277AA0` (último), ordenadas por `p_priority`.
- **Listas de gx_link**: `lbl_80277A9C` y `lbl_80277A98`, ordenadas por `render_priority`.
- **Procesos**: de 0 a 2 por GObj, en las listas globales `lbl_80277AB8`/`lbl_80277ABC`.
- **Tabla de liberación por tipo** `lbl_80277A88`: 4 × `cb1`.
- **Estado de ejecución**: `lbl_8024DBA8`, `lbl_80277A94`, `lbl_80277AB0` y `lbl_80277AA8`, casi siempre parado.

<!-- RKO (03/10/26 17:14) — T5.51 -->
**`dyn`** (T5.51): estado de hueso de modeldyn, el de `fn_8007393C` y sus callees (`fn_80073F1C`, `fn_800754A8`,
`fn_80075364`…). Es el arnés privado de los revisores de T5.50 (`t550_dyn_mode.py`), que encontró 12 mutaciones que la
pasada aleatoria no veía. Da los mismos casos que aquel arnés con la misma semilla (comprobado byte a byte con
`fn_80073F1C` y `fn_800754A8`). Principal: `dyne`.

| Papel | Qué es | Nombres |
|---|---|---|
| `dyne` | estado `e` de 0xA4 B | `e` |
| `dyno` | su objeto `o` (`e+0xC`, 0x40 B) | `o` |
| `dyns` | tabla de 0x110 huecos de 0xB4 B | `slots`, `s` |
| `dynv` | vector de 8 floats: eje en `+0x0`, ángulos en `+0x10` | `v` |
| `dyni` | índice de hueco 0-5 (en un argumento entero) | `i` |

Qué rellena el mundo `dyn`:
- **Huecos**:
  - 0xB4 B de coordenadas;
  - en `+0x24`, el eje (x, y, z, giro) que `fn_80076330` pasa a ángulos: coordenadas ×8 o ángulos de ±200° en cuartos,
    con 0 y NaN 1/10;
  - en `+0xA8`, un JObj de un banco de 0x30 solapados cada 0x10 B (`dyn_slot_mtx` lo pasa a `fn_80087B40`).
- **Estado `e`**:
  - coordenadas;
  - `+0x0`: cada bit 1/4, y el 0x40 (ajuste por `e+0x5A`) 3/4;
  - `+0x4`: los bits 0x80000000, 0x400, 0x200, 0x100 y 0x10, cada uno 1/2;
  - `+0xC`: el objeto;
  - `+0x54`: ángulo de referencia (±180°, o ±420° 1/4);
  - `+0x5A`: selector; `0xE000` toma los 8 valores, los bits de 0x1F3F 1/2, sin el 0x200 1/3 y con algún 0x30 1/2;
  - `+0x6C`: un float (NaN raro).
- **Objeto `o`**:
  - `+0x0`: los bits de 0x13002220 (0x200, 0x2000, 0x20…), cada uno 1/2;
  - `+0x1A`: elevación máxima 0-199;
  - `+0x1C`/`+0x1E`: acimut mínimo (−199-0) y máximo (0-199);
  - `+0x20`: hueco de referencia 0-7, o 1/4 de las veces un ángulo negativo (hasta −399);
  - `+0x22`: huecos de los bytes bajo y alto (0 1/3).
- **Vector `v`**: coordenadas en `+0x0`-`+0xC` y `+0x18`/`+0x1C`; ángulos de ±200° en `+0x10`/`+0x14`.

Resultados (1000 casos, semilla 1 salvo indicación; todo con **DISTINTOS 0**):

| Función | Aleatorio: iguales / fallan los dos / cobertura | `dyn`: iguales / fallan los dos / cobertura |
|---|---|---|
| `fn_80073F1C` | 173 / 827 / 376/416 (90 %) | **559** / 441 / **407/416 (98 %)** |
| `fn_800754A8` (800, semilla 3) | 229 / 515 / 121/121 | **800** / 0 / 121/121 |
| `fn_80075364` | 707 / 263 / 81/81 | **1000** / 0 / 81/81 |

Mutación de `fn_80073F1C` (`f3 = f3 * t` → `f3 = t`, rama `(h2 & 3) == 1`): **0 DISTINTOS en aleatorio y 9 con
`dyn`**. Con un 90 % de cobertura aleatoria, la mutación pasaba sin verse: es el caso de «la cobertura engaña».

Los 441 «fallan los dos» de `fn_80073F1C` caen todos en el `lfsx` de `fn_800761C4` (0x80076220). Pasa porque
`MATH_atan2` es un stub con retorno aleatorio, y el ángulo sale de la tabla. Seguirla con `--follow MATH_atan2` no
sirve: su tabla de arcotangentes la monta `MATH_Init` en tiempo de ejecución, en el arnés es aleatoria, y salen
falsos DISTINTOS (el asm y el C extienden distinto valores de la tabla que en el juego no existen).

### Resultados (T5.47)

Las mismas funciones con el modo y sin él (aleatorio). Todas dan **DISTINTOS 0**:

| Función | Modo | Cobertura aleatoria | Cobertura con el modo | Iguales con el modo |
|---|---|---|---|---|
| `fn_8001DE8C` | chr | 441/705 (63 %), 2000 casos | **705/705 (100 %)** | 1519/2000 (iguales sin modo: 141) |
| `fn_8001D8E4` | chr | 295/362 (81 %) | **362/362 (100 %)** | 1000/1000 (258) |
| `HSD_FObjInterpretAnim` | fobj | 136/437 (31 %) | **417/437 (95 %)** | 1000/1000 |
| `FObjLoadData` | fobj | 260/1076 (24 %) | **1061/1076 (99 %)** | 943/1000 |
| `HSD_FObjInterpretAnimAll` | fobj | 28/28 | 28/28 | 1000/1000 |
| `HSD_LObjDeleteCurrent` | lobj | 22/94 (23 %) | **94/94 (100 %)** | 1000/1000 (356) |
| `HSD_LObjRemoveAll` | lobj | 54/131 (41 %) | **131/131 (100 %)** | 776/1000 (107) |
| `HSD_LObjSetupInit` | lobj | 565/751 (75 %) | **690/751 (92 %)** | 1000/1000 (198) |
| `fn_80070D54` | gobj | 21/41 (51 %) | **39/41 (95 %)** | 1000/1000 (54) |
| `fn_801D7944` | gobj | 63/92 (68 %) | **90/92 (98 %)** | 931/1000 (190) |
| `fn_801D8EDC` | gobj | 19/23 (83 %) | **23/23 (100 %)** | 931/1000 (32) |

Salvo indicación, son 1000 casos por pasada.

**Pruebas de mutación.** Las cinco se detectan con el modo y ninguna en la pasada aleatoria:
- `fobj2.c`: `obj_type ^ 1` en la llamada a `obj_update`. Sale `cb3(…, 0x3, …)` frente a `cb3(…, 0x2, …)`.
- `lobj.c`: borrar las activas solo hasta el hueco 7. Sale MEMORIA en `lbl_8024B100+0x20`.
- `lobj.c`: unref con `rc == 1`. Sale un número de llamadas a `cb1` distinto.
- `modeldyn.c` (`fn_80070D54`): `flags & 1` en vez de `& 3`. Sale RETORNO.
- `camera.c` (`fn_8001DE8C`): quitar un `y = 0` del bit 0x08000000. Sale MEMORIA.

### Limitaciones

- **Un modo no siempre cubre más que la pasada aleatoria.** Ejemplo: `HSD_LObjSetupSpecularInit` da 94 % en las dos,
  pero con el modo todos los casos son comparables (600 iguales frente a 359). Conviene pasar las dos.
- **Ops no válidos en `fobj`.** Los `op`/`op_intrp` de las FObj son siempre válidos, y en el flujo solo sale un op no
  válido 1/24. Con ops 0 o 7-15, el original entrega al callback un hueco de pila sin inicializar: en
  `InterpretAnimAll` da falsos DISTINTOS (T5.45).
- **Estados 7-15 en `fobj`.** No se generan: hacen girar `HSD_FObjInterpretAnim` sin fin en los dos lados.
- **Siguen saliendo «fallan los dos».** En `fn_8001DE8C` son 481 de 2000. Son caminos en los que el original también
  falla:
  - segundo personaje o gemelo NULL;
  - el registro r26 sin inicializar del original (T5.46).
- **Lo que no rellena el modo queda aleatorio.** Incluye los campos no listados de los structs y la cámara/CObj de
  `chr` salvo `+0x50`/`+0x670`/`+0x54`.
- **El estado del host no se monta.** `HSD_CObjGetFlags`, `fn_80053484` y otros callees siguen siendo stubs, con
  retornos deterministas pero aleatorios.
- **Los nombres automáticos dependen de la definición.** Si un parámetro se llama distinto, o no tiene nombre, se
  usa `--mode-args`.
- **Los papeles explícitos en argumentos enteros** (`--mode-args`) pasan la dirección tal cual. Sirve para handles
  u32 de GObj, pero no para índices. La excepción es `dyni`, que ya es un índice.
- **Modos que todavía no existen** y que los agentes montaron en privado en T5.46:
  - script del personaje (`fn_8002BACC`/`fn_8005FE04`);
  - `.data` rellenada (`PDX_DATA`);
  - órdenes de un switch (`PDX_ARG0MOD`).

  Los dos últimos se pueden hacer en parte, desde T5.51, con `--poke` y `--arg` (con `MOD`/`RES`, ver «Memoria y
  argumentos fijos»).
- **`cobj`/`vmtx`** solo existen en `chr`, `lobj` y `gobj`, los modos que los montan; `dyn` no los ofrece.
- **Añadir un modo:**
  1. una entrada en `mode_name`/`mode_primary` (y en `MODE_LIST`);
  2. sus papeles en `roles`/`aliases`;
  3. una función `world_X()` en `harness.c`;
  4. un `case` en `mode_apply`.

## Memoria y argumentos fijos: `--poke` y `--arg` (T5.51)

<!-- RKO (03/10/26 17:14) — T5.51 -->

Hay valores que las palabras aleatorias casi nunca aciertan: un callback en `__GXData`, el tipo de una lista, el modo
de un switch. Los revisores de T5.50 lo resolvieron con variables de entorno en arneses privados (`PD_POKE`/`PD_ARG`,
para `GXLoadTlut`, `fn_80052EA4` y `fn_8009A660`). Ahora son opciones, repetibles:

```
--poke ADDR:VAL[:MOD[:RES]]   # la palabra de 32 bits VAL en ADDR
--arg  IDX:VAL[:MOD[:RES]]    # el argumento IDX vale VAL
```

- **`ADDR` y `VAL`**: hexadecimal, con o sin `0x`, o un símbolo de `names.tsv` (nombre original o del port) con
  desplazamiento opcional: `lbl_80245800+0x4CC`, `__GXDefaultTlutRegionCallback`. `ADDR` tiene que estar en MEM1.
- **`IDX`**: la posición del argumento, contando también los float (como `--mode-args` y el `argN` de la salida), o el
  nombre del parámetro en la definición (`--arg flags:10`).
- **`VAL` de `--arg`**:
  - en un entero, se recorta a su tipo como un argumento aleatorio (`s16`, `u8`…);
  - en un puntero, va tal cual;
  - en un float, es un número con punto o exponente, o `nan`/`inf` (`1.5`, `-0.25`, `1e-3`); si no, los bits de un
    f32 en hexadecimal (`3FC00000`).
- **`MOD` y `RES`** (decimal):
  - sin `MOD`, se aplica en todos los casos;
  - con `MOD`, en los casos con `cs % MOD != 0`: uno de cada `MOD` sigue aleatorio, para no perder las ramas del valor
    malo;
  - con `RES`, solo en los casos con `cs % MOD == RES`. Sirve para repartir valores: `--arg mode:0:3:0 --arg mode:1:3:1
    --arg mode:2:3:2`.
- Varias especificaciones se pueden juntar con comas en una sola opción. Se aplican en orden; si dos tocan lo mismo,
  gana la última.
- **Cuándo se aplican**: en cada caso, después del caso aleatorio y del modo dirigido, así que también pisan el mundo
  de un modo.
- **No consumen azar.** Sin las opciones, los casos no cambian. Con ellas, el resto del caso es el mismo que sin ellas.
- El arnés las imprime al empezar (`fijos: [0x80245CCC] ← 0x8018026C (casos % 8 != 0)`).
- `--arg` no se aplica a los grupos de la VM; `--poke` sí (globales que lea el grupo).

**Ejemplo: `GXLoadTlut`** (callback de región de TLUT en `__GXData+0x4CC`, es decir, `lbl_80245800+0x4CC`). 1000
casos, semilla 1:

| | iguales | fallan los dos | ventana (solo asm) | no soportados | cobertura |
|---|---|---|---|---|---|
| aleatorio | 0 | 648 | 115 | 237 | 11/38 (29 %) |
| `--poke lbl_80245800+0x4CC:__GXDefaultTlutRegionCallback:8` | **583** | 373 | 14 | 30 | **38/38 (100 %)** |

Los dos con **DISTINTOS 0**. El resultado es idéntico byte a byte al de `PD_POKE=80245CCC:8018026C:8` en el arnés
privado, y `--arg name:3:4` (con el mismo `--poke`) al de `PD_ARG=1:3:4`.

**Comprobación de que no cambia nada sin las opciones** (T5.51, salida completa idéntica byte a byte antes y después,
1000 casos, semilla 1): `fn_80030E48`, `SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi`, `seq_opcode_group_21`, `fn_80076330`
y `fn_80073F1C` (`--tu src/game/modeldyn.c`), y `GXLoadTlut` (`--tu port/src/os/gx.c`). Con los modos de antes,
500 casos: `fn_8001DE8C --mode chr` y `HSD_LObjSetupInit --mode lobj`. `tools/check.sh` [7]: OK.

## Cambios de T5.53

<!-- RKO (04/10/26 09:54) — T5.53: fase de herramientas aplazada de T5.52 -->

Lo que dejaron los agentes de T5.51 y T5.52 en `tools/ppcdiff/pendiente/` está integrado. **Sin opciones nuevas, los
casos no cambian:** salida completa idéntica byte a byte antes y después (1000 casos, semilla 1, `-v`) con `fn_80030E48`,
`SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi`, `seq_opcode_group_21` y `fn_80076330` (`--tu src/game/modeldyn.c`), y con los
modos de antes (500 casos): `fn_80073F1C --mode dyn`, `fn_8001DE8C --mode chr` y `HSD_LObjSetupInit --mode lobj`.

### Arreglos

- **Más de 8 argumentos float** (`t552_particle_args_harness.diff`). Los argumentos que no caben en r3-r10 o f1-f8 van a la
  pila del llamador (`r1+8`), en orden de parámetros y con un desplazamiento común a enteros y floats; un f32 ocupa 4 B (en
  los llamadores de psGenerateParticle: `stfs f0, 0x8(r1)` y `stw r31, 0xC(r1)`) y un f64, 8 B alineados. Vale para la
  función bajo prueba y para los stubs. `psGenerateParticle` (13 floats) pasa de 3 DISTINTOS falsos a 0, y
  `generateParticle` (que la llama) de 18 «no soportados» a 0 (500 casos).
- **`MAXFIX` 64 → 512** (`--poke`/`--arg`): programas y listas largas.
- **`--retfix NOMBRE:VAL[:MOD[:RES]]`** (el PD_RETFIX de `t552_cam_harness.diff`): fija el retorno de un stub en los dos
  lados. `VAL` en hexadecimal, `NOMBRE[+OFF]` o, si el stub devuelve float, un número (`1.5`). `MOD`/`RES` como en
  `--poke`. El stub sigue tirando su azar y contando la llamada: el resto del caso no cambia. Repetible.
  Comprobación: con `--retfix fn_8002B498:0`, la mutación `alive != 0` → `alive > 1` de `fn_800380BC` es equivalente y no
  sale; con `fn_8002B498:1`, sale.
- **`proto()`/`argnames()`** ya no confunden prefijos (`call_PSVECDistance` ≠ `PSVECDistance`): buscan el nombre con
  `(?<![A-Za-z0-9_])`.
- **`find_tu`** reconoce definiciones de una línea (`s32 fn_8005D1D0(s32 stage) { return …; }`; antes, «TU no encontrada»).
  Una llamada dentro de `if (x) { f(y); }` no cuenta.
- **El «zero» de e_log** (`lbl_802777C0`, el double 0.0 de MSL en `.sbss`) se pone a 0 después de `fill_bss`, sin gastar
  azar. Antes `log()` devolvía basura en los dos lados (era el PD_ZERO del arnés de bytecode).
- **`--stub` de funciones sin prototipo en la TU** (HSD_ObjFree al seguir HSD_SListRemove). Se toma el prototipo de la TU
  que la define (`gcc -aux-info` aparte) y, si no la hay, uno sintético de `callgraph argregs` (enteros como punteros,
  floats f32, retorno u32/f32/void), con un aviso. `--stub` acepta también el nombre original. Si la función está definida
  en la propia TU, avisa de que `--wrap` no la sustituye (sigue sin poder hacerse).
- **`--strict-nan`**: en la memoria, dos palabras con patrón de NaN solo casan si difieren como mucho en el signo y en el
  bit silencioso (`0x80400000`). Sin la opción, 0xFFFFFFFF y 0xFFFFFFFE casaban. Comprobación: la mutación `-1` → `-2` de
  `fn_8003779C` (`CS32(a, 0x14)`, `--mode team --mode-args=tchr`) no sale sin la opción y sale con ella; la TU sin mutar da
  0 DISTINTOS con la opción.
- **`--logs`**: con «FALLO SOLO EN», imprime el registro de llamadas de los dos lados (el PD_LOGS del arnés de bytecode).
- **`--poke @FICHERO`**: especificaciones de un fichero, separadas por comas o saltos de línea (`#` comenta). Sirve para
  mundos guardados como `t551_vm26_f1.poke`.
- **`PPCDIFF_ROOT=RUTA`**: sustituye a la raíz del repositorio (port, ISO, `src/`, `names.tsv`, callgraph); el arnés se
  toma siempre junto al script. Así se prueba una copia privada de `tools/` contra el repositorio.

### `--hard-floats`: floats de mantisa completa

Los floats de las entradas son triviales (0, 1, 0,5, 2…), así que no distinguen `fmadds` de `fmuls`+`fadds`, un `frsp` de
más o de menos ni el número de pasos de Newton. Con `--hard-floats`, la mitad de los floats que se generan llevan 23 bits
de mantisa aleatorios: palabras «punteriles», argumentos, retornos de stubs y, en los modos, `m_float`/`m_coord` (±16).
Sin la opción no se consume azar extra.

Ejemplo (`fixGeneratorJObj --mode gen`, 600 casos): la mutación que desdobla un `PPC_FMADDS` en `a * b + c`
(`gp->aux[0]`) **no sale con floats triviales y sale con `--hard-floats`**. Las dos pasadas sin mutar dan 0 DISTINTOS.

### Modos nuevos

Se eligen con `--mode` como los de T5.47 y se ajustan con `--mode-opt CLAVE[=VALOR]` (repetible). Cada uno viene de un
arnés privado, adaptado al arnés actual: el mundo se monta con `m_alloc` en la zona de los modos, así que los casos no
son los mismos que daban aquellos arneses.

Resultados (semilla 1; **DISTINTOS 0** en todas):

| Función | Modo | Aleatorio: iguales / cobertura | Con el modo: iguales / cobertura |
|---|---|---|---|
| `fn_800380BC` (500) | team | 0 / 35/475 (7 %) | **460** / **440/475 (93 %)** |
| `fn_8003779C` (500, `--mode-args=tchr`) | team | 2 / 199/355 (56 %) | **499** / **346/355 (97 %)** |
| `fn_80074D64` (500) | col | 432 / 55/65 (85 %) | **496** / **65/65 (100 %)** |
| `fn_80074C60` (500) | col | 87 / 38/65 (58 %) | **498** / **65/65 (100 %)** |
| `HSD_ByteCodeEval` (1000) | bytecode | 130 / 1344/1394 (96 %) | **1000** / 1031/1394 (74 %) |
| `seq_opcode_group_5B` (1360) | vmchr | 100 / 325/438 (74 %) | **146** / **369/438 (84 %)** |
| `seq_opcode_group_26` (1500) | vmchr | 308 / 2540/4115 (62 %) | **942** / **3137/4115 (76 %)** |
| `psKillGenerator` (1000) | gen | 289 / 22/111 (20 %) | **1000** / **111/111 (100 %)** |
| `generateParticle` (1000, `--follow` de PSMTX*) | gen | 912 / 790/1180 (67 %) | **1000** / **1134/1180 (96 %)** |
| `psInterpretParticle0` (1000) | ptcl | 372 / 362/3020 (12 %) | **951** / **2640/3020 (87 %)** |

**Mutaciones** (con `tools/mut.py`, 400 casos). Con el modo salen todas menos una equivalente; en la pasada aleatoria,
solo dos de las once:
- team (`fn_800380BC`): `&= ~7u` → `&= ~3u` y quitar `|| (CU32(a, 0x150) & 4)`. La tercera (`u = t` → `u = t + 1`) es
  equivalente, porque el bucle salta `t == u`.
- gen (`psKillGenerator`): `a->ref != 1` → `!= 2`, `t & 0x3800` → `t & 0x1800` y `lbl_8027781C.v - 1` → `- 2`.
- col (`fn_80074D64`): `f & 3` → `f & 1`. La otra (`& 4` → `& 6`) sale también en aleatorio.
- ptcl (`psInterpretParticle0`): gravedad con el signo cambiado (`--mode-opt kind=1,3`), `nchild + 1` al morir
  (`--mode-opt life=1`) y el tamaño al revés (este sale también en aleatorio).

**`team`** (`t551_chrB_harness.diff`). Principal: `tchr`.

| Papel | Qué es | Nombres |
|---|---|---|
| `tchr` | personaje de una lista de equipo | `cp`, `self`, `ap` |
| `tchr2` | otro personaje (puede repetir) | `bp` |
| `tnode` / `tnode2` | nodos de lista (0x14 B) | `np`, `nap` / `nbp` |

Qué rellena el mundo `team`:
- **Listas de equipo** `lbl_802261C8[4]`: centinela → `+0xC` primer nodo; nodo con `+0x0` personaje, `+0x4`/`+0x8`
  compañeros (1/3), `+0xC` siguiente y `+0x10` anterior. Los equipos 0 y 1 casi siempre tienen a alguien; hasta 12.
- **Personajes** (0xA10 B): modelo en `+0x110` (como en `chr`); flags de `+0x0`, `+0x128`-`+0x154` y `+0x854` con los bits
  que mira `code_800376b0.c`; tres nodos de colisión (`+0x168`/`+0x16C`/`+0x170`: cuenta en `+0x34`, tabla de 8 entradas
  de 0x40 B en `+0x3C`); su nodo en `+0x974` y su centinela en `+0x970`; agarres en `+0x954`/`+0x958`, a veces cruzados;
  rival en `+0x40`.
- **`GameCfg.chr[]`** con los personajes, y **`GameCfg.sceneWork`** con `+0x3C` (NULL 1/4).
- `--mode-opt t0or=MÁSCARA`: cada bit de la máscara en `+0x0` con probabilidad 1/2 (PD_T0_OR). `--mode-opt t128_N=VALOR`:
  `+0x128` fijo en los personajes del equipo N (PD_T128_N).
- Los argumentos `u32` (como `ap` de `fn_8003779C`) no reciben papel automático: `--mode-args=tchr`.

**`col`** (`t551_md_harness.diff`, con su ampliación). Colisiones de huesos de modeldyn. Principal: `colpool`.

| Papel | Qué es | Nombres |
|---|---|---|
| `coln` | nodo (0x40 B + n restricciones de 0x40 B) | `node` |
| `colm2` | el primer nodo (NULL 1/16); también en enteros | `m2` |
| `coli` / `colmask` / `colexcl` | índice, máscara y exclusión (enteros) | `idx` / `mask` / `excl` |
| `colpool` | DynList del pool (cadena por `+0xC`) | `pool` |
| `coldyn` | objeto con el nodo en `+0x124`; también en enteros | `dyn` |
| `colr` / `colq` | una restricción (de `c` o de `m2`) / otra cualquiera | `r` / `q` |
| `colm` / `cole` | modelo (`+0x104` dyn, `+0x108` m2) / estado de hueso con los huecos de `+0x62` | `m` / `e` |
| `colv` | vector de 8 coordenadas | `v` |

Los nodos: de 1 a 4, con flags en `+0x2C`/`+0x30`, cuenta en `+0x34` (a veces negativa) y sus restricciones en `+0x3C`.
Cada restricción lleva flags (0x4, 0x200, 0x800…), matrices en `+0x4`/`+0xC` (traslación como centro o extremos de la
cápsula), módulo en `+0x1C` (0, negativo o NaN de vez en cuando) y radio en `+0x2C`.

**`bytecode`** (`t551_bytecode_harness.diff`). Programas coherentes de `HSD_ByteCodeEval`. Principal: `bcprog`.

| Papel | Qué es | Nombres |
|---|---|---|
| `bcprog` | programa (NULL 1/64) | `code` |
| `bcargs` | `args[16]` con valores difíciles (±0, ±inf, NaN, señalizadores, desnormales, enteros) | `args` |
| `bcn` | número de argumentos 1-8 (entero) | `nb_args` |

- El programa tiene la pila con la profundidad que necesita cada op, saltos sobre regiones neutras, opcodes inválidos y
  0xFF de vez en cuando, y acaba en 0x01.
- `HSD_SListPrepend`/`HSD_SListRemove` siguen siendo stubs registrados, pero hacen de pila de verdad (nodos de 8 B) en los
  dos lados. Los «punteros» de la pila son palabras crudas: en este modo `pd_c_ptr` no las convierte en `PD_HOSTDATA`.
- `--mode-opt un=07,08` y `bin=1B,21`: solo esos unarios o binarios (hexadecimal). `prog="06 3F800000 21 01|…"`: programas
  fijos (bytes en hexadecimal; 8 cifras = palabra), uno por caso y en ciclo; son los casos límite de
  `t551_bytecode_edge.sh`. `dump` imprime cada programa.
- La cobertura baja (74 % frente al 96 % aleatorio): los programas coherentes no pasan por los caminos de pila vacía.
  Conviene pasar las dos.

**`vmchr`** (`t551_vm26_world.sh`). **Solo en los grupos de la VM** (0x26, 0x5B…), y es el único modo que admiten. Los
argumentos siguen siendo los del caso de VM; el modo monta el personaje del script:
- en `VM_REG+0x38` (registro global 0xE), un personaje (0xA10 B de palabras aleatorias);
- su rival en `+0x40`;
- su nodo de equipo en `+0x974`, con `+0x4` el nodo del compañero y `+0x8` otro (4/5), los dos con el compañero en `+0x0`;
- el nodo del rival en `rival+0x974` (`+0x4` el mismo compañero, `+0x8` otro 3/4);
- el `PlayerCfg` de `+0x34` (5/6), con `+0xC0` el compañero (2/3) y `+0xC4` el rival (3/4).

Los valores de un subopcode concreto se fijan con `--poke` (por ejemplo `--poke @tools/ppcdiff/pendiente/t551_vm26_f1.poke`,
pensado para 0x26/0xF1 sobre las direcciones fijas del arnés privado: hay que adaptarlo a las del modo).

**`gen`** (`t552_gen_world.py`, `t552_gen_part.py`). Generadores de partículas. Principal: `gen`.

| Papel | Qué es | Nombres |
|---|---|---|
| `gen` | un generador de la lista de vivos | `gp`, `gen`, `g` |
| `gsrt` | su AppSRT | |
| `gjobj` | su JObj | |

- **Lista de vivos** `lbl_80277830`: de 1 a 4 `PsGen` (cabeza NULL 1/7 o el segundo 1/7; corte tras el tercero 1/5).
- **Cada generador**: floats de `+0x24`-`+0x4C` y `aux` en coordenadas; callback de `+0x5C` (`cb1` 1/11); `nchild` (0 2/3);
  AppSRT (NULL 1/5; dueño = el generador 6/7; ref 2, o 1 en el último); `genlife` y `type` (forma 0-8 o 12 y bits
  0x80-0x2000); JObj (NULL 1/7); `count` (1-4, 0,5 o NaN); `radius` y `angle` negativos a veces; `auxflag` 0-7; velocidad
  (0, solo z, solo x o la de antes); `kind` (0x10000 con bits, 0x20000, 0x30000 o 0).
- **psCamera** `lbl_80277838`: CObj con su WObj en `+0x24` y el vector de `+0x2C` (0, 1, 0) 1/5.
- **Callback global** `lbl_80277840` (`cb2` 1/2) y **SList pendiente** `lbl_80277828` (vacía 8/9).
- Para `generateParticle`, seguir los PSMTX: `--follow PSMTXIdentity,PSMTXCopy,PSMTXConcat,PSMTXMultVec,PSVECNormalize,
  PSVECCrossProduct,HSD_CObjGetUpVector`.

**`ptcl`** (`t552_psi_run.py`). Una partícula de `psInterpretParticle0`. Principal: `ptcl`.

| Papel | Qué es | Nombres |
|---|---|---|
| `ptcl` | partícula con programa | `p` |
| `pprev` | anterior de la lista (`+0x0` = la partícula) o NULL (1/2) | `prev` |
| `pgen` / `psrt` | su generador / su AppSRT | |

- **Partícula**: programa en `+0x20` (memoria aleatoria: fuzz), vida en `+0x28` (`life`, 0x10 por defecto), generador
  (NULL 1/5) y AppSRT (NULL 1/3), banco 5 con grupo de texturas 1 o 3 en `+0x8`, cuentas atrás de `+0x6C`/`+0x78`/`+0x7C`
  que acaban este frame.
- **Generador**: JObj, `type` (0x2000, 0x1000 o 0x3F00), AppSRT y tabla de `+0x58` con `_psListGetNext` y `HSD_JObjAddTx`.
- **Tablas**: JObj de anclaje `lbl_8024AC70[0..3]` (NULL 1/2), bancos `lbl_8024A670[5]`/`lbl_8024A870[5]` y, 1/4, la tabla
  de callbacks `lbl_80277810` (con `+0x0` = -1 en 1/3 de esas).
- `--mode-opt prog="C5 05 11 22 …|…"`: programas fijos, uno por caso y en ciclo (los 33 de `t552_psi_batch.py` sirven tal
  cual). `kind=1,3` (hexadecimal, en ciclo) y `life=N`.

### `tools/mut.py`: pruebas de mutación

De `t551_mut.py`, generalizado. Aplica **una** sustitución a una copia de la TU y pasa `ppcdiff` sobre la función con esa
copia:
- cambia la aparición `--n N` (1 por defecto) **fuera de comentarios** y en la parte del port: tras el primer `#else` de
  nivel superior, o tras `--after REGEX`;
- la mutación está **DETECTADA** si salen más DISTINTOS que la base: 0 por defecto, `--base N`, o `--check-base`, que la
  mide antes con la TU sin mutar;
- las opciones de `ppcdiff` van detrás de `--`;
- las copias van a `build/mut/FUNC/` (o `--out`). Sale con 1 si alguna no se detecta o no se aplica.

```
tools/mut.py fn_80074D64 --tu src/game/modeldyn.c "(f & 3)" "(f & 1)" -- --mode col
tools/mut.py psInterpretParticle0 --tu src/sysdolphin/particle/psinterpret.c --batch muts.tsv --cases 400 -- --mode ptcl
```

En el lote, una mutación por línea: `viejo<TAB>nuevo[<TAB>N[<TAB>opciones de ppcdiff de esa mutación]]`; `#` comenta y
`\n`/`\t` se escriben así. La salida enseña, de cada detectada, la primera diferencia.

### Lo que sigue pendiente

- `PD_STKHASH` (`t551_chrB-rev_harness.diff`): comparar por hash el contenido de los punteros a la pila que van a stubs.
  Mientras, `--follow` del callee.
- `PD_ISO` / `PD_SCON4` (validar contra el DOL de SG4JDA con `gmem_scon4 = 1`).
- `PD_TEAMS` (`t551_diag_harness.diff`): listas de equipo simples con id en `chr+0x1C` y los dos primeros argumentos
  (equipo, id). `--mode team` cubre la mayoría de los casos.
- `--stub` de una función definida en la propia TU (`--wrap` no la sustituye).
- `pd_c_ptr` sigue tomando por `PD_HOSTDATA` cualquier palabra de `[__executable_start, sbrk)`: esconde diferencias en
  argumentos `void*` opacos.
- `ppcdiff_all` debería seguir los generadores fn_8002C794 y fn_8002C7D0 en el grupo 0x26.

## Cambios de T5.57

<!-- RKO (09/10/26 21:24) — T5.57: fase de herramientas de los arneses privados de T5.54 y T5.55 -->

Lo que dejaron los arneses privados de T5.54 y T5.55 ya está en `tools/ppcdiff`:
- `build/t555/psdisp/tools_t555.diff`: FIFO de GX, `__save_gpr`/`__restore_gpr`, modos `dsub` y `disp`, `PD_FIRST` y
  `PD_DUMPCALLS`;
- `build/t554/hsd/t554_hsd_ppcdiff_anim.diff`: modo `anim`, `cb4`, `--va`, `PD_CR6` y `PD_DUMP`;
- `build/t554/vm26/tools/`: `PDX_OUTSTUB`.

Todo se ha probado con una copia privada (`build/t557/tools`, con `PPCDIFF_ROOT`), y el diff es
`build/t557/tools/tools.diff`.

**Sin opciones nuevas, la salida no cambia.** Comprobado byte a byte, con stdout y stderr por separado, antes y después.
Las TU se congelaron antes de la prueba, porque había otros agentes trabajando en `modeldyn.c`.
- 1000 casos, semilla 1, `-v`: `fn_80030E48`, `SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi`, `seq_opcode_group_21` y
  `fn_80076330` (`--tu src/game/modeldyn.c`).
- 500 casos, con los modos de antes: `fn_80073F1C --mode dyn`, `fn_8001DE8C --mode chr`, `HSD_LObjSetupInit --mode lobj` y
  `fn_800380BC --mode team`.

`tools/check.sh` [7], la prueba del intérprete, pasa con **6687 comprobaciones** (antes 6665). Las 22 nuevas son de la FIFO.

```
tools/ppcdiff.py psDispSub --mode dsub --follow PSMTXRotAxisRad --fifo --hard-floats    # FIFO de GX en los dos lados
tools/ppcdiff.py psDispParticles --mode disp --follow particleSort,PSMTXRotAxisRad,…    # __save_gpr ya no es UNIMPL
tools/ppcdiff.py HSD_ForeachAnim --mode anim --va u32,f64 --hard-floats                  # argumentos variádicos
tools/ppcdiff.py fn_800BC8A8 --vm --mode vmchr --outstub fn_8010CA24:2:80A09F00:3        # el stub rellena su *out
tools/ppcdiff.py FUNC --first 435 --cases 1 --logs                                      # un caso suelto con sus llamadas
tools/ppcdiff.py FUNC --dump 7                                                          # llamadas del caso 7 aunque case
```

### Internos: `__save_gpr`/`__restore_gpr` y `__va_arg`

Hay rutinas del runtime de MWCC que ahora se ejecutan con su asm, como las de libc: `__save_gpr`, `__restore_gpr`,
`__save_fpr`, `__restore_fpr` y `__va_arg` (tupla `RUNTIME` de `ppcdiff.py`).
- **El problema.** `_savegpr_14` y `_restgpr_14` son el inicio de `__save_gpr` y `__restore_gpr`, y el gancho las tomaba
  por stubs UNIMPL. El asm no guardaba los registros, y además salía un UNIMPL que el C no tiene, así que el resultado era
  DISTINTOS siempre. Lo mismo pasaba con `__va_arg` en las variádicas.
- **Las entradas intermedias** (`_savegpr_25`…) ya se seguían, porque no son inicio de función.
- **No es una opción**, porque sin esto esas funciones no se podían validar. Solo cambia la salida de las que llaman a esas
  entradas:
  - `bl _savegpr_14`/`_restgpr_14`: psDispParticles, StartLayer, synthInit, MakeColorGenTExp, BpicPlaneDec,
    salBuildCommandList, macStart, fn_801A2418, fn_801A94BC, fn_801DD6B4, fn_801E3C30, fn_801E6780, fn_801EE728 y
    fn_801F3338;
  - `bl __va_arg`: HSD_ForeachAnim, HSD_SetInitParameter, fn_801AFFE0, fn_801C1C34, fn_801E6F94, parse_format_801925F8,
    __pformatter y sndFXStartPara;
  - ninguna llama a `_savefpr_14`/`_restfpr_14`; esas dos se añadieron por simetría.

Resultado con `psDispParticles`, en aleatorio y siguiendo los PSMTX y `particleSort`:

| Herramienta | Resultado |
|---|---|
| la de antes | 3 DISTINTOS en 9 casos («NÚMERO DE LLAMADAS asm=2 C=0 … UNIMPL _savegpr_14»); para tras 3 fallos |
| la nueva | 300 casos, 0 DISTINTOS |

### `--fifo`: la FIFO de GX en los dos lados

Sin la opción, todo sigue como desde T5.48: el asm acepta y descarta las escrituras en 0xCC008000, y el C del port escribe
en shims nulos. Con `--fifo`:
- **Asm.** El intérprete entrega cada escritura en la FIFO a `ppc_fifo_hook(v, n)` (`ppc_interp.h`; por defecto NULL):
  - `stb`, `sth`, `stw` y `stfs` dan una escritura de 1, 2 o 4 B;
  - `stfd` da dos de 4 B, la palabra alta primero;
  - `psq_st` de un par da dos f32.
- **C.** `ppcdiff.py` compila una copia de la TU. En ella, los shims de FIFO llaman a `pd_fifo_put(v, n)` del arnés.
  **Desde T7.7 ya no** (ver «T7.7: la FIFO del juego», al final): el arnés pone la FIFO del port (`gx_fifo`) en modo
  gancho y la TU se compila tal cual. Lo que sigue de este punto vale solo para las copias de TU de antes de T7.7.
  - Se enganchan los `void X_fifo_T(T v) { (void)v; }` con T u8, s8, u16, s16, u32, s32 o f32, estáticos o débiles y también
    escritos en varias líneas. Hoy son `ps_fifo_*`, `shape_fifo_*`, `tex2d_fifo_*`, `eft_fifo_*`, `snd_fifo_f32` y
    `prim2d_fifo_*`; uno débil pasa a fuerte para ganar a la copia de `libscon4_game.a`.
  - Se mantienen las líneas y el nombre del fichero (`#line`), y los includes funcionan igual (`-iquote`).
  - Si la TU llama a `GXPosition2f32` o `GXColor4u8` (en el DOL son inline de la FIFO; en el port, funciones de
    `os/gx.c`), se envuelven con `--wrap`.
  - Lo enganchado se imprime al empezar: `FIFO de GX registrada (--fifo); en el C: ps_fifo_u8,ps_fifo_f32`. Si no hay
    nada, sale un aviso.
- **Comparación.** Se hace después de las llamadas y antes de la memoria. Cada escritura tiene que casar en orden, tamaño y
  valor; en 4 B, dos NaN casan como en la memoria (respetando `--strict-nan`). También tiene que casar el número de
  escrituras. Los mensajes son:
  - `caso N: FIFO distinta en la escritura n.º K (de A/C): asm=0x… (u8) C=0x… (u8)`;
  - `caso N: FIFO con distinto número de escrituras asm=56 C=52; la primera de más (asm): …`.
  - `mut.py` los enseña como primera diferencia.
- **Diferencia con la copia privada.** Allí el registro iba en MEM1 (0x81780000) y salía como MEMORIA. Ahora va aparte (hasta
  0x40000 escrituras por lado) y no ensucia la memoria.

Pruebas. Todo con **0 DISTINTOS**:

| Función | Opciones | Con `--fifo` | Sin `--fifo` (`--strict-nan`) |
|---|---|---|---|
| `psDispSub` (2000) | `--mode dsub --follow PSMTXRotAxisRad --hard-floats` | 2000 iguales, 448/448 | igual |
| `psDispSubAppSRT` (2000) | `--mode dsub --follow PSMTXRotAxisRad,PSMTXScale,PSMTXConcat,PSMTXCopy,PSMTXMultVec,HSD_MtxSRT` | 1765 iguales, 235 fallan los dos, 655/655 | igual |
| `psDispParticles` (2000) | `--mode disp`, los mismos `--follow` y `particleSort` | 2000 iguales, 921/929 | igual |
| `fn_80105AA0` (2000, code_80103550.c) | `--follow PSMTXMultVec --hard-floats --strict-nan` | 367 iguales, 1633 fallan los dos, 63/63 | igual |
| `fn_80012E20` (500, slib_memory.c) | `--arg h:80C80000 --poke @heap.poke` (montón con dos bloques) | 500 iguales, 107/107 | igual |

Notas sobre la tabla:
- Las tres de psdisp dan los mismos números que el informe de T5.55.
- Las 8 instrucciones sin cubrir de `psDispParticles` son inalcanzables (T5.55).
- En `fn_80105AA0`, los «fallan los dos» son los 1336 + 297 «ventana solo asm» de T5.56. La guarda de la matriz 0 ya no
  está, y la herramienta de antes da lo mismo.
- `heap.poke` está en `build/t557/tools/_t557/gx/`.

Mutaciones (`tools/mut.py`, 1000 casos; 500 en `fn_80012E20`):

| Función | Con `--fifo` | Sin `--fifo` |
|---|---|---|
| `psDispSub` (lote de T5.55, 23) | **23/23** | 4/23 (**19 solo se ven por la FIFO**) |
| `psDispSubAppSRT` (25 con los de srt2/srt3, `--after '^void psDispSubAppSRT\(…'`) | 23/25; la otra, repetida, sale con PSMTXMultVec en stub (equivalente con él seguido, como en T5.55) | — |
| `psDispParticles` (lote de T5.55) | 44 detectadas, 2 equivalentes (`sz > 42.5` → `>=` y el retorno de `psDispSubPointTrail`) | — |
| `fn_80105AA0` (lote de T5.56, 7) | **7/7** | **0/7** |
| `fn_80012E20` (`GXColor4u8` 0 → 1 y `len + x0` → `len - x0`) | **2/2** (envoltorios de `os/gx.c`) | **0/2** |

Erratas de los lotes de T5.55, corregidas en `build/t557/tools/_t557/psdisp/`:
- **psDispSub, `== M->proj[0]` → `!=`.** Sin N, cae en psDispParticles. Con N=2 (o `--after`) se detecta.
- **psDispSubAppSRT.** El lote necesita `--after`, porque sus líneas existen también en psDispSub, que va antes.
- **psDispParticles.**
  - La mutación de `first_draw` tenía saltos de línea reales en el `.tsv`; con `\n` se detecta.
  - `texmtx = (u32)-1` sin N está repetida: la buena es la del lote _c (N=2).

**Limitaciones de `--fifo`:**
- **Callees que se ejecutan de verdad y escriben en la FIFO**, como las funciones GX reales del SDK que llama un
  `--follow`: el asm registra sus escrituras, pero en el port los shims de `os/gx.c` no escriben nada, y sale una diferencia
  falsa. Hay que dejarlos en stub o no usar `--fifo`. Los callees directos ya son stubs en los dos lados, así que no
  escriben. (T7.7: GXPosition2f32 y GXColor4u8 de os/gx.c ya escriben; el resto de os/gx.c, desde T7.8.)
- ~~**Solo se enganchan los shims con cuerpo `(void)v;`.** Uno con otro cuerpo, o con otro nombre, hay que adaptarlo.~~
  Superado en T7.7: el gancho de `gx_fifo` ve cualquier escritura del C, venga de donde venga.
- **`stswi` hacia la FIFO** sale byte a byte.

### Modos `dsub`, `disp` y `anim`

Son los mundos de los arneses privados, con el mismo consumo de azar: dan los mismos casos que aquellos.

**`dsub`** (T5.55): una partícula de dibujo para psDispSub y psDispSubAppSRT, y para lo que llaman de la TU
(psDispSubMakePolygon). Principal: `dsp`.

| Papel | Qué es | Nombres |
|---|---|---|
| `dsp` | la partícula (0xA0 B) | `p` |
| `dshape` | tabla de forma o 0 (1/3); también en enteros | `shape` |

Qué rellena el mundo `dsub`:
- **Matrices de `lbl_8024AC90`**: vista; proyección (`proj[0]` = 0 la mitad); clip, con la fila y a 0 1/8 (giro de
  pantalla ±π/2); inversa.
- **Otros globales**: rotación `lbl_8024AD3C`, ejes `lbl_8027786C`-`80`, matriz en curso `lbl_8027784C` (0 o 3) y frame
  `lbl_80276BD0`.
- **Partícula**:
  - kind con los bits que miran (densidad 1/2);
  - colores e interpolación de la estela;
  - floats de velocidad, gravedad, fricción, posición y tamaño;
  - giro: 0 1/4, y |giro| ≤ 0.01 (sin rotar) otro 1/4;
  - generador (NULL 1/4);
  - AppSRT (NULL 1/8; transparente 1/4: identidad sin recalcular).
- **Forma**: de 0 a 3 primitivas de 0 a 4 vértices.
- **Divisiones por cero de la perspectiva**:
  - d1 = 0 (1/8);
  - sin el bit 4, d0 = 0 con d1 ≠ 0 (1/6);
  - d1 = 0 con d0 ≠ 0 (1/8).
- `--mode-opt kind=K1,K2,…` (hexadecimal, en ciclo por caso): kind fijo, con sus 4 bits bajos aleatorios.

**`disp`** (T5.55, rehecho sobre el de T5.54): el mundo de `psDispParticles(mask, mode)`. Sin principal; papeles enteros
`dmask` (`mask`: 0xFFFF 3/4) y `dmode` (`mode`: 1 y 2; 0, 3 y -1 a veces).
- **Globales**:
  - vista, proyección e inversa de `lbl_8024AC90`;
  - rotación;
  - frame (0xFF 1/3);
  - fog `lbl_80277848` (NULL 1/4).
- **Formas y texturas**: 3 tablas de forma y 4 bancos:
  - formas en `lbl_8024A970` (NULL 1/4; entrada 0, -4 o tabla de pose);
  - grupos de texturas en `lbl_8024A870`: formatos de la lista; paletas e imágenes NULL 1/4.
- **Listas**: las 16 de `lbl_8024AD70` (vacía 1/4; si no, de 1 a 5 partículas), con la marca de reordenar y la segunda
  mitad (`+0x80`).
- **Cada partícula**:
  - generador y AppSRT;
  - kind con los bits de la TU;
  - tamaños límite: negativo, 0, < ε, ε, NaN, 42.5 y > 42.5;
  - test de alfa igual al estado inicial (1/8);
  - interpolaciones de color.
- **Luces con el bit 0x80 no se combinan.** `setupChanReg` deja el alfa del material con lo que haya en la pila del asm.

**`anim`** (T5.54): CObj/LObj/DObj/JObjForeachAnim y HSD_ForeachAnim. Sin principal.

| Papel | Qué es | Nombres |
|---|---|---|
| `acb` | el callback `cb4`; también en enteros | `func` |
| `ajobj` / `adobj` / `acobj` / `alobj` | árbol de JObj (3 niveles), lista de DObj, CObj con sus WObj, lista de LObj (NULL 1/20) | `jobj` / `dobj` / `cobj` / `lobj` |
| `aobj_t` | el objeto del tipo del caso (`atype`) | `obj` |
| `atype` | 2, 3, 5-12 casi siempre; a veces 0, 1, 4 o 13 (entero) | `type` |
| `aarg` | el argumento: 4 B, float o puntero | `arg` |
| `acbt` | cb_type 0-13 (entero) | `cb_type` |
| `amask` | cada bit de 0xFFF con 2/3 y alguno alto, o 0xFFFF 1/4 (entero) | `mask` |

- **Cada objeto lleva su AObj** (NULL 1/3): DObj → MObj → TObj, PObj, RObj y WObj.
- **`cb4`** recibe (r3, r4, r5, r6, f1) / (rdi, rsi, rdx, rcx, xmm0). Solo se comparan los argumentos que cuentan según el
  cb_type del caso: r3 siempre; r4 en 2-11; r5 en 6-11; r6 en 10-11; f1 en 1, 5 y 9.
- **`cb4` solo se registra con `--mode anim`.** Así no cambian las direcciones sintéticas de los demás modos.

Pruebas:
- **`JObjForeachAnim --mode anim`** (2000 casos, `--hard-floats -v`): 1907 iguales, 93 fallan los dos, 214/214. Es el
  **registro idéntico byte a byte** al del arnés privado.
- **`HSD_ForeachAnim --mode anim --va u32,f64`**: 2000 iguales, 801/801. Idéntico al del arnés privado, salvo la línea
  nueva `llamada variádica (--va) con floats: crset 6`.
- **Mutaciones de T5.54**: `jobj.tsv` 8/8 y `fa.tsv` 9/9, con los registros de `mut.py` idénticos a los privados.

### `--va T1,T2,…`: argumentos variádicos

Son argumentos de la función bajo prueba tras los fijos. Tipos: `u32`, `s32`, `ptr` o `f64`. Un float variádico se
promueve a double, así que `f32` da error.
- **Asm.** Van en r3-r10/f1-f8 como los demás. Si hay algún float, se pone CR6 (`crset 6`, como los llamadores de MWCC);
  el prólogo de la variádica solo guarda f1-f8 en la zona de va_list con CR6. Era el `PD_CR6` del arnés privado, ahora
  automático.
- **C.** Se llaman por un prototipo con `...`.
- **Nombres.** Se llaman `va0`, `va1`…, para `--arg va0:…`.
- **Errores.** Si la función no es variádica, da error.

### `--outstub NOMBRE:ARG:VAL[:MOD[:RES]]`: un stub rellena su argumento de salida

Tras la llamada al stub `NOMBRE`, la palabra `VAL` se escribe en `*ARG` igual en los dos lados. `ARG` es la posición del
argumento, contando los float. Era el `PDX_OUTSTUB` de vm26.
- **Para qué sirve.** Sin esto, un `T*` de salida conserva lo que tuviera (en C, a menudo un 0 local) y no se cubren las
  ramas que dependen de él.
- **`VAL`**: hexadecimal o `NOMBRE[+OFF]`.
- **`MOD`/`RES`**: como en `--poke`. Si varias especificaciones valen en un caso, gana la última; si ninguna vale, no se
  escribe.
- **Dónde se escribe.** Solo en la pila (del host en C, del intérprete en el asm) o en la ventana de la consola.
- **Restricciones.** `ARG` tiene que ser un `T*` que vaya en r3-r10. Un `T**` no vale: en el port guarda un puntero del host
  de 8 B.
- **Al empezar** se imprime `salidas fijas de stubs: fn_8010CA24(arg2) ← 0x80A09F00 (casos % 3 != 0), …`.

Prueba con `fn_800BC8A8 --vm --mode vmchr --poke @build/t554/vm26/bc8a8.poke --poke @build/t554/vm26/o2.poke --hard-floats`
(1000 casos, TU de HEAD congelada):

| | Cobertura |
|---|---|
| `--outstub fn_8010CA24:2:80A09F00:3 --outstub fn_8010CA24:2:0:3:0` | **749/1826**, idéntico byte a byte (salvo la línea nueva) a `PDX_OUTSTUB=fn_8010CA24:2` del arnés privado |
| sin `--outstub` | 684/1826 |

Mutación del revisor de vm26: fase 2, `d <= 30` → `!(d > 30)`, con `rs.poke` y los `--retfix fn_8010CA24:nan/10/50`.
**Sale con `--outstub` y no sale sin él.** La base da 1000 iguales y 0 DISTINTOS.

### Depuración: `--first`, `--dump` y `--logs`

- **`--first N`** (`PD_FIRST`): empieza en el caso N, con los mismos casos que en la pasada entera.
  - Comprobado con `seq_opcode_group_21`: casos 500-539 iguales a los de la pasada de 1000.
  - Lo único que cambia es la dirección que acompaña a «DP/GADDR fuera de la ventana (gmem_fault)». Es `c_faddr`, que no se
    actualiza en `gmem_fault` y arrastra la del último SIGSEGV. Ya pasaba; no se toca porque cambiaría la salida de siempre.
- **`--dump N`** (`PD_DUMP`): imprime las llamadas de los dos lados del caso N, aunque casen.
- **`--logs`** imprime los dos registros de llamadas en **todo** caso DISTINTO, no solo con «FALLO SOLO EN». Recoge
  `PD_DUMPCALLS` y lo que la copia de T5.55 añadía en «NÚMERO DE LLAMADAS».
- **`ppcdiff.py` ya no deja `build/ppcdiff/FUNC/rPID` cuando sale por un error**: TU que no compila, opción mal escrita…
  Con `--keep` se conserva.

### Lo que sigue pendiente

- `PD_STKHASH`, `PD_ISO`/`PD_SCON4`, `PD_TEAMS`, `--stub` de una función de la propia TU y `pd_c_ptr` con `PD_HOSTDATA` (ver
  «Cambios de T5.53»).
- `--fifo` no ve lo que escriben en la FIFO los callees seguidos que en el port son shims de `os/gx.c`.
- La dirección vieja de `c_faddr` en los mensajes de `gmem_fault` (ver `--first`).
- Los arneses privados de `build/t554/hsd/tools`, `build/t554/vm26/tools` y `build/t555/psdisp/tools` (y `mkfifo.py`, con
  sus copias `*_fifo.c`) ya no hacen falta.

## Cambios de T5.60

<!-- RKO (10/10/26 16:45) — T5.60: --stub por GFNCALL, --out de mut.py y PPC_FADDS/PPC_FSUBS/PPC_FDIVS en ppcfp.h -->

Tres cambios:
- **`tools/ppcdiff`**: `--stub` vale también para funciones a las que el C llama por `GFNCALL`, como las tablas de
  manejadores de una VM. Es el arreglo de la copia privada de T5.59 (eftvm, `build/t559/eftvm/tools_gfn_host_of.diff`).
- **`tools/mut.py`**: un `--out` relativo funciona también con otra `PPCDIFF_ROOT`.
- **`include/guest/ppcfp.h`**: `PPC_FADDS`, `PPC_FSUBS` y `PPC_FDIVS`, con el NaN de Gekko. `GXProject`
  (`port/src/os/gx.c`) ya las usa.

Todo se ha probado con una copia privada (`build/t560/tools`, con `PPCDIFF_ROOT`), y el diff es
`build/t560/tools/tools.diff`. Las pruebas están en `build/t560/tools/_t560/`.

### `--stub` de funciones llamadas por `GFNCALL`

**El problema.** El gancho del intérprete sustituye un stub en el asm en cualquier salto a su dirección, sea `bl` o
`bctrl`. En el C, en cambio, `--wrap` solo sustituye las llamadas directas. Un `GFNCALL` pasa por `gfn_host_of`, que
devolvía la función del port o su stub UNIMPL. Resultado: con un manejador de tabla en `--stub`, el asm llamaba al stub
y el C a la función real, y salía DISTINTOS siempre:

```
caso 7: LLAMADA n.º 0 distinta:
    asm: EFT_CmdIC__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi(?, 0x80B01000, 0x80B06020)
    C  : UNIMPL EFT_CmdIC__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi+0x0()
```

**El arreglo.** `gfn_host_of` se envuelve como `gfn_guest_of`: está en `INTERNAL` de `ppcdiff.py`, y
`__wrap_gfn_host_of` de `harness.c` devuelve el envoltorio del stub si la dirección es la de un callee sustituido.
- Es el inverso de `__wrap_gfn_guest_of`: `GFN(f)` de un callee envuelto da su dirección del DOL, y `GFNCALL` de esa
  dirección vuelve al envoltorio.
- **No es una opción.** Solo cambia la salida de las funciones que llaman por `GFNCALL` a un callee sustituido, y esas daban
  DISTINTOS sin remedio.

**Cómo se usa.** Se pasan los manejadores en `--stub` con su nombre (el original o el del port), y su retorno con
`--retfix` cuando la VM lo necesita (NULL = esperar, o el pc siguiente). Si un manejador no tiene prototipo en la TU, se
toma el de la TU que lo define, o uno sintético de `callgraph argregs` (T5.53). En la VM de efectos están los 18 de
`lbl_80212C40`: `build/t559/eftvm/w/handlers.opts`.

**Prueba**: `EFT_SEQ_Exec` (code_800f7a88.c) con los 18 manejadores en `--stub`, el mundo `exec.poke` y las opciones
de T5.59. La orden es `--cases 2000 --hard-floats --strict-nan -v --poke @build/t559/eftvm/w/exec.poke $(cat …/exec.opts)
$(cat …/handlers.opts)`.

| Herramienta | Resultado |
|---|---|
| la de antes | 3 DISTINTOS en 12 casos (para tras 3 fallos); 256/316 |
| la nueva | 2000 casos: 1967 iguales, 33 fallan los dos, **0 DISTINTOS**, **316/316**; las mismas cifras que el informe de T5.59 |

Mutaciones del despacho, que solo se pueden medir con los manejadores en stub (`mut.py --check-base`, 1000 casos, base
con 0 DISTINTOS): **5/5**. Son estas: el índice `>> 24` → `>> 25`, los argumentos `(t, reg, pc)` → `(reg, reg, pc)` y
`(t, reg, pc + 1)`, la entrada de la tabla `+ 4`, y `evm_cmd(t, t, pc)` en el bucle de +0x7C. Con la herramienta de
antes no se podían medir, porque la base ya daba DISTINTOS.

### `mut.py`: `--out` relativo con otra raíz

`mut.py` ejecuta ppcdiff con el directorio actual = `PPCDIFF_ROOT`. Con un `--out` relativo y otra raíz (un árbol
privado), la copia mutada no se encontraba y todas las mutaciones salían «ERROR (ppcdiff no dio resumen)». Ahora `--out`
se resuelve antes.

Ningún mensaje lleva la ruta, así que la salida no cambia. Comprobado con un lote de 3 mutaciones de `fn_80030E48`
(300 casos, `--check-base`): la herramienta de antes y la nueva dan una salida idéntica byte a byte.

### Sin opciones nuevas, la salida no cambia

Se comparó byte a byte, con stdout y stderr por separado, antes y después. Las TU se congelaron desde HEAD
(`_t560/frozen`) y el script es `_t560/reg.sh`.
- 1000 casos, semilla 1, `-v`: `fn_80030E48`, `SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi`, `seq_opcode_group_21` y
  `fn_80076330` (`--tu modeldyn.c`).
- 500 casos, con los modos: `fn_80073F1C --mode dyn`, `fn_8001DE8C --mode chr`, `HSD_LObjSetupInit --mode lobj` y
  `fn_800380BC --mode team`.
- Dos funciones que llaman por `GFNCALL` sin stubs en tablas, 1000 casos: `EFT_SEQ_Exec` y `TskExec`.

| Pasada | Resultado |
|---|---|
| `after1`: solo `gfn_host_of` | **10/10 idénticas** |
| `after_final`: la copia final de `ppcdiff.py`/`harness.c` y el `ppcfp.h` nuevo en el repositorio | **10/10 idénticas** |

### `PPC_FADDS`, `PPC_FSUBS` y `PPC_FDIVS` (`include/guest/ppcfp.h`)

**El problema** (T5.57, T5.59). En C plano, GCC conmuta los operandos de `addss` y `mulss`, porque para IEEE da igual.
- x86 devuelve el NaN del primer operando de la instrucción, así que con dos NaN distintos sale a veces el de frB.
- El NaN que genera x86 (inf − inf, 0/0) lleva el signo: 0xFFC00000.
- Gekko devuelve el de frA si lo es, si no el de frB (silenciados). Si la operación genera el NaN, da 0x7FC00000.

**Qué hay en `ppcfp.h`:**
- **En el port**: `PPC_FADDS(a, b)`, `PPC_FSUBS(a, b)` y `PPC_FDIVS(a, b)`, con a = frA. Hacen la operación en doble,
  corrigen el NaN con `ppcfp_nan2` y redondean a simple con `PPC_FRSP` (ForceSingle, con FPSCR.NI).
  - Es exactamente lo que hace el intérprete de ppcdiff (`rsgl(fnan2(a + b, a, b))`).
  - Con operandos float, el doble redondeo no cambia nada (53 ≥ 2·24 + 2 bits).
- **En MWCC**: `((f32)((a) + (b)))` y compañía. Con operandos f32 dan `fadds`/`fsubs`/`fdivs f1, f1, f2` (desensamblado).
- `PPC_FMULS` ya tenía el NaN de frA; solo se ha anotado.

**`GXProject`** (`port/src/os/gx.c`): cada operación pasa por `PPC_FMULS`/`PPC_FADDS`/`PPC_FSUBS`/`PPC_FDIVS`, con el
primer argumento = frA del asm. Los órdenes se han revisado instrucción a instrucción.

Resultados de `GXProject` (`--tu port/src/os/gx.c --cases 2000 --hard-floats -v`):

| Versión | `--strict-nan` | Resultado |
|---|---|---|
| la de HEAD | sí | 1357 iguales, 642 fallan los dos, **1 DISTINTO** (caso 207, sz: asm 0xFFFFFFFF, C 0xFFC13706), 93/93 |
| la nueva | sí | 1358 iguales, 642 fallan los dos, **0 DISTINTOS**, 93/93; con la semilla 7, lo mismo |
| la nueva | no | 0 DISTINTOS, 93/93 |

Notas sobre la tabla:
- Los «fallan los dos» son punteros aleatorios inválidos (`lfs f0, 0(r4)` con r4 = 0…).
- Mutaciones (`mut.py --check-base`, 1000 casos, `--strict-nan --hard-floats`): **8/8**. El mundo `_t560/gxp/gxp.poke` fija
  vp y pm en la mitad de los casos, con NaN de cargas distintas en vp[5], vp[4] y pm[6]. Detecta:
  - tres cambios de valor (`m[0]` → `m[1]`, `PPC_FSUBS` invertido y `-ez` → `ez`);
  - un `p[3]` → `p[4]`;
  - **cuatro de orden de NaN**: los operandos de la suma de sz, los del producto `zc · (a − vp[4])`, los de la suma de zc
    en perspectiva, y volver a la línea de sz en C plano (la de HEAD).

**`fn_8014D41C`** (code_8014cb78.c), que sigue a `GXProject`. Mundo de T5.59: `--follow GXProject,GXGetProjectionv,
GXGetViewportv,HSD_CObjGetViewingMtx,PSVECMag,PSVECDistance --retfix HSD_CObjGetCurrent:80C30000:8 --poke
@build/t559/mixto/d41c.poke --poke 80C30008:2:8 --arg 0:80C00000:8 --fifo --hard-floats`, 2000 casos.
- `GXProject` está en `libscon4_os.a`, así que se probó con un árbol privado: HEAD + `ppcfp.h` y `gx.c` nuevos, compilado
  aparte (`_t560/tree`, `PPCDIFF_ROOT` = el árbol).
- Sin `--strict-nan`, la pasada de HEAD es **idéntica byte a byte** al registro de T5.59 (`pd_D41Cf_ns.txt`).

| Versión | `--strict-nan` | Resultado |
|---|---|---|
| HEAD | no | 1767 iguales, 233 fallan los dos, 0 DISTINTOS, 511/511 |
| HEAD | sí (`--maxfail 100000`) | **61 DISTINTOS**, todos en la FIFO, como avisó T5.59 |
| `GXProject` nueva | no | 1767 iguales, 0 DISTINTOS, 511/511 |
| `GXProject` nueva | sí | **3 DISTINTOS** (2 con la semilla 7); ya estaban entre los 61 |
| además, `PSVECMag`/`PSVECDistance` con `PPC_FADDS` (mtx.c, solo en el árbol privado) | sí | **0 DISTINTOS**, 511/511 (1767 iguales; con la semilla 7, 1769) |

Mutaciones de T5.59 (`build/t559/mixto/mut_d41c.tsv`, 20), con la `GXProject` nueva, el arreglo de mtx.c y `--strict-nan`
(`--after` anclado a la definición, 1000 casos, base con 0 DISTINTOS): **20/20**.

Los 3 que quedan son la coordenada «tramo · d» (escrituras 52, 118 y 184 con el flag 0x01000000). Vienen de
`d = PSVECDistance(…)`, que se sigue: su C en `port/src/os/mtx.c` hace `sq = sq + dz2` en C plano, y el asm hace
`ps_sum0 f1, f1, f2, f2` (frA = sq). `PSVECMag` tiene lo mismo (`sq + y2`).
- **mtx.c no es de este trabajo.** El arreglo, de dos líneas, está probado en el árbol privado:
  `_t560/mtx/mtx_psvec.diff`. Con él: `PSVECDistance` y `PSVECMag` dan 0 DISTINTOS con `--strict-nan`, `fn_8014D41C` da 0, y
  ctest 45/45.
- **ppcdiff no veía el fallo con `PSVECDistance` sola**: el retorno float y los argumentos float de los stubs casan con
  cualquier NaN aunque se pase `--strict-nan` (`same_val`). Solo salió porque `fn_8014D41C` escribe ese valor en la FIFO.

**Comprobación de que `ppcfp.h` no cambia nada más.** Las funciones nuevas son `static inline` y nadie más las usa.
- **Objetos.** Árbol privado compilado con el `ppcfp.h`/`gx.c` de HEAD y después con los nuevos: ninja recompila los 72
  objetos que incluyen `ppcfp.h`. Sin la información de depuración (`objcopy --strip-debug`), los 270 objetos son
  **idénticos salvo `gx.c.o`**. La depuración cambia porque las líneas de `ppcfp.h` se desplazan.
- **Avisos de compilación**: ninguno nuevo.
- **ctest** del árbol privado: **45/45**. Son los tests de `port/tests`, que usan `ppcfp.h`.
- **`tools/check.sh`** en el árbol privado (HEAD + `ppcfp.h` y `gx.c`): **OK** en todos los pasos.
  - [1] 157/157 TU y [3b] `ppcfp_host_test`.
  - [4] MWCC, con «cada macro genera su instrucción».
  - [5] build UBSan + ctest 45.
  - [7] intérprete (6687 comprobaciones) y humo.
  - [8] protoxtu.
- **Ejecución larga** del árbol privado (36000 frames, tolerante): rc 4 en 85 s y 0 SEQ-UNIMPL. Da 139 stubs, con un
  informe **idéntico** (llamadas y orden) a `build/t559/integ/replarga.tsv`.
- **`tests/guest/ppcfp_host_test.c`** con el `ppcfp.h` nuevo: OK. Hay además una prueba privada
  (`_t560/ppcfp/ppcfp_t560_test.c`, con -O1 y -O2 y UBSan) con 45 comprobaciones:
  - NaN de frA con dos NaN en los dos órdenes, un NaN en cualquier lado, sNaN silenciado y NaN generado = 0x7FC00000;
  - la frontera de NI: (1 − 2^-24)·2^-126 da 0 con `PPC_FMULS`/`PPC_FDIVS`, como Gekko. El `*` o `/` de x86 con FTZ da
    2^-126 (`_t560/ppcfp/nitest.c`, -O2), porque detecta la pequeñez tras redondear;
  - 4 M de pares aleatorios × NI 0/1, con todo el rango de exponentes, subnormales, inf y NaN: add/sub/div/mul son
    idénticos bit a bit a `+ - / *` de x86 cuando no hay NaN. La frontera de NI no salió en los aleatorios;
  - frente a los ayudantes locales `isnan(a) ? a + a : a + b`: solo cambia el signo del NaN generado.
- **MWCC**: `ppcfp_mwcc.c` con `t_fadds`/`t_fsubs`/`t_fdivs` → `check_ppcfp_mwcc`: OK (15 macros). El parche para
  añadirlo a `tests/guest/` y a `tools/check_ppcfp_mwcc.py` está en `_t560/ppcfp/ppcfp_tests.diff`: los tres ficheros
  van juntos, y está comprobado en host y en MWCC.

**Ayudantes locales que quedan por migrar** a `PPC_FADDS`/`PPC_FSUBS`. Hacen lo mismo salvo el signo del NaN generado,
que `--strict-nan` tolera:
- `trail_fadds` y `eft_fadds` (code_8014cb78.c);
- `bc_fadds` (battle.c);
- `dsp_fadds` (displayfunc2.c);
- `mtx_fadds` (mtx.c);
- `evm_fadds` y `evm_fsubs` (code_800f7a88.c).

Además, `PSVECMag` y `PSVECDistance` de mtx.c no tienen ayudante y sí eligen mal el NaN.

### Lo que sigue pendiente

- **Migrar los ayudantes locales y aplicar `_t560/mtx/mtx_psvec.diff`.** Cada TU se revalida con ppcdiff
  `--strict-nan`.
- **`--strict-nan` no se aplica a retornos ni a argumentos float de stubs.** Un NaN casa con cualquier NaN. Se podría
  extender con una opción nueva, para no cambiar las pasadas de siempre con `--strict-nan`.
- **Formas en doble**: `fadd`/`fsub`/`fmul` sin `s` también tienen el NaN de frA. Se añadirán si aparecen en C plano.
- Sigue pendiente lo de T5.57: `PD_STKHASH`, `PD_ISO`/`PD_SCON4`, `PD_TEAMS`, `--stub` de una función de la propia TU,
  `pd_c_ptr` con `PD_HOSTDATA`, la FIFO de los callees seguidos que en el port son shims de `os/gx.c`, y `c_faddr` en
  `gmem_fault`.

<!-- RKO (22/10/26 09:06) — T5.72: --follow/--stub acumulativos y avisos nuevos -->
## Opciones acumulativas y avisos (T5.72)
- `--follow` y `--stub` **se acumulan** al repetirse (antes ganaba la última aparición; `--follow a --follow b` daba DISTINTOS
  falsos) y aceptan el nombre original del símbolo. `--follow a,b` sigue valiendo.
- Avisos nuevos: un nombre que no está en names.tsv; un `--follow` de algo que la TU no llama directamente; el mismo nombre en
  `--follow` y `--stub`; y un `--stub` de una función definida en la propia TU (también static o metida en línea): en el C no
  se sustituye, así que los dos lados no comparan lo mismo. Este último se repite tras el resumen.
- `--list` ya no deja `build/ppcdiff/FUNC/rPID`.
- Comprobado: seis validaciones previas (fn_80040CA8, fn_80042160, fn_80041B18, HSD_PadADConvert, handle_stick_movement y
  EFT_SEQ_Exec con 18 `--stub`) y el humo de check.sh dan la misma salida byte a byte que antes.
- ~~Límite conocido: ppcdiff no compara los argumentos variádicos que reciben los callees en stub~~: resuelto en T5.73 (abajo).

<!-- RKO (22/10/26 13:46) — T5.73: variádicos y texto de sprintf, --vastub, --outp, --cmp-fail -->
## Variádicos y texto formateado (T5.73)
- **Stubs variádicos con formato de printf** (el último argumento fijo es un char*: OSReport, GLIB_DPrintf, print_text_to_screen,
  fn_800430AC…): ppcdiff lee el formato en cada lado y recorre los argumentos con las reglas de parse_format de MSL. Compara el
  formato y cada valor (enteros recortados según hh/h, ll en 64 bits; dobles con la regla de NaN de siempre; %p/%n como punteros;
  %s/%ls por contenido, hasta 512 B). Un formato que no está en .data del DOL ni es literal del port no se lee (sin DISTINTOS
  falsos en casos aleatorios).
- **sprintf/vsprintf** generan un suceso con el texto escrito y lo que devuelven: en el asm se ejecutan anidados (PPC_CALL_ABORT
  propaga un fallo dentro) y en el C pasan por msl_*. Así se ven topes y formatos (el 9999 de print_wins).
- `--vastub NOMBRE:tipos` para otros variádicos; `--no-va-cmp` devuelve la salida de antes (idéntica byte a byte).
- `--outp` da valor a un T** de entrada (los TcgCell**); `--cmp-fail` compara las llamadas aunque los dos lados fallen.
- Arreglo del intérprete: una escritura en 0xFFFFFFFD-0xFFFFFFFF pasaba por la FIFO de GX y el asm no fallaba.
- Comprobado: 6 validaciones previas con las mismas cifras; 8 mutaciones de variádicos: la herramienta de antes cazaba 1/8 y la
  nueva 8/8.
- **Límites que siguen:** solo argumentos float para los f64 (no hay dobles subnormales ni enormes: para la libm, la prueba fuerte es
  `build/t573/libm/mslchk.c` contra el asm interpretado); un char* a la pila que se pasa a un stub solo se compara como marca.
- **Al revalidar una función antigua, usa sus opciones originales**, `--follow` incluido: en T5.73 tres «fallos latentes» (HSD_CObjGetRoll,
  fn_80025EC8, psDispSubAppSRT) eran el stub de un callee que no rellenaba un local porque faltaba el `--follow`.
- `tools/mut.py` lanza ppcdiff con cwd = PPCDIFF_ROOT: un `--poke @ruta` relativo falla en silencio (todas las mutaciones salen
  «ERROR»). Usar rutas absolutas.

<!-- RKO (23/10/26 20:14) — T7.7 (G3): ppcdiff --fifo con el escritor común del port y la FIFO de las 62 funciones -->
## T7.7: la FIFO del juego

### El cambio en `--fifo`: el gancho de `gx_fifo`
Desde T7.7 el C del port ya no escribe en shims nulos. Todo va al escritor común `include/guest/gxfifo.h`
(`gx_fifo`, en `port/src/os/gxfifo.c`, dentro de `libscon4_os.a`):
- los 37 shims `X_fifo_T` de las 17 TU del juego, con cuerpo `gxfifo_T(v);`;
- las escrituras directas, como los 8 u8 de `HSD_ShadowStartRender` (`shadow2.c`);
- `GXPosition2f32` y `GXColor4u8` de `os/gx.c` y, desde T7.8, el resto de `os/gx.c`.

Con `--fifo`, el arnés llama a `gxfifo_modo(GXFIFO_GANCHO, pd_fifo_put)` al empezar (`harness.c`, `main`). Lo que el
C escribe en `gx_fifo` dentro de `run_c` llega al registro del lado C en orden y con su tamaño. El lado del asm no cambia
(`ppc_fifo_hook`), y la comparación y sus mensajes tampoco.
- **Ya no hay copia de la TU.** Se compila la misma TU que sin `--fifo` (mismo objeto), sin `#line` ni `-iquote`.
- **Ya no se envuelven `GXPosition2f32`/`GXColor4u8`.** Se ejecuta su C de `os/gx.c`, así que ppcdiff lo prueba (antes
  se comparaba contra un sustituto escrito en `ppcdiff.py`).
- **Lo que ahora se ve y antes no:** las escrituras directas (`gxfifo_u8` fuera de un shim), shims con otro nombre o con
  otro cuerpo, y lo que escribe el C de `os/gx.c` también dentro de un `--follow`. Queda superada la limitación «solo se
  enganchan los shims con cuerpo `(void)v;`». La de los callees seguidos de `os/gx.c` se va con T7.8: hasta entonces, un
  `--follow` de una función GX del SDK que escriba en la FIFO sigue dando una diferencia falsa (el asm escribe y el C, aún
  no).
- **Se conserva lo de T5.57 para copias viejas:** una TU con shims nulos `(void)v;` (una copia de antes de T7.7 pasada con
  `--tu`) se sigue enganchando en una copia, con el aviso «shims nulos de antes de T7.7 (…) enganchados en una copia».
- **Sin `--fifo`, `gx_fifo` sigue en `GXFIFO_DESCARTAR`** (solo cuenta bytes) y nada cambia.
- **La línea del principio** dice qué escribe en `gx_fifo` (es informativa; el gancho lo registra todo):
  `FIFO de GX registrada (--fifo, gx_fifo en modo gancho); en el C: prim2d_fifo_f32,…`, con `GXColor4u8 (os/gx.c)` o
  `gxfifo_* directas` cuando toca. Si la TU no escribe en `gx_fifo`, sale un aviso.
- **`gxfifo_modo` es débil en el arnés**, para que el humo de `check.sh` [7] y cualquier ppcdiff sin `--fifo` sigan
  enlazando con una build del port de antes de T7.7. Con una build de T7.7, los shims de `libscon4_game.a` traen
  `gxfifo.c.o` y la referencia se resuelve. Con `--fifo` y una build sin `gx_fifo`, `ppcdiff.py` para con un mensaje
  claro. Lo mismo si la TU escribe en `gx_fifo` y la build no lo tiene.
- **`PPCDIFF_PORT=RUTA`** (nuevo): la build del port con la que se enlaza (`libscon4_*.a` y `gen/`). Por defecto es
  `build/port-linux-gcc`. Los agentes que no pueden tocar la build del orquestador prueban con la suya
  (`cmake --preset linux-gcc -B build/t7N/<agente>/gcc`) sin copiar el árbol, como haría falta con `PPCDIFF_ROOT`.

### Pruebas de la herramienta (T7.7)
<!-- RKO (23/10/26 20:42) — T7.7 (G3) -->
Con una build privada del preset `linux-gcc` (`build/t77/ppcdiff/gcc`, con `PPCDIFF_PORT`). Todo está en `build/t77/ppcdiff/`.
- **La herramienta de antes frente a la nueva** (`reg.sh`), con las mismas opciones y la misma build. La de antes es HEAD
  más la expresión de G2 para enganchar los shims `gxfifo_T(v);` en la copia.
  - Sin `--fifo` (`fn_80030E48` y `SEQ_RegCMD1`, 1000 casos con `-v`; `fn_8007D978` y `psDispSub --mode dsub`, 500):
    stdout y stderr **idénticos byte a byte**.
  - Con `--fifo` (`fn_8007D978`, `psDispSub`, `fn_80012E20` con `GXColor4u8`/`GXPosition2f32` de `os/gx.c`, `fn_8000DA64` y
    `fn_8014D41C` con sus mundos): **idénticos salvo la línea «FIFO de GX registrada»**. El gancho de `gx_fifo` registra lo
    mismo que la copia reescrita de antes.
  - Una copia de HEAD de `code_8007a850.c`, con los shims nulos `(void)v;`: la herramienta nueva la engancha en una copia,
    con el aviso, y `fn_8007D978` da 0 DISTINTOS.
- **Mutaciones que solo tocan la FIFO** (`mut.sh`, `tools/mut.py --check-base`, 300 casos): **9/9 detectadas**.
  - `fn_8007D978`: el cuerpo del shim `prim2d_fifo_u32` (`v ^ 1`, y dos `gxfifo_u16` con los mismos bytes: se ve el
    tamaño), y el orden `prim2d_fifo_u32`/`prim2d_uv0`. Con la herramienta de antes, un shim con otro cuerpo no se
    enganchaba.
  - `HSD_ShadowStartRender`, con el mundo `mundos/shadow.poke`: un valor, una escritura de menos, un `gxfifo_u16(1)` en lugar
    de dos u8, y (1,1) → (1,0). Antes de T7.7 no se veían: el C no escribía y, con entradas aleatorias, el asm no llegaba a
    escribir (la sombra no estaba activa).
  - `fn_80012E20`: `GXColor4u8` 0 → 1 y `len + x0` → `len - x0`, las de T5.57. Ahora pasan por el C de `os/gx.c`.

### La FIFO de las 62 funciones (T7.7)
<!-- RKO (23/10/26 20:46) — T7.7 (G3): tabla generada con build/t77/ppcdiff/tabla.py -->
Las 61 funciones del inventario `build/t574/imagen/pruebas/fifo_sin_shim.tsv` más `HSD_ShadowStartRender`, y además
`psDispSub` y `psDispSubAppSRT`, que llaman a los ayudantes de `psdisp.c`. Todas con `--fifo` (el gancho de `gx_fifo`)
y la build privada de T7.7 (shims de G2, `shadow2.c` y `os/gx.c` de G1).
- **Opciones:** el mundo de la validación de T5.x cuando se ha encontrado (`.poke`/`.opts` de `build/t5xx/`; la lista
  completa está en `build/t77/ppcdiff/lista_mundos.tsv`, `lista_glow.tsv` y `lista_fix.tsv`). Si no, entradas aleatorias.
  La columna «Aleatorio» es la pasada sin mundo, que se hizo con todas.
- **Resultado: 0 DISTINTOS en las 64**, con la secuencia de escrituras de la FIFO comparada en orden, tamaño y valor. No ha
  hecho falta tocar ninguna TU ni ningún shim.
- **Los DISTINTOS de la columna «Aleatorio»** salen de las entradas, no de la FIFO del port. En los que se han mirado
  (`fn_8014D41C`, `fn_80149CC0`, `fn_80105AA0`, `fn_8014F010`, `fn_80154CD0`), un callee en stub que debería rellenar una
  salida en la pila (`PSMTXCopy`, `PSMTXMultVec`, `GXProject`…) la deja sin iniciar: el asm lee lo que haya en su pila (0 o
  un valor fijo) y el C, basura que cambia de una ejecución a otra. Con `fn_8014D41C` se comprobó que la herramienta de antes
  da lo mismo. Con el mundo de cada una, que sigue esos callees o fija sus retornos, todas dan 0.
- **`fn_8014D41C`**: con el mundo de T5.60 tal cual salían 3 DISTINTOS en la FIFO, también con la herramienta de antes, y
  con valores que cambiaban entre ejecuciones. Desde T5.6x `HSD_CObjGetViewingMtx` tiene C y llama a `PSMTXCopy`, que
  queda en stub. Con `--follow …,PSMTXCopy` da 0. Al revalidar con un mundo antiguo, hay que seguir también los callees
  nuevos de lo que ya se seguía.
- **`HSD_ShadowStartRender`**: mundo nuevo, `build/t77/ppcdiff/mundos/shadow.poke` (sombra activa en 3/4 de los casos,
  con cámara, textura e imagedesc). Con entradas aleatorias, el asm no llegaba nunca a los 8 u8. Las 24 «ventana solo C» son
  «solo el C comprueba la ventana»: punteros aleatorios que el C pasa por DP y el asm no comprueba (ya salían antes de
  T7.7). Lo sin cubrir (16 instrucciones) son los cuatro `__assert` de entrada.
- **Validaciones débiles** (pocos casos llegan al final): `fn_80115DFC` (1 igual de 1000), `fn_80103590` (16),
  `fn_8011BFC0` (21) y `fn_8007B478` (53), con entradas aleatorias porque no se encontró su mundo de T5.x;
  `interpretShapeAnimDisplayList` cubre 95/201. Y `fn_80149CC0`/`fn_8014A0BC` con el mundo «glow» de T5.65: 1000 casos
  pasaban de 10 min, y con 60 casos solo 12 iguales (T5.65 daba 1833/2000). Queda pendiente encontrar por qué.
- **Ninguna se queda sin validar**: no hay corrutinas ni punteros de host entre estas 62.

| Función | TU | Opciones | Casos | Resultado | Aleatorio (1000 casos, `--hard-floats --strict-nan`) |
|---|---|---|---|---|---|
| `fn_8007D978` | code_8007a850.c | aleatorio · --hard-floats · --strict-nan | 1000 | **0 DISTINTOS**; 939 iguales, 61 fallan los dos; 61/61 | (la misma) |
| `fn_8007D860` | code_8007a850.c | aleatorio · --hard-floats · --strict-nan | 1000 | **0 DISTINTOS**; 486 iguales, 514 fallan los dos; 70/70 | (la misma) |
| `fn_8007CCC8` | code_8007a850.c | aleatorio · --hard-floats · --strict-nan | 1000 | **0 DISTINTOS**; 393 iguales, 607 fallan los dos; 120/120 | (la misma) |
| `fn_8007D0B0` | code_8007a850.c | aleatorio · --hard-floats · --strict-nan | 1000 | **0 DISTINTOS**; 140 iguales, 581 fallan los dos, ventana 279/0; 130/130 | (la misma) |
| `fn_8007CEA8` | code_8007a850.c | aleatorio · --hard-floats · --strict-nan | 1000 | **0 DISTINTOS**; 140 iguales, 581 fallan los dos, ventana 279/0; 130/130 | (la misma) |
| `fn_8007C924` | code_8007a850.c | aleatorio · --hard-floats · --strict-nan | 1000 | **0 DISTINTOS**; 101 iguales, 899 fallan los dos; 233/233 | (la misma) |
| `fn_8007D2B8` | code_8007a850.c | mundo `t563/d2b8/d2b8.poke` · 2 fijos · 8 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 969 iguales, 31 fallan los dos; 362/362 | 3 DISTINTOS en 65 casos (3 de FIFO) |
| `fn_8007B478` | code_8007a850.c | aleatorio · --hard-floats · --strict-nan | 1000 | **0 DISTINTOS**; 53 iguales, 947 fallan los dos; 75/75 | (la misma) |
| `fn_800D3CC8` | code_800cf300.c | aleatorio · --hard-floats · --strict-nan | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 125/125 | (la misma) |
| `fn_800E43A8` | code_800d9434.c | 1 fijos · --strict-nan | 1000 | **0 DISTINTOS**; 883 iguales, 117 fallan los dos; 163/163 | 0 DISTINTOS (409 iguales; 163/163) |
| `fn_800E4634` | code_800d9434.c | 1 fijos · --strict-nan | 1000 | **0 DISTINTOS**; 883 iguales, 117 fallan los dos; 88/88 | 0 DISTINTOS (883 iguales; 88/88) |
| `fn_80101B08` | code_800f7a88.c | mundo `t562/mixtoB/r2/b08nan.poke` · 3 fijos · 7 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 240/240 | 3 DISTINTOS en 22 casos (3 de FIFO) |
| `fn_8010098C` | code_800f7a88.c | mundo `t567/texto/rain.poke` · 2 fijos · 6 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 167/167 | 0 DISTINTOS (0 iguales; 160/167) |
| `fn_800FB3E0` | code_800f7a88.c | mundo `t567/texto/rain.poke` · 2 fijos · 6 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 192/192 | 0 DISTINTOS (0 iguales; 185/192) |
| `fn_800FD9CC` | code_800f7a88.c | mundo `t566/restosA/famD.poke` · 1 fijos · --strict-nan | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 100/100 | 0 DISTINTOS (23 iguales; 100/100) |
| `fn_800FF850` | code_800f7a88.c | mundo `t566/restosA/famD.poke`, `t568/scon4/pd/cobj.poke` · 2 fijos · 6 --follow · --strict-nan | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 154/154 | 0 DISTINTOS (0 iguales; 149/154) |
| `fn_800FE8D8` | code_800f7a88.c | mundo `t566/restosA/famD.poke`, `t568/scon4/pd/cobj.poke` · 2 fijos · 6 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 138/138 | 1 DISTINTOS en 1000 casos (1 de FIFO) |
| `fn_800FC72C` | code_800f7a88.c | mundo `t566/restosA/famD.poke`, `t568/scon4/pd/cobj.poke` · 2 fijos · 6 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 126/126 | 0 DISTINTOS (19 iguales; 126/126) |
| `fn_800F9A78` | code_800f7a88.c | mundo `t566/restosA/famD.poke`, `t568/scon4/pd/cobj.poke` · 2 fijos · 6 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 118/118 | 0 DISTINTOS (23 iguales; 118/118) |
| `fn_80103590` | code_80103550.c | aleatorio · --hard-floats · --strict-nan | 1000 | **0 DISTINTOS**; 16 iguales, 984 fallan los dos; 187/187 | (la misma) |
| `fn_801048C4` | code_80103550.c | mundo `t556/dibujo/8c4.poke` · 1 fijos · 2 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 722 iguales, 278 fallan los dos; 398/398 | 3 DISTINTOS en 18 casos (3 de FIFO) |
| `fn_80105AA0` | code_80103550.c | 1 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 193 iguales, 807 fallan los dos; 63/63 | 3 DISTINTOS en 18 casos (3 de FIFO) |
| `fn_8010DB34` | code_8010a6ac.c | mundo `t564/estela/db34.poke` · 2 fijos · 2 --retfix/--outstub · --strict-nan | 1000 | **0 DISTINTOS**; 852 iguales, 148 fallan los dos; 974/974 | 0 DISTINTOS (0 iguales; 648/974) |
| `fn_8011BFC0` | code_80115dbc.c | aleatorio · --hard-floats · --strict-nan | 1000 | **0 DISTINTOS**; 21 iguales, 979 fallan los dos; 226/226 | (la misma) |
| `fn_80115DFC` | code_80115dbc.c | aleatorio · --hard-floats · --strict-nan | 1000 | **0 DISTINTOS**; 1 iguales, 999 fallan los dos; 252/253 | (la misma) |
| `fn_8012D320` | code_80129894.c | mundo `t568/escenarios/pt/pt.poke` · 1 fijos · 1 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 160/160 | 0 DISTINTOS (13 iguales; 160/160) |
| `fn_801298D4` | code_80129894.c | mundo `t572/grandes/aab4.poke` · 1 fijos · 1 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 911/928 | 0 DISTINTOS (18 iguales; 277/928) |
| `fn_80145F2C` | code_80145bb4.c | mundo `t567/resto/w/strip.poke` · 2 fijos · 3 --follow · 1 --retfix/--outstub · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 138/138 | 3 DISTINTOS en 37 casos (3 de FIFO) |
| `fn_80146154` | code_80145bb4.c | mundo `t567/resto/w/strip.poke` · 2 fijos · 3 --follow · 1 --retfix/--outstub · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 217/217 | 3 DISTINTOS en 18 casos (3 de FIFO) |
| `fn_80146E5C` | code_80145bb4.c | mundo `t567/resto/w/strip.poke` · 2 fijos · 3 --follow · 1 --retfix/--outstub · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 478/478 | 3 DISTINTOS en 607 casos (3 de FIFO) |
| `fn_8014849C` | code_8014849c.c | mundo `t565/dibujos/bolt.poke`, `t565/dibujos/boltgeo.poke`, `t565/dibujos/boltz.poke` · 2 fijos · 1 --follow · 1 --retfix/--outstub · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 269/269 | 0 DISTINTOS (520 iguales; 209/269) |
| `fn_801488D0` | code_8014849c.c | mundo `t565/dibujos/bolt.poke`, `t565/dibujos/boltgeo.poke`, `t565/dibujos/boltz.poke` · 2 fijos · 1 --follow · 1 --retfix/--outstub · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 265/265 | 0 DISTINTOS (520 iguales; 203/265) |
| `fn_80149CC0` | code_8014849c.c | mundo `t565/dibujos/glow.poke`, `t565/dibujos/cam.poke`, `t565/dibujos/glowgeo.poke` · 8 --follow · 6 --retfix/--outstub · --strict-nan · --hard-floats | 60 | **0 DISTINTOS**; 12 iguales, 42 fallan los dos, ventana 4/0; 253/255 | 3 DISTINTOS en 52 casos (llamadas) |
| `fn_8014A0BC` | code_8014849c.c | mundo `t565/dibujos/glow.poke`, `t565/dibujos/cam.poke`, `t565/dibujos/glowgeo.poke` · 8 --follow · 6 --retfix/--outstub · --strict-nan · --hard-floats | 60 | **0 DISTINTOS**; 12 iguales, 42 fallan los dos, ventana 4/0; 180/182 | 3 DISTINTOS en 52 casos (3 de FIFO) |
| `fn_8014AC2C` | code_8014849c.c | mundo `t567/resto/w/ac2c.poke` · 3 fijos · 5 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 768/770 | 0 DISTINTOS (539 iguales; 303/770) |
| `fn_8014CB78` | code_8014cb78.c | mundo `t559/mixto/trail2.poke` · 1 fijos · --hard-floats | 1000 | **0 DISTINTOS**; 892 iguales, 108 fallan los dos; 258/258 | 0 DISTINTOS (192 iguales; 119/258) |
| `fn_8014CF80` | code_8014cb78.c | mundo `t559/mixto/trail2.poke` · 1 fijos · --hard-floats | 1000 | **0 DISTINTOS**; 892 iguales, 108 fallan los dos; 295/295 | 0 DISTINTOS (192 iguales; 125/295) |
| `fn_8014D41C` | code_8014cb78.c | mundo `t559/mixto/d41c.poke` · 2 fijos · 7 --follow · 1 --retfix/--outstub · --hard-floats | 1000 | **0 DISTINTOS**; 883 iguales, 117 fallan los dos; 511/511 | 0 DISTINTOS (190 iguales; 155/511) |
| `fn_8014E9E8` | code_8014cb78.c | mundo `t565/dibujos/ring.poke`, `t565/dibujos/cam.poke`, `t565/dibujos/ringgeo.poke` · 1 fijos · 8 --follow · 1 --retfix/--outstub · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 153/153 | 3 DISTINTOS en 10 casos (3 de FIFO) |
| `fn_8014EC4C` | code_8014cb78.c | mundo `t565/dibujos/ring.poke`, `t565/dibujos/cam.poke`, `t565/dibujos/ringgeo.poke` · 1 fijos · 8 --follow · 1 --retfix/--outstub · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 241/241 | 3 DISTINTOS en 10 casos (llamadas) |
| `fn_8014F010` | code_8014cb78.c | mundo `t565/dibujos/ring.poke`, `t565/dibujos/cam.poke`, `t565/dibujos/ringgeo.poke` · 1 fijos · 8 --follow · 1 --retfix/--outstub · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 177/177 | 3 DISTINTOS en 10 casos (3 de FIFO) |
| `fn_8014F2D4` | code_8014cb78.c | mundo `t565/dibujos/ring.poke`, `t565/dibujos/cam.poke`, `t565/dibujos/ringgeo.poke` · 1 fijos · 8 --follow · 1 --retfix/--outstub · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 265/265 | 3 DISTINTOS en 10 casos (llamadas) |
| `fn_80154CD0` | code_8014fdf0.c | mundo `t565/cuerda/rope.poke` · 1 fijos · 7 --follow · 4 --retfix/--outstub · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 251/251 | 3 DISTINTOS en 4 casos (3 de FIFO) |
| `fn_801550BC` | code_8014fdf0.c | mundo `t565/cuerda/rope.poke` · 1 fijos · 7 --follow · 4 --retfix/--outstub · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 285/285 | 3 DISTINTOS en 4 casos (3 de FIFO) |
| `fn_80155530` | code_8014fdf0.c | mundo `t565/cuerda/rope.poke` · 1 fijos · 7 --follow · 4 --retfix/--outstub · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 323/323 | 3 DISTINTOS en 4 casos (llamadas) |
| `fn_80153844` | code_8014fdf0.c | mundo `t565/cuerda/rib.poke` · 2 fijos · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 932 iguales, 68 fallan los dos; 229/229 | 0 DISTINTOS (35 iguales; 229/229) |
| `fn_80150FA0` | code_8014fdf0.c | mundo `t565/cuerda/wave.poke` · 1 fijos · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 344/344 | 0 DISTINTOS (393 iguales; 344/344) |
| `fn_8014FDF0` | code_8014fdf0.c | mundo `t565/cuerda/bolt.poke` · 3 fijos · 1 --follow · 1 --retfix/--outstub · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 302/302 | 0 DISTINTOS (397 iguales; 302/302) |
| `fn_80151C50` | code_8014fdf0.c | mundo `t571/combate/drw.poke` · 1 fijos · 5 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 203/203 | 0 DISTINTOS (858 iguales; 203/203) |
| `fn_80151F7C` | code_8014fdf0.c | mundo `t571/combate/drw.poke` · 1 fijos · 5 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 266/266 | 0 DISTINTOS (858 iguales; 266/266) |
| `fn_801523A4` | code_8014fdf0.c | mundo `t571/combate/drw.poke` · 1 fijos · 5 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 264/264 | 2 DISTINTOS en 1000 casos (llamadas) |
| `fn_8015F3A4` | code_8015f048.c | mundo `t565/dibujos/dsk.poke`, `t565/dibujos/cam.poke` · 1 fijos · 7 --follow · 1 --retfix/--outstub · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 936/936 | 3 DISTINTOS en 5 casos (3 de FIFO) |
| `fn_8000DA64` | dbgline.c | mundo `da64.args` · 1 fijos · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 879 iguales, 121 fallan los dos; 233/233 | 0 DISTINTOS (919 iguales; 196/233) |
| `interpretShapeAnimDisplayList` | pobj3.c | aleatorio · --hard-floats · --strict-nan | 1000 | **0 DISTINTOS**; 339 iguales, 615 fallan los dos; 95/201 | (la misma) |
| `psDispSub` | psdisp.c | --mode dsub · 1 --follow · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 448/448 | — |
| `psDispParticles` | psdisp.c | --mode disp · 7 --follow · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 921/929 | 0 DISTINTOS (849 iguales; 87/929) |
| `psDispSubAppSRT` | psdisp.c | --mode dsub · 6 --follow · --hard-floats | 1000 | **0 DISTINTOS**; 894 iguales, 106 fallan los dos; 655/655 | — |
| `psDispSubPointTrail` | psdisp.c | --mode dsub · 6 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 278/281 | 0 DISTINTOS (852 iguales; 280/281) |
| `psDispSubMakePolygon` | psdisp.c | --mode dsub · 6 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 759/760 | 1 DISTINTOS en 1000 casos (1 de FIFO) |
| `psDispSubAPPSRTPoint` | psdisp.c | --mode dsub · 6 --follow · --strict-nan · --hard-floats | 1000 | **0 DISTINTOS**; 882 iguales, 118 fallan los dos; 442/445 | 0 DISTINTOS (344 iguales; 442/445) |
| `fn_80012E20` | slib_memory.c | mundo `t557/tools/_t557/gx/heap.poke` · 1 fijos | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 107/107 | 0 DISTINTOS (0 iguales; 102/107) |
| `handle_tex_obj` | tex2d.c | aleatorio · --hard-floats · --strict-nan | 1000 | **0 DISTINTOS**; 868 iguales, 132 fallan los dos; 330/330 | (la misma) |
| `fn_80083E70` | tex2d.c | aleatorio · --hard-floats · --strict-nan | 1000 | **0 DISTINTOS**; 937 iguales, 63 fallan los dos; 55/55 | (la misma) |
| `HSD_ShadowStartRender` | shadow2.c | mundo `t77/ppcdiff/mundos/shadow.poke` · 1 fijos · --strict-nan | 1000 | **0 DISTINTOS**; 766 iguales, 210 fallan los dos, ventana 24/0; 154/170 | 0 DISTINTOS (70 iguales; 170/170) |

<!-- RKO (23/10/26 21:14) — T7.8 (S0): os/gx.c partido; find_tu y los callees de los otros ficheros de os/gx -->
## T7.8: os/gx partido por fichero del SDK
`port/src/os/gx.c` ya no existe: sus funciones están en `port/src/os/gx/gx_*.c`, una TU por fichero del SDK
(`GXTev.c` → `gx_tev.c`…; la tabla está en `gx_interno.h`, que guarda lo compartido). En ppcdiff:
- **Sin `--tu`.** `find_tu` busca también en `port/src/os/gx/*.c`: `tools/ppcdiff.py GXSetTevOrder` encuentra
  `gx_tev.c` solo. Las 114 funciones globales de os/gx salen cada una en su fichero (comprobado con todas).
- **Prototipos de varias líneas.** Una línea que acaba en «,» ya no cuenta como definición si el «)» que la cierra va
  seguido de «;». `GXInitTexObjLOD` salía en cuatro TU del juego que la declaran así; además, 8 funciones del juego que
  eran ambiguas por lo mismo (`HSD_TExpColorIn`, `fn_8002AB2C`, `psGenerateParticle`…) se encuentran ya solas, y 3 que
  solo encontraban una declaración (`C_MTXLightFrustum`, `sndSetAuxProcessingCallbacks` y `EFT_REG_CMD2…`, sin C en el
  port) piden `--tu` en vez de compilar una TU que no las define.
- **Los callees de los otros ficheros de os/gx se siguen por defecto** cuando la TU es uno de ellos: corren su C (el de
  `PPCDIFF_PORT`, en `libscon4_os.a`) y su asm, como cuando todo era la misma TU. Lo dice un aviso al empezar («TU de
  os/gx: se siguen los callees…»). Un `--stub` explícito los sustituye. Lo de fuera de os/gx (`OSRegisterVersion`,
  `msl_cosf`…) sigue en stub. Ojo: el C de esos callees es el de la build de `PPCDIFF_PORT`, no el fuente: tras tocar
  otro fichero de os/gx, `cmake --build` antes de pasar ppcdiff.
- **Comprobado** con la herramienta y la TU de antes (`--tu gx.c` entero, build de HEAD) frente a las de ahora (sin `--tu`,
  build privada): `GXCallDisplayList` (sigue a gx_geometry.c), `GXLoadTexObj` (a gx_init.c y gx_bump.c),
  `GXSetTexCopyDst` (a gx_texture.c), `GXSetTevOrder` y `GXInitLightSpot`, 1000 casos, con y sin `--fifo`: el mismo
  resultado (iguales, fallan los dos, DISTINTOS y cobertura); solo cambian los avisos y la línea «en el C: …» de `--fifo`.
  Con `--fifo`, `GXCallDisplayList` y `GXSetTevOrder` dan 3 DISTINTOS de FIFO, antes y ahora: el asm escribe su
  CALL_DL/BP y el C de os/gx aún no (es lo que hacen T7.8-T7.9).

### La FIFO de os/gx, primera mitad (T7.8)
<!-- RKO (23/10/26 22:32) — T7.8: tablas de P1 (píxel y copia) y P2 (transformaciones y geometría) y la revisión, copiadas de sus informes -->

**Regla aprendida:** validar una función de gx con sus callees de GX en `--stub` esconde las escrituras que faltan en esos
callees. Así se escaparon los BP de bpMask de `__GXFlushTextureState`/`__GXSetIndirectMask` (los encontró la revisión).
Cuando los callees tengan C, se repite sin `--stub`. `GXInit` escribe en MMIO (0xCC000006), y el intérprete de ppcdiff
todavía no lo admite: se validó con una copia privada (`build/t78/p1/tools_mmio`).

#### P1: píxel, copia, varios e init

Todas con ppcdiff --fifo, PPCDIFF_PORT=build/t78/p1/gcc y 1000 casos. Ninguna tiene mundo de T5.x: las entradas son aleatorias, con los argumentos fijados que se indican. Resultado = 0 DISTINTOS en la FIFO y en la memoria, salvo que se diga otra cosa.

| Función | Fichero | Qué escribe (FIFO; __GXData) | Opciones | Resultado |
|---|---|---|---|---|
| GXSetPixelFmt | gx_pixel.c | si peCtrl cambia: BP peCtrl, genMode bit 9 y dirtyState\|=4; si p2f==4: cmode1 (id 0x42) y BP cmode1; bpSentNot=0 | --arg pix:0..7 (8/9 de los casos) | 997 iguales, 3 fallan los dos, 53/53 |
| GXSetFieldMode | gx_pixel.c | lpSize bit 22 + BP; __GXFlushTextureState; BP 0x68\|field; __GXFlushTextureState | --stub __GXFlushTextureState | 1000 iguales, 30/30 |
| GXSetZMode | gx_pixel.c | zmode + BP; bpSentNot | — | 1000, 13/13 |
| GXSetColorUpdate | gx_pixel.c | cmode0 bit 3 + BP | — | 1000, 11/11 |
| GXSetAlphaUpdate | gx_pixel.c | cmode0 bit 4 + BP | — | 1000, 11/11 |
| GXSetFog | gx_pixel.c | BP 0xEE/0xEF/0xF0/0xF1/0xF2 (A/B/C de la niebla, color); bpSentNot | --hard-floats --strict-nan, type 0/2/8/A | 1000, 133/133 |
| GXSetBlendMode | gx_pixel.c | cmode0 + BP | — | 1000, 21/21 |
| GXSetDither | gx_pixel.c | cmode0 bit 2 + BP | — | 1000, 11/11 |
| GXSetDstAlpha | gx_pixel.c | cmode1 + BP | — | 1000, 15/15 |
| GXSetFieldMask (nueva) | gx_pixel.c | BP 0x44 | — | 1000, 14/14 |
| GXSetZCompLoc | gx_pixel.c | peCtrl bit 6 + BP | — | 1000, 13/13 |
| GXSetFogRangeAdj | gx_pixel.c | con enable, BP 0xE9-0xED; BP 0xE8 | --arg table:80C00000 | 1000, 73/73 |
| GXSetCopyFilter | gx_framebuf.c | BP 0x01-0x04 (muestras) y 0x53/0x54 (filtro vertical) | --arg sample:80C00000, vfilter:80C00100 | 1000, 130/130 |
| GXSetDispCopyGamma | gx_framebuf.c | cpDisp bits 7-8 (sin FIFO) | — | 1000, 5/5 |
| GXSetCopyClamp | gx_framebuf.c | cpDisp y cpTex bits 0-1 | — | 1000, 22/22 |
| GXSetDispCopySrc | gx_framebuf.c | cpDispSrc/cpDispSize | — | 1000, 31/31 |
| GXSetDispCopyDst | gx_framebuf.c | cpDispStride | — | 1000, 13/13 |
| GXSetDispCopyYScale | gx_framebuf.c | BP 0x4E; cpDisp bit 10; devuelve las líneas del XFB | --hard-floats --strict-nan | 1000, 50/51 |
| GXCopyDisp | gx_framebuf.c | zmode/cmode0 (con clear), peCtrl, src/size/stride, BP 0x4B y cpDisp (0x52, bit 14) | — | 1000, 90/90 |
| GXSetCopyClear | gx_framebuf.c | BP 0x4F/0x50/0x51; gxi_copy_clear_z | — | 1000, 30/30 |
| GXSetTexCopySrc | gx_framebuf.c | cpTexSrc/cpTexSize (sin cambios) | — | 1000, 31/31 |
| GXSetTexCopyDst | gx_framebuf.c | cpTex, cpTexZ, cpTexStride (sin cambios; sigue a __GetImageTileCount) | — | 1000, 76/76 |
| GXSetDispCopyFrame2Field (nueva) | gx_framebuf.c | cpDisp y cpTex bits 12-13 | — | 1000, 9/9 |
| GXCopyTex | gx_framebuf.c | como GXCopyDisp con cpTex (bit 14 = 0) y peCtrl para Z | — | 1000, 99/99 |
| GXClearBoundingBox (nueva) | gx_framebuf.c | BP 0x550003FF y 0x560003FF | — | 1000, 14/14 |
| GXSetMisc | gx_misc.c | sin FIFO (sin cambios) | — | 1000, 37/37 |
| GXFlush (nueva) | gx_misc.c | __GXSetDirtyState si está sucio; 8 u32 a 0; PPCSync | --stub PPCSync,__GXSetDirtyState | 1000, 23/23 |
| GXPixModeSync | gx_misc.c | BP peCtrl; bpSentNot | — | 1000, 9/9 |
| __GXInitRevisionBits | gx_init.c | 8 CP 0x80+i (vatB), XF 0x1000=0x3F, XF 0x1012=1, BP 0x5800000F | — | 1000, 105/105 |
| GXInit | gx_init.c | BP 0x69/0x46 (reloj del bus), CP 0x20 perfSel, XF 0x1006, BP 0x23/0x24/0x67 + lo de antes | ppcdiff normal | 1000 «ventana solo asm» (sth a 0xCC000006), 348/384 |
| GXInit | gx_init.c | ídem | intérprete privado con MMIO (build/t78/p1/tools_mmio, PPCDIFF_ROOT=repo) + --stub __GXFlushTextureState,__GXSetIndirectMask,__GXSetTmemConfig | 1000 iguales, 384/384 |

Sin validar, con su motivo:
- GXDrawDone: el asm espera la interrupción de fin de dibujo, en un bucle de OSSleepThread que en ppcdiff no termina. En el port sigue inmediato.
- GXWaitDrawDone y GXSetDrawDoneCallback: no cambian.
- GXPeekARGB: lee la MMIO del EFB; no cambia (T5.67).
- PPCSync: el asm es `sc`, que hace parar al intérprete.
- __GXDefaultTex/TlutRegionCallback: no cambian y no escriben en la FIFO.

Con los callees de P2 seguidos (su C de las 21:45), GXInit da 3 DISTINTOS: su __GXFlushTextureState todavía no escribe el BP de bpMask. Hay que repetir GXInit, GXSetFieldMode y GXFlush sin --stub cuando P2 termine.

Mutaciones (tools/mut.py, 300 casos, sobre copias en build/t78/p1/mut/src con el include absoluto): 13/13 detectadas. GXSetFog 4/4, GXCopyDisp 3/3, GXSetCopyClear 1/1, GXSetDispCopyYScale 2/2, __GXInitRevisionBits 2/2 y GXFlush 1/1.

gxdec en vscom / sg4_vscom (3000 frames):
| Build | Frames con error | Errores en el byte 0 | Bytes recorridos | Órdenes | Dibujos | Arranque |
|---|---|---|---|---|---|---|
| S0 (base) | 2946 / 2946 | 1773 / 1757 | 2300 / 2316 | 2300 / 2316 | 0 | 0 B |
| solo P1 (build/t78/p1/aislado) | 2946 / 2946 (mismos opcodes) | 0 / 0 | 626 405 / 626 501 | 203 793 / 203 825 | 0 | 321 B, 60 órdenes, ok |
| P1 + P2 (21:45) | 0 / 0 | — | 436,9 M / 419,3 M (100 %) | 21,4 M / 17,6 M | 3 772 229 / 2 865 860 | 570 B, 92 órdenes, ok |

#### P2: transformaciones, geometría, atributos y listas de dibujo

| Función | Fichero | Qué escribe | Opciones | Casos | Resultado |
|---|---|---|---|---|---|
| `GXProject` | gx_transform.c | nada (lector; 0 escrituras en los dos lados) | --hard-floats | 1000 | **0 DISTINTOS**; 673 iguales, 327 fallan los dos; 93/93 |
| `GXSetProjection` | gx_transform.c | XF 0x61020 + 6 parámetros (bits) + tipo; projType/projMtx, bpSentNot=1 | --hard-floats | 1000 | **0 DISTINTOS**; 939 iguales, 61 fallan los dos; 41/41 |
| `GXSetProjectionv` | gx_transform.c | **nueva** (era UNIMPL): igual que GXSetProjection desde ptr[0..6] | --hard-floats | 1000 | **0 DISTINTOS**; 937 iguales, 63 fallan los dos; 35/35 |
| `GXGetProjectionv` | gx_transform.c | nada (lector) | aleatorio | 1000 | **0 DISTINTOS**; 939 iguales, 61 fallan los dos; 18/18 |
| `GXLoadPosMtxImm` | gx_transform.c | XF 0xB0000\|id·4 + 12 palabras | --hard-floats | 1000 | **0 DISTINTOS**; 937 iguales, 63 fallan los dos; 20/20 |
| `GXLoadNrmMtxImm` | gx_transform.c | XF 0x80000\|(id·3+0x400) + 9 palabras (3×3 de la 3×4) | aleatorio | 1000 | **0 DISTINTOS**; 937 iguales, 63 fallan los dos; 20/20 |
| `GXSetCurrentMtx` | gx_transform.c | matIdxA y __GXSetMatrixIndex(0) | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 13/13 |
| `GXLoadTexMtxImm` | gx_transform.c | XF (id·4 o (id-0x40)·4+0x500, cuenta 8/12) + 12 u 8 palabras | aleatorio | 1000 | **0 DISTINTOS**; 939 iguales, 61 fallan los dos; 45/45 |
| `__GXSetViewport` | gx_transform.c | XF 0x5101A + sx, sy, sz, ox, oy, oz (antes shim nulo) | --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 36/36 |
| `GXSetViewportJitter` | gx_transform.c | viewport en __GXData + __GXSetViewport, bpSentNot=1 | --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 22/22 |
| `GXSetViewport` | gx_transform.c | viewport en __GXData + __GXSetViewport, bpSentNot=1 | --hard-floats | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 18/18 |
| `GXGetViewportv` | gx_transform.c | nada (lector) | aleatorio | 1000 | **0 DISTINTOS**; 937 iguales, 63 fallan los dos; 9/9 |
| `GXSetScissor` | gx_transform.c | BP suScis0 y suScis1, bpSentNot=0 | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 30/30 |
| `GXGetScissor` | gx_transform.c | nada (lector) | aleatorio | 1000 | **0 DISTINTOS**; 762 iguales, 238 fallan los dos; 18/18 |
| `GXSetScissorBoxOffset` | gx_transform.c | **nueva** (era UNIMPL): BP 0x59, bpSentNot=0 | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 16/16 |
| `GXSetClipMode` | gx_transform.c | **nueva** (era UNIMPL): XF 0x1005, bpSentNot=1 | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 10/10 |
| `__GXSetMatrixIndex` | gx_transform.c | CP 0x30 + XF 0x1018 (matIdxA) o CP 0x40 + XF 0x1019 (matIdxB), bpSentNot=1 | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 33/33 |
| `__GXSetDirtyState` | gx_geometry.c | SUTexRegs, BPMask, GenMode, VCD, VAT, VLim según dirtyState; dirtyState=0 | stub SUTexRegs/BPMask | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 32/32 |
| `GXBegin` | gx_geometry.c | estado sucio + flush si vNumNot/bpSentNot = 0 + u8 tipo\|fmt + u16 n | stub SUTexRegs/BPMask · flush.poke | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 52/52 |
| `__GXSendFlushPrim` | gx_geometry.c | 0x98 + u16 vNum + (vNum·vLim+3)/4 palabras 0, bpSentNot=1 | flush.poke | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 34/34 |
| `GXSetLineWidth` | gx_geometry.c | lpSize + BP lpSize, bpSentNot=0 | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 16/16 |
| `GXSetPointSize` | gx_geometry.c | lpSize + BP lpSize, bpSentNot=0 (antes shim nulo) | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 16/16 |
| `GXEnableTexOffsets` | gx_geometry.c | suTs0[coord] + BP, bpSentNot=0 | aleatorio | 1000 | **0 DISTINTOS**; 937 iguales, 63 fallan los dos; 18/18 |
| `GXSetCullMode` | gx_geometry.c | genMode y dirtyState\|=4 (sin FIFO, como el SDK) | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 10/10 |
| `GXSetCoPlanar` | gx_geometry.c | **nueva** (era UNIMPL): genMode bit 19 + BP 0xFE080000 + BP genMode | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 13/13 |
| `__GXSetGenMode` | gx_geometry.c | BP genMode, bpSentNot=0 | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 9/9 |
| `GXSetVtxDesc` | gx_attr.c | vcdLo/vcdHi/normales, dirtyState\|=8 (sin FIFO) | 27 --arg | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 155/155 |
| `__GXSetVCD` | gx_attr.c | CP 0x50 vcdLo, CP 0x60 vcdHi, XF 0x1008 (colores/normales/texturas), bpSentNot=1 | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 47/47 |
| `__GXCalculateVLim` | gx_attr.c | vLim (sin FIFO) | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 73/73 |
| `GXClearVtxDesc` | gx_attr.c | vcd a 0 (POS directo), dirtyState\|=8 (sin FIFO) | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 14/14 |
| `GXSetVtxAttrFmt` | gx_attr.c | vatA/B/C, dirtyState\|=0x10, dirtyVAT (sin FIFO) | 20 --arg | 1000 | **0 DISTINTOS**; 968 iguales, 32 fallan los dos; 151/151 |
| `GXSetVtxAttrFmtv` | gx_attr.c | **nueva** (era UNIMPL): SETVAT por la lista, dirtyState/dirtyVAT (sin FIFO) | mundo vatlist.poke · 1 --arg | 1000 | **0 DISTINTOS**; 974 iguales, 26 fallan los dos; 160/160 |
| `__GXSetVAT` | gx_attr.c | CP 0x70\|i, 0x80\|i, 0x90\|i por VAT sucio; dirtyVAT=0 | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 34/34 |
| `GXSetArray` | gx_attr.c | CP 0xA0\|a (base & 0x3FFFFFFF) + CP 0xB0\|a (paso) (antes shim nulo) | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 17/17 |
| `GXInvalidateVtxCache` | gx_attr.c | u8 0x48 (antes shim nulo) | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 4/4 |
| `GXSetTexCoordGen2` | gx_attr.c | XF 0x1040+dst y 0x1050+dst + matIdx + __GXSetMatrixIndex(dst+1) | 34 --arg | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 160/160 |
| `GXSetNumTexGens` | gx_attr.c | genMode + XF 0x103F, dirtyState\|=4 | aleatorio | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 15/15 |
| `GXCallDisplayList` | gx_displaylist.c | estado sucio + flush + 0x40, dirección tal cual, nbytes | stub SUTexRegs/BPMask · flush.poke | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 28/28 |

Todas con `--fifo --strict-nan --cases 1000` y PPCDIFF_PORT=build/t78/p2/gcc. «stub SUTexRegs/BPMask» = `--stub guest___GXSetSUTexRegs,guest___GXUpdateBPMask` (gx_texture.c y gx_bump.c no son de P2). Mundos en build/t78/p2/mundos/: flush.poke (vNum·vLim pequeño y vNumNot/bpSentNot = 0 en la mitad) y vatlist.poke (lista de GXVtxAttrFmtList en 0x80C00000). Las `--arg` recorren src/func/attr por residuo para cubrir todas las ramas.
Sin stubs (siguiendo el C actual de __GXSetSUTexRegs y __GXUpdateBPMask): GXBegin, GXCallDisplayList y __GXSetDirtyState dan DISTINTOS de FIFO (el asm escribe sus BP y el C aún no): pendiente de quien haga gx_texture.c/gx_bump.c.

**Mutaciones** (tools/mut.py, 300 casos, `--check-base`; build/t78/p2/mut/mut.sh): **26/26 detectadas** en 15 funciones (GXSetScissor 1, __GXSetViewport 3, __GXSendFlushPrim 2, GXSetTexCoordGen2 5, __GXSetVCD 2, __GXSetVAT 2, GXCallDisplayList 1, GXBegin 1, GXLoadNrmMtxImm 1, GXLoadTexMtxImm 1, __GXSetMatrixIndex 1, GXSetArray 2, GXSetCoPlanar 1, GXSetProjectionv 1, GXSetPointSize 1). La de la máscara de GXSetArray (0x3FFFFFFF → 0x1FFFFFFF) solo se ve con una base con el bit 29 (`--arg base:A1234560:2:0`).

**gxdec en vscom/sg4_vscom** (3000 frames, SCON4_GXFIFO=bufer SCON4_GXFIFO_GXDEC=1):
| Escenario | Build | Frames con error | Bytes recorridos | Órdenes | Dibujos | Vértices |
|---|---|---|---|---|---|---|
| vscom | S0 (línea base) | 2946 de 2995 (opcode: 0xd8×1773, 0x01×1012, 0xc6×161) | 2300 de 95 825 744 | 2300 | 0 | 0 |
| vscom | solo P2 (build/t78/p2/solo) | **0 de 2995** | 432 379 100 de 432 379 100 (100 %) | 20 421 450 | 3 772 229 | 93 513 367 |
| vscom | P2 + P1 a las 21:27 (build/t78/p2/gcc) | 0 de 2995 | 435 746 005 (100 %) | 21 094 831 | 3 772 229 | 93 513 367 |
| sg4_vscom | S0 (línea base) | 2946 de 2995 (0xd8×1757, 0x01×1028, 0xc6×161) | 2316 de 139 334 516 | 2316 | 0 | 0 |
| sg4_vscom | solo P2 | **0 de 2995** | 414 793 788 (100 %) | 16 640 701 | 2 865 860 | 79 733 216 |
Con solo P2, SCON4_PAD_LOG (incluido el hash de .data..bss), las escenas y el informe de UNIMPL son idénticos byte a byte a los de S0 en los dos escenarios. Con P1 a medias (gx_pixel/gx_framebuf de las 21:27) las escenas, botones y UNIMPL son iguales pero el hash de .data..bss cambia desde el frame 1 (estado sombra nuevo de P1 en __GXData).

**Funciones del juego** (las 64 de T7.7 con sus mundos de build/t77/ppcdiff/lista_*.tsv, más `--follow` de sus GX de P2, flush.poke y stub SUTexRegs/BPMask; 2ª pasada = además PSMTX*/HSD_CObjGetViewingMtx/fn_800880D4/C_MTXOrtho seguidos, porque las matrices de la pila ya llegan a la FIFO): **0 DISTINTOS en las 64**.
| Función | TU | GX de P2 seguidos | Pasada | Casos | Resultado |
|---|---|---|---|---|---|
| `fn_8007D978` | code_8007a850.c | GXBegin, GXLoadPosMtxImm, GXSetLineWidth | 1ª | 1000 | **0 DISTINTOS**; 870 iguales, 130 fallan los dos; 61/61 |
| `fn_8007D860` | code_8007a850.c | GXBegin, GXLoadPosMtxImm, GXSetLineWidth | 1ª | 1000 | **0 DISTINTOS**; 453 iguales, 547 fallan los dos; 70/70 |
| `fn_8007CCC8` | code_8007a850.c | GXBegin, GXLoadPosMtxImm, GXSetLineWidth | 2ª (+ matrices) | 1000 | **0 DISTINTOS**; 366 iguales, 634 fallan los dos; 120/120 |
| `fn_8007D0B0` | code_8007a850.c | GXBegin, GXLoadPosMtxImm | 2ª (+ matrices) | 1000 | **0 DISTINTOS**; 129 iguales, 616 fallan los dos, ventana 255/0; 130/130 |
| `fn_8007CEA8` | code_8007a850.c | GXBegin, GXLoadPosMtxImm | 2ª (+ matrices) | 1000 | **0 DISTINTOS**; 129 iguales, 616 fallan los dos, ventana 255/0; 130/130 |
| `fn_8007C924` | code_8007a850.c | GXBegin, GXLoadPosMtxImm | 2ª (+ matrices) | 1000 | **0 DISTINTOS**; 94 iguales, 906 fallan los dos; 233/233 |
| `fn_8007D2B8` | code_8007a850.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXLoadPosMtxImm, GXProject | 1ª | 1000 | **0 DISTINTOS**; 969 iguales, 31 fallan los dos; 362/362 |
| `fn_8007B478` | code_8007a850.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 53 iguales, 947 fallan los dos; 75/75 |
| `fn_800D3CC8` | code_800cf300.c | GXBegin, GXClearVtxDesc, GXLoadPosMtxImm, GXLoadTexMtxImm, GXSetCurrentMtx, GXSetNumTexGens, GXSetVtxAttrFmt, GXSetVtxDesc | 2ª (+ matrices) | 1000 | **0 DISTINTOS**; 425 iguales, 575 fallan los dos; 125/125 |
| `fn_800E43A8` | code_800d9434.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 883 iguales, 117 fallan los dos; 163/163 |
| `fn_800E4634` | code_800d9434.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 883 iguales, 117 fallan los dos; 88/88 |
| `fn_80101B08` | code_800f7a88.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 240/240 |
| `fn_8010098C` | code_800f7a88.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 167/167 |
| `fn_800FB3E0` | code_800f7a88.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 192/192 |
| `fn_800FD9CC` | code_800f7a88.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 100/100 |
| `fn_800FF850` | code_800f7a88.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 154/154 |
| `fn_800FE8D8` | code_800f7a88.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 138/138 |
| `fn_800FC72C` | code_800f7a88.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 126/126 |
| `fn_800F9A78` | code_800f7a88.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 118/118 |
| `fn_80103590` | code_80103550.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 16 iguales, 984 fallan los dos; 187/187 |
| `fn_801048C4` | code_80103550.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 722 iguales, 278 fallan los dos; 398/398 |
| `fn_80105AA0` | code_80103550.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 193 iguales, 807 fallan los dos; 63/63 |
| `fn_8010DB34` | code_8010a6ac.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 852 iguales, 148 fallan los dos; 974/974 |
| `fn_8011BFC0` | code_80115dbc.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 21 iguales, 979 fallan los dos; 226/226 |
| `fn_80115DFC` | code_80115dbc.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1 iguales, 999 fallan los dos; 252/253 |
| `fn_8012D320` | code_80129894.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 160/160 |
| `fn_801298D4` | code_80129894.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 911/928 |
| `fn_80145F2C` | code_80145bb4.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 138/138 |
| `fn_80146154` | code_80145bb4.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 217/217 |
| `fn_80146E5C` | code_80145bb4.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 478/478 |
| `fn_8014849C` | code_8014849c.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 269/269 |
| `fn_801488D0` | code_8014849c.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 265/265 |
| `fn_80149CC0` | code_8014849c.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXProject | 1ª | 60 | **0 DISTINTOS**; 12 iguales, 42 fallan los dos, ventana 4/0; 253/255 |
| `fn_8014A0BC` | code_8014849c.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXProject | 1ª | 60 | **0 DISTINTOS**; 12 iguales, 42 fallan los dos, ventana 4/0; 180/182 |
| `fn_8014AC2C` | code_8014849c.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 768/770 |
| `fn_8014CB78` | code_8014cb78.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 892 iguales, 108 fallan los dos; 258/258 |
| `fn_8014CF80` | code_8014cb78.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 892 iguales, 108 fallan los dos; 295/295 |
| `fn_8014D41C` | code_8014cb78.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXProject | 1ª | 1000 | **0 DISTINTOS**; 883 iguales, 117 fallan los dos; 511/511 |
| `fn_8014E9E8` | code_8014cb78.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXProject | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 153/153 |
| `fn_8014EC4C` | code_8014cb78.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXProject | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 241/241 |
| `fn_8014F010` | code_8014cb78.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXProject | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 177/177 |
| `fn_8014F2D4` | code_8014cb78.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXProject | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 265/265 |
| `fn_80154CD0` | code_8014fdf0.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXProject | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 251/251 |
| `fn_801550BC` | code_8014fdf0.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXProject | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 285/285 |
| `fn_80155530` | code_8014fdf0.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXProject | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 323/323 |
| `fn_80153844` | code_8014fdf0.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 932 iguales, 68 fallan los dos; 229/229 |
| `fn_80150FA0` | code_8014fdf0.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 344/344 |
| `fn_8014FDF0` | code_8014fdf0.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 302/302 |
| `fn_80151C50` | code_8014fdf0.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXProject | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 203/203 |
| `fn_80151F7C` | code_8014fdf0.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXProject | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 266/266 |
| `fn_801523A4` | code_8014fdf0.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXProject | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 264/264 |
| `fn_8015F3A4` | code_8015f048.c | GXBegin, GXGetProjectionv, GXGetViewportv, GXProject | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 936/936 |
| `fn_8000DA64` | dbgline.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 879 iguales, 121 fallan los dos; 233/233 |
| `interpretShapeAnimDisplayList` | pobj3.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 339 iguales, 615 fallan los dos; 95/201 |
| `psDispParticles` | psdisp.c | GXBegin, GXClearVtxDesc, GXEnableTexOffsets, GXGetProjectionv, GXLoadPosMtxImm, GXLoadTexMtxImm, GXSetArray, GXSetCullMode, GXSetCurrentMtx, GXSetLineWidth, GXSetPointSize, GXSetTexCoordGen2, GXSetVtxAttrFmt, GXSetVtxDesc | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 921/929 |
| `psDispSubPointTrail` | psdisp.c | GXBegin, GXClearVtxDesc, GXSetCurrentMtx, GXSetLineWidth, GXSetVtxDesc | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 278/281 |
| `psDispSubMakePolygon` | psdisp.c | GXBegin, GXClearVtxDesc, GXSetCurrentMtx, GXSetVtxDesc | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 759/760 |
| `psDispSubAPPSRTPoint` | psdisp.c | GXBegin, GXClearVtxDesc, GXSetCurrentMtx, GXSetLineWidth, GXSetPointSize, GXSetVtxDesc | 1ª | 1000 | **0 DISTINTOS**; 882 iguales, 118 fallan los dos; 442/445 |
| `fn_80012E20` | slib_memory.c | GXBegin, GXLoadPosMtxImm, GXSetCurrentMtx, GXSetVtxAttrFmt, GXSetVtxDesc | 2ª (+ matrices) | 1000 | **0 DISTINTOS**; 371 iguales, 629 fallan los dos; 107/107 |
| `handle_tex_obj` | tex2d.c | GXBegin, GXLoadPosMtxImm | 2ª (+ matrices) | 1000 | **0 DISTINTOS**; 787 iguales, 213 fallan los dos; 330/330 |
| `fn_80083E70` | tex2d.c | GXBegin | 1ª | 1000 | **0 DISTINTOS**; 937 iguales, 63 fallan los dos; 55/55 |
| `HSD_ShadowStartRender` | shadow2.c | GXBegin, GXLoadPosMtxImm, GXSetCurrentMtx, GXSetProjection, GXSetScissor, GXSetViewport, GXSetVtxAttrFmt, GXSetVtxDesc | 2ª (+ matrices) | 1000 | **0 DISTINTOS**; 749 iguales, 218 fallan los dos, ventana 33/0; 154/170 |
| `psDispSub` | psdisp.c | GXBegin, GXClearVtxDesc, GXSetCurrentMtx, GXSetVtxDesc | 1ª | 1000 | **0 DISTINTOS**; 1000 iguales, 0 fallan los dos; 448/448 |
| `psDispSubAppSRT` | psdisp.c | GXBegin, GXClearVtxDesc, GXSetCurrentMtx, GXSetVtxDesc | 1ª | 1000 | **0 DISTINTOS**; 894 iguales, 106 fallan los dos; 655/655 |

#### Revisión

| Prueba | Antes (HEAD o S0) | P1 + P2 | Con los arreglos de R |
|---|---|---|---|
| RAM HEAD frente al árbol (vscom y sg4_vscom; frames 300, 1200, 2100, 2700 y 2990) | — | __GXData: 7-9 palabras por volcado. Fuera de __GXData: 6 palabras, DrawDone 0→1 y pad41 de HSD_VIStatus ×5 (0x750D81→0) | Iguales que con P1 + P2, byte a byte. pad41 queda fijo a 0 con el memset |
| SCON4_PAD_LOG | — | Columna 6 (hash de .data..bss) distinta en las 2996 filas; columna 7 (montón) y el resto, iguales | Igual a P1 + P2 en las 2996 filas |
| PAD-ESCENA, informe de UNIMPL y stderr | — | Iguales. En stderr solo cambian los +0x del host en GXInit y las rutas | Iguales |
| Frame data de fd_golpe y fd_golpe_sg4 | — | Volcado y tabla iguales a HEAD | Iguales a HEAD |
| gxdec en vscom | S0: 2946/2995 frames con error (opcodes 0xd8, 0x01 y 0xc6); 2300 B recorridos | 0/2995; 436,9 MB al 100 %; 3,77 M dibujos | 0/2995; 438,7 MB al 100 %; inicio 570→715 B |
| gxdec en sg4_vscom | — | 0/2995; 419,3 MB | 0/2995; 420,9 MB |
| Sombra de __GXData frente al registro de gxdec, en cada frame | — | Iguales: genMode, lpSize, suScis0/1, cmode0/1, zmode, peCtrl, iref, vcdLo/Hi, vatA0, vatB, vatC, matIdxA/B (CP y XF) y proyección. Distintos: tevc, teva y tref (TEV), suTs0/1 (texturas) y vatA1-7 | Lo mismo: lo que queda es todo de T7.9 |
| ppcdiff --fifo de P1 (9 funciones, semillas y mundos nuevos) | GXSetFieldMode sin stub: 3 de 3 DISTINTOS | GXSetPixelFmt, GXSetFog, GXCopyDisp, GXCopyTex, GXSetDispCopyYScale, GXSetFogRangeAdj y GXSetCopyFilter: 0 DISTINTOS | GXSetFieldMode: 1000 iguales. GXInit (int. MMIO, sin stubs): 300/300 |
| ppcdiff --fifo de P2 (11 funciones y 2 de cobertura completa) | — | GXBegin, GXCallDisplayList, GXSetTexCoordGen2 (2310 casos y 1100 casos, 160/160), GXSetVtxAttrFmt (1700 casos, 151/151), GXLoadPosMtxImm, __GXSetViewport, GXSetScissor, __GXSetVCD y GXSetProjection: 0 DISTINTOS | — |
| ppcdiff --fifo de 5 funciones del juego, con las GX de P1 y P2 seguidas | — | fn_800D3CC8, HSD_ShadowEndRender, fn_80085B2C, HSD_ShadowStartRender y fn_8007D978: 0 DISTINTOS | HSD_ShadowEndRender, siguiendo también GXInvalidateTexAll: 0 DISTINTOS |
| Los arreglos de R por separado | __GXFlushTextureState, __GXSetIndirectMask y GXInvalidateTexAll: 8/0 escrituras; __GXSetTmemConfig: 32/0 | — | Los cuatro: 1000 iguales, cobertura del 100 % |
| Presets (copias privadas) | — | — | linux-gcc 56/56, sin-sdl 51/51, ubsan 55/55, ventana 58/58; 0 avisos nuevos (210, como HEAD) |
| tools/check.sh | — | — | OK (pasos 1-8) |
| ninja | — | — | G4NJDA: main.dol OK. SG4JDA: main.dol OK. build.ninja vuelve a G4NJDA |


## T7.9: registros de hardware, copias de TU de os/gx y la FIFO de os/gx (2/2)
<!-- RKO (24/10/26 18:09) — T7.9: herramientas de P3 y tablas de P1 (TEV y bump), P2 (texturas y luces) y P3 (__GXInitGX), copiadas de sus informes -->

### `--mmio descartar|registrar`
- **Sin la opción, nada cambia:** una escritura en un registro de hardware (0xCC000000-0xCC00FFFF, fuera de la FIFO) sigue
  saliendo como «ventana solo asm». Comprobado byte a byte con la herramienta de HEAD: fn_80030E48 (1000 casos, -v),
  GXSetFog (`--fifo --hard-floats --strict-nan`), GXInit (`--fifo`, 300) y GXSetTevOrder (`--fifo`). El intérprete va igual de
  rápido (189 M instr/s).
- **`descartar`:** el intérprete acepta lecturas y escrituras de 1 a 8 B en esa ventana; las guarda en `ppc_mmio_mem` (a 0 en cada
  caso, en los dos lados) y las relee, como hacen los GXPoke* con el registro 1 del PE. Lo de más de 8 B (dcbz, lmw/stmw, psq)
  sigue fallando.
- **`registrar`:** además anota en orden (dirección, tamaño, valor) cada escritura del asm y del C, y las compara después de la FIFO y
  antes de la memoria (una de 8 B cuenta como dos de 4, la alta primero). Mensajes: «caso N: MMIO distinta en la escritura n.º K
  (de A/C): asm=0xCC000006←0x0 (u16) C=…», «MMIO con distinto número de escrituras…» y, en el resumen, «MMIO (--mmio registrar): N casos
  con las mismas escrituras[; solo el asm escribe MMIO: E …]». Si el C no escribe ninguna, «solo el asm escribe MMIO» no cuenta como
  DISTINTO.
- **En el port**, el C escribe en registros de hardware con `gxi_mmio_w16/w32` (os/gx, `gx_interno.h`): guardan el valor en
  `gxi_mmio[0x10000]`, una copia en el host que no es RAM de consola y que solo sirve para releer y para el gancho de ppcdiff
  (`gxi_mmio_gancho`, referencia débil del arnés). Si la dirección no es de registros (un `__peReg` al azar en ppcdiff), la escritura
  va a la RAM de consola, igual que el sth del asm.
- Ejemplo: `PPCDIFF_PORT=build/t79/p3/gcc tools/ppcdiff.py GXInit --fifo --mmio registrar --cases 300` → 300 iguales y «300 casos con
  las mismas escrituras» (antes, 300 «ventana solo asm»). Prueba `t_mmio` en `test_interp` (28 comprobaciones: fallo sin la opción,
  relectura, gancho, stfd partido, FIFO aparte, dcbz).

### `--tu-orig RUTA` y `mut.py` con os/gx
- `--tu-orig` dice de qué TU original es copia la `--tu`: añade `-iquote` de su carpeta (la copia encuentra `gx_interno.h`) y, si es de
  os/gx, sigue los callees de los otros ficheros como con la original. `tools/mut.py` lo pasa siempre y reconoce las diferencias «MMIO».
- Ejemplo: `tools/mut.py GXSetZMode --tu port/src/os/gx/gx_pixel.c --batch LOTE.tsv --check-base --after '^void GXSetZMode' -- --fifo`
  → 3/3 mutaciones detectadas (antes, «compilation terminated»).

### P1: TEV y bump (gx_tev.c, gx_bump.c)
Las 23 funciones de GXTev.c y GXBump.c que hay en el DOL (7 de GXBump en 0x8018513C-0x801853B0 y 16 de GXTev en
0x801853B0-0x80185AD0, idénticas en G4NJDA y SG4JDA) escriben su FIFO con `gxi_write_ras_reg` (0x61 + la palabra). Todas con
`--fifo --strict-nan`, PPCDIFF_PORT=build/t79/p1/gcc, sin stubs: **0 DISTINTOS en FIFO y memoria y cobertura del 100 %**.
No están en el DOL (no se portan): GXSetIndTexMtx, GXSetIndTexOrder, GXSetTevIndWarp/Tile/BumpST/BumpXYZ/Repeat, GXSetTevClampMode.

| Función | Qué escribe (FIFO; __GXData) | Opciones | Iguales / fallan los dos | Cobertura |
|---|---|---|---|---|
| GXSetTevIndirect | BP 0x10+stage con los 10 campos (utc_lod y alpha_sel por la pila); bpSentNot | — | 1000 / 0 | 27/27 |
| GXSetIndTexCoordScale (nueva) | IndTexScale0 (+0x128, etapas 0-1) o IndTexScale1 (+0x12C, 2-3) e id 0x25/0x26; BP releído; otra etapa, solo bpSentNot | --arg ind_state 0-3 | 1000 / 0 | 81/81 |
| GXSetNumIndStages (nueva) | genMode bits 16-18, dirtyState\|=6 (sin FIFO) | — | 1000 / 0 | 9/9 |
| GXSetTevDirect | GXSetTevIndirect(stage, 0…), seguida | — | 1000 / 0 | 18/18 |
| __GXUpdateBPMask | nada (`blr` en las dos versiones) | — | 200 / 0 | 1/1 |
| GXSetTevOp | BP tevc y BP teva (tablas del DOL); bpSentNot | --arg stage:0, mode 0-4 | 1000 / 23 | 35/35 |
| GXSetTevColorIn / AlphaIn | tevc/teva a-d y BP | — | 1000 / 63 | 17/17 |
| GXSetTevColorOp / AlphaOp | op, bias, scale, clamp, out y BP | — | 1000 / 48 | 26/26 |
| GXSetTevColor | BP RA, BG, BG, BG | — | 1000 / 0 | 24/24 |
| GXSetTevColorS10 (nueva) | RA, BG, BG, BG con campos de 11 bits (color = puntero a 8 B BE; la llama HSD_SetTevRegAll) | — | 1000 / 63 | 25/25 |
| GXSetTevKColor | BP RA y BG con 8 en los bits 20-23 | — | 1000 / 0 | 25/25 |
| GXSetTevKColorSel / KAlphaSel | tevKsel[stage>>1] y BP releído | — | 1000 / 12 | 23/23 |
| GXSetTevSwapMode | teva bits 0-3 y BP | — | 1000 / 63 | 18/18 |
| GXSetTevSwapModeTable | tevKsel[2t] y BP, tevKsel[2t+1] y BP | — | 1000 / 64 | 32/32 |
| GXSetAlphaCompare | BP 0xF3 (antes, nula) | — | 1000 / 0 | 17/17 |
| GXSetZTexture (nueva) | BP 0xF4 (bias) y 0xF5 (Z8→0, Z16→1, otro→2; op) | --arg fmt 0x11/0x13/0x16 | 1000 / 0 | 35/35 |
| GXSetTevOrder | texmapId, tevTcEnab, tref y BP; bpSentNot, dirtyState\|=1 | --arg color:FF, map:FF/0x105, coord:3 | 1000 / 94 | 103/103 |
| GXSetNumTevStages | genMode bits 10-13, dirtyState\|=4 (sin FIFO) | — | 1000 / 0 | 10/10 |

Mutaciones: 21/21 detectadas en 16 funciones. **32 funciones del juego** que llaman a TEV o bump, con `--follow` de las de P1:
0 DISTINTOS (HSD_SetTevRegAll con pokes de las marcas de validez, 46/48; HSD_TExpSetReg con el mundo
build/t79/p1/mundos/texpsetreg.poke, cobertura del 43 al 63 %). `psDispParticles` con `--strict-nan` da 1 DISTINTO que no es de
TEV: un NaN de `ps_fifo_f32` (caso 871, asm 0xFFFFFFFF, C 0x7FC00000; ver la revisión).

### P2: texturas y luces (gx_texture.c, gx_light.c)
30 funciones con `--fifo --strict-nan --cases 1000`, PPCDIFF_PORT=build/t79/p2/gcc, sin stubs de GX (mundos en build/t79/p2/mundos/,
órdenes en build/t79/p2/lista1.tsv): **0 DISTINTOS en todas**.

| Función | Qué escribe (FIFO; __GXData) | Opciones | Resultado |
|---|---|---|---|
| GXLoadLightObjImm | XF 0x10, (0x600+idx·16)\|0xF0000, 3 ceros, color y 12 floats como palabras; bpSentNot=1 (antes, nula) | --hard-floats, light 1…0x80 | 937 iguales, 63 fallan los dos; 31/31 |
| GXSetChanCtrl | XF 0x100E+(chan&3); +0x1010/0x1011 con chan 4/5; bpSentNot | chan 0-5, attn_fn 0-2 | 1000; 44/44 |
| GXSetNumChans | genMode b4-6, XF 0x1009, dirtyState\|=4 | — | 1000; 15/15 |
| GXSetChanAmbColor / MatColor | XF 0x100A/0x100C+idx; amb/matColor[idx] | chan 0-5 | 1000; 57/58 (un `blr` muerto) |
| GXInitLight{Attn,Spot,DistAttn,Pos,Dir,Color} | solo el objeto | --hard-floats | 937-939 iguales; 100 % |
| __SetSURegs | suTs0/1[tcoord] + BP de los dos; bpSentNot=0 | tmap 0-7 | 1000; 40/40 |
| __GXSetSUTexRegs | __SetSURegs por etapa | sutex.poke | 1000; 94/95 (rama i<0 inalcanzable) |
| GXLoadTexObjPreLoaded | 6 BP + BP de TLUT (CI); tImage0/tMode0, dirtyState\|=1 | tex.poke, id 0-7 | 896 iguales; 95/95 |
| GXLoadTexObj | callback de región + lo anterior | tex.poke | 864 iguales; 21/21 |
| GXLoadTlut | flush, BP loadTlut0/1, flush; copia en la región | callback de TLUT, name 3/0x13/0 | 794 iguales; 38/38 |
| GXSetTex/TlutRegionCallback (nuevas) | +0x4C8/+0x4CC; devuelven el anterior | — | 1000; 5/5 |
| GXInitTexObj/CI/LOD, GXInitTlutObj, regiones, GXGetTexBufferSize, __GetImageTileCount… | sin FIFO; el objeto como el SDK | fmt, filtros y tamaños | 100 % (GXInitTexCacheRegion 60/61: tamaño par no válido excluido, el asm usa un r9 sin iniciar) |

Las tres de T7.8 que iban con `__GXSetSUTexRegs` en stub, ahora sin stubs (flush.poke + sutex.poke): GXBegin 1000 iguales 52/52,
GXCallDisplayList 28/28, `__GXSetDirtyState` 32/32. **Las 64 funciones del juego de T7.7-T7.8**, sin esos stubs: 64/64 con 0 DISTINTOS
(tabla en build/t79/p2/tabla_juego.md). **9 del juego que cargan texturas y luces**, siguiendo sus GX: HSD_LObjSetup (899 iguales,
89/89), HSD_LObjSetupInit (692/751), HSD_SetupChannel, HSD_DisableChannelLighting, HSD_StateSetNumChans, HSD_TObjSetup (tobj.poke,
163/183), fn_800E592C y fn_800E5A84 (eft.poke) y fn_8007B5A4: 0 DISTINTOS. Mutaciones a mano: 13/13.
**Fallo destapado:** los GXTlutObj locales del port (pila del host) llevaban basura en los bits 21-23 del BP 0x64 y en las TlutRegions
de __GXData (+0xA-0xB), porque GXInitTlutObj conserva esos campos sin escribirlos. memset solo en la rama del port de eft_main.c,
d_put.c, psdisp.c y tobj3.c (fn_800E5A84: de 3 DISTINTOS a 0).

### P3: __GXInitGX, GXPoke* y métricas
Todas con `--fifo --mmio registrar --strict-nan`, PPCDIFF_PORT=build/t79/p3/gcc, sin stubs de GX: **0 DISTINTOS en FIFO, memoria y MMIO**.

| Función | Fichero | Qué escribe | Opciones | Resultado |
|---|---|---|---|---|
| GXPokeAlphaMode / AlphaRead / AlphaUpdate / BlendMode / ColorUpdate / DstAlpha / Dither / ZMode | gx_misc.c | registros 0-4 del PE (sth; los RMW releen el registro 1) | `--poke __peReg:CC001000:2:0 --poke __cpReg:CC000000:2:0` | 1000 cada una; 711-723 iguales; MMIO igual; 100 % |
| GXClearGPMetric | gx_perf.c | sth 4 en `__cpReg+4` | ídem | 1000; 4/4 |
| GXSetGPMetric | gx_perf.c | XF 0x1006, BP 0x23/0x24/0x67, CP 0x20 (perfSel), sth en `__cpReg+6`; perf0/perf1/perfSel, bpSentNot | --arg perf0 0-0x24, perf1 0-0x17; pokes del anterior | 3000 iguales; 526/530 (4 `b` muertos) |
| GXInit | gx_init.c | lo de T7.8 + el sth en `__cpReg+6` + __GXInitGX (seguida) | --retfix VIGetTvFormat 0/1/2/5/3 | 500 + 1000; 384/384 |
| __GXInitGX | gx_init.c | sus 75 llamadas en el orden del asm; callbacks de región por GFNP; identidad 3×4 y GXTexObj locales BE | --retfix VIGetTvFormat 0/1/2/5/3/FFFFFFFF, pokes de __peReg/__cpReg y viHeight | 600 + 1000; 590/590 |

Mutaciones con mut.py: 9/9 válidas detectadas (GXSetGPMetric 3, __GXInitGX 4, GXPokeBlendMode 1, GXPokeAlphaMode 1; aparte, la
prueba de mut.py con GXSetZMode, 3/3); dos equivalentes (el sth trunca a 16 bits; un RMW de GXPokeDither que solo se ve en secuencia).
Fuera del alcance (no por tiempo): `__GXFifoInit` y `__GXPEInit` llaman a `__OSSetInterruptHandler`/`__OSUnmaskInterrupts`, que el port no
tiene (cambiaría unos UNIMPL por otros), y GXSetCPUFifo/GXSetGPFifo pasan por OSDisable/RestoreInterrupts, que adelantan el tiempo virtual.

### Revisión (T7.9)
<!-- RKO (24/10/26 18:53) — T7.9: tabla del revisor (R) -->
| Prueba | Resultado |
|---|---|
| ppcdiff --fifo, 17 funciones de GX con semillas y mundos nuevos (build/t79/rev/mundos: texr, sutexr, dput, tobjr) | 0 DISTINTOS: `__GXInitGX` 1200 casos con `--mmio registrar` (VIGetTvFormat también -1 y 4; `__peReg`/`__cpReg` al azar en 1/4), 944 iguales, 588/590; GXInit 800/800 (MMIO 800 iguales); GXLoadTexObj 1500 y GXLoadTexObjPreLoaded 1000; GXLoadLightObjImm 1200; GXSetTevOrder 1500; GXSetChanCtrl 1500; GXSetGPMetric 2000 (528/530); GXPokeBlendMode 1200; GXPokeZMode 800; GXSetTevColorS10, GXSetIndTexCoordScale, GXSetZTexture y GXLoadTlut 1000; `__GXSetSUTexRegs` 1500; GXBegin sin stub 1000; GXSetTevSwapMode 800 |
| ppcdiff --fifo, funciones del juego que dibujan | psDispSub 1500/1500 (448/448), HSD_LObjSetup 1200, **fn_80085D44** (d_put.c, sin validar por P2) 1500 casos 0 DISTINTOS 80 %, psDispParticles 2000/2000; HSD_TObjSetup 1 DISTINTO por NaN → arreglado (abajo) |
| `__GXInitGX` frente al asm, leído entero | las ~75 llamadas en el orden del DOL y con sus argumentos (colores, 0.0/1.0/0.1, identidad, viewport, niebla, FieldMode, YScale con fdivs) |
| ppcdiff de HEAD frente al de ahora, sin `--mmio` | GXSetTevSwapModeTable `--fifo`, GXInit `--fifo` y HSD_LObjSetup: stdout y stderr idénticos byte a byte |
| `--mmio registrar`, control negativo | cambios de valor, tamaño o dirección detectados; **quitar la única escritura MMIO (GXClearGPMetric vacía, GXPokeAlphaUpdate sin su sth) no se detectaba** → arreglado: «el C no escribe ninguna» solo se acepta con un C sin modelo de MMIO (`gxi_mmio_gancho` sin enlazar); con el modelo sale «MMIO con distinto número de escrituras asm=1 C=0». 5/5 mutaciones; sin falsos positivos en 12 funciones (`__GXInitGX`, GXInit, métricas y los 8 GXPoke*) |
| mut.py `--tu-orig` con gx_tev.c | GXSetTevSwapModeTable: 3/3 de las no equivalentes |

**`--strict-nan` destapa sumas planas en f32:** `psDispSubMakePolygon` sumaba `px + ux` con `+`: GCC conmuta el `addss` y con dos NaN
devuelve el de `ux`, mientras Gekko (`fadds f2, f23, f26`) devuelve el de frA; y un inf − inf con `-` plano da 0xFFC00000 en x86
(0x7FC00000 en Gekko). Arreglado con PPC_FADDS/PPC_FSUBS/PPC_FDIVS en el orden del asm en `psDispSubMakePolygon`,
`psDispSubPointTrail` (src/game/psdisp.c) y `TObjSetupMtx` (modo UV, src/game/tobj3.c). Con una build instrumentada, ningún NaN
pasa por `gxfifo_f32` en los 21 escenarios: no cambiaba frames reales. Abierto (bajo): `psDispSubMakePolygon` llamada directa con
formas enormes al azar (semilla 31337, casos 1767, 2027, 2802 y 2992) llena el registro de llamadas del arnés (MAXEV 4096).

## T7.10: la cámara de HSD y la auditoría de llamadas a GX
<!-- RKO (24/10/26 20:16) — T7.10: tablas de A1 (límite de frame y cámara) -->
**Las llamadas a GX que el C del port se saltaba** no las ve ppcdiff de la propia función si nadie la valida con `--fifo`, ni gxdec
(no da error si falta un registro): los .dff del port salían NEGROS porque `HSD_CObjSetCurrent` no programaba viewport, scissor ni
proyección («estado de GX (F7): en el port no se programan»). **`tools/gx_omitidas.py`** compara, por función con C propio, las
llamadas a GX*/__GX* del asm (tools/callgraph.py) con las del C (objdump del .a), siguiendo los ayudantes que solo existen en el port y
las funciones del DOL que el asm lleva en línea: `tools/aislar.sh -m 2G python3 tools/gx_omitidas.py [--port BUILD] [--tsv F] [--todas]`
(302 MiB, 1,6 s; su primera versión recorría el grafo por caminos y llegó a 25 GiB: memoizar por nodo). Sobre 3266 funciones: en HEAD
solo `HSD_CObjSetCurrent`; en el árbol de T7.10, 0. Lista informativa de 24 funciones con alguna GX menos veces en el C que en el asm
(cuentas, sin revisar a mano; casi todas, llamadas que el asm duplica por rama, ya validadas con `--fifo` en T7.7-T7.9).

| Función | Casos | Iguales / fallan los dos | DISTINTOS | Notas |
|---|---|---|---|---|
| GXCopyDisp (con el límite de copia; dos semillas) | 2000 | 2000 / 0 | 0 | 90/90; el límite no escribe en la FIFO ni cambia nada en modo gancho |
| HSD_VICopyEFB2XFBPtr | 1000 | 939 / 61 | 0 | |
| HSD_VICopyXFBASync | 1000 | 614 / 0 | 0 | 386 «solo C» (ventana); necesita un mundo con un XFB libre y la espera de dibujo a 0 |
| HSD_VIPostRetraceCB | 1000 | 196 / 595 | 0 | 209 no soportados: validación débil |
| HSD_CObjSetCurrent (parte de GX portada: viewport/jitter, scissor, proyección de las pasadas 0 y 3) | 3000 + 3000 | 3000 / 0 cada una | 0 | `--strict-nan`, sin stubs de GX ni de matrices; pasada 0 y 3, proyección 1/2/3, jitter en 1 de cada 4; vista fija y cámara realista (con datos basura, la matriz de vista `roll2upvec`/`C_MTXLookAt` da NaN de otro payload: anterior a T7.10 y no es de GX) |

Las pasadas 1 y 2 (`setupTopHalfCamera`/`setupBottomHalfCamera`) siguen sin portar: ningún escenario las alcanza.

### Revisión (T7.10)
<!-- RKO (24/10/26 20:46) — T7.10: resultados del revisor (R) -->
- `HSD_CObjSetCurrent --fifo` con el mundo `build/t710/rev/cam.poke` y las semillas 4242 y 777: 3000/3000 iguales en cada una, 0 DISTINTOS
  (cobertura 79 %: falta el tipo de proyección no válido, el pánico y las pasadas 1/2); el asm de las pasadas 0 y 3 cuadra en orden y
  argumentos (escalas en doble, fsubs, `__cvt_fp2unsigned`, tipo de proyección).
- **`tools/gx_omitidas.py` tiene falsos negativos** (media, abierto): compara conjuntos de nombres, así que si el asm llama a la misma
  función de GX en dos ramas y el C quita una, no sale (control: sin el GXSetScissor de la pasada 3, «0 omitidas»; sin el
  GXGetProjectionv de psDispParticles, sí sale). Las cuentas de objdump no sirven sin más (GCC fusiona llamadas iguales; un ayudante
  estático cuenta una vez). La lista informativa de 24 funciones lo cubre a medias: 5 revisadas a mano, todas benignas.

## T5.76: la orden entera en la cabecera
<!-- RKO (29/10/26 10:50) — T5.76 -->
La primera línea de la salida de `tools/ppcdiff.py` es `# orden: cd CARPETA && [PPCDIFF_ROOT=… PPCDIFF_PORT=…] tools/ppcdiff.py FUNC …`,
con la orden entera (todas las opciones, incluidas `--follow`, `--stub`, `--strict-nan`, `--alias` y `--poke`, con comillas de shell),
impresa de una vez antes de los casos: basta copiarla para repetir una validación (en T5.75 el revisor no pudo reproducir las cifras de un
agente que no guardó sus opciones). El resto de la salida no cambia: mut.py, ppcdiff_all.py y check.sh la siguen leyendo igual
(comprobado con mutaciones de fn_80030E48 y ppcdiff_all -j 4; cifras idénticas antes y después en fn_80132098, fn_8012592C, fn_80030E48,
SEQ_RegCMD1 y seq_opcode_group_22). **Límite conocido:** ppcdiff compara solo contra el DOL de G4NJDA; el C bajo `SCON4()` está sin
validar contra SG4JDA (modo SG4JDA previsto en T5.77).

## T5.77: modo SG4JDA (`--version SG4JDA`)
<!-- RKO (29/10/26 16:42) — T5.77 -->
`tools/ppcdiff.py FUNC --version SG4JDA [opciones de siempre]` compara el C del port con el asm de **SCON4**: carga la ISO de SG4JDA (o
`orig/SG4JDA/sys/main.dol`, o `build/SG4JDA/main.dol` sobre la ISO de G4NJDA), el port corre con `gmem_scon4 = 1` (lo pone `dol_load` por el
sha1; el arnés lo comprueba) y los tamaños, constantes y tablas de salto salen del asm de SG4JDA; los nombres de la cueva salen en los
informes. `--cave` interpreta siempre los rangos «cueva» de docs/scon4/inventory.csv (en vez de tomar EXI2_*/DBWrite por stubs); un bloque
C2 se prueba suelto (`tools/ppcdiff.py scon4_c2_X --version SG4JDA`: su `b` final vuelve como un `blr`, `--cave-ret`). Sin la opción, todo
igual que antes (comprobado byte a byte con 11 validaciones). Con mut.py, las opciones de ppcdiff van tras `--`.

**Pruebas:** funciones sin `SCON4()` dan lo mismo en los dos modos; una mutación dentro de una rama `SCON4()` solo la ve el modo SG4JDA.
**Destapó** el fallo de `SLIB_MainPause` (T5.2): el C de HEAD daba 3 DISTINTOS solo en SG4JDA. **Límites:** las máscaras de argumentos de
los stubs (callgraph argregs) siguen saliendo de G4NJDA; los C2 que leen registros del llamador (el r25 de throw_break_check) o volátiles
que dejan los callees (el r0 de start_menu_debug) necesitan el contexto real o seguir los callees: validación parcial.

## T5.80: funciones locales del DOL, argumentos de 64 bits y límites vistos en el cierre
<!-- RKO (04/11/26 22:36) — T5.80 -->
- **Una función local del DOL (`scope:local` en symbols.txt) se llama en el port «Nombre_DIRECCIÓN»** (GetDates_8016D0E4). Para que
  ppcdiff la ejecute hay que definirla con ese nombre y enlace externo; si queda `static` con otro nombre, el asm la toma por UNIMPL y el
  C del llamador la ejecuta: sale «sin portar» o DISTINTOS (así se cazó GetDates en T5.80).
- **Argumento de 64 bits (OSTime):** una TU envoltorio con el nombre del DOL y `(u32 hi, u32 lo, …)` (llega en r3:r4); el bloque del SO
  del port se copia tal cual con un guion (build/t580/p3/tools/mk_ostime.py) para validar el mismo texto.
- **`--arg`/`--poke` leen hexadecimal** (`type:10` es 0x10). **ppcdiff repone toda la MEM1 en cada caso,** también la pila del
  intérprete: el asm ve ceros en la pila sin escribir. **`--stub memset`** solo sustituye el memset del asm (el C usa el del host).
- **Métodos por GFNCALL:** para comparar sus argumentos, el `--stub` tiene que ser una función cuyo callgraph lea todos sus registros
  (HSD_CObjGetFlags solo lee r3 y escondía la clave).
- **Límites:** `--outstub` escribe una sola palabra (HSD_ArchiveLoad se queda en el 54 %: el stub de DVDReadPrio no rellena la cabecera);
  quitar con mut.py la única llamada de la TU a un callee lo saca de los stubs y el asm lo ejecuta (mutación «equivalente» en falso; poner
  `--stub` explícito). ppcdiff y mut.py no encuentran funciones definidas con una macro («TU no encontrada»).

## T8.5: modo dirigido «card» (`--mode card`)
<!-- RKO (16/11/26 16:09) — T8.5 -->
Para el código de tarjeta del juego (memory_card.c, code_80088390.c, code_8008eba0.c). Sin `--mode card` la salida es la de siempre (6
validaciones idénticas byte a byte a la herramienta anterior).
```
tools/ppcdiff.py FUNC --mode card [--mode-opt res.NOMBRE=v,v*N,…|…] [--mode-opt ready=K] [--mode-opt nores] [--mode-opt noout]
```
- **El mundo de cada caso:** el estado de la operación `lbl_8020CD78` (nombre «[S]NARUTO4_DATA_sys» según `--version`, canal, campos +0x90…+0xB4
  y búferes de 0x4000 en +0xC0/+0xC4/+0xCC, con la suma propia buena la mitad de las veces), 2 `CARDStat` en `lbl_8022C1E8` (gameName
  G4NJ/SG4J/G3NJ/otro), 2 `CARDFileInfo` en `lbl_8022C1C0`, las .sbss por canal (0x80277160-0x80277190), las ranuras de TPL y la cabecera
  `lbl_8020BE90`. Papeles por nombre de argumento: `cchan`, `cop`, `chdr`, `cstat`, `cfi`, `cbuf` (alineado a 32 salvo 1/8), `ctpl`, `cdesc`.
- **Guiones de resultados:** cada stub `CARD*` devuelve el siguiente valor del guion de su función en ese caso (agotado, repite el último; no
  gasta azar). `CARDGetResultCode`: BUSY × 0-3 y el final; los demás: BUSY × 1-2 en 1/4 de los casos y el final; el final es READY 1/K
  (`ready=K`, 3 por defecto) o un código de error; `CARDProbe` da 1 en 3/4. `res.NOMBRE` fija el guion (alternativas por caso); `--retfix`
  manda sobre el guion. `nores` lo apaga y `noout` no escribe las salidas.
- **Las salidas de los stubs con READY** (CARDGetStatus, Open/CreateAsync, GetSectorSize, GetSize, GetWorkArea, GetSerialNo, FreeBlocks) se
  escriben igual en los dos lados, también en la pila (el asm escribe en la del intérprete; el C, en el puntero que guarda el envoltorio).
- **Control:** las mutaciones de `memory_card_mount` salen 3/3 con el modo, 0/3 sin él y 1/3 con `nores`; R detectó 12 de 13 mutaciones
  suyas en las ramas de error. Las funciones definidas con una macro (memory_card_read/write) necesitan `--tu` y, en mut.py,
  `--after '^#define'`.
- **Lecciones:** las palabras de banderas con patrón de NaN (0xFFF7FFFF) esconden mutaciones sin `--strict-nan`; los módulos de `--retfix` y
  `--poke` también tienen que ser coprimos; ppcdiff no ve la espera activa de `CARDGetResultCode` (el arnés no tiene busy ticks): la cubre
  `test_tarjeta`.

## T8.9: modo dirigido «musyx» (`--mode musyx`)
<!-- RKO (18/11/26 22:04) — T8.9 -->
Para el C de MusyX del port (`port/src/musyx/`). Sin `--mode musyx` la salida es la de siempre (5 validaciones idénticas byte a byte,
una con `--mode card`). Código detrás de `opt_mode == M_MUSYX` en `tools/ppcdiff.py` y `tools/ppcdiff/harness.c`.
```
tools/ppcdiff.py FUNC --mode musyx [--mode-opt bancos=fpack/X.fpk,…] [--mode-opt lleno=K] [--mode-opt nobsearch] [--mode-opt notrans]
```
- **El modo:** `gos_sonido_fijar(1)` y `gos_musyx_fijar(1)` (las entradas de la API toman el C, no el shim); `find_tu` busca también en
  `port/src/musyx/*.c` (no hace falta `--tu`).
- **Bancos reales:** 5 bancos pequeños de la ISO (stg 015 y 002, unite 009 y 008, chr dog), sacados con `fpk_ref.py` al directorio de la
  ejecución (nunca versionados; ojo: una ejecución matada los deja en `build/ppcdiff/<f>/r*/mx/`, a LIMPIEZA). `bancos=` elige otros.
- **El mundo de cada caso:** copias de los bancos y un clon la mitad de las veces (referencias de muestras compartidas); un **banco
  sintético** (ningún banco de GNT4 trae curvas, mapas, capas ni canciones: listas con rangos, un .poo sin algunos id, un grupo de canción con
  MIDISETUP y a veces un tipo de grupo inválido); grupos apilados con la semántica de libs/musyx (tablas, `gsDefault`/`gsCurrent`
  coherentes); tablas llenas a 255-256 / 2047-2048 / 127-128 con probabilidad 1/K (`lleno=K`, 4); `sndActive = 0` en 1/8; otra
  `GSTACK_INST` en 1/8; 64 `dspVoice` coherentes; `aramQueueLo/Hi.valid` 0-15.
- **Stubs con resultado real:** `sndBSearch` (la búsqueda binaria con la clave del comparador), `hwTransAddr` (identidad),
  `salCalcVolume` (escribe los 9 floats de `SAL_VOLINFO`, también en la pila), `ARQPostRequest` (llama a su callback en los dos lados,
  como el ARQ síncrono del port); `nobsearch`/`notrans` apagan los dos primeros.
- **Papeles** por el nombre del parámetro de libs/musyx: cid/sid/mid/fid/id, gid/sgid, prj_data/sdir/pool|data/samples|smp_data (los cuatro
  del mismo banco), fx, fxNum/size, aramInfo, newsmp, n, dataType, remove|irq_call, smpBase/aramBase, smpLength/aramSize, p1/p2, v.
- **Lecciones:** `--strict-nan` siempre (u16 0x7FFF/0xFF pasan por NaN); funciones con esperas incrustadas (`aramInit`, `aramStoreData`)
  necesitan el ARQ que completa, o el C se cuelga; `--follow` hacia la ARAM dispara el tiempo por caso; módulos de `--arg`/`--poke`
  coprimos. Lo que lee MMIO de la DSP o la AI no se prueba aquí: `test_dsp`.

## T8.10: mundos de voces, trabajos y volúmenes del modo musyx
<!-- RKO (19/11/26 01:20) — T8.10 -->
- **`mx_voces()`** (A), al final de `world_musyx` (no mueve el azar de T8.9): `synthVoice[voiceNum]` con voces libres, vivas y bloqueadas,
  listas de prioridad ordenadas (`voicePrioSortRootList`…), `voiceList`, cadenas child/parent con su `VID_LIST`, vids ordenados que a
  veces dan la vuelta en 0xFFFFFFFE, `synth_last_*`. Papeles nuevos: `mxsv`, `mxvi`, `mxvid`, `mxprio`, `mxmaxv`, `mxalloc`, `mxfxf`,
  `mxmast`, `mxref` (alias por nombre de parámetro: svoice, vi, voice, vid, voiceID, prio, maxVoices, allocId, fxFlag, isMaster, ref…).
- **`mx_trabajos()`** (C), después: `synthJobTable` con sus 32 × 3 colas doblemente enlazadas a partir de los `SYNTH_QUEUE` de las voces,
  `jobTabIndex` y `synthJobTableIndex` coherentes. Sin él, `synthAddJob` daba un 82 % de «fallan los dos».
- **`--mode-opt mxvol`** (R): volúmenes realistas en faders, `synthTrackVolume`, `synthFlags`, `synthRealTime` y en cada voz (volumen,
  `lastVolFaderScale` igual al calculado la mitad de las veces, pista, reverb, trémolo, envolvente con igualdad, `cFlags`, `midiDirtyFlags`,
  lpf, edad). Sin la opción no consume azar.
- Mundos fijos para caminos raros con `--poke @fichero` (B: `build/t810/b/cadena.pokes`, mapas → capas con entradas 0xC000). Con `--follow`
  el asm no registra las llamadas del seguido: un seguido que llama a otra función sustituida da falsos DISTINTOS.

## T8.11: mundo de macros del modo musyx
<!-- RKO (19/11/26 03:24) — T8.11 -->
- **`mx_macros()`** (A), después de `mxvol`: seis programas sintéticos de 64 pasos con todas las órdenes del switch de `macHandleActive`
  (también inexistentes y con el bit 7), las que acaban el bucle raras (para llegar a los 32 pasos); cada voz con `addr`/`curAddr` válidos
  (paso < 32), `callStack` de 4, trampas, cola de mensajes, `sInfo` -1, `macState` coherente con las listas activa y de tiempo (ordenada por
  `wait`, con empates). Papeles `mxstep` (`cstep`) y `mxmst` (`newState`). Stubs con resultado real: `dataGetMacro` (un programa o NULL
  1/8) e `inpGetChannelDefaults` (64 CHANNEL_DEFAULTS de 9 B, lpf desalineados). Líneas de C al final, solo para su función objetivo
  (`DoSetPitch` con `sInfo`/`playFrq` coherentes: el bucle de `kf` no tiene tope; curvas reales; volúmenes en los topes).
- **Varios agentes en una TU:** `--stub` no sustituye en el C una función definida en la misma TU: validar con `--tu COPIA --tu-orig ORIGINAL`,
  con una copia que solo tenga el bloque propio.

## T8.12: mundos de entradas MIDI y ADSR del modo musyx
<!-- RKO (19/11/26 08:56) — T8.12 -->
- **`mx_macros12`** (A, al final de `mx_macros`, solo con sus 24 funciones: indicador `mx_a12`): `synthGlobalVariable` y locales en los bordes
  de s16, grupos de teclas pequeños, `mesgWrite` sin tope 1/8, `synthMessageCallback` (cb2) 3/4 y `para[0]`/`para[1]` por orden (escala 0 o
  negativa, `isVar` 0/0x80, estudio < 8, macro 0xFFFF o la de una voz). Stubs con resultado real: `inpGetExCtrl`, `vidGetInternalId`,
  `inpGetMidiCtrl`. Operador y comparación con `--arg op:0..4` y `--arg cmp:0/1`.
- **`mx_entradas()`** (C, tras `mx_macros`): los arrays de controladores de snd_midictrl (7/8 bits, bordes 0x3F/0x40, RPN 0/0x7F7D/0x7F7E),
  `CHANNEL_DEFAULTS`, banderas globales, últimas notas, `inpAuxA`/`B` y, por voz, las 15 `CTRL_DEST` (0-4 fuentes, `combine` 0 en la primera
  3/4), LFO, `orgVolume`, `macStartTime`. Papeles `mxctrl`, `mxchan`, `mxset`, `mxval`, `mxsv2`, `mxcdest`, `mxscale`, `mxcomb`, `mxstudio`,
  `mxindex`, `mxbool` (con alias; solo se aplican a las `inp*` y `_GetInputValue`).
- **`mx_adsr()`** (B, al final de `world_musyx`, solo con sus 15 funciones: `mx_b12`): ADSR_VARS en cada estado y modo (lineal y dB/DLS,
  tiempos 0, `sLevel` 0, 1-2 y máximo, `currentIndex` con la mitad baja 0x8000) y los argumentos de la API (ids vivos, muertos y
  `SND_ID_ERROR`). Papeles sin alias (solo por `--mode-args`): `mxadsr`, `mxrt`, `mxtc`, `mxout2`, `mxnpara`, `mxaux`/`mxaux2`, `mxmidi`/`mxmidi2`,
  `mxomode`, `mxast`. La variádica: `--va u32×6`.
- Orden en `world_musyx`: `mx_voces` → `mx_trabajos` → `mxvol` → `mx_macros` (+ `mx_macros12`) → `mx_entradas` → `mx_adsr`; cada uno gasta azar
  después de lo anterior.

## T8.13: mundo de la DSP del modo musyx
<!-- RKO (19/11/26 12:27) — T8.13 -->
- **`mx_dsp()`** (A, al final de `world_musyx`, solo con funciones de hw_dspctrl): 64 `dspVoice` coherentes (estado, flags, `changed`, rampas,
  `_PB` con su ARAM), `dspStudio` (STD/DPL2, maestro, entradas, aux A/B, listas `voiceRoot` y `alien`), `dspCmdList`, `salFrame`/`salAuxFrame`,
  HRTF, compresor y `__OSBusClock`. Papeles `mxnsd`, `mxstp`, `mxdspv`. Stubs con resultado real solo para `salBuildCommandList`
  (`salCheckVol…`/`sal_setup_dspvol` simulados, `adsrHandle`, `adsrSetup`, `salSynthSendMessage` de las voces virtuales y una «lista larga» para
  el segundo MORE).
- **`mx_b13`** (B): callbacks sintéticos cb5/cb6 (auxiliar y mensajes), papeles `mxvox`/`mxvl`/`mxvr` (`SortVoices`) y **una arena para
  `salMalloc*`** (las reservas al azar se solapaban y escondían una mutación de `memset`).
- **`mx_c13()`** (C, solo con `salCalcVolume` y `sndBSearch`): `SAL_VOLINFO`, tablas de volumen y panorama, y los 5 comparadores de consola de
  `sndBSearch`; papeles `mxvinf`…`mxbcmp`. `sndSqrt` devuelve f64 (sin `frsp`): sus llamadores, con `--follow sndSqrt,sndCos`.

## T8.14: mundos del secuenciador, streams, 3D y auxiliares
<!-- RKO (19/11/26 16:23) — T8.14 -->
- **`mx_seq()`** (A, indicador `mx_a14`, papeles `mxsq*`): instancias de secuencia, pistas con eventos de todos los tipos, tempo, la cola de
  eventos y notas vivas. **`mx_b14_mundo()`** (B, `mx_b14`, callbacks cb7/cb8, papeles `mxb14a`/`b`): streams en cada estado, muestras virtuales,
  tablas de tono. **`mx_c14_mundo()`** (C, `mx_c14`, cb9 de oclusión, papeles `mxc14a`…`g` y `mxc14f1`…`f6`): emisores y oyentes 3D,
  `SND_AUX_REVERBHI`/`SND_AUX_DELAY` con búferes y parámetros, y búferes auxiliares con valores (no solo ceros). Orden: `mx_seq` → `mx_b14_mundo` → `mx_c14_mundo`.
- **«Solo C» por la pila de las corrutinas:** lo que el C lee o escribe en 0x819xxxxx no lo repone ni lo compara ppcdiff (un índice sin tope de
  `seqStartPlay`; el `SND_PLAYPARA` local de `seqCrossFade` pasado con `GADDR`, ≈ 50 % de sus casos). Validar esas rutas con una copia que ponga la
  estructura en la RAM de consola y `--follow` sobre los llamados.
- `salCtrlDsp` con la cola de la DSP (D): `--retfix DSPCheckMailToDSP:0`.

