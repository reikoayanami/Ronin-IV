# RKO (23/10/26 17:32) — T7.5: ctest gxtrad_aurora. Genera el corpus del oráculo de gxdec (tools/gxfifo/corpus.py DIR) y ejecuta
# test_gxtrad_aurora DIR: la FIFO completa, el fuzz y cada caso del corpus, traducidos por gxtrad y procesados por aurora.
# Variables: RAIZ (raíz del repo), DIR (carpeta del corpus, dentro del binary dir) y PRUEBA (ruta de test_gxtrad_aurora).
# La salida de la prueba pasa tal cual: el FAIL_REGULAR_EXPRESSION del test (src/gfx/CMakeLists.txt) la mira entera.
foreach(v RAIZ DIR PRUEBA)
  if(NOT DEFINED ${v})
    message(FATAL_ERROR "gxtrad_aurora: falta -D${v}=…")
  endif()
endforeach()
file(MAKE_DIRECTORY ${DIR})
execute_process(COMMAND python3 ${RAIZ}/tools/gxfifo/corpus.py ${DIR} RESULT_VARIABLE rc OUTPUT_QUIET)
if(NOT rc EQUAL 0)
  message(FATAL_ERROR "gxtrad_aurora: tools/gxfifo/corpus.py salió con ${rc}")
endif()
execute_process(COMMAND ${PRUEBA} ${DIR} RESULT_VARIABLE rc)
if(NOT rc EQUAL 0)
  message(FATAL_ERROR "gxtrad_aurora: test_gxtrad_aurora salió con ${rc}")
endif()
