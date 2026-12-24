"""Icono y LiveArea de la version publica: dibujo propio (un disco de sierra), sin nada del juego.
Salida: vita/sce_sys_publico (va en git). Formato: ../_VitaComun/guias/LIVEAREA.md"""
import math, os
from PIL import Image, ImageDraw, ImageFont

RAIZ = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
SAL = os.path.join(RAIZ, 'vita', 'sce_sys_publico')
LETRA = os.path.join(RAIZ, 'vita', 'fuentes', 'Jersey_10.ttf')
NOCHE, AMARILLO, BLANCO, ROJO = (16, 18, 24), (232, 196, 24), (236, 236, 232), (190, 48, 52)
XML = '''<?xml version="1.0" encoding="utf-8"?>
<livearea style="a1" format-ver="01.00" content-rev="1">
  <livearea-background>
    <image>bg.png</image>
  </livearea-background>
  <gate>
    <startup-image>startup.png</startup-image>
  </gate>
</livearea>
'''


def sierra(d, x, y, r, dientes=10):
    p = []
    for i in range(dientes * 2):
        a = math.pi * i / dientes
        q = r if i % 2 == 0 else r * .76
        p.append((x + q * math.cos(a), y + q * math.sin(a)))
    d.polygon(p, fill=BLANCO, outline=(0, 0, 0))
    d.ellipse([x - r * .3, y - r * .3, x + r * .3, y + r * .3], fill=NOCHE)
    d.ellipse([x - r * .1, y - r * .1, x + r * .1, y + r * .1], fill=ROJO)


def texto(d, x, y, t, tam, color):
    d.text((x, y), t, font=ImageFont.truetype(LETRA, tam), fill=color, anchor='mm')


def guarda(im, n):  # 8 bits con paleta completa: con otra cosa la consola rechaza el VPK (0x8010113D)
    q = im.quantize(256, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    p = q.getpalette()[:768]
    q.putpalette(p + [0] * (768 - len(p)))
    f = os.path.join(SAL, n)
    os.makedirs(os.path.dirname(f), exist_ok=True)
    q.save(f, optimize=True)
    assert open(f, 'rb').read()[24] == 8
    print(n, q.size)


def lienzo(w, h):
    im = Image.new('RGB', (w, h), NOCHE)
    return im, ImageDraw.Draw(im)


im, d = lienzo(128, 128); sierra(d, 64, 64, 56); guarda(im, 'icon0.png')
im, d = lienzo(960, 544); sierra(d, 480, 210, 150); texto(d, 480, 440, 'DISC ROOM VITA', 96, AMARILLO); guarda(im, 'pic0.png')
im, d = lienzo(840, 500); sierra(d, 120, 390, 170); sierra(d, 760, 80, 110); texto(d, 420, 90, 'DISC ROOM VITA', 80, AMARILLO)
texto(d, 560, 440, 'port no oficial', 40, BLANCO); guarda(im, 'livearea/contents/bg.png')
im, d = lienzo(280, 158); sierra(d, 140, 62, 52)  # la consola tapa la parte de abajo con «Iniciar»
guarda(im, 'livearea/contents/startup.png')
with open(os.path.join(SAL, 'livearea/contents/template.xml'), 'w', encoding='utf8', newline='\n') as f:
    f.write(XML)
