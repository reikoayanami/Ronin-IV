# RKO (12/12/26 07:56) — T10.8 (F10, red local): la huella del código para el arranque sincronizado (port/include/red/red.h, RedHuella.codigo).
# Es el hash del ÁRBOL de lo que entra en el binario (no el commit: EtrOS y Windows tienen commits distintos con el mismo código, por los merges y
# el buzón): git rev-parse HEAD:port HEAD:patches HEAD:tools/gen_guest.py, 12 cifras de cada uno, y « sucio» si `git status --porcelain` de esas
# rutas no sale vacío. Sin git, «desconocido» (que en la red nunca casa, salvo con --red-forzar).
# Uso (lo llama port/CMakeLists.txt al configurar y en cada compilación): cmake -DGIT=… -DRAIZ=… -DSAL=…/huella_codigo.c -P huella_codigo.cmake
# Solo reescribe SAL si cambia (así no se vuelve a enlazar scon4-core en cada compilación).
set(h "desconocido")
if(GIT)
  execute_process(COMMAND "${GIT}" -C "${RAIZ}" rev-parse HEAD:port HEAD:patches HEAD:tools/gen_guest.py
                  OUTPUT_VARIABLE arboles RESULT_VARIABLE rc ERROR_QUIET OUTPUT_STRIP_TRAILING_WHITESPACE)
  if(rc EQUAL 0)
    string(REPLACE "\n" ";" arboles "${arboles}")
    list(LENGTH arboles n)
    if(n EQUAL 3)
      list(GET arboles 0 a)
      list(GET arboles 1 b)
      list(GET arboles 2 c)
      string(SUBSTRING "${a}" 0 12 a)
      string(SUBSTRING "${b}" 0 12 b)
      string(SUBSTRING "${c}" 0 12 c)
      set(h "port=${a} patches=${b} gen=${c}")
      execute_process(COMMAND "${GIT}" -C "${RAIZ}" status --porcelain -- port patches tools/gen_guest.py
                      OUTPUT_VARIABLE cambios RESULT_VARIABLE rc2 ERROR_QUIET OUTPUT_STRIP_TRAILING_WHITESPACE)
      if(NOT rc2 EQUAL 0)
        set(h "desconocido")
      elseif(NOT cambios STREQUAL "")
        set(h "${h} sucio")
      endif()
    endif()
  endif()
endif()
set(contenido "/* generado por port/cmake/huella_codigo.cmake (T10.8): no editar */\nconst char scon4_huella_codigo[] = \"${h}\";\n")
set(viejo "")
if(EXISTS "${SAL}")
  file(READ "${SAL}" viejo)
endif()
if(NOT viejo STREQUAL contenido)
  file(WRITE "${SAL}" "${contenido}")
endif()
