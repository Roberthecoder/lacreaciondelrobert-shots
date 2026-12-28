#!/bin/bash
# hoja.sh cine3d/<clave> salida.jpg "t1 t2 …" [ancho=300] [columnas] : hoja de cuadros para revisar
S="$(cd "$1" && pwd)"; O="$(realpath -m "$2")"; cd "$S"; W=$(( ${4:-300}/4*4 )); H=$((W*16/9/4*4)); D=$(mktemp -d); i=0
for t in $3; do f=$(python3 -c "print(round($t*48))"); ./tmp/film $W $H 2 48 $f $((f+1)) rot/lista.txt | ffmpeg -nostdin -y -loglevel error -f rawvideo -pix_fmt rgb24 -s ${W}x$H -i - -frames:v 1 $D/$(printf %02d $i).png; i=$((i+1)); done
C=${5:-$i}; ffmpeg -nostdin -y -loglevel error -i $D/%02d.png -q:v 2 -vf "tile=${C}x$(((i+C-1)/C)):padding=4" -frames:v 1 "$O"
