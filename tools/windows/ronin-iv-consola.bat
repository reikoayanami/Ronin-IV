@echo off
rem RKO (17/12/26 10:08) — T10.13a (F10): Rōnin IV con consola, para buscar un fallo (va en el paquete, junto a ronin-iv.exe). Lo mismo que el
rem lanzador (la ventana, el mando, SCON4_UNIMPL tolerante, las cachés en datos\) pero lo que dice el port sale en esta consola, y la consola
rem se queda abierta al terminar. La ISO: la que se le dé (arrastrarla encima de este .bat vale) o la primera *.iso de iso\. Sin grabar.
rem RKO (17/12/26 18:53) — Rōnin IV (buzón 1846/1847): antes scon4-consola.bat. Los textos de la consola van sin acentos (cmd lee el .bat
rem en la página de códigos OEM): «Ronin IV».
rem Los acentos salen bien: el port pone la consola en UTF-8 y al salir deja la que había.
setlocal
set "DIR=%~dp0"
set "ISO=%~1"
if "%ISO%"=="" for %%f in ("%DIR%iso\*.iso" "%DIR%iso\*.gcm") do if not defined ISO set "ISO=%%~ff"
if "%ISO%"=="" (
    echo No encuentro la ISO: deja tu ISO de SCON4 en "%DIR%iso\" o arrástrala encima de este .bat.
    echo SCON4 disc image not found: put it in "%DIR%iso\" or drop it onto this .bat.
    pause
    exit /b 1
)
if not defined SCON4_UNIMPL set "SCON4_UNIMPL=tolerant"
if not defined SCON4_UNIMPL_MAX_CALLS set "SCON4_UNIMPL_MAX_CALLS=100000000"
if not defined SCON4_VENTANA_DIR set "SCON4_VENTANA_DIR=%DIR%datos"
title Ronin IV (consola)
"%DIR%ronin-iv-core.exe" boot "%ISO%" --ventana --mando %2 %3 %4 %5 %6 %7 %8 %9
set "RC=%ERRORLEVEL%"
echo.
echo Ronin IV ha terminado (codigo %RC%). Puedes copiar el registro de arriba.
pause
exit /b %RC%
