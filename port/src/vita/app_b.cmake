# RKO (10/12/26 16:18) — T9.18a (B): lo de B en la app scon4 (app_b.h: sonido, tarjeta y menú en el juego vivo). Lo incluye app.cmake (A) con include(... OPTIONAL)
# DESPUÉS de add_library(scon4_app_obj …) y ANTES de add_executable(scon4-sinenvolver …), en su mismo ámbito (usa _app_cpu, _app_imgui y _app_libs).
# Las opciones de compilación de los fuentes compartidos con el banco del menú (menu_vita*.cpp, entreno_opciones.cpp, textos.cpp, tema.cpp) son
# EXACTAMENTE las de port/src/vita/CMakeLists.txt (set_source_files_properties es del directorio: si fueran otras, cambiaría el objeto del banco).
# MV_APP (solo este objetivo): el menú de la app oculta las pestañas Visor y Colores (T9.18b) — menu_vita.h, mv_pest_*.
set(_appb_dir ${CMAKE_CURRENT_SOURCE_DIR})
set(_appb_fuentes ${_appb_dir}/app_b.c ${_appb_dir}/app_b_imgui.cpp ${_appb_dir}/menu_vita.cpp ${_appb_dir}/menu_vita_b.cpp
    ${_appb_dir}/vita_opciones.c ${_appb_dir}/vita_opciones_aplicar.c ${_appb_dir}/vita_mandos.c
    ${_appb_dir}/../gfx/entreno_opciones.cpp ${_appb_dir}/../gfx/textos.cpp ${_appb_dir}/../gfx/tema.cpp)
set_source_files_properties(${_appb_dir}/menu_vita.cpp ${_appb_dir}/menu_vita_b.cpp ${_appb_dir}/app_b_imgui.cpp
                            PROPERTIES COMPILE_OPTIONS "${_app_cpu};-fno-exceptions;-fno-rtti")
set_source_files_properties(${_appb_dir}/../gfx/entreno_opciones.cpp ${_appb_dir}/../gfx/textos.cpp ${_appb_dir}/../gfx/tema.cpp
                            PROPERTIES COMPILE_OPTIONS "${_app_cpu}")
target_sources(scon4_app_obj PRIVATE ${_appb_fuentes})
target_compile_definitions(scon4_app_obj PRIVATE MV_APP=1)
target_include_directories(scon4_app_obj PRIVATE ${_appb_dir}/../gfx ${CMAKE_SOURCE_DIR}/include)
# las cabeceras y definiciones de los módulos del juego (salida.h, sonido.h, tarjeta.h, gxgl.h…): los objetos los enlaza A con el juego
target_link_libraries(scon4_app_obj PRIVATE scon4_audio scon4_os scon4_gx)
# sceAudioOut (la salida de T9.14), sceTouch (el táctil trasero de vita_mandos.c) y SceAppUtil: ya los pone A en _app_libs (app.cmake 16:21), en su sitio
# (delante de libc): nada que añadir aquí
