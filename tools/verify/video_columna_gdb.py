# RKO (23/11/26 21:38) — T8.24 (A): gdb (python) para tools/verify/video_columna_port.sh: el hash de CADA evento de la columna del vídeo del port.
# En cada llamada a padr_video_hook(tipo, dir, bytes) (port/src/os/pad.c, el gancho de SCON4_PAD_VIDEO) se para a la entrada, guarda el acumulador
# de ese tipo (padr_vid_h/padr_vid_n), lo pone a la base del FNV-1a 64, LLAMA al propio padr_video_hook con los mismos argumentos (el hash del
# evento solo, con el código del port), lo lee, repone el acumulador y sigue: la llamada de verdad acumula como siempre y la columna de la
# ejecución sale igual que sin gdb. Escribe «VCEV tipo dir bytes hash» por evento en VC_SALIDA (variable de entorno).
# Uso: gdb -batch -x video_columna.gdb --args scon4-core boot ISO   (el .gdb lo escribe video_columna_port.sh)
import os

import gdb

BASE = 0xCBF29CE484222325
_out = open(os.environ["VC_SALIDA"], "w", buffering=1 << 16)


def vc_evento():
    tipo = int(gdb.parse_and_eval("$rdi")) & 0xFFFFFFFF
    d = int(gdb.parse_and_eval("$rsi")) & 0xFFFFFFFF
    b = int(gdb.parse_and_eval("$rdx")) & 0xFFFFFFFF
    if tipo > 1 or b == 0:      # el gancho no hace nada con esos argumentos
        return
    h_ant = int(gdb.parse_and_eval(f"padr_vid_h[{tipo}]")) & 0xFFFFFFFFFFFFFFFF
    n_ant = int(gdb.parse_and_eval(f"padr_vid_n[{tipo}]")) & 0xFFFFFFFF
    gdb.execute(f"set var padr_vid_h[{tipo}] = {BASE}")
    gdb.execute("disable 1")
    gdb.execute(f"call (void)padr_video_hook({tipo}, {d}, {b})")
    gdb.execute("enable 1")
    h = int(gdb.parse_and_eval(f"padr_vid_h[{tipo}]")) & 0xFFFFFFFFFFFFFFFF
    gdb.execute(f"set var padr_vid_h[{tipo}] = {h_ant}")
    gdb.execute(f"set var padr_vid_n[{tipo}] = {n_ant}")
    _out.write(f"VCEV {tipo} {d:08x} {b} {h:016x}\n")


def vc_fin():
    _out.close()
