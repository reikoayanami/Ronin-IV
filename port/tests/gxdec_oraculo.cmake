# RKO (23/10/26 16:57) — T7.5: ctest gxdec_oraculo. Genera el corpus de FIFO del oráculo independiente en Python
# (tools/gxfifo/corpus.py DIR) y compara su texto canónico con el de gxdec_volcar (tools/gxfifo.py comparar DIR VOLCAR; rc 0 si
# todo igual). Variables: RAIZ (raíz del repo), DIR (carpeta del corpus, dentro del binary dir) y VOLCAR (ruta de gxdec_volcar).
foreach(v RAIZ DIR VOLCAR)
  if(NOT DEFINED ${v})
    message(FATAL_ERROR "gxdec_oraculo: falta -D${v}=…")
  endif()
endforeach()
file(MAKE_DIRECTORY ${DIR})
execute_process(COMMAND python3 ${RAIZ}/tools/gxfifo/corpus.py ${DIR} RESULT_VARIABLE rc)
if(NOT rc EQUAL 0)
  message(FATAL_ERROR "gxdec_oraculo: tools/gxfifo/corpus.py salió con ${rc}")
endif()
execute_process(COMMAND python3 ${RAIZ}/tools/gxfifo.py comparar ${DIR} ${VOLCAR} RESULT_VARIABLE rc)
if(NOT rc EQUAL 0)
  message(FATAL_ERROR "gxdec_oraculo: tools/gxfifo.py comparar salió con ${rc}")
endif()
