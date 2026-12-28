"""Icono y LiveArea personales a partir de work/arte (fondo, logo, icono y arranque .png).
Salida: vita/sce_sys_personal (fuera de git); CMake la mete en el VPK si existe. Formato: ../_VitaComun/guias/LIVEAREA.md"""
import os, sys
from PIL import Image

RAIZ = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
# Uso: make_livearea_personal.py [carpeta de imagenes] [salida]; las imagenes que falten se saltan
ARTE, SAL = sys.argv[1:3] if len(sys.argv) > 2 else (os.path.join(RAIZ, 'work', 'arte'), os.path.join(RAIZ, 'vita', 'sce_sys_personal'))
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


def abre(n, modo='RGB'):
    return Image.open(os.path.join(ARTE, n + '.png')).convert(modo)


def cubre(im, w, h):  # escala hasta llenar y recorta lo que sobra por igual
    e = max(w / im.width, h / im.height)
    im = im.resize((round(im.width * e), round(im.height * e)), Image.Resampling.LANCZOS)
    x, y = (im.width - w) // 2, (im.height - h) // 2
    return im.crop((x, y, x + w, y + h))


def guarda(im, n, w, h):  # 8 bits con paleta completa: con otra cosa la consola rechaza el VPK (0x8010113D)
    assert im.size == (w, h)
    q = im.quantize(256, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    p = q.getpalette()[:768]
    q.putpalette(p + [0] * (768 - len(p)))
    f = os.path.join(SAL, n)
    os.makedirs(os.path.dirname(f), exist_ok=True)
    q.save(f, optimize=True)
    r = Image.open(f)
    assert r.mode == 'P' and len(r.getpalette()) == 768 and open(f, 'rb').read()[24] == 8
    print(n, r.size, os.path.getsize(f))


def hay(n):
    return os.path.isfile(os.path.join(ARTE, n + '.png'))


if hay('icono'):
    guarda(cubre(abre('icono'), 128, 128), 'icon0.png', 128, 128)
if hay('arranque'):
    guarda(cubre(abre('arranque'), 960, 544), 'pic0.png', 960, 544)
if hay('fondo'):
    guarda(cubre(abre('fondo'), 840, 500), 'livearea/contents/bg.png', 840, 500)
if hay('logo'):  # Boton: el texto «Iniciar» de la consola tapa desde y=121, asi que el logo va arriba
    logo = abre('logo', 'RGBA')
    logo = logo.resize((260, round(logo.height * 260 / logo.width)), Image.Resampling.LANCZOS)
    b = Image.new('RGB', (280, 158), (122, 20, 24))
    b.paste(logo, (10, 12), logo)
    guarda(b, 'livearea/contents/startup.png', 280, 158)
os.makedirs(os.path.join(SAL, 'livearea/contents'), exist_ok=True)
with open(os.path.join(SAL, 'livearea/contents/template.xml'), 'w', encoding='utf8', newline='\n') as f:
    f.write(XML)
