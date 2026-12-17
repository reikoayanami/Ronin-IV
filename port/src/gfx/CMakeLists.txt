# RKO (22/10/26 19:18) — T7.2: aurora fijada y la ventana del port. Solo entra con -DSCON4_VENTANA=ON (preset
# linux-gcc-ventana); el preset linux-gcc no lee este fichero ni baja nada. docs/f7/ventana.md, ADR 006 (puntos 2, 3 y 8).
include(FetchContent)
find_package(Git REQUIRED)

# ---- aurora: sin releases, se fija a un commit (el más reciente con sus gx_fifo_tests en verde; ver docs/f7/ventana.md)
set(SCON4_AURORA_SHA 8e356df6ea1882bbcd551d0b913ff4993cfab309) # main del 20/10/26
set(_espejo "${CMAKE_SOURCE_DIR}/../../scon4-mirrors/aurora.git") # ~/Projects/scon4-mirrors (tools/mirrors.sh)
cmake_path(NORMAL_PATH _espejo)
if(EXISTS "${_espejo}/HEAD")
  set(_aurora_repo "${_espejo}")
else()
  set(_aurora_repo "https://github.com/encounter/aurora.git") # alternativa: upstream (mismo SHA)
endif()
set(SCON4_AURORA_REPO "${_aurora_repo}" CACHE STRING "Repositorio de aurora (espejo local o https://github.com/encounter/aurora.git)")

# ---- Dawn precompilado (encounter/dawn), con hash: nada de compilarlo desde fuente
set(SCON4_DAWN_VERSION v20260807.225922)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64)$")
  set(_dawn_paquete dawn-linux-x86_64.tar.gz)
  set(_dawn_sha256 2a4523426ab9b3a8970b4e151c3b005304ad37c2c01bcff80c78fffe486fc768)
# RKO (11/12/26 21:05) — F10 (adelanto de Linux para T10.5-6, ADR 009): Windows x64 con MinGW. El paquete trae Dawn como DLL compilada con MSVC
# (bin/webgpu_dawn.dll + lib/webgpu_dawn.lib, más dxcompiler.dll y dxil.dll): MinGW usa su API en C sin problema; el único símbolo C++ que
# aurora tomaba de la DLL (el constructor de dawn::native::DawnInstanceDescriptor) lo evita patches/aurora/0010. La DLL pide el runtime de
# Visual C++ (MSVCP140, VCRUNTIME140, VCRUNTIME140_1, MSVCP140_ATOMIC_WAIT): para el paquete de T10.8. sha256 = el «digest» de GitHub, comprobado.
# RKO (11/12/26 21:53) — T10.5: CMAKE_SYSTEM_PROCESSOR sale vacío en Windows si falta PROCESSOR_ARCHITECTURE en el entorno (pasa al lanzar
# el bash de MSYS2 desde otro proceso): x64 también por el tamaño del puntero (MinGW de 32 bits daría 4)
elseif(WIN32 AND (CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$" OR (CMAKE_SYSTEM_PROCESSOR STREQUAL "" AND CMAKE_SIZEOF_VOID_P EQUAL 8)))
  set(_dawn_paquete dawn-windows-amd64.tar.gz)
  set(_dawn_sha256 42a7a295c87b2e8a36312e2f84a5823aac63325e8e1d271bc7ced6f83bfb075f)
else()
  message(FATAL_ERROR "SCON4_VENTANA: solo está fijado el Dawn precompilado de linux-x86_64; añade aquí el paquete y "
                      "su sha256 para ${CMAKE_SYSTEM_NAME}/${CMAKE_SYSTEM_PROCESSOR} (https://github.com/encounter/dawn/releases)")
endif()
set(SCON4_DAWN_PAQUETE "" CACHE FILEPATH "Copia local de ${_dawn_paquete} ${SCON4_DAWN_VERSION} (mismo sha256); vacío = bajarlo de GitHub")
if(SCON4_DAWN_PAQUETE)
  if(NOT EXISTS "${SCON4_DAWN_PAQUETE}")
    message(FATAL_ERROR "SCON4_DAWN_PAQUETE=${SCON4_DAWN_PAQUETE} no existe")
  endif()
  if(WIN32) # RKO (11/12/26 21:05) — F10: en Windows la ruta empieza por la unidad (C:/…): file:///C:/…
    # RKO (11/12/26 21:54) — T10.5: con file:///C:/… el paso de descarga de CMake 4.5 busca «/C:/…» y no lo encuentra; la ruta tal cual
    # (URL acepta un fichero local) sí funciona
    set(_dawn_url "${SCON4_DAWN_PAQUETE}")
  else()
    set(_dawn_url "file://${SCON4_DAWN_PAQUETE}")
  endif()
else()
  set(_dawn_url "https://github.com/encounter/dawn/releases/download/${SCON4_DAWN_VERSION}/${_dawn_paquete}")
endif()
# Se declara antes que aurora: en FetchContent gana la primera declaración, así que aurora usa esta (con URL_HASH).
FetchContent_Declare(dawn_prebuilt URL "${_dawn_url}" URL_HASH SHA256=${_dawn_sha256} DOWNLOAD_EXTRACT_TIMESTAMP FALSE)

# ---- opciones de aurora: SDL3 del sistema, Dawn del paquete, sin DVD/CARD/THP/RmlUi/pruebas/ejemplos
set(AURORA_SDL3_PROVIDER system CACHE STRING "" FORCE)
set(AURORA_SDL3_LINKAGE shared CACHE STRING "" FORCE) # el SDL3 del sistema solo trae la compartida
set(AURORA_DAWN_PROVIDER package CACHE STRING "" FORCE)
set(AURORA_DAWN_PACKAGE_URL "${_dawn_url}" CACHE STRING "" FORCE)
foreach(_o AURORA_ENABLE_DVD AURORA_ENABLE_CARD AURORA_ENABLE_THP AURORA_ENABLE_RMLUI AURORA_ENABLE_TESTS AURORA_ENABLE_EXAMPLES)
  set(${_o} OFF CACHE BOOL "" FORCE)
endforeach()

# ---- parches propios (patches/aurora/*.patch), aplicados una vez sobre el SHA
set(_parches "${CMAKE_SOURCE_DIR}/../patches/aurora")
cmake_path(NORMAL_PATH _parches)
file(GLOB _lista_parches "${_parches}/*.patch")
list(SORT _lista_parches)
set(_huella "")
foreach(_p IN LISTS _lista_parches)
  file(SHA256 "${_p}" _h)
  string(APPEND _huella "${_h}")
endforeach()
string(SHA256 _huella "${_huella}")

FetchContent_Declare(aurora
  GIT_REPOSITORY "${SCON4_AURORA_REPO}"
  GIT_TAG ${SCON4_AURORA_SHA}
  GIT_SHALLOW FALSE
  GIT_PROGRESS FALSE
  UPDATE_DISCONNECTED TRUE
  PATCH_COMMAND "${CMAKE_COMMAND}" -DGIT=${GIT_EXECUTABLE} -DPARCHES=${_parches} -DHUELLA=${_huella} -P ${_parches}/aplicar.cmake
  EXCLUDE_FROM_ALL
  SYSTEM)

# Las banderas de directorio del port (-Wall -Wextra -ffp-contract=off -fwrapv -fno-strict-aliasing -fPIC y -no-pie) son
# para el código de consola: aurora no las hereda.
set_directory_properties(PROPERTIES COMPILE_OPTIONS "" LINK_OPTIONS "")
FetchContent_MakeAvailable(aurora)
if(NOT AURORA_DAWN_VERSION STREQUAL SCON4_DAWN_VERSION)
  message(FATAL_ERROR "aurora ${SCON4_AURORA_SHA} pide Dawn ${AURORA_DAWN_VERSION} y aquí está fijado ${SCON4_DAWN_VERSION}: "
                      "actualiza SCON4_DAWN_VERSION y el sha256 (docs/f7/ventana.md, «Actualizar aurora»)")
endif()
# RKO (11/12/26 21:57) — T10.5 (F10): aurora_core pide comsuppw.lib en Windows (la de MSVC para _bstr_t, en lib/system_info.cpp); MinGW no la trae
# y aurora solo construye un _bstr_t desde una cadena ancha (SysAllocString, sin conversión). Fuera, solo con MinGW, sin tocar aurora.
if(MINGW AND TARGET aurora_core)
  foreach(_prop LINK_LIBRARIES INTERFACE_LINK_LIBRARIES)
    get_target_property(_l aurora_core ${_prop})
    if(_l)
      list(REMOVE_ITEM _l comsuppw.lib "$<LINK_ONLY:comsuppw.lib>")
      set_target_properties(aurora_core PROPERTIES ${_prop} "${_l}")
    endif()
  endforeach()
endif()
# RKO (11/12/26 21:57) — T10.5 (F10): en Windows no hay rpath: las DLL del paquete de Dawn (webgpu_dawn, dxcompiler, dxil) van junto a los .exe
# de la build, copiadas al configurar. Las de MSYS2 (SDL3, libstdc++…) salen del PATH del shell UCRT64; el paquete de T10.13 lo junta todo.
if(WIN32)
  FetchContent_GetProperties(dawn_prebuilt SOURCE_DIR _dawn_src) # lo pobló aurora (en su ámbito)
  file(GLOB _dawn_dll "${_dawn_src}/bin/*.dll")
  if(NOT _dawn_dll)
    message(FATAL_ERROR "sin DLL de Dawn en ${_dawn_src}/bin")
  endif()
  file(COPY ${_dawn_dll} DESTINATION ${CMAKE_BINARY_DIR})
endif()
if(NOT TARGET aurora::gx_core)
  message(FATAL_ERROR "aurora sin aurora::gx_core: ¿no se ha aplicado patches/aurora/0001-separar-api-c-de-gx-y-vi.patch?")
endif()

# ---- la ventana del port: C (enganche, limitador, medidas) + un adaptador C++ (aurora)
add_library(scon4_ventana STATIC ventana.c ventana_aurora.cpp backend_aurora.cpp) # RKO (23/10/26 17:26) — T7.5: + backend_aurora
target_compile_options(scon4_ventana PRIVATE -Wall -Wextra)
set_target_properties(scon4_ventana PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
target_include_directories(scon4_ventana PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(scon4_ventana PRIVATE ${aurora_SOURCE_DIR}/lib) # gx/fifo.hpp (cabecera interna de aurora)
# aurora_core ↔ aurora_gx_core se llaman entre sí (estáticas): grupo con repaso, como en las pruebas de aurora.
target_link_libraries(scon4_ventana PRIVATE "$<LINK_GROUP:RESCAN,aurora::core,aurora::gx_core>")
target_link_libraries(scon4_ventana PUBLIC scon4_gx) # RKO (23/10/26 17:26) — T7.5: gxtrad (backend_aurora.cpp)
# RKO (05/11/26 17:48) — T7.14 (B): el bucle real (ventana.c: el diagnóstico de gxfifo y gos_host_call, de scon4_os; ventana_aurora.cpp:
# el host con aurora_comun, que comparte con dffview y hsdview: oculta, capturas en PNG y reloj). aurora_comun.cpp define además
# SDL_ShowWindow para la oculta: entra con ac::iniciar (ventana_aurora.o lo pide), así que en scon4-core tapa al de SDL como en las
# herramientas. scon4_os va detrás en la línea de enlace (CMake la pone tras la biblioteca que la pide).
target_sources(scon4_ventana PRIVATE aurora_comun.cpp)
target_link_libraries(scon4_ventana PRIVATE scon4_os PNG::PNG)
# RKO (11/11/26 14:20) — T7.20 (B): el modo de 59,94 Hz del monitor (monitor.c: hyprctl, guardián y cerrojo) y el ritmo con vsync atado al
# vblank (vblank.c: DRM de solo lectura). C del host; solo Linux/POSIX como el resto de la ventana.
if(WIN32) # RKO (11/12/26 21:56) — T10.5 (F10): en Windows, monitor_win32.c (no cambia el modo; monitor.c es de Hyprland: hyprctl, fork, sockets)
  target_sources(scon4_ventana PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../win32/monitor_win32.c vblank.c)
else()
  target_sources(scon4_ventana PRIVATE monitor.c vblank.c)
endif()
target_link_libraries(scon4_ventana PRIVATE m)
# RKO (11/11/26 19:54) — T7.21a (B): la capa de interfaz sobre la imagen (sobre.h; interfaz.cpp: el marco, las tarjetas del mando, la pausa con
# imagen, los atajos de las capas). Con SDL3 usa entrada_sdl (tarjetas, atajos, pausa) y el visor 2D (capas y colores): scon4_visor
# (port/CMakeLists.txt, más abajo: CMake resuelve el nombre al generar) trae scon4_entrada_sdl. ImGui es el de aurora (llega con
# aurora::core). Sin SDL3 no hay fuente «vivo» ni visor (visor_sobre.cpp y visor_paneles.cpp tampoco entran): interfaz.cpp no los llama.
# RKO (11/11/26 20:24) — T7.21a (B): fuera sobre_vacios.c (las definiciones vacías de vs_*/vp_*/ss_* mientras A y C no tenían su parte).
target_sources(scon4_ventana PRIVATE interfaz.cpp)
target_sources(scon4_ventana PRIVATE red_pantalla.cpp) # RKO (12/12/26 12:49) — T10.10: las pantallas de la partida en red (ventana.h)
# RKO (12/11/26 18:47) — T7.21b (C): las opciones del entrenamiento (entreno.h; entreno_opciones.cpp de A): las leen interfaz.cpp, visor_sobre.cpp y visor_paneles.cpp
target_sources(scon4_ventana PRIVATE entreno_opciones.cpp)
# RKO (15/11/26 12:25) — T8.3b (A): el idioma de la interfaz (textos.h; textos.cpp con el catálogo textos_a.inc de A y textos_b.inc de B): C++
# estándar, en una biblioteca propia para que la enlacen tal cual scon4_ventana y las pruebas (entreno_opciones.cpp fija el idioma al cargar).
# «textos»: el catálogo entero en las dos lenguas (sin huecos, mismos formatos, sin español en el inglés). Carpeta: prueba_textos/
# (deja catalogo.tsv para build/t83b/a/comprobar.py).
add_library(scon4_textos STATIC textos.cpp)
set_target_properties(scon4_textos PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON POSITION_INDEPENDENT_CODE ON)
target_compile_options(scon4_textos PRIVATE -Wall -Wextra)
target_include_directories(scon4_textos PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(scon4_ventana PRIVATE scon4_textos)
add_executable(test_textos ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/test_textos.cpp)
set_target_properties(test_textos PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
target_compile_options(test_textos PRIVATE -Wall -Wextra)
target_link_libraries(test_textos PRIVATE scon4_textos)
add_test(NAME textos COMMAND test_textos ${CMAKE_BINARY_DIR}/prueba_textos)
# RKO (15/11/26 12:14) — T8.3b (B): el color temático de las ventanas del port (tema.h; tema.cpp: gris = lo de antes y seis colores). C++ estándar
# como textos.cpp: va en la misma biblioteca de presentación (la enlazan scon4_ventana y las pruebas del menú). «tema»: gris = las
# constantes de antes y StyleColorsDark valor a valor, contraste WCAG ≥ 4,5:1 de los siete, claves del INI.
target_sources(scon4_textos PRIVATE tema.cpp)
add_executable(test_tema ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/test_tema.cpp)
set_target_properties(test_tema PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
target_compile_options(test_tema PRIVATE -Wall -Wextra)
target_link_libraries(test_tema PRIVATE scon4_textos)
add_test(NAME tema COMMAND test_tema)
if(SCON4_SDL)
  target_compile_definitions(scon4_ventana PRIVATE SCON4_SDL=1)
  target_link_libraries(scon4_ventana PRIVATE scon4_visor)
endif()

# RKO (23/10/26 17:26) — T7.5: pruebas del traductor con aurora.
# gxtrad_aurora: los bytes de gxtrad por el procesador de órdenes de aurora de verdad, sin ventana ni GPU, como sus
# gx_fifo_tests: se compilan del árbol fijado su FIFO, su procesador, sus registros y los stubs de render de sus pruebas
# (tests/gx_test_stubs.cpp, MIT). Falla con un FATAL de aurora (aborta), con cualquier error suyo ([3] o [4] en la salida) y
# con los avisos que solo saldrían por un fallo del traductor (CALL_DL anidado, copia de pantalla). Los avisos por valores de
# registro que el hardware no tiene (formato de píxel 6-7 de PE, subtipo 3 de cmode1), que el fuzz puede generar, no cuentan.
# backend_aurora_enlace: que gx_backend_aurora enlaza con aurora entera (no se llama: hace falta la ventana, T7.14).
set(_aurora_cp
  ${aurora_SOURCE_DIR}/lib/gx/fifo.cpp
  ${aurora_SOURCE_DIR}/lib/gx/command_processor.cpp
  ${aurora_SOURCE_DIR}/lib/gx/readback.cpp
  ${aurora_SOURCE_DIR}/lib/gx/regs.cpp
  ${aurora_SOURCE_DIR}/lib/gx/gx_shared.cpp
  ${aurora_SOURCE_DIR}/lib/gx/attr_fmt.cpp
  ${aurora_SOURCE_DIR}/lib/gfx/readback/readback.cpp
  ${aurora_SOURCE_DIR}/lib/thread.cpp
  ${aurora_SOURCE_DIR}/tests/gx_test_stubs.cpp)
add_executable(test_gxtrad_aurora ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/test_gxtrad_aurora.cpp ${_aurora_cp})
set_target_properties(test_gxtrad_aurora PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
target_include_directories(test_gxtrad_aurora PRIVATE ${aurora_SOURCE_DIR}/include ${aurora_SOURCE_DIR}/lib
                           ${aurora_SOURCE_DIR}/lib/dolphin/gx ${CMAKE_CURRENT_SOURCE_DIR}/../../tests)
target_compile_definitions(test_gxtrad_aurora PRIVATE AURORA TARGET_PC=1)
target_link_libraries(test_gxtrad_aurora PRIVATE scon4_gx fmt::fmt xxHash::xxhash absl::flat_hash_map absl::btree
                      dawn::dawncpp_headers Tracy::TracyClient SDL3::SDL3)
add_test(NAME gxtrad_aurora COMMAND ${CMAKE_COMMAND} -DRAIZ=${CMAKE_SOURCE_DIR}/.. -DDIR=${CMAKE_BINARY_DIR}/prueba_gxtrad_aurora
         -DPRUEBA=$<TARGET_FILE:test_gxtrad_aurora> -P ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/gxtrad_aurora.cmake)
set_tests_properties(gxtrad_aurora PROPERTIES FAIL_REGULAR_EXPRESSION
                     "\\[[34]\\] aurora;Ignoring nested GX_CMD_CALL_DL;display copy is not implemented")

add_executable(test_backend_aurora_enlace ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/test_backend_aurora_enlace.c)
target_link_libraries(test_backend_aurora_enlace PRIVATE scon4_ventana)
add_test(NAME backend_aurora_enlace COMMAND test_backend_aurora_enlace)
if(WIN32) # RKO (11/12/26 22:13) — T10.6 (F10): el .exe está en src/gfx y las DLL de Dawn junto a los de la raíz de la build (sin rpath en Windows)
  set_tests_properties(backend_aurora_enlace PROPERTIES ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:${CMAKE_BINARY_DIR}")
endif()

# RKO (11/11/26 14:20) — T7.20 (B): monitor_hyprctl: el modo del monitor con el hyprctl FALSO (tests/hyprctl_falso.py: nunca toca Hyprland ni el
# monitor), la restauración por cada camino (exit, error, SIGINT, SIGTERM, SIGKILL, abort, kill -9 del guardián…), los fallos y el
# cerrojo; y el núcleo del ritmo con vsync (vb_decidir). Sin aurora ni ventana. Carpeta de trabajo: prueba_monitor/ en la build.
if(NOT WIN32) # RKO (11/12/26 21:56) — T10.5: la prueba es del monitor.c de Hyprland (hyprctl falso, fork, señales)
  add_executable(test_monitor ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/test_monitor.c monitor.c vblank.c)
  target_include_directories(test_monitor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
  target_link_libraries(test_monitor PRIVATE m)
  add_test(NAME monitor_hyprctl COMMAND test_monitor ${CMAKE_BINARY_DIR}/prueba_monitor ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/hyprctl_falso.py)
  set_tests_properties(monitor_hyprctl PROPERTIES TIMEOUT 120)
endif()

# RKO (23/10/26 18:39) — T7.6: dffview, el visor de FIFO logs de Dolphin (.dff) con aurora (dffview.cpp; docs/f7/imagen.md §4.1).
# No es ctest: abre una ventana y las grabaciones del usuario (build/t76/*.dff) no se versionan. Usa cabeceras internas de
# aurora (gx/fifo.hpp, gx/readback.hpp, gfx/readback/readback.hpp, window.hpp) y libpng para las capturas.
add_executable(dffview dffview.cpp)
set_target_properties(dffview PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
target_compile_options(dffview PRIVATE -Wall -Wextra)
target_include_directories(dffview SYSTEM PRIVATE ${aurora_SOURCE_DIR}/lib) # sus avisos no son nuestros
target_link_libraries(dffview PRIVATE scon4_gx "$<LINK_GROUP:RESCAN,aurora::core,aurora::gx_core>" PNG::PNG)
target_sources(dffview PRIVATE aurora_comun.cpp) # RKO (05/11/26 14:38) — T7.13 (B): lo común con hsdview (oculta, capturas, reloj)

# RKO (05/11/26 14:38) — T7.13 (B): hsdview, el spike de ADR 006 (contrato port/src/hsdview/hsdv.h; docs/f7/imagen.md §4.2). El lado del
# juego es la biblioteca scon4_hsdv (port/src/hsdview, trae el juego entero) y este, el del host: aurora, ImGui y los lotes sin
# ventana visible (hsdview.cpp + aurora_comun.cpp, que comparte con dffview). Como scon4-core con ventana: -no-pie (las
# direcciones del DOL son absolutas; este directorio vacía las banderas del port), y -rdynamic llega del juego (scon4_gen), así
# que el mapa deja srand local y --exclude-libs saca aurora, Dawn e imgui de la tabla dinámica (docs/f7/ventana.md §6). No es
# ctest: abre una ventana y lee la ISO.
add_executable(hsdview hsdview.cpp aurora_comun.cpp)
set_target_properties(hsdview PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
target_compile_options(hsdview PRIVATE -Wall -Wextra)
target_include_directories(hsdview PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../hsdview)
target_include_directories(hsdview SYSTEM PRIVATE ${aurora_SOURCE_DIR}/lib) # sus avisos no son nuestros
target_link_libraries(hsdview PRIVATE scon4_hsdv scon4_gx "$<LINK_GROUP:RESCAN,aurora::core,aurora::gx_core>" PNG::PNG)
target_link_options(hsdview PRIVATE -no-pie
  "LINKER:--exclude-libs,libwebgpu_dawn.a:libaurora_core.a:libaurora_gx_core.a:libimgui.a:libimgui_backends.a:libxxhash.a:libTracyClient.a"
  "LINKER:--version-script=${CMAKE_CURRENT_SOURCE_DIR}/scon4-core-ventana.map")
set_property(TARGET hsdview APPEND PROPERTY LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/scon4-core-ventana.map)

# RKO (11/11/26 19:48) — T7.21a (C): lo que ImGui pinta SOBRE la imagen, por software (sobre.h; sobre_soft.cpp: ss_componer, ss_guardar…), para
# probarlo con la ventana oculta, donde aurora no pinta ImGui. «sobre_soft»: el rasterizador con figuras conocidas (rectángulos,
# mezcla, aristas compartidas, círculo, degradado, recorte, texto frente al atlas, una ventana de ImGui, guardar y componer después,
# PNG de ida y vuelta), con un contexto de ImGui hecho a mano: sin GPU, sin ventana y sin aurora. Carpeta: prueba_sobre_soft/.
target_sources(scon4_ventana PRIVATE sobre_soft.cpp)
add_executable(test_sobre_soft ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/test_sobre_soft.cpp sobre_soft.cpp)
set_target_properties(test_sobre_soft PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
target_compile_options(test_sobre_soft PRIVATE -Wall -Wextra)
target_include_directories(test_sobre_soft PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/../../include)
target_link_libraries(test_sobre_soft PRIVATE imgui PNG::PNG)
target_link_libraries(test_sobre_soft PRIVATE scon4_textos) # RKO (15/11/26 12:25) — T8.3b (A): tx()
add_test(NAME sobre_soft COMMAND test_sobre_soft ${CMAKE_BINARY_DIR}/prueba_sobre_soft)
# RKO (11/11/26 20:00) — T7.21a (C): el panel de estado y frame data y el historial de entrada sobre la imagen (visor_paneles.cpp: vp_logico, vp_dibujar),
# con los datos y la lógica del visor 2D (scon4_visor: solo con SDL3, como la capa de B). «visor_paneles»: las cifras frente a
# visor2d_panel en un escenario sintético, el sitio de cada cosa (franjas, sobre la imagen, tarjetas, 4 jugadores) y las capas, con
# ImGui a mano y sobre_soft: sin juego, sin GPU y sin ventana. Carpeta: prueba_visor_paneles/ (deja PNG de muestra).
if(SCON4_SDL)
  target_sources(scon4_ventana PRIVATE visor_paneles.cpp)
  # RKO (12/11/26 18:41) — T7.21b (C): con entreno_opciones.cpp (visor_*.cpp leen eo_opciones(); las pruebas las cambian con eo_mutables())
  add_executable(test_visor_paneles ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/test_visor_paneles.cpp visor_paneles.cpp sobre_soft.cpp entreno_opciones.cpp)
  set_target_properties(test_visor_paneles PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
  target_compile_options(test_visor_paneles PRIVATE -Wall -Wextra)
  target_include_directories(test_visor_paneles PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/../../include)
  target_link_libraries(test_visor_paneles PRIVATE scon4_visor imgui PNG::PNG)
target_link_libraries(test_visor_paneles PRIVATE scon4_textos) # RKO (15/11/26 12:25) — T8.3b (A): tx()
  add_test(NAME visor_paneles COMMAND test_visor_paneles ${CMAKE_BINARY_DIR}/prueba_visor_paneles)
endif()
# RKO (11/11/26 20:04) — T7.21a (A): las cajas de golpe y las esferas de recepción sobre la imagen (visor_sobre.cpp: vs_cierre, vs_dibujar, vs_proyectar),
# con los criterios y los colores del visor 2D (scon4_visor: solo con SDL3, como la capa de B y los paneles de C). «visor_sobre»: la
# instantánea que va con cada imagen, la cámara (vista del CObj de una RAM sintética, proyección del traductor) y el dibujo (sitio,
# tamaño, colores, recorte), con ImGui a mano: sin juego, sin GPU y sin ventana. Carpeta: prueba_visor_sobre/ (deja muestra.png).
if(SCON4_SDL)
  target_sources(scon4_ventana PRIVATE visor_sobre.cpp)
  # RKO (12/11/26 18:41) — T7.21b (C): con entreno_opciones.cpp (visor_*.cpp leen eo_opciones(); las pruebas las cambian con eo_mutables())
  add_executable(test_visor_sobre ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/test_visor_sobre.cpp visor_sobre.cpp sobre_soft.cpp entreno_opciones.cpp)
  set_target_properties(test_visor_sobre PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
  target_compile_options(test_visor_sobre PRIVATE -Wall -Wextra)
  target_include_directories(test_visor_sobre PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/../../include)
  target_link_libraries(test_visor_sobre PRIVATE scon4_visor imgui PNG::PNG)
target_link_libraries(test_visor_sobre PRIVATE scon4_textos) # RKO (15/11/26 12:25) — T8.3b (A): tx()
  add_test(NAME visor_sobre COMMAND test_visor_sobre ${CMAKE_BINARY_DIR}/prueba_visor_sobre)
endif()
# RKO (12/11/26 18:47) — T7.21b (B): el asistente de asignar botones en pantalla (entreno_asistente.cpp: ea_*, la pestaña «Mandos» del menú de
# entrenamiento; la máquina de estados es la de scon4-mando, src/input/asignacion.c). Sin SDL3, ea_* vacías. «entreno_asistente»: con
# un mando virtual de SDL por la pausa de verdad de entrada_sdl (guion SCON4_MANDO_ATAJOS, un menú mínimo que aloja la pestaña), asigna
# un perfil entero desde la pantalla, lo compara con el que escribe `scon4-mando asignar --virtual` con las mismas pulsaciones,
# comprueba la recarga en caliente (el «juego» recibe lo nuevo), saltar, deshacer, descartar y cancelar, y compone una imagen por paso
# (ImGui a mano y sobre_soft: sin juego, sin GPU y sin ventana). Carpeta: prueba_entreno_asistente/.
target_sources(scon4_ventana PRIVATE entreno_asistente.cpp)
if(SCON4_SDL)
  add_executable(test_entreno_asistente ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/test_entreno_asistente.cpp entreno_asistente.cpp sobre_soft.cpp)
  set_target_properties(test_entreno_asistente PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
  target_compile_options(test_entreno_asistente PRIVATE -Wall -Wextra)
  target_compile_definitions(test_entreno_asistente PRIVATE SCON4_SDL=1)
  target_include_directories(test_entreno_asistente PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/../../include)
  target_link_libraries(test_entreno_asistente PRIVATE scon4_entrada_sdl imgui PNG::PNG)
target_link_libraries(test_entreno_asistente PRIVATE scon4_textos) # RKO (15/11/26 12:25) — T8.3b (A): tx()
  add_test(NAME entreno_asistente COMMAND test_entreno_asistente ${CMAKE_BINARY_DIR}/prueba_entreno_asistente $<TARGET_FILE:scon4-mando>)
endif()
# RKO (12/11/26 18:50) — T7.21b (A): el menú de entrenamiento (entreno_menu.cpp: em_*, en la pausa del port; entreno.h) y sus opciones
# (entreno_opciones.cpp: eo_*, entreno.ini; ya en scon4_ventana por C). «entreno_opciones»: valores por defecto, lectura, escritura
# que conserva el fichero, fuera de rango y la precedencia del entorno (solo C++ estándar; carpeta prueba_entreno_opciones/).
# «entreno_menu»: la navegación con el mando, las pestañas, guardar al cerrar y el sitio de la ventana, con ImGui a mano y el
# asistente de pega (sin SDL, sin GPU y sin ventana; carpeta prueba_entreno_menu/, deja menu_*.png para mirarlas).
target_sources(scon4_ventana PRIVATE entreno_menu.cpp)
target_link_libraries(scon4_ventana PRIVATE scon4_audio) # RKO (15/11/26 08:24) — T8.3 (B): la pestaña Sonido llama a au_volumen, au_silencio y au_sin_hueco
add_executable(test_entreno_opciones ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/test_entreno_opciones.cpp entreno_opciones.cpp)
set_target_properties(test_entreno_opciones PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
target_compile_options(test_entreno_opciones PRIVATE -Wall -Wextra)
target_include_directories(test_entreno_opciones PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(test_entreno_opciones PRIVATE scon4_textos) # RKO (15/11/26 12:25) — T8.3b (A): eo_cargar fija el idioma (tx_idioma)
add_test(NAME entreno_opciones COMMAND test_entreno_opciones ${CMAKE_BINARY_DIR}/prueba_entreno_opciones)
add_executable(test_entreno_menu ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/test_entreno_menu.cpp entreno_menu.cpp entreno_opciones.cpp sobre_soft.cpp)
set_target_properties(test_entreno_menu PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
target_compile_options(test_entreno_menu PRIVATE -Wall -Wextra)
target_include_directories(test_entreno_menu PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/../../include)
target_link_libraries(test_entreno_menu PRIVATE imgui PNG::PNG)
target_link_libraries(test_entreno_menu PRIVATE scon4_textos) # RKO (15/11/26 12:25) — T8.3b (A): tx()
add_test(NAME entreno_menu COMMAND test_entreno_menu ${CMAKE_BINARY_DIR}/prueba_entreno_menu)
# RKO (24/11/26 19:24) — T8.27 (A): «menu_mando_*»: «Salir del port» desde el mando con el menú de verdad (em_*) por la pausa de verdad de entrada_sdl y un
# mando virtual de SDL que pulsa como una persona (tests/test_menu_mando.cpp; sin ventana, sin GPU, sin ImGui). Un proceso por modo (salir es exit).
if(SCON4_SDL)
  add_executable(test_menu_mando ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/test_menu_mando.cpp entreno_menu.cpp entreno_opciones.cpp)
  set_target_properties(test_menu_mando PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
  target_compile_options(test_menu_mando PRIVATE -Wall -Wextra)
  target_include_directories(test_menu_mando PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/../../include)
  target_link_libraries(test_menu_mando PRIVATE scon4_entrada_sdl imgui scon4_textos)
  foreach(m fila fila_vuelta fila_no mantener mantener_no corto mantener_menu) # RKO (24/11/26 19:33) — T8.27 (A): los modos de tests/test_menu_mando.cpp
    add_test(NAME menu_mando_${m} COMMAND test_menu_mando ${CMAKE_BINARY_DIR}/prueba_menu_mando ${m})
    set_tests_properties(menu_mando_${m} PROPERTIES TIMEOUT 60)
  endforeach()
endif()
# RKO (13/11/26 20:56) — T7.24a (B): los marcos decorativos de las bandas (marcos.h; marcos.cpp: el de serie generado, los PNG de la carpeta, dónde
# están las bandas y su estado sin parpadeo; lo engancha interfaz.cpp). «marcos»: los patrones (deterministas, oscuros), PNG de ida y
# vuelta (gris, paleta, RGBA, dañado), la geometría de las bandas, el estado MENÚ ↔ escena y el dibujo compuesto con sobre_soft (las
# texturas de ImGui que no son el atlas: ss_textura), con ImGui a mano: sin GPU, sin ventana y sin aurora. Carpeta: prueba_marcos/
# (deja marco_*.png para mirarlas). «test_marcos --ejemplo RUTA» escribe el marco de ejemplo (asanoha) de la sesión.
target_sources(scon4_ventana PRIVATE marcos.cpp)
add_executable(test_marcos ${CMAKE_CURRENT_SOURCE_DIR}/../../tests/test_marcos.cpp marcos.cpp sobre_soft.cpp entreno_opciones.cpp)
set_target_properties(test_marcos PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
target_compile_options(test_marcos PRIVATE -Wall -Wextra)
target_include_directories(test_marcos PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/../../include)
target_link_libraries(test_marcos PRIVATE imgui PNG::PNG)
target_link_libraries(test_marcos PRIVATE scon4_textos) # RKO (15/11/26 12:25) — T8.3b (A): tx()
add_test(NAME marcos COMMAND test_marcos ${CMAKE_BINARY_DIR}/prueba_marcos)
