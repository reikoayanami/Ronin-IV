#!/usr/bin/env python3
# RKO (12/11/26 21:44) — T7.22 (B): pruebas de tools/verify/l2_combate.py SIN datos del juego: volcados de frame data sintéticos (las columnas de
# SCON4_FRAMEDATA, valores inventados) en una carpeta fija que se sobrescribe en cada pasada (SCON4_TEST_L2_DIR; por defecto
# build/test_l2_combate/ del repo; no se borra nada). Casos: idénticos; el mismo combate con otra ancla (--ancla-b, --err-b con la
# última ancla o la --k); un campo distinto (primer frame, hueco, campo y tramos); floats (redondeo a 2 decimales y --tol-pos); «-»
# sin dato; hexadecimal; cajas troceadas; desfase interno medido con --desfase auto; columna «rel» del conversor de Dolphin; rangos
# distintos (aviso y solo el común); nada en común (2); --campos todos/lista; las tablas de framedata.py; «libres».
# Uso: test_l2_combate.py   (sale con 0 si todo va bien; < 1 s)
# RKO (12/11/26 22:30) — T7.22 (R): los errores salen con 2 (antes SystemExit = 1, el DISTINTO); «-0.00» ≠ «0.00» con tol 0; columnas «sin extraer».
import io
import json
import os
import sys
import unittest
from contextlib import redirect_stdout

AQUI = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, AQUI)
import l2_combate  # noqa: E402

DIR = os.environ.get("SCON4_TEST_L2_DIR", os.path.join(AQUI, "..", "..", "build", "test_l2_combate"))
COLS = ("frame escena hueco pj nombre cpu vida vmax ult_dano guardia gmax chakra pedida curso defecto mov fa vel anim x y z suelo ang "
        "ent ent_nueva f0 f128 f12c f130 f138 f140 f148 f87c libre g_espera g_dur g_fin g_activo g_nuevo g_num g_dano g_aturd g_guardia "
        "g_ang g_dir n_recib golpe_recib hitstun blockstun suelo_espera guard12c guard87c cajas esferas").split()


def fila(frame, hueco, i):
    """una fila sintética: el luchador anda (x crece), ataca cada 50 frames (curso 160, fa 1…) y el rival pierde vida"""
    ciclo = i % 50
    d = {c: "0" for c in COLS}
    d.update(frame=str(frame), escena="6", hueco=str(hueco), pj=str(9 if hueco == 0 else 8), nombre="ino" if hueco == 0 else "nar",
             vida=str(220 - (i // 50) * 11 if hueco == 1 else 220), vmax="220", curso=str(160 if ciclo < 20 and hueco == 0 else 1),
             fa=str(ciclo + 1 if ciclo < 20 else ciclo - 19), vel="256", anim=f"{ciclo:.2f}", x=f"{(i * 0.37 + hueco * 10):.2f}",
             y="0.00", z=f"{-hueco * 1.5:.2f}", suelo="0.00", ang="16384", ent="400" if hueco == 0 else "0", ent_nueva="0",
             f12c="10000000", libre="1" if ciclo >= 20 else "0", g_espera=str(max(0, 14 - ciclo)), g_dur="-1", g_fin="-1",
             g_activo="1" if 14 <= ciclo < 16 else "0", cajas="0:1:5:2.50:1.00,2.00,3.00:1.10,2.10,3.10" if 14 <= ciclo < 16 else "-",
             esferas="0:4:1:3.00:0.00,5.00,0.00/0")
    return d


def escribe(nombre, filas, cols=COLS, cab=True):
    os.makedirs(DIR, exist_ok=True)
    p = os.path.join(DIR, nombre)
    with open(p, "w", encoding="utf-8") as f:
        if cab:
            f.write("# RKO — SCON4_FRAMEDATA (sintético de test_l2_combate.py)\n")
        f.write("\t".join(cols) + "\n")
        for r in filas:
            f.write("\t".join(str(r.get(c, "-")) for c in cols) + "\n")
    return p


def volcado(F0, n=300, huecos=(0, 1), cambia=None):
    out = []
    for i in range(n):
        for h in huecos:
            r = fila(F0 + i, h, i)
            if cambia:
                cambia(r, i, h)
            out.append(r)
    return out


def corre(*argv):
    buf = io.StringIO()
    with redirect_stdout(buf):
        rc = l2_combate.main(list(argv))
    return rc, buf.getvalue()


class Comparar(unittest.TestCase):
    def setUp(self):
        self.a = escribe("a.tsv", volcado(1000))

    def test_identicos(self):
        rc, out = corre("comparar", self.a, self.a)
        self.assertEqual(rc, 0, out)
        self.assertIn("RESULTADO: IGUAL", out)

    def test_otra_ancla(self):
        b = escribe("b_ancla.tsv", volcado(5000))
        rc, out = corre("comparar", self.a, b, "--ancla-a", "1000", "--ancla-b", "5000")
        self.assertEqual(rc, 0, out)
        err = os.path.join(DIR, "b.err")
        with open(err, "w") as f:
            f.write("SEED 0x00C0FFEE\nANCLA 0 f=73 escena=3 modo=0\nANCLA 1 f=4990 escena=6 modo=6\nANCLA 2 f=5000 escena=6 modo=6\r\n")
        rc, out = corre("comparar", self.a, b, "--ancla-a", "1000", "--err-b", err)
        self.assertEqual(rc, 0, out)
        self.assertIn("ancla 2 f=5000", out)
        rc, out = corre("comparar", self.a, b, "--ancla-a", "1000", "--err-b", err, "--k", "1")   # ancla equivocada: todo corrido
        self.assertEqual(rc, 1, out)
        self.assertEqual(corre("comparar", self.a, b, "--err-a", err, "--err-b", err, "--k", "7")[0], 2)   # T7.22 (R): error = 2

    def test_un_campo(self):
        def cambia(r, i, h):
            if h == 1 and 120 <= i < 125:
                r["curso"] = "30"
        b = escribe("b_campo.tsv", volcado(1000, cambia=cambia))
        j = os.path.join(DIR, "b_campo.json")
        rc, out = corre("comparar", self.a, b, "--json", j)
        self.assertEqual(rc, 1, out)
        self.assertIn("primer distinto: rel 1120 (A frame 1120, B frame 1120), hueco 1, campo curso: A=1 B=30", out)
        r = json.load(open(j))
        self.assertEqual(r["resultado"], "DISTINTO")
        self.assertEqual(r["por_campo"]["curso"]["distintos"], 5)
        self.assertEqual(r["por_campo"]["fa"]["distintos"], 0)
        self.assertEqual(r["tramos"], [[1120, 1124, 1, ["curso"]]])
        self.assertIn("contexto (hueco 1", out)

    def test_floats(self):
        def mas(dx):
            def cambia(r, i, h):
                if i == 77 and h == 0:
                    r["x"] = f"{float(r['x']) + dx:.4f}"
            return cambia
        b = escribe("b_f1.tsv", volcado(1000, cambia=mas(0.004)))     # mismo valor con 2 decimales
        self.assertEqual(corre("comparar", self.a, b)[0], 0)
        b = escribe("b_f2.tsv", volcado(1000, cambia=mas(0.01)))      # un centésimo
        rc, out = corre("comparar", self.a, b)
        self.assertEqual(rc, 1, out)
        self.assertIn("campo x", out)
        self.assertEqual(corre("comparar", self.a, b, "--tol-pos", "0.01")[0], 0)
        b = escribe("b_f3.tsv", volcado(1000, cambia=mas(0.5)))
        self.assertEqual(corre("comparar", self.a, b, "--tol-pos", "0.01")[0], 1)

    def test_signo_del_cero(self):   # T7.22 (R): un float con otro signo es otro float, aunque los dos se escriban como 0.00
        def menos(r, i, h):
            if i == 30 and h == 0: r["y"] = "-0.00"
        b = escribe("b_cero.tsv", volcado(1000, cambia=menos))
        rc, out = corre("comparar", self.a, b)
        self.assertEqual(rc, 1, out)
        self.assertIn("campo y: A=0.00 B=-0.00", out)
        self.assertEqual(corre("comparar", self.a, b, "--tol-pos", "0.01")[0], 0)

    def test_sin_extraer(self):   # T7.22 (R): Dolphin sin =cajas,esferas (fd.hooks): sus «-» no son «ninguna caja»
        filas = [dict(r, cajas="-", esferas="-") for r in volcado(1000)]
        b = escribe("b_sin.tsv", filas)
        self.assertEqual(corre("comparar", self.a, b)[0], 1)            # sin la cabecera: n_cajas 1 frente a 0
        with open(b) as f: texto = f.read()
        with open(b, "w") as f: f.write("# fd_tdol: sin extraer: cajas esferas\n" + texto)
        j = os.path.join(DIR, "b_sin.json")
        rc, out = corre("comparar", self.a, b, "--campos", "todos", "--json", j)
        self.assertEqual(rc, 0, out)
        r = json.load(open(j))
        self.assertEqual(r["por_campo"]["n_cajas"]["comparados"], 0)
        self.assertEqual(r["por_campo"]["esferas"]["sin_dato"], 600)

    def test_sin_dato_y_hex(self):
        def cambia(r, i, h):
            r["chakra"] = "-"; r["g_fin"] = "-"
            if r["ent"] == "400": r["ent"] = "0400"
        b = escribe("b_guion.tsv", volcado(1000, cambia=cambia))
        j = os.path.join(DIR, "b_guion.json")
        rc, out = corre("comparar", self.a, b, "--json", j)
        self.assertEqual(rc, 0, out)
        r = json.load(open(j))
        self.assertEqual(r["por_campo"]["chakra"]["comparados"], 0)
        self.assertEqual(r["por_campo"]["chakra"]["sin_dato"], 600)

    def test_cajas(self):
        def cambia(r, i, h):
            if r["cajas"] != "-" and i == 64:
                r["cajas"] = r["cajas"].replace("3.10", "3.30")
        b = escribe("b_cajas.tsv", volcado(1000, cambia=cambia))
        self.assertEqual(corre("comparar", self.a, b)[0], 0)     # «l2»: solo el número de cajas
        rc, out = corre("comparar", self.a, b, "--campos", "cajas")
        self.assertEqual(rc, 1, out)
        self.assertEqual(corre("comparar", self.a, b, "--campos", "cajas", "--tol-pos", "0.25")[0], 0)

        def quita(r, i, h):
            if i == 64: r["cajas"] = "-"
        b = escribe("b_cajas2.tsv", volcado(1000, cambia=quita))
        rc, out = corre("comparar", self.a, b)
        self.assertEqual(rc, 1, out)
        self.assertIn("campo n_cajas", out)

    def test_desfase_auto(self):
        # B lleva 2 frames de retraso dentro de la escena: la fila rel r de A es la r+2 de B
        b = escribe("b_desfase.tsv", [dict(r, frame=str(int(r["frame"]) + 2)) for r in volcado(1000)])
        self.assertEqual(corre("comparar", self.a, b)[0], 1)
        rc, out = corre("comparar", self.a, b, "--desfase", "auto")
        self.assertEqual(rc, 0, out)
        self.assertIn("desfase +2", out)
        self.assertEqual(corre("comparar", self.a, b, "--desfase", "2")[0], 0)

    def test_columna_rel(self):
        cols = COLS[:1] + ["rel"] + COLS[1:]
        filas = [dict(r, rel=str(int(r["frame"]) - 9000)) for r in volcado(9000)]
        filas.insert(0, dict(fila(8000, 0, 0), rel="-"))   # una fila sin ancla todavía: se ignora
        b = escribe("b_rel.tsv", filas, cols)
        rc, out = corre("comparar", self.a, b, "--ancla-a", "1000")
        self.assertEqual(rc, 0, out)
        self.assertIn("columna rel", out)
        # fd_tdol.py: columnas «ancla» y «rel» al final, rel desde la última ancla disparada (las filas de la ancla 2 repiten rel)
        cols = COLS + ["ancla", "rel"]
        filas = [dict(fila(8000 + i, h, i), ancla="2", rel=str(i)) for i in range(200) for h in (0, 1)]
        filas += [dict(r, ancla="3", rel=str(int(r["frame"]) - 9000)) for r in volcado(9000)]
        b = escribe("b_ancla_rel.tsv", filas, cols)
        rc, out = corre("comparar", self.a, b, "--ancla-a", "1000")
        self.assertEqual(rc, 0, out)
        self.assertIn("columnas ancla/rel (ancla 3)", out)
        rc, out = corre("comparar", b, b, "--k", "2")
        self.assertEqual(rc, 0, out)
        self.assertIn("ancla 2", out)
        self.assertEqual(corre("comparar", b, b, "--k", "5")[0], 2)

    def test_rangos(self):
        b = escribe("b_corto.tsv", volcado(1000, n=150))
        rc, out = corre("comparar", self.a, b)
        self.assertEqual(rc, 0, out)
        self.assertIn("AVISO: hueco 0", out)
        b = escribe("b_lejos.tsv", volcado(90000))
        self.assertEqual(corre("comparar", self.a, b)[0], 2)

    def test_huecos_y_campos(self):
        b = escribe("b_tres.tsv", volcado(1000, huecos=(0, 1, 11)))
        rc, out = corre("comparar", self.a, b)
        self.assertEqual(rc, 0, out)
        self.assertIn("huecos solo en A: []  solo en B: [11]", out)
        self.assertEqual(corre("comparar", self.a, b, "--huecos", "0,11")[0], 2)
        self.assertEqual(corre("comparar", self.a, b, "--campos", "x,vida")[0], 0)
        self.assertEqual(corre("comparar", self.a, b, "--campos", "x,noexiste")[0], 2)
        rc, out = corre("comparar", self.a, b, "--campos", "todos")
        self.assertEqual(rc, 0, out)
        self.assertNotIn("nombre", out.split("campos:")[1].split("\n")[0])


class Tablas(unittest.TestCase):
    CAB = "accion\tmov\tn_aire\tn_golpe\tarranque\tactivos\ttotal\tventaja_golpe\tdano\n"

    def escribe(self, nombre, filas):
        p = os.path.join(DIR, nombre)
        os.makedirs(DIR, exist_ok=True)
        with open(p, "w") as f:
            f.write(self.CAB + "".join("\t".join(r) + "\n" for r in filas))
        return p

    def test_tablas(self):
        A = [["160", "0", "0", "1", "15", "2", "45", "5", "11"], ["161", "1", "0", "1", "14", "7", "54", "84", "15"]]
        a = self.escribe("t_a.tsv", A)
        rc, out = corre("tablas", a, a)
        self.assertEqual(rc, 0, out)
        self.assertIn("2/2 acciones iguales", out)
        B = [A[0][:6] + ["46"] + A[0][7:], A[1], ["400", "240", "1", "0", "-", "0", "48", "-", "-"]]
        b = self.escribe("t_b.tsv", B)
        rc, out = corre("tablas", a, b)
        self.assertEqual(rc, 1, out)
        self.assertIn("160\tDISTINTA\ttotal: 45 → 46", out)
        self.assertIn("400\tsolo B", out)


class Libres(unittest.TestCase):
    def test_libres(self):
        def cambia(r, i, h):
            r["libre"] = "1" if i >= 40 else "0"
        a = escribe("l.tsv", volcado(1000, cambia=cambia))
        rc, out = corre("libres", a)
        self.assertEqual((rc, out.strip()), (0, "1041"))


if __name__ == "__main__":
    unittest.main(verbosity=1)
