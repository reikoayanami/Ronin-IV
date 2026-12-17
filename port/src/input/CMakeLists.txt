# RKO (22/10/26 20:27) — T7.3: módulo de entrada del port (docs/f7/mando-uso.md, ADR 006 puntos 9-14).
#   SCON4_ENTRADA_FUENTES  C puro, siempre: fuentes «guion»/«vivo»/«nada», grabación, mandos.ini, conversión a GameCube.
#                          Van DENTRO de libscon4_os.a (port/CMakeLists.txt), junto a pad.c que las llama: así quien enlaza
#                          -lscon4_os a mano (tools/ppcdiff.py, tools/check.sh) sigue enlazando sin cambiar nada.
#   scon4_entrada_sdl      solo con SCON4_SDL=ON: la fuente «vivo» con el SDL3 del sistema y el asistente (scon4-mando).
# Las banderas de directorio del port (-ffp-contract=off, -fwrapv, -fPIC…) valen aquí también: la conversión del mando
# da los mismos enteros en cualquier máquina.
set(SCON4_ENTRADA_FUENTES
    ${CMAKE_CURRENT_SOURCE_DIR}/gcpad.c ${CMAKE_CURRENT_SOURCE_DIR}/mandos.c ${CMAKE_CURRENT_SOURCE_DIR}/guion.c
    ${CMAKE_CURRENT_SOURCE_DIR}/entrada.c # RKO (05/11/26 21:13) — T7.14: fuera pila_host.c (lo sustituye os/gos_host.c)
    ${CMAKE_CURRENT_SOURCE_DIR}/anclada.c # RKO (05/11/26 21:52) — T7.15 (A): tabla de mando anclada (tools/pad/ANCLAS.md)
    PARENT_SCOPE)

if(SCON4_SDL)
  # El SDL3 del sistema (3.4.18 en EtrOS), el mismo que usa aurora con AURORA_SDL3_PROVIDER=system.
  find_package(SDL3 3.2 CONFIG COMPONENTS SDL3-shared)
  if(NOT SDL3_FOUND)
    message(FATAL_ERROR "SCON4_SDL=ON necesita SDL3 (paquete sdl3, con SDL3Config.cmake). Sin mando en vivo: "
                        "-DSCON4_SDL=OFF o el preset linux-gcc-sin-sdl")
  endif()
  # RKO (12/11/26 18:38) — T7.21b (B): + asignacion.c, la máquina de estados de «asignar» (la terminal y el asistente en pantalla)
  add_library(scon4_entrada_sdl STATIC entrada_sdl.c asistente.c asignacion.c)
  target_link_libraries(scon4_entrada_sdl PUBLIC scon4_os SDL3::SDL3) # scon4_os: el módulo sin SDL
  target_compile_definitions(scon4_entrada_sdl PUBLIC SCON4_SDL=1)

  # scon4-mando: el asistente en terminal (lista, ver, asignar, probar); solo SDL3 y el módulo, sin ISO ni juego
  add_executable(scon4-mando scon4_mando.c)
  target_link_libraries(scon4-mando scon4_entrada_sdl)
  set_target_properties(scon4-mando PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
endif()
