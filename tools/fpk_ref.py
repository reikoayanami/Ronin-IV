#!/usr/bin/env python3
# RKO (26/09/26 20:30) — T5.5: referencia independiente del formato FPK/LZS (para los tests del port; en F6 la
# referencia dorada será GNTool). Lista un .fpk de la ISO del usuario con el FNV-1a de 32 bits de cada fichero
# descomprimido. En el repo solo se guardan esos hashes, nunca datos.
# Uso: fpk_ref.py ISO RUTA_EN_EL_DISCO     (p. ej. fpack/chr/obo1000.fpk)
# RKO (13/11/26 22:19) — T7.24b (A): y `fpk_ref.py ISO --todos`: todos los .fpk del FST, en su orden, en el TSV de `scon4-core fpk ISO
# --todos` («fpk nombre comprimido tamaño fnv1a»; tamaños en decimal) para compararlos con diff. El descompresor y el FNV no cambian.
# RKO (13/11/26 22:27) — T7.24b (A): los nombres que no son ASCII imprimible (hay 6 en Shift-JIS, «gar/旧/4201.txg») salen con \xHH, como en scon4-core; antes, .decode()
# fallaba con ellos (UnicodeDecodeError): ahora el modo de un .fpk también los escapa (sirve tal cual en un literal de C).
import struct
import sys


def lzs(src, size):
    out = bytearray()
    pos, bits = 0, 0x8000

    def bit():
        nonlocal pos, bits
        if bits == 0x8000:
            bits = (src[pos] << 8) | 0x80
            pos += 1
        b = bits & 0x8000
        bits = (bits << 1) & 0xFFFF
        return b

    while True:
        if bit():
            out.append(src[pos]); pos += 1
            continue
        if not bit():
            n = (2 if bit() else 0) + (1 if bit() else 0) + 2
            dist = src[pos] - 0x100; pos += 1
        else:
            w = (src[pos] << 8) | src[pos + 1]; pos += 2
            dist = (w >> 3) - 0x2000
            n = w & 7
            if n == 0:
                n = src[pos]; pos += 1
                if n == 0:
                    break
                n += 1
            else:
                n += 2
        for _ in range(n):
            out.append(out[len(out) + dist])
    assert len(out) == size, (len(out), size)
    return bytes(out)


def escapar(b):
    """bytes → ASCII estable: < 0x21, > 0x7E y '\\' como \\xHH (lo mismo que port/src/core/fpk_dump.c)"""
    return "".join(chr(c) if 0x21 <= c <= 0x7E and c != 0x5C else f"\\x{c:02X}" for c in b)


def fnv1a(b):
    h = 0x811C9DC5
    for x in b:
        h = ((h ^ x) * 0x01000193) & 0xFFFFFFFF
    return h


def fst_file(f, want):
    f.seek(0x424)
    fst, fsz = struct.unpack(">II", f.read(8))
    f.seek(fst); F = f.read(fsz)
    n = struct.unpack_from(">I", F, 8)[0]; strs = n * 12
    ends = []
    for i in range(1, n):
        w, a, b = struct.unpack_from(">III", F, i * 12)
        while ends and i >= ends[-1][0]: ends.pop()
        nm = F[strs + (w & 0xFFFFFF):F.index(b"\0", strs + (w & 0xFFFFFF))].decode("latin1")
        path = "/".join([e[1] for e in ends] + [nm])
        if w >> 24 & 1: ends.append((b, nm))
        elif path.lower() == want.lower(): return a, b
    sys.exit(f"no está en el disco: {want}")


def fst_files(f):
    """(ruta, desplazamiento, longitud) de cada fichero del FST, en su orden (como port/src/os/dvd.c)."""
    f.seek(0x424)
    fst, fsz = struct.unpack(">II", f.read(8))
    f.seek(fst); F = f.read(fsz)
    n = struct.unpack_from(">I", F, 8)[0]; strs = n * 12
    ends, out = [], []
    for i in range(1, n):
        w, a, b = struct.unpack_from(">III", F, i * 12)
        while ends and i >= ends[-1][0]: ends.pop()
        nm = F[strs + (w & 0xFFFFFF):F.index(b"\0", strs + (w & 0xFFFFFF))].decode("latin1")
        if w >> 24 & 1: ends.append((b, nm))
        else: out.append(("/".join([e[1] for e in ends] + [nm]), a, b))
    return out


def todos(iso):
    print("# fpk\tnombre\tcomprimido\ttamaño\tfnv1a")
    with open(iso, "rb") as f:
        for path, off, length in fst_files(f):
            if not path.lower().endswith(".fpk"):
                continue
            f.seek(off); pk = f.read(length)
            count, table = struct.unpack_from(">II", pk, 4)
            for k in range(count):
                name, o, cs, sz = struct.unpack_from(">16s4xIII", pk, table + k * 32)
                data = pk[o:o + cs] if cs == sz else lzs(pk[o:o + cs], sz)
                nm = escapar(name.split(b"\0")[0])
                print(f"{escapar(path.encode('latin1'))}\t{nm}\t{cs}\t{sz}\t{fnv1a(data):08X}")


def main():
    if len(sys.argv) == 3 and sys.argv[2] == "--todos":
        return todos(sys.argv[1])
    iso, want = sys.argv[1], sys.argv[2]
    with open(iso, "rb") as f:
        off, length = fst_file(f, want)
        f.seek(off); pk = f.read(length)
    count, table = struct.unpack_from(">II", pk, 4)
    for k in range(count):
        name, o, cs, sz = struct.unpack_from(">16s4xIII", pk, table + k * 32)
        data = pk[o:o + cs] if cs == sz else lzs(pk[o:o + cs], sz)
        nm = escapar(name.split(b"\0")[0])
        print(f'{{"{nm}", {sz:#x}, {cs:#x}, 0x{fnv1a(data):08X}}},')


if __name__ == "__main__":
    main()
