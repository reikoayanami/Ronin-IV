#!/usr/bin/env python3
# RKO (12/11/26 22:14) — T7.22 (B): pruebas de tools/pad/l2/l2_pad.py SIN ejecutar el juego: para cada plantilla fd_*.pad del repo (golpe, bloqueo,
# aire y sus _sg4) y varios frames «libres» L, el guion anclado que sale da, desde su última ancla, EXACTAMENTE el mismo mando frame a
# frame que el original desde su frame L (las dos tablas con padgen.py: la del original por frames y la anclada por bloques; frames
# [L, final]). Además: los guiones generados de tools/pad/l2/ siguen siendo los que da l2_pad.py (salvo la línea de la hora); un L que
# deja una acción antes del ancla falla; --menu plantilla deja el menú del original y una sola ancla; el escenario de SG4JDA (4 pasos).
# Uso: test_l2_pad.py   (sale con 0 si todo va bien; unos segundos)
# RKO (12/11/26 22:30) — T7.22 (R): la carpeta de trabajo de --menu plantilla, SCON4_TEST_L2_PAD_DIR (ctest: dentro de la build); por defecto
#   build/test_l2_pad del repo, como antes.
import os
import re
import subprocess
import sys
import unittest

AQUI = os.path.dirname(os.path.abspath(__file__))
PAD = os.path.dirname(AQUI)
sys.path.insert(0, PAD)
import padgen  # noqa: E402
# RKO (11/12/26 19:37) — T10.3 (F10): el Python hijo, en modo UTF-8 si este lo está (Windows: -X utf8; port/CMakeLists.txt, SCON4_PY)
UTF8 = ["-X", "utf8"] if sys.flags.utf8_mode else []

GEN = os.path.join(AQUI, "l2_pad.py")


def genera(*args):
    p = subprocess.run([sys.executable, *UTF8, "-I", GEN, *args], capture_output=True, text=True)
    return p.returncode, p.stdout, p.stderr


def lineas(texto):
    return texto.split("\n")


def por_frame_original(path, pj):
    """el guion original del personaje (fd_pj.py sobre la plantilla, con el anillo de su versión), por frames"""
    args = [sys.executable, *UTF8, "-I", os.path.join(PAD, "..", "framedata", "fd_pj.py"), path, str(pj)]
    if "_sg4" in os.path.basename(path):
        args += ["--anillo", "sg4"]
    texto = subprocess.run(args, capture_output=True, text=True, check=True).stdout
    events, frames, n, ports = padgen.build(lineas(texto))
    return frames, max(s + d for s, d, _, _ in events)


def por_frame_anclado(texto):
    bloques, ports = padgen.build_anclada(lineas(texto))
    ancla, ev = bloques[-1]
    return ancla, padgen.merge(ev), max(s + d for s, d, _, _ in ev)


class Mando(unittest.TestCase):
    CASOS = [("fd_golpe.pad", 9, 1834), ("fd_golpe.pad", 1, 1528), ("fd_bloqueo.pad", 3, 1596), ("fd_aire.pad", 9, 1834),
             ("fd_golpe_sg4.pad", 9, 1838), ("fd_bloqueo_sg4.pad", 1, 1498), ("fd_bloqueo_sg4.pad", 3, 2100),
             ("fd_aire_sg4.pad", 3, 1600)]

    def test_mismo_mando_desde_el_ancla(self):
        for plantilla, pj, L in self.CASOS:
            with self.subTest(plantilla=plantilla, pj=pj, L=L):
                path = os.path.join(PAD, plantilla)
                rc, out, err = genera(path, str(pj), "--libres", str(L))
                self.assertEqual(rc, 0, err)
                ancla, fa, fin_a = por_frame_anclado(out)
                self.assertEqual(ancla["mem_addr"], 0x80243A20)
                fo, fin_o = por_frame_original(path, pj)
                self.assertEqual(L + fin_a, fin_o)
                for fr in range(L, fin_o + 1):
                    for port in range(4):
                        self.assertEqual(padgen.words01(fo.get((fr, port), (0, 0, 0, 0, 0))),
                                         padgen.words01(fa.get((fr - L, port), (0, 0, 0, 0, 0))), f"frame {fr} puerto {port}")

    def test_anclas_y_menu(self):
        rc, out, _ = genera(os.path.join(PAD, "fd_golpe.pad"), "9", "--libres", "1834")
        anclas = [ln.split("#")[0].split()[1:] for ln in lineas(out) if ln.startswith("ancla")]
        self.assertEqual(anclas, [["escena=3", "tope=9000"], ["escena=5", "tope=2000"], ["escena=6", "tope=2000"],
                                  ["mem=0x80243A20,1", "tope=3000"]])
        self.assertIn("repeat 10\n+30 SY- 4", out)          # 10 abajo en el anillo de G4NJDA → Ino
        rc, out, _ = genera(os.path.join(PAD, "fd_golpe_sg4.pad"), "1", "--libres", "1498")
        self.assertIn("repeat 2\n+30 SY- 4", out)           # Sasuke: 2 abajo en el anillo de SCON4
        self.assertRegex(out, r"repeat 4\n\+60 SY- 4[^\n]*0x17")   # el escenario 0x17 de los originales

    def test_libres_demasiado_alto(self):
        rc, out, err = genera(os.path.join(PAD, "fd_golpe.pad"), "9", "--libres", "2400")
        self.assertNotEqual(rc, 0)
        self.assertIn("antes del final de la acción anterior", err + out)

    def test_menu_plantilla(self):
        tmp = os.environ.get("SCON4_TEST_L2_PAD_DIR", os.path.join(AQUI, "..", "..", "..", "build", "test_l2_pad"))
        os.makedirs(tmp, exist_ok=True)
        pj = os.path.join(tmp, "golpe_9.pad")
        with open(pj, "w") as f:
            f.write(subprocess.run([sys.executable, *UTF8, "-I", os.path.join(PAD, "..", "framedata", "fd_pj.py"),
                                    os.path.join(PAD, "fd_golpe.pad"), "9"], capture_output=True, text=True).stdout)
        rc, out, err = genera(pj, "9", "--libres", "1834", "--menu", "plantilla")
        self.assertEqual(rc, 0, err)
        self.assertEqual(sum(1 for ln in lineas(out) if ln.startswith("ancla")), 1)
        self.assertIn("@200 START 5", out)

    def test_guiones_versionados(self):
        """los guiones de tools/pad/l2/ son los que da l2_pad.py hoy (su línea 1 dice cómo se generaron)"""
        hechos = 0
        for nombre in sorted(os.listdir(AQUI)):
            if not (nombre.startswith("l2_") and nombre.endswith(".pad")):
                continue
            texto = open(os.path.join(AQUI, nombre), encoding="utf-8").read()
            m = re.search(r"generado por tools/pad/l2/l2_pad\.py (\S+) (\d+) --libres (\d+)", texto)
            self.assertIsNotNone(m, nombre)
            rc, out, err = genera(os.path.join(PAD, "..", "..", m.group(1)), m.group(2), "--libres", m.group(3))
            self.assertEqual(rc, 0, err)
            quita = lambda t: re.sub(r"^# RKO \([^)]*\)", "# RKO", t)  # noqa: E731
            self.assertEqual(quita(out), quita(texto), nombre)
            hechos += 1
        self.assertGreaterEqual(hechos, 12)


if __name__ == "__main__":
    unittest.main(verbosity=1)
