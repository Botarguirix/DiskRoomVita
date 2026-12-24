#!/bin/bash
# Arma dist/DiscRoomVita.zip (lo que se puede compartir): VPK publico, preparador y leeme. No publica nada.
cd "$(dirname "$0")/.."; bash tools/vita.sh publico || exit 1
rm -rf dist; mkdir -p dist/DiscRoomVita
cp build/vita_publico/disco.vpk dist/DiscRoomVita/DiscRoom.vpk; cp PREPARAR.bat tools/preparar/preparar.ps1 tools/preparar/LEEME.txt LICENSE dist/DiscRoomVita/
# nada del juego dentro
unzip -l dist/DiscRoomVita/DiscRoom.vpk | grep -iE '\.(win|ogg|csv)$|UserGameStats' && { echo "HAY ARCHIVOS DEL JUEGO"; exit 1; }
( cd dist && python -c "import shutil; shutil.make_archive('DiscRoomVita','zip','.','DiscRoomVita')" )
ls -l dist/DiscRoomVita.zip; sha256sum dist/DiscRoomVita/DiscRoom.vpk dist/DiscRoomVita.zip
