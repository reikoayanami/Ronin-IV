# RKO (26/11/26 08:07) — T9.2 (B): SCON40004 «SCON4 vitaGL banco», el microbanco de la imagen en la Vita (glbanco.c). Proyecto APARTE del port: no lo
# arrastra port/CMakeLists.txt ni toca el banco (scon4-banco); se configura solo con la toolchain de VitaSDK:
#   cmake -S port/src/vita/gl -B build/<dir> -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake && cmake --build build/<dir>
#   → build/<dir>/scon4-glbanco.vpk   (build/t92/b/construir_gl.sh lo hace con aislar.sh y el semáforo del tramo)
# Enlaza vitaGL (Rinnegatamante, LGPL-3), vitaShaRK, SceShaccCgExt y mathneon de ~/vitasdk (vdpm; solo se leen); libshacccg.suprx es de la
# consola del usuario (ur0:data/) y no va en el vpk. La fuente 8×8 es debugScreenFont.c de los ejemplos de VitaSDK (PSPSDK, BSD), incluida
# desde $VITASDK por glbanco.c sin copiarla (como la incluye debugScreen.c).
# -DVGLB_VITAGL=<carpeta con libvitaGL.a> enlaza otro vitaGL (p. ej. uno compilado con otras opciones en build/); VGLB_VARIANTE = el sufijo de
# los resultados (res/gl.<pase>.<variante>.*) y VGLB_TITLEID el del vpk.
cmake_minimum_required(VERSION 3.16)
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  if(DEFINED ENV{VITASDK})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "toolchain")
  else()
    message(FATAL_ERROR "falta VITASDK")
  endif()
endif()
project(scon4_glbanco C)
include("${VITASDK}/share/vita.cmake" REQUIRED)
set(VGLB_TITLEID "SCON40004" CACHE STRING "TITLEID del vpk")
set(VGLB_VARIANTE "vdpm" CACHE STRING "sufijo de los resultados")
set(VGLB_VITAGL "" CACHE PATH "carpeta con otro libvitaGL.a (vacía = el de VitaSDK)")
set(_ds ${VITASDK}/share/gcc-arm-vita-eabi/samples/common)
add_executable(scon4-glbanco glbanco.c)
target_include_directories(scon4-glbanco PRIVATE ${_ds})
target_compile_options(scon4-glbanco PRIVATE -O2 -Wall -Wno-unused-function -Wno-format-truncation)
target_compile_definitions(scon4-glbanco PRIVATE "VGLB_VARIANTE=\"${VGLB_VARIANTE}\"")
if(VGLB_VARIANTE STREQUAL "fino")
  target_compile_definitions(scon4-glbanco PRIVATE VGLB_FINO=1) # glbanco.c: solo D, sin cli, punteros por dibujo
endif()
# sin la presentación de arranque de vitaGL (glbanco.c: __wrap_invoke_splashscreen) y con el contador de compilaciones de libshacccg
# (__wrap_shark_compile_shader_extended: vitaGL llama a vitaShaRK, otra biblioteca, así que el envoltorio del enlazador lo ve)
target_link_options(scon4-glbanco PRIVATE -Wl,--wrap=invoke_splashscreen -Wl,--wrap=shark_compile_shader_extended)
if(VGLB_VITAGL)
  target_link_directories(scon4-glbanco BEFORE PRIVATE ${VGLB_VITAGL})
endif()
target_link_libraries(scon4-glbanco vitaGL vitashark SceShaccCgExt mathneon taihen_stub SceShaccCg_stub SceKernelDmacMgr_stub SceGxm_stub
  SceDisplay_stub SceAppMgr_stub SceCommonDialog_stub SceIme_stub SceSysmodule_stub SceCtrl_stub ScePower_stub SceLibKernel_stub stdc++ m c)
vita_create_self(scon4-glbanco.self scon4-glbanco)
vita_create_vpk(scon4-glbanco.vpk ${VGLB_TITLEID} scon4-glbanco.self VERSION 01.00 NAME "SCON4 vitaGL banco ${VGLB_VARIANTE}")
