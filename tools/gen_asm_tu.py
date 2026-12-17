#!/usr/bin/env python3
# RKO (27/09/26 12:56) — T5.28: genera el .c de un trozo con TODAS sus funciones en asm original para el DOL (bloque
# #if __MWERKS__, con declaraciones automáticas de lo que referencia) y deja el #else para el C del port.
# Uso: tools/gen_asm_tu.py TU --header "comentario" [--include h]... [--sig 'nombre=firma C']... [--cxx]
#      Las funciones con --sig llevan esa firma en el asm (la misma que tendrá su C del port).
import argparse, pathlib, re, subprocess, sys
ROOT = pathlib.Path(__file__).resolve().parent.parent
ap = argparse.ArgumentParser()
ap.add_argument("tu"); ap.add_argument("--header", required=True)
ap.add_argument("--include", action="append", default=[]); ap.add_argument("--sig", action="append", default=[])
ap.add_argument("--port", default="/* …C del port… */\n"); ap.add_argument("--force", action="store_true")
a = ap.parse_args()
out_path = ROOT / "src" / a.tu
if out_path.exists() and not a.force:
    sys.exit(f"{out_path} ya existe (usa --force)")
names = [l.split()[2] for l in subprocess.run(["python3", "tools/tu.py", "fns", a.tu], cwd=ROOT, capture_output=True,
                                              text=True).stdout.splitlines() if l.strip()]
A = subprocess.run(["python3", "tools/tu.py", "asm", a.tu, *names], cwd=ROOT, capture_output=True, text=True).stdout
blocks = re.findall(r"asm <firma de (\w+)> \{\n(.*?)\n\}\n#else", A, re.S)
sigs = dict(s.split("=", 1) for s in a.sig)
syms, mang = {}, {}
for l in open(ROOT / "config/G4NJDA/symbols.txt"):
    m = re.match(r"(\S+) = \.(\w+):0x([0-9A-F]+); // type:(\w+)(?: size:0x([0-9A-F]+))?", l)
    if m:
        syms[m.group(1)] = (m.group(2), m.group(4), int(m.group(5) or "0", 16))
        mm = re.match(r"(\w+?)__F\w*$", m.group(1))
        if mm:
            mang.setdefault(mm.group(1), m.group(1))
own = {n for n, _ in blocks}
body = ""
used = set()
for n, b in blocks:
    # destinos sin decorar → nombre decorado del mapa (el .c se compila como C)
    b = re.sub(r"\bbl\s+(\w+)\b", lambda m: "bl " + (mang[m.group(1)] if m.group(1) not in syms and m.group(1) in mang
                                                    else m.group(1)), b)
    for m in re.finditer(r"\b(bl|b)\s+([A-Za-z_]\w*)\b", b): used.add(m.group(2))
    for m in re.finditer(r"\b([A-Za-z_]\w*)@(ha|l|sda21)\b", b): used.add(m.group(1))
    for m in re.finditer(r"\b([A-Za-z_]\w*)\((r2|r13)\)", b): used.add(m.group(1))
    body += f"asm {sigs.get(n, f'void {n}()')} {{\n{b}\n}}\n\n"
decl = []
for u in sorted(used):
    if u in own or u not in syms:
        continue
    sec, typ, size = syms[u]
    if typ == "function" or re.match(r"_(save|rest)(gpr|fpr)_\d+$", u):   # T5.36: los _savegpr_N son etiquetas de código
        decl.append(f"void {u}();")
    elif sec == "sdata2":
        # RKO (01/10/26 08:05) — T5.46: más de 8 B con `la rX, sym(r2)` → reloc fuera de rango (code_8009a044.c): tope 8
        decl.append({4: f"extern const gf32 {u};", 8: f"extern const gf64 {u};"}.get(size, f"extern const u8 {u}[{min(size, 8)}];"))
    elif sec in ("sdata", "sbss", "sbss2"):   # RKO (01/10/26 07:50) — T5.46: .sbss2 (r2) sin tamaño → reloc fuera de rango (fog.c)
        decl.append(f"extern u8 {u}[{min(size, 8) or 4}];")
    else:
        decl.append(f"extern u8 {u}[];")
fwd = [f"void {n}();" for n, _ in blocks if n not in sigs]
inc = "".join(f'#include "{h}"\n' for h in a.include)
proto = "".join(s + ";\n" for s in sigs.values())
now = subprocess.run(["date", "+%d/%m/%y %H:%M"], capture_output=True, text=True).stdout.strip()
text = (f"/* RKO ({now}) — {a.header} */\n{inc}\nEXTERN_C_BEGIN\n{proto}EXTERN_C_END\n\n#if defined(__MWERKS__)\n"
        + "\n".join(decl) + "\n" + "\n".join(fwd) + "\n\n" + body + "#else\n" + a.port + "#endif\n")
out_path.write_text(text)
print(f"{out_path}: {len(blocks)} funciones en asm; {len(decl)} declaraciones")
