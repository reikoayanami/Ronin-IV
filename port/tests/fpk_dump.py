#!/usr/bin/env python3
# RKO (13/11/26 22:25) — T7.24b (A): prueba de `scon4-core fpk` (port/src/core/fpk_dump.c), la orden que lista y extrae los .fpk con el
# C del port (slib_pack.c, slib_file.c, dvd.c):
#   1  muestra de G4NJDA: los ficheros de unos .fpk con su tamaño y FNV-1a frente a los de tools/fpk_ref.py (descompresor
#      independiente en Python; en el repo solo van los hashes) y el listado del disco (439 .fpk, 2476 ficheros);
#   2  --extraer: los ficheros escritos tienen el tamaño y el hash de la tabla; dentro del repo y fuera de build/ se niega;
#   3  errores claros sin caerse: ISO que no está, ruta que no existe, ruta que no es .fpk, uso;
#   4  ISO SINTÉTICA (cabecera y DOL de la ISO del usuario + un FST y unos .fpk hechos aquí, sin datos del juego dentro de ellos): un
#      .fpk bueno (LZS y sin comprimir), tabla fuera de sitio, datos fuera del fichero, demasiado corto, LZS que no cuadra y un LZS
#      sin marca de fin que se sale del búfer (da en la página de guarda: la orden lo cuenta, rehace la RAM y sigue con
#      la entrada siguiente);
#   5  con orig/SG4JDA, una muestra de SG4JDA y su listado (503 .fpk, 2735 ficheros).
# Sin orig/G4NJDA/G4NJDA.iso, SALTA (77). Uso: fpk_dump.py SCON4-CORE ISO_G4NJDA ISO_SG4JDA CARPETA   (CARPETA dentro de build/)
import os
import struct
import subprocess
import sys

core, iso, iso_sg4, carpeta = sys.argv[1:5]
if not os.path.isfile(iso):
    print(f"fpk_dump: SALTA (77): falta {iso}")
    sys.exit(77)
os.makedirs(carpeta, exist_ok=True)
fallos = 0


def mal(msg):
    global fallos
    fallos += 1
    print("FALLO", msg)


def fnv1a(b):
    h = 0x811C9DC5
    for x in b:
        h = ((h ^ x) * 0x01000193) & 0xFFFFFFFF
    return h


def orden(*args):
    r = subprocess.run([core, "fpk", *args], capture_output=True, text=True, timeout=900)
    if r.returncode < 0:
        mal(f"fpk {' '.join(args)}: se cae con la señal {-r.returncode}")
    return r


def filas(r):
    return [tuple(l.split("\t")) for l in r.stdout.splitlines() if l and not l.startswith("#")]


# fpk → [(nombre, comprimido, tamaño, fnv1a)]; de `python3 tools/fpk_ref.py ISO --todos` (T7.24b)
MUESTRA_G4 = {
    "fpack/chr/obo1000.fpk": [  # la de port/tests/test_slib_pack.c
        ("hr/obo/0000.mot", 41316, 93840, "BE99A378"), ("hr/obo/0001.mot", 1389, 2768, "BACBC54B"),
        ("hr/obo/1000.dat", 14742, 18995, "3FB9D0E1"), ("hr/obo/1000.jcv", 32, 36, "B3D84C57"),
        ("hr/obo/1000.txg", 2204, 4160, "D0FA3B08"), ("hr/obo/1001.txg", 1715, 4160, "F3DDDF6B"),
        ("hr/obo/1100.dat", 2230, 5659, "C3247C21"), ("hr/obo/1100.jcv", 35, 40, "DAFA255D"),
        ("hr/obo/1300.txg", 9016, 49376, "7D51DDA4"), ("hr/obo/2000.ptl", 79, 122, "6EF59091"),
        ("hr/obo/2000.ref", 4, 4, "4B95F515"), ("hr/obo/2000.txg", 418, 16448, "6DA9FEAB"),
    ],
}
# fpk → (ficheros, FNV-1a de sus líneas del TSV, con su '\n'): el más grande (8 MiB), los nombres en Shift-JIS (game0006), uno con
# ficheros sin comprimir (gar1000), un escenario y una historia; en SG4JDA, un .fpk que G4NJDA no tiene (ank0200)
COMPACTA_G4 = {
    "fpack/gall0004.fpk": (1, "9D28DD42"), "fpack/game0006.fpk": (47, "FF37E11F"), "fpack/stg/0010000.fpk": (13, "627B2D48"),
    "fpack/story/story0032.fpk": (1, "77C814F9"), "fpack/chr/gar1000.fpk": (42, "95F700B3"),
}
COMPACTA_SG4 = {
    "fpack/chr/ank0200.fpk": (2, "305A8892"), "fpack/game0006.fpk": (47, "7BD397E0"), "fpack/gall0004.fpk": (1, "F5E10702"),
    "fpack/chr/nar1000.fpk": (40, "C5890907"),
}
LISTADO = {"G4NJDA": (439, 2476), "SG4JDA": (503, 2735)}


def muestra(isof, tabla, tag):
    for pk, esperado in tabla.items():
        r = orden(isof, pk)
        got = filas(r)
        want = [(pk, n, str(c), str(s), h) for n, c, s, h in esperado]
        if r.returncode != 0 or got != want:
            mal(f"{tag} {pk}: rc={r.returncode}\n  sale:     {got[:3]}…\n  esperado: {want[:3]}…\n{r.stderr}")
        else:
            print(f"{tag} {pk}: {len(got)} ficheros iguales")


def compacta(isof, tabla, tag):
    for pk, (n, h) in tabla.items():
        r = orden(isof, pk)
        lineas = [l + "\n" for l in r.stdout.splitlines() if l and not l.startswith("#")]
        got = (len(lineas), f"{fnv1a(''.join(lineas).encode('ascii', 'replace')):08X}")
        if r.returncode != 0 or got != (n, h):
            mal(f"{tag} {pk}: rc={r.returncode}, {got} (esperado {(n, h)})\n{r.stderr}")
        else:
            print(f"{tag} {pk}: {n} ficheros iguales")


def listado(isof, tag):
    r = orden(isof)
    f = filas(r)
    n_fpk, n_fich = LISTADO[tag]
    total = sum(int(x[2]) for x in f if x[2] != "-")
    if r.returncode != 0 or len(f) != n_fpk or total != n_fich:
        mal(f"{tag} listado: rc={r.returncode}, {len(f)} .fpk y {total} ficheros (esperados {n_fpk} y {n_fich})\n{r.stderr[-500:]}")
    else:
        print(f"{tag} listado: {n_fpk} .fpk, {n_fich} ficheros")


# ---- 1: muestra y listado de G4NJDA ----
muestra(iso, MUESTRA_G4, "G4NJDA")
compacta(iso, COMPACTA_G4, "G4NJDA")
listado(iso, "G4NJDA")

# ---- 2: --extraer ----
dest = os.path.join(carpeta, "extraer")
r = orden(iso, "fpack/chr/obo1000.fpk", "--extraer", dest)
if r.returncode != 0:
    mal(f"--extraer: rc={r.returncode}\n{r.stderr}")
for n, c, s, h in MUESTRA_G4["fpack/chr/obo1000.fpk"]:
    p = os.path.join(dest, n)
    try:
        b = open(p, "rb").read()
    except OSError as e:
        mal(f"--extraer: {e}")
        continue
    if len(b) != s or f"{fnv1a(b):08X}" != h:
        mal(f"--extraer: {p}: {len(b)} B, {fnv1a(b):08X} (esperado {s} B, {h})")
print("--extraer: 12 ficheros escritos y comprobados")
repo = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
prohibido = os.path.join(repo, "port", "fpk_dump_no_debe_existir")
r = orden(iso, "fpack/chr/obo1000.fpk", "--extraer", prohibido)
if r.returncode != 1 or "fuera de su build/" not in r.stderr or os.path.exists(prohibido):
    mal(f"--extraer dentro del repo: rc={r.returncode}, existe={os.path.exists(prohibido)}\n{r.stderr}")
else:
    print("--extraer dentro del repo y fuera de build/: se niega sin crear nada")

# ---- 3: errores ----
for args, rc, texto in [
    ((os.path.join(carpeta, "no-hay.iso"),), 1, "no se puede leer la ISO"),
    ((iso, "fpack/chr/zzz9999.fpk"), 1, "no está en el disco"),
    ((iso, "opening.bnr"), 1, "no es una ruta .fpk"),
    ((), 2, "uso:"),
    ((iso, "--todos", "fpack/chr/obo1000.fpk"), 2, "uso:"),
]:
    r = orden(*args)
    if r.returncode != rc or texto not in r.stderr:
        mal(f"error {args}: rc={r.returncode} (esperado {rc}), stderr={r.stderr.strip()[:200]!r}")
    else:
        print(f"error {args[1:] or args}: rc={rc}, «{texto}»")


# ---- 4: ISO sintética ----
def be32(b, o):
    return struct.unpack_from(">I", b, o)[0]


def fpk(entradas, tabla=0x10):
    """entradas: (nombre, datos, tamaño) → .fpk (cabecera 0x10, tabla, datos alineados a 32)"""
    cuerpo = bytearray()
    base = 0x10 + 32 * len(entradas)
    base = (base + 0x1F) & ~0x1F
    filas_ = []
    for nombre, datos, tam in entradas:
        off = base + len(cuerpo)
        filas_.append(struct.pack(">16sIIII", nombre.encode(), 0, off, len(datos), tam))
        cuerpo += datos + bytes(-len(datos) % 32)
    cab = struct.pack(">IiII", 0, len(entradas), tabla, base + len(cuerpo))
    t = cab + b"".join(filas_)
    return t + bytes(base - len(t)) + cuerpo


ABC = bytes([0xE4, 0x41, 0x42, 0x43, 0xFD, 0x80, 0x00, 0x00, 0x00])  # LZS de "ABCABCA" (port/tests/test_slib_pack.c)
SINFIN = bytes([0x55] + [0xFF, 0xF8, 0xFF] * 4) * 21000  # 4 copias largas de 256 B por grupo, sin fin: ~21 MiB > la RAM
paquetes = {
    "bueno.fpk": fpk([("a/abc.bin", ABC, 7), ("a/xyz.bin", b"xyz", 3)]),
    "tabla.fpk": fpk([("a/abc.bin", ABC, 7)], tabla=0x20),
    "fuera.fpk": bytearray(fpk([("a/abc.bin", ABC, 7)])),
    "corto.fpk": bytes(8),
    "cuadra.fpk": fpk([("a/abc.bin", ABC, 8)]),
    "sinfin.fpk": fpk([("a/sinfin.bin", SINFIN, 64), ("a/abc.bin", ABC, 7)]),
}
struct.pack_into(">I", paquetes["fuera.fpk"], 0x10 + 0x14, 0x100000)  # offset de la entrada 0 fuera del fichero
with open(iso, "rb") as f:
    cab = bytearray(f.read(0x2440))
    dol_off = be32(cab, 0x420)
    f.seek(dol_off)
    dh = f.read(0x100)
    dol_len = max([0x100] + [be32(dh, 4 * i) + be32(dh, 0x90 + 4 * i) for i in range(18) if be32(dh, 0x90 + 4 * i)])
    f.seek(dol_off)
    dol = f.read(dol_len)
nombres = list(paquetes)
cadenas = b"".join(n.encode() + b"\0" for n in nombres)
fst_size = 12 * (1 + len(nombres)) + len(cadenas)
fst_off = 0x10000 + ((len(dol) + 0xFFFF) & ~0xFFFF)
datos_off = fst_off + ((fst_size + 0x7FFF) & ~0x7FFF)
fst = bytearray(struct.pack(">III", 0x01000000, 0, 1 + len(nombres)))
img = bytearray()
pos = datos_off
noff = 0
for n in nombres:
    fst += struct.pack(">III", noff, pos + len(img) - datos_off + datos_off, len(paquetes[n]))
    noff += len(n) + 1
    img += paquetes[n] + bytes(-len(paquetes[n]) % 0x8000)
fst += cadenas
struct.pack_into(">IIII", cab, 0x420, 0x10000, fst_off, fst_size, fst_size)
sint = os.path.join(carpeta, "sintetica.iso")
with open(sint, "wb") as f:
    f.write(cab + bytes(0x10000 - len(cab)) + dol + bytes(fst_off - 0x10000 - len(dol)) + fst
            + bytes(datos_off - fst_off - len(fst)) + img + bytes(0x10000))
r = orden(sint, "--todos")
got = filas(r)
abc = f"{fnv1a(b'ABCABCA'):08X}"
want_ok = [("bueno.fpk", "a/abc.bin", "9", "7", abc), ("bueno.fpk", "a/xyz.bin", "3", "3", f"{fnv1a(b'xyz'):08X}"),
           ("cuadra.fpk", "a/abc.bin", "9", "8", "-"), ("sinfin.fpk", "a/sinfin.bin", str(len(SINFIN)), "64", "-"),
           ("sinfin.fpk", "a/abc.bin", "9", "7", abc)]
if got != want_ok:
    mal(f"sintética: sale {got}\n  esperado {want_ok}")
for texto in ["tabla.fpk: .fpk dañado: tabla en 0x20", "fuera.fpk: .fpk dañado: entrada 0 (a/abc.bin): datos fuera del fichero",
              "corto.fpk: demasiado corto", "cuadra.fpk: a/abc.bin: .fpk dañado: FPACK_Load da 0 B",
              "sinfin.fpk: a/sinfin.bin: .fpk dañado: el C del juego se cae", "fpk: 6 .fpk, 5 ficheros (1 sin comprimir), 5 errores"]:
    if texto not in r.stderr:
        mal(f"sintética: falta «{texto}» en stderr:\n{r.stderr}")
if r.returncode != 1:
    mal(f"sintética: rc={r.returncode} (esperado 1)")
if fallos == 0:
    print("sintética: 6 .fpk (1 bueno, 5 dañados) → 3 ficheros buenos, 5 errores claros, sin caerse")

# ---- 5: SG4JDA ----
if os.path.isfile(iso_sg4):
    compacta(iso_sg4, COMPACTA_SG4, "SG4JDA")
    listado(iso_sg4, "SG4JDA")
else:
    print(f"SG4JDA: no está ({iso_sg4}): se salta esa parte")

print(f"fpk_dump: {'FALLO' if fallos else 'OK'}")
sys.exit(1 if fallos else 0)
