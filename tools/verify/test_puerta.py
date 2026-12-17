#!/usr/bin/env python3
# RKO (06/11/26 21:24) — T7.18 (B): pruebas de tools/verify/ssim.py (la métrica fijada) y de tools/verify/puerta.py, SIN datos del juego: imágenes
# sintéticas de 640×480 (ruido suavizado con semilla fija + figuras), escritas en una carpeta fija que se sobrescribe en cada pasada
# (SCON4_TEST_PUERTA_DIR; por defecto build/test_puerta/ del repo, ignorada por git; no se borra nada).
#   1. ssim.py: igual → 1/1/0; ventanas enteras = una SSIM «valid» escrita aparte (convolución 2D con la gaussiana 11×11 normalizada,
#      como ssim_index.m de Wang) hasta 1e-9; bordes reflejados ≠ ventanas enteras cuando el borde cambia; zonas excluidas; teselas
#      enteras; un hueco negro da peor tesela ≈ 0 y R↔B dif. alta con SSIM casi 1.
#   2. puerta.py: manifiesto con comentarios, columnas en otro orden y columnas extra; PASA / FALLA (hueco, canales, desplazado,
#      tamaño), zona excluida, umbral propio, solo_port (OMITE; FALLA si sale plana), faltas (sin captura, sin referencia,
#      --faltas omitir, 77 sin ninguna referencia), golden (IGUAL por md5, PARECIDA, FALLA, --estricto), --tsv, --mapas, errores (2).
# Uso: test_puerta.py   (sale con 0 si todo va bien; ≈ 10 s)
import io
import os
import sys
import unittest
from contextlib import redirect_stderr, redirect_stdout

import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter
from scipy.signal import fftconvolve

AQUI = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, AQUI)
import puerta  # noqa: E402
import ssim  # noqa: E402

DIR = os.environ.get("SCON4_TEST_PUERTA_DIR", os.path.join(AQUI, "..", "..", "build", "test_puerta"))


def imagen(semilla=1, alto=480, ancho=640):
    """ruido suavizado a dos escalas + rectángulos y una diagonal: textura en toda la imagen (como un fondo de combate)"""
    g = np.random.default_rng(semilla)
    z = np.stack([gaussian_filter(g.normal(0, 1, (alto, ancho)), 3) * 9 + gaussian_filter(g.normal(0, 1, (alto, ancho)), 1) * 3
                  for _ in range(3)], -1)
    z = 128 + z * 40
    for i in range(12):
        y0, x0 = g.integers(0, alto - 60), g.integers(0, ancho - 80)
        z[y0:y0 + 50, x0:x0 + 70] = g.integers(0, 256, 3)
    yy, xx = np.mgrid[0:alto, 0:ancho]
    z[np.abs(yy - xx * alto / ancho) < 3] = 250
    return np.clip(z, 0, 255).astype(np.uint8)


def guarda(ruta, a):
    os.makedirs(os.path.dirname(ruta), exist_ok=True)
    Image.fromarray(a).save(ruta)


def wang_valid(a, b):
    x, y = ssim.luma(a), ssim.luma(b)
    r = np.arange(-5, 6)
    w = np.exp(-(r[:, None] ** 2 + r[None, :] ** 2) / (2 * 1.5 ** 2)); w /= w.sum()
    f = lambda z: fftconvolve(z, w, mode="valid")
    mx, my = f(x), f(y)
    sxx, syy, sxy = f(x * x) - mx * mx, f(y * y) - my * my, f(x * y) - mx * my
    return float((((2 * mx * my + ssim.C1) * (2 * sxy + ssim.C2)) / ((mx * mx + my * my + ssim.C1) * (sxx + syy + ssim.C2))).mean())


class Metrica(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.a = imagen(1)
        g = np.random.default_rng(7)
        cls.b = np.clip(cls.a.astype(np.int16) + g.integers(-6, 7, cls.a.shape), 0, 255).astype(np.uint8)

    def test_igual(self):
        r = ssim.metrica(self.a, self.a)
        self.assertAlmostEqual(r["ssim"], 1.0, places=12)
        self.assertAlmostEqual(r["peor"], 1.0, places=12)
        self.assertEqual(r["dif"], 0.0)
        self.assertEqual(r["bajo"], 0.0)

    def test_valid_como_wang(self):
        self.assertLess(abs(ssim.metrica(self.a, self.b)["ssim"] - wang_valid(self.a, self.b)), 1e-9)

    def test_bordes(self):
        c = self.b.copy(); c[:4] = 0; c[-4:] = 255; c[:, :3] = 0
        v, r = ssim.metrica(self.a, c)["ssim"], ssim.metrica(self.a, c, bordes="reflejo")["ssim"]
        self.assertNotAlmostEqual(v, r, places=4)
        self.assertLess(abs(v - wang_valid(self.a, c)), 1e-9)
        # la franja del borde no la ve la SSIM de ventanas enteras, pero sí la dif. RGB (cuenta todos los píxeles)
        self.assertGreater(ssim.metrica(self.a, c)["dif"], ssim.metrica(self.a, self.b)["dif"])
        with self.assertRaises(ValueError):
            ssim.metrica(self.a, self.b, bordes="otro")

    def test_hueco_y_canales(self):
        c = self.a.copy(); c[200:264, 300:364] = 0
        r = ssim.metrica(c, self.a)
        self.assertLess(r["peor"], 0.1)
        x, y = r["peor_xy"]
        self.assertTrue(200 - 16 <= y < 264 and 300 - 16 <= x < 364, r["peor_xy"])
        r = ssim.metrica(self.a[..., ::-1].copy(), self.a)
        self.assertGreater(r["dif"], 8)

    def test_excluir(self):
        c = self.a.copy(); c[200:264, 300:364] = 0
        r = ssim.metrica(c, self.a, excluir="288,192,384,272")   # el hueco y su halo de 5 px (radio de la ventana)
        self.assertAlmostEqual(r["ssim"], 1.0, places=12)
        self.assertEqual(r["dif"], 0.0)
        self.assertAlmostEqual(r["excluido"], 96 * 80 / (640 * 480) * 100, places=6)
        self.assertTrue(ssim.mascara_excluir((480, 640), [(0, 0, 16, 16)])[:16, :16].all())
        self.assertFalse(ssim.mascara_excluir((480, 640), "-").any())
        with self.assertRaises(ValueError):
            ssim.metrica(c, self.a, excluir="0,0,640,480")

    def test_teselas_enteras(self):
        m = np.ones((480, 640)); uso = np.ones((480, 640), dtype=bool); uso[:5] = False
        t, ys, xs = ssim.teselas(m, uso, 16)
        self.assertEqual(t.size, 29 * 40)
        self.assertEqual(int(ys.min()), 16)
        self.assertEqual(ssim.metrica(self.a, self.a, tesela=8)["peor"], 1.0)

    def test_borde(self):   # RKO (06/11/26 22:22) — T7.18 (R): una franja de 8 px en el borde (fuera de las ventanas enteras) la ve la tesela
        for lado in ((slice(None), slice(-8, None)), (slice(-8, None), slice(None)), (slice(0, 8), slice(None))):
            c = self.a.copy(); c[lado] = 0
            r = ssim.metrica(c, self.a)
            self.assertLess(r["peor"], 0.5, lado)
            self.assertGreater(r["ssim"], 0.98, lado)   # la SSIM (ventanas enteras) apenas la ve: por eso cuenta la tesela

    def test_zonas(self):
        c = self.a.copy(); c[400:470, 500:600] = 0
        r = ssim.metrica(c, self.a)
        zs = {z["zona"]: z for z in ssim.zonas(r, c, self.a)}
        self.assertEqual(min(zs, key=lambda n: zs[n]["ssim"]), "suelo.der")


class Puerta(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.d = os.path.abspath(DIR)
        a, b = imagen(1), imagen(2)
        cls.ref, cls.port, cls.gold = os.path.join(cls.d, "ref"), os.path.join(cls.d, "port"), os.path.join(cls.d, "golden")
        g = np.random.default_rng(3)
        ruido = lambda x, k=2: np.clip(x.astype(np.int16) + g.integers(-k, k + 1, x.shape), 0, 255).astype(np.uint8)
        casos = {}
        casos["bien"] = (a, ruido(a))
        h = a.copy(); h[200:264, 300:364] = 0
        casos["hueco"] = (a, h)
        casos["excl"] = (a, h)                       # el mismo hueco, pero dentro de su zona excluida
        casos["canales"] = (a, a[..., ::-1].copy())
        d = a.copy(); d[:, 2:] = a[:, :-2]
        casos["desplazado"] = (a, d)
        casos["propio"] = (a, d)                     # desplazado, pero con umbral propio muy bajo
        casos["azar"] = (a, b)                       # otra imagen: solo_port
        casos["plana"] = (a, np.zeros_like(a))       # solo_port y plana: falla
        casos["tamano"] = (a, a[:240, :320].copy())
        casos["sinref"] = (None, a)
        casos["sinport"] = (a, None)
        for e, (r, p) in casos.items():
            if r is not None: guarda(os.path.join(cls.ref, e + ".png"), r)
            if p is not None: guarda(os.path.join(cls.port, e + ".png"), p)
        # formato est/<estado>/{port,dolphin}.png
        guarda(os.path.join(cls.ref, "carpeta", "dolphin.png"), a)
        guarda(os.path.join(cls.port, "carpeta", "port.png"), ruido(a))
        # golden: igual, parecida, mal
        guarda(os.path.join(cls.gold, "bien.png"), casos["bien"][1])
        guarda(os.path.join(cls.gold, "hueco.png"), a)
        guarda(os.path.join(cls.gold, "azar.png"), ruido(b, 1))     # ±1: cumple GOLDEN (dif. ≈ 0,67)
        guarda(os.path.join(cls.gold, "canales.png"), a)
        cls.man = os.path.join(cls.d, "estados.tsv")
        with open(cls.man, "w") as o:
            o.write("# manifiesto de prueba (comentario)\n")
            o.write("nota\tumbral\testado\tguion\texcluir\n")
            o.write("bueno\t-\tbien\tx.pad\t-\n")
            o.write("hueco negro\t-\thueco\tx.pad\t-\n")
            o.write("# un comentario en medio\n\n")
            o.write("hueco excluido\t-\texcl\tx.pad\t288,192,384,272\n")
            o.write("R↔B\t-\tcanales\tx.pad\t-\n")
            o.write("2 px\t-\tdesplazado\tx.pad\t-\n")
            o.write("2 px tolerado\tssim=0.3,peor=-1,dif=40\tpropio\tx.pad\t-\n")
            o.write("otra imagen\tsolo_port\tazar\tx.pad\t-\n")
            o.write("negra\tsolo_port\tplana\tx.pad\t-\n")
            o.write("pequeña\t-\ttamano\tx.pad\t-\n")
            o.write("sin ref\t-\tsinref\tx.pad\t-\n")
            o.write("sin port\t-\tsinport\tx.pad\t-\n")
            o.write("en carpeta\t-\tcarpeta\tx.pad\t-\n")

    def corre(self, *args):
        out, err = io.StringIO(), io.StringIO()
        with redirect_stdout(out), redirect_stderr(err):
            rc = puerta.main(["--manifiesto", self.man, "--ref", self.ref, "--port", self.port] + list(args))
        return rc, out.getvalue(), err.getvalue()

    def resultado(self, texto, estado):
        for ln in texto.splitlines():
            c = ln.split()
            if c and c[0] == estado and len(c) > 1:
                return c[1]
        return None

    def test_cada_estado(self):
        rc, out, _ = self.corre()
        self.assertEqual(rc, 1)
        espera = {"bien": "PASA", "hueco": "FALLA", "excl": "PASA", "canales": "FALLA", "desplazado": "FALLA", "propio": "PASA",
                  "azar": "OMITE", "plana": "FALLA", "tamano": "FALLA", "sinref": "FALLA", "sinport": "FALLA", "carpeta": "PASA"}
        for e, q in espera.items():
            self.assertEqual(self.resultado(out, e), q, f"{e}\n{out}")
        self.assertIn("NO PASA:", out)
        self.assertRegex(out, r"hueco: .*peor tesela")
        self.assertRegex(out, r"canales: .*dif\. RGB")
        self.assertRegex(out, r"desplazado: SSIM")
        self.assertRegex(out, r"plana: captura PLANA")
        self.assertRegex(out, r"tamano: tamaños distintos")

    def test_pasa(self):
        rc, out, _ = self.corre("--estados", "bien,excl,propio,azar,carpeta")
        self.assertEqual(rc, 0, out)
        self.assertTrue(out.rstrip().endswith("PASA"))

    def test_faltas(self):
        rc, out, _ = self.corre("--estados", "bien,sinref", "--faltas", "omitir")
        self.assertEqual(rc, 0, out)
        self.assertEqual(self.resultado(out, "sinref"), "OMITE")
        rc, _, err = self.corre("--estados", "sinref")
        self.assertEqual(rc, 77, err)
        rc, _, _ = self.corre("--estados", "sinport")
        self.assertEqual(rc, 1)
        out, err = io.StringIO(), io.StringIO()
        with redirect_stdout(out), redirect_stderr(err):
            rc = puerta.main(["--manifiesto", self.man, "--ref", os.path.join(self.d, "no_existe"), "--port", self.port])
        self.assertEqual(rc, 77)

    def test_errores(self):
        self.assertEqual(self.corre("--estados", "no_esta")[0], 2)
        malo = os.path.join(self.d, "malo.tsv")
        with open(malo, "w") as o:
            o.write("estado\tumbral\nbien\tssim=0.9,nada=3\n")
        out, err = io.StringIO(), io.StringIO()
        with redirect_stdout(out), redirect_stderr(err):
            rc = puerta.main(["--manifiesto", malo, "--ref", self.ref, "--port", self.port])
        self.assertEqual(rc, 2)
        self.assertIn("umbral desconocido", err.getvalue())
        with open(malo, "w") as o:
            o.write("id\tumbral\nbien\t-\n")
        with redirect_stdout(out), redirect_stderr(err):
            self.assertEqual(puerta.main(["--manifiesto", malo, "--ref", self.ref, "--port", self.port]), 2)

    def test_golden(self):
        out, err = io.StringIO(), io.StringIO()
        args = ["--manifiesto", self.man, "--ref", self.gold, "--port", self.port, "--modo", "golden", "--estados", "bien,hueco,azar,canales"]
        with redirect_stdout(out), redirect_stderr(err):
            rc = puerta.main(args)
        t = out.getvalue()
        self.assertEqual(rc, 1, t)
        self.assertEqual(self.resultado(t, "bien"), "IGUAL")
        self.assertEqual(self.resultado(t, "azar"), "PARECIDA")     # solo_port sí se juzga en golden
        self.assertEqual(self.resultado(t, "hueco"), "FALLA")
        self.assertEqual(self.resultado(t, "canales"), "FALLA")
        out = io.StringIO()
        with redirect_stdout(out), redirect_stderr(err):
            rc = puerta.main(args[:-1] + ["bien,azar"] + ["--estricto"])
        self.assertEqual(rc, 1, out.getvalue())
        self.assertEqual(self.resultado(out.getvalue(), "azar"), "FALLA")
        out = io.StringIO()
        with redirect_stdout(out), redirect_stderr(err):
            self.assertEqual(puerta.main(args[:-1] + ["bien,azar"]), 0)

    def test_tsv_mapas_informe(self):
        tsv, mapas, inf = os.path.join(self.d, "cifras.tsv"), os.path.join(self.d, "mapas"), os.path.join(self.d, "informe.txt")
        rc, out, _ = self.corre("--tsv", tsv, "--mapas", mapas, "--informe", inf)
        self.assertEqual(rc, 1)
        with open(tsv, encoding="utf-8") as f:   # T7.18 (R): sin ResourceWarning
            filas = [l.rstrip("\n").split("\t") for l in f]
        self.assertEqual(filas[0][:3], ["estado", "resultado", "ssim"])
        self.assertTrue(all(len(f) == len(filas[0]) for f in filas), filas)
        self.assertEqual({f[0]: f[1] for f in filas[1:]}["hueco"], "FALLA")
        self.assertTrue(os.path.isfile(os.path.join(mapas, "hueco.png")))
        with open(inf, encoding="utf-8") as f:
            self.assertEqual(f.read(), out)


if __name__ == "__main__":
    unittest.main(verbosity=1)
