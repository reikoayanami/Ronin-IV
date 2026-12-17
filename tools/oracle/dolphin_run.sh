#!/usr/bin/env bash
# RKO (26/09/26 23:20) — T4.7: punto único para ejecutar el juego en Dolphin como oráculo (sustituye a la lógica
# repetida de tdol_run.sh / tdol_play.sh / tdol_replay.sh, que quedan como envoltorios).
#
#   dolphin_run.sh headless VERSION SEGUNDOS SALIDA.log          nogui, vídeo Null, mandos sin dispositivo (rápido;
#                                                                SIN partidas: -m no funciona en nogui)
#   dolphin_run.sh replay   VERSION SEGUNDOS SALIDA.log PELI.dtm  Qt con ventana + Vulkan reproduciendo una película
#   dolphin_run.sh play     VERSION                               Qt con interfaz para jugar y grabar (película)
#
# Todas arrancan build/tdol/VERSION/tdol.iso (tools/tdol/mkiso.py con el build/tdol/VERSION/main.dol actual de
# tools/hookpatch.py) con la receta de determinismo (docs/oracles.md):
#   un núcleo · sin audio · RTC fijo 2000-01-01 · memory card RAW en el slot A sin archivo, slot B vacío ·
#   puerto 1 = mando estándar, 2-4 vacíos · perfil aislado (nunca ~/.config/dolphin-emu) · kill a los N s (+5 s).
# Falla (código 2) si Dolphin informa de accesos inválidos a memoria. Nota: headless (Null) y replay/play (Vulkan)
# NO dan el mismo estado; no se comparan entre sí.
set -uo pipefail
cd "$(dirname "$0")/../.."
mode=${1:?modo: headless | replay | play}; v=${2:?versión}
T=build/tdol/$v
case $mode in
    headless) user=$PWD/build/dolphin-user;      secs=${3:?segundos}; out=${4:?salida} ;;
    replay)   user=$PWD/build/dolphin-user;      secs=${3:?segundos}; out=${4:?salida}; movie=$(realpath "${5:?película}") ;;
    play)     user=$PWD/build/dolphin-user-play; out=$T/play.log ;;
    *) echo "modo desconocido: $mode"; exit 1 ;;
esac
mkdir -p "$user/Config" "$user/Logs" "$user/GameSettings" "$T"
printf '[Options]\nVerbosity = 5\nWriteToFile = True\nWriteToConsole = False\nWriteToWindow = False\n[Logs]\nOSREPORT = True\n' \
    > "$user/Config/Logger.ini"
if [[ $mode == play ]]; then  # tu mando en el puerto 1 (tu GCPadNew.ini de Dolphin, solo [GCPad1])
    { awk '/^\[GCPad1\]/{p=1} /^\[/{if(!/^\[GCPad1\]/)p=0} p' "${SCON4_GCPAD_INI:-$HOME/.config/dolphin-emu/GCPadNew.ini}"
      for i in 2 3 4; do printf '\n[GCPad%d]\nDevice = \n' "$i"; done; } > "$user/Config/GCPadNew.ini"
else                          # mandos sin dispositivo: entrada neutra (o la de la película)
    { for i in 1 2 3 4; do printf '[GCPad%d]\nDevice = \n' "$i"; done; } > "$user/Config/GCPadNew.ini"
fi
card=$user/card_a.raw
rm -f "$card" "$user/Logs/dolphin.log" "$user/GameSettings/$v.ini"
[[ -f $T/main.dol ]] || { echo "falta $T/main.dol: ejecuta antes tools/hookpatch.py"; exit 1; }
python3 tools/tdol/mkiso.py --version "$v" >/dev/null || exit 1

COMMON=(-u "$user" -C Dolphin.Core.CPUThread=False -C Dolphin.DSP.Backend="No Audio Output"
        -C Dolphin.Core.SIDevice0=6 -C Dolphin.Core.SIDevice1=0 -C Dolphin.Core.SIDevice2=0 -C Dolphin.Core.SIDevice3=0
        -C Dolphin.Core.SlotA=1 -C "Dolphin.Core.MemcardAPath=$card" -C Dolphin.Core.SlotB=255
        -C Dolphin.Core.EnableCustomRTC=True -C Dolphin.Core.CustomRTCValue=0x386D4380
        -C Dolphin.Core.EnableCheats=False -C Dolphin.Interface.ConfirmStop=False
        -C Dolphin.General.UseDiscordPresence=False -C Dolphin.Analytics.Enabled=False -C Dolphin.Analytics.PermissionAsked=True)
case $mode in
    headless)
        timeout -k 5 -s INT "$secs" dolphin-emu-nogui "${COMMON[@]}" -p headless -v Null -e "$T/tdol.iso" \
            > "$T/dolphin.out" 2>&1 ;;
    replay)
        timeout -k 5 -s INT "$secs" dolphin-emu "${COMMON[@]}" -b -v Vulkan -C Dolphin.Movie.PauseMovie=False \
            -m "$movie" -e "$T/tdol.iso" > "$T/dolphin.out" 2>&1 ;;
    play)
        echo "== En Dolphin: selecciona el juego (un clic) → Película → Start Recording Input; juega;"
        echo "   Película → Export Recording… como $PWD/$T/play.dtm; cierra Dolphin."
        dolphin-emu "${COMMON[@]}" -C Dolphin.Input.BackgroundInput=True \
            -C Dolphin.General.ISOPaths=1 -C "Dolphin.General.ISOPath0=$PWD/$T" -C Dolphin.General.RecursiveISOPaths=False \
            > "$T/dolphin.out" 2>&1 ;;
esac
# RKO (22/10/26 18:03) — T7.1 (integración): antes se mataban con kill -9 TODOS los dolphin-emu del usuario (también el que estuviera
# jugando). Ahora solo los lanzados con el perfil de esta ejecución. Y sin presencia de Discord ni analíticas, que escribían en
# ~/.local/share/applications aunque se pase -u. Para el oráculo sin ventana, usar tools/oracle/dolphin_nogui.sh (T7.1), que
# además aísla HOME y XDG_*; el modo headless de aquí llama a un dolphin-emu-nogui del sistema que el paquete 2609 ya no trae.
for p in $(pgrep -f -- "-u $user" 2>/dev/null); do kill -9 "$p" 2>/dev/null; done
grep -a -E "OSREPORT" "$user/Logs/dolphin.log" > "$out" 2>/dev/null
bad=$(grep -a -c -i "invalid read\|invalid write" "$T/dolphin.out")
if [[ $bad -gt 0 ]]; then
    echo "!! $bad accesos inválidos a memoria ($T/dolphin.out): la ejecución NO es válida"; exit 2
fi
echo "$mode $v: $(grep -c 'STATE' "$out") frames con hash, $(grep -cE 'TDOL|PAD ' "$out") líneas de gancho → $out"
if [[ $mode == play ]]; then
    python3 tools/tdol/padlog.py extract "$out" > "$T/play.tsv"
    echo "película: $(ls "$T/play.dtm" 2>/dev/null || echo 'NO GUARDADA en '"$T/play.dtm")"
fi
