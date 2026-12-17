# RKO (26/09/26 11:00) — T4.2: port nativo x86-64 (mínimo; los presets linux-gcc/linux-gcc-ubsan llegan en T4.7).
cmake_minimum_required(VERSION 3.20)
project(scon4_port C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_EXTENSIONS ON)
# Semántica cercana a la consola (plan F4.5): sin FMA implícitas, desbordamiento con signo definido, sin strict aliasing.
add_compile_options(-Wall -Wextra -ffp-contract=off -fwrapv -fno-strict-aliasing)
# RKO (11/12/26 18:39) — T10.1 (F10, ADR 009): Windows (MinGW): las cabeceras de POSIX que faltan (port/src/win32/compat: sys/mman.h, dlfcn.h,
# execinfo.h; y unistd.h, fcntl.h, stdlib.h, sys/stat.h, signal.h, setjmp.h que añaden lo que no traen) por delante de las del sistema en
# todos los objetivos, y off_t de 64 bits (la ISO). Sus funciones, en port/src/win32/plat_win32.c (port/src/win32/CMakeLists.txt).
if(WIN32)
  include_directories(BEFORE ${CMAKE_CURRENT_SOURCE_DIR}/src/win32/compat)
  add_compile_definitions(_FILE_OFFSET_BITS=64)
endif()
# RKO (11/12/26 19:37) — T10.3 (F10): el Python de las pruebas. En Windows, en modo UTF-8 (-X utf8): sin él, open(), la salida estándar y el texto de
# los subprocesos van en cp1252, y PYTHONUTF8 no vale con -I. Los scripts que lanzan otro Python le pasan -X utf8 si ellos lo llevan
# (sys.flags.utf8_mode). SCON4_PY, como lista (argumentos de COMMAND); SCON4_PY_SH, como texto (dentro de un bash -c).
if(WIN32)
  set(SCON4_PY python3 -X utf8)
else()
  set(SCON4_PY python3)
endif()
string(JOIN " " SCON4_PY_SH ${SCON4_PY})
# RKO (24/11/26 20:48) — T8.27 (R): el compilador del port tiene que compilar bien scalar_storage_order (DISC_STRUCT): el gcc 14.2 y el gcc 10.3
# del Steam Runtime 3 «sniper» no lo hacen (fn_800BC8A8, PSMTXConcat) y sin avisos: solo se veía en el lockstep. tests/guest/sso_test.c a -O2
# al configurar; si sale mal, se para. En compilación cruzada (la Vita) no se puede ejecutar: tools/check.sh [10] con SSO_CC lo cubre a mano.
if(NOT CMAKE_CROSSCOMPILING)
  try_run(SCON4_SSO_RUN SCON4_SSO_COMPILA ${CMAKE_BINARY_DIR}/sso_test ${CMAKE_SOURCE_DIR}/../tests/guest/sso_test.c
    COMPILE_DEFINITIONS -O2 -std=gnu11 -DTARGET_PC -ffp-contract=off -fwrapv -fno-strict-aliasing -I${CMAKE_SOURCE_DIR}/../include
    COMPILE_OUTPUT_VARIABLE SCON4_SSO_COMPILACION RUN_OUTPUT_VARIABLE SCON4_SSO_SALIDA)
  if(NOT SCON4_SSO_COMPILA)
    message(FATAL_ERROR "scalar_storage_order: tests/guest/sso_test.c no compila con ${CMAKE_C_COMPILER}:\n${SCON4_SSO_COMPILACION}")
  elseif(NOT SCON4_SSO_RUN EQUAL 0)
    message(FATAL_ERROR "scalar_storage_order: ${CMAKE_C_COMPILER} (${CMAKE_C_COMPILER_VERSION}) no sirve para el C del juego "
      "(tests/guest/sso_test.c a -O2):\n${SCON4_SSO_SALIDA}")
  endif()
  message(STATUS "scalar_storage_order: ${CMAKE_C_COMPILER_VERSION} bien (tests/guest/sso_test.c)")
endif()
# Variables del DOL = símbolos absolutos en 0x8xxxxxxx (dolsyms.ld). En un PIE, ld les suma la base de carga, y el
# modelo small sin PIC no llega a 0x80000000 con desplazamientos de 32 bits con signo (arr[i]). Solución probada:
# código -fPIC (externos siempre por la GOT) + ejecutable -no-pie (la GOT guarda el valor absoluto). ADR 003.
# RKO (07/11/26 12:28) — T7.12b (A): SCON4_GMEM_BASE = RAM de consola con base variable (ADR 005; la Vita): el array __gmem_ram del
# binario y dolsyms.ld relativo a él (GMEM_BASE_VARIABLE en gmem.h y guestmem.h; gen_guest.py --base-variable). Los símbolos ya
# no son absolutos: sobran -fPIC/-no-pie y queda lo del compilador (PIE en Arch: la RAM cae por encima de 4 GB, lo que caza
# cualquier puntero del host truncado a 32 bits). Presets linux-gcc-base (x86-64) y linux-gcc-i686 (-m32); la Vita, preset vita.
option(SCON4_GMEM_BASE "RAM de consola en un array del binario con base variable (GMEM_BASE_VARIABLE), no en identidad" OFF)
if(SCON4_GMEM_BASE)
  add_compile_definitions(GMEM_BASE_VARIABLE=1)
  set(SCON4_GEN_BASE --base-variable)
else()
  add_compile_options(-fPIC)
  add_link_options(-no-pie)
  set(SCON4_GEN_BASE)
endif()
# RKO (26/11/26 16:32) — T9.4 (B): la fma soft de ppcfp.h (PPCFP_FMA_SOFT, la de la Vita) por defecto en todo el port, también en x86-64 (pendiente de la
# ADR 006: mismos bits y más rápida que fma() de glibc; las cifras, en docs/f9). OFF = la fma() de la libm, como hasta T9.3 (solo x86-64: en la
# Vita y en ARM sin fma de hardware ppcfp.h la fuerza; el preset linux-gcc-i686 la pone en CMAKE_C_FLAGS).
option(SCON4_FMA_SOFT "fma soft de ppcfp.h (PPCFP_FMA_SOFT=1) en todo el port" ON)
if(SCON4_FMA_SOFT)
  add_compile_definitions(PPCFP_FMA_SOFT=1)
endif()
option(SCON4_UBSAN "UBSan (ASan NO es compatible: su shadow ocupa 0x80000000)" OFF)
if(SCON4_UBSAN)
  add_compile_options(-fsanitize=undefined -fno-sanitize-recover=all)
  add_link_options(-fsanitize=undefined)
endif()

# RKO (07/11/26 12:28) — T7.12b (A): el cambio de contexto, un .S por arquitectura (ADR 005): x86-64, i386 (-m32) o ARMv7 (la Vita, de C)
if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm|ARM)")
  set(SCON4_CORO_S src/coro_armv7.S)
elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
  set(SCON4_CORO_S src/coro_i386.S)
elseif(WIN32)
  set(SCON4_CORO_S src/coro_x86_64_win.S) # RKO (11/12/26 18:39) — T10.1 (F10): ABI Microsoft x64 y límites de pila del TEB (ADR 009)
else()
  set(SCON4_CORO_S src/coro_x86_64.S)
endif()
add_library(scon4_guest STATIC src/guestmem.c src/dolload.c src/sha1.c src/guestfn.c src/boot.c src/coro.c ${SCON4_CORO_S})
# RKO (26/11/26 16:32) — T9.4 (B): O3: la única ppcfp_fma_soft (antes, una copia static en cada unidad que incluía ppcfp.h); en scon4_guest porque todos los
# binarios del port la enlazan, la última de cada lista
target_sources(scon4_guest PRIVATE src/os/ppcfp_fma.c)
target_include_directories(scon4_guest PUBLIC include ../include)
target_compile_definitions(scon4_guest PUBLIC TARGET_PC)

add_executable(test_dolload tests/test_dolload.c)
target_link_libraries(test_dolload scon4_guest)

# RKO (26/09/26 11:55) — T4.3: código generado desde symbols.txt (tools/gen_guest.py)
set(SCON4_VERSION G4NJDA CACHE STRING "symbols.txt de referencia (G4NJDA y SG4JDA comparten layout)")
set(GEN ${CMAKE_BINARY_DIR}/gen)
set(SYMS ${CMAKE_SOURCE_DIR}/../config/${SCON4_VERSION}/symbols.txt)
# RKO (11/12/26 18:27) — T10.0 (F10): en Windows (MinGW, PE/COFF) los nombres del host salen de las bibliotecas de ese gcc (gen_guest.py --coff)
if(WIN32)
  list(APPEND SCON4_GEN_BASE --coff --cc ${CMAKE_C_COMPILER})
endif()
add_custom_command(
  OUTPUT ${GEN}/fntable.c ${GEN}/dolvars.h ${GEN}/dolsyms.ld ${GEN}/dolsyms.S ${GEN}/names.tsv ${GEN}/gnames.h # RKO (11/12/26 20:02) — F10: + gnames.h (sin él, ninja no recompilaba en la misma pasada lo que lo incluye)
  COMMAND python3 ${CMAKE_SOURCE_DIR}/../tools/gen_guest.py --version ${SCON4_VERSION} --out ${GEN} ${SCON4_GEN_BASE}
  DEPENDS ${SYMS} ${CMAKE_SOURCE_DIR}/../tools/gen_guest.py
  COMMENT "gen_guest: fntable.c, dolvars.h, dolsyms.ld")
# RKO (07/11/26 16:33) — T7.12b (A): con base variable, la RAM de consola (__gmem_ram) y las variables del DOL salen de gen/dolsyms.S,
# relativas a .bss (un PROVIDE del dolsyms.ld las dejaba ABSOLUTAS y la Vita real, que reubica el módulo, no las movía).
# En scon4_guest, que es quien usa __gmem_ram (guestmem.c), así lo tienen también las pruebas que no enlazan scon4_gen.
if(SCON4_GMEM_BASE)
  target_sources(scon4_guest PRIVATE ${GEN}/dolsyms.S)
endif()
add_library(scon4_gen STATIC ${GEN}/fntable.c)
target_link_libraries(scon4_gen PUBLIC scon4_guest)
target_include_directories(scon4_gen PUBLIC ${GEN})
# dolsyms.ld como script implícito (solo PROVIDE); -rdynamic para que UNIMPL nombre a quien llama.
target_link_options(scon4_gen INTERFACE ${GEN}/dolsyms.ld -rdynamic)

add_executable(test_coro tests/test_coro.c)
target_link_libraries(test_coro scon4_guest m)
add_test(NAME coro COMMAND test_coro)

# RKO (16/10/26 18:51) — T5.68: + src/os/framedata.c (SCON4_FRAMEDATA, volcado de frame data; lo llama el gancho de pad.c)
# RKO (21/10/26 22:35) — T5.72 (herramientas): + src/os/msl_math.c (atan y atan2 de MSL bit a bit, para el stick)
add_library(scon4_os STATIC src/os/gos.c src/os/alloc.c src/os/vi.c src/os/aram.c src/os/dvd.c src/os/scon4_cave.c src/os/msl.c src/os/msl_math.c src/os/osinit.c src/os/pad.c src/os/framedata.c src/os/seqtrace.c src/os/mtx.c src/os/ai.c src/os/musyx_mem.c src/os/musyx_shim.c)
# RKO (26/11/26 16:43) — T9.4 (A): O2, los lotes exactos de las matrices de estado (SCON4_O2; include/guest/ppcfp_lote.h)
target_sources(scon4_os PRIVATE src/os/ppcfp_lote.c)
# RKO (22/10/26 07:02) — T5.72 (texto): + src/os/osreport.c (OSReport con SCON4_OSREPORT y el vsprintf de MSL)
target_sources(scon4_os PRIVATE src/os/osreport.c)
# RKO (14/11/26 08:42) — T8.1 (orq): + src/os/sonido.c, el interruptor SCON4_SONIDO (contrato include/os/sonido.h)
target_sources(scon4_os PRIVATE src/os/sonido.c)
# RKO (22/11/26 23:43) — T8.19 (B): + src/os/videos.c, el interruptor SCON4_VIDEOS (contrato include/os/videos.h; apagado por defecto en todo)
target_sources(scon4_os PRIVATE src/os/videos.c)
# RKO (15/11/26 14:23) — T8.4 (B): la tarjeta virtual (dispositivo EXI en tiempo virtual, SCON4_TARJETA e imágenes; include/os/tarjeta.h) y
# lo del SO que mira el CARD (OSGetFontEncode, la SRAM)
target_sources(scon4_os PRIVATE src/os/card_dispositivo.c src/os/tarjeta.c src/os/sram.c)
# RKO (15/11/26 14:27) — T8.4 (A): el CARD del SDK en C del port (contrato include/os/card.h), un fichero por TU del DOL
target_sources(scon4_os PRIVATE src/os/card/card_bios.c src/os/card/card_block.c src/os/card/card_check.c src/os/card/card_create.c
  src/os/card/card_delete.c src/os/card/card_dir.c src/os/card/card_format.c src/os/card/card_mount.c src/os/card/card_net.c
  src/os/card/card_open.c src/os/card/card_rdwr.c src/os/card/card_read.c src/os/card/card_stat.c src/os/card/card_write.c
  src/os/card/card_unlock.c)
# RKO (18/11/26 20:16) — T8.9 (orq): el C de MusyX en el port (contrato include/musyx/mx_port.h), un fichero por TU del DOL
target_sources(scon4_os PRIVATE src/musyx/snd_init.c src/musyx/hardware.c src/musyx/s_data.c src/musyx/synthdata.c
  src/musyx/hw_aramdma.c src/musyx/hw_dolphin.c
  src/musyx/synthvoice.c src/musyx/synth.c  # RKO (18/11/26 23:30) — T8.10 (orq)
  src/musyx/synthmacros.c  # RKO (19/11/26 02:16) — T8.11 (orq)
  src/musyx/synth_adsr.c src/musyx/snd_synthapi.c src/musyx/snd_midictrl.c  # RKO (19/11/26 07:13) — T8.12 (orq)
  src/musyx/hw_dspctrl.c src/musyx/hw_volconv.c src/musyx/snd_math.c src/musyx/snd_service.c  # RKO (19/11/26 10:01) — T8.13 (orq)
  src/musyx/seq.c src/musyx/seq_api.c src/musyx/stream.c src/musyx/synth_vsamples.c src/musyx/synth_ac.c
  src/musyx/snd3d.c src/musyx/reverb.c src/musyx/reverb_fx.c src/musyx/delay_fx.c)  # RKO (19/11/26 13:06) — T8.14 (orq)
# RKO (03/12/26 14:47) — T9.12b-2 (B): D4, los auxiliares de MusyX (reverb/eco) en el hilo «scon4-aux» con SCON4_MUSYX_AUX=hilo (include/musyx/mx_aux_hilo.h)
target_sources(scon4_os PRIVATE src/musyx/aux_hilo.c)
# RKO (23/11/26 06:47) — T8.20 (C): el decodificador HVQM4 de Hudson en el C del port (contrato include/hvqm4/hvqm4_port.h; el TU del DOL partido en piezas)
target_sources(scon4_os PRIVATE src/hvqm4/dec_bits.c src/hvqm4/dec_aot.c src/hvqm4/dec_ipic.c)
# RKO (23/11/26 10:22) — T8.21 (C): la segunda mitad (P/B): dec_mc.c (A), dec_pbaot.c (B), dec_pb.c (C)
target_sources(scon4_os PRIVATE src/hvqm4/dec_mc.c src/hvqm4/dec_pbaot.c src/hvqm4/dec_pb.c)
# RKO (23/11/26 10:26) — T8.21 (E): el audio del vídeo (hvqm4/decsnd/ del DOL: las 9 de HVQM4DecSnd/Adpcm/Pcm16/Adp8x)
target_sources(scon4_os PRIVATE src/hvqm4/decsnd.c)
# RKO (18/11/26 20:35) — T8.9 (C): el SDK de la DSP (dsp.c, dsp_task.c y dsp_debug.c del DOL) y la DSP virtual a nivel de buzón (include/os/dsp.h)
target_sources(scon4_os PRIVATE src/os/dsp.c src/os/dsp_virtual.c)
# RKO (19/11/26 13:16) — T8.14 (D): la cola de la DSP para el host (os/dsp_cola.h): salCtrlDsp copia la lista y los PB de cada tic
target_sources(scon4_os PRIVATE src/os/dsp_cola.c)
# RKO (23/10/26 19:32) — T7.7: + src/os/gxfifo.c, la FIFO de GX del port (contrato include/guest/gxfifo.h; SCON4_GXFIFO y
# SCON4_GXFIFO_LOG en os/gxfifo_entorno.h). En libscon4_os para que ppcdiff y check.sh enlacen igual.
target_sources(scon4_os PRIVATE src/os/gxfifo.c)
# RKO (24/10/26 20:59) — T7.11: lectura del estado de los luchadores (visor y frame data) y frame data en vivo; contratos en
# include/os/visor_data.h y visor_fd.h. C puro, en todos los presets.
target_sources(scon4_os PRIVATE src/os/visor_data.c src/os/visor_fd.c)
# RKO (23/10/26 21:05) — T7.8: src/os/gx.c partido por fichero del SDK (src/os/gx/gx_*.c, uno por cada GX*.c de
# libs/dolphin/src/gx; lo compartido en src/os/gx/gx_interno.h, que incluyen con comillas). Mismo comportamiento.
target_sources(scon4_os PRIVATE src/os/gx/gx_attr.c src/os/gx/gx_bump.c src/os/gx/gx_displaylist.c src/os/gx/gx_framebuf.c
  src/os/gx/gx_geometry.c src/os/gx/gx_init.c src/os/gx/gx_light.c src/os/gx/gx_misc.c src/os/gx/gx_pixel.c src/os/gx/gx_tev.c
  src/os/gx/gx_texture.c src/os/gx/gx_transform.c
  src/os/gx/gx_perf.c) # RKO (24/10/26 17:19) — T7.9: GXPerf.c
target_link_libraries(scon4_os PUBLIC scon4_guest)
target_include_directories(scon4_os PRIVATE ${GEN})   # dolvars.h (estado de OSAlloc en sus direcciones del DOL)
add_dependencies(scon4_os scon4_gen)
# RKO (22/10/26 20:27) — T7.3: módulo de entrada (port/src/input; docs/f7/mando-uso.md): pad.c pide ahí la fila de cada
# frame (fuentes «guion», «vivo» y «nada») y la grabación. SCON4_SDL=ON (por defecto) añade la fuente «vivo» con el SDL3
# del sistema y scon4-mando; con OFF, ningún binario enlaza SDL y los 45 tests de antes siguen igual (más «entrada»).
option(SCON4_SDL "Mando en vivo con el SDL3 del sistema (fuente «vivo», scon4-mando)" ON)
add_subdirectory(src/input)   # SCON4_ENTRADA_FUENTES y, con SDL, scon4_entrada_sdl y scon4-mando
target_sources(scon4_os PRIVATE ${SCON4_ENTRADA_FUENTES})
target_include_directories(scon4_os PUBLIC src/input)
add_executable(test_gos tests/test_gos.c)
# gfn_guest_of necesita la tabla generada (alarmas guardan el manejador como dirección de consola)
target_link_libraries(test_gos scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME gos COMMAND test_gos)
# RKO (05/11/26 17:43) — T7.14 (A): gos_host_call, la llamada en la pila del host (contrato include/os/gos_host.h; sustituye a las pilas
# ucontext de input/pila_host.c y hsdview/hsdv_pila.c) y su prueba (pila, coma flotante, reentrancia, hilos, pila profunda, lockstep).
target_sources(scon4_os PRIVATE src/os/gos_host.c)
add_executable(test_gos_host tests/test_gos_host.c)
target_link_libraries(test_gos_host scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME gos_host COMMAND test_gos_host)

add_executable(test_vi tests/test_vi.c)
target_link_libraries(test_vi scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME vi COMMAND test_vi)

# RKO (27/09/26 01:40) — T5.1: código de juego (src/game) compilado como C para el port.
file(GLOB_RECURSE SCON4_GAME_SRC ${CMAKE_SOURCE_DIR}/../src/game/*.c ${CMAKE_SOURCE_DIR}/../src/sysdolphin/*.c)  # T5.14: + HSD
add_library(scon4_game STATIC ${SCON4_GAME_SRC})
# RKO (27/09/26 11:20) — T5.24: los ejecutables enlazan libm al final (HSD_MtxSRT usa sin/cos; ppcfp.h, fma)
target_include_directories(scon4_game PUBLIC ../include)
target_include_directories(scon4_game PRIVATE ${GEN})   # gnames.h (nombres reservados del DOL en el port)
add_dependencies(scon4_game scon4_gen)
target_link_libraries(scon4_game PUBLIC scon4_os)
# RKO (26/11/26 13:03) — T9.3 (A): órdenes de matriz solo-GX y su ejecutor (O1, ADR 008): en scon4_game porque el ejecutor usa
# HSD_MtxScaledAdd y HSD_MtxInverseConcat (src/sysdolphin) además de mtx.c y gx_transform.c (scon4_os).
target_sources(scon4_game PRIVATE src/gfx/gxmtx.c)
# RKO (03/12/26 18:56) — T9.12b-3 (A): D2 (plan B, docs/f9/dibujo-estudio.md §3): la instrumentación de stores, para MEDIR su coste (apagada por
# defecto; con OFF nada cambia). gcc pone «bl __asan_storeN_noabort» en cada store y __asan_memcpy/memmove/memset en vez de las mem*; las
# funciones, baratas (marcan el bloque de 64 B de MEM1 en un mapa), en src/d2_marca.c (scon4_guest, sin instrumentar; contrato en d2_marca.h).
# Qué se instrumenta (lo que haría falta en producción, ni más ni menos): lo que escribe la RAM de consola durante la lógica = scon4_game (el
# juego descompilado, HSD y gxmtx) y scon4_os (el SO del port: gos, alloc, PAD, ARAM/ARQ, DVD, tarjeta; el GX del port; MusyX; HVQM4; la DSP
# virtual). Fuera: scon4_guest (arranque y carga del DOL: antes del primer frame; coro y guestmem: la pila y el montón del host), scon4_gen (la
# tabla de funciones: solo lee), scon4_gx y scon4_audio (gxdec, gxtrad, el mezclador: leen la RAM y escriben el host), el banco y scon4-core.
# Lo que no ve: el asm y la E/S que escribe en MEM1 sin pasar por un store de C (pread del DVD): la cobertura del PC lo cuenta (SCON4_D2_COB).
# En el PC con SCON4_D2, además, los envoltorios de la cobertura (solo miran: d2_marca.c).
option(SCON4_D2 "D2: instrumentación de stores (kernel-address, solo escrituras) del juego y del SO del port, para medir su coste" OFF)
if(SCON4_D2)
  set(SCON4_D2_OPCIONES -fsanitize=kernel-address -fsanitize-recover=kernel-address --param=asan-instrument-reads=0 --param=asan-stack=0
      --param=asan-globals=1 --param=asan-instrumentation-with-call-threshold=0 --param=asan-kernel-mem-intrinsic-prefix=1)
  # asan-globals=1 HACE FALTA: con 0, gcc no instrumenta un store a una variable global con nombre y dentro de su tamaño (todas las del DOL de
  # gen/dolvars.h; la cobertura del PC lo vio: MusyX en .sbss sin marca cada frame). Con 1 los globales del host de estas unidades llevan zona roja
  # (más .bss/.data) y un constructor que los registra (no-op en d2_marca.c); sus stores siguen sin instrumentar (no son RAM de consola).
  target_compile_options(scon4_game PRIVATE ${SCON4_D2_OPCIONES})
  target_compile_options(scon4_os PRIVATE ${SCON4_D2_OPCIONES})
  target_sources(scon4_guest PRIVATE src/d2_marca.c)
  target_compile_definitions(scon4_guest PUBLIC SCON4_D2=1)
  if(NOT CMAKE_CROSSCOMPILING)
    target_link_options(scon4_guest INTERFACE -Wl,--wrap=memcpy,--wrap=memmove,--wrap=memset,--wrap=pread,--wrap=fread,--wrap=read
      -Wl,--wrap=strcpy,--wrap=strncpy,--wrap=strcat,--wrap=stpcpy,--wrap=snprintf,--wrap=vsnprintf,--wrap=qsort)
  endif()
endif()

add_executable(test_slib_file tests/test_slib_file.c)
target_link_libraries(test_slib_file scon4_game scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME slib_file COMMAND test_slib_file ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
add_executable(test_slib_ram tests/test_slib_ram.c)
target_link_libraries(test_slib_ram scon4_game scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME slib_ram COMMAND test_slib_ram ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
add_executable(test_slib_ftask tests/test_slib_ftask.c)
target_link_libraries(test_slib_ftask scon4_game scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME slib_ftask COMMAND test_slib_ftask ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
add_executable(test_slib_pack tests/test_slib_pack.c)
target_link_libraries(test_slib_pack scon4_game scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME slib_pack COMMAND test_slib_pack ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
add_executable(test_osinit tests/test_osinit.c)
target_include_directories(test_osinit PRIVATE ${GEN})
target_link_libraries(test_osinit scon4_game scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
foreach(v G4NJDA SG4JDA)
  add_test(NAME osinit_${v} COMMAND test_osinit ${CMAKE_SOURCE_DIR}/../orig/${v}/${v}.iso)
endforeach()
# RKO (17/11/26 14:46) — T8.7 (C): el reinicio en caliente (OSResetSystem → vuelta al arranque; src/core/reinicio.c) con el DOL de verdad
add_executable(test_reinicio tests/test_reinicio.c src/core/reinicio.c)
target_include_directories(test_reinicio PRIVATE ${GEN} src/core)
target_link_libraries(test_reinicio scon4_game scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
foreach(v G4NJDA SG4JDA)
  add_test(NAME reinicio_${v} COMMAND test_reinicio ${CMAKE_SOURCE_DIR}/../orig/${v}/${v}.iso)
endforeach()
# RKO (17/11/26 14:54) — T8.7 (C): «reinicio_escenario»: el reinicio en caliente en el juego de verdad (tests/reinicio_escenario.py: guardar, B+X+START,
# vuelta al arranque, la partida leída de la tarjeta conservada, frames continuos). Con la build con ventana, además con la ventana OCULTA
# (Vulkan): como «interfaz», solo con SCON4_PRUEBA_REINICIO_VENTANA=1; si no, la pasada sin ventana. Sin la ISO, SALTA (77).
# RKO (17/11/26 15:07) — T8.7 (orq): como entrada_vivo, no con UBSan: el juego entero cae por sus accesos desalineados (code_8007a850.c, gu16 en
# 0x802AFC93) y check.sh daba FALLO.
if(NOT SCON4_UBSAN)
  add_test(NAME reinicio_escenario COMMAND bash -c "v=''; [ \"\${SCON4_PRUEBA_REINICIO_VENTANA:-0}\" = 1 ] && [ '${SCON4_VENTANA}' = ON ] && v=ventana; exec ${SCON4_PY_SH} -I '${CMAKE_CURRENT_SOURCE_DIR}/tests/reinicio_escenario.py' '$<TARGET_FILE:scon4-core>' '${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso' '${CMAKE_SOURCE_DIR}/../tools/pad' '${CMAKE_CURRENT_BINARY_DIR}/prueba_reinicio_escenario' \$v")
  set_tests_properties(reinicio_escenario PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 1500)
endif()
add_executable(test_m_frame tests/test_m_frame.c)
target_link_libraries(test_m_frame scon4_game scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME m_frame COMMAND test_m_frame ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (27/09/26 12:45) — T5.19: la VM SEQ con un script sintético y la tabla de opcodes del DOL
add_executable(test_seq tests/test_seq.c)
target_link_libraries(test_seq -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME seq COMMAND test_seq ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (27/09/26 12:05) — T5.22: personajes (listas de equipo, huecos, rutas)
add_executable(test_chr tests/test_chr.c)
target_link_libraries(test_chr -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME chr COMMAND test_chr ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
add_executable(test_face tests/test_face.c)
target_link_libraries(test_face -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME face COMMAND test_face ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
add_executable(test_texture tests/test_texture.c)
target_link_libraries(test_texture -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME texture COMMAND test_texture ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
add_executable(test_phys tests/test_phys.c)
target_link_libraries(test_phys -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME phys COMMAND test_phys ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
add_executable(test_motplay tests/test_motplay.c)
target_link_libraries(test_motplay -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME motplay COMMAND test_motplay ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
add_executable(test_action tests/test_action.c)
target_link_libraries(test_action -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME action COMMAND test_action ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
add_executable(test_tcganim tests/test_tcganim.c)
target_link_libraries(test_tcganim -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME tcganim COMMAND test_tcganim ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
add_executable(test_pad tests/test_pad.c)
target_link_libraries(test_pad -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME pad COMMAND test_pad ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (27/09/26 15:20) — T5.37: fundidos de pantalla (fade_background_task)
add_executable(test_fade tests/test_fade.c)
target_link_libraries(test_fade -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME fade COMMAND test_fade ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (27/09/26 15:41) — T5.38: cámaras de HSD (CObj, WObj, lista Z)
add_executable(test_cobj tests/test_cobj.c)
target_link_libraries(test_cobj -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME cobj COMMAND test_cobj ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (27/09/26 15:54) — T5.39: cola de sonido, vibración, aleatorio y tablas del modo demo
add_executable(test_sound tests/test_sound.c)
target_link_libraries(test_sound -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME sound COMMAND test_sound ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (29/09/26 21:55) — T5.40: celdas TCG (TCG_UpdateCellData), música por streaming (DTK + get_song + ai.c) y escena por cámara
add_executable(test_tcg tests/test_tcg.c)
target_link_libraries(test_tcg -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME tcg COMMAND test_tcg ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
add_executable(test_dtk tests/test_dtk.c)
target_link_libraries(test_dtk -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME dtk COMMAND test_dtk ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (22/11/26 23:47) — T8.19 (A): el disco del vídeo (lecturas asíncronas con callback por alarma, DVDCancel, estados; os/dvd.c)
add_executable(test_dvd tests/test_dvd.c)
target_link_libraries(test_dvd -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME dvd COMMAND test_dvd ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (14/11/26 08:59) — T8.1 (A): la AI del port en tiempo virtual (AI DMA y AI-stream; apagado = nada escrito ni armado)
add_executable(test_ai tests/test_ai.c)
target_link_libraries(test_ai scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME ai COMMAND test_ai)
set_tests_properties(ai PROPERTIES TIMEOUT 120)   # un fallo de la hora del disparo puede dejar las alarmas en bucle
add_executable(test_scene tests/test_scene.c)
target_link_libraries(test_scene -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME scene COMMAND test_scene ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (14/11/26 09:01) — T8.1 (B): AR y ARQ del SDK (port/src/os/aram.c) con el sonido apagado y encendido
add_executable(test_aram tests/test_aram.c)
target_link_libraries(test_aram -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME aram COMMAND test_aram ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (18/11/26 20:35) — T8.9 (B): la ARAM de MusyX (musyx/hw_aramdma.c, hardware.c) sobre el AR/ARQ real con el sonido encendido (hasta T8.14, SCON4_MUSYX=c)
add_executable(test_musyx_hw tests/test_musyx_hw.c)
target_link_libraries(test_musyx_hw -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME musyx_hw COMMAND test_musyx_hw ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (18/11/26 20:46) — T8.9 (C): el SDK de la DSP, la DSP virtual (os/dsp.h) y musyx/hw_dolphin.c (77 = sin ISO)
add_executable(test_dsp tests/test_dsp.c)
target_link_libraries(test_dsp scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME dsp COMMAND test_dsp ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
set_tests_properties(dsp PROPERTIES SKIP_RETURN_CODE 77)
# RKO (19/11/26 13:16) — T8.14 (D): la cola de la DSP para el host (os/dsp_cola.c): numerada, sin esperas, lo más viejo se descarta
add_executable(test_dsp_cola tests/test_dsp_cola.c)
target_link_libraries(test_dsp_cola scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m pthread)
add_test(NAME dsp_cola COMMAND test_dsp_cola)
# RKO (15/11/26 14:29) — T8.4 (A): la prueba común de la tarjeta (el CARD del SDK sobre la tarjeta de referencia de B; 77 = sin ISO)
add_executable(test_card tests/test_card.c)
target_link_libraries(test_card -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME card COMMAND test_card ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
set_tests_properties(card PROPERTIES SKIP_RETURN_CODE 77)
# RKO (15/11/26 14:28) — T8.4 (B): la tarjeta virtual (dispositivo EXI, SCON4_TARJETA, imágenes, OSGetFontEncode, SRAM) y tools/tarjeta.py
# (con la imagen ref y la de una carpeta GCI del C comparadas byte a byte con las de Python)
add_executable(test_tarjeta tests/test_tarjeta.c)
target_link_libraries(test_tarjeta scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME tarjeta COMMAND test_tarjeta)
add_test(NAME tarjeta_py COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/../tools/test_tarjeta.py $<TARGET_FILE:test_tarjeta> ${CMAKE_CURRENT_BINARY_DIR}/prueba_tarjeta_py)
# RKO (17/11/26 14:51) — T8.7 (A): las partidas en el disco (escritura atómica, fallos de E/S, la regla de encendido, añadir/quitar/listar, gci: y
# raw: con el CARD del SDK; 77 = sin ISO lo del SDK). Escribe solo en su carpeta de la build (XDG_DATA_HOME y HOME apuntan ahí).
add_executable(test_tarjeta_disco tests/test_tarjeta_disco.c)
target_link_libraries(test_tarjeta_disco -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME tarjeta_disco COMMAND test_tarjeta_disco ${CMAKE_CURRENT_BINARY_DIR}/prueba_tarjeta_disco ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
set_tests_properties(tarjeta_disco PROPERTIES SKIP_RETURN_CODE 77)
# RKO (08/12/26 11:33) — T9.15 (B): los cortes simulados de un guardado (gos_tarjeta_corte_es: cerrar el proceso en cada punto de E/S; al arrancar
# otra vez la partida es la vieja o la nueva entera, nunca rota), con la secuencia del PC y con la de la Vita (-DTARJETA_SECUENCIA_BAK: tarjeta.c
# compilada otra vez dentro de la prueba, con el rename que no sobrescribe). Escriben solo en su carpeta de la build.
add_executable(test_tarjeta_corte tests/test_tarjeta_corte.c)
target_link_libraries(test_tarjeta_corte scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME tarjeta_corte COMMAND test_tarjeta_corte ${CMAKE_CURRENT_BINARY_DIR}/prueba_tarjeta_corte)
add_executable(test_tarjeta_corte_bak tests/test_tarjeta_corte.c src/os/tarjeta.c)
target_compile_definitions(test_tarjeta_corte_bak PRIVATE TARJETA_SECUENCIA_BAK)
target_link_libraries(test_tarjeta_corte_bak scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME tarjeta_corte_bak COMMAND test_tarjeta_corte_bak ${CMAKE_CURRENT_BINARY_DIR}/prueba_tarjeta_corte_bak)
# RKO (17/11/26 14:50) — T8.7 (A): la clave de la tarjeta en el registro y en las grabaciones, y el aviso al reproducir con otra (scon4-core, 40 frames)
add_test(NAME tarjeta_grabacion COMMAND ${SCON4_PY} -I ${CMAKE_CURRENT_SOURCE_DIR}/tests/tarjeta_grabacion.py $<TARGET_FILE:scon4-core>
         ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso ${CMAKE_CURRENT_BINARY_DIR}/prueba_tarjeta_grabacion)
set_tests_properties(tarjeta_grabacion PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 900)
# RKO (29/09/26 22:35) — T5.40: grupo 0x37 de la VM completo (celdas TCG)
add_executable(test_tcg37 tests/test_tcg37.c)
target_link_libraries(test_tcg37 -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME tcg37 COMMAND test_tcg37 ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (30/09/26 07:20) — T5.41: grupos TCG 0x38, 0x39, 0x3A y 0x3C completos
add_executable(test_tcggrp tests/test_tcggrp.c)
target_link_libraries(test_tcggrp -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME tcggrp COMMAND test_tcggrp ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (30/09/26 08:18) — T5.42: tipos especiales de celda TCG
add_executable(test_tcgtype tests/test_tcgtype.c)
target_link_libraries(test_tcgtype -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME tcgtype COMMAND test_tcgtype ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (27/09/26 12:25) — T5.23: sistema de clases de HSD (hsdNew, reserva de piezas)
add_executable(test_hsd_class tests/test_hsd_class.c)
target_link_libraries(test_hsd_class -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME hsd_class COMMAND test_hsd_class ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (27/09/26 11:13) — T5.24: carga de modelos de HSD (JObj/DObj/MObj/TObj/PObj)
add_executable(test_hsd_jobj tests/test_hsd_jobj.c)
target_link_libraries(test_hsd_jobj -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME hsd_jobj COMMAND test_hsd_jobj ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (27/09/26 12:20) — T5.25: sistema de GObj de HSD
add_executable(test_gobj tests/test_gobj.c)
target_link_libraries(test_gobj -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME gobj COMMAND test_gobj ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (27/09/26 12:37) — T5.26: animaciones de modelos (reproductores, .mot)
add_executable(test_motion tests/test_motion.c)
target_link_libraries(test_motion -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME motion COMMAND test_motion ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (27/09/26 12:48) — T5.27: animación procedural de articulaciones
add_executable(test_modeldyn tests/test_modeldyn.c)
target_link_libraries(test_modeldyn -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME modeldyn COMMAND test_modeldyn ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (27/09/26 13:05) — T5.28: matemáticas, matrices de los JObj y pool de huesos dinámicos
add_executable(test_jointmtx tests/test_jointmtx.c)
target_link_libraries(test_jointmtx -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME jointmtx COMMAND test_jointmtx ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
add_executable(test_tsk tests/test_tsk.c)
target_link_libraries(test_tsk scon4_game scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME tsk COMMAND test_tsk)
add_executable(test_slib_memory tests/test_slib_memory.c)
target_link_libraries(test_slib_memory scon4_game scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME slib_memory COMMAND test_slib_memory)

add_executable(test_alloc tests/test_alloc.c)
target_link_libraries(test_alloc scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
set(ALLOC_TRACE ${CMAKE_SOURCE_DIR}/../dumps/SG4JDA_alloc_trace.tsv)
if(EXISTS ${ALLOC_TRACE})
  add_test(NAME alloc_SG4JDA COMMAND test_alloc ${CMAKE_SOURCE_DIR}/../orig/SG4JDA/SG4JDA.iso ${ALLOC_TRACE})
endif()

add_executable(test_boot tests/test_boot.c)
target_link_libraries(test_boot scon4_guest)

add_executable(test_guestfn tests/test_guestfn.c)
# fntable.o entero (no solo lo referenciado desde la librería estática): los stubs deben existir aunque nadie los llame
target_link_libraries(test_guestfn -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
# RKO (27/11/26 07:24) — T9.5 (B): O5, gfn_by_guest/gfn_host_of por cubos frente a la búsqueda binaria de hoy, exhaustiva (texto de cada DOL y
# 0x80000000-0x817FFFFF byte a byte en ctest; los 2^32 a mano con «test_gfn_cubos main.dol --todo»)
add_executable(test_gfn_cubos tests/test_gfn_cubos.c)
target_link_libraries(test_gfn_cubos -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)

enable_testing()
foreach(v G4NJDA SG4JDA)
  set(dol ${CMAKE_SOURCE_DIR}/../orig/${v}/sys/main.dol)
  set(dump ${CMAKE_SOURCE_DIR}/../dumps/${v}_entry_mem1.raw)
  if(EXISTS ${dump})
    add_test(NAME dolload_${v} COMMAND test_dolload ${dol} ${dump})
  else()
    add_test(NAME dolload_${v} COMMAND test_dolload ${dol})
  endif()
  add_test(NAME guestfn_${v} COMMAND test_guestfn ${dol})
  add_test(NAME gfn_cubos_${v} COMMAND test_gfn_cubos ${dol}) # T9.5 (B): O5
  if(EXISTS ${dump})
    add_test(NAME boot_${v} COMMAND test_boot ${CMAKE_SOURCE_DIR}/../orig/${v}/${v}.iso ${dump})
  endif()
endforeach()
add_test(NAME dolsyms COMMAND ${SCON4_PY} ${CMAKE_SOURCE_DIR}/../tools/check_dolsyms.py $<TARGET_FILE:test_guestfn> ${GEN}/dolsyms.ld)
add_test(NAME dolsyms_game COMMAND ${SCON4_PY} ${CMAKE_SOURCE_DIR}/../tools/check_dolsyms.py $<TARGET_FILE:test_slib_file> ${GEN}/dolsyms.ld)
# RKO (11/12/26 21:16) — F10: los débiles del código común, cada uno justificado para PE/COFF (tools/weak_permitidos.tsv); corre igual en Linux y Windows
add_test(NAME check_weak COMMAND ${SCON4_PY} ${CMAKE_SOURCE_DIR}/../tools/check_weak.py ${CMAKE_SOURCE_DIR}/..)

# RKO (22/10/26 20:27) — T7.3: pruebas del módulo de entrada. «entrada» (C puro, siempre): conversión, mandos.ini,
# perfiles, atajos, tablas. Con SDL3: «entrada_sdl» y «entrada_sdl_pausa» (mandos virtuales de SDL por el backend; la
# pausa del port, el avance y la desconexión), «mando_asignar» (el asistente
# con un mando virtual que pulsa solo) y, con la ISO, «entrada_vivo» (vivo → grabado → reproducido: mismos hashes).
# RKO (23/10/26 19:32) — T7.7: «gxfifo» (C): los tres modos, el orden de bytes de cada tipo (negativos, f32 con NaN y −0), el
# búfer que crece con frames grandes (y sus abort), gxfifo_nuevo_frame, el gancho en orden, SCON4_GXFIFO/SCON4_GXFIFO_LOG
# con su registro «frame bytes hash», y GXPosition2f32/GXColor4u8 de os/gx.c por la FIFO.
add_executable(test_gxfifo tests/test_gxfifo.c)
target_link_libraries(test_gxfifo scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME gxfifo COMMAND test_gxfifo ${CMAKE_CURRENT_BINARY_DIR}/prueba_gxfifo)
# RKO (26/11/26 13:03) — T9.3 (A): «gxmtx»: el ejecutor de órdenes de matriz frente al camino de antes de O1 (FIFO byte a byte; NI 0/1;
# no invertible; emitir en modo inmediato).
add_executable(test_gxmtx tests/test_gxmtx.c)
target_link_libraries(test_gxmtx scon4_game scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME gxmtx COMMAND test_gxmtx)
# RKO (26/11/26 13:47) — T9.3 (B): «gxmtx_diferido»: O1 diferido de punta a punta (pseudo-órdenes en la FIFO, gxdec las expande) con todos los casos del
# ejecutor: lo que ve gxdec, byte a byte lo de inmediato
add_executable(test_gxmtx_diferido tests/test_gxmtx_diferido.c)
target_link_libraries(test_gxmtx_diferido scon4_game scon4_os scon4_gx -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME gxmtx_diferido COMMAND test_gxmtx_diferido)
# RKO (11/12/26 11:18) — T9.19 (A): «gxmtx_exp»: el expansor de O1 en otro hilo (la app de la Vita; src/gfx/gxmtx_exp.c, fuera de las bibliotecas:
# solo lo enlazan la app y esta prueba): la FIFO cruda + la cola juntadas, byte a byte lo de inmediato
add_executable(test_gxmtx_exp tests/test_gxmtx_exp.c src/gfx/gxmtx_exp.c)
target_include_directories(test_gxmtx_exp PRIVATE src/gfx)
target_link_libraries(test_gxmtx_exp scon4_game scon4_os scon4_gx -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME gxmtx_exp COMMAND test_gxmtx_exp)
# RKO (26/11/26 16:43) — T9.4 (A): «ppcfp_lote»: el fuzz de O2, cada lote frente a la vía lenta bit a bit (20000 casos por función; el largo,
# fuera de ctest: test_ppcfp_lote CASOS SEMILLA MÁSCARA). El núcleo (ppcfp_lote_fuzz.c) lo reutiliza el banco de la Vita.
add_executable(test_ppcfp_lote tests/test_ppcfp_lote.c tests/ppcfp_lote_fuzz.c)
target_link_libraries(test_ppcfp_lote scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME ppcfp_lote COMMAND test_ppcfp_lote)
# RKO (27/11/26 07:31) — T9.5 (A): «ppcfp_o4»: el fuzz de O4, el camino rápido de la fma de doble frente a ppcfp_fma_lenta bit a bit (400000 casos, mitad con
# el FTZ+DAZ del host; el largo, fuera de ctest: test_ppcfp_o4 CASOS SEMILLA MÁSCARA FZ). El núcleo (ppcfp_o4_fuzz.c) lo reutiliza el banco de la Vita.
add_executable(test_ppcfp_o4 tests/test_ppcfp_o4.c tests/ppcfp_o4_fuzz.c)
target_link_libraries(test_ppcfp_o4 scon4_guest m)
add_test(NAME ppcfp_o4 COMMAND test_ppcfp_o4)
# RKO (27/11/26 10:46) — T9.6 (A): «mx_o7»: el fuzz de O7, HandleReverb por el lote frente a la vía de siempre, la zona de RAM de consola byte a byte (20000
# llamadas de 160 muestras, NI 0/1; el largo, fuera de ctest: test_mx_o7 CASOS SEMILLA) y el microbanco (lento = rápido). El núcleo (mx_o7_fuzz.c) lo
# reutiliza el banco de la Vita.
add_executable(test_mx_o7 tests/test_mx_o7.c tests/mx_o7_fuzz.c)
target_link_libraries(test_mx_o7 scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
add_test(NAME mx_o7 COMMAND test_mx_o7)
# RKO (24/10/26 20:59) — T7.11: «visor_fd» (frame data en vivo frente a las reglas de framedata.py) y, con SDL3, «visor2d»
add_executable(test_visor_fd tests/test_visor_fd.c)
target_link_libraries(test_visor_fd scon4_os)
add_test(NAME visor_fd COMMAND test_visor_fd ${CMAKE_CURRENT_BINARY_DIR}/prueba_visor_fd)
# RKO (24/10/26 21:11) — T7.11 (V1): «visor_data»: visor_leer con luchadores sintéticos en la RAM de consola (sin ISO) y el TSV de
# SCON4_FRAMEDATA sobre ellos frente al de T5.68 (escribe en su carpeta de la build)
add_executable(test_visor_data tests/test_visor_data.c)
target_link_libraries(test_visor_data scon4_os)
add_test(NAME visor_data COMMAND test_visor_data ${CMAKE_CURRENT_BINARY_DIR})
add_executable(test_entrada tests/test_entrada.c)
target_link_libraries(test_entrada scon4_os)
add_test(NAME entrada COMMAND test_entrada ${CMAKE_CURRENT_BINARY_DIR}/prueba_entrada)
if(SCON4_SDL)
  add_executable(test_entrada_sdl tests/test_entrada_sdl.c)
  target_link_libraries(test_entrada_sdl scon4_entrada_sdl)
  add_test(NAME entrada_sdl COMMAND test_entrada_sdl ${CMAKE_CURRENT_BINARY_DIR}/prueba_entrada_sdl)
  add_test(NAME entrada_sdl_pausa COMMAND test_entrada_sdl ${CMAKE_CURRENT_BINARY_DIR}/prueba_entrada_sdl pausa)
  add_test(NAME entrada_sdl_toque COMMAND test_entrada_sdl ${CMAKE_CURRENT_BINARY_DIR}/prueba_entrada_sdl toque)  # T7.4
  add_test(NAME entrada_sdl_deck COMMAND test_entrada_sdl ${CMAKE_CURRENT_BINARY_DIR}/prueba_entrada_sdl deck)  # RKO (24/11/26 19:30) — T8.27 (C): el mando de la Steam Deck
  # RKO (11/11/26 20:07) — T7.21a (B): varios oyentes de la pausa y de los atajos, el «nada» de SCON4_MANDO_ATAJOS y las tarjetas del mando
  add_test(NAME entrada_sdl_oyentes COMMAND test_entrada_sdl ${CMAKE_CURRENT_BINARY_DIR}/prueba_entrada_sdl oyentes)
  # RKO (12/11/26 18:52) — T7.21b (A): el menú de entrenamiento en la pausa: lo pulsado con él abierto no llega al juego
  add_test(NAME entrada_sdl_menu COMMAND test_entrada_sdl ${CMAKE_CURRENT_BINARY_DIR}/prueba_entrada_sdl menu)
  add_test(NAME mando_asignar COMMAND ${SCON4_PY} ${CMAKE_CURRENT_SOURCE_DIR}/tests/mando_asignar.py $<TARGET_FILE:scon4-mando>
           ${CMAKE_CURRENT_BINARY_DIR}/prueba_mando_asignar)
  # RKO (12/11/26 18:41) — T7.21b (B): «asignacion»: la máquina de estados de asignar (src/input/asignacion.h) y lo que entrada_sdl le da al asistente en pantalla
  add_executable(test_asignacion tests/test_asignacion.c)
  target_link_libraries(test_asignacion scon4_entrada_sdl)
  add_test(NAME asignacion COMMAND test_asignacion ${CMAKE_CURRENT_BINARY_DIR}/prueba_asignacion)
endif()

# RKO (23/10/26 16:57) — T7.5: la capa GX con backends (ADR 006 punto 1; docs/f7/imagen.md §3). scon4_gx = gxdec (el
# decodificador común de la FIFO de hardware, contrato en src/gfx/gxdec.h) y el backend nulo (src/gfx/gfx_backend.h), en C99
# puro y sin nada del host (también para la Vita), en todos los presets. src/gfx/CMakeLists.txt (aurora) solo entra con
# SCON4_VENTANA. Pruebas: «gxdec» (FIFO a mano con su RAM, texto canónico y fuzz) y «gxdec_oraculo» (el corpus del oráculo en
# Python, tools/gxfifo/corpus.py, comparado línea a línea con gxdec_volcar por tools/gxfifo.py comparar).
add_library(scon4_gx STATIC src/gfx/gxdec.c src/gfx/backend_null.c src/gfx/gxtrad.c src/gfx/dff.c) # RKO (23/10/26 18:29) — T7.6: + dff
# RKO (24/10/26 19:11) — T7.10: + dff_escritor (el escritor de .dff desde la FIFO del port; contrato en src/gfx/dff_escritor.h)
target_sources(scon4_gx PRIVATE src/gfx/dff_escritor.c)
# RKO (07/11/26 08:12) — T7.19 (B): + estado_gx (el estado de GX serializable: registro de gxdec y mapa de TLUT; docs/f7/imagen.md §3.6)
target_sources(scon4_gx PRIVATE src/gfx/estado_gx.c)
# RKO (27/11/26 16:50) — T9.8 (A): + gxestado (el estado del dibujo de GX común a los backends, fuera de gxtrad; contrato en src/gfx/gxestado.h)
target_sources(scon4_gx PRIVATE src/gfx/gxestado.c)
# RKO (27/11/26 23:05) — T9.9a (A): + gxpaq (la geometría en paquetes de dibujo para el backend de la Vita; contrato en src/gfx/gxpaq.h)
target_sources(scon4_gx PRIVATE src/gfx/gxpaq.c)
# RKO (28/11/26 02:13) — T9.9b (A): + gxtex (las texturas de GX en formatos de la Vita y su caché; contrato en src/gfx/gxtex.h)
target_sources(scon4_gx PRIVATE src/gfx/gxtex.c)
# RKO (04/12/26 14:03) — T9.13b-1 (B): + gxcola (gxpaq+gxtex del frame N en su hilo con un frame de cola y la barrera; contrato en src/gfx/gxcola.h).
# Linux: pthread (quien llame a gxcola enlaza pthread; con glibc ≥ 2.34 va en la libc); Vita: plat_hilo_crear débil + SceKernelSema
target_sources(scon4_gx PRIVATE src/gfx/gxcola.c)
# RKO (04/12/26 14:41) — T9.13b-1 (B): + gxlee (lo que lee de la RAM el lado de GX de un frame y GxComprobar, el modo comprobar de la barrera;
# contrato en src/gfx/gxlee.h) y su prueba «gxlee» (sintética: rangos exactos y bytes dentro/fuera en los bordes)
target_sources(scon4_gx PRIVATE src/gfx/gxlee.c)
add_executable(test_gxlee tests/test_gxlee.c)
target_link_libraries(test_gxlee scon4_gx)
set_target_properties(test_gxlee PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxlee COMMAND test_gxlee)
target_include_directories(scon4_gx PUBLIC src/gfx)
set_target_properties(scon4_gx PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_executable(test_gxdec tests/test_gxdec.c)
target_link_libraries(test_gxdec scon4_gx)
add_test(NAME gxdec COMMAND test_gxdec ${CMAKE_CURRENT_BINARY_DIR})
# RKO (26/11/26 13:40) — T9.3 (B): «gxdec_pseudo»: la pseudo-orden del port (0xF8, O1 diferido) en gxdec con un expansor de prueba
add_executable(test_gxdec_pseudo tests/test_gxdec_pseudo.c)
target_link_libraries(test_gxdec_pseudo scon4_gx)
add_test(NAME gxdec_pseudo COMMAND test_gxdec_pseudo)
add_executable(gxdec_volcar tests/gxdec_volcar.c)
target_link_libraries(gxdec_volcar scon4_gx)
add_test(NAME gxdec_oraculo COMMAND ${CMAKE_COMMAND} -DRAIZ=${CMAKE_SOURCE_DIR}/.. -DDIR=${CMAKE_CURRENT_BINARY_DIR}/prueba_gxdec_oraculo
         -DVOLCAR=$<TARGET_FILE:gxdec_volcar> -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/gxdec_oraculo.cmake)
# RKO (23/10/26 17:24) — T7.5: gxtrad (src/gfx/gxtrad.c, en scon4_gx), el traductor de la FIFO de hardware al dialecto de
# aurora, y su prueba en C sin aurora (test_gxtrad: bytes exactos, ids y versiones, ranuras de TLUT, copias, restaurar y fuzz
# recorrido con las reglas del procesador de aurora). La prueba contra el procesador de aurora de verdad está en
# src/gfx/CMakeLists.txt (gxtrad_aurora, solo con SCON4_VENTANA).
add_executable(test_gxtrad tests/test_gxtrad.c)
target_link_libraries(test_gxtrad scon4_gx)
set_target_properties(test_gxtrad PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxtrad COMMAND ${CMAKE_COMMAND} -DRAIZ=${CMAKE_SOURCE_DIR}/.. -DDIR=${CMAKE_CURRENT_BINARY_DIR}/prueba_gxtrad
         -DPRUEBA=$<TARGET_FILE:test_gxtrad> -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/gxtrad.cmake)
# RKO (23/10/26 18:29) — T7.6: el lector de .dff de Dolphin y su reproductor (src/gfx/dff.{h,c}, en scon4_gx). «dff»: .dff
# sintéticos con la estructura del de Dolphin (los dos órdenes de bytes, versiones 1-6), ficheros cortados o estropeados, el
# reproductor a trozos, el estado inicial como FIFO y fuzz. dff_info: resumen de un .dff de verdad y su paso por gxdec y
# gxtrad (no es ctest: las grabaciones del usuario, build/t76/*.dff, no se versionan).
add_executable(test_dff tests/test_dff.c)
target_link_libraries(test_dff scon4_gx)
set_target_properties(test_dff PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME dff COMMAND test_dff)
# RKO (07/11/26 08:12) — T7.19 (B): el estado de GX serializable (src/gfx/estado_gx.h): formato, y bit a bit tras guardar en N y restaurar en un
# traductor nuevo (directo y resimulando con gxtrad_analizar) con FIFO sintética de varios frames y al azar; sin datos del juego.
add_executable(test_estado_gx tests/test_estado_gx.c)
target_link_libraries(test_estado_gx scon4_gx)
set_target_properties(test_estado_gx PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME estado_gx COMMAND test_estado_gx)
# RKO (27/11/26 16:50) — T9.8 (A): gxestado sin aurora ni gxtrad (enlaza solo gxestado.c y gxdec.c, no scon4_gx): lo que demuestra que el corte
# sirve a otro backend (el de la Vita, T9.9-T9.13)
add_executable(test_gxestado tests/test_gxestado.c src/gfx/gxestado.c src/gfx/gxdec.c)
target_include_directories(test_gxestado PRIVATE src/gfx)
set_target_properties(test_gxestado PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxestado COMMAND test_gxestado)
# RKO (27/11/26 23:05) — T9.9a (A): gxpaq sin aurora ni gxtrad (casos sintéticos de cada formato, primitivo, lote y de la caché de DL; sin datos del
# juego) y gxpaq_medir (Linux, no ctest: las cifras por frame sobre las .dff de build/; sale 77 sin ellas)
add_executable(test_gxpaq tests/test_gxpaq.c src/gfx/gxpaq.c src/gfx/gxestado.c src/gfx/gxdec.c)
target_include_directories(test_gxpaq PRIVATE src/gfx)
# RKO (28/11/26 21:58) — T9.10a (R): gxpaq lleva el banco de BP 0xE0-0xE7 en la clave del lote (gxtev_banco_bp: gxtev.c, que usa libm)
target_sources(test_gxpaq PRIVATE src/gfx/gxtev.c)
# RKO (04/12/26 10:11) — T9.13a (A): gxpaq valida la caché de DL contra copia con gxtex_iguales (gxtex.c)
target_sources(test_gxpaq PRIVATE src/gfx/gxtex.c)
target_link_libraries(test_gxpaq m)
set_target_properties(test_gxpaq PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxpaq COMMAND test_gxpaq)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  add_executable(gxpaq_medir tests/gxpaq_medir.c)
  target_link_libraries(gxpaq_medir scon4_gx)
  set_target_properties(gxpaq_medir PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
endif()
# RKO (28/11/26 02:13) — T9.9b (A): gxtex sin aurora (todos los formatos y tamaños raros, mips, TLUT y la caché, frente a la referencia independiente
# de B, tests/gxtex_ref.c; con --dff FICH, también una .dff del juego: 77 si falta) y gxtex_medir (Linux, no ctest: las cifras por frame)
add_executable(test_gxtex tests/test_gxtex.c tests/gxtex_ref.c)
target_include_directories(test_gxtex PRIVATE tests)
target_link_libraries(test_gxtex scon4_gx)
set_target_properties(test_gxtex PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxtex COMMAND test_gxtex)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  add_executable(gxtex_medir tests/gxtex_medir.c)
  target_link_libraries(gxtex_medir scon4_gx)
  set_target_properties(gxtex_medir PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
endif()
# RKO (04/12/26 14:03) — T9.13b-1 (B): gxcola (Linux): «gxcola» = prueba sintética (cola = serie frame a frame, barrera, rc, cola de uno, esperas
# dormidas, entorno FP; sin datos del juego) y gxcola_oraculo (no ctest: gxpaq+gxtex en cola = en serie sobre las .dff de build/; 77 sin ellas)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  add_executable(test_gxcola tests/test_gxcola.c)
  target_link_libraries(test_gxcola scon4_gx pthread)
  set_target_properties(test_gxcola PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
  add_test(NAME gxcola COMMAND test_gxcola)
  add_executable(gxcola_oraculo tests/gxcola_oraculo.c)
  target_link_libraries(gxcola_oraculo scon4_gx m pthread)
  set_target_properties(gxcola_oraculo PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
  # RKO (04/12/26 14:22) — T9.13b-1 (A): gxpaq_gancho_tex (no ctest): gxtex por el gancho cb_dibujo de gxpaq = gxtex sobre su propia pasada
  add_executable(gxpaq_gancho_tex tests/gxpaq_gancho_tex.c)
  target_link_libraries(gxpaq_gancho_tex scon4_gx m)
  set_target_properties(gxpaq_gancho_tex PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
  # RKO (04/12/26 14:51) — T9.13b-1 (A): gxpaq_dec_propio (no ctest): el recorrido propio de la FIFO en gxpaq = gxdec_run + visitante (y errores)
  add_executable(gxpaq_dec_propio tests/gxpaq_dec_propio.c)
  target_link_libraries(gxpaq_dec_propio scon4_gx m)
  set_target_properties(gxpaq_dec_propio PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
endif()
# RKO (28/11/26 21:11) — T9.10a (A): + gxtev (la descripción del material de GX, su clave y la referencia en C del píxel y del vértice; contrato
# en src/gfx/gxtev.h; usa sqrtf/exp2f: libm), test_gxtev (casos con respuesta a mano, normalización y clave; con --dff FICH también una .dff
# del juego: 77 si falta) y gxtev_medir (Linux, no ctest: µs de describir + clave por frame y claves por escena)
target_sources(scon4_gx PRIVATE src/gfx/gxtev.c)
target_link_libraries(scon4_gx PUBLIC m)
add_executable(test_gxtev tests/test_gxtev.c)
target_link_libraries(test_gxtev scon4_gx)
set_target_properties(test_gxtev PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxtev COMMAND test_gxtev)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  add_executable(gxtev_medir tests/gxtev_medir.c)
  target_link_libraries(gxtev_medir scon4_gx)
  set_target_properties(gxtev_medir PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
endif()
# RKO (02/12/26 19:08) — T9.10b (A): + gxsomb (los generadores de sombreadores GLSL ES 1.00 y CG desde la forma de gxtev; contrato en
# src/gfx/gxsomb.h; solo texto, sin GL), test_gxsomb (ctest sin GL: determinismo, cuerpo de producción = de banco, disposición y la memo de
# gxtev_describir_memo frente a describir siempre con mutaciones de una palabra) y gxsomb_medir (Linux, no ctest: claves y textos por escena,
# µs de generar, tamaños, presupuesto de uniformes con la paleta de gxpaq y la memo sobre las .dff; 77 sin ellas)
target_sources(scon4_gx PRIVATE src/gfx/gxsomb.c)
add_executable(test_gxsomb tests/test_gxsomb.c)
target_link_libraries(test_gxsomb scon4_gx)
set_target_properties(test_gxsomb PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxsomb COMMAND test_gxsomb)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  add_executable(gxsomb_medir tests/gxsomb_medir.c)
  target_link_libraries(gxsomb_medir scon4_gx)
  set_target_properties(gxsomb_medir PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
endif()
# RKO (28/11/26 21:20) — T9.10a (B): la referencia independiente del TEV y del vértice desde los registros crudos (tests/gxtev_ref.c, escrita sin leer
# gxtev.c) con respuestas a mano (test_gxtev_ref: solo los tipos de gxtev.h, sin scon4_gx), y gxtev_red, la red de la descripción y el TEV (A = B bit
# a bit en píxeles y vértices, la clave) sobre las .dff de build/ (no es ctest con ellas: sale 77 sin .dff); su parte sin datos del juego
# (--sintetico: todo lo que el corpus no tiene y las mutaciones de una palabra) sí es ctest
add_executable(test_gxtev_ref tests/test_gxtev_ref.c tests/gxtev_ref.c)
target_include_directories(test_gxtev_ref PRIVATE src/gfx tests)
target_link_libraries(test_gxtev_ref m)
set_target_properties(test_gxtev_ref PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxtev_ref COMMAND test_gxtev_ref)
add_executable(gxtev_red tests/gxtev_red.c tests/gxtev_ref.c tests/gxpaq_oraculo.c)
target_include_directories(gxtev_red PRIVATE tests)
target_link_libraries(gxtev_red scon4_gx)
set_target_properties(gxtev_red PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxtev_red_sintetico COMMAND gxtev_red --sintetico 3000)
# RKO (02/12/26 19:05) — T9.10b (B): gxsomb_banco, el banco GLES2 SIN VENTANA de los sombreadores de gxsomb (EGL_MESA_platform_surfaceless: FBO
# RGBA8 para el píxel y transform feedback para el vértice) frente a gxtev_pixel/gxtev_vertice, sobre las .dff de build/ (no es ctest con ellas)
# y en modo sintético (sí: con llvmpipe y una semilla corta; 77 si no hay EGL/GLES o dispositivo). Opcional: solo si están EGL, GLESv2 y GLES3/gl3.h.
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  find_path(SCON4_GLES3_INC GLES3/gl3.h)
  find_library(SCON4_EGL_LIB EGL)
  find_library(SCON4_GLESV2_LIB GLESv2)
  if(SCON4_GLES3_INC AND SCON4_EGL_LIB AND SCON4_GLESV2_LIB)
    add_executable(gxsomb_banco tests/gxsomb_banco.c tests/gxpaq_oraculo.c)
    target_include_directories(gxsomb_banco PRIVATE tests ${SCON4_GLES3_INC})
    target_link_libraries(gxsomb_banco scon4_gx ${SCON4_EGL_LIB} ${SCON4_GLESV2_LIB})
    set_target_properties(gxsomb_banco PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
    add_test(NAME gxsomb_banco COMMAND gxsomb_banco --sintetico 300 --semilla 7)
    set_tests_properties(gxsomb_banco PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 300
      ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;MESA_SHADER_CACHE_DIR=${CMAKE_CURRENT_BINARY_DIR}/mesa_cache")
  endif()
endif()
# RKO (02/12/26 22:15) — T9.10c (A): gxgl_estado (la traducción del estado de GX a GLES2 y la operación lógica reescrita; C99 puro, sin GL) en
# scon4_gx; gxgl.c (el render GLES2) va con gxgl_render, el render sin ventana de las .dff (EGL sin superficie; opcional: EGL, GLESv2,
# GLES2/gl2.h y libpng; Linux)
target_sources(scon4_gx PRIVATE src/gfx/gxgl_estado.c)
add_executable(test_gxgl tests/test_gxgl.c)
target_link_libraries(test_gxgl scon4_gx m)
set_target_properties(test_gxgl PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxgl COMMAND test_gxgl)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  find_path(SCON4_GLES2_INC GLES2/gl2.h)
  find_library(SCON4_EGL_LIB EGL)
  find_library(SCON4_GLESV2_LIB GLESv2)
  find_package(PNG QUIET)
  if(SCON4_GLES2_INC AND SCON4_EGL_LIB AND SCON4_GLESV2_LIB AND PNG_FOUND)
    add_executable(gxgl_render tests/gxgl_render.c src/gfx/gxgl.c)
    target_include_directories(gxgl_render PRIVATE src/gfx ${SCON4_GLES2_INC})
    target_compile_definitions(gxgl_render PRIVATE _POSIX_C_SOURCE=200809L)
    target_link_libraries(gxgl_render scon4_gx ${SCON4_EGL_LIB} ${SCON4_GLESV2_LIB} PNG::PNG)
    set_target_properties(gxgl_render PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
  endif()
endif()
# RKO (02/12/26 22:05) — T9.10c (B): gxgl_red, el oráculo independiente de la traducción de estado (tests/gxgl_ref.c, desde los registros crudos,
# escrito sin leer gxgl.c) frente a gxgl_traducir de A, el censo y las clases para el SSIM (con .dff: no es ctest, sale 77 sin ellas); ctest: las
# dos tablas de la operación lógica evaluadas en los 65 536 pares (las cifras que declara A tienen que cuadrar)
add_executable(gxgl_red tests/gxgl_red.c tests/gxgl_ref.c)
target_include_directories(gxgl_red PRIVATE tests src/gfx)
target_compile_definitions(gxgl_red PRIVATE GXGL_RED_CON_A)
target_link_libraries(gxgl_red scon4_gx m)
set_target_properties(gxgl_red PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxgl_red_tabla COMMAND gxgl_red --tabla)
add_test(NAME gxgl_red_sintetico COMMAND gxgl_red --sintetico 20000)
# RKO (03/12/26 01:34) — T9.11 (B): gxcopia_red, el oráculo independiente de las copias del EFB (tests/gxcopia_ref.c, desde los registros crudos,
# escrito sin leer gxgl.c): el censo de las copias en las .dff y, con libpng, la comparación con lo que deja gxgl_render --copias (no son ctest:
# salen 77 sin datos); ctest: el oráculo frente a una cuenta ingenua a escala 1 y 2 (caja, formatos, borrado), sin datos
add_executable(gxcopia_red tests/gxcopia_red.c tests/gxcopia_ref.c)
target_include_directories(gxcopia_red PRIVATE tests src/gfx)
target_link_libraries(gxcopia_red scon4_gx m)
set_target_properties(gxcopia_red PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
find_package(PNG QUIET)
if(PNG_FOUND AND CMAKE_SYSTEM_NAME STREQUAL "Linux") # (en la Vita, libpng.a pide pow detrás de -lm: la comparación es del PC)
  target_compile_definitions(gxcopia_red PRIVATE GXCOPIA_PNG)
  target_link_libraries(gxcopia_red PNG::PNG)
endif()
add_test(NAME gxcopia_red_propio COMMAND gxcopia_red --propio 400 --semilla 11)
# y gxcopia_gl: el mismo oráculo frente al camino de copia de A (gxgl_copia_probar, gxgl.c) en copias sintéticas, con EGL sin superficie (Linux,
# opcional como gxgl_render); ctest con llvmpipe, 77 sin EGL
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND SCON4_GLES2_INC AND SCON4_EGL_LIB AND SCON4_GLESV2_LIB AND PNG_FOUND)
  add_executable(gxcopia_gl tests/gxcopia_red.c tests/gxcopia_ref.c src/gfx/gxgl.c)
  target_include_directories(gxcopia_gl PRIVATE tests src/gfx ${SCON4_GLES2_INC})
  target_compile_definitions(gxcopia_gl PRIVATE GXCOPIA_CON_A GXCOPIA_PNG _POSIX_C_SOURCE=200809L)
  target_link_libraries(gxcopia_gl scon4_gx ${SCON4_EGL_LIB} ${SCON4_GLESV2_LIB} PNG::PNG m)
  set_target_properties(gxcopia_gl PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
  add_test(NAME gxcopia_gl_sintetico COMMAND gxcopia_gl --sintetico 150 --semilla 5)
  set_tests_properties(gxcopia_gl_sintetico PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 300
    ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;MESA_SHADER_CACHE_DIR=${CMAKE_CURRENT_BINARY_DIR}/mesa_cache")
  # RKO (08/12/26 16:01) — T9.16a (B): gxgl_tam_gl, el tamaño del EFB en caliente (gxgl_cambiar_tam, el menú de la Vita) con gxgl.c compilado con -DGXGL_SS
  # (como en la Vita; el gxgl.c de gxgl_render/gxcopia_gl, sin la macro, no cambia): 48 cambios frente a un GxGl recién iniciado, byte a byte, y los objetos
  # de GL contados con --wrap (sin fugas); «_mutante»: perder las copias sin borrarlas tiene que dar fuga. 77 sin EGL
  add_executable(gxgl_tam_gl tests/gxgl_tam_gl.c tests/gxcopia_ref.c src/gfx/gxgl.c)
  target_include_directories(gxgl_tam_gl PRIVATE tests src/gfx ${SCON4_GLES2_INC})
  target_compile_definitions(gxgl_tam_gl PRIVATE GXGL_SS _POSIX_C_SOURCE=200809L)
  target_link_options(gxgl_tam_gl PRIVATE -Wl,--wrap=glGenTextures,--wrap=glDeleteTextures,--wrap=glGenFramebuffers,--wrap=glDeleteFramebuffers
                      -Wl,--wrap=glGenRenderbuffers,--wrap=glDeleteRenderbuffers,--wrap=glCreateProgram,--wrap=glDeleteProgram)
  target_link_libraries(gxgl_tam_gl scon4_gx ${SCON4_EGL_LIB} ${SCON4_GLESV2_LIB} m)
  set_target_properties(gxgl_tam_gl PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
  add_test(NAME gxgl_tam_gl COMMAND gxgl_tam_gl)
  add_test(NAME gxgl_tam_gl_mutante COMMAND gxgl_tam_gl mutante)
  set_tests_properties(gxgl_tam_gl gxgl_tam_gl_mutante PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 300
    ENVIRONMENT "LIBGL_ALWAYS_SOFTWARE=1;MESA_SHADER_CACHE_DIR=${CMAKE_CURRENT_BINARY_DIR}/mesa_cache")
endif()
# RKO (08/12/26 16:01) — T9.16a (B): «vita_opciones», las opciones del menú de la Vita (src/vita/vita_opciones.c sobre entreno_opciones.cpp compilado AQUÍ con
# -DEO_IMAGEN: el de scon4_ventana, sin ella, no cambia): por defecto, tamaños del EFB, .ini de ida y vuelta, fuera de rango, fichero roto. Sin GL ni audio.
# entreno_opciones.cpp es C++: el lenguaje se enciende aquí también sin la ventana (no cambia nada de lo que es C)
enable_language(CXX)
add_executable(test_vita_opciones tests/test_vita_opciones.c src/vita/vita_opciones.c src/gfx/entreno_opciones.cpp src/gfx/textos.cpp)
target_include_directories(test_vita_opciones PRIVATE src/gfx src/vita)
target_compile_definitions(test_vita_opciones PRIVATE EO_IMAGEN=1 _POSIX_C_SOURCE=200809L)
set_target_properties(test_vita_opciones PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON C_STANDARD 99 C_STANDARD_REQUIRED ON)
target_compile_options(test_vita_opciones PRIVATE -Wall -Wextra)
target_link_libraries(test_vita_opciones scon4_gx m)
add_test(NAME vita_opciones COMMAND test_vita_opciones ${CMAKE_BINARY_DIR}/prueba_vita_opciones)
# RKO (11/12/26 11:02) — T9.19 (B): «vita_opciones_app», las opciones de la APP de la Vita (con MV_APP, como scon4_app_obj): solo 16:9 y la tabla de resoluciones
add_executable(test_vita_opciones_app tests/test_vita_opciones_app.c src/vita/vita_opciones.c src/gfx/entreno_opciones.cpp src/gfx/textos.cpp)
target_include_directories(test_vita_opciones_app PRIVATE src/gfx src/vita)
target_compile_definitions(test_vita_opciones_app PRIVATE EO_IMAGEN=1 MV_APP=1 _POSIX_C_SOURCE=200809L)
set_target_properties(test_vita_opciones_app PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON C_STANDARD 99 C_STANDARD_REQUIRED ON)
target_compile_options(test_vita_opciones_app PRIVATE -Wall -Wextra)
target_link_libraries(test_vita_opciones_app scon4_gx m)
add_test(NAME vita_opciones_app COMMAND test_vita_opciones_app ${CMAKE_BINARY_DIR}/prueba_vita_opciones_app)
# RKO (10/12/26 08:07) — T9.16b (B): «vita_mandos», los mandos reasignables de la Vita (src/vita/vita_mandos.c sobre mandos.c/gcpad.c del PC, compilados AQUÍ:
# los de scon4_os no cambian): el de serie = mandos_evaluar del PC, el fichero, el asistente con pulsaciones simuladas y la fuente «vivo». El mutante (la tabla
# fija espera A en Círculo) tiene que fallar.
add_executable(test_vita_mandos tests/test_vita_mandos.c src/vita/vita_mandos.c src/input/mandos.c src/input/gcpad.c)
target_include_directories(test_vita_mandos PRIVATE src/input src/vita include)
target_compile_definitions(test_vita_mandos PRIVATE _POSIX_C_SOURCE=200809L)
set_target_properties(test_vita_mandos PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON)
target_compile_options(test_vita_mandos PRIVATE -Wall -Wextra)
add_test(NAME vita_mandos COMMAND test_vita_mandos ${CMAKE_BINARY_DIR}/prueba_vita_mandos)
# RKO (10/12/26 13:43) — T9.16b (orq): el mutante en su propia carpeta; con la misma, ctest -j los corre a la vez y se pisan los .ini (falló en el cierre).
add_test(NAME vita_mandos_mutante COMMAND test_vita_mandos ${CMAKE_BINARY_DIR}/prueba_vita_mandos_mutante mutante)
set_tests_properties(vita_mandos_mutante PROPERTIES WILL_FAIL TRUE)
add_executable(dff_info tests/dff_info.c)
target_link_libraries(dff_info scon4_gx)
# RKO (27/11/26 16:41) — T9.8 (B): gxtrad_flujo, la red del corte de T9.8: el flujo de gxtrad a aurora (y el GXES) por frame y por modo con los .dff
# del juego de build/ (no es ctest: no se versionan; sale 77 sin ellos). Linux (mmap de la RAM en una dirección fija).
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  add_executable(gxtrad_flujo tests/gxtrad_flujo.c)
  target_link_libraries(gxtrad_flujo scon4_gx)
  set_target_properties(gxtrad_flujo PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
endif()
# RKO (27/11/26 22:55) — T9.9a (B): el oráculo independiente de triángulos de gxpaq (solo gxdec.c, sin gxpaq ni gxestado) y su prueba con casos sabidos
add_executable(test_gxpaq_oraculo tests/test_gxpaq_oraculo.c tests/gxpaq_oraculo.c src/gfx/gxdec.c)
target_include_directories(test_gxpaq_oraculo PRIVATE src/gfx tests)
set_target_properties(test_gxpaq_oraculo PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxpaq_oraculo COMMAND test_gxpaq_oraculo)
# RKO (27/11/26 23:07) — T9.9a (B): gxpaq_red, la red de triángulos (gxpaq frente al oráculo, lotes válidos, caché de DL fría/caliente/estrés) sobre las .dff
# de build/ (no es ctest con ellas: sale 77 sin .dff); su parte sin datos del juego (--sintetico: FIFO y DL al azar) sí es ctest
add_executable(gxpaq_red tests/gxpaq_red.c tests/gxpaq_oraculo.c)
target_include_directories(gxpaq_red PRIVATE tests)
target_link_libraries(gxpaq_red scon4_gx)
set_target_properties(gxpaq_red PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxpaq_red_sintetico COMMAND gxpaq_red --sintetico 3000)
# RKO (28/11/26 02:20) — T9.9b (B): la referencia independiente de las texturas (GX → RGBA8 y el modelo del muestreo de la Vita) con respuestas a mano, y
# gxtex_red, la red de texturas (gxtex frente a la referencia, texel a texel, con la caché fría/caliente/estrés/tope) sobre las .dff de build/ (no es ctest
# con ellas: sale 77 sin .dff); su parte sin datos del juego (--sintetico: todos los formatos, tamaños raros, mips y TLUT) sí es ctest
add_executable(test_gxtex_ref tests/test_gxtex_ref.c tests/gxtex_ref.c src/gfx/gxestado.c src/gfx/gxdec.c)
target_include_directories(test_gxtex_ref PRIVATE src/gfx tests)
set_target_properties(test_gxtex_ref PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxtex_ref COMMAND test_gxtex_ref)
add_executable(gxtex_red tests/gxtex_red.c tests/gxtex_ref.c)
target_include_directories(gxtex_red PRIVATE tests)
target_link_libraries(gxtex_red scon4_gx)
set_target_properties(gxtex_red PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME gxtex_red_sintetico COMMAND gxtex_red --sintetico 3)
# RKO (24/10/26 19:11) — T7.10: «dffw», el escritor de .dff (ida y vuelta con el lector, semántica del grabador de Dolphin)
add_executable(test_dffw tests/test_dffw.c)
target_link_libraries(test_dffw scon4_gx)
set_target_properties(test_dffw PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME dffw COMMAND test_dffw ${CMAKE_CURRENT_BINARY_DIR}) # RKO (24/10/26 20:03) — T7.10 (A2): el .dff temporal, en la build

# RKO (05/11/26 14:47) — T7.13 (A): hsdview, el lado del juego (port/src/hsdview: la biblioteca scon4_hsdv en todos los presets, hsdv-volcar
# y sus pruebas; el host con ventana, hsdview, está en src/gfx)
add_subdirectory(src/hsdview)

# RKO (22/10/26 19:18) — T7.2: ventana con aurora (opcional, OFF por defecto; preset linux-gcc-ventana). Con OFF no se
# baja ni se compila nada de aurora y scon4-core y los tests quedan como antes. Ver port/src/gfx y docs/f7/ventana.md.
option(SCON4_VENTANA "Ventana con aurora en scon4-core (baja aurora fijada y Dawn precompilado; C++20)" OFF)
if(SCON4_VENTANA)
  enable_language(CXX)
  add_subdirectory(src/gfx)
endif()

# RKO (15/11/26 08:22) — T8.3 (A): la salida de sonido del host (port/src/audio, port/include/audio/salida.h): cola numerada de fotos del
# DVD-stream, decodificador ADP, lectura de la ISO, render en tiempo virtual, SCON4_AUDIO_WAV y, con SCON4_SDL, el dispositivo de SDL3.
# Solo lee del juego (las variables del DTK, por dolsyms) y solo desde el hilo de la simulación (au_frame).
add_library(scon4_audio STATIC src/audio/salida.c src/audio/render.c src/audio/adp.c src/audio/iso.c)
# RKO (20/11/26 01:22) — T8.16 (C): los efectos de MusyX en la salida (audio/efectos.h): la ARAM del host, el tic (A + B) y la mezcla con la música
target_sources(scon4_audio PRIVATE src/audio/efectos.c src/audio/mx_lista.c src/audio/mx_voz.c)
# RKO (20/11/26 07:07) — T8.17 (A): los auxiliares (audio/mx_aux.h: la reverb HI y el eco en el host)
target_sources(scon4_audio PRIVATE src/audio/mx_aux.c)
# RKO (06/12/26 17:37) — T9.14 (A): el dispositivo propio (audio/salida_disp.h: el remuestreo 48 043 → 48 000 y la deriva; lo usa la Vita)
target_sources(scon4_audio PRIVATE src/audio/salida_disp.c)
target_include_directories(scon4_audio PUBLIC include)
target_link_libraries(scon4_audio PUBLIC scon4_os)
if(SCON4_SDL)
  find_package(SDL3 3.2 CONFIG REQUIRED COMPONENTS SDL3-shared) # los destinos importados de src/input no se ven aquí
  target_compile_definitions(scon4_audio PRIVATE SCON4_AUDIO_SDL=1)
  target_link_libraries(scon4_audio PRIVATE SDL3::SDL3)
endif()
# «audio»: el decodificador (vectores del oráculo de B y pistas de la ISO frente a sus CRC), el render con fotos sintéticas, la cola y el
# WAV repetible, el apagado y SDL3 con el controlador «dummy» (nunca altavoces). Sin ISO, se salta esa parte.
add_executable(test_audio tests/test_audio.c)
target_link_libraries(test_audio scon4_audio scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
if(SCON4_SDL)
  target_compile_definitions(test_audio PRIVATE SCON4_AUDIO_SDL=1)
endif()
add_test(NAME audio COMMAND test_audio ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso ${CMAKE_SOURCE_DIR}/../orig/SG4JDA/SG4JDA.iso)
# RKO (20/11/26 01:25) — T8.16 (A): «mx_lista», la lista de órdenes de la DSP con fotos sintéticas (sin ISO); mx_lista_volcar (herramienta: lee un
# volcado de SCON4_DSP_VOLCAR y lo pasa por mx_lista)
add_executable(test_mx_lista tests/test_mx_lista.c src/audio/mx_lista.c)
target_include_directories(test_mx_lista PRIVATE include ../include)
add_test(NAME mx_lista COMMAND test_mx_lista)
add_executable(mx_lista_volcar tests/mx_lista_volcar.c src/audio/mx_lista.c)
target_include_directories(mx_lista_volcar PRIVATE include ../include)
# RKO (20/11/26 01:29) — T8.16 (B): «mx_voz», la síntesis y la mezcla (ADPCM bit a bit con los vectores de tools/musyx/adpcm_ref.py, PCM,
# la tabla del remuestreo de tools/musyx/tabla_src.py, envolvente, rampas, depop, determinismo); sin ISO. `test_mx_voz --decodifica`
# decodifica las muestras reales que extrae adpcm_ref.py (fuera del repo).
add_executable(test_mx_voz tests/test_mx_voz.c src/audio/mx_voz.c)
target_include_directories(test_mx_voz PRIVATE include ../include tests src/audio)
add_test(NAME mx_voz COMMAND test_mx_voz)
# RKO (20/11/26 07:07) — T8.17 (A): «mx_aux», los auxiliares: la reverb HI y el eco del host bit a bit frente al C de la simulación (reverb_fx.c,
# delay_fx.c sobre la RAM de consola del DOL de la ISO, con UpdateSettings a mitad), el camino de vuelta de mxa_tic (2 tics) y la respuesta
# al impulso
add_executable(test_mx_aux tests/test_mx_aux.c)
target_link_libraries(test_mx_aux scon4_audio -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m pthread)
add_test(NAME mx_aux COMMAND test_mx_aux ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
set_tests_properties(audio PROPERTIES ENVIRONMENT SDL_AUDIO_DRIVER=dummy TIMEOUT 300)
# RKO (20/11/26 01:26) — T8.16 (C): «efectos»: el flujo sin pérdidas de la DSP (orden, ARAM del host = consola en cada foto, hilo consumidor) y la
# colocación, el remuestreo 2 → 3 y la mezcla de los efectos (audio/efectos.h)
add_executable(test_efectos tests/test_efectos.c)
target_link_libraries(test_efectos scon4_audio -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m pthread)
add_test(NAME efectos COMMAND test_efectos ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
# RKO (06/12/26 17:37) — T9.14 (A): «salida_disp»: el remuestreo 48 043 → 48 000, el control de deriva con un reloj simulado y el hilo con el dispositivo
# nulo (sin sonido: solo lleva el reloj)
add_executable(test_salida_disp tests/test_salida_disp.c)
target_link_libraries(test_salida_disp scon4_audio -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m pthread)
add_test(NAME salida_disp COMMAND test_salida_disp)
set_tests_properties(salida_disp PROPERTIES TIMEOUT 120)
# RKO (20/11/26 01:29) — T8.16 (C): «efectos_wav»: con scon4-core de verdad (vscom, 1500 frames), el WAV con los efectos repetible (con SDL dummy y, en
# la build con ventana, con la ventana oculta), los efectos presentes, la ARAM del host = consola y la simulación sin cambios. No con UBSan
# (el juego entero cae por sus accesos desalineados, como entrada_vivo)
if(NOT SCON4_UBSAN)
  add_test(NAME efectos_wav COMMAND ${SCON4_PY} -I ${CMAKE_CURRENT_SOURCE_DIR}/tests/efectos_wav.py $<TARGET_FILE:scon4-core>
           ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso ${CMAKE_SOURCE_DIR}/../tools/pad ${CMAKE_CURRENT_BINARY_DIR}/prueba_efectos_wav $<$<BOOL:${SCON4_VENTANA}>:ventana> $<$<NOT:$<BOOL:${SCON4_SDL}>>:sinsdl>)
  # RKO (24/11/26 13:08) — T8.26 (A): «sinsdl» sin SCON4_SDL (i686): sin el dispositivo de SDL3 la prueba se salta (77)
  set_tests_properties(efectos_wav PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 1200)
endif()
# fin T8.3 (A)

# RKO (15/11/26 08:24) — T8.3 (B): la regla de encendido al arrancar (gos_sonido_arranque, os/sonido.h): solo el entorno, sin juego ni SDL
add_executable(test_sonido tests/test_sonido.c src/os/sonido.c src/os/videos.c) # RKO (23/11/26 22:41) — T8.24 (D): y la regla de los vídeos
target_include_directories(test_sonido PRIVATE include)
add_test(NAME sonido COMMAND test_sonido)
# fin T8.3 (B)

# RKO (26/09/26 20:50) — T5.8: scon4-core (herramienta nativa headless; `boot` = frontera de UNIMPL)
add_executable(scon4-core src/core/scon4_core.c)
target_include_directories(scon4-core PRIVATE ${GEN})
# RKO (27/09/26 11:05) — T5.19: scon4_game entero (--whole-archive): los opcodes de la VM SEQ solo se alcanzan por la
# tabla de consola (lbl_802103A0) → nadie los referencia por nombre y el enlazador se quedaría con el stub débil.
target_link_libraries(scon4-core -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
target_link_options(scon4-core PRIVATE -rdynamic)
# RKO (03/12/26 10:42) — T9.12b-1 (B): SCON4_DIBUJO_COPIA (src/core/dibujo_copia.c; diagnóstico del plan B de H1: el dibujo sobre una copia de la
# RAM de consola). Envoltorios de enlazador solo en scon4-core; sin la variable, __wrap_X llama a __real_X y nada más. fn_80011884 no se guarda
# en la RAM de consola (GFN) y coro_switch_to solo lo llaman gos.c/gos_host.c: --wrap los ve (como el banco de la Vita, que envuelve fn_80011884).
target_sources(scon4-core PRIVATE src/core/dibujo_copia.c)
# RKO (12/12/26 12:40) — T10.10: plat_relanzar (port/include/plat/relanzar.h): execv en POSIX; en Windows, src/win32/relanzar_win32.c (sesión de
# Windows) y, hasta que esté, src/core/relanzar_ninguno.c (-1, ENOSYS)
if(NOT WIN32)
  target_sources(scon4-core PRIVATE src/core/relanzar_posix.c)
elseif(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/src/win32/relanzar_win32.c)
  target_sources(scon4-core PRIVATE src/win32/relanzar_win32.c)
else()
  target_sources(scon4-core PRIVATE src/core/relanzar_ninguno.c)
endif()
target_link_options(scon4-core PRIVATE -Wl,--wrap=fn_80011884 -Wl,--wrap=coro_switch_to)
# RKO (03/12/26 10:49) — T9.12b-1 (B): + fn_80011804 (la vuelta de SCON4_DIBUJO_COPIA=diferir) y las dos piezas del tic de MusyX que el juego no ve
# (SCON4_TIC_DIAG): salCtrlDsp (hw_dolphin.c) y salHandleAuxProcessing (hw_dspctrl.c), que llama hardware.c (otra unidad); ninguna se guarda con GFN.
target_link_options(scon4-core PRIVATE -Wl,--wrap=fn_80011804 -Wl,--wrap=salCtrlDsp -Wl,--wrap=salHandleAuxProcessing)
# RKO (03/12/26 10:56) — T9.12b-1 (B): + las llamadas del juego (code_800cf300.c, por nombre; ninguna con GFN) que cambian los auxiliares: SCON4_TIC_DIAG=aux_diferido junta antes
target_link_options(scon4-core PRIVATE -Wl,--wrap=sndSetAuxProcessingCallbacks -Wl,--wrap=sndAuxCallbackPrepareReverbHI -Wl,--wrap=sndAuxCallbackPrepareDelay
  -Wl,--wrap=sndAuxCallbackUpdateSettingsReverbHI)
# RKO (16/11/26 15:37) — T8.5 (orq, hallazgo de B): el CARD/EXI del port entero en scon4-core. Sin esto, lo que el C del juego no nombra (lo que
# solo llama el asm, p. ej. en el híbrido, o por GFNCALL) se quedaba en el stub débil de scon4_gen. Con la tarjeta apagada no se llama.
set(SCON4_CARD_EXI CARDCheckAsync CARDCheckExAsync CARDClose CARDCreateAsync CARDDeleteAsync CARDFormatAsync CARDFreeBlocks CARDGetFastMode CARDGetResultCode CARDGetSectorSize CARDGetSerialNo CARDGetSize CARDGetStatus CARDGetWorkArea CARDGetXferredBytes CARDInit CARDMountAsync CARDOpen CARDProbe CARDReadAsync CARDSetStatusAsync CARDUnmount CARDWriteAsync EXIAttach EXIDeselect EXIDetach EXIDma EXIGetID EXIGetState EXIImm EXIImmEx EXILock EXIProbe EXISelect EXISetExiCallback EXISync EXIUnlock)
foreach(s IN LISTS SCON4_CARD_EXI)
  target_link_options(scon4-core PRIVATE -Wl,--undefined=${s})
endforeach()
# RKO (19/11/26 11:30) — T8.13 (orq): lo mismo para el C de MusyX que solo llama el asm (hoy snd3d, sin C hasta T8.14): sin esto snd_math.o no se
# extrae de scon4_os y salApplyMatrix/salNormalizeVector se quedan en el stub débil (portcov las daba sin C). Comprobado con nm: no hay más.
set(SCON4_MUSYX_SOLO_ASM salApplyMatrix salNormalizeVector)
foreach(s IN LISTS SCON4_MUSYX_SOLO_ASM)
  target_link_options(scon4-core PRIVATE -Wl,--undefined=${s})
endforeach()
# RKO (23/11/26 06:47) — T8.20 (C): lo mismo para el decodificador HVQM4: hasta el reproductor (T8.22) solo lo llama el asm, así que sin esto
# los .o de src/hvqm4/ no se extraen de scon4_os y las 21 de T8.20 se quedan en el stub débil (portcov)
# RKO (23/11/26 07:40) — T8.20 (R): hoy ya las arrastra src/core/video_herr.c (`scon4-core video comprobar` llama a la API, y HVQM4DecodeIpic a las
# demás), pero la lista lo asegura aunque esa orden cambie. Nombre por contenido, no por tramo (como SCON4_CARD_EXI): T8.21 añade aquí lo P/B.
set(SCON4_HVQM4_SOLO_ASM _readTree getByte getBit readTree Ipic_BasisNumDec IpicDcvDec MakeNest MakeNestMinMax WeightImBlock IntraAotBlock
    GetAotSum GetAotBasis GetAot1 IpicBlockDec IpicLineDec IpicPlaneDec HVQM4InitDecoder HVQM4InitSeqObj HVQM4BuffSize HVQM4SetBuffer HVQM4DecodeIpic
    # RKO (23/11/26 10:22) — T8.21 (C): las 15 de P/B
    guest__MotionComp_00 guest__MotionComp_10 guest__MotionComp_01 guest__MotionComp_11 decode_PB_cc spread_PB_descMap PrediAotBlock GetMCAotSum GetMCAotBasis
    GetMCAot1 MCBlockDecMCNest MCBlockDecDCNest BpicPlaneDec HVQM4DecodePpic HVQM4DecodeBpic)
# RKO (23/11/26 10:26) — T8.21 (E): las 9 del audio (decsnd.c)
list(APPEND SCON4_HVQM4_SOLO_ASM HVQM4DecSoundCreate HVQM4DecSoundClose HVQM4DecSoundDecode HVQM4DecSoundMaxDecodeSize HVQM4DecodeAdpcmCh1
    HVQM4DecodeAdpcmCh2 HVQM4DecodePcm16Ch1 HVQM4DecodePcm16Ch2 HVQM4DecodeAdp8xCh2)
foreach(s IN LISTS SCON4_HVQM4_SOLO_ASM)
  target_link_options(scon4-core PRIVATE -Wl,--undefined=${s})
endforeach()
# RKO (23/10/26 21:11) — T7.8: SCON4_GXFIFO_GXDEC=1 (src/core/gxdiag.c): gxdec (scon4_gx) sobre la FIFO de cada frame con la
# RAM de consola, para diagnosticar lo que escriben el juego y os/gx (docs/manual.html, variables de entorno)
target_sources(scon4-core PRIVATE src/core/gxdiag.c)
target_sources(scon4-core PRIVATE src/core/gxdff.c) # RKO (24/10/26 19:11) — T7.10: SCON4_GXFIFO_DFF (volcado .dff)
target_sources(scon4-core PRIVATE src/core/fpk_dump.c) # RKO (13/11/26 22:18) — T7.24b (A): `scon4-core fpk` (listar y extraer los .fpk)
target_sources(scon4-core PRIVATE src/core/reinicio.c) # RKO (17/11/26 14:45) — T8.7 (C): el reinicio en caliente (OSResetSystem → vuelta al arranque)
target_sources(scon4-core PRIVATE src/core/tarjeta_herr.c) # RKO (17/11/26 14:51) — T8.7 (B): `scon4-core tarjeta …` (las partidas)
# RKO (17/11/26 14:51) — T8.7 (B): «tarjeta_herr»: `scon4-core tarjeta` frente a tools/tarjeta.py byte a byte (.gci ↔ .raw, crear-ref, listar; y
# convertir con las dos ISO, frente a lo que escribe el juego de destino). Sin las ISO, solo la parte sin ISO.
add_test(NAME tarjeta_herr COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/../tools/test_tarjeta.py --core $<TARGET_FILE:scon4-core> $<TARGET_FILE:test_tarjeta>
         ${CMAKE_CURRENT_BINARY_DIR}/prueba_tarjeta_herr)
set_tests_properties(tarjeta_herr PROPERTIES TIMEOUT 600)
# RKO (13/11/26 22:28) — T7.24b (A): «fpk_dump»: `scon4-core fpk` frente a los hashes de tools/fpk_ref.py en una muestra de .fpk de G4NJDA
# (y de SG4JDA si está), --extraer, los errores y una ISO sintética con .fpk dañados (tests/fpk_dump.py). Sin la ISO, SALTA (77).
add_test(NAME fpk_dump COMMAND ${SCON4_PY} ${CMAKE_CURRENT_SOURCE_DIR}/tests/fpk_dump.py $<TARGET_FILE:scon4-core>
         ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso ${CMAKE_SOURCE_DIR}/../orig/SG4JDA/SG4JDA.iso ${CMAKE_CURRENT_BINARY_DIR}/prueba_fpk_dump)
set_tests_properties(fpk_dump PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 900)
# RKO (23/11/26 06:53) — T8.20 (D): `scon4-core video comprobar` (los fotogramas I con el C del decodificador HVQM4 frente a build/hvqm4_ref) y
# la prueba «video_comprobar»: el I de en medio de cada .h4m (--uno). Sin la ISO o sin la referencia (no se versiona), SALTA (77).
target_sources(scon4-core PRIVATE src/core/video_herr.c)
add_test(NAME video_comprobar COMMAND scon4-core video comprobar ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso --uno
         --ref ${CMAKE_SOURCE_DIR}/../build/hvqm4_ref/fotogramas.tsv)
set_tests_properties(video_comprobar PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 300)
# RKO (23/11/26 10:29) — T8.21 (E): `scon4-core video audio` (todas las tramas de audio con el C de decsnd.c frente a build/hvqm4_ref/audio.tsv
# y sus WAV); el despacho «audio» está en video_herr.c (D). La prueba, con las 5580 tramas (≈ 0,5 s); sin la ISO o la referencia, SALTA (77).
target_sources(scon4-core PRIVATE src/core/video_audio.c)
# RKO (23/11/26 10:33) — T8.21 (E): la prueba «video_audio»
add_test(NAME video_audio COMMAND scon4-core video audio ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso
         --ref ${CMAKE_SOURCE_DIR}/../build/hvqm4_ref/audio.tsv)
set_tests_properties(video_audio PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 300)
# RKO (23/11/26 14:01) — T8.22 (D): `scon4-core video reproductor` (el reproductor del juego en C del port, de extremo a extremo: fotogramas mostrados,
# tramas de la cola de PCM y calendario de VI frente a build/hvqm4_ref y Dolphin) y la prueba «video_reproductor» (--uno: 30 fotogramas de Tomy).
target_sources(scon4-core PRIVATE src/core/video_repro.c)
add_test(NAME video_reproductor COMMAND scon4-core video reproductor ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso --uno
         --ref ${CMAKE_SOURCE_DIR}/../build/hvqm4_ref/fotogramas.tsv --audio ${CMAKE_SOURCE_DIR}/../build/hvqm4_ref/audio.tsv)
set_tests_properties(video_reproductor PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 300)
target_link_libraries(scon4-core scon4_gx)
target_link_libraries(scon4-core scon4_audio) # RKO (15/11/26 08:22) — T8.3 (A): la salida de sonido del host
# RKO (22/10/26 20:27) — T7.3: con SDL3, la fuente «vivo» (--mando, SCON4_PAD_LIVE=1) y `scon4-core mando …` (el asistente)
if(SCON4_SDL)
  target_compile_definitions(scon4-core PRIVATE SCON4_SDL=1)
  target_link_libraries(scon4-core scon4_entrada_sdl)
  # RKO (24/10/26 20:59) — T7.11: el visor 2D en directo (src/visor; SDL_Renderer), solo con SDL3
  add_library(scon4_visor STATIC src/visor/visor2d.c)
  target_include_directories(scon4_visor PUBLIC src/visor)
  target_link_libraries(scon4_visor PUBLIC scon4_entrada_sdl)
  target_link_libraries(scon4-core scon4_visor)
  add_executable(test_visor2d tests/test_visor2d.c)
  target_link_libraries(test_visor2d scon4_visor)
  add_test(NAME visor2d COMMAND test_visor2d ${CMAKE_CURRENT_BINARY_DIR}/prueba_visor2d)
  # RKO (24/10/26 21:27) — T7.11 (V2): con la ventana del visor en Wayland, SDL presenta la superficie del renderizador por
  # software con EGL y carga Mesa: libgallium, libLLVM (que importa srand) y libSPIRV-Tools (visto en /proc/PID/maps). Con
  # -rdynamic, el srand del juego (escribe la semilla en la RAM de consola) interceptaría el de libLLVM: el mismo mapa que la
  # build con ventana lo deja local (src/gfx/scon4-core-ventana.map, docs/f7/ventana.md §6). Ningún otro nombre choca.
  if(NOT SCON4_VENTANA)
    target_link_options(scon4-core PRIVATE "LINKER:--version-script=${CMAKE_CURRENT_SOURCE_DIR}/src/gfx/scon4-core-ventana.map")
    set_property(TARGET scon4-core APPEND PROPERTY LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/gfx/scon4-core-ventana.map)
  endif()
  set(_iso_g4 ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso)
  # RKO (22/10/26 21:10) — T7.3 (rev-entrada): no con UBSan. entrada_vivo es el único test que arranca el juego entero, y
  # con -fsanitize=undefined el juego cae hacia el frame 180 de vscom, con mando o sin él, por accesos desalineados de su
  # propio código (code_8007a850.c:6443, gu16 en 0x802AFC93; seq_main.c:486) que no son del mando: con este test,
  # `ctest --preset linux-gcc-ubsan` fallaba (49/50; los otros 49 pasan).
  if(EXISTS ${_iso_g4} AND NOT SCON4_UBSAN)
    add_test(NAME entrada_vivo COMMAND ${SCON4_PY} ${CMAKE_CURRENT_SOURCE_DIR}/tests/entrada_vivo.py $<TARGET_FILE:scon4-core>
             ${_iso_g4} ${CMAKE_SOURCE_DIR}/../tools/pad ${CMAKE_CURRENT_BINARY_DIR}/prueba_entrada_vivo)
  endif()
endif()
# RKO (22/10/26 19:18) — T7.2: con ventana, `--ventana` o SCON4_VENTANA=1 la abren; el retrace llega a la ventana por el
# envoltorio de VISetPostRetraceCallback (port/src/gfx/ventana.c), sin tocar vi.c.
# RKO (05/11/26 17:48) — T7.14 (B): ya no: la ventana es un diagnóstico de gxfifo (la copia al XFB) que llama al host con
# gos_host_call; fuera el --wrap. El bucle real y sus variables, en la cabecera de src/gfx/ventana.c.
if(SCON4_VENTANA)
  target_compile_definitions(scon4-core PRIVATE SCON4_VENTANA=1)
  target_link_libraries(scon4-core scon4_ventana)
  # Que -rdynamic no exporte lo de aurora/Dawn (SPIRV-Tools de Dawn interceptaría al libSPIRV-Tools.so de RADV) ni el
  # srand del juego (libLLVM lo importa): ver src/gfx/scon4-core-ventana.map y docs/f7/ventana.md.
  target_link_options(scon4-core PRIVATE
    "LINKER:--exclude-libs,libwebgpu_dawn.a:libaurora_core.a:libaurora_gx_core.a:libimgui.a:libimgui_backends.a:libxxhash.a:libTracyClient.a:libscon4_ventana.a"
    "LINKER:--version-script=${CMAKE_CURRENT_SOURCE_DIR}/src/gfx/scon4-core-ventana.map")
  set_property(TARGET scon4-core APPEND PROPERTY LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/gfx/scon4-core-ventana.map)
endif()
# RKO (05/11/26 21:56) — T7.15 (A): la tabla de mando anclada (port/src/input/anclada.c; tools/pad/ANCLAS.md). «anclada» (C): lectura y
# reproducción con estados del juego sintéticos; «padgen_anclada» (Python): padgen.py --anclada/--anclada-bin frente a la
# tabla por frames en los .pad de tools/pad, la muestra (texto y bytes) y los errores, y el C con tablas de padgen (las mismas
# filas que la tabla por frames; y, con guiones anclados y estados al azar, lo mismo que el simulador de la forma binaria).
add_executable(test_anclada tests/test_anclada.c)
target_link_libraries(test_anclada scon4_os)
add_test(NAME anclada COMMAND test_anclada)
add_test(NAME padgen_anclada COMMAND ${SCON4_PY} ${CMAKE_SOURCE_DIR}/../tools/pad/test_padgen.py $<TARGET_FILE:test_anclada>
         ${CMAKE_CURRENT_BINARY_DIR}/prueba_padgen)
# fin T7.15 (A)
# RKO (05/11/26 22:19) — T7.15 (B): el stub @pad_replay anclado del T-DOL (tools/hookpatch.py) ejecutado en un intérprete PowerPC mínimo
# frente al modelo de la semántica de tools/pad/ANCLAS.md, con tablas de padgen.py --anclada-bin y estados al azar (sin Dolphin).
add_test(NAME tdol_pad_anclado COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/../tools/tdol/test_pad_anclado.py 100
         ${CMAKE_CURRENT_BINARY_DIR}/prueba_tdol_anclado)
# fin T7.15 (B)
# RKO (12/11/26 22:31) — T7.22 (R): el L2 de combate, sin Dolphin y sin datos del juego en el repo. «tdol_fd»: el stub @fd del T-DOL
# (tools/hookpatch.py, tools/tdol/fd.hooks) ejecutado en el intérprete PowerPC de tools/tdol/test_fd.py sobre RAMs al azar (con los casos
# límite de vd_ok) frente al visor_data.c/framedata.c REALES de esta build (test_fd_ref), byte a byte tras tools/tdol/fd_tdol.py, y que el
# stub solo escribe en su pila y en la sección; necesita orig/G4NJDA/sys/main.dol (≈ 3 s). «l2_combate_py»: el comparador
# tools/verify/l2_combate.py con volcados sintéticos (< 1 s). «l2_pad»: los guiones anclados de tools/pad/l2/ frente a sus plantillas
# fd_*.pad (mismo mando frame a frame desde el ancla; los versionados = los que da l2_pad.py hoy; unos segundos). Carpetas en prueba_*/.
add_executable(test_fd_ref ${CMAKE_SOURCE_DIR}/../tools/tdol/test_fd_ref.c)
target_link_libraries(test_fd_ref scon4_os)
add_test(NAME tdol_fd COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/../tools/tdol/test_fd.py 300 ${CMAKE_CURRENT_BINARY_DIR}/prueba_tdol_fd
         $<TARGET_FILE:test_fd_ref>)
add_test(NAME l2_combate_py COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/../tools/verify/test_l2_combate.py)
set_tests_properties(l2_combate_py PROPERTIES ENVIRONMENT SCON4_TEST_L2_DIR=${CMAKE_CURRENT_BINARY_DIR}/prueba_l2_combate)
add_test(NAME l2_pad COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/../tools/pad/l2/test_l2_pad.py)
set_tests_properties(l2_pad PROPERTIES ENVIRONMENT SCON4_TEST_L2_PAD_DIR=${CMAKE_CURRENT_BINARY_DIR}/prueba_l2_pad)
# RKO (10/12/26 16:24) — T9.18a (C): el fallo de Kankurou B>B>B>B (build/bugs/kankuro_bbbb): juego de verdad SIN VENTANA (SG4JDA, ≈ 15 s) con el guion
# anclado tools/pad/kankuro_bbbb_sg4.pad: el j.B encadenado tras 5B>5B>5B salta, aterriza y vuelve al reposo, como Dolphin (fn_80017B20, chr_act.c)
add_test(NAME kankuro_bbbb COMMAND ${SCON4_PY} -I ${CMAKE_CURRENT_SOURCE_DIR}/tests/kankuro_bbbb.py $<TARGET_FILE:scon4-core>
         ${CMAKE_SOURCE_DIR}/../orig/SG4JDA/SG4JDA.iso ${CMAKE_SOURCE_DIR}/../tools/pad ${CMAKE_CURRENT_BINARY_DIR}/prueba_kankuro_bbbb)
set_tests_properties(kankuro_bbbb PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 900)
# fin T7.22 (R)
# RKO (06/11/26 21:17) — T7.18 (C): la puerta de imagen (ADR 006; docs/f7/verificacion.md §2.4-§2.6): tools/verify/puerta.sh captura el
# port (este scon4-core, ventana OCULTA, escala 1) en los estados de tools/verify/estados.tsv y los juzga con tools/verify/puerta.py
# frente a las referencias de Dolphin y a las golden propias del port (build/ref/imagen/, fuera de git; las hace
# tools/verify/referencias.sh). Etiqueta «imagen». Arranca el juego entero once veces (unos minutos): en el ctest por defecto SALTA
# (77) salvo con SCON4_PRUEBA_IMAGEN=1 en el entorno — «SCON4_PRUEBA_IMAGEN=1 ctest -L imagen --output-on-failure» — y salta
# también sin la ISO o sin referencias. SCON4_PRUEBA_IMAGEN_J = guiones a la vez (por defecto 3). Cada pasada, en prueba_imagen/.
if(SCON4_VENTANA)
  add_test(NAME imagen COMMAND bash -c "[ \"\${SCON4_PRUEBA_IMAGEN:-0}\" = 1 ] || { echo 'imagen: SALTA (77): SCON4_PRUEBA_IMAGEN=1 para pasarla (tarda minutos)'; exit 77; }; BIN='$<TARGET_FILE:scon4-core>' SAL='${CMAKE_CURRENT_BINARY_DIR}/prueba_imagen/'\$(date +%Y%m%d-%H%M%S) exec '${CMAKE_SOURCE_DIR}/../tools/verify/puerta.sh' -j \${SCON4_PRUEBA_IMAGEN_J:-3}")
  set_tests_properties(imagen PROPERTIES LABELS imagen SKIP_RETURN_CODE 77 RUN_SERIAL TRUE TIMEOUT 3600)
endif()
# RKO (11/11/26 20:10) — T7.21a (B): «interfaz»: la capa de interfaz de la ventana del juego (src/gfx/sobre.h; tests/interfaz.py) en el juego de
# verdad, con un mando virtual y la ventana OCULTA: SCON4_PAD_LOG y las capturas canónicas iguales con y sin la interfaz, con
# pausas y avances de frame; la copia que presenta la pausa = la captura; las composiciones _sobre.png con la tarjeta del mando.
# Arranca el juego dos veces (≈ 1 min) y necesita la ISO y Vulkan: como «imagen», en el ctest por defecto SALTA (77) salvo con
# SCON4_PRUEBA_INTERFAZ=1 — «SCON4_PRUEBA_INTERFAZ=1 ctest -R interfaz --output-on-failure» —. Carpeta: prueba_interfaz/.
if(SCON4_VENTANA AND SCON4_SDL)
  add_test(NAME interfaz COMMAND bash -c "[ \"\${SCON4_PRUEBA_INTERFAZ:-0}\" = 1 ] || { echo 'interfaz: SALTA (77): SCON4_PRUEBA_INTERFAZ=1 para pasarla (≈ 1 min; ISO y Vulkan)'; exit 77; }; [ -f '${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso' ] || { echo 'interfaz: SALTA (77): falta la ISO'; exit 77; }; exec python3 '${CMAKE_CURRENT_SOURCE_DIR}/tests/interfaz.py' '$<TARGET_FILE:scon4-core>' '${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso' '${CMAKE_SOURCE_DIR}/../tools/pad' '${CMAKE_CURRENT_BINARY_DIR}/prueba_interfaz'")
  set_tests_properties(interfaz PROPERTIES LABELS interfaz SKIP_RETURN_CODE 77 RUN_SERIAL TRUE TIMEOUT 1800)
  # RKO (12/11/26 19:04) — T7.21b (B): «asistente_juego»: el asistente de asignar botones en pantalla en el juego de verdad (tests/asistente_juego.py), con la
  # misma puerta que «interfaz» (≈ 5 min; ISO y Vulkan): un mando virtual asignado en la pausa y descartado (todo igual que sin él), guardado
  # (el mandos.ini = el de scon4-mando; el juego recibe el perfil nuevo desde ese frame) y la grabación reproducida (igual).
  add_test(NAME asistente_juego COMMAND bash -c "[ \"\${SCON4_PRUEBA_INTERFAZ:-0}\" = 1 ] || { echo 'asistente_juego: SALTA (77): SCON4_PRUEBA_INTERFAZ=1 para pasarla (≈ 5 min; ISO y Vulkan)'; exit 77; }; [ -f '${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso' ] || { echo 'asistente_juego: SALTA (77): falta la ISO'; exit 77; }; exec python3 '${CMAKE_CURRENT_SOURCE_DIR}/tests/asistente_juego.py' '$<TARGET_FILE:scon4-core>' '${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso' '${CMAKE_SOURCE_DIR}/../tools/pad' '${CMAKE_CURRENT_BINARY_DIR}/prueba_asistente_juego' '$<TARGET_FILE:scon4-mando>'")
  set_tests_properties(asistente_juego PROPERTIES LABELS interfaz SKIP_RETURN_CODE 77 RUN_SERIAL TRUE TIMEOUT 1800)
  # RKO (20/11/26 07:03) — T8.17 (C): «salir_menu»: «Salir del port» del menú F10 en el juego de verdad (tests/salir_menu.py), con un mando virtual, la
  # ventana OCULTA con aurora nulo (sin Vulkan: va en el ctest por defecto; ≈ 30 s), el sonido con WAV (SDL dummy) y una tarjeta de prueba en la
  # carpeta de la build: sale con 0 desde la pausa, guarda entreno.ini, corren los atexit (WAV cerrado, tarjeta, informes) y el juego no ve el menú.
  add_test(NAME salir_menu COMMAND ${SCON4_PY} -I ${CMAKE_CURRENT_SOURCE_DIR}/tests/salir_menu.py $<TARGET_FILE:scon4-core>
           ${CMAKE_SOURCE_DIR}/../orig/G4NJDA/G4NJDA.iso ${CMAKE_SOURCE_DIR}/../tools/pad ${CMAKE_CURRENT_BINARY_DIR}/prueba_salir_menu)
  set_tests_properties(salir_menu PROPERTIES LABELS interfaz SKIP_RETURN_CODE 77 TIMEOUT 900 ENVIRONMENT SDL_AUDIO_DRIVER=dummy)
endif()
# RKO (06/11/26 21:45) — T7.18 (C, a propuesta de B): las pruebas de puerta.py con imágenes sintéticas (sin datos del juego, ≈ 3 s), en todos
# los presets y en el ctest por defecto
add_test(NAME puerta_py COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/../tools/verify/test_puerta.py)
set_tests_properties(puerta_py PROPERTIES ENVIRONMENT SCON4_TEST_PUERTA_DIR=${CMAKE_CURRENT_BINARY_DIR}/prueba_puerta)
# y que el manifiesto se lea: columnas, ids únicos, guiones de tools/pad/ssim que existen, excluir/umbral bien escritos (sin datos del juego)
add_test(NAME estados_manifiesto COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/../tools/verify/estados.py comprueba)
# fin T7.18 (C)
# RKO (23/11/26 21:50) — T8.24 (A): la columna del vídeo frente a Dolphin, sin datos del juego: el gancho del T-DOL (tools/tdol/video_hash.py) en
# el intérprete PowerPC de su prueba frente al FNV-1a 64 de pad.c (≈ 5 s), y el comparador evento a evento (tools/verify/video_columna.py, < 1 s)
add_test(NAME tdol_video_hash COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/../tools/tdol/test_video_hash.py)
add_test(NAME video_columna_py COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/../tools/verify/test_video_columna.py)
set_tests_properties(video_columna_py PROPERTIES ENVIRONMENT SCON4_TEST_VC_DIR=${CMAKE_CURRENT_BINARY_DIR}/prueba_video_columna)
# RKO (07/11/26 08:12) — T7.19 (A): el lockstep L1 con imagen (tools/verify/lockstep.sh; docs/f7/verificacion.md §4.1). lockstep_py = las
# pruebas de su comparación (tools/verify/lockstep.py) con registros sintéticos (sin datos del juego, < 1 s), en todos los presets.
# lockstep (etiqueta «lockstep», opcional como «imagen»: SCON4_PRUEBA_LOCKSTEP=1; con la ISO, la referencia de T5.80 y este scon4-core):
# un puñado de escenarios (SCON4_PRUEBA_LOCKSTEP_ESC, por defecto 3 cortos de los dos juegos) en sin0 y sin (y nulo y ven con
# SCON4_VENTANA); la pasada entera de 75 es la de tools/verify/lockstep.sh a mano. Cada pasada, en prueba_lockstep/.
add_test(NAME lockstep_py COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/../tools/verify/test_lockstep.py)
set_tests_properties(lockstep_py PROPERTIES ENVIRONMENT SCON4_TEST_LOCKSTEP_DIR=${CMAKE_CURRENT_BINARY_DIR}/prueba_lockstep_py)
if(SCON4_VENTANA)
  set(_ls_bin "BIN_VEN='$<TARGET_FILE:scon4-core>'")
  set(_ls_vars "sin0,sin,nulo,ven")
else()
  set(_ls_bin "")
  set(_ls_vars "sin0,sin")
endif()
# RKO (11/12/26 19:53) — T10.3 (F10): en Windows, el mismo lockstep con tools/verify/lockstep_win.py (lockstep.sh pide aislar.sh, setarch y flock)
if(WIN32)
  add_test(NAME lockstep COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/../tools/verify/lockstep_win.py --bin $<TARGET_FILE:scon4-core> --variantes sin0,sin
    --ctest ${CMAKE_CURRENT_BINARY_DIR}/prueba_lockstep)
else()
add_test(NAME lockstep COMMAND bash -c "[ \"\${SCON4_PRUEBA_LOCKSTEP:-0}\" = 1 ] || { echo 'lockstep: SALTA (77): SCON4_PRUEBA_LOCKSTEP=1 para pasarla (≈ 1-2 min)'; exit 77; }; BIN_SIN='$<TARGET_FILE:scon4-core>' ${_ls_bin} SAL='${CMAKE_CURRENT_BINARY_DIR}/prueba_lockstep/'\$(date +%Y%m%d-%H%M%S) exec '${CMAKE_SOURCE_DIR}/../tools/verify/lockstep.sh' -j 3 --variantes ${_ls_vars} \${SCON4_PRUEBA_LOCKSTEP_ESC:-chr_vs_kak_nej fd_golpe_sg4 vscom}")
endif()
set_tests_properties(lockstep PROPERTIES LABELS lockstep SKIP_RETURN_CODE 77 RUN_SERIAL TRUE TIMEOUT 3600)
# fin T7.19 (A)
# RKO (07/11/26 08:12) — T7.19 (C): el estado del host (imagen.md §3.6, verificacion.md §4.3; ADR 005: nada del estado del juego
# escondido en el host). «estado_host_py»: tools/estado_host.py con C sintético compilado aquí (sin datos del juego). «estado_host»: las
# variables estáticas de los objetos de ESTA build que acaban en scon4-core frente a tools/estado_host.tsv; falla si aparece una sin
# clasificar (juego, presentacion o herramienta): «tools/estado_host.py actualiza --build <build>» añade su fila con clase «?» y hay que
# clasificarla a mano. Las filas que esta build no tiene (otros presets: Debug, SDL, ventana) son notas, no fallos.
add_test(NAME estado_host_py COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/../tools/estado_host.py prueba --dir ${CMAKE_CURRENT_BINARY_DIR}/prueba_estado_host)
add_test(NAME estado_host COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/../tools/estado_host.py comprueba --build ${CMAKE_BINARY_DIR})
# fin T7.19 (C)
# RKO (07/11/26 12:33) — T7.12b (C): la PS Vita (port/src/vita: plataforma, compat y el banco de medida scon4-banco; preset vita). En Linux solo
# añade scon4-banco fuera de «all» (--target scon4-banco): nada cambia en los demás presets.
add_subdirectory(src/vita)
# RKO (11/12/26 18:39) — T10.1 (F10, ADR 009): Windows 10 x64 con MinGW (port/src/win32: plat_win32.c y las opciones de enlace). Fuera de WIN32 no añade nada.
# RKO (11/12/26 22:52) — T10.7 (F10, red local por retardo; ADR 009): scon4_red, el transporte UDP (port/include/red/red_udp.h). En POSIX,
# src/red/red_udp_posix.c; en Windows, src/win32/red_udp_win32.c con ws2_32 (lo escribe la sesión de Windows; hasta entonces, sin scon4_red en
# WIN32). El protocolo y el enganche en PADRead se le añadirán aquí (src/red/). test_red_udp: el mismo contrato en los dos sistemas.
if(NOT WIN32)
  add_library(scon4_red STATIC src/red/red_udp_posix.c src/red/red.c)
elseif(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/src/win32/red_udp_win32.c)
  add_library(scon4_red STATIC src/win32/red_udp_win32.c src/red/red.c)
  target_link_libraries(scon4_red PUBLIC ws2_32)
endif()
if(TARGET scon4_red)
  target_include_directories(scon4_red PUBLIC include)
  add_executable(test_red_udp tests/test_red_udp.c)
  target_link_libraries(test_red_udp scon4_red)
  add_test(NAME red_udp COMMAND test_red_udp)
  set_tests_properties(red_udp PROPERTIES TIMEOUT 30)
  # RKO (12/12/26 18:17) — T10.11b: buscar partidas en la LAN (red.h: red_buscar_*), con la partida en un hilo
  find_package(Threads REQUIRED)
  add_executable(test_red_buscar tests/test_red_buscar.c)
  target_link_libraries(test_red_buscar scon4_red Threads::Threads)
  add_test(NAME red_buscar COMMAND test_red_buscar)
  set_tests_properties(red_buscar PROPERTIES TIMEOUT 60)
  # RKO (12/12/26 06:17) — T10.7: la red en scon4-core (--red-crear / --red-unirse; entrada.h, entrada_registrar_red)
  target_link_libraries(scon4-core scon4_red)
  target_compile_definitions(scon4-core PRIVATE SCON4_RED)
  # RKO (12/12/26 12:52) — T10.10: la partida en red desde el menú F10 (src/core/red_menu.c: relanzar, la espera y el aviso; solo con la ventana)
  if(SCON4_VENTANA)
    target_sources(scon4-core PRIVATE src/core/red_menu.c)
  endif()
  # RKO (12/12/26 07:56) — T10.8: la huella del código (port/cmake/huella_codigo.cmake): al configurar, para que exista, y en cada compilación
  # (solo reescribe huella_codigo.c si cambia). Sin git, «desconocido». En Windows, GIT_EXECUTABLE en el preset si git no está en el PATH.
  find_package(Git QUIET)
  set(SCON4_HUELLA_C ${CMAKE_BINARY_DIR}/huella_codigo.c)
  set(SCON4_HUELLA_ORDEN ${CMAKE_COMMAND} -DGIT=${GIT_EXECUTABLE} -DRAIZ=${CMAKE_SOURCE_DIR}/.. -DSAL=${SCON4_HUELLA_C}
      -P ${CMAKE_SOURCE_DIR}/cmake/huella_codigo.cmake)
  execute_process(COMMAND ${SCON4_HUELLA_ORDEN})
  add_custom_target(scon4_huella_codigo COMMAND ${SCON4_HUELLA_ORDEN} BYPRODUCTS ${SCON4_HUELLA_C} VERBATIM)
  target_sources(scon4-core PRIVATE ${SCON4_HUELLA_C})
  add_dependencies(scon4-core scon4_huella_codigo)
endif()
add_subdirectory(src/win32)
