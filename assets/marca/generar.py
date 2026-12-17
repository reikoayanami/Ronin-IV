# RKO (17/12/26 18:44)
from pathlib import Path
from subprocess import run
import os
os.chdir(Path(__file__).parent)
ink='#10111b'
paper='#fff6df'
red='#ff5036'
def save(name,w,h,body):
    Path(name+'.svg').write_text(f'''<!-- RKO (17/12/26 18:44) -->
<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">{body}</svg>''')
    run(['rsvg-convert',name+'.svg','-o',name+'.png'],check=True)
def group(x,y,s,body):
    return f'<g transform="translate({x} {y}) scale({s})">{body}</g>'
def bg(w,h):
    return f'<rect width="{w}" height="{h}" fill="{ink}"/>'
four='M43 0H73L33 56H57V37L82 4V56H99L84 77H82V100H57V77H-6Z'
mark=f'''<circle cx="80" cy="80" r="67" fill="{red}"/>
<path fill="{ink}" d="M0 94L160 65V79L0 123Z"/>
<path transform="translate(39 30) skewX(-10)" fill="{paper}" d="{four}"/>'''
save('icono',1024,1024,bg(1024,1024)+group(0,0,6.4,mark))
save('emblema',1024,1024,group(0,0,6.4,mark))
for size in [16,32,48,64,128,256,512]:
    run(['rsvg-convert','-w',str(size),'icono.svg','-o',f'icono-{size}.png'],check=True)
R='M0 100V0H76L94 18V49L76 65H70L96 100H61L37 66H28V100ZM28 22V44H66V22Z'
O='M20 0H74L94 20V80L74 100H20L0 80V20ZM28 23V77H66V23ZM14 -22H91L81 -8H4Z'
N='M0 100V0H27L67 54V0H94V100H68L27 46V100Z'
I='M0 0H29V100H0Z'
V='M0 0H31L51 67L71 0H102L67 100H35Z'
letters=[R,O,N,I,N,I,V]
word='<g transform="translate(20 0) skewX(-10)">'+''.join(f'<path fill-rule="evenodd" transform="translate({x} 0)" fill="{paper if i<5 else red}" d="{d}"/>' for i,(x,d) in enumerate(zip([0,105,210,316,357,494,533],letters)))+'</g>'
save('logotipo',1600,320,group(14,66,2.4,word))
def line(x,y,size,t,c=paper):
    return f'<text x="{x}" y="{y}" font-family="DejaVu Sans Mono" font-size="{size}" fill="{c}">{t}</text>'
platforms='NATIVE PC PORT  /  LINUX  +  WINDOWS  +  STEAM DECK'
def streaks(w,h):
    return ''.join(f'<path fill="#212330" d="M{x} 0h{a}l{-h*.71} {h}h{-a}Z"/>' for x,a in [(w-28,10),(w,24),(w+43,80),(w+143,230)])
save('logo',1600,400,bg(1600,400)+streaks(1600,400)+group(36,24,2.2,mark)+group(416,90,1.68,word)+line(422,321,35,platforms))
save('miniatura',1280,640,bg(1280,640)+streaks(1280,640)+group(28,154,2,mark)+group(365,210,1.29,word)+line(370,399,26,platforms)+line(116,576,21,'Unofficial fan project · Not affiliated with the SCON4 team','#c0bfd0'))
run(['magick',*[f'icono-{size}.png' for size in (256,128,64,48,32,16)],'icono.ico'],check=True)
