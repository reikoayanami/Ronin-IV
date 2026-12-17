@echo off
rem RKO (12/12/26 14:01) — T10.10 (F10, red local; ADR 009; buzón 20261212-1233/1236/1238): la regla del cortafuegos de Windows para
rem CREAR partidas en red (el que se une no la necesita). Ejecutar COMO ADMINISTRADOR (clic derecho → «Ejecutar como administrador»).
rem - Atada al programa: ronin-iv-core.exe junto a este .bat, o la ruta que se pase como primer argumento.
rem - Solo UDP de entrada, sin puerto fijo (el puerto se cambia en el menú; la regla ya la acota el programa).
rem - Perfil «Pública» (decisión del usuario 12/12/26 12:36: la Wi-Fi de casa está clasificada como pública). Para otro perfil, el segundo
rem   argumento: private, public, domain o any.
rem - Antes borra TODAS las reglas de ese .exe: si alguna vez se pulsó «Cancelar» en el aviso de Windows, quedaron reglas de bloqueo, y un
rem   bloqueo gana a cualquier permiso.
rem Uso: cortafuegos.bat ["ruta\ronin-iv-core.exe"] [perfil]
rem RKO (17/12/26 18:53) — Rōnin IV (buzón 1846/1847): el programa es ronin-iv-core.exe y la regla, «Ronin IV red local» (sin acentos: cmd
rem lee el .bat en la página de códigos OEM). Una regla «SCON4 red local» de antes sigue valiendo para su .exe; se quita a mano.
setlocal
set "EXE=%~1"
if "%EXE%"=="" set "EXE=%~dp0ronin-iv-core.exe"
set "PERFIL=%~2"
if "%PERFIL%"=="" set "PERFIL=public"

net session >nul 2>&1
if errorlevel 1 (
    echo Hace falta ser administrador: clic derecho en cortafuegos.bat, "Ejecutar como administrador".
    pause
    exit /b 1
)
if not exist "%EXE%" (
    echo No encuentro "%EXE%".
    echo Uso: cortafuegos.bat ["ruta\ronin-iv-core.exe"] [private^|public^|domain^|any]
    pause
    exit /b 2
)

echo Programa: %EXE%
echo Perfil:   %PERFIL%
echo.
echo Quitando las reglas que ya tenga este programa (tambien los bloqueos)...
netsh advfirewall firewall delete rule name=all program="%EXE%" >nul 2>&1
echo Permitiendo UDP de entrada para este programa...
netsh advfirewall firewall add rule name="Ronin IV red local" dir=in action=allow protocol=UDP program="%EXE%" profile=%PERFIL% enable=yes
if errorlevel 1 (
    echo No se ha podido anadir la regla.
    pause
    exit /b 3
)
echo.
echo Hecho. Para quitarla: netsh advfirewall firewall delete rule name="Ronin IV red local"
pause
exit /b 0
