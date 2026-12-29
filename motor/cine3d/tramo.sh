#!/bin/bash
export OMP_STACKSIZE=64M; ulimit -s unlimited 2>/dev/null || true   # escenas grandes: pila holgada (fallos del 28 dic)
# tramo.sh cine3d/<clave> i n : calcula la parte i de n (1080x1920, 48 cuadros nativos por segundo) → salida/p_XX.mkv
set -eo pipefail; cd "$1"; i=$2; n=$3; N=$(python3 -c "import json;print(json.load(open('shot.json'))['cuadros'])"); a=$((N*i/n)); b=$((N*(i+1)/n)); o=salida/p_$(printf %02d $i).mkv
./tmp/film 1080 1920 2 48 $a $b rot/lista.txt | ffmpeg -nostdin -y -loglevel error -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r 48 -i - -vf "scale=out_color_matrix=bt709:out_range=tv,format=yuv420p" -c:v libx264 -preset veryfast -qp 10 $o
[ "$(ffprobe -v error -count_packets -show_entries stream=nb_read_packets -of csv=p=0 $o)" = $((b-a)) ]
