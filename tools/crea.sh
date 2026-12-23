#!/bin/bash
# Hace aparecer objetos sueltos en la primera sala (PC) y resume los fallos: [MATA=paso] crea.sh Objeto1 Objeto2 ...
cd "$(dirname "$0")/.."
una(){ mkdir -p work/partidas/cr_$1; cp -r ${PARTIDA:-work/partidas/g1}/0 work/partidas/cr_$1/; SIGUE=1 RM_DXT=1 L=1 H=${H:-6} T=60 bash tools/prueba.sh cr_$1 ${P:-2000} ${CADA:-100} --mando "300=CRUZ:5,480=CRUZ:5,700=CRUZ:5,900=CRUZ:5${MAS}" --crea ${CREA:-1050},$1 ${MATA:+--mata $MATA,$1} >/dev/null 2>&1; cp work/cr_$1_${VE:-01300}.bmp work/ve_$1.bmp 2>/dev/null; grep -v 'OS err\|Input' work/cr_$1.log | grep '\[crea\]\|\[mata\]\|\[logro\]\|snd.*Boss\|error\|falla\|falta\|resumen' | grep -v '0 con error' | cut -c1-260 | sed "s/^/$1 /"; rm -f work/cr_$1_*.bmp; rm -rf work/partidas/cr_$1; }
export -f una; printf '%s\n' "$@" | xargs -P 4 -I{} bash -c 'una {}'
