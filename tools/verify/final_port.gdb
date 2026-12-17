# RKO (23/11/26 21:34) — T8.24 (C): el FINAL DE LA HISTORIA en la escena 1 del port (G4NJDA), la gemela de tools/tdol/final_patch.py: en la ENTRADA de
# h4m_play (C del port, src/game/HVQM4PlayerEx.c; x86-64 SysV: movie = rdi, a = rsi, b = rdx), si movie == 1 (la apertura de la escena 1,
# h4m_play(1, 0, 0) de m_main.c) pasa a h4m_play(2, 0, 1), la llamada de story_ending. Las otras llamadas (Tomy 0, 8ing 3, y story_ending si
# llegara) no se tocan. $h4m = la dirección del h4m_play FUERTE (la da final_port.sh con nm: el nombre a secas lo resuelve gdb al
# stub débil de gen/fntable.c, que el enlazador descarta).
# b = $fin_b (FIN_B de final_port.sh; 0 por defecto: con 1 la escena 1 se cuelga, igual que en Dolphin: tools/tdol/final_patch.py).
# Sin cambiar src/ ni port/src/: solo para verificar. Lo usa tools/verify/final_port.sh.
set debuginfod enabled off
set pagination off
set confirm off
set print thread-events off
set print inferior-events off
set startup-with-shell off
break *$h4m if $rdi == 1 && $rsi == 0 && $rdx == 0
commands
silent
set $rdi = 2
set $rdx = $fin_b
printf "GANCHO-FINAL h4m_play(1,0,0) -> h4m_play(2,0,%d)\n", $fin_b
continue
end
run
# con FIN_COLUMNA=1 (final_port.sh): cierra el fichero de eventos del gdb de A antes de salir
if $fin_col == 1
  python vc_fin()
end
quit $_exitcode
