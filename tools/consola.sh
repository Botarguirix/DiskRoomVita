#!/bin/bash
# Prueba en la consola: consola.sh NOMBRE MAXSEG opciones...   (una opcion o valor por argumento; acaba con --pasos N para que el juego salga solo)
# Sube prueba.txt con nombre unico y lo mueve a su sitio, lanza, espera a que el juego salga y baja el registro a work/consola/NOMBRE.log
cd "$(dirname "$0")/.."; . tools/local.env; p=$(pwd -W); W="/mnt/${p:0:1}"; W="${W,,}${p:2}"; n=$1; max=$2; shift 2; mkdir -p work/consola
va(){ tools/va.sh "$@"; }; D=ux0:data/diskroom; t=$(date +%s%N); q=work/consola/op_${n}_$t.txt
va system snapshot | grep -q '"foreground":{"kind":"none"' || { echo "$n: hay algo abierto en la consola; no sigo"; exit 1; }
va fs mkdir $D/pruebas >/dev/null 2>&1                                   # sin esta carpeta, mover falla
va fs move --yes $D/prueba.txt $D/pruebas/sobrante_$t.txt >/dev/null 2>&1 # puede no haberlo
printf '%s\n' "$@" --marca $t > $q
va fs upload --yes "$W/$q" $D/pruebas/op_$t.txt > work/consola/subida_op.txt 2>&1
va fs move --yes $D/pruebas/op_$t.txt $D/prueba.txt >/dev/null 2>&1
va fs download $D/prueba.txt "$W/$q.leido" >/dev/null 2>&1; cmp -s $q $q.leido || { echo "$n: prueba.txt no quedo en la consola"; exit 1; }
va fs move --yes $D/registro.txt $D/pruebas/registro_$t.txt >/dev/null 2>&1   # para no bajar nunca el de la vez anterior
s0=$SECONDS; va app launch $TITLE_ID | grep -o '"status": *"[a-z_]*"' | head -1; sleep ${MIN:-30}
while va system snapshot | grep -q "\"title_id\":\"$TITLE_ID\""; do
  [ $((SECONDS-s0)) -ge $max ] && { echo "$n: sigue abierto tras $max s, lo cierro"; va app close $TITLE_ID >/dev/null; sleep 4; break; }; sleep 5; done
rm -f work/consola/$n.log; va fs download $D/registro.txt "$W/work/consola/$n.log" >/dev/null 2>&1
va fs move --yes $D/prueba.txt $D/pruebas/hecha_$t.txt >/dev/null 2>&1
[ -s work/consola/$n.log ] && echo "$n listo en $((SECONDS-s0)) s: $(grep -c . work/consola/$n.log) lineas" || { echo "$n: no se pudo bajar el registro"; exit 1; }
