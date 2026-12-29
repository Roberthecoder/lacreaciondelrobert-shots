#!/bin/bash
# ensambla.sh cine3d/<clave> partes : une las partes con el sonido y revisa el resultado
set -e; R="$(cd "$(dirname "$0")" && pwd)"; cd "$1"; [ $(ls salida/p_*.mkv | wc -l) = $2 ]; read K S <<<"$(python3 -c "import json;c=json.load(open('shot.json'));print(c['clave'],c.get('sonoridad',-9.4))")"
python3 "$R/viento.py" audio.py; python3 audio.py $S; ls salida/p_*.mkv | sort | sed "s#^salida/#file '#;s#\$#'#" > salida/lista.txt
ffmpeg -nostdin -y -loglevel error -f concat -safe 0 -i salida/lista.txt -i salida/mezcla.wav -map 0:v -map 1:a -vf "settb=1/48,setpts=N" -r 48 -fps_mode cfr -c:v libx264 -preset fast -crf 12 -maxrate 40M -bufsize 60M -profile:v high -pix_fmt yuv420p -color_primaries bt709 -color_trc bt709 -colorspace bt709 -g 96 -c:a aac -b:a 256k -ar 48000 -movflags +faststart salida/base.mp4
python3 "$R/marca.py" . salida/base.mp4 salida/${K}_narrado.mp4; rm salida/base.mp4
python3 "$R/control.py" salida/${K}_narrado.mp4 shot.json; sha256sum salida/${K}_narrado.mp4 | tee salida/sha256.txt
