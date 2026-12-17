# RKO (07/11/26 12:32) — T7.12b (C): la PS Vita (ADR 005; ADR 006, T7.12b): plataforma (plataforma.{h,c}: env.txt, rutas ux0:data/scon4/,
# reloj, relanzado), cabeceras que le faltan a VitaSDK (compat/: dladdr, execinfo) y el banco de medida (banco.c, scon4-banco).
# - Preset vita (toolchain de VitaSDK, SCON4_GMEM_BASE=ON): «cmake --build … --target scon4-banco.vpk-vpk» (o el build preset) da src/vita/scon4-banco.vpk (TITLEID
#   SCON4_BANCO_TITLEID, nombre «SCON4 banco …»). Solo ese objetivo (no «all»): las pruebas de Linux (test_*, scon4-core) ni se compilan.
# - En Linux: scon4-banco (EXCLUDE_FROM_ALL, «--target scon4-banco») = el mismo banco con stdout en vez de debugScreen, para
#   probarlo en el PC (mejor con base variable: preset linux-gcc-base o linux-gcc-i686).
# debugScreen (texto en el framebuffer) es el de los ejemplos de VitaSDK, compilado desde $VITASDK sin copiarlo al repo
# (vitasdk/samples: CC0 1.0; su fuente debugScreenFont.c, de PSPSDK: BSD).
add_library(scon4_vita_plat STATIC EXCLUDE_FROM_ALL plataforma.c prueba_coro.c prueba_fp.c) # fuera de «all»: la arrastra scon4-banco
target_include_directories(scon4_vita_plat PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(scon4_vita_plat PUBLIC scon4_guest) # prueba_coro.c: coro.h

# RKO (24/11/26 09:28) — T8.25 (A): + scon4_audio (el mezclador del host, para el pase M de banco_mezclador.c; sin SDL en la Vita)
# RKO (26/11/26 08:03) — T9.2 (A): + scon4_gx (gxdec, gxtrad, dff, estado_gx: el pase G de banco_gx.c)
set(SCON4_BANCO_LIBS scon4_vita_plat -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_audio scon4_os scon4_gx
    -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)
# RKO (24/11/26 09:28) — T8.25 (A): las piezas de los pases M (B) y V (C) del contrato banco_ext.h, en la Vita y en Linux; mientras no existan, banco.c
# tiene sus stubs débiles (el pase dice que falta la pieza)
set(SCON4_BANCO_PIEZAS)
# RKO (25/11/26 20:34) — T9.1 (A): + banco_sso.c (B: la autoprueba SSO) y banco_zonas.c (A: los pases P y MHZ)
# RKO (26/11/26 08:03) — T9.2 (A): + banco_gx.c y banco_gx_sinhash.c (el pase G: gxdec en el A9 sobre un .dff; el segundo es gxdec.c sin el hash)
# RKO (03/12/26 07:30) — T9.12 (B): + banco_hilos.c (el pase H: la autoprueba de hilos del trampolín de las llamadas al sistema por hilo)
# RKO (08/12/26 11:36) — T9.15 (A): + banco_tarj.c (el pase TJ: la tarjeta de memoria; sin stubs débiles: siempre va)
foreach(_pieza banco_mezclador.c banco_video.c banco_sso.c banco_zonas.c banco_gx.c banco_gx_sinhash.c banco_hilos.c banco_tarj.c)
  if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${_pieza})
    list(APPEND SCON4_BANCO_PIEZAS ${CMAKE_CURRENT_SOURCE_DIR}/${_pieza})
  endif()
endforeach()
# RKO (03/12/26 18:59) — T9.12b-3 (A): + banco_d2.c (D2, la instrumentación de stores: «d2=0|1» en P/PS) solo con SCON4_D2=ON (port/CMakeLists.txt);
# sin ella, los stubs débiles de banco.c. El banco d2 de la Vita = preset vita con -DSCON4_D2=ON -DSCON4_BANCO_TITLEID=SCON40004 -DSCON4_BANCO_VARIANTE=d2.
if(SCON4_D2)
  list(APPEND SCON4_BANCO_PIEZAS ${CMAKE_CURRENT_SOURCE_DIR}/banco_d2.c)
endif()
# RKO (03/12/26 19:00) — T9.12b-3 (B): D7, la 2.ª instancia del juego en el banco (el pase D7 de banco_d7.c), solo con SCON4_BANCO_D7=ON (apagada: nada
# cambia). inst2.o = las bibliotecas del juego enlazadas con «ld -r» y renombradas con el prefijo i2_ (d7_instancia.py: comprueba 0 ABS, 0 definidos sin
# prefijo, 0 indefinidos de la RAM de consola) se enlaza como un objeto más en scon4-banco (y en -sinenvolver: sus importaciones salen en los
# envoltorios del trampolín); tras el enlace, d7_pares.py escribe d7_pares.txt (los estáticos del host y las funciones de las dos instancias), que va
# en el .vpk (app0:) o junto al binario de Linux. Solo con SCON4_GMEM_BASE (la RAM en __gmem_ram). El banco d7 de la Vita = preset vita con
# -DSCON4_BANCO_D7=ON -DSCON4_BANCO_TITLEID=SCON40005 -DSCON4_BANCO_VARIANTE=d7.
option(SCON4_BANCO_D7 "T9.12b-3: el pase D7 del banco (2.ª instancia del juego, i2_)" OFF)
set(_d7_obj)
set(_vpk_d7)
if(SCON4_BANCO_D7)
  if(NOT SCON4_GMEM_BASE)
    message(FATAL_ERROR "SCON4_BANCO_D7 pide SCON4_GMEM_BASE=ON (la RAM de consola en __gmem_ram)")
  endif()
  list(APPEND SCON4_BANCO_PIEZAS ${CMAKE_CURRENT_SOURCE_DIR}/banco_d7.c)
  set(_d7_obj ${CMAKE_CURRENT_BINARY_DIR}/inst2.o)
  add_custom_command(OUTPUT ${_d7_obj}
    COMMAND ${SCON4_PY} -I ${CMAKE_CURRENT_SOURCE_DIR}/d7_instancia.py ${CMAKE_LINKER} ${CMAKE_NM} ${CMAKE_OBJCOPY} ${CMAKE_CURRENT_BINARY_DIR}
            $<TARGET_FILE:scon4_game> $<TARGET_FILE:scon4_gen> $<TARGET_FILE:scon4_os> $<TARGET_FILE:scon4_guest> $<TARGET_FILE:scon4_gx>
    DEPENDS scon4_game scon4_gen scon4_os scon4_guest scon4_gx ${CMAKE_CURRENT_SOURCE_DIR}/d7_instancia.py
    COMMENT "D7: la 2.ª instancia del juego (inst2.o, prefijo i2_)")
  set_source_files_properties(${_d7_obj} PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
  set(_d7_readelf ${CMAKE_READELF})
  if(NOT _d7_readelf)
    set(_d7_readelf readelf)
  endif()
endif()
# RKO (04/12/26 18:16) — T9.13b-2a (A): el banco con vitaGL (pases R de banco_gl.c y S de banco_somb.c; banco_ext.h), solo con SCON4_BANCO_VITAGL=ON
# (apagada: el banco de siempre NO enlaza vitaGL ni cambia). Lleva gxgl.c (el render GLES2 de T9.10c-T9.11, que fuera de la herramienta del PC no se
# compila) y enlaza vitaGL de VitaSDK (Rinnegatamante, LGPL-3: enlace estático como en T9.2, port/src/vita/gl/CMakeLists.txt) o el de
# SCON4_BANCO_VITAGL_DIR (otra libvitaGL.a compilada en build/). El banco gl de la Vita = preset vita con -DSCON4_BANCO_VITAGL=ON
# -DSCON4_BANCO_TITLEID=SCON40008 -DSCON4_BANCO_VARIANTE=gl (y SCON40009/somb para el pase S).
option(SCON4_BANCO_VITAGL "T9.13b-2a: el banco con vitaGL (pases R y S)" OFF)
set(SCON4_BANCO_VITAGL_DIR "" CACHE PATH "carpeta con otra libvitaGL.a (vacía = la de VitaSDK)")
set(_vgl_libs)
if(SCON4_BANCO_VITAGL AND VITA)
  foreach(_pieza banco_gl.c banco_somb.c)
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${_pieza})
      list(APPEND SCON4_BANCO_PIEZAS ${CMAKE_CURRENT_SOURCE_DIR}/${_pieza})
    endif()
  endforeach()
  list(APPEND SCON4_BANCO_PIEZAS ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/gxgl.c)
  set(_vgl_libs vitaGL vitashark SceShaccCgExt mathneon taihen_stub SceShaccCg_stub SceKernelDmacMgr_stub SceGxm_stub SceCommonDialog_stub
      SceIme_stub SceSysmodule_stub SceLibKernel_stub SceDisplay_stub SceAppMgr_stub stdc++ m c) # lo que pide vitaGL, DETRÁS de ella
  # la versión de vitaGL entra en la clave de la caché GXP (gxgl.c): la suma MD5 de la libvitaGL.a enlazada
  if(SCON4_BANCO_VITAGL_DIR)
    set(_vgl_a ${SCON4_BANCO_VITAGL_DIR}/libvitaGL.a)
  else()
    set(_vgl_a ${VITASDK}/arm-vita-eabi/lib/libvitaGL.a)
  endif()
  if(EXISTS ${_vgl_a})
    file(MD5 ${_vgl_a} _vgl_md5)
  else()
    set(_vgl_md5 "sin-vitaGL")
  endif()
endif()
# RKO (08/12/26 15:59) — T9.16a (A): el MENÚ PROPIO DE LA VITA en el banco (pase MN de banco_menu.c; menu_vita.h), solo con SCON4_BANCO_MENU=ON (pide
# SCON4_BANCO_VITAGL=ON; apagada, el banco de siempre no cambia). ImGui 1.91.9b = el MISMO de aurora, de FETCHCONTENT_SOURCE_DIR_IMGUI (las fuentes ya
# bajadas en build/port-linux-gcc-ventana/_deps/imgui-src: sin red; NO el imgui 1.61 de VitaSDK), sus 4 .cpp sin backends (el backend es el propio,
# imgui_impl_vgl.cpp, sobre vitaGL). Las opciones son de B (vita_opciones.h: vita_opciones.c, vita_opciones_aplicar.c y el .ini del PC,
# entreno_opciones.cpp, con textos.cpp y tema.cpp). El banco del menú de la Vita = preset vita con -DSCON4_BANCO_VITAGL=ON -DSCON4_BANCO_MENU=ON
# -DSCON4_BANCO_TITLEID=SCON40011 -DSCON4_BANCO_VARIANTE=menu -DFETCHCONTENT_SOURCE_DIR_IMGUI=<…/imgui-src>.
option(SCON4_BANCO_MENU "T9.16a: el menú de la Vita en el banco (pase MN; ImGui sobre vitaGL)" OFF)
set(_menu_imgui)
if(SCON4_BANCO_MENU AND VITA)
  if(NOT SCON4_BANCO_VITAGL)
    message(FATAL_ERROR "SCON4_BANCO_MENU pide SCON4_BANCO_VITAGL=ON (el menú se dibuja con vitaGL)")
  endif()
  set(_menu_imgui "${FETCHCONTENT_SOURCE_DIR_IMGUI}")
  if(NOT EXISTS "${_menu_imgui}/imgui.cpp")
    message(FATAL_ERROR "SCON4_BANCO_MENU: FETCHCONTENT_SOURCE_DIR_IMGUI=${_menu_imgui} sin imgui.cpp (las fuentes de aurora: build/port-linux-gcc-ventana/_deps/imgui-src)")
  endif()
  file(STRINGS "${_menu_imgui}/imgui.h" _menu_imv REGEX "^#define IMGUI_VERSION ")
  if(NOT _menu_imv MATCHES "1\\.91\\.9b")
    message(FATAL_ERROR "SCON4_BANCO_MENU: el imgui de ${_menu_imgui} no es el 1.91.9b de aurora (${_menu_imv})")
  endif()
  enable_language(CXX)
  set(_menu_fuentes ${CMAKE_CURRENT_SOURCE_DIR}/banco_menu.c ${CMAKE_CURRENT_SOURCE_DIR}/menu_vita.cpp ${CMAKE_CURRENT_SOURCE_DIR}/imgui_impl_vgl.cpp
      ${_menu_imgui}/imgui.cpp ${_menu_imgui}/imgui_draw.cpp ${_menu_imgui}/imgui_widgets.cpp ${_menu_imgui}/imgui_tables.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/vita_opciones.c ${CMAKE_CURRENT_SOURCE_DIR}/vita_opciones_aplicar.c
      ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/entreno_opciones.cpp ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/textos.cpp ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/tema.cpp)
  # RKO (10/12/26 08:04) — T9.16b (B): + los mandos reasignables (vita_mandos.c, C puro) y su pestaña (menu_vita_b.cpp, ImGui)
  list(APPEND _menu_fuentes ${CMAKE_CURRENT_SOURCE_DIR}/vita_mandos.c ${CMAKE_CURRENT_SOURCE_DIR}/menu_vita_b.cpp)
  list(APPEND SCON4_BANCO_PIEZAS ${_menu_fuentes})
  # el C++ con las mismas opciones de la CPU que el C del preset (CMAKE_C_FLAGS: cortex-a9, neon, hard, thumb), sin excepciones ni RTTI en ImGui
  separate_arguments(_menu_cpu UNIX_COMMAND "${CMAKE_C_FLAGS}")
  set_source_files_properties(${_menu_imgui}/imgui.cpp ${_menu_imgui}/imgui_draw.cpp ${_menu_imgui}/imgui_widgets.cpp ${_menu_imgui}/imgui_tables.cpp
                              ${CMAKE_CURRENT_SOURCE_DIR}/menu_vita.cpp ${CMAKE_CURRENT_SOURCE_DIR}/imgui_impl_vgl.cpp
                              PROPERTIES COMPILE_OPTIONS "${_menu_cpu};-fno-exceptions;-fno-rtti;-w")
  set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/menu_vita.cpp ${CMAKE_CURRENT_SOURCE_DIR}/imgui_impl_vgl.cpp
                              PROPERTIES COMPILE_OPTIONS "${_menu_cpu};-fno-exceptions;-fno-rtti")
  set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/menu_vita_b.cpp PROPERTIES COMPILE_OPTIONS "${_menu_cpu};-fno-exceptions;-fno-rtti") # T9.16b (B)
  set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/../gfx/entreno_opciones.cpp ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/textos.cpp
                              ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/tema.cpp PROPERTIES COMPILE_OPTIONS "${_menu_cpu}")
endif()
# RKO (10/12/26 08:12) — T9.16b (A): el VISOR del PC en el banco (pase VV, banco_visor.c): visor_sobre.cpp y visor_paneles.cpp tal cual, visor_vita.cpp (lo
# que en el PC pone interfaz.cpp) y visor2d.c (sus funciones sin SDL). En la Vita va solo con el menú (ImGui sobre vitaGL) y SIN enlazar SDL3: sdl_vacio.c
# (las cabeceras de SDL3 de VitaSDK, nada más). En Linux, con -DSCON4_BANCO_VISOR=ON (el banco del oráculo: no dibuja; ImGui solo para enlazar; abajo).
option(SCON4_BANCO_VISOR "T9.16b: el pase VV del banco (el visor de entrenamiento con el juego vivo)" OFF)
set(_visor_fuentes ${CMAKE_CURRENT_SOURCE_DIR}/banco_visor.c ${CMAKE_CURRENT_SOURCE_DIR}/visor_vita.cpp ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/visor_sobre.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/visor_paneles.cpp)
set(_visor_vita OFF)
if(SCON4_BANCO_MENU AND VITA)
  set(_visor_vita ON)
  list(APPEND SCON4_BANCO_PIEZAS ${_visor_fuentes} ${CMAKE_CURRENT_SOURCE_DIR}/../visor/visor2d.c ${CMAKE_CURRENT_SOURCE_DIR}/sdl_vacio.c)
  set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/visor_vita.cpp ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/visor_sobre.cpp
                              ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/visor_paneles.cpp PROPERTIES COMPILE_OPTIONS "${_menu_cpu};-fno-exceptions;-fno-rtti")
endif()
# la carpeta como dependencia de la configuración: si aparece una pieza nueva (cambia la fecha del directorio), cmake se vuelve a configurar solo
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR})
string(TOUPPER "${CMAKE_BUILD_TYPE}" _bt)
string(STRIP "${CMAKE_C_FLAGS} ${CMAKE_C_FLAGS_${_bt}}" _opciones)
string(REPLACE "-Wl,-q" "" _opciones "${_opciones}")
string(STRIP "${_opciones}" _opciones)
# la prueba de la fma soft de ppcfp.h (de B, tests/guest/ppcfp_fma_test.c sin main: ppcfp_fma_autotest) dentro del banco: comprueba
# en el ARM de verdad la fma correctamente redondeada que usa ppcfp.h en la Vita (PPCFP_FMA_SOFT); el banco la llama al arrancar
set(SCON4_BANCO_FMA ${CMAKE_SOURCE_DIR}/../tests/guest/ppcfp_fma_test.c)
set_source_files_properties(${SCON4_BANCO_FMA} PROPERTIES COMPILE_DEFINITIONS PPCFP_FMA_TEST_EMBED=1
                            INCLUDE_DIRECTORIES "${CMAKE_SOURCE_DIR}/../include;${CMAKE_SOURCE_DIR}/../tests/guest")
# RKO (26/11/26 16:51) — T9.4 (B): + el fuzz de O2 de A (port/tests/ppcfp_lote_fuzz.c, sin main): la autoprueba de los lotes en el aparato
# (pase MHZ con «o2=N», banco_zonas.c)
list(APPEND SCON4_BANCO_FMA ${CMAKE_SOURCE_DIR}/tests/ppcfp_lote_fuzz.c)
# RKO (27/11/26 07:36) — T9.5 (B): + el fuzz de O4 de A (port/tests/ppcfp_o4_fuzz.c, sin main: ppcfp_o4_fuzz y ppcfp_o4_micro): la autoprueba de la fma
# de doble rápida en el aparato (pase MHZ con «o4=N», banco_zonas.c)
list(APPEND SCON4_BANCO_FMA ${CMAKE_SOURCE_DIR}/tests/ppcfp_o4_fuzz.c)
# RKO (27/11/26 10:45) — T9.6 (B): + el fuzz de O7 de A (port/tests/mx_o7_fuzz.c, sin main: mx_o7_fuzz y mx_o7_micro): la autoprueba de la reverb HI en
# lote en el aparato (pase MHZ con «o7=N», banco_zonas.c)
list(APPEND SCON4_BANCO_FMA ${CMAKE_SOURCE_DIR}/tests/mx_o7_fuzz.c)
set(SCON4_BANCO_VARIANTE "pc" CACHE STRING "sufijo de los resultados del banco (res/<nombre>.<pase>.<variante>.*)")
# RKO (25/11/26 20:34) — T9.1 (A): los ganchos de las zonas del pase P (banco_zonas.c) son envoltorios del enlazador: solo en el enlace de scon4-banco
# (las funciones del juego no cambian y scon4-core no los tiene); cada __wrap_X llama a __real_X, la de verdad
# (nunca una función cuya dirección se guarde en la RAM de consola con GFN/GFNU: la tabla de gen/fntable.c tiene la de verdad y gfn_guest_of
# daría una sintética al __wrap_X; por eso SetupEnvelopeModelMtx entra por gfn_host_of: banco_zonas.c)
# RKO (26/11/26 13:04) — T9.3 (B): + gxmtx_emitir (la zona o1 de O1; banco_zonas.c)
set(SCON4_BANCO_ENVOLTURAS TsksExec wP_RunObjectFrameFunctions fn_80011884 gfn_host_of HSD_JObjSetupMatrixSub PSMTXConcat PSMTXInvXpose
    HSD_MtxScaledAdd gxmtx_emitir)
list(TRANSFORM SCON4_BANCO_ENVOLTURAS PREPEND "-Wl,--wrap=" OUTPUT_VARIABLE SCON4_BANCO_WRAP)
# RKO (25/11/26 20:34) — T9.1 (A): libperf (shoui520/libperf, MIT; fuera del repo): -DSCON4_LIBPERF=<su carpeta de build> (la que tiene
# user/libperf.suprx y user/user_stubs/libScePerf_stub_weak.a) enlaza su stub débil y mete libperf.suprx en el vpk; sin ella, el banco
# compila igual y los pases P/MHZ van sin PMU. El plugin de kernel (libperf.skprx) no va en el vpk: se copia a ux0:data/scon4/ y el banco
# lo carga en caliente al arrancar y lo descarga al salir (banco_zonas.c).
set(SCON4_LIBPERF "" CACHE PATH "carpeta de build de libperf (vacía = sin libperf)")

if(VITA)
  include("${VITASDK}/share/vita.cmake" REQUIRED)
  set(SCON4_BANCO_TITLEID "SCON40001" CACHE STRING "TITLEID del .vpk del banco (9 caracteres)")
  set(_ds ${VITASDK}/share/gcc-arm-vita-eabi/samples/common)
  # lo que falta en la Vita para guestfn.c (dladdr) y os/osreport.c (backtrace), por delante del dlfcn.h de VitaSDK
  target_include_directories(scon4_guest BEFORE PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/compat)
  target_include_directories(scon4_os BEFORE PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/compat)
  # -rdynamic (scon4_gen, para que UNIMPL nombre a quien llama con dladdr) no existe en arm-vita-eabi: fuera, solo aquí
  get_target_property(_gen_lo scon4_gen INTERFACE_LINK_OPTIONS)
  list(REMOVE_ITEM _gen_lo -rdynamic)
  set_target_properties(scon4_gen PROPERTIES INTERFACE_LINK_OPTIONS "${_gen_lo}")
  # RKO (07/11/26 16:11) — T7.12b (C): el trampolín de las llamadas al sistema (trampolin.S; la Vita real mata la aplicación si llegan desde la pila
  # de una corrutina). Dos enlaces: scon4-banco-sinenvolver (los mismos objetos) da la lista de funciones importadas (los stubs de
  # .vitalink.fstubs.*, también los que usa newlib); gen_envoltorios.py escribe un __wrap_X por cada una y la lista de --wrap=X, y
  # scon4-banco se enlaza con ellos y con trampolin.S. Nada de esto existe fuera de la Vita.
  add_library(scon4_banco_obj OBJECT banco.c ${SCON4_BANCO_PIEZAS} ${SCON4_BANCO_FMA} ${_ds}/debugScreen.c)
  set_source_files_properties(${_ds}/debugScreen.c PROPERTIES COMPILE_OPTIONS "-w")
  target_link_libraries(scon4_banco_obj PRIVATE scon4_vita_plat scon4_audio scon4_os scon4_gx) # solo sus cabeceras y definiciones (los objetos no enlazan); T9.2 (A): + scon4_gx
  target_include_directories(scon4_banco_obj PRIVATE ${GEN} ${_ds})
  target_compile_definitions(scon4_banco_obj PRIVATE "SCON4_BANCO_OPCIONES=\"${_opciones}\"" "SCON4_BANCO_VARIANTE=\"${SCON4_BANCO_VARIANTE}\"")
  add_dependencies(scon4_banco_obj scon4_gen)
  # RKO (06/12/26 17:37) — T9.14 (A): + SceAudio_stub (sceAudioOut: el dispositivo propio de la salida, audio/salida_disp.h)
  set(_vita_libs ${SCON4_BANCO_LIBS} SceDisplay_stub SceCtrl_stub ScePower_stub SceAppMgr_stub SceSysmem_stub SceAudio_stub)
  list(APPEND _vita_libs SceTouch_stub) # RKO (10/12/26 10:06) — T9.16b (B): el táctil trasero de vita_mandos.c (sceTouchPeek…; envueltas por gen_envoltorios)
  set(_vpk_libperf)
  set(_self_unsafe)
  if(SCON4_LIBPERF)
    if(NOT EXISTS ${SCON4_LIBPERF}/user/libperf.suprx OR NOT EXISTS ${SCON4_LIBPERF}/user/user_stubs/libScePerf_stub_weak.a)
      message(FATAL_ERROR "SCON4_LIBPERF=${SCON4_LIBPERF}: faltan user/libperf.suprx o user/user_stubs/libScePerf_stub_weak.a")
    endif()
    target_compile_definitions(scon4_banco_obj PRIVATE SCON4_LIBPERF=1)
    # RKO (25/11/26 21:05) — T9.1 (A): + taihen_stub: el banco carga libperf.skprx EN CALIENTE (taiLoadStartKernelModule; ur0:tai/config.txt no se toca)
    list(APPEND _vita_libs ${SCON4_LIBPERF}/user/user_stubs/libScePerf_stub_weak.a taihen_stub SceLibKernel_stub)
    set(_vpk_libperf FILE ${SCON4_LIBPERF}/user/libperf.suprx libperf.suprx)
    # taiHEN solo deja cargar módulos de kernel a quien pasa ksceSblACMgrIsShell (taihen-user.c): sin «-s» en vita-make-fself (UNSAFE),
    # y con «Enable Unsafe Homebrew» en HENkaku Settings. Solo el banco con libperf: el normal sigue «safe».
    set(_self_unsafe UNSAFE)
  endif()
  if(SCON4_BANCO_D7) # RKO (03/12/26 19:00) — T9.12b-3 (B): el gancho del dibujo en banco_zonas.c y d7_pares.txt en el .vpk
    target_compile_definitions(scon4_banco_obj PRIVATE SCON4_BANCO_D7=1)
    set(_vpk_d7 FILE ${CMAKE_CURRENT_BINARY_DIR}/d7_pares.txt d7_pares.txt)
  endif()
  if(SCON4_BANCO_MENU) # RKO (08/12/26 15:59) — T9.16a (A): el menú (bloque de arriba): sus cabeceras, la macro y SceAppUtil (el botón de confirmar de la región)
    target_compile_definitions(scon4_banco_obj PRIVATE SCON4_BANCO_MENU=1 IMGUI_DISABLE_DEFAULT_SHELL_FUNCTIONS=1) # (sin fork/execvp de ImGui)
    target_include_directories(scon4_banco_obj PRIVATE ${_menu_imgui} ${CMAKE_CURRENT_SOURCE_DIR}/../gfx ${CMAKE_SOURCE_DIR}/include)
    list(APPEND _vita_libs SceAppUtil_stub)
  endif()
  if(_visor_vita) # RKO (10/12/26 08:12) — T9.16b (A): el visor (bloque de arriba): su macro y port/src/visor (visor2d.h)
    target_compile_definitions(scon4_banco_obj PRIVATE SCON4_BANCO_VISOR=1)
    target_include_directories(scon4_banco_obj PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../visor)
  endif()
  if(SCON4_BANCO_VITAGL) # RKO (04/12/26 18:16) — T9.13b-2a (A): vitaGL y su compilador; sin la presentación de arranque y con el contador de compilaciones
    target_compile_definitions(scon4_banco_obj PRIVATE SCON4_BANCO_VITAGL=1 "SCON4_VITAGL_MD5=\"${_vgl_md5}\"")
    if(SCON4_BANCO_VITAGL_DIR)
      list(APPEND _vita_libs -L${SCON4_BANCO_VITAGL_DIR})
    endif()
    list(APPEND _vita_libs ${_vgl_libs})
    list(APPEND SCON4_BANCO_WRAP -Wl,--wrap=invoke_splashscreen -Wl,--wrap=shark_compile_shader_extended)
  endif()
  add_executable(scon4-banco-sinenvolver EXCLUDE_FROM_ALL $<TARGET_OBJECTS:scon4_banco_obj> ${_d7_obj}) # T9.12b-3 (B): + inst2.o (D7)
  target_link_libraries(scon4-banco-sinenvolver ${_vita_libs})
  target_link_options(scon4-banco-sinenvolver PRIVATE ${SCON4_BANCO_WRAP})
  set(_env ${CMAKE_CURRENT_BINARY_DIR}/envoltorios)
  add_custom_command(OUTPUT ${_env}.S ${_env}.rsp
    COMMAND ${SCON4_PY} -I ${CMAKE_CURRENT_SOURCE_DIR}/gen_envoltorios.py ${CMAKE_OBJDUMP} $<TARGET_FILE:scon4-banco-sinenvolver> ${_env}
    DEPENDS scon4-banco-sinenvolver ${CMAKE_CURRENT_SOURCE_DIR}/gen_envoltorios.py
    COMMENT "gen_envoltorios: un __wrap_X por función importada")
  add_executable(scon4-banco $<TARGET_OBJECTS:scon4_banco_obj> trampolin.S ${_env}.S ${_d7_obj}) # T9.12b-3 (B): + inst2.o (D7)
  target_link_libraries(scon4-banco ${_vita_libs})
  target_link_options(scon4-banco PRIVATE "-Wl,@${_env}.rsp" ${SCON4_BANCO_WRAP})
  set_property(TARGET scon4-banco APPEND PROPERTY LINK_DEPENDS ${_env}.rsp)
  if(SCON4_BANCO_D7) # RKO (03/12/26 19:00) — T9.12b-3 (B): la tabla de pares del ELF enlazado (direcciones de enlace; banco_d7.c las reubica)
    add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/d7_pares.txt
      COMMAND ${SCON4_PY} -I ${CMAKE_CURRENT_SOURCE_DIR}/d7_pares.py ${_d7_readelf} $<TARGET_FILE:scon4-banco> ${CMAKE_CURRENT_BINARY_DIR}/d7_pares.txt
      DEPENDS scon4-banco ${CMAKE_CURRENT_SOURCE_DIR}/d7_pares.py
      COMMENT "D7: d7_pares.txt")
  endif()
  vita_create_self(scon4-banco.self scon4-banco ${_self_unsafe})
  vita_create_vpk(scon4-banco.vpk ${SCON4_BANCO_TITLEID} scon4-banco.self VERSION 01.00 NAME "SCON4 banco ${SCON4_BANCO_VARIANTE}" ${_vpk_libperf} ${_vpk_d7})
else()
  add_executable(scon4-banco EXCLUDE_FROM_ALL banco.c ${SCON4_BANCO_PIEZAS} ${SCON4_BANCO_FMA})
  target_include_directories(scon4-banco PRIVATE ${GEN})
  target_compile_definitions(scon4-banco PRIVATE "SCON4_BANCO_OPCIONES=\"${_opciones}\"" "SCON4_BANCO_VARIANTE=\"${SCON4_BANCO_VARIANTE}\"")
  add_dependencies(scon4-banco scon4_gen)
  target_link_libraries(scon4-banco ${SCON4_BANCO_LIBS})
  target_link_options(scon4-banco PRIVATE ${SCON4_BANCO_WRAP})
  if(SCON4_BANCO_VISOR) # RKO (10/12/26 08:12) — T9.16b (A): el banco del oráculo en Linux (pase VV sin dibujar): el visor, ImGui (el de aurora, ya bajado) y las
    # opciones del PC (entreno_opciones.cpp); visor2d.c en scon4_visor (con el SDL3 del sistema, como scon4-core)
    if(NOT EXISTS "${FETCHCONTENT_SOURCE_DIR_IMGUI}/imgui.cpp")
      message(FATAL_ERROR "SCON4_BANCO_VISOR en Linux: FETCHCONTENT_SOURCE_DIR_IMGUI=<…/imgui-src> (build/port-linux-gcc-ventana/_deps/imgui-src)")
    endif()
    enable_language(CXX)
    set(_vi "${FETCHCONTENT_SOURCE_DIR_IMGUI}")
    target_sources(scon4-banco PRIVATE ${_visor_fuentes} ${_vi}/imgui.cpp ${_vi}/imgui_draw.cpp ${_vi}/imgui_widgets.cpp ${_vi}/imgui_tables.cpp
                   ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/entreno_opciones.cpp ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/textos.cpp ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/tema.cpp)
    set_source_files_properties(${_vi}/imgui.cpp ${_vi}/imgui_draw.cpp ${_vi}/imgui_widgets.cpp ${_vi}/imgui_tables.cpp PROPERTIES COMPILE_OPTIONS "-w")
    target_compile_definitions(scon4-banco PRIVATE SCON4_BANCO_VISOR=1 IMGUI_DISABLE_DEFAULT_SHELL_FUNCTIONS=1)
    target_include_directories(scon4-banco PRIVATE ${_vi} ${CMAKE_CURRENT_SOURCE_DIR}/../gfx ${CMAKE_CURRENT_SOURCE_DIR}/../visor ${CMAKE_SOURCE_DIR}/include)
    target_link_libraries(scon4-banco scon4_visor scon4_gx)
    set_target_properties(scon4-banco PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
  endif()
  if(SCON4_BANCO_D7) # RKO (03/12/26 19:00) — T9.12b-3 (B): D7 en el banco del PC: inst2.o, el gancho y d7_pares.txt junto al binario
    target_sources(scon4-banco PRIVATE ${_d7_obj})
    target_compile_definitions(scon4-banco PRIVATE SCON4_BANCO_D7=1)
    add_custom_command(TARGET scon4-banco POST_BUILD
      COMMAND ${SCON4_PY} -I ${CMAKE_CURRENT_SOURCE_DIR}/d7_pares.py ${_d7_readelf} $<TARGET_FILE:scon4-banco> $<TARGET_FILE_DIR:scon4-banco>/d7_pares.txt
      COMMENT "D7: d7_pares.txt")
  endif()
endif()
# RKO (10/12/26 14:00) — T9.17 (A): la app scon4 (SCON40000) y, en el PC, la prueba de su búsqueda de la ISO (todo en app.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/app.cmake)
