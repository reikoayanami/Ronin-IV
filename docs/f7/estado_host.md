<!-- RKO (07/11/26 10:58) — T7.19: el estado del host (orquestador, a partir del borrador de C y de la revisión de R; cifras rehechas al cerrar) -->
# El estado del host (T7.19)

## 1. Qué es y por qué

El rollback (L3, verificacion.md §4.1; ADR 005: «todo el estado del juego vive en la RAM de consola o en estructuras
serializables del port; nada de estado de juego escondido en punteros del host») necesita poder guardar y restaurar **todo**
lo que decide el frame siguiente. La RAM de consola (el memfd de 32 MiB: MEM1, las pilas de los hilos y GOS_STATE) se copia
entera; lo que vive en variables `static` o globales del host, no. Este tramo hace el inventario de esas variables, las
clasifica y pone una regla automática para que no aparezca estado nuevo del juego en el host sin que se vea. **No se mueve
nada** (eso es L3).

## 2. Cómo se mide (tools/estado_host.py)

- **Fuente:** `objdump -t` sobre los `.o` que `build.ninja` (o, con el generador Makefile que usa `tools/check.sh` en
  build/port, los `CMakeFiles/*.dir/build.make`) dice que tiene la build (el `.o` y su fuente, así que un `.o` viejo
  que siga en `CMakeFiles/` —había uno: `src/os/gx.c.o`, de antes de partir gx.c en T7.8— no cuenta). Se cuentan los símbolos
  de objeto de `.bss*`, `.data*` (salvo `.data.rel.ro*`), `.tbss*`/`.tdata*` (TLS: objdump no les pone la bandera O) y
  `*COM*`. `.rodata*` y `.data.rel.ro*` son constantes y no cuentan.
- **Qué objetivos:** los que acaban en el proceso del juego: `scon4-core` (sus `src/core/*.c`), `scon4_game`, `scon4_os`
  (con `src/input` sin SDL), `scon4_gen`, `scon4_guest`, `scon4_gx`, `scon4_entrada_sdl`, `scon4_visor` y `scon4_ventana`.
  Ignorados: `test_*`, `gxdec_volcar`, `dff_info`, `hsdv-volcar`, `scon4-mando`, `dffview`, `hsdview` y `scon4_hsdv`
  (programas aparte) y todo `_deps/` (aurora, Dawn, imgui, xxhash, Tracy: terceros de presentación). **Un objetivo de CMake
  nuevo que no esté en ninguna lista hace fallar la comprobación** hasta que alguien decida.
- **Statics de función:** GCC los llama `nombre.N` y N cambia al editar el fichero; la tabla los guarda como `nombre.%` con
  `n` = cuántos hay en ese fichero (si aparece otro con el mismo nombre, cambia n y falla).
- **Varias builds:** la unión. Al cerrar T7.19, las cuatro builds de presets del orquestador dan **211 variables distintas**: la
  ventana 203, linux-gcc 187, Debug+UBSan 192 (con -O0 salen `main_done`, `next_fb`, `ai_trigger` y cinco tablas de literales que
  con -O2 van a `.data.rel.ro`) y sin SDL 163 (estas dos, compiladas antes del código del tramo: los estáticos nuevos de pad.c
  salen en las otras dos). Se rehace con
  `tools/estado_host.py resumen --md --build build/port-linux-gcc --build build/port-linux-gcc-ventana --build build/port-linux-gcc-ubsan --build build/port-linux-gcc-sin-sdl`.
- **La tabla** (`tools/estado_host.tsv`, versionada): `fichero simbolo n bytes clase l3 porque`.
  - clase: **juego** (lo tendría la consola en su RAM o en sus registros), **presentacion** (ventana, aurora, mando en vivo,
    visor, SDL) o **herramienta** (registros, volcados, diagnósticos, oráculos).
  - l3: **guardar** (al estado serializable), **fijo** (se fija al arrancar y no cambia en la partida: no se guarda, pero las
    dos instancias tienen que tenerlo igual) o **no**. Reglas: juego → guardar|fijo; herramienta → no; presentacion → no, o
    guardar solo para el estado de la «GPU» (el registro de gxdec dentro de un GxDec o un GxTrad, que guarda y reemite la API
    de estado de GX de B: ADR 006 punto 5, imagen.md §3.6).
  - bytes son los de x86-64 (en la Vita los punteros miden 4): solo AVISO si cambian.
- **Órdenes:** `lista`, `comprueba [--estricto]`, `resumen [--md]`, `actualiza` (reescribe n y bytes y añade lo nuevo con
  clase `?`, que `comprueba` rechaza hasta que alguien lo clasifique a mano), `prueba --dir D`.
- **ctest** (port/CMakeLists.txt, todos los presets): `estado_host_py` (C sintético compilado con el cc del sistema: static de
  fichero y de función, global, TLS, constantes que no cuentan, `.o` viejo, `_deps/`, varias builds, build.make, y que falle con variable
  sin fila, clase o l3 desconocidos, l3 que no casa con la clase, fila repetida, sin `porque`, n distinto y objetivo nuevo;
  que solo AVISE si cambia el tamaño) y `estado_host` (los objetos de ESA build frente a la tabla; las filas que esa build no
  tiene son notas).
- Filas que **ninguna** build de preset tiene (y por eso `--estricto` con las cuatro builds no vale como puerta): los estáticos
  que solo existen con defines de depuración (`-DGXTRAD_CENSO` en gxtrad.c, 7; `-DSCON4_MUSYX_STATS` en musyx_shim.c, 2),
  puestos a mano como herramienta para que esas builds tampoco fallen.

## 3. El inventario

Con las builds de los cuatro presets (ventana, linux-gcc, Debug+UBSan, sin SDL) al cerrar T7.19: **211 variables** en las builds
y **220 filas** en la tabla (las 9 de más solo existen con -DGXTRAD_CENSO o -DSCON4_MUSYX_STATS): `comprueba` PASA (0 errores,
0 avisos, 9 ausentes). Bytes de x86-64.

### 3.1 Por clase

| clase | l3 | variables | bytes |
|---|---|---:|---:|
| herramienta | no | 101 | 151644 |
| juego | fijo | 12 | 124 |
| juego | guardar | 39 | 16848115 |
| presentacion | guardar | 3 | 56168 |
| presentacion | no | 56 | 406514 |

- **juego/guardar: 39 variables, 16 848 115 B**, de los que 16 777 216 son la ARAM y 65 536 la copia de los registros MMIO
  (`gxi_mmio`, de la que se usan ~16 B): **sin esas dos, 5 363 B** (los 32 HostThread de gos.c son 3 072 y las funciones
  sintéticas de guestfn.c 2 048; el resto, 243 B en 35 variables pequeñas).
- juego/fijo: 12 variables, 124 B (se fijan al arrancar).
- presentacion/guardar: 3 (los registros de gxdec de los backends: 56 168 B, con la `g` de ventana_aurora.cpp que hoy lleva
  además los búferes de la prueba en directo de B; un GxDec entero ocupa 9 112 B y un GxTrad 13 904 B).
- presentacion/no: 56 (406 514 B, casi todo SDL: el mando en vivo y el asistente, 328 KB; visor 72 KB).
- herramienta/no: 101 (151 644 B: registros, volcados .dff, diagnóstico gxdec, frame data, informe de UNIMPL, la columna 8
  de SCON4_PAD_LOG).

Las «unas 60 variables static de port/src/os» de imagen.md §3.6 eran una estimación: en port/src/os (con os/gx) hay **81**, de
las que **42 son del juego** (32 guardar y 10 fijo); en todo lo que acaba en scon4-core, 211 (51 del juego).

### 3.2 Por fichero (variables / bytes)

| fichero | juego (var/B) | presentacion (var/B) | herramienta (var/B) |
|---|---:|---:|---:|
| port/src/core/gxdff.c |  |  | 21 / 372 |
| port/src/core/gxdiag.c |  |  | 16 / 16372 |
| port/src/core/scon4_core.c |  |  | 1 / 65536 |
| port/src/coro.c | 2 / 39 |  |  |
| port/src/gfx/aurora_comun.cpp |  | 8 / 201 |  |
| port/src/gfx/backend_aurora.cpp |  | 2 / 13905 |  |
| port/src/gfx/backend_null.c |  | 1 / 9112 | 3 / 20 |
| port/src/gfx/ventana.c |  | 4 / 84 |  |
| port/src/gfx/ventana_aurora.cpp |  | 2 / 33160 |  |
| port/src/guestfn.c | 2 / 2052 |  | 10 / 820 |
| port/src/guestmem.c | 2 / 8 |  |  |
| port/src/input/asistente.c |  | 5 / 101984 |  |
| port/src/input/entrada.c |  | 5 / 128 | 17 / 276 |
| port/src/input/entrada_sdl.c |  | 13 / 226260 |  |
| port/src/input/gcpad.c |  |  | 2 / 168 |
| port/src/input/mandos.c |  | 4 / 6052 |  |
| port/src/os/ai.c | 6 / 22 |  |  |
| port/src/os/aram.c | 1 / 16777216 |  |  |
| port/src/os/dvd.c | 3 / 16 |  |  |
| port/src/os/framedata.c |  |  | 3 / 67368 |
| port/src/os/gos.c | 17 / 3212 |  | 1 / 8 |
| port/src/os/gos_host.c | 1 / 8 | 4 / 84 |  |
| port/src/os/gx/gx_framebuf.c | 1 / 4 |  |  |
| port/src/os/gx/gx_misc.c | 2 / 65544 |  | 1 / 8 |
| port/src/os/gxfifo.c |  | 2 / 80 | 9 / 48 |
| port/src/os/musyx_shim.c | 1 / 2 |  |  |
| port/src/os/osinit.c | 1 / 4 |  |  |
| port/src/os/osreport.c |  |  | 1 / 4 |
| port/src/os/pad.c | 2 / 64 | 3 / 68 | 11 / 108 |
| port/src/os/seqtrace.c | 2 / 8 |  | 3 / 528 |
| port/src/os/vi.c | 5 / 28 |  | 1 / 4 |
| port/src/visor/visor2d.c |  | 6 / 71564 |  |
| src/game/code_800cf300.c | 1 / 4 |  |  |
| src/game/seq_main.c | 1 / 4 |  |  |
| src/game/tcg_upd.c | 1 / 4 |  | 1 / 4 |

### 3.3 Las 51 del juego

| l3 | fichero | símbolo | bytes | por qué |
|---|---|---|---:|---|
| guardar | port/src/coro.c | `actual` | 8 | corrutina en curso de este hilo del sistema (TLS): en la instantánea es siempre la del host de gos_host_call; se repone, no hace falta copiarla |
| guardar | port/src/coro.c | `used` | 31 | ranuras de pila de los hilos del juego (gstack_alloc, en la RAM de consola) |
| guardar | port/src/guestfn.c | `nsynth` | 4 | cuántas hay en synth |
| guardar | port/src/guestfn.c | `synth` | 2048 | direcciones de consola sintéticas de funciones del port sin dirección en el DOL (gfn_guest_of); se escriben en la RAM de consola. Solo crece y es idempotente, pero 2 KiB: guardar |
| guardar | port/src/os/ai.c | `ai_callback` | 8 | AIRegisterStreamCallback: puntero a función del host que pone el juego (nunca se llama; serializar como dirección de consola) |
| guardar | port/src/os/ai.c | `ai_count` | 4 | AIGetStreamSampleCount |
| guardar | port/src/os/ai.c | `ai_play` | 4 | AIGetStreamPlayState |
| guardar | port/src/os/ai.c | `ai_trigger` | 4 | AISetStreamTrigger (hoy nadie lo lee y el compilador la quita) |
| guardar | port/src/os/ai.c | `ai_vol_left` | 1 | AIGetStreamVolLeft |
| guardar | port/src/os/ai.c | `ai_vol_right` | 1 | AIGetStreamVolRight |
| guardar | port/src/os/aram.c | `aram` | 16777216 | los 16 MiB de ARAM (ARQ/ARAM del port): memoria de la consola fuera de MEM1 |
| guardar | port/src/os/gos.c | `Reschedule` | 4 | planificador: OSDisableScheduler/OSEnableScheduler |
| guardar | port/src/os/gos.c | `RunQueueBits` | 4 | planificador del SO del port: bits de prioridades con hilos listos |
| guardar | port/src/os/gos.c | `RunQueueHint` | 4 | planificador: hay que replanificar |
| guardar | port/src/os/gos.c | `alarm_head` | 4 | cabeza de la lista de alarmas (dirección de consola) |
| guardar | port/src/os/gos.c | `alarm_tail` | 4 | cola de la lista de alarmas (dirección de consola) |
| guardar | port/src/os/gos.c | `busy_depth` | 4 | reentrada del avance por espera activa (0 en los límites de frame) |
| guardar | port/src/os/gos.c | `default_thread` | 4 | el OSThread del hilo principal (dirección de consola); se fija en __OSThreadInit, pero OSInit lo rehace: guardar (4 B) |
| guardar | port/src/os/gos.c | `gos_fp_ni` | 4 | FPSCR.NI del juego (ppcfp.h; T7.1): estado del SO del port, como now |
| guardar | port/src/os/gos.c | `hosts` | 3072 | los 32 HostThread: OSThread ↔ corrutina (Coro: rsp guardado y pila en la RAM de consola). Contexto de CPU del host: la instantánea vale solo en el mismo proceso (manual, rollback) |
| guardar | port/src/os/gos.c | `in_interrupt` | 4 | planificador: dentro de un manejador de alarma |
| guardar | port/src/os/gos.c | `irq_enabled` | 4 | OSDisableInterrupts/OSRestoreInterrupts (MSR.EE) |
| guardar | port/src/os/gos.c | `now` | 8 | el tiempo virtual (OSGetTime/OSGetTick); el reloj de la consola |
| guardar | port/src/os/gos_host.c | `vuelta` | 8 | la corrutina del juego que espera el pedido en curso (apunta a un hosts[] de gos.c): si la instantánea se toma dentro de gos_host_call, al restaurar hay que volver al hilo restaurado |
| guardar | port/src/os/gx/gx_framebuf.c | `gxi_copy_clear_z` | 4 | z de borrado del EFB (GXSetCopyClear): la usa el modelo de GXPeekZ que el juego lee (T5.67) |
| guardar | port/src/os/gx/gx_misc.c | `drawdone_cb` | 8 | GXSetDrawDoneCallback: puntero a función del host que pone el juego (serializar como dirección de consola) |
| guardar | port/src/os/gx/gx_misc.c | `gxi_mmio` | 65536 | copia en el host de los registros de hardware que el juego relee (GXPoke*, GX_GET_PE_REG); 64 KiB, de los que se usan unos pocos (PE): en L3 basta guardar los usados |
| guardar | port/src/os/musyx_shim.c | `group_sp` | 2 | profundidad de la pila de grupos de MusyX (sndPushGroup/sndPopGroup; en MusyX, gsCurrent->sp) |
| guardar | port/src/os/pad.c | `current` | 48 | PADStatus[4] que devuelve PADRead (gos_pad_set); 48 B |
| guardar | port/src/os/pad.c | `motor_state` | 16 | última orden de PADControlMotor por mando: la escribe el juego y va a la vibración (entrada_fila); 16 B: guardarla evita que la vibración se quede mal tras resimular |
| guardar | port/src/os/seqtrace.c | `seq_r7_cur` | 4 | modelo del r7 de la VM SEQ (T5.71 s2): cruza cadenas y frames, lo lee el gancho «Random Select» |
| guardar | port/src/os/seqtrace.c | `seq_r7_prev` | 4 | r7 al entrar en el manejador (seq_cmdtcg.c lo lee) |
| guardar | port/src/os/vi.c | `next_fb` | 4 | VISetNextFrameBuffer: el XFB que pidió el juego (solo sale en Debug: hoy nadie lo lee) |
| guardar | port/src/os/vi.c | `post_cb` | 8 | VISetPostRetraceCallback: como pre_cb |
| guardar | port/src/os/vi.c | `pre_cb` | 8 | VISetPreRetraceCallback: puntero a función del host que pone el juego (serializar como dirección de consola con gfn_guest_of, como las alarmas) |
| guardar | port/src/os/vi.c | `retrace_count` | 4 | VIGetRetraceCount: el contador de retrace que el juego lee |
| guardar | src/game/code_800cf300.c | `cf1754_r31` | 4 | modelo de un registro de la consola (r31 de fn_800D1754) que sobrevive a la llamada |
| guardar | src/game/seq_main.c | `seq_exec_r26` | 4 | modelo del r26 que deja la VM SEQ (T5.78 P5) |
| guardar | src/game/tcg_upd.c | `tcg_upd_r29` | 4 | modelo del r29 de TCG_UpdateCellData (T5.79 P2) |
| fijo | port/src/guestmem.c | `gmem_scon4` | 4 | 1 si el DOL es SG4JDA (SCON4()): se fija al cargar el DOL |
| fijo | port/src/guestmem.c | `mem_fd` | 4 | memfd de la RAM de consola (32 MiB): la instantánea de L3 es su contenido, no el descriptor |
| fijo | port/src/os/dvd.c | `entries` | 8 | la FST de la ISO en el host (rutas); se lee al arrancar |
| fijo | port/src/os/dvd.c | `iso_fd` | 4 | descriptor de la ISO (se abre al arrancar); el DVD es de solo lectura |
| fijo | port/src/os/dvd.c | `n_entries` | 4 | entradas de la FST |
| fijo | port/src/os/gos.c | `RunQueue` | 8 | puntero del host a las 32 colas de listos, que viven en la RAM de consola (GOS_STATE); se fija en __OSThreadInit (con base de memoria variable: se recalcula, no se guarda) |
| fijo | port/src/os/gos.c | `busy_ticks` | 8 | ticks por espera activa (gos_set_busy_ticks; scon4-core pone 1024 antes de gos_run_main) |
| fijo | port/src/os/gos.c | `host_coro` | 64 | contexto del hilo del sistema dentro de gos_run_main; se fija al entrar y no cambia mientras corre el juego (la instantánea se toma dentro de gos_host_call, con el juego parado) |
| fijo | port/src/os/gos.c | `main_done` | 4 | main del juego terminó: 0 mientras corre (solo sale en Debug: con -O2 el compilador la quita) |
| fijo | port/src/os/gos.c | `main_entry` | 8 | la función main del juego (gos_run_main) |
| fijo | port/src/os/osinit.c | `initialized` | 4 | OSInit una sola vez |
| fijo | port/src/os/vi.c | `vi_ready` | 4 | VIInit hecho (una vez al arrancar) |

### 3.4 Lo que no es una variable estática pero también es estado
- **Montón del host:** en el lado del juego solo `dvd.c` (la FST de la ISO: fijo), `guestfn.c` (contadores de UNIMPL:
  herramienta), `gxfifo.c` (el búfer de la FIFO: vacío en los límites de frame), `visor_fd.c` (visor) y `coro.c`
  (`coro_create_host`: la pila de la corrutina del host de gos_host_call). Nada del juego.
- **Las pilas de los hilos del juego** están en la RAM de consola (0x81800000-0x81FDF000) y entran en la copia del memfd, pero
  guardan **marcos de x86-64**: direcciones de retorno al código del host y registros guardados por `coro_switch` (incluido el
  MXCSR). Con `hosts[].coro.sp`, eso hace que una instantánea **solo valga dentro del mismo proceso y del mismo binario**
  (ya lo dice el manual, «Rollback netcode»): bien para el rollback y para «guardar posición» del entrenamiento; no para un
  savestate que se lleve a otra máquina. El estado de GX de B sí es portable (formato BE sin punteros) porque es de la GPU.
- **El registro de GX** (presentacion/guardar): `nulo_dec` (backend nulo), `g_trad` (backend_aurora.cpp) y el `GxTrad tr` de
  la `g` de ventana_aurora.cpp. No se guarda el struct entero: la API de B saca el GxRegFile y el mapa de TLUT
  (`estado_gx_tomar`/`estado_gx_restaurar`) y reemite a aurora.

## 4. Plan para L3 (qué estructura y en qué orden)

Objetivo: que después de L3 la tabla no tenga **ninguna** fila juego/guardar fuera de un único sitio que la instantánea copia,
y que `comprueba` lo exija (regla más dura: juego → solo fijo, salvo la lista blanca de 4.2).

### 4.1 Estructura propuesta: `GosEstado` dentro de GOS_STATE (en la RAM de consola)
GOS_STATE (0x81FF0000) ya guarda las colas de listos (+0x000), la alarma y la cola de VI (+0x100, +0x130) y el estado del
stream de DVD (+0x200, StreamShim). Lo natural es poner ahí, en un `DISC_STRUCT GosEstado` big-endian y con versión (como
StreamShim), los escalares del juego de la tabla: así **la copia del memfd los guarda sin código nuevo**, el hash de estado
del T-DOL y las pruebas los ven, y no hay punteros del host (los punteros a función, como en las alarmas, como dirección de
consola con `gfn_guest_of`/`gfn_host_of`).

| Grupo (fichero) | Variables | Bytes en GosEstado (aprox.) |
|---|---|---:|
| Planificador (gos.c) | now, RunQueueBits, RunQueueHint, Reschedule, in_interrupt, irq_enabled, alarm_head, alarm_tail, default_thread, busy_depth, gos_fp_ni | 48 |
| VI (vi.c) | retrace_count, pre_cb, post_cb (como dirección de consola), next_fb | 16 |
| AI (ai.c) | ai_callback (dirección), ai_count, ai_play, ai_trigger, ai_vol_left/right | 20 |
| PAD (pad.c) | current[4] (PADStatus, ya es BE de consola), motor_state[4] | 64 |
| MusyX (musyx_shim.c) | group_sp | 2 |
| GX (gx_misc.c, gx_framebuf.c) | gxi_copy_clear_z, drawdone_cb (dirección), **los ~8 registros MMIO que se usan** (CP +4/+6, PE +0…+8) en vez de los 64 KiB de gxi_mmio | ~40 |
| Registros modelados | seq_r7_cur, seq_r7_prev (seqtrace.c), seq_exec_r26 (seq_main.c), tcg_upd_r29 (tcg_upd.c), cf1754_r31 (code_800cf300.c) | 20 |
| Funciones sintéticas (guestfn.c) | nsynth + synth[] | véase 4.3 |

Unos 210 B en total, frente a 5,4 KiB de hoy en el host sin contar ARAM ni gxi_mmio.

### 4.2 Lo que se queda en el host (lista blanca de L3)
- **Contextos de corrutina** (`hosts[]` de gos.c, `used[]` y `actual` de coro.c, `vuelta` de gos_host.c): son contexto de CPU
  del host y solo valen en el mismo proceso. Propuesta: el `sp` de cada `Coro` del juego apunta a su pila en la RAM de consola,
  así que se puede guardar como dirección de consola en el `OSContext` del OSThread (0x2C8 bytes que el port no usa: gos.h) y
  derivar `used[]` de los hilos vivos. Lo que queda (`fn`, `arg`, `on_finish`) es fijo por hilo. Si no compensa, se guarda como
  bloque opaco del proceso.
- **Punto de la instantánea:** dentro de `gos_host_call`, en el cierre del frame (el que ya usan la ventana y el mando en vivo),
  con el hilo del juego parado en `coro_switch`: `vuelta` es ese hilo, `actual` es la corrutina del host y ninguna otra
  corrutina del juego está a medias (las demás están en `SelectThread`). Hay que comprobarlo con una aserción: `in_interrupt`
  y `busy_depth` a 0 y `Reschedule` a 0.
- **Fijos:** `RunQueue` (se recalcula de GOS_STATE), `host_coro`, `main_entry`, `main_done`, `busy_ticks`, `vi_ready`,
  `initialized`, `gmem_scon4`, `mem_fd`, `iso_fd`, `entries`, `n_entries`. Se fijan al arrancar; la instantánea no los copia.

### 4.3 ARAM y las funciones sintéticas
- **ARAM (16 MiB, aram.c):** es el 99,6 % de los bytes del juego en el host. Dos opciones: (a) llevarla al memfd (ampliarlo a
  48 MiB y mapear la ARAM fuera de la ventana de consola) para que la instantánea sea una sola copia; (b) dejarla aparte con
  una lista de trozos sucios, que solo escriben las DMA de ARQ (un único punto en aram.c). Copiar 16 MiB por frame son ~1-2 ms
  (demasiado para 7 frames de rollback); con trozos sucios, casi nada (en combate la ARAM apenas cambia: muestras de sonido).
  Recomendación: (b), medida primero.
- **`synth[]` (guestfn.c):** guarda **punteros del host** (las funciones del port sin dirección en el DOL) y asigna la
  dirección sintética por orden de primer uso. Solo crece y es idempotente, así que hoy restaurar una versión vieja es seguro,
  pero lleva punteros. Mejor: generar la lista en la build (gen_guest.py ya genera gfn_table) para que sea fija y salga de L3.

### 4.4 Orden propuesto (tramos de L3, cada uno verificable)
1. **L3.1 — GosEstado en GOS_STATE** con los escalares de 4.1 salvo synth y ARAM. Mecánico. Valida: L1 de A (los 75
   escenarios, SCON4_PAD_LOG byte a byte con columnas 6, 7 y la de la FIFO), ppcdiff con 0 DISTINTOS (tocan seqtrace.c y tres
   TU del juego en su rama del port), ninja de los dos DOL. `estado_host.tsv`: esas filas desaparecen.
2. **L3.2 — gxi_mmio** a los registros que se usan (en GosEstado) y **synth** generada en la build.
3. **L3.3 — ARAM** con trozos sucios (o al memfd), medida.
4. **L3.4 — contextos de corrutina** en el OSContext del OSThread, y la API `gos_estado_guardar/restaurar` (memfd + ARAM +
   GosEstado + EstadoGx de B), con el punto de 4.2 y sus aserciones.
5. **L3.5 — la prueba de L3** (verificacion.md §4.1): en scon4-core, con una variable (p. ej. `SCON4_ROLLBACK_PRUEBA=F,N`),
   guardar en F, avanzar N, restaurar y repetir: los hashes de SCON4_PAD_LOG (6, 7 y FIFO) y el de GosEstado tienen que salir
   iguales, en los 75 escenarios y con la ventana (con el EstadoGx reemitido; imagen bit a bit como en la prueba de B).
6. **L3.6 — regla dura:** `estado_host.py comprueba --l3` (nuevo) falla si queda alguna fila juego/guardar fuera de la lista
   blanca de 4.2.

## 5. Decisiones tomadas (sin nadie a quien preguntar)
- `motor_state` (pad.c) es **juego/guardar** y no presentación: lo escribe el juego (PADControlMotor) y son 16 B; sin
  guardarlo, la vibración podría quedarse mal tras resimular.
- `gunimpl_any_hits` (guestfn.c) es **herramienta**: la guarda de pila de la VM solo mira si cambia dentro de un manejador.
- `gx_fifo` (gxfifo.c) es **presentación**: el juego no lee lo que escribe y el búfer está vacío en los límites de frame
  (imagen.md §3.6).
- La entrada (guion, tabla anclada, semilla forzada, grabación) es **herramienta**; el mando en vivo, el asistente, los
  perfiles y el visor, **presentación**. En el rollback la entrada la pone la capa de red, no estas fuentes.
- El registro de gxdec dentro de los backends es **presentacion/guardar** (la única excepción a «presentación no se guarda»),
  por la ADR 006 punto 5.
- **La regla ya ha cazado estado real dos veces en el tramo:** con la build de A (pad.c con la columna del hash de la FIFO),
  `comprueba` dio «SIN CLASIFICAR» para `padr_fifo`, `padr_fifo_h` y `padr_fifo_pos`; se clasificaron (herramienta) y pasa. Y
  con la de B (la prueba en directo del estado de GX en ventana_aurora.cpp): un static de función, `ep_despues(...)::viejo` (un
  GxTrad), y `g_ep_cuenta`. Se clasificaron (herramienta) y, después, B los eliminó (el traductor viejo pasó a una local en la
  pila y el contador a un campo de la `g`): sus filas se quitaron de la tabla. ventana_aurora.cpp ya no tiene estáticos de
  herramienta.
- **El revisor (R) lo probó en frío:** una copia de build/port-linux-gcc con un vi.c.o recompilado con un static nuevo da
  FALLA (rc 1) con «SIN CLASIFICAR: port/src/os/vi.c r_escondido» y el static de función (`vez_r.%`); un `static int x = 5` que
  nunca se escribe lo quita GCC, y es correcto que no salga (no es estado). No hay LTO ni `__attribute__((section))` en port/src,
  así que el criterio de secciones no deja huecos.

## 6. Pendiente
- La clasificación es por lectura del código: no está comprobado en ejecución que las «fijo» no cambien tras el arranque. Conviene
  hacerlo en L3.1 (p. ej. con un hash de GosEstado por frame).
- Los estáticos que solo existen con otros `#ifdef` no los ve ninguna build de preset: los de `GXTRAD_CENSO` y `SCON4_MUSYX_STATS`
  están puestos a mano. Por eso `--estricto` no va en el ctest.
- Bytes y tamaños son de x86-64; en la Vita los punteros miden 4.
- Lecciones de la herramienta: un `.o` huérfano en CMakeFiles parece estado (la fuente de verdad es `build.ninja` o `build.make`);
  los símbolos TLS no llevan la bandera O en objdump; Debug y -O2 dan conjuntos distintos (hay que juntar las builds); una prueba
  sintética que escribe una «build» dentro de la build real contamina al guion que la recorre.
