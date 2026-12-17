#!/usr/bin/env python3
# RKO (11/11/26 14:07) — T7.20 (A): resumen del ritmo y del coste por frame de SCON4_VENTANA_TSV (scon4-core --ventana; docs/f7/ventana.md
# §7). Sale de build/t714/c/ritmo.py (T7.14 C) y build/t72/ventana/pruebas/ritmo.py (T7.2). Lee las columnas por su NOMBRE: vale para los
# TSV de T7.2 (i, frame…), los de T7.14-T7.19 (n, copia, retrace…) y los de T7.20 (espera_us, activa_us, cpu_us y las del vsync).
# Por fichero:
#   ritmo        (con el limitador: limite_ns ≥ 0) retraces virtuales por segundo real; |intervalo − 16 683,3 µs| entre copias de
#                retraces seguidos (p50/p90/p99/p99,9/máx; cuántos a más de 100 µs y de 1 ms); retraso sobre el límite (desp − límite);
#                reanclajes;
#   espera/CPU   espera activa por frame (SCON4_VENTANA_ESPERA) y CPU del hilo principal (cpu_us), en ms por segundo y % de un núcleo;
#   coste        juego + gxtrad + aurora por copia (lo que gasta el hilo principal sin contar la espera): p50/p99/p99,9/máx, por
#                componente, y las copias por encima del umbral (16,6833 ms) con su causa: arranque (primeras --desde copias), carga
#                (Δretrace ≥ 2: el juego tiene Δretrace periodos), cambio de escena, transición (Δretrace 0: varias copias en el mismo
#                retrace), aurora (pipelines que compilan o subidas; con la caché fría, casi todo), gxtrad o juego;
#   presentación simulada  con los costes medidos, cuándo se habría presentado cada copia con el limitador de 59,94 Hz (la de
#                ventana_aurora.cpp: ancla + (r − r0)·periodo, reanclando a más de 2 periodos): cuántas tarde (> 1 ms y > 1 periodo),
#                cuánto, y reanclajes. Es lo que notaría el jugador; sirve también para los lotes sin limitador (ventana oculta).
#   vsync        (columnas vblank_ns, ranura y salto de vblank.c, T7.20 B) pares de copias cuya ranura avanza lo mismo que el retrace
#                (cada frame del juego, un refresco), las que se corren (el monitor repite) y las copias con salto; vblank − despertar
#                (cuánto antes del vblank se suelta la copia) y cuántas acaban aurora_end_frame después de su vblank;
#   otras        cualquier otra columna numérica: media, p50, p99, máx y cuántas ≠ 0.
# Uso: tools/ventana_ritmo.py TSV… [--tabla] [--tsv SALIDA] [--tirones N] [--umbral MS] [--desde N]
#   --tabla     una fila de tabla Markdown por fichero (escenario = nombre del fichero sin .tsv) en vez del resumen largo
#   --tsv F     además, las cifras de cada fichero en F (una fila por fichero, cabecera con los nombres)
#   --tirones N cuántas copias lentas lista por fichero (12; 0 = ninguna)
#   --umbral MS umbral de copia lenta (por defecto un periodo, 16,6833 ms)
#   --desde N   las N primeras copias cuentan como «arranque» (2)
#   --con-carpeta  el nombre de la fila lleva delante la carpeta del fichero («libre_e300/vscom»): para barridos con el mismo escenario
# Percentiles por rango (el valor de la posición ⌊n·q⌋ de la lista ordenada), como el informe de ventana_aurora.cpp.
import argparse
import math
import os
import sys

P = 1001e9 / 60000  # periodo de VI en ns (16 683 333,3)
CONOCIDAS = {'i', 'n', 'frame', 'copia', 'retrace', 'logico', 'escena', 'bytes', 'llegada_ns', 'limite_ns', 'desp_ns', 'fin_ns',
             'juego_us', 'gxtrad_us', 'aurora_us', 'res', 'reancla', 'gxdec', 'espera_us', 'activa_us', 'cpu_us',
             'vblank_ns', 'ranura', 'salto'}


def q(v, p):
    if not v:
        return float('nan')
    v = sorted(v)
    return v[min(len(v) - 1, int(len(v) * p))]


def num(x):
    try:
        return float(x)
    except ValueError:
        return None


def leer(ruta):
    with open(ruta, errors='replace') as f:
        lin = [l.rstrip('\n').split('\t') for l in f if l.strip()]
    if not lin:
        return [], []
    cab = lin[0]
    filas = []
    for r in lin[1:]:
        filas.append({c: num(r[i]) if i < len(r) else None for i, c in enumerate(cab)})
    return cab, filas


def limite_ns(n):  # como ac::limite_ns: n·16 683 333 + n/3
    return n * 16683333 + n // 3


def simular(filas, tiene_r):
    """Presentación con el limitador de ventana_aurora.cpp a partir de los costes medidos. La copia se ve al terminar aurora_end_frame
    (fin = desp + lo que tarda end_frame: ahí compila los pipelines que faltan, dibuja y presenta), así que va tarde lo que su fin
    simulado pase de límite + end_frame típico (la mediana). Devuelve (tarde_ns por copia, reanclajes)."""
    posts = []
    for f in filas:
        aur = (f.get('aurora_us') or 0) * 1e3
        post = (f['fin_ns'] - f['desp_ns']) if f.get('fin_ns') is not None and f.get('desp_ns') is not None else 0.0
        posts.append(min(max(post, 0.0), aur))
    post_med = q(posts, .5) if posts else 0.0
    t = 0.0
    anclado, ancla, r0 = False, 0.0, 0
    tarde, reanclas = [], 0
    for k, f in enumerate(filas):
        juego = (f.get('juego_us') or 0) * 1e3
        trad = (f.get('gxtrad_us') or 0) * 1e3
        aur = (f.get('aurora_us') or 0) * 1e3
        post = posts[k]
        listo = t + juego + trad + (aur - post)
        r = int(f['retrace']) if tiene_r else k
        if not anclado or r < r0:
            anclado, ancla, r0 = True, listo, r
            desp, lim = listo, listo
        else:
            lim = ancla + limite_ns(r - r0)
            if listo < lim:
                desp = lim
            elif listo - lim > 2 * P:
                ancla, r0, desp = listo, r, listo
                reanclas += 1
            else:
                desp = listo
        tarde.append(max(0.0, (desp + post) - (lim + post_med)) if k else 0.0)
        t = desp + post
    return tarde, reanclas


def causa(k, f, ant, desde):
    if k < desde or f.get('n') == 0 or ant is None:
        return 'arranque'
    comp = {'juego': f.get('juego_us') or 0, 'gxtrad': f.get('gxtrad_us') or 0, 'aurora': f.get('aurora_us') or 0}
    dom = max(comp, key=comp.get)
    dr = None
    if f.get('retrace') is not None and ant.get('retrace') is not None:
        dr = int(f['retrace'] - ant['retrace'])
    if dom == 'aurora':
        return 'aurora'
    if dom == 'gxtrad':
        return 'gxtrad'
    if dr is not None and dr >= 2:
        return 'carga'
    if f.get('escena') is not None and ant.get('escena') is not None and f['escena'] != ant['escena']:
        return 'cambio de escena'
    if dr == 0:
        return 'transición'
    return 'juego'


def analizar(ruta, a):
    cab, filas = leer(ruta)
    col = set(cab)
    nombre = os.path.basename(ruta).rsplit('.tsv', 1)[0]
    nombre = nombre[:-6] if nombre.endswith('.ritmo') else nombre
    if a.con_carpeta:
        nombre = os.path.basename(os.path.dirname(os.path.abspath(ruta))) + '/' + nombre
    res = {'fichero': ruta, 'escenario': nombre, 'copias': len(filas)}
    if not filas or 'desp_ns' not in cab:
        res['no_vale'] = 1
        return res, ['%s: %s' % (ruta, 'vacío' if not filas else 'no es un TSV de SCON4_VENTANA_TSV (sin desp_ns)')]
    out = []
    tiene_r = 'retrace' in col
    con_lim = 'limite_ns' in col and any((f.get('limite_ns') or -1) >= 0 for f in filas)
    out.append('%s: %d copias%s' % (ruta, len(filas), '' if con_lim else ' (sin limitador)'))
    res['limitador'] = int(con_lim)
    # ---- ritmo (con el limitador)
    if con_lim and 'desp_ns' in col:
        iv, dev, ret = [], [], []
        suma_t = suma_r = 0.0
        for k in range(1, len(filas)):
            a0, b0 = filas[k - 1], filas[k]
            if (b0.get('reancla') or 0) or (b0.get('res') == 3) or b0.get('desp_ns') is None or a0.get('desp_ns') is None:
                continue
            dr = int(b0['retrace'] - a0['retrace']) if tiene_r else 1
            dt = b0['desp_ns'] - a0['desp_ns']
            suma_t += dt
            suma_r += dr
            if dr == 1:
                iv.append(dt)
                dev.append(abs(dt - P))
        for f in filas:
            if (f.get('limite_ns') or -1) >= 0 and f.get('desp_ns') is not None:
                ret.append(f['desp_ns'] - f['limite_ns'])
        # esperas limpias: solo las copias que llegaron al limitador ANTES de su límite (las otras salen tarde por el juego, no por
        # la espera): el error del despertar en sí. Llegada al limitador = desp − espera_us (T7.20); sin esa columna, llegada_ns.
        def espero(f):
            if (f.get('limite_ns') or -1) < 0 or f.get('desp_ns') is None:
                return False
            t1 = f['desp_ns'] - f['espera_us'] * 1e3 if f.get('espera_us') is not None else f.get('llegada_ns')
            return t1 is not None and t1 < f['limite_ns']
        ok = [espero(f) for f in filas]
        ret_l = [f['desp_ns'] - f['limite_ns'] for f, e in zip(filas, ok) if e]
        dev_l = []
        for k in range(1, len(filas)):
            a0, b0 = filas[k - 1], filas[k]
            if ok[k] and ok[k - 1] and not (b0.get('reancla') or 0) and (not tiene_r or b0['retrace'] - a0['retrace'] == 1):
                dev_l.append(abs(b0['desp_ns'] - a0['desp_ns'] - P))
        res.update({'retl_p50': q(ret_l, .5) / 1e3, 'retl_p99': q(ret_l, .99) / 1e3, 'retl_p999': q(ret_l, .999) / 1e3,
                    'retl_max': (max(ret_l) if ret_l else float('nan')) / 1e3, 'retl_100us': sum(1 for x in ret_l if x > 1e5),
                    'n_retl': len(ret_l), 'devl_p99': q(dev_l, .99) / 1e3, 'devl_p999': q(dev_l, .999) / 1e3,
                    'devl_max': (max(dev_l) if dev_l else float('nan')) / 1e3, 'n_devl': len(dev_l)})
        reanclas = sum(1 for f in filas[1:] if f.get('reancla'))
        if suma_t > 0:
            res['ritmo_hz'] = suma_r / (suma_t / 1e9)
        res.update({'dev_p50': q(dev, .5) / 1e3, 'dev_p90': q(dev, .9) / 1e3, 'dev_p99': q(dev, .99) / 1e3, 'dev_p999': q(dev, .999) / 1e3,
                    'dev_max': (max(dev) if dev else float('nan')) / 1e3, 'dev_100us': sum(1 for x in dev if x > 1e5),
                    'dev_1ms': sum(1 for x in dev if x > 1e6), 'n_iv': len(dev),
                    'ret_p50': q(ret, .5) / 1e3, 'ret_p99': q(ret, .99) / 1e3, 'ret_p999': q(ret, .999) / 1e3,
                    'ret_max': (max(ret) if ret else float('nan')) / 1e3, 'reanclas': reanclas})
        if iv:
            med = sum(iv) / len(iv)
            res['temblor'] = math.sqrt(sum((x - med) ** 2 for x in iv) / len(iv)) / 1e3
        out.append('  ritmo: %.4f retraces/s (objetivo 59,9401); temblor %.1f µs; |intervalo − 16683,3 µs| (%d intervalos de retraces '
                   'seguidos) p50 %.1f µs, p90 %.1f, p99 %.1f, p99,9 %.1f, máx %.1f; a más de 100 µs: %d, de 1 ms: %d'
                   % (res.get('ritmo_hz', float('nan')), res.get('temblor', float('nan')), len(dev), res['dev_p50'], res['dev_p90'],
                      res['dev_p99'], res['dev_p999'], res['dev_max'], res['dev_100us'], res['dev_1ms']))
        out.append('  retraso sobre el límite: p50 %.1f µs, p99 %.1f, p99,9 %.1f, máx %.1f (%d esperas); reanclajes: %d'
                   % (res['ret_p50'], res['ret_p99'], res['ret_p999'], res['ret_max'], len(ret), reanclas))
        out.append('  solo las copias que esperaron (llegaron antes del límite: el despertar en sí): retraso p50 %.1f µs, p99 %.1f, '
                   'p99,9 %.1f, máx %.1f, > 100 µs: %d de %d; |intervalo − periodo| entre dos que esperaron: p99 %.1f, p99,9 %.1f, máx %.1f (%d)'
                   % (res['retl_p50'], res['retl_p99'], res['retl_p999'], res['retl_max'], res['retl_100us'], len(ret_l),
                      res['devl_p99'], res['devl_p999'], res['devl_max'], len(dev_l)))
    # ---- espera activa y CPU
    if 'cpu_us' in col and 'fin_ns' in col and len(filas) > 1:
        seg = (filas[-1]['fin_ns'] - filas[0]['fin_ns']) / 1e9
        if seg > 0:
            cpu = sum(f.get('cpu_us') or 0 for f in filas[1:])
            act = sum(f.get('activa_us') or 0 for f in filas[1:])
            res.update({'cpu_ms_s': cpu / 1e3 / seg, 'cpu_pct': cpu / 1e4 / seg, 'activa_ms_s': act / 1e3 / seg, 'activa_pct': act / 1e4 / seg})
            acts = [f.get('activa_us') or 0 for f in filas if (f.get('limite_ns') or -1) >= 0]
            out.append('  CPU del hilo principal: %.1f ms/s (%.1f %% de un núcleo); espera activa: %.1f ms/s (%.2f %%)%s'
                       % (res['cpu_ms_s'], res['cpu_pct'], res['activa_ms_s'], res['activa_pct'],
                          '; por espera: p50 %.0f µs, p99 %.0f, máx %.0f' % (q(acts, .5), q(acts, .99), max(acts)) if acts else ''))
    # ---- coste por copia
    if 'juego_us' in col:
        coste = []
        for f in filas:
            coste.append(((f.get('juego_us') or 0) + (f.get('gxtrad_us') or 0) + (f.get('aurora_us') or 0)) * 1e3)
        cuerpo = coste[a.desde:] or coste
        umbral = a.umbral * 1e6
        res.update({'coste_p50': q(cuerpo, .5) / 1e6, 'coste_p99': q(cuerpo, .99) / 1e6, 'coste_p999': q(cuerpo, .999) / 1e6,
                    'coste_max': max(cuerpo) / 1e6, 'coste_media': sum(cuerpo) / len(cuerpo) / 1e6})
        comp_txt = []
        for c in ('juego_us', 'gxtrad_us', 'aurora_us'):
            v = [(f.get(c) or 0) for f in filas[a.desde:]] or [0]
            res[c[:-3] + '_p99'] = q(v, .99) / 1e3
            comp_txt.append('%s p50 %.2f / p99 %.2f / máx %.1f' % (c[:-3], q(v, .5) / 1e3, q(v, .99) / 1e3, max(v) / 1e3))
        lentas = []
        por_causa = {}
        tarde, reanclas_sim = simular(filas, tiene_r)
        for k, f in enumerate(filas):
            if coste[k] > umbral:
                cz = causa(k, f, filas[k - 1] if k else None, a.desde)
                por_causa[cz] = por_causa.get(cz, 0) + 1
                lentas.append((k, cz))
        res['lentas'] = len(lentas)
        res['causas'] = ', '.join('%s %d' % kv for kv in sorted(por_causa.items(), key=lambda kv: -kv[1]))
        t_cuerpo = tarde[a.desde:]
        res.update({'tarde_1ms': sum(1 for x in t_cuerpo if x > 1e6), 'tarde_periodo': sum(1 for x in t_cuerpo if x > P),
                    'tarde_max': (max(t_cuerpo) if t_cuerpo else 0) / 1e6, 'reanclas_sim': reanclas_sim})
        out.append('  coste por copia (juego + gxtrad + aurora; desde la copia %d): media %.2f ms, p50 %.2f, p99 %.2f, p99,9 %.2f, máx %.1f'
                   % (a.desde, res['coste_media'], res['coste_p50'], res['coste_p99'], res['coste_p999'], res['coste_max']))
        out.append('   por componente (ms): ' + '; '.join(comp_txt))
        out.append('   copias de más de %.4g ms: %d%s' % (a.umbral, len(lentas), (' (' + res['causas'] + ')') if lentas else ''))
        out.append('  presentación simulada con el limitador: tarde > 1 ms: %d, > 1 periodo: %d, máx %.1f ms; reanclajes %d'
                   % (res['tarde_1ms'], res['tarde_periodo'], res['tarde_max'], reanclas_sim))
        if a.tirones and lentas:
            peores = sorted(lentas, key=lambda kc: -coste[kc[0]])[:a.tirones]
            for k, cz in sorted(peores):
                f = filas[k]
                dr = int(f['retrace'] - filas[k - 1]['retrace']) if k and tiene_r else None
                out.append('   copia %s (retrace %s, lógico %s, escena %s): %.1f ms = juego %.1f + gxtrad %.1f + aurora %.1f; Δretrace %s; %s; %s'
                           % (int(f['copia']) if f.get('copia') is not None else int(f.get('frame') or k),
                              int(f['retrace']) if tiene_r else '-', int(f['logico']) if f.get('logico') is not None else '-',
                              int(f['escena']) if f.get('escena') is not None else '-', coste[k] / 1e6, (f.get('juego_us') or 0) / 1e3,
                              (f.get('gxtrad_us') or 0) / 1e3, (f.get('aurora_us') or 0) / 1e3, dr if dr is not None else '-', cz,
                              'tarde %.1f ms' % (tarde[k] / 1e6) if tarde[k] > 0 else 'a tiempo'))
    # ---- vsync (T7.20 B: vblank.h): ranuras del monitor; −1 en vblank_ns y ranura sin vsync
    if 'ranura' in col and any((f.get('ranura') if f.get('ranura') is not None else -1) >= 0 for f in filas):
        bien = repite = corre = 0
        for k in range(1, len(filas)):
            a0, b0 = filas[k - 1], filas[k]
            # RKO (11/11/26 17:26) — T7.20 (R): «is None», no «or -1»: la ranura 0 (la del primer frame) es válida y se descartaba
            ra, rb = a0.get('ranura'), b0.get('ranura')
            if ra is None or rb is None or ra < 0 or rb < 0 or b0.get('reancla'):
                continue
            dn, dr = b0['ranura'] - a0['ranura'], (b0['retrace'] - a0['retrace']) if tiene_r else 1
            if dn == dr:
                bien += 1
            elif dn > dr:
                corre += 1
            else:
                repite += 1
        saltos = [f.get('salto') or 0 for f in filas]
        antes = [f['vblank_ns'] - f['desp_ns'] for f in filas if (f.get('vblank_ns') if f.get('vblank_ns') is not None else -1) >= 0]
        fin_tras = sum(1 for f in filas if (f.get('vblank_ns') if f.get('vblank_ns') is not None else -1) >= 0 and f['fin_ns'] > f['vblank_ns'])
        res.update({'vs_bien': bien, 'vs_corre': corre, 'vs_repite': repite, 'vs_saltos': sum(1 for x in saltos if x), 'vs_fin_tras': fin_tras})
        out.append('  vsync: pares de copias con Δranura = Δretrace %d, más ranuras (el reloj se corrió: el monitor repitió) %d, menos %d; '
                   'copias con salto ≠ 0: %d (%d ranuras)' % (bien, corre, repite, res['vs_saltos'], sum(saltos)))
        if antes:
            out.append('   vblank − despertar: p1 %.2f ms, p50 %.2f, mín %.2f (negativo = soltada tras el vblank: %d); end_frame acabado tras su '
                       'vblank: %d de %d' % (q(antes, .01) / 1e6, q(antes, .5) / 1e6, min(antes) / 1e6, sum(1 for x in antes if x < 0),
                                             fin_tras, len(antes)))
    # ---- otras columnas
    for c in cab:
        if c in CONOCIDAS:
            continue
        v = [f[c] for f in filas if f.get(c) is not None]
        if not v:
            continue
        nz = sum(1 for x in v if x != 0)
        out.append('  %s: media %.3f, p50 %.3f, p99 %.3f, máx %.3f; ≠ 0 en %d de %d' % (c, sum(v) / len(v), q(v, .5), q(v, .99), max(v), nz, len(v)))
        res[c + '_no0'] = nz
    return res, out


CAMPOS = ['escenario', 'copias', 'limitador', 'ritmo_hz', 'temblor', 'dev_p50', 'dev_p90', 'dev_p99', 'dev_p999', 'dev_max', 'dev_100us',
          'dev_1ms', 'ret_p50', 'ret_p99', 'ret_p999', 'ret_max', 'retl_p50', 'retl_p99', 'retl_p999', 'retl_max', 'retl_100us', 'n_retl',
          'devl_p99', 'devl_p999', 'devl_max', 'n_devl', 'reanclas', 'cpu_ms_s', 'cpu_pct', 'activa_ms_s', 'activa_pct',
          'coste_media', 'coste_p50', 'coste_p99', 'coste_p999', 'coste_max', 'juego_p99', 'gxtrad_p99', 'aurora_p99', 'lentas', 'causas',
          'tarde_1ms', 'tarde_periodo', 'tarde_max', 'reanclas_sim']


def fmt(x, d=2):
    if x is None:
        return '-'
    if isinstance(x, float):
        return '-' if math.isnan(x) else ('%.' + str(d) + 'f') % x
    return str(x)


def main():
    ap = argparse.ArgumentParser(description='Resumen del ritmo y del coste por frame de SCON4_VENTANA_TSV')
    ap.add_argument('tsv', nargs='+')
    ap.add_argument('--tabla', action='store_true')
    ap.add_argument('--tsv', dest='salida')
    ap.add_argument('--tirones', type=int, default=12)
    ap.add_argument('--umbral', type=float, default=P / 1e6)
    ap.add_argument('--desde', type=int, default=2)
    ap.add_argument('--con-carpeta', action='store_true')
    a = ap.parse_args()
    filas = []
    for ruta in a.tsv:
        res, out = analizar(ruta, a)
        filas.append(res)
        if not a.tabla:
            print('\n'.join(out))
    if a.tabla:
        print('| Escenario | Copias | Coste p50 | p99 | p99,9 | máx (ms) | > 16,6 ms (causas) | Tarde sim. > 1 ms | |Δ| p99 / p99,9 (µs) | Retraso p99 (µs) | CPU % |')
        print('|---|---:|---:|---:|---:|---:|---|---:|---|---:|---:|')
        for r in filas:
            if r.get('no_vale'):
                continue
            print('| %s | %s | %s | %s | %s | %s | %s%s | %s | %s | %s | %s |' % (
                r['escenario'], r['copias'], fmt(r.get('coste_p50')), fmt(r.get('coste_p99')), fmt(r.get('coste_p999')),
                fmt(r.get('coste_max'), 1), r.get('lentas', '-'), (' (' + r['causas'] + ')') if r.get('causas') else '',
                r.get('tarde_1ms', '-'), ('%s / %s' % (fmt(r.get('dev_p99'), 1), fmt(r.get('dev_p999'), 1))) if r.get('limitador') else '-',
                fmt(r.get('ret_p99'), 1) if r.get('limitador') else '-', fmt(r.get('cpu_pct'), 1)))
    if a.salida:
        with open(a.salida, 'w') as f:
            f.write('\t'.join(CAMPOS) + '\n')
            for r in filas:
                f.write('\t'.join(fmt(r.get(c), 4) for c in CAMPOS) + '\n')
    return 0


if __name__ == '__main__':
    sys.exit(main())
