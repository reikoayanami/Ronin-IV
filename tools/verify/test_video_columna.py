#!/usr/bin/env python3
# RKO (23/11/26 21:49) — T8.24 (A): prueba de tools/verify/video_columna.py sin datos del juego: un log de Dolphin fabricado (con una línea
# partida por una interrupción), los eventos de gdb y su SCON4_PAD_LOG, y la comparación: igual, cola de ceros de AI distinta (diferencia
# conocida), un búfer cambiado y un fotograma de más (DISTINTO). Escribe en una carpeta fija (SCON4_TEST_VC_DIR o build/prueba_video_columna).
import os
import subprocess
import sys
import unittest
from pathlib import Path
# RKO (11/12/26 19:37) — T10.3 (F10): el Python hijo, en modo UTF-8 si este lo está (Windows: -X utf8; port/CMakeLists.txt, SCON4_PY)
UTF8 = ["-X", "utf8"] if sys.flags.utf8_mode else []

AQUI = Path(__file__).resolve().parent
VC = AQUI / "video_columna.py"
DIR = Path(os.environ.get("SCON4_TEST_VC_DIR", AQUI.parents[1] / "build" / "prueba_video_columna"))
Z = "c42a06f7e7a28e25"


def h(i): return f"{(0x9E3779B97F4A7C15 * (i + 1)) & 0xFFFFFFFFFFFFFFFF:016x}"


def corre(*a):
    r = subprocess.run([sys.executable, *UTF8, "-I", str(VC), *map(str, a)], capture_output=True, text=True)
    return r.returncode, r.stdout + r.stderr


def eventos(fot, ai, extra_f=0):
    """fot = [n.º de fotogramas por vídeo]; ai = [hashes de AI]: lista de (tipo, seq, n, frame, hash)"""
    ev, seq, fr = [], 0, 100
    for v, nf in enumerate(fot):
        for n in range(1, nf + 1):
            seq += 1; fr += 2
            ev.append(("F", seq, n, fr, h(1000 * v + n)))
        fr += 20
    for _ in range(extra_f):
        seq += 1; fr += 2; ev.append(("F", seq, 1, fr, h(99999)))
    for k, x in enumerate(ai):
        ev.append(("A", k + 1, None, 100 + k, x))
    return ev


def tsv(ruta, ev):
    with open(ruta, "w") as o:
        o.write("tipo\tseq\tn\tframe\thash\tdir\tbytes\n")
        for t, s, n, f, x in ev:
            o.write(f"{t}\t{s}\t{'-' if n is None else n}\t{f}\t{x}\t802c66c0\t{460800 if t == 'F' else 960}\n")


class Prueba(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        DIR.mkdir(parents=True, exist_ok=True)

    def test_dolphin_log(self):
        log = DIR / "osreport.log"
        p = "Core/HW/EXI/EXI_DeviceIPL.cpp:306 N[OSREPORT]: "
        with open(log, "w", newline="") as o:  # T10.3 (F10): sin newline="", en Windows «\r\n» saldría «\r\r\n»
            o.write(p + "VHF 1 1 000000f0 dc098907 351111f5 802c66c0 00070800\r\n")
            o.write(p + "LOCK 000000f0 00000001 00000000 00000000 00000000 12345678 VHA 1 000000f0 c42a06f7 e7a28e25 80c0e580 0000abcd\r\n")
            o.write(p + " 9abcdef0\r\n")                    # la segunda mitad de la LOCK interrumpida
            o.write(p + "VHA 2 000000f1 01234567 89abcdef 80c0e940 0000abce\r\n")
            o.write(p + "VHF 2 2 000000f2 00000000 00000001 802c66c0 00070800\r\n")
        rc, out = corre("dolphin", log, DIR / "dol")
        self.assertEqual(rc, 0, out)
        self.assertIn("no validan = 0", out)
        filas = (DIR / "dol" / "eventos.tsv").read_text().splitlines()[1:]
        self.assertEqual([f.split("\t")[:5] for f in filas],
                         [["A", "1", "-", "240", Z], ["F", "1", "1", "240", "dc098907351111f5"], ["A", "2", "-", "241", "0123456789abcdef"],
                          ["F", "2", "2", "242", "0000000000000001"]])
        self.assertEqual(len((DIR / "dol" / "lock.txt").read_text().splitlines()), 1)

    def test_port(self):
        # 3 filas: F+2A, A, F; la columna da el hash de la fila (con un solo evento = el del evento)
        g = DIR / "gdb.txt"; pl = DIR / "pad.log"
        g.write_text(f"VCEV 0 802c66c0 460800 {h(1)}\nVCEV 1 80c0e580 960 {h(2)}\nVCEV 1 80c0e940 960 {h(3)}\nVCEV 1 80c0ed00 960 {h(4)}\n"
                     f"VCEV 0 802c66c0 460800 {h(5)}\n")
        pl.write_text("# cabecera\n"
                      f"10 1 - 1 00000000 a b c 1/{h(1)}/2/ffffffffffffffff\n"
                      f"11 1 - 1 00000000 a b c 0/cbf29ce484222325/1/{h(4)}\n"
                      f"12 1 - 1 00000000 a b c 1/{h(5)}/0/cbf29ce484222325\n")
        rc, out = corre("port", g, pl, DIR / "port")
        self.assertEqual(rc, 0, out)
        self.assertIn("filas que no casan = 0", out)
        filas = [f.split("\t") for f in (DIR / "port" / "eventos.tsv").read_text().splitlines()[1:]]
        self.assertEqual([(f[0], f[1], f[3]) for f in filas], [("F", "1", "10"), ("A", "1", "10"), ("A", "2", "10"), ("A", "3", "11"),
                                                                ("F", "2", "12")])
        # un hash de fila con un solo evento distinto del de gdb → falla
        pl.write_text(pl.read_text().replace(f"1/{h(5)}/0", f"1/{h(6)}/0"))
        rc, out = corre("port", g, pl, DIR / "port_mal")
        self.assertEqual(rc, 1, out)

    def compara(self, d, p, nombre):
        tsv(DIR / f"{nombre}_d.tsv", d); tsv(DIR / f"{nombre}_p.tsv", p)
        return corre("compara", DIR / f"{nombre}_d.tsv", DIR / f"{nombre}_p.tsv")

    def test_compara(self):
        ai = [h(5000 + i) for i in range(50)] + [Z] * 10
        base = eventos([5, 3, 8], ai)
        rc, out = self.compara(base, base, "igual")
        self.assertEqual(rc, 0, out); self.assertIn("RESULTADO: IGUAL (fotogramas y búferes en orden y valor)", out)
        rc, out = self.compara(base, eventos([5, 3, 8], ai + [Z] * 3), "cola")
        self.assertEqual(rc, 0, out); self.assertIn("DIFERENCIA CONOCIDA", out)
        mal = list(ai); mal[20] = h(1)
        rc, out = self.compara(base, eventos([5, 3, 8], mal), "valor")
        self.assertEqual(rc, 1, out); self.assertIn("RESULTADO: DISTINTO", out)
        rc, out = self.compara(base, eventos([5, 3, 8], ai[:-2] + [h(7), Z]), "cola_no_cero")
        self.assertEqual(rc, 1, out)
        rc, out = self.compara(base, eventos([5, 3, 8], ai, extra_f=1), "fotograma")
        self.assertEqual(rc, 1, out)


if __name__ == "__main__":
    unittest.main()
