<!-- RKO (24/11/26 22:28) — T8.27 (orq): la Steam Deck (A salir desde el mando, B la build portable, C la Deck; R; la sesión con el usuario y su Deck) -->
# T8.27 — La Steam Deck

Subhito pedido por el usuario el 15/11/26 (ADR 005, ADR 007 fila T8.27), entre Linux (F5-F8) y la PS Vita (F9). Deck del usuario: LCD
, SteamOS 3.9.5 (glibc 2.43), AMD Custom APU 0405, 1280×800. Informes en `build/t827/orq/informe_*.md`.

## 1. Resumen
- **El port corre en la Deck con los mismos hashes que el PC:** lockstep en la propia Deck, 7/7 escenarios (5 de SCON4 y 2 de G4NJDA) IGUAL en sin0
  y ven (Vulkan con la ventana oculta), apagado y `--sonido` (125 s cada pasada, 3 a la vez).
- **Jugado por el usuario** en modo Juego y en modo Escritorio: 60 fps, CPU 13 %, GPU 24 %, 3,5 GB de RAM; el sonido bien (un microcorte la
  primera vez que carga la selección de personajes: probablemente los shaders sin caché inicial); **salir con el mando, bien**.
- **Decisión del usuario (24/11/26): la PS Vita, Windows y el rollback serán solo para SCON4** (SG4JDA 2.1.0, la versión de la comunidad; hay
  otra en beta). G4NJDA queda como base del decomp y del port de Linux. El lanzador de la Deck arranca SCON4 por defecto.

## 2. Salir del port desde el mando (A)
- **Por qué no se llegaba:** la lógica funcionaba (prueba nueva `port/tests/test_menu_mando.cpp`), pero el único «Salir» visible en todas las
  pestañas era un botón de la línea del título que solo se pulsaba con el ratón, y la fila de verdad estaba al final de la pestaña Interfaz.
- **Ahora (decisión del usuario: las dos formas):** (a) **«Salir del port» fija arriba del menú**, en todas las pestañas, con el foco al abrir
  (toque de Back → A arma → A sale; B desarma); (b) **Back + Start mantenidos ≈ 2 s** (atajo `salir` de `mandos.ini`, configurable): pausa con
  «¿Salir del port?» (A sí / B no). Un toque corto no hace nada; START no llega al juego mientras se mantiene; el START normal no se retrasa.
- Riesgos anotados: Start antes que Back abre la pausa del juego (la pregunta sale igual a los 2 s); en el Qanba Obsidian Back+botón lo reserva
  su firmware (queda la fila); un esquema de Steam Input que use View+Menu lo taparía.

## 3. La build portable (B)
- **Dónde y cómo:** `tools/deck/construir.sh` compila `scon4-core` con ventana **dentro del contenedor del Steam Runtime 3 «sniper»** (docker, sin
  red) y lo empaqueta en `dist/scon4/` (33 MB): binario con RPATH `$ORIGIN/lib`, **GLIBC ≤ 2.30**, sin GLIBCXX (libstdc++/libgcc estáticas y sin
  exportar), `lib/` con SDL3 3.4.20 propio (X11, Wayland, PipeWire, Pulse por dlopen), freetype, png y brotli; licencias, LEEME (es/en), el
  lanzador y el icono. `tools/deck/en_sniper.sh` ejecuta un binario dentro de sniper (sirve de BIN para `lockstep.sh`).
- **El compilador del SDK compila mal `scalar_storage_order`:** el gcc 14.2 de sniper lee `U32AT(foe,0x138)` de `fn_800BC8A8` sin `bswap`
  (modo_historia se separaba en f8373) y el gcc 10 además guarda al revés en `PSMTXConcat` (f121). Confirmado por R con 4 compiladores y una
  prueba mínima (solo se ve con `noipa`). Arreglo: **GCC 16.2.0 compilado dentro de sniper** (`tools/deck/gcc_sniper.sh`). Y una **prueba de SSO**
  (`tests/guest/sso_test.c`): paso [10] de `check.sh` (también con cada compilador de `SSO_CC`: VitaSDK, MinGW) y un `try_run` en
  `port/CMakeLists.txt` que para la configuración si el compilador la hace mal.
- `tools/gen_guest.py` leía la libc solo de `/usr/lib/libc.so.6` (Arch): en Debian no renombraba nada y el binario caía al arrancar. Ahora busca
  en varias rutas y para si no la encuentra (gen/ igual byte a byte en EtrOS y en sniper).
- `tools/deck/glibc_compat.c`: los `__isoc23_strto*` y `__libc_single_threaded` que pide el Dawn precompilado (glibc 2.31 no los tiene); 460 casos
  iguales a glibc 2.44. sqlite 3.51.3 (la de aurora; sniper trae la 3.34).
- **El binario de EtrOS tal cual no correría en la Deck:** `cosh/sinh@GLIBC_2.44`, `GLIBCXX_3.4.35` (las esperas de atomic) y ~40 `libabsl_*` + `libfmt.so.12`.

## 4. La Deck: pantalla, mando y lanzador (C)
- **El aspecto sigue a la pantalla:** con la ventana visible, la imagen ancha toma el aspecto de la ventana entre 16:10 y 16:9 (antes, 16:9 fijo:
  en la Deck el combate quedaba a 1280×720 y los menús a 960×720 con marco por los cuatro lados, lo que vio el usuario). En la Deck: menús 4:3 a
  1067×800 y combate a 1280×800. Con la ventana oculta y en las pruebas, 16:9 como antes (capturas iguales byte a byte). `SCON4_VENTANA_ASPECTO=W:H`
  lo fija. **La opción del menú «16:9» pasa a llamarse «Panorámica»** (petición del usuario; en `entreno.ini` sigue «16:9»).
- `SCON4_VENTANA_COMPLETA=1`: crea la ventana ya a tamaño de escritorio y pasa a pantalla completa (`SDL_SyncWindow`); `SCON4_VENTANA_RATON=0`:
  ni ratón ni tacto en el menú (Steam Input convierte el panel derecho en ratón).
- **Perfil de serie «Steam Deck»** (`mandos.c`: 28de:1205 / 11ff o el nombre), solo si ningún perfil del usuario encaja; los traseros y el panel, nada.
- **Lanzador `tools/deck/scon4.sh`** (también en la raíz de la dist): pantalla completa, mando y SCON4 por defecto; **busca la ISO** por el ID del
  disco (no por el nombre): argumento o `SCON4_ISO` → `iso/` junto al lanzador → `~/.local/share/scon4/iso/` → EmuDeck en la microSD (solo lectura);
  si no hay, lo dice en es/en. Registro por partida en `registros/`. `tools/deck/LEEME-dist.txt` (es/en) para publicar. Kit: `tools/deck/kit.sh`.
- En la Deck: `/home/deck/scon4/{scon4,iso,sesion,registros}`; las ISO de G4NJDA y SG4JDA se conservan (petición del usuario: ejemplo de la
  carpeta genérica de la ISO para publicar).

## 5. Pendientes
- Una **caché inicial de shaders** en la dist (el microcorte de la primera carga; sin medir).
- Si se publica: la oferta del código fuente (GPL-3) y las licencias de `licencias/`; el `__FILE__` con rutas de EtrOS en el binario (inocuo).
- El lockstep con ventana dentro del runtime con GPU (pressure-vessel); la build sin ventana con glibc < 2.34 pide `-ldl -lpthread`.
- Lanzarlo en modo Escritorio siempre desde Steam (desde Konsole, Steam manda teclas).
- Para F9: el equivalente de Back+Start en la Vita (Select+Start); la prueba de SSO con el gcc de VitaSDK.
- Un `.desktop` en EtrOS con la build final (petición del usuario, tras cerrar F8).
