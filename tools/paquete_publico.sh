#!/bin/bash
# Arma dist/DiscRoomVita.zip (lo que se puede compartir): VPK publico, preparador, leeme y herramienta del VPK personal. No publica nada.
cd "$(dirname "$0")/.."; bash tools/vita.sh publico || exit 1
rm -rf dist; mkdir -p dist/DiscRoomVita
cp build/vita_publico/disco.vpk dist/DiscRoomVita/DiscRoom.vpk; cp PREPARAR.bat tools/preparar/preparar.ps1 tools/preparar/LEEME.txt LICENSE dist/DiscRoomVita/
# nada del juego dentro
unzip -l dist/DiscRoomVita/DiscRoom.vpk | grep -iE '\.(win|ogg|csv)$|UserGameStats' && { echo "HAY ARCHIVOS DEL JUEGO"; exit 1; }
( cd dist && python -c "import shutil; shutil.make_archive('DiscRoomVita','zip','.','DiscRoomVita')" )
# Herramienta del VPK personal: el codigo que va en git (lo ignorado, como los atajos y el juego, no entra)
python - <<'FIN' || exit 1
import subprocess, zipfile
lista = subprocess.check_output(['git', 'ls-files', '-z', '--cached', '--others', '--exclude-standard']).decode().split('\0')
with zipfile.ZipFile('dist/DiscRoomVita_VPKpersonal.zip', 'w', zipfile.ZIP_DEFLATED) as z:
    for f in filter(None, lista):
        assert not f.lower().endswith(('.win', '.ogg', '.csv', '.dat', '.vpk')) and 'atajos.cpp' not in f and 'atajos_dib' not in f, f
        z.write(f, 'DiscRoomVita_VPKpersonal/' + f)
FIN
ls -l dist/*.zip; sha256sum dist/DiscRoomVita/DiscRoom.vpk dist/*.zip
