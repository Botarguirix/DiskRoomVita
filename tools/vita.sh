#!/bin/bash
# Compila el VPK: vita.sh [rapido]   (rapido = build/vita_rapido, sin optimizacion al enlazar: solo para probar)
cd "$(dirname "$0")/.."; export VITASDK=${VITASDK:-C:/vitasdk} PATH=/c/vitasdk/bin:/c/msys64/ucrt64/bin:$PATH
B=build/vita; O=OFF; [ "$1" = rapido ] && { B=build/vita_rapido; O=ON; }
[ -f $B/build.ninja ] || cmake -S . -B $B -G Ninja -DVITA=ON -DRAPIDO=$O -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake > /dev/null
cmake --build $B --target all > work/bv.log 2>&1; r=$?; grep -E 'error|undefined' work/bv.log | cut -c1-300 | head -20; ls -la $B/disco.vpk; exit $r
