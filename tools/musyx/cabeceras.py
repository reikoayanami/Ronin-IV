#!/usr/bin/env python3
# RKO (18/11/26 20:13) — T8.9 (orq): genera las cabeceras del port de MusyX (port/include/musyx/mx_tipos.h) desde libs/musyx
# (AxioDL, MIT) y una sonda de layout que compara cada tamaño y desplazamiento entre MWCC GC/1.3.2 (cabeceras originales, la
# consola) y GCC (las del port, DISC_STRUCT big-endian, punteros de 32 bits).
#
#   python3 tools/musyx/cabeceras.py generar      → port/include/musyx/mx_tipos.h
#   python3 tools/musyx/cabeceras.py sonda DIR    → DIR/sonda_{mwcc,gcc}.c, los compila y compara (salida 0 = idénticos)
#
# Conversión: todo struct/union (también los anidados) lleva DISC_STRUCT; un miembro puntero pasa a DISC_PTR(T) (u32 de consola);
# un puntero a función, a gmem_u32; u64/s64 a gu64m/gs64m (big-endian con la alineación de MWCC, ver sonda). Solo tipos (typedef,
# struct, union, enum) y constantes #define de objeto; nada de prototipos (cada TU del port declara lo suyo).
# RKO (24/11/26 09:45) — T8.25 (A): cada typedef enum lleva un último enumerador NOMBRE_32BIT = 0x7FFFFFFF: MWCC (-enum int) y GCC en x86 los hacen
# de 4 bytes, pero arm-vita-eabi usa enums cortos (1 byte) por defecto y SND_STUDIO_TYPE (DSPstudioinfo) y MAC_STATE (SYNTH_VOICE) van
# dentro de structs de consola; con el centinela, 4 bytes también en la Vita (en x86 siguen siendo unsigned int: nada cambia).
import os
import re
import subprocess
import sys

R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
HDRS = ["musyx.h", "synth.h", "dspvoice.h", "voice.h", "synthdata.h", "hardware.h", "sal.h", "adsr.h", "macros.h",
        "seq.h", "stream.h", "s3d.h", "snd.h", "synth_dbtab.h", "dsp_import.h"]
DEFS = ["-DMUSY_TARGET=1", "-DMUSY_VERSION_MAJOR=2", "-DMUSY_VERSION_MINOR=0", "-DMUSY_VERSION_PATCH=3"]
BASE = {"s8", "u8", "s16", "u16", "s32", "u32", "u64", "s64", "f32", "f64", "bool8", "bool"}
SALIDA = os.path.join(R, "port/include/musyx/mx_tipos.h")


def preprocesar(tmp):
    os.makedirs(tmp, exist_ok=True)
    h = os.path.join(tmp, "todas.h")
    with open(h, "w") as f:
        f.writelines('#include "musyx/%s"\n' % x for x in HDRS)
    i = os.path.join(tmp, "todas.i")
    subprocess.check_call(["gcc", "-E", "-dD", "-m32", *DEFS, "-I", R + "/libs/musyx/include", "-I", R + "/libs/musyx/compat",
                           "-I", R + "/libs/dolphin/include", "-I", R + "/libs/musyx/src/musyx/runtime", h, "-o", i])
    out, cur = [], None
    for l in open(i):
        m = re.match(r'# \d+ "([^"]+)"', l)
        if m:
            cur = m.group(1)
            continue
        if cur and "libs/musyx/include/musyx/" in cur:
            out.append(l.rstrip("\n"))
    return out


def sentencias(texto):
    """corta en sentencias de nivel 0 (';' fuera de llaves)"""
    res, buf, d = [], [], 0
    for c in texto:
        buf.append(c)
        if c == "{":
            d += 1
        elif c == "}":
            d -= 1
        elif c == ";" and d == 0:
            res.append("".join(buf).strip())
            buf = []
    return res


def miembros(cuerpo):
    return [s[:-1].strip() for s in sentencias(cuerpo) if s.strip() != ";"]


TIPOS64 = {"u64": "gu64m", "s64": "gs64m", "unsigned long": "u32", "signed long": "s32", "long": "s32", "size_t": "u32",
           "unsigned long int": "u32", "long int": "s32"}


def conv_miembro(m, ind, campos, pref):
    """devuelve líneas; añade a campos los caminos (para la sonda)"""
    m = " ".join(m.split())
    if "{" in m:
        a, b = m.index("{"), m.rindex("}")
        cab, cuerpo, cola = m[:a].strip(), m[a + 1:b], m[b + 1:].strip()
        kw = cab.split()[0]
        resto = cab[len(kw):].strip()
        nombre = re.match(r"(\w+)", cola).group(1) if cola else None
        sub = []
        for mm in miembros(cuerpo):
            sub += conv_miembro(mm, ind + "    ", campos, (pref + nombre + ".") if nombre else pref)
        if nombre:
            campos.append(pref + nombre)
        return [ind + "%s DISC_STRUCT %s{" % (kw, (resto + " ") if resto else "")] + sub + [ind + "} " + cola + ";"]
    fp = re.match(r"(.*?)\(\s*\*\s*(\w+)\s*\)\s*\((.*)\)\s*(\[.*\])?$", m)
    if fp:
        campos.append(pref + fp.group(2))
        return [ind + "gmem_u32 %s%s; /* función de consola: %s */" % (fp.group(2), fp.group(4) or "", m)]
    pm = re.match(r"^((?:const\s+|volatile\s+|struct\s+|union\s+|enum\s+|unsigned\s+|signed\s+)*\w+)\s*(\*+)\s*(\w+)\s*((?:\[[^\]]*\]\s*)*)$", m)
    if pm:
        t = pm.group(1).replace("const ", "").replace("volatile ", "").strip()
        if len(pm.group(2)) > 1:
            t = "void"
        campos.append(pref + pm.group(3))
        return [ind + "DISC_PTR(%s) %s%s;" % (t, pm.group(3), pm.group(4).replace(" ", ""))]
    vm = re.match(r"^((?:const\s+|volatile\s+|struct\s+|union\s+|enum\s+|unsigned\s+|signed\s+)*\w+)\s+(\w+)\s*((?:\[[^\]]*\]\s*)*)$", m)
    if not vm:
        raise SystemExit("miembro no reconocido: " + m)
    t = vm.group(1).replace("volatile ", "").strip()
    t = TIPOS64.get(t, t)
    out = []
    for nom in [vm.group(2)]:
        campos.append(pref + nom)
        out.append(ind + "%s %s%s;" % (t, nom, vm.group(3).replace(" ", "")))
    return out


def convertir(lineas):
    defs, cuerpo = [], []
    for l in lineas:
        if l.startswith("#define"):
            m = re.match(r"#define (\w+)\s+(.+)$", l)
            if m and not m.group(1).startswith(("_", "MUSY_")) and "(" not in m.group(1) and not l.startswith("#define " + m.group(1) + "("):
                defs.append((m.group(1), m.group(2).strip()))
        elif l.startswith("#pragma pack"):
            m = re.match(r"#pragma pack\((push|pop)(?:,\s*(\d+))?\)", l)
            cuerpo.append("__MX_PACK_%s_%s;" % (m.group(1), m.group(2) or "0"))
        elif not l.startswith("#"):
            cuerpo.append(l)
    tipos, estructuras = [], {}
    for s in sentencias("\n".join(cuerpo)):
        s1 = " ".join(s.split())
        mp = re.match(r"__MX_PACK_(push|pop)_(\d+);", s1)
        if mp:
            tipos.append("#pragma pack(push, %s)" % mp.group(2) if mp.group(1) == "push" else "#pragma pack(pop)")
            continue
        if s1.startswith("extern") or (not s1.startswith(("typedef", "struct", "union", "enum"))):
            continue
        if s1.startswith(("struct", "union")) and "{" not in s1:
            continue
        if s1.startswith("typedef") and "{" not in s1:
            nm = re.match(r"typedef (.*?)(\w+)\s*;$", s1)
            if "(" in s1:
                n = re.search(r"\(\s*\*\s*(\w+)\s*\)", s1).group(1)
                tipos.append("typedef gmem_u32 %s; /* función de consola: %s */" % (n, s1))
            elif nm and nm.group(2) not in BASE:
                t = nm.group(1).strip()
                tipos.append("typedef %s %s;" % ("gmem_u32" if "*" in t else TIPOS64.get(t, t), nm.group(2)))
            continue
        if s1.startswith("typedef enum") or s1.startswith("enum"):
            t = s.strip()
            fin = t.rindex("}")
            nm = re.match(r"\}\s*(\w+)", t[fin:])
            if s1.startswith("typedef enum") and nm:  # T8.25 (A): el centinela de 4 bytes (arriba)
                pre = t[:fin].rstrip()
                if not pre.endswith(","):
                    pre += ","
                t = pre + "\n  %s_32BIT = 0x7FFFFFFF /* 4 bytes como en MWCC también con los enums cortos de arm-vita-eabi (T8.25) */\n" % nm.group(1) + t[fin:]
            tipos.append(t)
            continue
        # typedef struct/union X { ... } Y;  o  struct X { ... };
        a, b = s1.index("{"), s1.rindex("}")
        cab, cuerpo_s, cola = s1[:a].strip(), s1[a + 1:b], s1[b + 1:].rstrip(";").strip()
        partes = cab.split()
        td = partes[0] == "typedef"
        kw = partes[1] if td else partes[0]
        it = 2 if td else 1
        tag = partes[it] if len(partes) > it else None
        nombre = cola.split(",")[0].strip() if td else tag
        campos = []
        lin = []
        for mm in miembros(cuerpo_s):
            lin += conv_miembro(mm, "    ", campos, "")
        cabecera = ("typedef " if td else "") + kw + " DISC_STRUCT " + (tag + " " if tag else "") + "{"
        tipos.append("\n".join([cabecera] + lin + ["}" + (" " + cola if td else "") + ";"]))
        if nombre:
            estructuras[nombre if td else (kw + " " + nombre)] = campos
    return defs, tipos, estructuras


def generar(tmp):
    defs, tipos, estr = convertir(preprocesar(tmp))
    o = ["/* RKO (18/11/26 20:13) — T8.9 (orq): GENERADO por tools/musyx/cabeceras.py desde libs/musyx (AxioDL/musyx, MIT; 2.0.3,",
         " * MUSY_TARGET_DOLPHIN). No editar a mano: regenerar. Tipos de MusyX tal como están en la RAM de consola: DISC_STRUCT",
         " * (big-endian), punteros DISC_PTR (u32 de consola, DP()/DP_SET()), punteros a función gmem_u32 (GFNCALL), u64 gu64m.",
         " * Comprobado campo a campo contra MWCC GC/1.3.2 con `cabeceras.py sonda` (check.sh). Solo para el C del port (rama #else). */",
         "#ifndef SCON4_MUSYX_MX_TIPOS_H", "#define SCON4_MUSYX_MX_TIPOS_H", "",
         '#include "game/sdk.h"', "",
         "#ifndef SCON4_GU64M",
         "#define SCON4_GU64M",
         "/* u64 de MusyX en la RAM de consola: big-endian y alineado a 4 como en MWCC (sonda) */",
         "typedef u64 gu64m __attribute__((aligned(4)));",
         "typedef s64 gs64m __attribute__((aligned(4)));",
         "#endif", "",
         "#ifndef bool8", "typedef u8 bool8;", "#endif", ""]
    for n, v in defs:
        o.append("#ifndef %s\n#define %s %s\n#endif" % (n, n, v))
    o.append("")
    o += [t + "\n" for t in tipos]
    o.append("#endif")
    os.makedirs(os.path.dirname(SALIDA), exist_ok=True)
    open(SALIDA, "w").write("\n".join(o) + "\n")
    return estr


def sonda(dirsal):
    estr = generar(dirsal)
    filas = []
    for t, cs in estr.items():
        filas.append((t, None))
        filas += [(t, c) for c in cs]
    cuerpo = []
    for t, c in filas:
        cuerpo.append("    (unsigned long)sizeof(%s)," % t if c is None else "    (unsigned long)OFS(%s, %s)," % (t, c))
    comun = "#define OFS(T, m) ((unsigned long)&((T*)0)->m)\nconst unsigned long mx_sonda[] = {\n" + "\n".join(cuerpo) + "\n};\n"
    mw = os.path.join(dirsal, "sonda_mwcc.c")
    open(mw, "w").write('#include "musyx/musyx.h"\n' + "".join('#include "musyx/%s"\n' % x for x in HDRS) + comun)
    gc = os.path.join(dirsal, "sonda_gcc.c")
    open(gc, "w").write('#include "musyx/mx_tipos.h"\n#include <stdio.h>\n' + comun.replace("unsigned long", "unsigned int").replace("((unsigned int)&((T*)0)->m)", "((unsigned int)__builtin_offsetof(T, m))") +
                        "int main(void){for(unsigned i=0;i<sizeof mx_sonda/sizeof mx_sonda[0];i++)printf(\"%u\\n\",mx_sonda[i]);}\n")
    open(os.path.join(dirsal, "filas.txt"), "w").write("\n".join("%s %s" % (t, c or "sizeof") for t, c in filas) + "\n")
    mwcc = [R + "/build/tools/wibo", R + "/build/compilers/GC/1.3.2/mwcceppc.exe", "-nodefaults", "-proc", "gekko", "-align",
            "powerpc", "-enum", "int", "-fp", "hardware", "-Cpp_exceptions", "off", "-O4,p", "-nosyspath", "-lang=c", *DEFS, "-i", "include", "-i", "build/G4NJDA/include",
            "-i", "libs/musyx/include", "-i", "libs/musyx/compat", "-i", "libs/dolphin/include", "-i", "libs/musyx/src/musyx/runtime",
            "-i", "libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include",
            "-i", "libs/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common_Embedded/Math/Include",
            "-i", "libs/PowerPC_EABI_Support/MSL/MSL_C/PPC_EABI/Include", "-i", "libs/PowerPC_EABI_Support/Runtime/Inc",
            "-i", "libs/tww/src/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/Include",
            "-i", "libs/tww/src/PowerPC_EABI_Support/Runtime/Inc", "-c", mw, "-o", os.path.join(dirsal, "sonda_mwcc.o")]
    subprocess.check_call(mwcc, cwd=R)
    va = subprocess.check_output(["python3", R + "/tools/elf_sym.py", os.path.join(dirsal, "sonda_mwcc.o"), "mx_sonda"], text=True)
    exe = os.path.join(dirsal, "sonda_gcc")
    subprocess.check_call(["gcc", "-std=gnu11", "-DTARGET_PC", "-I", R + "/port/include", "-I", R + "/include", gc, "-o", exe])
    vg = subprocess.check_output([exe], text=True).split()
    return filas, va, vg


if __name__ == "__main__":
    if len(sys.argv) >= 2 and sys.argv[1] == "generar":
        generar(os.path.join(R, "build/musyx_hdr"))
        print(SALIDA)
    elif len(sys.argv) >= 3 and sys.argv[1] == "sonda":
        filas, va, vg = sonda(sys.argv[2])
        b = bytes.fromhex(va.strip())
        vm = [int.from_bytes(b[i:i + 4], "big") for i in range(0, len(b), 4)]
        malos = [(t, c, a, int(g)) for (t, c), a, g in zip(filas, vm, vg) if a != int(g)]
        if len(vm) != len(vg) or len(vm) != len(filas):
            raise SystemExit("sonda: %d filas, %d MWCC, %d GCC" % (len(filas), len(vm), len(vg)))
        for t, c, a, g in malos:
            print("DISTINTO %s %s: MWCC 0x%X GCC 0x%X" % (t, c or "sizeof", a, g))
        print("sonda: %d tipos, %d comprobaciones, %d distintas" % (sum(1 for f in filas if f[1] is None), len(filas), len(malos)))
        sys.exit(1 if malos else 0)
    else:
        raise SystemExit(__doc__ if __doc__ else "uso: cabeceras.py generar | sonda DIR")
