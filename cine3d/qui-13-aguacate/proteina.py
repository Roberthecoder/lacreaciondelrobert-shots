# Moléculas reales → rot/ppo*.png (superficie molecular como distancia con signo) y src/moles13.h
# 2P3X: polifenol oxidasa de uva (Vitis vinifera). No hay estructura publicada de la de aguacate en el PDB; es la misma familia de enzima.
# 28E: (−)-epicatequina, un polifenol sobre el que trabaja la PPO del aguacate (George y Christoffersen 2016). z volteada: la imagen es un espejo del sistema matemático.
import numpy as np
from scipy.ndimage import distance_transform_edt as edt,gaussian_filter as gf
from PIL import Image
RV={'C':1.7,'N':1.55,'O':1.52,'S':1.8};N=96;F=np.array([1,1,-1.])
A=[];CU=[]
for l in open('fuente/pdb/2P3X.pdb'):
    if l[:4] not in('ATOM','HETA'):continue
    p=np.array([float(l[i:i+8]) for i in(30,38,46)])
    if l[76:78].strip()=='CU':CU.append(p)
    if l[:4]=='ATOM' and l[16] in' A' and l[76:78].strip() in RV:A.append((int(l[22:26]),l[12:16].strip(),l[17:20],p,l[76:78].strip()))
P=np.array([a[3] for a in A]);r=np.array([RV[a[4]] for a in A]);o=P.mean(0);cu=np.mean(CU,0);u=lambda v:v/np.linalg.norm(v)
D=map(u,np.random.default_rng(1).standard_normal((4000,3)))
best=min(((((P-cu)@d>1.5)&(np.linalg.norm((P-cu)-np.outer((P-cu)@d,d),axis=1)<4.2)).sum()-.8*float(d@u(cu-o)),tuple(d)) for d in D)
z=np.array(best[1]);print('átomos que estorban la entrada',best[0]);y=u(np.cross(z,CU[1]-CU[0]));x=np.cross(y,z);M=np.array([x,y,z]) # los dos cobres quedan en horizontal, la entrada mira a la cámara (−z del dibujo)
Q=((P-o)@M.T)*F;C=[((c-o)@M.T)*F for c in CU];off=(Q.max(0)+Q.min(0))/2;Q-=off;C=[c-off for c in C];L=2*np.abs(Q).max()+12;h=L/N
g=(np.arange(N)+.5)*h-L/2;Z,Y,X=np.meshgrid(g,g,g,indexing='ij');G=np.stack([X,Y,Z],-1);D=np.full((N,)*3,99.)
for q,rr in zip(Q,r):
    i0=np.maximum(0,((q-8+L/2)/h).astype(int));i1=np.minimum(N,((q+8+L/2)/h).astype(int)+2);s=tuple(slice(i0[k],i1[k]) for k in(2,1,0));D[s]=np.minimum(D[s],np.linalg.norm(G[s]-q,axis=-1)-rr-1.4)
f=-(edt(D<0)-edt(D>=0))*h;V=gf(f+1.4-.5*h*np.sign(f),.7);U=np.clip(32768+V*(32767/12.),0,65535).astype(np.uint16)
for k,w in(('ppo',U>>8),('ppo2',U&255)):Image.fromarray(w.astype(np.uint8).reshape(N*N,N)).save(f'rot/{k}.png')
H=['#pragma once\n// lo escribe proteina.py: coordenadas reales en Å (z volteada)\n','static const float LPPO=%.3ff;\n'%L]
for i,c in enumerate(C):H.append('static const f3 CU%d{%.2ff,%.2ff,%.2ff};\n'%((i,)+tuple(c)))
near=[i for i,a in enumerate(A) if a[2]=='HIS' and a[1] in('NE2','ND1') and min(np.linalg.norm(a[3]-c) for c in CU)<2.9];res=sorted({A[i][0] for i in near});print('histidinas pegadas al cobre',res,[round(min(np.linalg.norm(A[i][3]-c) for c in CU),2) for i in near])
at=[i for i,a in enumerate(A) if a[0] in res and a[2]=='HIS' and a[1] not in('N','C','O','CA')]
H.append('struct Hi{f3 p;int e;};static const Hi HIS[]={%s};static const int NHIS=%d;\n'%(','.join('{{%.2ff,%.2ff,%.2ff},%d}'%(*Q[i],1 if A[i][4]=='N' else 0) for i in at),len(at)))
b=[(i,j) for i in range(len(at)) for j in range(i) if np.linalg.norm(Q[at[i]]-Q[at[j]])<1.75]
H.append('static const int HIB[][2]={%s};static const int NHIB=%d;\n'%(','.join('{%d,%d}'%k for k in b),len(b)))
print('medidas Å',np.ptp(Q,axis=0).round(),'caja',L.round(1),'Cu',[c.round(1) for c in C],'separación',np.linalg.norm(CU[0]-CU[1]).round(2))
# epicatequina: los H de los dos O vecinos del anillo B (catecol) se marcan con tipo 3: son los que se van al volverse quinona
T=open('fuente/pdb/28E.sdf').read().split('\n');n,m=int(T[3][:3]),int(T[3][3:6]);X=np.array([[float(T[4+i][j:j+10]) for j in(0,10,20)] for i in range(n)]);e=[T[4+i][31:34].strip() for i in range(n)];B=[(int(l[:3])-1,int(l[3:6])-1) for l in T[4+n:4+n+m]]
nb={i:[b if a==i else a for a,b in B if i in(a,b)] for i in range(n)}
ph=[i for i in range(n) if e[i]=='O' and any(e[j]=='H' for j in nb[i])];car={i:[j for j in nb[i] if e[j]=='C'][0] for i in ph}
cat=[(i,j) for i in ph for j in ph if i<j and car[j] in nb[car[i]] and len(nb[car[i]])==3 and len(nb[car[j]])==3];print('catecol',cat);i,j=cat[0];hh=[k for q in(i,j) for k in nb[q] if e[k]=='H']
ce=X.mean(0);w=(X[i]+X[j])/2;ax=u(w-ce);_,_,vv=np.linalg.svd(X-ce);nz=vv[2];nz=u(nz-ax*(nz@ax));R=np.array([ax,np.cross(nz,ax),nz]);X=((X-ce)@R.T)*F
ty=[3 if k in hh else {'C':0,'H':1,'O':2}[e[k]] for k in range(n)];keep=list(range(n))
H.append('// +x apunta al par de oxígenos que se oxida\nstruct Am{f3 p;int e;};static const Am EPI[]={%s};static const int NEPI=%d;\n'%(','.join('{{%.3ff,%.3ff,%.3ff},%d}'%(*X[k],ty[k]) for k in keep),n))
H.append('static const int EPB[][2]={%s};static const int NEPB=%d;static const float REPI=%.2ff;\n'%(','.join('{%d,%d}'%k for k in B),len(B),np.linalg.norm(X,axis=1).max()+.8))
open('src/moles13.h','w').writelines(H)
