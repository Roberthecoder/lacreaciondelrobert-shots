# Bromelina real de tallo de piña (PDB 6YCF, cadena A) → rot/quimo.png: superficie molecular (sonda de agua 1.4 Å) como distancia con signo, 96 cortes de 96×96.
# Ejes: x = de un lóbulo al otro · y = a lo largo de la hendidura · z = hacia la abertura de la hendidura (mano derecha; la escena voltea z para no salir en espejo).
import numpy as np,json
from scipy.ndimage import distance_transform_edt as edt,gaussian_filter as gf
R={'C':1.7,'N':1.55,'O':1.52,'S':1.8}; A=[]
for l in open('fuente/6YCF.pdb'):
    if l.startswith('ATOM') and l[21]=='A' and l[16] in ' A' and l[76:78].strip() in R: A.append((int(l[22:26]),l[12:16].strip(),l[17:20],*[float(l[i:i+8]) for i in (30,38,46)],R[l[76:78].strip()]))
n=np.array([a[0] for a in A]);P=np.array([a[3:6] for a in A]);r=np.array([a[6] for a in A]);o=P.mean(0)
cat=P[[i for i,a in enumerate(A) if (a[0],a[1]) in((26,'SG'),(158,'ND1'))]].mean(0)
x=P[(n>111)&(n<206)].mean(0)-P[(n>12)&(n<110)].mean(0);x/=np.linalg.norm(x);z=cat-o
# la abertura: dirección (perpendicular a x) por la que sale más libre desde los ácidos catalíticos
v=np.cross(x,[0,0,1.]);v/=np.linalg.norm(v);w=np.cross(x,v);best=None
for a in np.linspace(0,2*np.pi,180,endpoint=False):
    d=np.cos(a)*v+np.sin(a)*w;q=P-cat;s=q@d;lat=np.linalg.norm(q-np.outer(s,d),axis=1);c=((s>2)&(lat<5)).sum()+.02*((s>0)&(lat<12)).sum()
    if best is None or c<best[0]:best=(c,d,a)
z=best[1];y=np.cross(z,x);M=np.array([x,y,z]);Q=(P-o)@M.T;C=(cat-o)@M.T
print('átomos',len(A),'residuos',n.min(),n.max(),'medidas Å',np.ptp(Q,axis=0).round(1),'catalítico',C.round(1),'libre',best[0],'det',np.linalg.det(M).round(3))
N=96;L=76.;h=L/N;g=(np.arange(N)+.5)*h-L/2;off=(Q.max(0)+Q.min(0))/2;Q-=off;C-=off;Z,Y,X=np.meshgrid(g,g,g,indexing='ij');G=np.stack([X,Y,Z],-1)
D=np.full((N,)*3,99.)
for q,rr in zip(Q,r):
    i0=np.maximum(0,((q-8+L/2)/h).astype(int));i1=np.minimum(N,((q+8+L/2)/h).astype(int)+2);s=tuple(slice(i0[k],i1[k]) for k in(2,1,0));D[s]=np.minimum(D[s],np.linalg.norm(G[s]-q,axis=-1)-rr-1.4)
a=edt(D<0)*h;b=edt(D>=0)*h;F=-(a-b)+1.4-.5*h*np.sign(-(a-b));F=gf(F,.95)
U=np.clip(32768+F*(32767/12.),0,65535).astype(np.uint16);from PIL import Image
for k,a in(('quimo',U>>8),('quimo2',U&255)): Image.fromarray(a.astype(np.uint8).reshape(N*N,N)).save(f'rot/{k.replace("quimo","brome")}.png')
ca=[Q[i] for i,a in enumerate(A) if a[1]=='CA'];open('src/ca.h','w').write('#pragma once\nstatic const float CATX=%.2ff,CATY=%.2ff,CATZ=%.2ff;\nstatic const int NCA=%d;static const float CA[][3]={%s};\n'%(C[0],C[1],-C[2],len(ca),','.join('{%.1ff,%.1ff,%.1ff}'%(q[0],q[1],-q[2]) for q in ca)));print('sitio',C.round(2),'vol Å3',(F<0).sum()*h**3)
