# Casos de «intoxicación por picadura de alacrán» 2025 por estado (Boletín Epidemiológico, sem. 53, cuadro 13.9) → rot/edo_h.png (altura), rot/edo_b.png (distancia a la orilla)
import json,numpy as np
from PIL import Image,ImageDraw
from scipy.ndimage import distance_transform_edt as edt,gaussian_filter as gf
W,H=1560,1040;E=json.load(open('fuente/estados.json'));C=json.load(open('fuente/casos_2025.json'));K=list(E)
xy=lambda q:((q[0]+118.5)/32.5*W,(1-(q[1]-13.5)/20)*H)
I=Image.new('L',(W,H),0);d=ImageDraw.Draw(I)
for i,k in enumerate(K):
    for p in E[k]: d.polygon([xy(q) for q in p],fill=i+1)
I=np.array(I);land=I>0
# huecos de una orilla mal pegada: el estado más cercano, solo a 3 pixeles
D,(iy,ix)=edt(~land,return_indices=True);I=np.where(D<2.5,I[iy,ix],I)
b=np.zeros_like(I,bool);b[:,1:]|=I[:,1:]!=I[:,:-1];b[1:]|=I[1:]!=I[:-1];b[:,:-1]|=I[:,1:]!=I[:,:-1];b[:-1]|=I[1:]!=I[:-1]
h=np.array([0]+[C[k]/60000 for k in K])[I]
Image.fromarray((h*255+.5).astype(np.uint8)).save('rot/edo_h.png');Image.fromarray(np.clip(edt(~b)*4,0,255).astype(np.uint8)).save('rot/edo_b.png')
Image.fromarray(np.where(I==K.index('Jalisco')+1,255,np.where(I>0,110,0)).astype(np.uint8)).save('rot/edo_j.png')
s=gf(h,4.)*255;Image.fromarray(s.astype(np.uint8)).save('rot/edo_s.png');Image.fromarray(((s%1)*255).astype(np.uint8)).save('rot/edo_t.png')
ys,xs=np.where(I==K.index('Jalisco')+1);print('Jalisco centro',((xs.mean()+.5)/W-.5)*10,(.5-ys.mean()/H)*6.667)
