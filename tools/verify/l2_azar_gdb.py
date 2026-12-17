# RKO (12/11/26 22:09) — T7.22 (B): guion de Python para gdb (gdb -x l2_azar_gdb.py --args scon4-core …) que mete en el port el AZAR de Dolphin
# para el L2 de combate (tools/verify/l2_combate.sh --resembrar / --resembrar-frame). En cada entrada de gos_framedata_frame (el mismo
# punto, al empezar el frame lógico, donde el port evalúa las anclas) lee el frame (0x80223460) y, desde el primer frame con la palabra
# «libres» (0x80243A20) a 1 (= el frame Fp del ancla «libres» del port), escribe HSD_Rand (0x80276EF8) y get_random (0x80277030) con los
# de la línea LOCK del frame Fd + (f − Fp) del log de Dolphin (LOCK va al entrar en HSD_PadRenewCopyStatus del mismo frame: entre los dos
# puntos no se consume azar). Modo «ancla»: solo en Fp. Modo «frame»: en todos los frames desde Fp (las partículas de un efecto que arrancó
# durante la carga consumen HSD_Rand en frames distintos en los dos lados, T7.22: así se ve solo la lógica).
# Variables: L2_AZAR_LOG (run/osreport.log de tdol_anclado.sh), L2_AZAR_FD (frame del ancla «libres» en Dolphin), L2_AZAR_MODO
# (ancla | frame). Escribe «AZAR-ANCLA port=Fp dolphin=Fd» y, al acabar, «AZAR-FIN escritos=N sin_lock=M».
# Las direcciones de consola son las del port de identidad (build/port-linux-gcc: la RAM de consola en 0x80000000 del proceso, big-endian).
import os
import re

import gdb

LOG, FD, MODO = os.environ["L2_AZAR_LOG"], int(os.environ["L2_AZAR_FD"]), os.environ.get("L2_AZAR_MODO", "frame")
lock = {}
with open(LOG, errors="replace") as f:
    for ln in f:
        m = re.search(r"LOCK ([0-9a-f]{8}) (?:[0-9a-f]{8} ){4}([0-9a-f]{8}) ([0-9a-f]{8})", ln)
        if m:
            lock.setdefault(int(m.group(1), 16), (bytes.fromhex(m.group(2)), bytes.fromhex(m.group(3))))
inf = gdb.selected_inferior()


def be32(a):
    return int.from_bytes(inf.read_memory(a, 4).tobytes(), "big")


class Azar(gdb.Breakpoint):
    def __init__(self):
        super().__init__("gos_framedata_frame", internal=True)
        self.fp, self.n, self.falta = None, 0, 0

    def stop(self):
        f = be32(0x80223460)
        if self.fp is None:
            if be32(0x80243A20) != 1:
                return False
            self.fp = f
            gdb.write(f"AZAR-ANCLA port={f} dolphin={FD}\n")
        v = lock.get(FD + (f - self.fp))
        if v is None:
            self.falta += 1
        else:
            inf.write_memory(0x80276EF8, v[0])
            inf.write_memory(0x80277030, v[1])
            self.n += 1
        if MODO == "ancla":
            self.enabled = False
        return False


gdb.execute("set pagination off")
gdb.execute("set confirm off")
bp = Azar()
gdb.write(f"AZAR modo={MODO} lock={len(lock)} frames\n")
gdb.execute("run")
gdb.write(f"AZAR-FIN escritos={bp.n} sin_lock={bp.falta}\n")
