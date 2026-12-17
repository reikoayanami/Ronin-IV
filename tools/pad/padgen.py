#!/usr/bin/env python3
# RKO (15/10/26 19:58) — T5.66: generador de tablas de mando para SCON4_PAD_REPLAY (formato de tools/tdol/padlog.py).
# Lee un guion de partida (.pad) y escribe una fila por frame lógico, del 1 al último evento + cola: mando del puerto 0
# conectado (err = 0) y en reposo salvo lo que diga el guion; puertos 1-3 sin mando (err = -1) y la palabra de estado
# 0x80000000, como en las grabaciones de Dolphin (build/tdol/G4NJDA/play.tsv).
#
# Guion: una acción por línea, «TIEMPO ACCIÓN [DURACIÓN]» (# comenta):
#   TIEMPO   @F = en el frame lógico F; +N = N frames después del FINAL de la acción anterior (+0 = seguida)
#   ACCIÓN   botones y direcciones unidos por comas: A B X Y Z L R START, la cruceta UP DOWN LEFT RIGHT y el stick
#            principal SX+ SX- SY+ SY- (±101, el valor que da Dolphin con teclado; dos ejes = diagonal ±71) o
#            SX=n / SY=n; «-» = nada (esperar con el mando en reposo). Con prefijo «P2:» (P3:, P4:) va a ese mando
#            (P2:A,P2:SX+); sin prefijo, al 1. Palanca C: CX+ CX- CY+ CY- (±101) o CX=n / CY=n (sin la regla de la
#            diagonal: dos ejes a ±101 quedan así)
#   DURACIÓN frames que se mantiene (4 por defecto)
#   repeat K … end   repite el bloque K veces (anidable)
#   ports N          mandos conectados (1 por defecto; los demás, err = -1)
#   tail N           frames en reposo al final (600 por defecto)
# Uso: padgen.py guion.pad > tabla.tsv          padgen.py guion.pad --show   (resumen legible de los segmentos)
# RKO (29/10/26 10:07) — T5.76 (R): la palanca C de padgen_c.py (B, T5.76) unida aquí, sin cambiar nada más: la palabra 1 de cada
# PADStatus es (cx << 24) | (cy << 16) (substickX/Y; los gatillos siguen a 0). El tutorial de la historia pide «C↑: 次にすすむ».
# Sin CX/CY la tabla sale idéntica byte a byte a la de antes (comprobado con todos los .pad de tools/pad: build/t576/rev/padgen/).
# RKO (05/11/26 21:49) — T7.15 (A): guion ANCLADO y tabla anclada (contrato: tools/pad/ANCLAS.md). Dos órdenes más:
#   ancla COND… [tope=T]     espera a que se cumplan todas las COND (escena=N, modo=N, menu=I,V) en un frame lógico
#                            RKO (05/11/26 22:28) — T7.15 (A): contrato v2: y mem=0xADDR,V (la u32 en ADDR, alineada y en MEM1, igual a V;
#                            una por ancla), p. ej. mem=0x80243A20,1 (los luchadores ya libres). El binario es ANC2.
#   ancla? COND… [tope=T]    opcional: si no llega (tope o se cumple ya la siguiente), se salta con sus acciones
# Tras un ancla, «+N» cuenta desde el frame F en que se dispara (la primera acción +N va en F+N); «@F» solo antes de la
# primera ancla. «tail» no cuenta en la tabla anclada (tras la última acción, reposo para siempre).
#   padgen.py guion.pad --anclada > tabla.txt       tabla anclada en texto (SCON4_PAD_REPLAY la reconoce por la cabecera)
#   padgen.py guion.pad --anclada-bin tabla.bin     la misma en binario big-endian (el @pad_replay del T-DOL)
# Un guion sin anclas da con --anclada la tabla de siempre en segmentos (ancla implícita en el frame 0) y, sin --anclada,
# la tabla de siempre byte a byte; con anclas, la tabla por frames no se puede hacer (padgen lo dice y sale con 2).
import argparse
import struct
import sys

BUTTONS = {"LEFT": 0x0001, "RIGHT": 0x0002, "DOWN": 0x0004, "UP": 0x0008, "Z": 0x0010, "R": 0x0020, "L": 0x0040,
           "A": 0x0100, "B": 0x0200, "X": 0x0400, "Y": 0x0800, "START": 0x1000}
FULL, DIAG = 101, 71


def parse_action(tok):
    """→ {puerto: (botones, sx, sy, cx, cy)}"""
    out = {}
    if tok == "-":
        return out
    for t in tok.upper().split(","):
        port = 0
        if len(t) > 3 and t[0] == "P" and t[1] in "1234" and t[2] == ":":
            port, t = int(t[1]) - 1, t[3:]
        btn, sx, sy, cx, cy = out.get(port, (0, 0, 0, 0, 0))
        if t in BUTTONS: btn |= BUTTONS[t]
        elif t == "SX+": sx = FULL
        elif t == "SX-": sx = -FULL
        elif t == "SY+": sy = FULL
        elif t == "SY-": sy = -FULL
        elif t.startswith("SX="): sx = int(t[3:], 0)
        elif t.startswith("SY="): sy = int(t[3:], 0)
        elif t == "CX+": cx = FULL
        elif t == "CX-": cx = -FULL
        elif t == "CY+": cy = FULL
        elif t == "CY-": cy = -FULL
        elif t.startswith("CX="): cx = int(t[3:], 0)
        elif t.startswith("CY="): cy = int(t[3:], 0)
        else: raise SystemExit(f"acción desconocida: {t}")
        out[port] = (btn, sx, sy, cx, cy)
    for port, (btn, sx, sy, cx, cy) in out.items():
        if abs(sx) == FULL and abs(sy) == FULL:
            out[port] = (btn, DIAG if sx > 0 else -DIAG, DIAG if sy > 0 else -DIAG, cx, cy)
    return out


def expand(lines):
    """→ lista de (tiempo, acción, duración) con los repeat desplegados"""
    out, stack = [], [[]]
    counts = []
    for raw in lines:
        ln = raw.split("#", 1)[0].strip()
        if not ln: continue
        f = ln.split()
        if f[0] == "repeat":
            counts.append(int(f[1])); stack.append([])
        elif f[0] == "end":
            body = stack.pop(); k = counts.pop()
            stack[-1].extend(body * k)
        else:
            stack[-1].append(f)
    assert len(stack) == 1, "repeat sin end"
    return stack[0]


def build(script):
    events, tail, cur, ports = [], 600, 0, 1
    for f in expand(script):
        if f[0] == "tail":
            tail = int(f[1]); continue
        if f[0] == "ports":
            ports = int(f[1]); continue
        t, act = f[0], f[1]
        dur = int(f[2]) if len(f) > 2 else 4
        start = int(t[1:]) if t.startswith("@") else cur + int(t[1:]) if t.startswith("+") else None
        if start is None: raise SystemExit(f"tiempo inválido: {t}")
        events.append((start, dur, parse_action(act), " ".join(f)))
        cur = start + dur
    # RKO (21/10/26 19:47) — T5.71 s2 (entrada, propuesta): un guion con P2:… (P3, P4) sin «ports N» suficiente deja ese mando
    # desconectado (err = -1): HSD pone su estado a cero y el cursor no se mueve (el «segundo cursor» pendiente de T5.66)
    used = max((port for _, _, acts, _ in events for port in acts), default=0)
    if used >= ports:
        sys.stderr.write(f"padgen: aviso: el guion usa P{used + 1} pero «ports {ports}»: ese mando irá desconectado\n")
    last = max((s + d for s, d, _, _ in events), default=1)
    return events, merge(events), last + tail, ports


def merge(events):
    """→ {(frame, puerto): (botones, sx, sy, cx, cy)}: las acciones que se pisan se suman (botones) o manda la última"""
    frames = {}
    for s, d, acts, _ in events:
        for fr in range(s, s + d):
            for port, (btn, sx, sy, cx, cy) in acts.items():
                b0, x0, y0, cx0, cy0 = frames.get((fr, port), (0, 0, 0, 0, 0))
                frames[(fr, port)] = (b0 | btn, sx or x0, sy or y0, cx or cx0, cy or cy0)
    return frames


def words01(st):
    """(botones, sx, sy, cx, cy) → (w0, w1) de un PADStatus"""
    btn, sx, sy, cx, cy = st
    return ((btn << 16) | ((sx & 0xFF) << 8) | (sy & 0xFF),             # botones+stick
            ((cx & 0xFF) << 24) | ((cy & 0xFF) << 16))                  # palanca C (gatillos a 0)


def words_p(ports):
    """→ (w2 de cada puerto, w12): analógicos + err (0 conectado, -1 sin mando) y canales que responden (0x80000000 = el 1)"""
    return [0x00000000 if port < ports else 0x0000FF00 for port in range(4)], 0xFFFFFFFF << (32 - ports) & 0xFFFFFFFF


def rows(frames, n, ports=1):
    w2, w12 = words_p(ports)
    for fr in range(1, n + 1):
        w = []
        for port in range(4):
            w += list(words01(frames.get((fr, port), (0, 0, 0, 0, 0)))) + [w2[port]]
        w.append(w12)
        yield [fr] + w


# ---------------------------------------------------------------- T7.15: guion anclado (tools/pad/ANCLAS.md) ----
S16 = (-0x8000, 0x7FFF)
LARGO_MAX = 0xFFFF   # largo u16 de un segmento binario: los tramos más largos se parten


def parse_ancla(f):
    """«ancla[?] COND… [tope=T]» → dict(opcional, escena, modo, menu_i, menu_v, tope, txt); -1 = no se mira"""
    a = {"opcional": f[0] == "ancla?", "escena": -1, "modo": -1, "menu_i": -1, "menu_v": 0, "tope": 0, "mem_addr": 0,
         "mem_val": 0, "txt": " ".join(f)}
    for t in f[1:]:
        k, eq, v = t.partition("=")
        try:
            if not eq: raise ValueError
            if k == "escena" or k == "modo":
                a[k] = int(v, 0)
                if not S16[0] <= a[k] <= S16[1] or a[k] == -1: raise ValueError
            elif k == "menu":
                i, v2 = v.split(",")
                a["menu_i"], a["menu_v"] = int(i, 0), int(v2, 0)
                if not 0 <= a["menu_i"] <= 127 or not S16[0] <= a["menu_v"] <= S16[1]: raise ValueError
            elif k == "mem":                       # v2: una por ancla
                ad, v2 = v.split(",")
                if a["mem_addr"]: raise ValueError
                a["mem_addr"], a["mem_val"] = int(ad, 0), int(v2, 0) & 0xFFFFFFFF
                if not -0x80000000 <= int(v2, 0) <= 0xFFFFFFFF: raise ValueError
                if a["mem_addr"] % 4 or not 0x80000000 <= a["mem_addr"] <= 0x817FFFFC: raise ValueError
            elif k == "tope":
                a["tope"] = int(v, 0)
                if not 0 < a["tope"] <= 0xFFFFFFFF: raise ValueError
            else: raise ValueError
        except ValueError:
            raise SystemExit(f"padgen: condición inválida en «{a['txt']}»: {t} (escena=N, modo=N, menu=I,V, mem=0xADDR,V, "
                             f"tope=T; escena/modo s16 ≠ -1, I 0-127, ADDR alineada en MEM1 y una por ancla, T > 0)")
    if a["escena"] == -1 and a["modo"] == -1 and a["menu_i"] == -1 and not a["mem_addr"]:
        raise SystemExit(f"padgen: ancla sin condiciones: «{a['txt']}»")
    return a


def has_anchors(script):
    return any(f[0] in ("ancla", "ancla?") for f in expand(script))


def build_anclada(script):
    """→ (bloques, puertos): bloques[0] = el ancla implícita (None, frame 0); cada bloque = (ancla, eventos relativos a F)"""
    bloques, cur, ports = [(None, [])], 0, 1
    for f in expand(script):
        if f[0] == "tail": continue
        if f[0] == "ports":
            ports = int(f[1]); continue
        if f[0] in ("ancla", "ancla?"):
            bloques.append((parse_ancla(f), [])); cur = 0
            continue
        t, act = f[0], f[1]
        dur = int(f[2]) if len(f) > 2 else 4
        if t.startswith("@") and len(bloques) > 1:
            raise SystemExit(f"padgen: «@F» solo vale antes de la primera ancla: {' '.join(f)}")
        start = int(t[1:]) if t.startswith("@") else cur + int(t[1:]) if t.startswith("+") else None
        if start is None: raise SystemExit(f"tiempo inválido: {t}")
        bloques[-1][1].append((start, dur, parse_action(act), " ".join(f)))
        cur = start + dur
    used = max((port for _, ev in bloques for _, _, acts, _ in ev for port in acts), default=0)
    if used >= ports:
        sys.stderr.write(f"padgen: aviso: el guion usa P{used + 1} pero «ports {ports}»: ese mando irá desconectado\n")
    return bloques, ports


def segments(events):
    """eventos de un bloque → [(desde, hasta, mask, [(w0, w1) de cada puerto de mask])]: tramos de entrada constante
    (reposo fuera) y, si el bloque acaba en una espera «-», un tramo de mask 0 hasta su final (marca el fin de las acciones)"""
    if not events: return []
    frames, end = merge(events), max(s + d for s, d, _, _ in events)
    out, run = [], None
    for fr in range(0, end + 1):
        key = None
        if fr < end:
            ws = [words01(frames.get((fr, port), (0, 0, 0, 0, 0))) for port in range(4)]
            mask = sum(1 << port for port in range(4) if ws[port] != (0, 0))
            key = (mask, tuple(ws[port] for port in range(4) if mask >> port & 1)) if mask else None
        if run and (key != run[2] or fr - run[0] >= LARGO_MAX):
            out.append((run[0], run[1], run[2][0], list(run[2][1]))); run = None
        if key is not None:
            if run: run[1] = fr
            else: run = [fr, fr, key]
    last = max((h for _, h, _, _ in out), default=-1)
    for d in range(last + 1, end, LARGO_MAX):
        out.append((d, min(d + LARGO_MAX, end) - 1, 0, []))
    return out


def tabla_anclada(script):
    """→ (anclas, segmentos, puertos): segmentos = [(k, desde, hasta, mask, palabras)], k = -1 la implícita (primero)"""
    bloques, ports = build_anclada(script)
    anclas = [a for a, _ in bloques[1:]]
    segs = [(k - 1, d, h, m, w) for k, (_, ev) in enumerate(bloques) for d, h, m, w in segments(ev)]
    return anclas, segs, ports


def texto_anclada(anclas, segs, ports, nombre):
    w2, w12 = words_p(ports)
    out = ["# anclada v1",
           f"# RKO — padgen {nombre}: {len(anclas)} anclas, {len(segs)} segmentos, {ports} mando(s) (tools/pad/ANCLAS.md)",
           "P " + " ".join([str(ports)] + [f"{x:08x}" for x in w2 + [w12]])]
    k_ant = None
    for k, d, h, m, w in segs + [(len(anclas), 0, 0, 0, [])]:
        while k_ant is None or k_ant < k:     # cada A delante de sus S (y las que no tienen S, en orden)
            k_ant = -1 if k_ant is None else k_ant + 1
            if 0 <= k_ant < len(anclas):
                a = anclas[k_ant]
                out.append(f"# {a['txt']}")
                out.append(f"A {k_ant} {int(a['opcional'])} {a['tope']:#x} {hx(a['escena'])} {hx(a['modo'])} {a['menu_i']} "
                           f"{hx(a['menu_v'])} {a['mem_addr']:#x} {a['mem_val']:#x}")
        if k < len(anclas):
            out.append(f"S {k} {d:#x} {h:#x} {m:#x}" + "".join(f" {a:08x} {b:08x}" for a, b in w))
    return "\n".join(out) + "\n"


def hx(v):
    return "-1" if v == -1 else f"{v:#x}" if v >= 0 else f"-{-v:#x}"


def binario_anclada(anclas, segs, ports):
    if len(anclas) > 0xFE or len(segs) > 0xFFFF:
        raise SystemExit(f"padgen: la tabla binaria admite 254 anclas y 65535 segmentos ({len(anclas)}, {len(segs)})")
    w2, w12 = words_p(ports)
    b = bytearray(struct.pack(">4sHHB3x4II", b"ANC2", len(anclas), len(segs), ports, *w2, w12))   # v2 (ANC1 retirado)
    for a in anclas:
        b += struct.pack(">hhbBhIII", a["escena"], a["modo"], a["menu_i"], int(a["opcional"]), a["menu_v"], a["tope"],
                         a["mem_addr"], a["mem_val"])
    for k, d, h, m, w in segs:
        if d > 0xFFFFFFFF: raise SystemExit(f"padgen: segmento fuera de rango ({d})")
        b += struct.pack(">IHBB", d, h - d + 1, 0xFF if k < 0 else k, m)
        for w0, w1 in w: b += struct.pack(">II", w0, w1)
    return bytes(b)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("script")
    ap.add_argument("--show", action="store_true", help="resumen de los eventos con su frame")
    ap.add_argument("--anclada", action="store_true", help="tabla anclada en texto (tools/pad/ANCLAS.md) a la salida")
    ap.add_argument("--anclada-bin", metavar="F.bin", help="tabla anclada en binario big-endian (T-DOL) en F.bin")
    a = ap.parse_args()
    script = open(a.script).read().splitlines()
    if a.anclada or a.anclada_bin or (a.show and has_anchors(script)):   # T7.15 (A)
        anclas, segs, ports = tabla_anclada(script)
        if a.show:
            for k, d, h, m, w in segs:
                print(f"{'*' if k < 0 else k:>3} {d:6d}-{h:<6d} mask={m:x} " + " ".join(f"{x:08x}" for p in w for x in p))
            for k, an in enumerate(anclas): print(f"ancla {k}: {an['txt']}")
            print(f"{len(anclas)} anclas, {len(segs)} segmentos, {len(binario_anclada(anclas, segs, ports))} B en binario")
            return
        if a.anclada_bin:
            b = binario_anclada(anclas, segs, ports)
            open(a.anclada_bin, "wb").write(b)
            sys.stderr.write(f"padgen: {a.anclada_bin}: {len(anclas)} anclas, {len(segs)} segmentos, {len(b)} B\n")
        if a.anclada: sys.stdout.write(texto_anclada(anclas, segs, ports, a.script))
        return
    if has_anchors(script):
        raise SystemExit(f"padgen: {a.script} tiene anclas: la tabla por frames no existe; usa --anclada o --anclada-bin")
    events, frames, n, ports = build(script)
    if a.show:
        for s, d, _, txt in events:
            print(f"{s:6d}-{s + d - 1:<6d} {txt}")
        print(f"{n} frames")
        return
    print(f"# RKO — padgen {a.script}: {n} frames, {len(events)} acciones, {ports} mando(s)")
    w = sys.stdout.write
    for r in rows(frames, n, ports):
        w(" ".join(f"{x:08x}" for x in r) + "\n")


if __name__ == "__main__":
    main()
