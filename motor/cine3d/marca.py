# marca.py cine3d/<clave> entrada.mp4 salida.mp4 [opciones de x264…] : pone el logo del canal arriba a la izquierda (Robert, 29 dic 2026).
# El logo es el de la serie (fuente/logo_<tema>.svg). Va a 96 px de la orilla, la zona que ningún celular recorta, y a 355 px de arriba, justo
# debajo de los rótulos. Está desde el cuadro 0, se desvanece mientras un rótulo pasa por su lugar y se va cuando entra el logo del cierre.
import sys,json,glob,re,os,subprocess as sp
import numpy as np
from PIL import Image
D,ENT,SAL=sys.argv[1:4]; OPC=sys.argv[4:] or '-preset medium -crf 17 -maxrate 20M -bufsize 30M'.split()
Y=345; X=84; A=os.path.dirname(os.path.abspath(__file__))
tema=re.search(r'logo_(\w+)\.svg',(glob.glob(D+'/fuente/logo_*.svg') or ['logo_color.svg'])[0])[1]
M=np.array(Image.open(f'{A}/marcas/marca_{tema}.png').convert('RGBA')).astype(float); H,W=M.shape[:2]
fin=float(re.search(r'T_LOGO\s*=\s*([\d.]+)',open(D+'/src/linea.h').read())[1]); fps=48; n=json.load(open(D+'/shot.json'))['cuadros']
ss=lambda a,b,x:(lambda q:q*q*(3-2*q))(np.clip((x-a)/(b-a),0,1))
t=np.arange(n)/fps; al=1-ss(fin-.35,fin,t); choca=[]
for e in json.load(open(D+'/rot/lista.json')):
    k,x0,y0,a,b=e[:5]; f=f'{D}/rot/{k}.png'
    if a>=fin or not os.path.exists(f): continue
    im=np.array(Image.open(f).convert('RGBA'))[:,:,3]>40
    if not im.any(): continue
    ys=np.where(im.any(1))[0]; xs=np.where(im.any(0))[0]
    if x0+xs[0]<X+W and x0+xs[-1]>X and y0+ys[0]<Y+H-14 and y0+ys[-1]>Y+4: al=al*(1-ss(a-.3,a,t)*(1-ss(b,b+.3,t))); choca.append(k)
cmd=['ffmpeg','-y','-v','error','-i',ENT,'-thread_queue_size','512','-f','rawvideo','-pix_fmt','rgba','-s',f'{W}x{H}','-r',str(fps),'-i','-','-filter_complex',
  f'[0:v][1:v]overlay={X}:{Y}:eof_action=pass,format=yuv420p[v]','-map','[v]','-map','0:a','-c:v','libx264',*OPC,'-profile:v','high','-color_primaries','bt709',
  '-color_trc','bt709','-colorspace','bt709','-g','96','-c:a','copy','-movflags','+faststart',SAL]
p=sp.Popen(cmd,stdin=sp.PIPE)
for i in range(n): f=M.copy(); f[:,:,3]*=al[i]; p.stdin.write(f.astype(np.uint8).tobytes())
p.stdin.close(); assert p.wait()==0
print('marca',tema,'| se aparta con:',choca or 'nada','| visible',round(al.sum()/fps,1),'de',round(fin,1),'s')
