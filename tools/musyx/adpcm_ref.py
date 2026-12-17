#!/usr/bin/env python3
# RKO (20/11/26 01:29) — T8.16 (B): DECODIFICADOR DE REFERENCIA del DSP-ADPCM de las muestras de MusyX, escrito aparte del C del port
# (port/src/audio/mx_voz.c, que trabaja con DIRECCIONES de nibble como el acelerador de la DSP; este, con ÍNDICES de muestra y tramas de
# 14, como el backend de PC de AxioDL, hw_pc_decode.c, MIT, solo leído) para comprobar el C bit a bit:
#   - vectores sintéticos (datos al azar con semilla fija, no del juego) → port/tests/mx_voz_vectores.inc (se versiona);
#   - muestras reales de los bancos de la ISO (.sdi + .sam dentro de los .fpk) → contenedores .mxv y su decodificación .ref en una carpeta
#     de build/ (datos del juego: NUNCA se versionan). `test_mx_voz --decodifica X.mxv X.c` decodifica con el C y `comparar` lo cruza.
# La fórmula (la de todos los decodificadores DSP-ADPCM): s = sat16((nib·2^(ps&15)·2048 + 1024 + c0·yn1 + c1·yn2) >> 11), escrita aquí
# como división entera con suelo de Python (otra forma que el C). Contexto: al empezar, ps = initialPS sin leer la cabecera (la dirección
# inicial de MusyX ya la salta: base + 2); en cada trama nueva, ps = su cabecera; al volver al bucle, ps = loopPS, yn1 = loopY1,
# yn2 = loopY0 (como el _PB que escribe salBuildCommandList) sin leer la cabecera de esa trama; sin bucle, al acabar sigue con el búfer de
# ceros de la ARAM (loopAddress = dspARAMZeroBuffer) con el mismo contexto de bucle.
#
# Uso:  adpcm_ref.py vectores                        → escribe port/tests/mx_voz_vectores.inc
#       adpcm_ref.py extraer ISO DIR [--max N]       → DIR/NNNN.mxv y DIR/NNNN.ref (s16 LE) de las muestras ADPCM de los bancos
#       adpcm_ref.py comparar DIR                    → cruza DIR/NNNN.ref con DIR/NNNN.c (lo que escribe test_mx_voz --decodifica)
import os
import random
import struct
import sys
import time

RAIZ = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(RAIZ, "tools"))


def sat16(x):
    return -32768 if x < -32768 else (32767 if x > 32767 else x)


def decodificar(sam, length, loop, looplen, ips, lps, ly0, ly1, coef, n_out):
    """n_out muestras de la muestra (sam: bytes de sus tramas de 8 B), con su bucle o, sin él, el búfer de ceros detrás"""
    bucle = looplen != 0
    fin = loop + looplen if bucle else length
    src, pos, ceros = sam, 0, False
    yn1 = yn2 = 0
    ps, inicial = ips, True
    out = []
    for _ in range(n_out):
        if not ceros and pos >= fin:
            if bucle:
                pos = loop
            else:
                src, pos, ceros = None, 0, True
            ps, yn1, yn2, inicial = lps, ly1, ly0, True
        trama, dentro = divmod(pos, 14)
        def byte(i):
            if src is None:
                return 0
            return src[i] if i < len(src) else 0
        if dentro == 0 and not inicial:
            ps = byte(trama * 8)
        inicial = False
        b = byte(trama * 8 + 1 + dentro // 2)
        nib = (b >> 4) if dentro % 2 == 0 else (b & 15)
        if nib >= 8:
            nib -= 16
        k = (ps >> 4) & 7
        num = nib * (1 << (ps & 15)) * 2048 + 1024 + coef[2 * k] * yn1 + coef[2 * k + 1] * yn2
        s = sat16(num // 2048)
        yn2, yn1 = yn1, s
        out.append(s)
        pos += 1
    return out


# ---------------------------------------------------------------- contenedor .mxv (little-endian)
def escribir_mxv(ruta, length, loop, looplen, ips, lps, ly0, ly1, coef, n_out, sam):
    with open(ruta, "wb") as f:
        f.write(b"MXV1")
        f.write(struct.pack("<IIIII", 0, n_out, length, loop, looplen))
        f.write(struct.pack("<BBhh", ips, lps, ly0, ly1))
        f.write(struct.pack("<16h", *coef))
        f.write(struct.pack("<I", len(sam)))
        f.write(sam)


def caso_al_azar(r, n_tramas, bucle):
    length = n_tramas * 14 - r.randrange(14)
    sam = bytearray()
    for t in range(n_tramas):
        sam.append(r.randrange(8) << 4 | r.randrange(13))   # pred 0-7, escala 0-12
        sam.extend(r.randrange(256) for _ in range(7))
    coef = [r.randrange(-4096, 4096) for _ in range(16)]
    if r.random() < 0.3:   # coeficientes grandes: saturaciones
        coef = [r.randrange(-32768, 32768) for _ in range(16)]
    if bucle:
        loop = r.randrange(length - 1)
        looplen = length - loop
    else:
        loop = looplen = 0
    ips = sam[0]
    lps = r.randrange(256) if bucle else 0
    ly0 = r.randrange(-32768, 32768) if bucle else 0
    ly1 = r.randrange(-32768, 32768) if bucle else 0
    return length, loop, looplen, ips, lps, ly0, ly1, coef, bytes(sam)


def vectores():
    r = random.Random(0x5C04)
    hora = time.strftime("%d/%m/%y %H:%M")
    o = [f"/* RKO ({hora}) — T8.16 (B): GENERADO por tools/musyx/adpcm_ref.py vectores (no editar a mano). Vectores SINTÉTICOS del",
         " * DSP-ADPCM (datos al azar con semilla fija, nada del juego) con la salida del decodificador de referencia en Python. */",
         "typedef struct MxvVector { uint32_t length, loop, looplen; uint8_t ips, lps; int16_t ly0, ly1; int16_t coef[16];",
         "    uint32_t n_sam; const uint8_t* sam; uint32_t n_out; const int16_t* out; } MxvVector;"]
    casos = []
    for i in range(24):
        bucle = i % 2 == 1
        c = caso_al_azar(r, 2 + r.randrange(12), bucle)
        length, loop, looplen = c[0], c[1], c[2]
        n_out = (loop + 3 * looplen) if bucle else length + 40
        out = decodificar(c[8], *c[:8], n_out)
        casos.append((c, n_out, out))
        o.append(f"static const uint8_t mxv_v{i}_sam[] = {{" + ",".join(str(b) for b in c[8]) + "};")
        o.append(f"static const int16_t mxv_v{i}_out[] = {{" + ",".join(str(v) for v in out) + "};")
    o.append("static const MxvVector mxv_vectores[] = {")
    for i, (c, n_out, out) in enumerate(casos):
        length, loop, looplen, ips, lps, ly0, ly1, coef, sam = c
        o.append(f"    {{{length}, {loop}, {looplen}, {ips}, {lps}, {ly0}, {ly1}, {{{','.join(str(x) for x in coef)}}}, "
                 f"{len(sam)}, mxv_v{i}_sam, {n_out}, mxv_v{i}_out}},")
    o.append("};")
    ruta = os.path.join(RAIZ, "port", "tests", "mx_voz_vectores.inc")
    with open(ruta, "w", encoding="utf-8") as f:
        f.write("\n".join(o) + "\n")
    print("escrito", ruta, len(casos), "vectores")


# ---------------------------------------------------------------- muestras reales
def bancos(iso):
    import fpk_ref
    with open(iso, "rb") as f:
        for path, off, ln in fpk_ref.fst_files(f):
            low = path.lower()
            if low.endswith(".fpk"):
                f.seek(off)
                pk = f.read(ln)
                cnt, tab = struct.unpack_from(">II", pk, 4)
                b = {}
                for k in range(cnt):
                    nm, o, cs, sz = struct.unpack_from(">16s4xIII", pk, tab + k * 32)
                    nm = nm.split(b"\0")[0].decode("latin1")
                    if "." not in nm:
                        continue
                    base, ext = nm.rsplit(".", 1)
                    ext = ext.lower()
                    if ext not in ("sdi", "sam"):
                        continue
                    d = pk[o:o + cs] if cs == sz else fpk_ref.lzs(pk[o:o + cs], sz)
                    b.setdefault(base, {})[ext] = bytes(d)
                for base, d in b.items():
                    if "sdi" in d and "sam" in d:
                        yield path + ":" + base, d["sdi"], d["sam"]


def extraer(iso, dirsal, maximo):
    os.makedirs(dirsal, exist_ok=True)
    n = 0
    lista = []
    for nombre, sdi, sam in bancos(iso):
        q = 0
        while q + 0x20 <= len(sdi) and n < maximo:
            sid, _, off, _addr, info, length, loop, looplen, extra = struct.unpack_from(">HHIIIIIII", sdi, q)
            if sid == 0xFFFF:
                break
            q += 0x20
            tipo, nmues = length >> 24, length & 0xFFFFFF
            if tipo != 0 or nmues == 0:
                continue
            _numc, ips, lps, ly0, ly1 = struct.unpack_from(">HBBhh", sdi, extra)
            coef = list(struct.unpack_from(">16h", sdi, extra + 8))
            nbytes = (nmues + 13) // 14 * 8
            datos = sam[off:off + nbytes]
            n_out = (loop + 2 * looplen + 50) if looplen else nmues + 300
            ref = decodificar(datos, nmues, loop, looplen, ips, lps, ly0, ly1, coef, n_out)
            base = os.path.join(dirsal, "%04d" % n)
            escribir_mxv(base + ".mxv", nmues, loop, looplen, ips, lps, ly0, ly1, coef, n_out, datos)
            with open(base + ".ref", "wb") as f:
                f.write(struct.pack("<%dh" % len(ref), *ref))
            lista.append(f"{n:04d}\t{nombre}\t{sid:#x}\t{nmues}\t{loop}\t{looplen}\t{info & 0xFFFF}")
            n += 1
        if n >= maximo:
            break
    with open(os.path.join(dirsal, "lista.tsv"), "w", encoding="utf-8") as f:
        f.write("# n\tbanco\tid\tmuestras\tbucle\tlong_bucle\thz\n" + "\n".join(lista) + "\n")
    print(f"{n} muestras en {dirsal}")


def comparar(dirsal):
    iguales = distintas = faltan = total = 0
    for nm in sorted(os.listdir(dirsal)):
        if not nm.endswith(".ref"):
            continue
        base = os.path.join(dirsal, nm[:-4])
        if not os.path.exists(base + ".c"):
            faltan += 1
            continue
        a = open(base + ".ref", "rb").read()
        b = open(base + ".c", "rb").read()
        total += len(a) // 2
        if a == b:
            iguales += 1
        else:
            distintas += 1
            n = min(len(a), len(b)) // 2
            i = next((i for i in range(n) if a[2 * i:2 * i + 2] != b[2 * i:2 * i + 2]), n)
            print(f"DISTINTA {nm[:-4]}: primera muestra distinta {i} (longitudes {len(a) // 2} y {len(b) // 2})")
    print(f"iguales {iguales}, distintas {distintas}, sin decodificar {faltan}; {total} muestras comparadas")
    return 0 if distintas == 0 and faltan == 0 and iguales > 0 else 1


def main():
    a = sys.argv[1:]
    if a and a[0] == "vectores":
        vectores()
        return 0
    if len(a) >= 3 and a[0] == "extraer":
        m = 1 << 30
        if "--max" in a:
            m = int(a[a.index("--max") + 1])
        extraer(a[1], a[2], m)
        return 0
    if len(a) == 2 and a[0] == "comparar":
        return comparar(a[1])
    print(__doc__ or "uso: ver la cabecera")
    return 2


if __name__ == "__main__":
    sys.exit(main())
