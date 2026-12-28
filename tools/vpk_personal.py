"""Hace TU VPK de Disc Room en tu PC.  /  Builds YOUR Disc Room VPK on your PC.

  python tools/vpk_personal.py ["carpeta del juego"] [--imagenes carpeta]

Comprueba que tu juego es la version admitida, compila el VPK con tus imagenes (si las das)
y dice que lleva dentro. No convierte ni copia datos del juego: eso lo hacen PREPARAR.bat
(copia tal cual) y la propia Vita. Sale en build/personal/.
Necesita: VitaSDK con vitaGL, CMake, Ninja y, solo para imagenes propias, Pillow."""
import argparse, hashlib, os, re, shutil, subprocess, sys, zipfile

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
APPID = '1229580'
SHA = 'e5f248545db714413592076aa050a62eff46113127cd6623669cfa3a7b2301f1'  # data.win, Steam build 21422241
SAL = os.path.join(RAIZ, 'build', 'personal')
IMAGENES = ('icono', 'arranque', 'fondo', 'logo')


def fallo(t):
    sys.exit('ERROR: ' + t)


def bibliotecas():  # carpetas de Steam donde puede estar el juego
    s = []
    if os.name == 'nt':
        import winreg
        for raiz, clave, nombre in ((winreg.HKEY_CURRENT_USER, r'Software\Valve\Steam', 'SteamPath'),
                                    (winreg.HKEY_LOCAL_MACHINE, r'SOFTWARE\WOW6432Node\Valve\Steam', 'InstallPath')):
            try:
                with winreg.OpenKey(raiz, clave) as k:
                    s.append(winreg.QueryValueEx(k, nombre)[0])
            except OSError:
                pass
    else:
        s += [os.path.expanduser(p) for p in ('~/.steam/steam', '~/.local/share/Steam')]
    for p in list(s):
        v = os.path.join(p, 'steamapps', 'libraryfolders.vdf')
        if os.path.isfile(v):
            with open(v, encoding='utf8', errors='replace') as f:
                s += [m.replace('\\\\', '\\') for m in re.findall(r'"path"\s+"([^"]+)"', f.read())]
    return s


def comprueba_juego(carpeta):
    if not carpeta:
        carpeta = next((c for c in (os.path.join(b, 'steamapps', 'common', 'Disc Room') for b in bibliotecas())
                        if os.path.isfile(os.path.join(c, 'data.win'))), None)
        if not carpeta:
            fallo('no encuentro Disc Room en Steam. Indica su carpeta: python tools/vpk_personal.py "D:\\...\\Disc Room"')
    datos = os.path.join(carpeta, 'data.win')
    if not os.path.isfile(datos):
        fallo(f'en "{carpeta}" no hay data.win.')
    h = hashlib.sha256()
    with open(datos, 'rb') as f:
        for trozo in iter(lambda: f.read(1 << 20), b''):
            h.update(trozo)
    if h.hexdigest() != SHA:
        fallo(f'ese data.win no es el de la version admitida (Steam {APPID}, build 21422241).')
    print('Juego comprobado:', carpeta)


def busca(programa, *donde):
    r = shutil.which(programa) or next((p for p in donde if os.path.isfile(p)), None)
    if not r:
        fallo(f'no encuentro {programa}. Instalalo o ponlo en el PATH.')
    return r


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('juego', nargs='?', help='carpeta de Disc Room (si falta, se busca en Steam)')
    a.add_argument('--imagenes', help='carpeta con ' + ', '.join(n + '.png' for n in IMAGENES))
    o = a.parse_args()
    comprueba_juego(o.juego)

    sdk = os.environ.get('VITASDK') or ('C:/vitasdk' if os.name == 'nt' else '/usr/local/vitasdk')
    herramientas = os.path.join(sdk, 'share', 'vita.toolchain.cmake')
    if not os.path.isfile(herramientas):
        fallo(f'no hay VitaSDK en "{sdk}" (define la variable VITASDK).')
    env = dict(os.environ, VITASDK=sdk)
    env['PATH'] = os.pathsep.join([os.path.join(sdk, 'bin'), env['PATH']] + (['C:/msys64/ucrt64/bin'] if os.name == 'nt' else []))
    os.environ['PATH'] = env['PATH']
    cmake, ninja = busca('cmake'), busca('ninja')

    atajos = all(os.path.isfile(os.path.join(RAIZ, 'runner', n)) for n in ('atajos.cpp', 'atajos_dib.inc'))
    obra = os.path.join(SAL, 'obra')
    shutil.rmtree(obra, ignore_errors=True)  # sin restos de una compilacion anterior
    os.makedirs(obra)
    ajustes = [f'-DCMAKE_TOOLCHAIN_FILE={herramientas}', f'-DCMAKE_MAKE_PROGRAM={ninja}', '-DVITA=ON',
               f'-DPUBLICO={"OFF" if atajos else "ON"}']

    arte = None
    if o.imagenes:
        carpeta = os.path.abspath(o.imagenes)
        hay = [n for n in IMAGENES if os.path.isfile(os.path.join(carpeta, n + '.png'))]
        if not hay:
            fallo(f'en "{carpeta}" no hay ninguna de: ' + ', '.join(n + '.png' for n in IMAGENES))
        arte = os.path.join(SAL, 'arte')
        shutil.rmtree(arte, ignore_errors=True)
        shutil.copytree(os.path.join(RAIZ, 'vita', 'sce_sys_publico'), arte)  # lo que falte queda con el dibujo libre
        if subprocess.call([sys.executable, os.path.join(RAIZ, 'tools', 'make_livearea_personal.py'), carpeta, arte]):
            fallo('no pude convertir las imagenes (hace falta Pillow: python -m pip install Pillow).')
        ajustes.append('-DARTE_DIR=' + arte.replace(os.sep, '/'))  # CMake no admite barras de Windows aqui

    registro = os.path.join(SAL, 'compilacion.log')
    print('Compilando (varios minutos)...', flush=True)
    with open(registro, 'w', encoding='utf8', errors='replace') as log:
        for orden in ([cmake, '-S', RAIZ, '-B', obra, '-G', 'Ninja'] + ajustes, [cmake, '--build', obra]):
            if subprocess.call(orden, env=env, stdout=log, stderr=subprocess.STDOUT):
                fallo('la compilacion fallo. Mira ' + registro)

    vpk = os.path.join(SAL, 'DiscRoom_personal.vpk')
    shutil.copyfile(os.path.join(obra, 'disco.vpk'), vpk)
    with zipfile.ZipFile(vpk) as z:
        dentro = z.namelist()
    del_juego = [n for n in dentro if n.lower().endswith(('.win', '.ogg', '.csv', '.dat'))]
    if del_juego:
        fallo('hay archivos del juego dentro del VPK: ' + ', '.join(del_juego))

    print('\nHecho:', vpk)
    print('Lleva:')
    if atajos:
        print('  - atajos nativos: SI (funciones del juego reescritas; va mas rapido; NO lo compartas)')
    else:
        print('  - atajos nativos: NO. No estan en runner/ (no se publican), asi que es igual de rapido que el VPK publico.')
    if arte:
        print('  - LiveArea: tus imagenes (' + ', '.join(n + '.png' for n in hay) + ')' + ('; el resto, el dibujo libre' if len(hay) < len(IMAGENES) else ''))
    elif atajos and os.path.isfile(os.path.join(RAIZ, 'vita', 'sce_sys_personal', 'icon0.png')):
        print('  - LiveArea: la que ya habia en vita/sce_sys_personal')
    else:
        print('  - LiveArea: el dibujo libre' if not atajos else '  - LiveArea: ninguna (icono basico)')
    print('  - archivos del juego: ninguno. Preparalos con PREPARAR.bat y copialos a ux0:data/diskroom/')


if __name__ == '__main__':
    main()
