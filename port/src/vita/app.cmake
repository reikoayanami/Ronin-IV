# RKO (10/12/26 14:00) — T9.17 (A): la APP de la Vita `scon4` (TITLEID SCON40000; app_main.c) y, en el PC, la prueba de su búsqueda de la ISO (iso_buscar.c).
# Lo incluye port/src/vita/CMakeLists.txt al final (una línea). El banco no cambia.
# - En la Vita (preset vita, con FETCHCONTENT_SOURCE_DIR_IMGUI = el ImGui 1.91.9b de aurora): «--target scon4.vpk-vpk» da src/vita/scon4.vpk. Se enlaza como el
#   banco en DOS pasos (scon4-sinenvolver → gen_envoltorios.py → scon4 con trampolin.S): envoltorios_chk.py tiene que salir limpio y T9.18 mete el juego sin
#   cambiar el enlace. El vpk lo hace la función scon4_app_vpk (vita_create_vpk es una MACRO que acumula VITA_MKSFOEX_FLAGS/VITA_PACK_VPK_FLAGS en el ámbito de
#   quien la llama: dentro de una función no salen ni heredan los del banco), con «-d ATTRIBUTE2=12» (memoria ampliada) y los FILE de la LiveArea de B
#   (SCON4_APP_LIVEAREA, de port/src/vita/livearea.cmake, de B; sin ese fichero el vpk sale sin LiveArea). SCON4_APP_SFO (de B, si lo define) sustituye los flags.
# - En el PC: test_iso_buscar (ctest iso_buscar, con la ISO de verdad si está en orig/SG4JDA/SG4JDA.iso) y sus mutantes (ISO_MUTANTE=N: ctest con WILL_FAIL),
#   y iso_falsa (las ISO sintéticas de tools/vita/iso_falsa.py, las del modo de prueba de la Vita, dan el estado que dice su nombre).
set(SCON4_APP_VERSION "01.00" CACHE STRING "APP_VER del param.sfo de la app (##.##)")
set(_app_portable ${CMAKE_CURRENT_SOURCE_DIR}/iso_buscar.c ${CMAKE_CURRENT_SOURCE_DIR}/iso_fs.c ${CMAKE_SOURCE_DIR}/src/sha1.c)

if(NOT VITA)
  add_executable(test_iso_buscar ${CMAKE_SOURCE_DIR}/tests/test_iso_buscar.c ${_app_portable})
  target_include_directories(test_iso_buscar PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/src)
  add_test(NAME iso_buscar COMMAND test_iso_buscar ${CMAKE_CURRENT_BINARY_DIR}/prueba_iso_buscar ${CMAKE_SOURCE_DIR}/src/dolload.c
           ${CMAKE_SOURCE_DIR}/../config/SG4JDA/config.yml ${CMAKE_SOURCE_DIR}/../orig/SG4JDA/SG4JDA.iso)
  # los mutantes: cada uno mete un fallo en iso_buscar.c (ver ISO_MUTANTE allí) y la prueba tiene que FALLAR
  foreach(_m 1 2 3 4 5 6 7 8 9 10 11 12 13) # RKO (10/12/26 14:24) — T9.17 (A), e3: + 10-11 (R1), 12 (R2), 13 (R3)
    add_executable(test_iso_buscar_m${_m} ${CMAKE_SOURCE_DIR}/tests/test_iso_buscar.c ${_app_portable})
    target_include_directories(test_iso_buscar_m${_m} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/src)
    target_compile_definitions(test_iso_buscar_m${_m} PRIVATE ISO_MUTANTE=${_m})
    add_test(NAME iso_buscar_mutante_${_m} COMMAND test_iso_buscar_m${_m} ${CMAKE_CURRENT_BINARY_DIR}/prueba_iso_buscar_m${_m})
    set_tests_properties(iso_buscar_mutante_${_m} PROPERTIES WILL_FAIL TRUE)
  endforeach()
  # las ISO sintéticas del modo de prueba (tools/vita/iso_falsa.py) dan lo que dice su nombre con el sha1 de verdad
  add_test(NAME iso_falsa COMMAND ${CMAKE_COMMAND} -DPY=python3 -DGEN=${CMAKE_SOURCE_DIR}/../tools/vita/iso_falsa.py -DDIR=${CMAKE_CURRENT_BINARY_DIR}/prueba_iso_falsa
           -DTEST=$<TARGET_FILE:test_iso_buscar> -P ${CMAKE_CURRENT_SOURCE_DIR}/iso_falsa_test.cmake)
endif()

if(VITA)
  set(_app_imgui "${FETCHCONTENT_SOURCE_DIR_IMGUI}")
  if(NOT EXISTS "${_app_imgui}/imgui.cpp")
    message(STATUS "T9.17: sin FETCHCONTENT_SOURCE_DIR_IMGUI (el ImGui de aurora): la app scon4 no se configura")
    return()
  endif()
  enable_language(CXX)
  set(_app_vgl_a ${VITASDK}/arm-vita-eabi/lib/libvitaGL.a)
  if(EXISTS ${_app_vgl_a})
    file(MD5 ${_app_vgl_a} _app_vgl_md5)
  else()
    set(_app_vgl_md5 "sin-vitaGL")
  endif()
  separate_arguments(_app_cpu UNIX_COMMAND "${CMAKE_C_FLAGS}")
  set(_app_imgui_src ${_app_imgui}/imgui.cpp ${_app_imgui}/imgui_draw.cpp ${_app_imgui}/imgui_widgets.cpp ${_app_imgui}/imgui_tables.cpp)
  # los .cpp de ImGui ya llevan sus opciones si el banco del menú está en la misma configuración (no se pisan: mismas opciones)
  set_source_files_properties(${_app_imgui_src} PROPERTIES COMPILE_OPTIONS "${_app_cpu};-fno-exceptions;-fno-rtti;-w")
  set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/app_pantalla.cpp ${CMAKE_CURRENT_SOURCE_DIR}/imgui_impl_vgl.cpp
                              PROPERTIES COMPILE_OPTIONS "${_app_cpu};-fno-exceptions;-fno-rtti")
  # RKO (10/12/26 16:21) — T9.18a (A): + el juego (app_juego.c: hilos, imagen con gxgl.c, mando, salida; src/core/reinicio.c: OSResetSystem), sus cabeceras
  # (gen/dolvars.h, src/core, las de los módulos del juego) y la barrera c1 de gxcola (--wrap=fn_80011884, como el banco)
  add_library(scon4_app_obj OBJECT ${CMAKE_CURRENT_SOURCE_DIR}/app_main.c ${CMAKE_CURRENT_SOURCE_DIR}/app_pantalla.cpp
              ${CMAKE_CURRENT_SOURCE_DIR}/imgui_impl_vgl.cpp ${_app_imgui_src} ${_app_portable}
              ${CMAKE_CURRENT_SOURCE_DIR}/app_juego.c ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/gxgl.c ${CMAKE_SOURCE_DIR}/src/core/reinicio.c)
  target_include_directories(scon4_app_obj PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/src ${_app_imgui} ${GEN} ${CMAKE_SOURCE_DIR}/src/core
                             ${CMAKE_CURRENT_SOURCE_DIR}/../gfx ${CMAKE_CURRENT_SOURCE_DIR}/../input)
  target_link_libraries(scon4_app_obj PRIVATE scon4_vita_plat scon4_audio scon4_os scon4_gx) # solo sus cabeceras y definiciones
  add_dependencies(scon4_app_obj scon4_gen)
  target_compile_definitions(scon4_app_obj PRIVATE "SCON4_APP_VERSION=\"${SCON4_APP_VERSION}\"" "SCON4_APP_TITLEID=\"SCON40000\""
                             "SCON4_VITAGL_MD5=\"${_app_vgl_md5}\"" IMGUI_DISABLE_DEFAULT_SHELL_FUNCTIONS=1)
  # RKO (10/12/26 16:21) — T9.18a (A): + las bibliotecas del juego como SCON4_BANCO_LIBS (delante de vitaGL) y SceAudio/SceTouch
  set(_app_libs scon4_vita_plat -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_audio scon4_os scon4_gx
      -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m SceAudio_stub SceTouch_stub vitaGL vitashark SceShaccCgExt mathneon taihen_stub SceShaccCg_stub SceKernelDmacMgr_stub SceGxm_stub
      SceCommonDialog_stub SceIme_stub SceSysmodule_stub SceLibKernel_stub SceDisplay_stub SceAppMgr_stub SceAppUtil_stub SceCtrl_stub ScePower_stub
      SceSysmem_stub stdc++ m c)
  include(${CMAKE_CURRENT_SOURCE_DIR}/app_b.cmake OPTIONAL) # RKO (10/12/26 16:21) — T9.18a (A): lo de B (sonido, tarjeta, menú: app_b.h)
  # RKO (11/12/26 06:45) — T9.18b (A): el visor del PC sobre el juego vivo (visor_vita.h, el de T9.16b): sus fuentes como en el banco del menú (las opciones de
  # compilación de los .cpp ya las pone port/src/vita/CMakeLists.txt en este directorio con _visor_vita; si no, las mismas aquí) y port/src/visor (visor2d.h)
  set(_app_visor ${CMAKE_CURRENT_SOURCE_DIR}/visor_vita.cpp ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/visor_sobre.cpp ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/visor_paneles.cpp)
  if(NOT _visor_vita)
    set_source_files_properties(${_app_visor} PROPERTIES COMPILE_OPTIONS "${_app_cpu};-fno-exceptions;-fno-rtti")
  endif()
  target_sources(scon4_app_obj PRIVATE ${_app_visor} ${CMAKE_CURRENT_SOURCE_DIR}/../visor/visor2d.c ${CMAKE_CURRENT_SOURCE_DIR}/sdl_vacio.c)
  target_include_directories(scon4_app_obj PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../visor)
  # RKO (11/12/26 06:49) — T9.18b (A): el lockstep con el código de la app (C: app_lockstep.c; sin él, los débiles de app_juego.c)
  if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/app_lockstep.c)
    target_sources(scon4_app_obj PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/app_lockstep.c)
  endif()
  # RKO (11/12/26 11:20) — T9.19 (A): O1 en el 4.º núcleo: el expansor (../gfx/gxmtx_exp.c, el ejecutor de gxmtx.c con otros nombres) y la cola en
  # app_juego.c (--wrap=gxmtx_emitir: las llamadas de pobj3.c / displayfunc2.c; gxmtx.c no cambia)
  target_sources(scon4_app_obj PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../gfx/gxmtx_exp.c)
  add_executable(scon4-sinenvolver EXCLUDE_FROM_ALL $<TARGET_OBJECTS:scon4_app_obj>)
  target_link_libraries(scon4-sinenvolver ${_app_libs})
  target_link_options(scon4-sinenvolver PRIVATE -Wl,--wrap=invoke_splashscreen -Wl,--wrap=fn_80011884 -Wl,--wrap=gxmtx_emitir)
  set(_app_env ${CMAKE_CURRENT_BINARY_DIR}/app_envoltorios)
  add_custom_command(OUTPUT ${_app_env}.S ${_app_env}.rsp
    COMMAND ${SCON4_PY} -I ${CMAKE_CURRENT_SOURCE_DIR}/gen_envoltorios.py ${CMAKE_OBJDUMP} $<TARGET_FILE:scon4-sinenvolver> ${_app_env}
    DEPENDS scon4-sinenvolver ${CMAKE_CURRENT_SOURCE_DIR}/gen_envoltorios.py
    COMMENT "gen_envoltorios (app scon4): un __wrap_X por función importada")
  add_executable(scon4 EXCLUDE_FROM_ALL $<TARGET_OBJECTS:scon4_app_obj> ${CMAKE_CURRENT_SOURCE_DIR}/trampolin.S ${_app_env}.S)
  target_link_libraries(scon4 ${_app_libs})
  target_link_options(scon4 PRIVATE "-Wl,@${_app_env}.rsp" -Wl,--wrap=invoke_splashscreen -Wl,--wrap=fn_80011884 -Wl,--wrap=gxmtx_emitir)
  set_property(TARGET scon4 APPEND PROPERTY LINK_DEPENDS ${_app_env}.rsp)
  include(${CMAKE_CURRENT_SOURCE_DIR}/livearea.cmake OPTIONAL)
  # RKO (10/12/26 14:24) — T9.17 (A), e3 (R5): CMP0126 NEW (el set(... CACHE) de las macros de vita.cmake ya no borra la variable normal: ATTRIBUTE2 no depende de que el
  # banco haya creado antes la entrada de caché; include() abre su propio ámbito de políticas) y vita_create_self DENTRO de la función con sus flags vacíos
  # (antes heredaba los del banco: «-c -s -c -s»)
  cmake_policy(SET CMP0126 NEW)
  function(scon4_app_vpk)
    set(VITA_ELF_CREATE_FLAGS "")
    set(VITA_MAKE_FSELF_FLAGS "")
    vita_create_self(scon4.self scon4)
    set(VITA_MKSFOEX_FLAGS "-d ATTRIBUTE2=12")
    if(DEFINED SCON4_APP_SFO)
      set(VITA_MKSFOEX_FLAGS "${SCON4_APP_SFO}")
    endif()
    set(VITA_PACK_VPK_FLAGS "")
    vita_create_vpk(scon4.vpk SCON40000 scon4.self VERSION ${SCON4_APP_VERSION} NAME "SCON4" ${SCON4_APP_LIVEAREA})
  endfunction()
  scon4_app_vpk()
endif()
