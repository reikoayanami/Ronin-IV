# RKO (11/12/26 18:47) — T10.1 (F10, ADR 009): Windows 10 x64 con MinGW-w64 (MSYS2 UCRT64). Solo en WIN32; en los demás presets, nada.
# Las cabeceras de compat/ ya van por delante en todo el árbol (port/CMakeLists.txt, arriba).
if(WIN32)
  # lo de POSIX que falta (pread, realpath, rename, mmap anónimo, mprotect, sigaction, backtrace): biblioteca propia que se enlaza en TODOS
  # los ejecutables del árbol (también las pruebas que no usan scon4_guest: iso_fs.c usa pread, vita_opciones.c rename). Se añade al final
  # de la configuración (DEFER), cuando ya existen todos los objetivos.
  add_library(scon4_win32 STATIC plat_win32.c)
  target_link_libraries(scon4_guest INTERFACE scon4_win32)  # detrás de scon4_guest en la línea de enlace (guestmem.c usa mmap)
  function(scon4_win32_enlazar dir)
    get_property(_ts DIRECTORY ${dir} PROPERTY BUILDSYSTEM_TARGETS)
    foreach(_t IN LISTS _ts)
      get_target_property(_tipo ${_t} TYPE)
      get_target_property(_sin ${_t} SCON4_SIN_WIN32)  # RKO (17/12/26 10:08) — T10.13a: menos el lanzador (scon4.exe), que no es del port
      if(_tipo STREQUAL "EXECUTABLE" AND NOT _sin)
        set_property(TARGET ${_t} APPEND PROPERTY LINK_LIBRARIES scon4_win32 scon4_win32_bin)  # sin firma: hay objetivos con la «plain»
      endif()
    endforeach()
    get_property(_subs DIRECTORY ${dir} PROPERTY SUBDIRECTORIES)
    foreach(_s IN LISTS _subs)
      scon4_win32_enlazar(${_s})
    endforeach()
  endfunction()
  cmake_language(DEFER DIRECTORY ${PROJECT_SOURCE_DIR} CALL scon4_win32_enlazar ${PROJECT_SOURCE_DIR})
  # RKO (11/12/26 19:48) — T10.3: estado_host (tools/estado_host.py) lee la tabla de símbolos ELF de los .o (objdump -t, bandera O, .tbss…);
  # aquí los objetos son COFF (.obj). Lo que audita, las variables estáticas del port, sale de los fuentes comunes y ya lo comprueba
  # Linux: en Windows, desactivadas (no borradas). Si algún día hace falta aquí, portar el lector a COFF (ADR 009).
  cmake_language(DEFER DIRECTORY ${PROJECT_SOURCE_DIR} CALL set_tests_properties estado_host estado_host_py PROPERTIES DISABLED TRUE)
  # RKO (11/12/26 20:41) — T10.4 (buzón 20261211-2010 §5): dolsyms y dolsyms_game (tools/check_dolsyms.py) leen con nm las variables del DOL
  # de un ELF; en el .exe salen «0 variables del DOL en el binario» y pasan sin mirar nada. Desactivadas, sin portar: en PE las variables
  # vienen de los PROVIDE de dolsyms.ld (solo definen lo que nadie define) y el lockstep las cubre.
  cmake_language(DEFER DIRECTORY ${PROJECT_SOURCE_DIR} CALL set_tests_properties dolsyms dolsyms_game PROPERTIES DISABLED TRUE)
  # -rdynamic (scon4_gen, para que UNIMPL nombre a quien llama con dladdr) no existe en el gcc de MinGW: fuera, como en la Vita. dladdr
  # dice que no sabe (compat/dlfcn.h) y guestfn.c cae a gfn_cercana.
  get_target_property(_gen_lo scon4_gen INTERFACE_LINK_OPTIONS)
  list(REMOVE_ITEM _gen_lo -rdynamic)
  # RKO (11/12/26 19:40) — T10.3: gen/dolsyms.ld, al FINAL de la línea de enlace y no delante (scon4_gen lo pone entre las opciones). ld evalúa
  # las asignaciones de un script cuando lo lee, antes de mirar las bibliotecas que van detrás: con el script delante, el PROVIDE de cada
  # función portada que vive en una biblioteca (CARDInit, en card_bios.o de scon4_os) ya ataba al stub las llamadas del juego
  # (reinicio_escenario: «UNIMPL CARDInit»; en Linux, 10 UNIMPL y aquí 12). Al final, después de scon4_win32, lo último que enlaza todo
  # ejecutable, solo quedan para el PROVIDE las que nadie define. fntable.o (gstub_*) lo saca --undefined=gfn_table, desde el principio.
  list(REMOVE_ITEM _gen_lo ${GEN}/dolsyms.ld)
  list(APPEND _gen_lo -Wl,--undefined=gfn_table)
  set_target_properties(scon4_gen PROPERTIES INTERFACE_LINK_OPTIONS "${_gen_lo}")
  target_link_libraries(scon4_win32 INTERFACE ${GEN}/dolsyms.ld)
  # y los que lo piden por su cuenta (scon4-core, hsdv-volcar)
  foreach(_t scon4-core hsdv-volcar)
    if(TARGET ${_t})
      get_target_property(_lo ${_t} LINK_OPTIONS)
      if(_lo)
        list(REMOVE_ITEM _lo -rdynamic)
        set_target_properties(${_t} PROPERTIES LINK_OPTIONS "${_lo}")
      endif()
    endif()
  endforeach()
  # RKO (11/12/26 19:17) — T10.2: open/fopen en modo binario en todo el programa (_set_fmode en arranque_win32.c), como en Linux, y el temporizador a 1 ms. En T10.1 se
  # enlazaba binmode.o de MinGW, pero con la UCRT no hace nada. Biblioteca OBJECT: su objeto entra en cada ejecutable (con scon4_win32, en scon4_win32_enlazar).
  # RKO (11/12/26 22:15) — T10.6: y el manifiesto con activeCodePage=UTF-8 (scon4.manifest, por scon4_utf8.rc): argv, rutas y entorno en UTF-8
  enable_language(RC)
  add_library(scon4_win32_bin OBJECT arranque_win32.c scon4_utf8.rc)
  set_property(SOURCE scon4_utf8.rc APPEND PROPERTY OBJECT_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/scon4.manifest)
  target_link_libraries(scon4_win32_bin INTERFACE winmm)  # timeBeginPeriod
  # RKO (11/12/26 18:47) — T10.1: base de imagen FIJA (sin ASLR). Las variables del DOL y los stubs UNIMPL que nadie sustituye salen de los
  # PROVIDE de gen/dolsyms.ld (tools/gen_guest.py --coff): en PE son símbolos ABSOLUTOS, sin reubicación de base. Con ASLR, .refptr.<n> y
  # gfn_table guardarían la dirección del enlace y no la de carga (lo que pasaba con los `.weak` de antes: test_fade escribía en
  # 0x14195B1B0 con la imagen en 0x7FF7…). Con la base fija (0x140000000, por encima de 4 GB: un puntero truncado a 32 bits sigue
  # fallando) esas direcciones son las buenas. Volver a ASLR: pendiente (ADR 009).
  target_link_options(scon4_guest INTERFACE -Wl,--disable-dynamicbase)
  # RKO (11/12/26 18:50) — T10.1: la pila del hilo principal, 8 MiB como en Linux (ulimit -s); MinGW reserva 2 MiB por defecto
  target_link_options(scon4_guest INTERFACE -Wl,--stack,0x800000)
  # RKO (12/12/26 18:56) — T10.11b: red_udp_difusion (red_udp_win32.c) usa GetAdaptersAddresses, de iphlpapi. scon4_red se crea en port/CMakeLists.txt
  # antes de add_subdirectory(src/win32), así que se le puede añadir aquí sin tocar el fichero común.
  if(TARGET scon4_red)
    target_link_libraries(scon4_red PUBLIC iphlpapi)
  endif()
  # RKO (17/12/26 10:08) — T10.13a (buzón 20261217-0955 y 1003): scon4.exe, el lanzador del paquete de Windows (lanzador_win32.c), solo en la
  # build con ventana. Programa GUI (sin consola), todo con llamadas «W» (-municode), sin el manifiesto UTF-8 ni lo de scon4_win32 (no es
  # del port: SCON4_SIN_WIN32) y con libgcc en estático (no pide ninguna DLL de MSYS2). El icono se hace al compilar, con
  # tools/windows/png_a_ico.py (el dibujo de tools/deck/icono.py), en la carpeta de la build. Sale junto a scon4-core.exe.
  # RKO (17/12/26 18:53) — Rōnin IV (buzón 1846/1847, decisión del usuario): el icono es assets/marca/icono.ico (el de Codex), ya hecho;
  # fuera png_a_ico.py. El lanzador se llama ronin-iv.exe.
  if(SCON4_VENTANA)
    set(_ico ${PROJECT_SOURCE_DIR}/../assets/marca/icono.ico)
    add_executable(scon4-lanzador WIN32 lanzador_win32.c lanzador.rc ${_ico})
    set_property(SOURCE lanzador.rc APPEND PROPERTY OBJECT_DEPENDS ${_ico} ${CMAKE_CURRENT_SOURCE_DIR}/lanzador.manifest)
    target_include_directories(scon4-lanzador PRIVATE ${PROJECT_SOURCE_DIR}/../assets/marca)
    target_compile_options(scon4-lanzador PRIVATE -municode)
    target_link_options(scon4-lanzador PRIVATE -municode -static-libgcc)
    target_link_libraries(scon4-lanzador PRIVATE shell32)
    set_target_properties(scon4-lanzador PROPERTIES OUTPUT_NAME ronin-iv RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR} SCON4_SIN_WIN32 TRUE)
  endif()
endif()
