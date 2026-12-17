# RKO (17/12/26 19:19) — imágenes de la biblioteca de Steam de Rōnin IV a partir de los logos de Codex (assets/marca)
# Uso: python3 tools/deck/imagenes_steam.py assets/marca (en la carpeta actual deja <appid>.png, <appid>p.png, <appid>_hero.png y <appid>_logo.png;
# el appid es el del acceso de la Deck, 2539581101; para otro, cambia A). Van a ~/.local/share/Steam/userdata/<id>/config/grid/ con Steam cerrado.
from PIL import Image, ImageDraw
import sys
M = sys.argv[1]; A = '2539581101'
mini = Image.open(f'{M}/miniatura.png').convert('RGB')
bg = mini.getpixel((20, 20))
emb = Image.open(f'{M}/emblema.png').convert('RGBA')
logo = Image.open(f'{M}/logotipo.png').convert('RGBA')
def rayas(im, x0):
    d = ImageDraw.Draw(im); w, h = im.size; c = (34, 36, 52)
    for dx, g in ((0, 60), (90, 18), (150, 260)):
        x = x0 + dx; d.polygon([(x + h * 0.7, 0), (x + h * 0.7 + g, 0), (x + g, h), (x, h)], fill=c)
def pon(im, src, ancho, cx, cy):
    s = src.resize((ancho, round(src.height * ancho / src.width)), Image.LANCZOS)
    im.alpha_composite(s, (round(cx - s.width / 2), round(cy - s.height / 2)))
# cápsula horizontal 920x430: la miniatura recortada
c = mini.resize((920, 460), Image.LANCZOS).crop((0, 15, 920, 445)); c.save(f'{A}.png')
# cápsula vertical 600x900
p = Image.new('RGBA', (600, 900), bg); rayas(p, 330)
pon(p, emb, 420, 300, 330); pon(p, logo, 520, 300, 680); p.convert('RGB').save(f'{A}p.png')
# cabecera 1920x620 (Steam le pone el logo encima, abajo a la izquierda): rayas y el emblema a la derecha
h = Image.new('RGBA', (1920, 620), bg); rayas(h, 1250)
pon(h, emb, 560, 1560, 310); h.convert('RGB').save(f'{A}_hero.png')
# logo: el rótulo con transparencia
logo.save(f'{A}_logo.png')
