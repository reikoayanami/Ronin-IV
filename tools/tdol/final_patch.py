#!/usr/bin/env python3
# RKO (23/11/26 21:33) — T8.24 (C): el FINAL DE LA HISTORIA en la escena 1 de G4NJDA, igual en Dolphin y en el port (build/t824/AVISOS.md,
# vía 1). La 3.ª llamada de la intro, h4m_play(1, 0, 0) (la apertura; m_main.c, 0x8000CB30-0x8000CB3C), pasa a h4m_play(2, 0, 1): la MISMA
# llamada que hace story_ending (chr_obj.c, 0x8002E1E8-0x8002E1F4: movie 2 = ending.h4m, a = 0 → START salta tras 10 fotogramas, b = 1 →
# fundido de salida y el otro camino de salida). Son dos inmediatos (li r3, 1 → 2 en 0x8000CB30; li r5, 0 → 1 en 0x8000CB38): sin stub ni
# sección, así que se junta con todo lo de tools/hookpatch.py (alinear.hooks, video.hooks, @pad_replay, @seed) y con tools/tdol/video_patch.py
# --hash (sin --ending). En el port, lo mismo con gdb sobre h4m_play (tools/verify/final_port.gdb). Límite: el contexto es la escena 1, no el
# fin de partida (sin fn_800878C4(1) antes ni fn_80099DAC/fn_8002D648(3) después); la 1.ª lectura de ending.h4m sigue a la de 8ing.
# RKO (23/11/26 21:36) — T8.24 (C): MEDIDO: con b = 1 la escena 1 SE CUELGA, igual en Dolphin y en el port (un HVQM4DecodeIpic empieza y no
# acaba, ningún callback de AI, el frame lógico parado y los VI siguen): con b = 1, h4m_play no hace fn_80086ABC/fn_80011C64/fn_80011A18
# (cámara, callback post-retrace y destino del render), que en el fin de partida ya están puestos y en la escena 1 los quitó el vídeo
# anterior (fn_800119E8/fn_80011BAC/fn_800869A0), y el hilo del juego se queda en el render. Por eso --b 0 por defecto: h4m_play(2, 0, 0),
# el final por el camino de la apertura (a = 0 igual: START tras 10 fotogramas); el fundido de b = 1 solo se ve en el contexto real.
#   final_patch.py --dol DOL --out MAIN.dol [--b 0|1]   (DOL = el T-DOL de hookpatch.py o el de video_patch.py; solo G4NJDA)
import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import hookpatch as hp   # noqa: E402  (Dol)

# dirección: (palabra original, palabra nueva)
CAMBIOS = {
    0x8000CB30: (0x38600001, 0x38600002),   # li r3, 1 → li r3, 2   (movie: opening → ending)
    0x8000CB34: (0x38800000, 0x38800000),   # li r4, 0              (a = 0, sin cambio: solo se comprueba)
}
B_DIR, B_VIEJA = 0x8000CB38, 0x38A00000     # li r5, 0 → li r5, b   (b = 1 como story_ending; con 1 se cuelga en la escena 1: arriba)
BL_H4M = 0x8000CB3C                          # bl h4m_play (se comprueba que sigue ahí)


def parchear(datos, b=0):
    """El DOL con h4m_play(1,0,0) → h4m_play(2,0,b) (bytes). AssertionError si no es el de G4NJDA o ya está parcheado."""
    dol = hp.Dol(datos)
    h4m = hp.symbols("G4NJDA")["h4m_play"]
    bl = dol.r32(BL_H4M)
    destino = BL_H4M + (((bl & 0x03FFFFFC) ^ 0x02000000) - 0x02000000)
    assert bl >> 26 == 18 and bl & 3 == 1 and destino == h4m, f"0x{BL_H4M:08X}: {bl:08X} no es bl h4m_play (¿no es G4NJDA?)"
    cambios = dict(CAMBIOS)
    cambios[B_DIR] = (B_VIEJA, B_VIEJA | (b & 1))
    for d, (vieja, nueva) in cambios.items():
        got = dol.r32(d)
        assert got == vieja, f"0x{d:08X}: {got:08X}, se esperaba {vieja:08X} (¿ya parcheado o no es G4NJDA?)"
        dol.w32(d, nueva)
    return bytes(dol.d)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dol", type=Path, required=True)
    ap.add_argument("--out", type=Path, required=True)
    ap.add_argument("--b", type=int, choices=(0, 1), default=0)
    a = ap.parse_args()
    a.out.write_bytes(parchear(a.dol.read_bytes(), a.b))
    print(f"final_patch: h4m_play(1,0,0) → h4m_play(2,0,{a.b}) en 0x8000CB30-0x{BL_H4M:08X} → {a.out}")


if __name__ == "__main__":
    main()
