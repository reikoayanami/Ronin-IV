#!/usr/bin/env python3
# RKO (21/10/26 20:18) — T5.71 s2 (framedata): la versión SCON4 (ISO=SG4JDA) de una plantilla fd_*.pad de G4NJDA, con el
# entrenamiento en las mismas condiciones que en G4NJDA. En el 1 contra 1 de SCON4 (技や連弾) START abre la pausa de
# depuración (start_menu_debug) y no hay opciones; además SCON4 cambia los valores por defecto (training_mode_set_defaults):
# «2P Action» = 2P Control (cpu 0x13) en vez de 立ち, y «Chakra Recovery» (+0x40) a OFF: tras la primera X el chakra se
# queda a 0 y ninguna X posterior sale. El guion que sale de aquí:
#   - entra por el entrenamiento de スリーマンセル (modo 7), que SCON4 convierte en el de 1 contra 1 (modo 6) dejando la
#     pausa normal (gancho «3MC Training Mode is 1v1 Training Mode» de training_mode_css_init): misma selección (anillo
#     sg4 de fd_pj.py) y el combate antes (el menú no tiene el SX- de la plantilla);
#   - a @2300 abre la pausa y pone 2P Action en Record (la grabación vacía: de pie, cpu 0x11, como el 立ち de G4NJDA),
#     Chakra Recovery en ON y, si la plantilla es la de bloqueo, Guard en ON; la pausa de la plantilla (@2100) se quita;
#   - los ataques empiezan a @2500 (200 frames más tarde que en la plantilla: con 19 pasos en el anillo de SCON4 los
#     luchadores no están libres hasta el ~2200).
# Uso: fd_sg4.py tools/pad/fd_golpe.pad > tools/pad/fd_golpe_sg4.pad   (igual con fd_aire.pad y fd_bloqueo.pad)
# RKO (29/10/26 11:14) — T5.77 (P5): recalibrado para el arranque real de SCON4 (ganchos C2): con «Unlock Everything v2» el menú
# principal tiene 9 entradas y el cursor empieza en Battle Mode (2), así que Practice está 2 abajo y no 4 (0 Three
# Man Cell, 1 Single Player, 2 Battle Mode, 3 Story Mode, 4 Practice, 5 Watch Mode, 6 Extra, 7 Options, 8 Missions). El bloque «repeat 4 / +40 SY- 4» de la plantilla pasa a «repeat 2» y una espera de 84
# frames (los 2 pasos de 44 que faltan): lo demás cae en los mismos frames que antes. El anillo de selección no cambia.
import re
import subprocess
import sys

MAIN_G4 = re.compile(r"^repeat 4\n\+40 SY- 4[^\n]*\nend\n(?=\+40 A 4\n\+60 SX- 4)", re.M)
MAIN_SG4 = ("repeat 2\n+40 SY- 4               # 2 abajo desde Battle Mode: Practice (練習, menú 4)\nend\n"
            "+84 -                   # lo que duraban los otros 2 pasos del menú de 6 (2 × 44): lo demás cae en los mismos frames\n")
MENU_G4 = re.compile(r"^\+40 A 4\n\+60 SX- 4[^\n]*\n\+60 A 4[^\n]*\n", re.M)
PAUSA_G4 = re.compile(r"^@2100 START 4.*?(?=^@2300 -\n)", re.M | re.S)


def main():
    plantilla = sys.argv[1]
    t = open(plantilla, encoding="utf-8").read()
    lineas = t.split("\n")
    k = 0
    while lineas[k].startswith("#"):
        k += 1
    cuerpo = "\n".join(lineas[k:])
    if len(MAIN_G4.findall(cuerpo)) != 1 or len(MENU_G4.findall(cuerpo)) != 1 or cuerpo.count("@2300 -\n") != 1:
        sys.exit(f"fd_sg4.py: {plantilla} no tiene el menú (repeat 4 / +40 SY- / end / +40 A / +60 SX- / +60 A) y el @2300 de las plantillas fd_*.pad")
    cuerpo = MAIN_G4.sub(MAIN_SG4, cuerpo)
    guardia = bool(PAUSA_G4.search(cuerpo))
    cuerpo = MENU_G4.sub("+40 A 4\n+60 A 4                 # submenú en スリーマンセル (modo 7): SCON4 lo convierte en 1 contra 1 con la pausa normal\n", cuerpo)
    cuerpo = PAUSA_G4.sub("", cuerpo)
    cuerpo = cuerpo.replace("combate: escena 6 en el 1640, luchadores en el 1760, libres desde el 1834",
                            "combate: escena 6 hacia el 1250-2070 según la casilla, libres ~190 frames después")
    pausa = ("@2300 START 4           # pausa normal del entrenamiento (cursor en la 1, 再開)\n"
             "+20 SY- 4               # 2: 2P Action\n"
             "+20 SX- 4\n"
             "+20 SX- 4               # 2P Control (por defecto en SCON4) → Record:Counter → Record (de pie, cpu 0x11)\n"
             "repeat 3\n+20 SY- 4               # bajar hasta la 5: Chakra Recovery\nend\n"
             "+20 SX+ 4               # Chakra Recovery: OFF (por defecto en SCON4) → ON, como en G4NJDA\n")
    if guardia:
        pausa += ("+20 SY- 4               # 6: Guard\n"
                  "+20 SX+ 4               # Guard: OFF → ON (se dibuja al revés: 1 = OFF)\n")
    pausa += "+20 START 4             # cerrar y aplicar las opciones\n@2500 -\n"
    cuerpo = cuerpo.replace("@2300 -\n", pausa)
    hora = subprocess.check_output(["date", "+%d/%m/%y %H:%M"]).decode().strip()
    print(f"# RKO ({hora}) — T5.71 s2 (framedata): generado por tools/framedata/fd_sg4.py desde {plantilla}: la misma pasada"
          f"\n# con la ISO de SCON4 (ISO=SG4JDA) en las condiciones del entrenamiento de G4NJDA: por スリーマンセル (la pausa"
          f"\n# normal), 2P Action = Record, Chakra Recovery = ON{', Guard = ON' if guardia else ''}; ataques desde @2500."
          f" Ver fd_sg4.py y tools/framedata/README.md.")
    sys.stdout.write(cuerpo)


if __name__ == "__main__":
    main()
