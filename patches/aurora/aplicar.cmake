# RKO (22/10/26 19:12) — T7.2: aplica los parches de patches/aurora/*.patch (en orden) al árbol de aurora que baja
# FetchContent. Es el PATCH_COMMAND de port/src/gfx/CMakeLists.txt; idempotente: un parche que ya está aplicado (se
# puede quitar con `git apply --reverse`) se salta.
# Uso: cmake -DGIT=<git> -DPARCHES=<dir> [-DHUELLA=<sha256 de los parches>] -P aplicar.cmake   (cwd = árbol de aurora)
# HUELLA solo sirve para que ExternalProject vuelva a lanzar este paso cuando cambian los parches. Si un parche cambia
# después de aplicado, no se puede deshacer aquí: hay que volver a bajar aurora (ver docs/f7/ventana.md, «Actualizar»).
if(NOT GIT OR NOT PARCHES)
  message(FATAL_ERROR "aplicar.cmake: faltan -DGIT y -DPARCHES")
endif()
file(GLOB parches "${PARCHES}/*.patch")
list(SORT parches)
# RKO (05/11/26 19:39) — T7.14 (B): los parches son una serie y uno puede tocar lo que otro crea (el 0002 cambia
# lib/gx/gx_shared.cpp, que crea el 0001): con todos aplicados, el `--reverse --check` del 0001 ya no pasa y se intentaba
# aplicarlo otra vez. Ahora se busca desde el último el primero que se puede deshacer: ese y todos los anteriores están
# aplicados; se aplican solo los que van detrás.
list(LENGTH parches n_parches)
set(hechos 0)
set(i ${n_parches})
while(i GREATER 0)
  math(EXPR j "${i} - 1")
  list(GET parches ${j} p)
  execute_process(COMMAND "${GIT}" apply --reverse --check "${p}" RESULT_VARIABLE ya OUTPUT_QUIET ERROR_QUIET)
  if(ya EQUAL 0)
    set(hechos ${i})
    break()
  endif()
  set(i ${j})
endwhile()
set(k 0)
foreach(p IN LISTS parches)
  get_filename_component(nombre "${p}" NAME)
  math(EXPR k "${k} + 1")
  if(k LESS_EQUAL hechos)
    message(STATUS "aurora: ${nombre} ya estaba aplicado")
    continue()
  endif()
  execute_process(COMMAND "${GIT}" apply --whitespace=nowarn "${p}" RESULT_VARIABLE rc ERROR_VARIABLE err)
  if(NOT rc EQUAL 0)
    message(FATAL_ERROR "aurora: ${nombre} no se aplica (¿otro SHA, o un parche cambiado sobre un árbol ya parcheado?):\n${err}"
                        "Vuelve a bajar aurora: borra el directorio _deps/aurora-* de la build y configura de nuevo.")
  endif()
  message(STATUS "aurora: aplicado ${nombre}")
endforeach()
