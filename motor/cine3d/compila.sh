#!/bin/bash
# compila.sh cine3d/<clave> → <clave>/tmp/film   (ARQ=native más rápido en tu máquina; x86-64-v3 corre en cualquiera)
set -e; R="$(cd "$(dirname "$0")" && pwd)"; S="$(cd "$1" && pwd)"; mkdir -p "$S/tmp" "$S/salida"; cd "$S"
g++ -O3 -maccumulate-outgoing-args -march=${ARQ:-x86-64-v3} -ffast-math -fopenmp -std=c++20 -w -I"$R" -Isrc "$R/pelicula.cpp" -o tmp/film
python3 "$R/texturas.py"
