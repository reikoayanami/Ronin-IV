# RKO (05/11/26 14:47) — T7.13 (A): hsdview, el lado del juego (contrato en hsdv.h; docs/f7/imagen.md §4.2). La biblioteca scon4_hsdv se
# compila en TODOS los presets (C, sin aurora ni SDL: vale para Windows y la Vita, ADR 005) y trae el juego entero para quien la enlace
# (como scon4-core: scon4_game y la tabla de funciones con --whole-archive, porque el juego llama por dirección de consola a funciones que
# nadie nombra) más scon4_gx (gxdec y el escritor de .dff) y la carpeta de cabeceras. El host con ventana (hsdview) es de
# port/src/gfx (preset linux-gcc-ventana); aquí, el host sin ventana: hsdv-volcar y sus pruebas.
add_library(scon4_hsdv STATIC hsdv.c hsdv_juego.c hsdv_pila.c)
# C99 de GNU: las cabeceras del juego usan scalar_storage_order (gnu99, no -std=c99 estricto)
set_target_properties(scon4_hsdv PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON)
target_include_directories(scon4_hsdv PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(scon4_hsdv PRIVATE ${GEN}) # dolvars.h (DefaultThread del DOL)
add_dependencies(scon4_hsdv scon4_gen)
target_link_libraries(scon4_hsdv PUBLIC scon4_gx
  -Wl,--whole-archive scon4_game -Wl,--no-whole-archive scon4_os -Wl,--whole-archive scon4_gen -Wl,--no-whole-archive scon4_guest m)

add_executable(hsdv-volcar hsdv_volcar.c)
target_link_libraries(hsdv-volcar scon4_hsdv)
target_link_options(hsdv-volcar PRIVATE -rdynamic) # como scon4-core: UNIMPL nombra a quien llama

# Pruebas (las ISO en orig/V/V.iso, como los demás tests): el catálogo de cada ISO (cada modelo carga y se dibuja sin errores de gxdec) y
# el determinismo (dos ejecuciones con las mismas órdenes: la misma FIFO por frame y el mismo .dff). No con UBSan: arrancan el juego
# entero, que con -fsanitize=undefined cae por accesos desalineados de su propio código (como entrada_vivo, T7.3).
if(NOT SCON4_UBSAN)
  foreach(v G4NJDA SG4JDA)
    set(_iso ${CMAKE_SOURCE_DIR}/../orig/${v}/${v}.iso)
    if(EXISTS ${_iso})
      add_test(NAME hsdv_${v} COMMAND ${SCON4_PY} -I ${CMAKE_SOURCE_DIR}/tests/hsdv_volcar.py $<TARGET_FILE:hsdv-volcar> ${_iso}
               ${CMAKE_BINARY_DIR}/prueba_hsdv_${v})
    endif()
  endforeach()
endif()
