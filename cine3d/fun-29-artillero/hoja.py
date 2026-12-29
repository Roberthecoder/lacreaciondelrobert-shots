"""Hoja de 36 muestras del motor. Sin publicación, red ni render del MP4.

Desde la raíz del repositorio:
    motor/cine3d/compila.sh cine3d/fun-29-artillero
    python3 cine3d/fun-29-artillero/hoja.py --full
Dependencias de la hoja: Python 3 y Pillow.
"""
import os
import json
import subprocess
from pathlib import Path
from argparse import ArgumentParser
from PIL import Image, ImageDraw, ImageFont, ImageStat

ROOT = Path(__file__).resolve().parent
os.chdir(ROOT)
os.environ['OMP_STACKSIZE'] = '1M'
if os.name == 'posix':
    import resource
    _, hard = resource.getrlimit(resource.RLIMIT_STACK)
    resource.setrlimit(resource.RLIMIT_STACK, (1024*1024, hard))
FILM = Path('tmp') / ('film.exe' if os.name == 'nt' else 'film')
if not FILM.is_file() or not Path('rot/lista.txt').is_file():
    raise SystemExit('Compila con motor/cine3d/compila.sh desde la raíz del repositorio.')
cfg = json.loads(Path('shot.json').read_text(encoding='utf-8'))
times = [.59,1.46,3.21,4.71,6.68,9.94,12.61,14.97,16.89,18.76,20.20,21.82,
         24.32,25.69,26.43,26.82,27.044,28.42,30.38,34.70,36.83,38.07,39.70,
         41.17,43.19,44.56,46.18,49.68,51.29,53.22,54.5,55.44,57.61,60.62,63.04,64.81]
full = [.59,1.46,3.21,4.71,7.6,16.7,21.6,26.34,27.18,34.65,38.1,43.5,49.8,57.33,64.75]

def cuadro(w,h,t):
    f = round(t*cfg['fps'])
    assert 0 <= f < cfg['cuadros']
    datos = subprocess.check_output([str(FILM),str(w),str(h),'2',str(cfg['fps']),
                                      str(f),str(f+1),'rot/lista.txt'])
    if len(datos)!=w*h*3:
        raise RuntimeError(f'RGB incompleto en {f}: {len(datos)} bytes')
    img = Image.frombytes('RGB',(w,h),datos)
    if min(ImageStat.Stat(img).stddev)<4:
        raise RuntimeError(f'Cuadro sin detalle en {f}')
    return f,img

ap = ArgumentParser()
ap.add_argument('--full',action='store_true',help='además, validar un cuadro a 1080 × 1920 por tramo')
args = ap.parse_args()
if args.full:
    for t in full:
        f,img=cuadro(1080,1920,t)
        print(f, img.size, flush=True)
w,h=200,352
lienzo=Image.new('RGB',(1278,2406),'#09191c')
d=ImageDraw.Draw(lienzo)
def fuente(tam):
    return ImageFont.truetype('../../motor/cine3d/tipografias/Archivo.ttf',tam)
d.text((14,14),'FUNGI MATI   /   29     EL HONGO ARTILLERO',font=fuente(26),fill='#fffaf0')
d.text((804,17),'CINE 3D     48 fps     66.75 s     36 CUADROS',font=fuente(20),fill='#84e3d0')
for i,t in enumerate(times):
    f,img=cuadro(w,h,t)
    x=14+(i%6)*210
    y=64+(i//6)*390
    lienzo.paste(img,(x,y))
    d.text((x+2,y+h+6),f'{i+1:02d}     {f/48:.2f} s',font=fuente(15),fill='#84e3d0')
    d.text((x+140,y+h+6),f'f{f}',font=fuente(15),fill='#fffaf0')
lienzo.save('hoja.jpg',quality=87,subsampling=2,optimize=True)
