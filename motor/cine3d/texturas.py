# Prepara rot/*.raw desde los PNG guardados (rótulos RGBA y texturas en gris). Se corre dentro de cine3d/<clave>.
import json,subprocess
def ff(*a): subprocess.run(['ffmpeg','-nostdin','-y','-loglevel','error',*a],check=True)
c=json.load(open('shot.json'));o=[]
for k,x,y,t0,t1,fi,fo,m in json.load(open('rot/lista.json')):
    w,h=map(int,subprocess.check_output(['ffprobe','-v','error','-show_entries','stream=width,height','-of','csv=p=0',f'rot/{k}.png'],text=True).strip().split(',')[:2])
    ff('-i',f'rot/{k}.png','-f','rawvideo','-pix_fmt','rgba',f'rot/{k}.raw'); o.append(f"rot/{k}.raw {w} {h} {x} {y} {t0} {t1} {fi} {fo} {m}")
open('rot/lista.txt','w').write('\n'.join(o)+'\n')
for k in c.get('texturas',[]): ff('-i',f'rot/{k}.png','-f','rawvideo','-pix_fmt','gray',f'rot/{k}.raw')
print(len(o),'rótulos',len(c.get('texturas',[])),'texturas')
