# Moléculas reales (Protein Data Bank) → rot/dpp*.png, rot/rec*.png (superficie molecular como distancia con signo) y src/moles.h (cadenas reales).
# 1NU6 DPP-4 humana (dímero) · 1R9N péptido asomado al sitio activo · 7LLL receptor de GLP-1 con exendina-4 · 6X18 con GLP-1 · 7KI0 con semaglutida
# 1JRJ exendina-4 completa (39) · 3I40 insulina humana. Todo se exporta con z volteada porque la imagen es un espejo del sistema matemático.
import numpy as np
from scipy.ndimage import distance_transform_edt as edt,gaussian_filter as gf
from PIL import Image
RV={'C':1.7,'N':1.55,'O':1.52,'S':1.8}
def lee(p):
    A=[]
    for l in open(f'fuente/pdb/{p}.pdb'): A.append((l[21],int(l[22:26]),l[12:16].strip(),l[17:20],np.array([float(l[i:i+8]) for i in(30,38,46)]),l[76:78].strip()))
    return A
def ca(A,c): return {a[1]:a[4] for a in A if a[0]==c and a[2]=='CA'}
def ajusta(P,Q): # lleva P sobre Q
    p,q=P.mean(0),Q.mean(0);U,_,V=np.linalg.svd((P-p).T@(Q-q));d=np.sign(np.linalg.det(V.T@U.T));R=V.T@np.diag([1,1,d])@U.T;return R,q-R@p
def sobre(D,E,ks=None):
    k=[i for i in(ks or D) if i in D and i in E];R,t=ajusta(np.array([D[i] for i in k]),np.array([E[i] for i in k]));e=np.sqrt(np.mean([np.sum((R@D[i]+t-E[i])**2) for i in k]));return R,t,e
def u(v): return v/np.linalg.norm(v)
def volumen(Q,r,L,n):
    N=96;h=L/N;g=(np.arange(N)+.5)*h-L/2;Z,Y,X=np.meshgrid(g,g,g,indexing='ij');G=np.stack([X,Y,Z],-1);D=np.full((N,)*3,99.)
    for q,rr in zip(Q,r):
        i0=np.maximum(0,((q-8+L/2)/h).astype(int));i1=np.minimum(N,((q+8+L/2)/h).astype(int)+2);s=tuple(slice(i0[k],i1[k]) for k in(2,1,0));D[s]=np.minimum(D[s],np.linalg.norm(G[s]-q,axis=-1)-rr-1.4)
    a=edt(D<0)*h;b=edt(D>=0)*h;f=-(a-b);F=gf(f+1.4-.5*h*np.sign(f),.8);U=np.clip(32768+F*(32767/12.),0,65535).astype(np.uint16)
    for k,x in((n,U>>8),(n+'2',U&255)): Image.fromarray(x.astype(np.uint8).reshape(N*N,N)).save(f'rot/{k}.png')
    print(n,'mide',np.ptp(Q,axis=0).round(0),'caja',L,'máx',np.abs(Q).max().round(1))
H=['#pragma once\n// lo escribe proteina.py: coordenadas reales en Å (z volteada)\n']
def arr(n,P): H.append('static const int N%s=%d;static const float %s[][3]={%s};\n'%(n,len(P),n,','.join('{%.2ff,%.2ff,%.2ff}'%tuple(q) for q in P)))
F=np.array([1,1,-1.])
# ---- DPP-4
A=lee('1NU6');B=lee('1R9N');cA=ca(A,'A');cB=ca(A,'B');R,t,e=sobre(ca(B,'B'),cA);pep={k:R@v+t for k,v in ca(B,'F').items()};P=np.array([a[4] for a in A if a[0]=='A']);r=np.array([RV[a[5]] for a in A if a[0]=='A'])
print('1R9N→1NU6 rmsd',round(e,2),'NPY',sorted(pep));og=[a[4] for a in A if a[0]=='A' and a[1]==630 and a[2]=='OG'][0];pk=[pep[k] for k in sorted(pep)];print('Ser630 a cada CA',[round(np.linalg.norm(q-og),1) for q in pk])
o=(P.max(0)+P.min(0))/2;s=og
# salida: dirección más libre desde el sitio (la abertura lateral), cerca de la que lleva el péptido real
best=None;rng=np.random.default_rng(1)
for v in rng.standard_normal((4000,3)):
    d=u(v);q=P-pk[1];sx=q@d;lat=np.linalg.norm(q-np.outer(sx,d),axis=1);c=((sx>0)&(lat<6.0)).sum()-6*(d@u(pk[-1]-pk[0]))
    if best is None or c<best[0]:best=(c,d)
x=best[1];print('salida: átomos estorbando',round(best[0],1),'ángulo con el péptido',round(np.degrees(np.arccos(x@u(pk[-1]-pk[0])))))
oB=np.mean(list(cB.values()),0);w=oB-np.mean(list(cA.values()),0);y=u(w-x*(w@x));z=np.cross(x,y);M=np.array([x,y,z]);tr=lambda q:((np.atleast_2d(q)-o)@M.T)*F
Q=tr(P);c0=(Q.max(0)+Q.min(0))/2;tr2=lambda q:tr(q)-c0;Q=tr2(P);volumen(Q,r,116.,'dpp')
Ra,ta,ea=sobre(cA,cB);a0=tr2(np.array(list(cA.values())));b0=tr2(np.array([Ra@v+ta for v in cA.values()]));Rl,tl=ajusta(a0,b0);print('dímero rmsd',round(ea,2),'det',np.linalg.det(Rl).round(2))
H.append('static const float DM[9]={%s},DT[3]={%s};\n'%(','.join('%.5ff'%v for v in Rl.flatten()),','.join('%.2ff'%v for v in tl)))
arr('PEPD',tr2(np.array(pk)));arr('SER',tr2(og))
# ---- receptor
A=lee('7LLL');rc=ca(A,'R');P=np.array([a[4] for a in A if a[0]=='R']);r=np.array([RV[a[5]] for a in A if a[0]=='R']);n=np.array([a[1] for a in A if a[0]=='R'])
tm=np.array([v for k,v in rc.items() if 140<=k<=405]);o=tm.mean(0);_,_,V=np.linalg.svd(tm-o);y=V[0];ecd=np.mean([v for k,v in rc.items() if k<130],0)
if y@(ecd-o)<0:y=-y
ex=ca(A,'P');pe=np.array([ex[k] for k in sorted(ex)]);w=ecd-o;x=u(w-y*(w@y));z=np.cross(x,y);M=np.array([x,y,z]);tr=lambda q:((np.atleast_2d(q)-o)@M.T)*F;Q=tr(P);c0=(Q.max(0)+Q.min(0))/2;tr2=lambda q:tr(q)-c0;Q=tr2(P);volumen(Q,r,124.,'rec')
print('membrana y=',(-c0[1]).round(1),'TM y',np.percentile(tr2(tm)[:,1],[2,98]).round(1));H.append('static const float YMEM=%.2ff;\n'%(-c0[1]))
arr('EXR',tr2(pe))
for p,nm in(('6X18','GLR'),('7KI0','SER7')):
    D=lee(p);R,t,e=sobre(ca(D,'R'),rc,[k for k in rc if 140<=k<=405]);c=ca(D,'P');print(p,'rmsd',round(e,2));arr(nm,tr2(np.array([R@c[k]+t for k in sorted(c)])))
# ---- péptidos sueltos: eje a lo largo de y, inicio (N) arriba
def eje(P,ref):
    o=P[ref].mean(0);_,_,V=np.linalg.svd(P[ref]-o);y=V[0]
    if y@(P[0]-P[-1])<0:y=-y
    x=u(np.cross(y,[.3,.2,.9]));z=np.cross(x,y);M=np.array([x,y,z]);return lambda q:((np.atleast_2d(q)-o)@M.T)*F
D=lee('1JRJ');c=ca(D,'A');P=np.array([c[k] for k in sorted(c)]);g=eje(P,slice(8,28));arr('EX',g(P))
D=lee('6X18');c=ca(D,'P');P=np.array([c[k] for k in sorted(c)]);g=eje(P,slice(6,28));arr('GL',g(P))
D=lee('7KI0');c=ca(D,'P');P=np.array([c[k] for k in sorted(c)]);g=eje(P,slice(6,28));arr('SM',g(P));wf=np.array([a[4] for a in D if a[3]=='WF1']);arr('WF',g(wf))
D=lee('3I40')
for ch,nm in(('A','INA'),('B','INB')): c=ca(D,ch);o=np.mean([a[4] for a in D],0);arr(nm,(np.array([c[k] for k in sorted(c)])-o)*F)
# ---- los tres primeros aminoácidos átomo por átomo (GLP-1: His-Ala-Glu · exendina-4: His-Gly-Glu)
for p,ch,k0,nm in(('6X18','P',7,'GA'),('7LLL','P',1,'EA')):
    D=[a for a in lee(p) if a[0]==ch and k0<=a[1]<=k0+2];C=[a[4] for a in D if a[1]==k0+1 and a[2]=='CA'][0];c=ca(D,ch);xx=u(c[k0+2]-c[k0]);N_=[a[4] for a in D if a[1]==k0+1 and a[2]=='N'][0];O_=[a[4] for a in D if a[1]==k0+1 and a[2]=='C'][0]
    n_=u(np.cross(N_-C,O_-C));m=-u(u(N_-C)+u(O_-C));cb=m+n_*.0 # hacia afuera de la cadena: ahí cuelga (o falta) el CH3
    cb=u(m*.58+n_*.81) # posición tetraédrica L
    real=[a[4] for a in D if a[1]==k0+1 and a[2]=='CB']
    if real: print(nm,'CB real contra ideal',round(float(np.degrees(np.arccos(u(real[0]-C)@cb)))))
    yy=u(cb-xx*(cb@xx));zz=np.cross(xx,yy);M=np.array([xx,yy,zz]);Q=((np.array([a[4] for a in D])-C)@M.T)*F
    el=[{'C':0,'N':1,'O':2,'S':3}[a[5]] for a in D];rs=[a[1]-k0 for a in D];bo=[(i,j) for i in range(len(D)) for j in range(i) if np.linalg.norm(Q[i]-Q[j])<1.75]
    arr(nm,Q);H.append('static const int %sE[]={%s},%sR[]={%s},%sNB=%d,%sB[][2]={%s};\n'%(nm,','.join(map(str,el)),nm,','.join(map(str,rs)),nm,len(bo),nm,','.join('{%d,%d}'%b for b in bo)));print(nm,len(D),[(a[3],a[2]) for a in D if a[1]==k0+1])
H.append('static const int GACB=%d;\n'%[i for i,a in enumerate([a for a in lee('6X18') if a[0]=='P' and 7<=a[1]<=9]) if a[1]==8 and a[2]=='CB'][0])
open('src/moles.h','w').writelines(H)
