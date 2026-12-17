# RKO (23/10/26 17:33) — T7.5: ctest gxtrad. Genera el corpus del oráculo de gxdec (tools/gxfifo/corpus.py DIR) y ejecuta
# test_gxtrad DIR: la FIFO completa, el fuzz y cada caso del corpus, traducidos por gxtrad y recorridos con las reglas de aurora.
# Variables: RAIZ (raíz del repo), DIR (carpeta del corpus, dentro del binary dir) y PRUEBA (ruta de test_gxtrad).
foreach(v RAIZ DIR PRUEBA)
  if(NOT DEFINED ${v})
    message(FATAL_ERROR "gxtrad: falta -D${v}=…")
  endif()
endforeach()
file(MAKE_DIRECTORY ${DIR})
execute_process(COMMAND python3 ${RAIZ}/tools/gxfifo/corpus.py ${DIR} RESULT_VARIABLE rc OUTPUT_QUIET)
if(NOT rc EQUAL 0)
  message(FATAL_ERROR "gxtrad: tools/gxfifo/corpus.py salió con ${rc}")
endif()
execute_process(COMMAND ${PRUEBA} ${DIR} RESULT_VARIABLE rc)
if(NOT rc EQUAL 0)
  message(FATAL_ERROR "gxtrad: test_gxtrad salió con ${rc}")
endif()
