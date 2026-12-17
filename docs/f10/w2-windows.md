<!-- RKO (11/12/26 22:22) — T10.6 (F10): la prueba W2 en Windows (ventana, mando y menú F10), para que la haga el usuario -->
# W2 en Windows: ventana, mando y menú F10

Lo automático ya pasa: ctest de la build con ventana (172/172), la ventana con Vulkan (y D3D12), la tarjeta en `%APPDATA%\scon4\tarjeta\A` y el
menú y el asistente con mando virtual. **W2 lo cierra el usuario jugando**: lo que sigue es la lista. Se juega con la build de
`build/port-win-mingw-ventana` (aún no hay paquete: las DLL de MSYS2 se cogen del `PATH`).

## Arrancar (PowerShell)

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"
```

<!-- RKO (12/12/26 06:31) — W2: faltaban estas dos variables (las pone tools/jugar.sh en Linux); sin ellas sale al segundo con rc=3 en
     «UNIMPL (estricto): __GXFifoInit» -->
Para jugar, el port tiene que seguir cuando llega a una función del juego que aún no está portada. Sin estas dos variables, el juego
**se cierra al segundo** con «UNIMPL (estricto)»:

```powershell
$env:SCON4_UNIMPL = "tolerant"; $env:SCON4_UNIMPL_MAX_CALLS = "100000000"
```

```powershell
& C:\CLAUDE\Scon4-port\build\port-win-mingw-ventana\scon4-core.exe boot C:\CLAUDE\Scon4-port\orig\SG4JDA\SG4JDA.iso --ventana --mando
```

Ver qué mandos ve SDL3 (con el mando conectado) y asignar los botones (lo guarda en `%APPDATA%\scon4\mandos.ini`):

```powershell
& C:\CLAUDE\Scon4-port\build\port-win-mingw-ventana\scon4-core.exe mando lista
```

```powershell
& C:\CLAUDE\Scon4-port\build\port-win-mingw-ventana\scon4-core.exe mando asignar
```

Sin mando, el teclado de serie: palanca **W A S D**, A **J**, B **U**, X **K**, Y **I**, Z **L**, L **O**, R **P**, START **Intro**, palanca C
con las flechas. Detalle de `mandos.ini` y los atajos en `docs/f7/mando-uso.md`.

## Qué mirar (apunta lo que falle, con la hora)

1. **La ventana**: abre, 16:9 con el marco de serie, sin tirones; **F11** pantalla completa y vuelta.
2. **El mando**: `mando lista` lo ve; `mando asignar` lo deja usable; en el juego responde en menús y en combate (palanca, botones,
   L/R analógicos si los hay). Si hay dos mandos, cada uno en su jugador.
3. **La pausa y el menú F10**: pausa con **Back** del mando o **F1**; **START** o **F10** abre el menú; cambiar algo (formato 4:3/16:9,
   marcador, tema) se ve al momento; al cerrar se guarda en `%APPDATA%\scon4\entreno.ini` y al volver a arrancar sigue igual.
   «Salir del port» cierra limpio.
4. **Una partida**: un combate entero (Versus o Historia) sin errores en la consola.
5. **La tarjeta**: guardar desde el juego (opciones o progreso), salir, volver a arrancar y ver que lo guardado sigue. Los ficheros
   están en `%APPDATA%\scon4\tarjeta\A`.
6. **El sonido** todavía no es parte de W2 (T10.12): si suena o no, apúntalo, sin más.

## Lo que ya se sabe

- La imagen va por **Vulkan** por defecto (decisión del usuario, 11/12/26). Con D3D12 la última columna y fila de la imagen interna
  salen negras (parche 0004 de aurora); para probarlo igualmente, antes de arrancar:

  ```powershell
  $env:SCON4_AURORA_BACKEND = "d3d12"
  ```

- La consola de PowerShell puede mostrar mal las tildes de los mensajes del port (salen en UTF-8); no afecta al juego.

## Resultado de W2 (12/12/26): superada

<!-- RKO (12/12/26 06:31) — T10.6 (F10): W2 jugada por el usuario en Windows 10, RTX 4060 Laptop, Vulkan, mando Xbox One (XInput) -->
El usuario jugó en este PC, en dos arranques seguidos, de 06:18 a 06:24 y de 06:25 a 06:30. Usó el mando Xbox One (XInput), Vulkan en la
RTX 4060 y su `%APPDATA%` real. Los registros están en `build/w2/`, fuera de git.

| Punto | Resultado |
|---|---|
| 1. Ventana | ✅ 16:9 con el marco de serie; F11 va y vuelve. 18 754 y 15 851 frames, **todos presentados, 0 saltados**; aurora sin errores. |
| 2. Mando | ✅ `mando lista` lo ve como gamepad (`045e:02ff`); el usuario reasignó los botones con el asistente; jugador 1. |
| 3. Pausa y menú F10 | ✅ Pausa, menú y «Salir del port» (`rc=0`). `entreno.ini` se guarda y **se mantiene** al volver a arrancar. |
| 4. Combate | ✅ Un combate entero sin errores; las mismas 9 funciones sin portar de siempre (modo tolerante). |
| 5. Tarjeta | ✅ Lo guardado en `tarjeta\A` **se mantiene** al volver a arrancar; `mandos.ini`, también. |
| 6. Sonido | Suena (no es parte de W2; se mira en T10.12). |

**Lo que vio el usuario** (ninguna de las tres cosas impide jugar):
- **Tirones al cambiar el tamaño de la ventana o pasar a pantalla completa.** La cadena de imágenes de la ventana se vuelve a crear y el
  limitador se reengancha: 19 y 9 «reanclajes» en los registros. Esperable; se puede suavizar más adelante.
- **Tirones entre pantallas de carga, que en el segundo arranque van más fluidas.** La primera vez, la GPU compila cada shader al vuelo
  (aurora no trae caché inicial: «No bundled initial pipeline cache found»). Dawn guarda lo compilado en `scon4-ventana/cache`. Las «6 copias
  tras ≥ 2 retrazos» salen iguales en los dos arranques: son las cargas del propio juego.
- **Sombras mal en los personajes de cerca (el Super de Ino).** Las capturas de Vulkan de Windows y Linux son la misma imagen, así que
  casi seguro es dibujo común y no de Windows: pasado a Linux por el buzón.

## Red local: el cortafuegos de Windows

<!-- RKO (11/12/26 22:45) — T10.7 (F10): la regla del cortafuegos para la red local por retardo (T10.7-T10.11); el menú, en T10.10 -->
<!-- RKO (12/12/26 14:03) — T10.10: el perfil «Pública» (decisión del usuario, 12/12/26 12:36), los bloqueos y tools/windows/cortafuegos.bat -->
Solo la necesita **el que crea** la partida: escucha UDP en su puerto (7654 por defecto, se cambia en la pestaña Red del menú F10). El que
se une manda primero y la respuesta entra sola.

La red local abre un socket UDP en `0.0.0.0` (`port/src/win32/red_udp_win32.c`). La primera vez que lo hace un `.exe`, el cortafuegos de
Windows Defender pregunta si lo deja recibir desde la red: pulsa «Permitir acceso» (pide administrador). Lo que se sabe de ese aviso:
- **Sale también con el `.exe` de MinGW sin firmar** (comprobado en T10.7: dejó las reglas «scon4-core», UDP y TCP).
- **Va por ruta del `.exe`:** cada carpeta (`build\port-win-mingw`, `build\port-win-mingw-ventana`, la del zip) pregunta otra vez.
- **El perfil es el de la red en la que está el PC.** En este PC la Wi-Fi está como **pública**, y así se queda (decisión del usuario,
  12/12/26): la regla va en «Pública».
- **Si se pulsa «Cancelar», Windows crea reglas de BLOQUEO para ese `.exe`**, y un bloqueo gana a cualquier permiso. El bucle local
  (127.0.0.1, las pruebas) funciona igual; la LAN, no.
- Con la ventana en pantalla completa el aviso puede quedar detrás: la pantalla de espera dice que se salga con F11.

**La regla a mano, con `tools/windows/cortafuegos.bat`** (clic derecho → «Ejecutar como administrador»; no se eleva solo). Busca
`scon4-core.exe` a su lado o toma la ruta del primer argumento; borra **todas** las reglas de ese `.exe` (también los bloqueos) y añade
«SCON4 red local»: UDP de entrada, sin puerto fijo (lo acota el programa), perfil `public` (el segundo argumento lo cambia: `private`,
`domain`, `any`). Por ejemplo, en una consola de administrador:

```bat
tools\windows\cortafuegos.bat "C:\CLAUDE\Scon4-port\build\port-win-mingw-ventana\scon4-core.exe"
```

Para quitarla:

```powershell
Remove-NetFirewallRule -DisplayName "SCON4 red local"
```

Las pruebas (`test_red_udp.exe`, `red_dos_win.py`, `red_menu_win.py`) van por 127.0.0.1: no necesitan la regla, y si disparan la pregunta
se puede cancelar (pero eso deja un bloqueo para ese `.exe`: el `.bat` lo quita).


## Sonido y tarjeta (T10.12)

<!-- RKO (17/12/26 08:20) — T10.12 (W3): el sonido con SDL3 (WASAPI) y la tarjeta en Windows -->
**El sonido** sale por SDL3, que en Windows usa WASAPI (el dispositivo por defecto). Igual que en Linux, se enciende solo al jugar con la
ventana visible. Sin ventana, solo con `SCON4_SONIDO=1`.
- **El diagnóstico al cerrar:** `SCON4_AUDIO_DIAG=1` antes del lanzador. Escribe las líneas `scon4: audio:` en la consola:

  ```powershell
  $env:SCON4_AUDIO_DIAG="1"; & C:\CLAUDE\Scon4-port\build\SCON4.bat
  ```

  En la línea `SDL:`, los **subflujos** son las veces que a la salida le faltaron muestras: un corte corto. En la de los efectos, los
  **recortes al mezclar** son saturación: suena a crepitación.
- **Sin dispositivo de sonido**, o con un `SDL_AUDIO_DRIVER` que no existe, el juego sigue sin sonido y lo avisa:
  `scon4: audio: SDL_InitSubSystem(SDL_INIT_AUDIO): … (sigue sin dispositivo)`.
- **Escuchado por el usuario** (17/12/26, modo 19, 4 combates, 493 s): bien. Algún pequeño retardo en las cargas; 9 subflujos en
  493 s. **Crepitación en Kyuubi Chamber**: 0,2 % de recortes al mezclar, cuando en T8.17 eran del 0,0004 al 0,019 %. Apunta al
  mezclador común y no a Windows; está pasado a Linux para escucharlo en EtrOS.

**La tarjeta** está en `%APPDATA%\scon4\tarjeta\A`, una carpeta de `.gci`, como en Dolphin.
- `tools\tarjeta.py` y `scon4-core tarjeta` funcionan igual que en Linux (listar, exportar, importar, convertir), y dan los mismos bytes.
- **Para tocar la tarjeta del usuario, primero una copia:** las dos herramientas escriben donde se les dice.
- **Probado con el usuario** (17/12/26): cambió la música y el mes del menú y guardó. La consola dijo `scon4: tarjeta: guardado …`; el
  `.gci` quedó con la hora del guardado, una suma nueva y `tarjeta.py comprobar` limpio; al volver a abrir, los ajustes seguían.

**Ojo: Claude no ve el `%APPDATA%` de verdad.** La app de Claude es un paquete MSIX: sus procesos (las herramientas de Claude y todo lo que
lancen) ven `%APPDATA%` virtualizado. Lo que escribieron va a
`%LOCALAPPDATA%\Packages\Claude_pzs8sxrjxfjjc\LocalCache\Roaming\` y tapa lo real.
- Desde el 12/12 06:17 hay ahí una copia de `scon4\` (`entreno.ini`, `mandos.ini`, `tarjeta\A`), de cuando se lanzó el juego desde la app.
  Esa copia no cambia cuando el usuario juega.
- **Para mirar los datos del usuario,** una consola normal de Windows o una pestaña del panel Terminal (que no va virtualizada), y solo
  leyendo. El juego lanzado desde el escritorio usa siempre los de verdad.
- La copia del paquete se deja (decisión del usuario, 17/12/26).

## El paquete (T10.13)

<!-- RKO (17/12/26 10:29) — T10.13a: el paquete de Windows: cómo se hace y qué lleva -->
**Hacerlo**, desde el shell UCRT64 y con la build con ventana configurada:

```sh
sh tools/windows/construir.sh
```

Deja `build\dist-windows\scon4\`, `scon4-windows-<commit>.zip`, `scon4-core-<commit>.dbg.exe` (el `.exe` con símbolos, para leer un fallo
de ese paquete) y `MANIFIESTO.txt`. Necesita `build\dist-windows\descargas\dawn-LICENSE.txt`, el mismo fichero y sha256 que la Deck: el
guion no baja nada y, si falta, dice de dónde sacarlo.

**Qué lleva:**
- `scon4.exe`, el lanzador que se abre con doble clic. Sin consola. Busca la ISO en `iso\` o en `%APPDATA%\scon4\iso\`, o la toma
  arrastrada encima.
- `scon4-core.exe` y las 37 DLL.
- `scon4-consola.bat`, para ver lo que dice el port.
- `cortafuegos.bat`.
- `LEEME.txt`, `VERSIONES.txt` y `licencias\`.

**Lo que no lleva:**
- **El juego.**
- **El runtime de VC++:** si falta, el lanzador lo dice y ofrece la página de Microsoft.
- **`dxil.dll` y `dxcompiler.dll`:** se dibuja con Vulkan; sin Vulkan, el lanzador lo dice.

**Dónde escribe:**
- `registros\AAAAMMDD-HHMMSS.{log,grabacion,frames}`, junto al lanzador. `GRABAR=0` quita la grabación.
- `datos\`, las cachés.
- `%APPDATA%\scon4\`, la tarjeta y los `.ini`.

**El cortafuegos va por ruta:** el `scon4-core.exe` del paquete pregunta otra vez la primera vez que se juega en red. Lo arregla el
`cortafuegos.bat` del paquete, como administrador.
