# Moléculas reales (Protein Data Bank) → fuente/*.bin y src/moles.h. z volteada porque la imagen es un espejo del sistema matemático.
# 3KTQ: Taq (fragmento grande) copiando ADN · 1TAQ: Taq completa · 2KFN: fragmento de Klenow de la polimerasa I de E. coli (la enzima de los primeros PCR)
import numpy as np
from scipy.ndimage import distance_transform_edt as edt,gaussian_filter as gf
from scipy.spatial import cKDTree
RV={'C':1.7,'N':1.55,'O':1.52,'S':1.8,'P':1.8,'MG':1.2,'SE':1.9};N=96;F=np.array([1,1,-1.])
def lee(p):
    A=[]
    for l in open(f'fuente/pdb/{p}.pdb'):
        if l[:4]!='ATOM' or l[76:78].strip()=='H' or l[16] not in ' A': continue
        A.append((l[21],int(l[22:26]),l[12:16].strip(),l[17:20].strip(),np.array([float(l[i:i+8]) for i in(30,38,46)]),l[76:78].strip()))
    return A
u=lambda v:v/np.linalg.norm(v)
def volumen(Q,r,L,n,sg=.9):
    M=2*N;h=L/M;g=(np.arange(M)+.5)*h-L/2;D=np.full((M,)*3,99.,np.float32) # al doble de detalle y luego se promedia: sin escalones
    for q,rr in zip(Q,r):
        i0=np.maximum(0,((q-5+L/2)/h).astype(int));i1=np.minimum(M,((q+5+L/2)/h).astype(int)+2);X,Y,Z=(g[i0[k]:i1[k]]-q[k] for k in range(3));s=tuple(slice(i0[k],i1[k]) for k in(2,1,0));D[s]=np.minimum(D[s],np.sqrt(Z[:,None,None]**2+Y[None,:,None]**2+X[None,None,:]**2)-rr-1.4)
    f=-(edt(D<0)-edt(D>=0))*h;S=gf((f+1.4-.5*h*np.sign(f)).astype(np.float32),sg*2).reshape(N,2,N,2,N,2).mean((1,3,5));np.clip(32768+S*(32767/12.),0,65535).astype('<u2').tofile(f'fuente/{n}.bin');print(n,'mide',np.ptp(Q,axis=0).round(0),'caja',round(L,1))
H=['#pragma once\n// lo escribe proteina.py: coordenadas reales en Å (z volteada)\n']
def v3(n,q): H.append('static const f3 %s{%.2ff,%.2ff,%.2ff};\n'%((n,)+tuple(q)))
# ---- Taq con ADN: eje del ADN = y, hacia donde crece la hebra nueva = +y, origen = punta 3' de la hebra nueva sobre el eje
A=lee('3KTQ');c1=lambda c:{a[1]:a[4] for a in A if a[0]==c and a[2]=="C1'" or a[0]==c and a[2]=='C1*'};B1,C1=c1('B'),c1('C');print('primer',min(B1),max(B1),'molde',min(C1),max(C1))
pr=[];
for i,b in B1.items():
    j=min(C1,key=lambda j:abs(np.linalg.norm(C1[j]-b)-10.6)+.0);cand=[(abs(np.linalg.norm(C1[j]-b)-10.6),j) for j in C1];cand.sort();pr.append((i,cand[:3]))
s=np.median([i+j for i,c in pr for d,j in c if d<.8]);s=int(max(set([i+j for i,c in pr for d,j in c if d<.8]),key=[i+j for i,c in pr for d,j in c if d<.8].count));bp=[(i,s-i) for i in sorted(B1) if s-i in C1];print('suma',s,'pares',len(bp))
m=np.array([(B1[i]+C1[j])/2 for i,j in bp]);
from scipy.optimize import minimize
k3=max(B1);P5=np.array([B1[i] for i,j in bp]+[C1[j] for i,j in bp]);last=B1[k3]
_,_,V=np.linalg.svd(m-m.mean(0));y0=u(V[0]*np.sign(V[0]@(m[-1]-m[0])))
def base(y): x=u(np.cross(y,[.3,.5,.8]));return x,np.cross(y,x)
def costo(p):
    y=u(y0+p[0]*base(y0)[0]+p[1]*base(y0)[1]);x,z=base(y0);o=m.mean(0)+p[2]*x+p[3]*z;w=P5-o;r=np.linalg.norm(w-np.outer(w@y,y),axis=1);return np.var(r)
q=minimize(costo,[0,0,0,0],method='Nelder-Mead',options=dict(maxiter=4000)).x;y=u(y0+q[0]*base(y0)[0]+q[1]*base(y0)[1]);x,z=base(y0);o=m.mean(0)+q[2]*x+q[3]*z;o=o+y*((last-o)@y);print('radio C1 al eje, desviación',costo(q)**.5)
pa=np.array([a[4] for a in A if a[0]=='A']);ra=np.array([RV[a[5]] for a in A if a[0]=='A']);x,z=base(y);z=np.cross(x,y);dn=np.array([a[4] for a in A if a[0] in'BC'])
best=None
for g in range(0,360,5):
    a=np.radians(g);X=x*np.cos(a)+z*np.sin(a);Zr=np.cross(X,y);loc=lambda p:np.stack([(p-o)@X,(p-o)@y,(p-o)@Zr],1);p,d=loc(pa),loc(dn);sel=np.abs(d[:,1]+12)<26;t=cKDTree(p[:,:2]);n=0
    for e in d[sel]:
        for i in t.query_ball_point(e[:2],2.5): n+=p[i,2]>e[2]
    if best is None or n<best[0]: best=(n,g)
a=np.radians(best[1]);X=x*np.cos(a)+z*np.sin(a);M=np.array([X,y,np.cross(X,y)]);T=lambda p:((np.atleast_2d(p)-o)@M.T)*F;print('átomos delante del ADN',best,'mano derecha',np.linalg.det(M).round(3))
Q=T(pa);c=(Q.max(0)+Q.min(0))/2;L=2*np.abs(Q-c).max()+12;volumen(Q-c,ra,L,'taqadn');v3('CTAQ',c);H.append('static const float LTAQ=%.3ff;\n'%L)
bl=T(np.array([B1[i] for i,j in bp]));cl=T(np.array([C1[j] for i,j in bp]));an=lambda v:np.degrees(np.arctan2(v[:,0],-v[:,2]));print('ángulo hebra nueva',an(bl).round(),'y',bl[:,1].round(1));print('ángulo molde',an(cl).round(),'y',cl[:,1].round(1))
pb=T([a[4] for a in A if a[0]=='B' and a[2]=='P']);print('P nueva: ángulo',an(pb).round(),'radio',np.hypot(pb[:,0],pb[:,2]).round(1),'y',pb[:,1].round(1));pc=T([a[4] for a in A if a[0]=='C' and a[2]=='P']);print('P molde: ángulo',an(pc).round(),'radio',np.hypot(pc[:,0],pc[:,2]).round(1),'y',pc[:,1].round(1))
# ---- Taq completa
A=lee('1TAQ');P=np.array([a[4] for a in A]);r=np.array([RV[a[5]] for a in A]);o=P.mean(0);_,_,V=np.linalg.svd(P-o);M=np.array([V[1],V[0],np.cross(V[1],V[0])]);Q=((P-o)@M.T)*F;c=(Q.max(0)+Q.min(0))/2;Q=Q-c;L=2*np.abs(Q).max()+12;volumen(Q,r,L,'taq',1.15);H.append('static const float LTQ=%.3ff;\n'%L)
# ---- Klenow: cadena de carbonos alfa que se desdobla con el calor (dinámica sencilla de cuentas unidas)
A=[a for a in lee('2KFN') if a[0]=='A'];C=np.array([a[4] for a in A if a[2]=='CA']);o=C.mean(0);_,_,V=np.linalg.svd(C-o);M=np.array([V[1],V[0],np.cross(V[1],V[0])]);C=((C-o)@M.T)*F;n=len(C);rng=np.random.default_rng(3);b0=np.linalg.norm(np.diff(C,axis=0),axis=1);b0=np.where(b0>4.2,3.8,b0)
pa=np.array([(i,j) for i,j in cKDTree(C).query_pairs(8.) if abs(i-j)>2]);d0=np.linalg.norm(C[pa[:,0]]-C[pa[:,1]],axis=1)
des=rng.random(8)*.0;sem=C[rng.integers(0,n,7)];lib=np.min([np.linalg.norm(C-s,axis=1) for s in sem],0);lib=lib/lib.max();tl=.55*np.maximum(lib[pa[:,0]],lib[pa[:,1]])+.12*rng.random(len(pa)) # cada contacto se suelta a su hora, por zonas
X=C.copy();fr=[C.copy()];K=40;S=300;vel=np.zeros_like(X)
for k in range(K):
    for st in range(S):
        tt=(k+st/S)/K;f=np.zeros_like(X);d=np.diff(X,axis=0);l=np.linalg.norm(d,axis=1)+1e-6;g=(d/l[:,None])*((l-b0)*1.2)[:,None];f[:-1]+=g;f[1:]-=g
        viva=tl>tt*1.25;p=pa[viva];e=X[p[:,1]]-X[p[:,0]];l=np.linalg.norm(e,axis=1)+1e-6;g=(e/l[:,None])*(np.clip(l-d0[viva],-3,3)*.12)[:,None];np.add.at(f,p[:,0],g);np.add.at(f,p[:,1],-g)
        if st%10==0: q=np.array(list(cKDTree(X).query_pairs(6.2)));q=q[np.abs(q[:,0]-q[:,1])>1]
        e=X[q[:,1]]-X[q[:,0]];l=np.linalg.norm(e,axis=1)+1e-6;g=(e/l[:,None])*(np.minimum(l-6.0,0)*.35)[:,None];np.add.at(f,q[:,0],g);np.add.at(f,q[:,1],-g)
        # segundos vecinos: rigidez
        e=X[2:]-X[:-2];l=np.linalg.norm(e,axis=1)+1e-6;g=(e/l[:,None])*(np.minimum(l-5.6,0)*.5)[:,None];f[:-2]+=g;f[2:]-=g
        rgi=np.sqrt((X**2).sum(1).mean());f-=X*.004*max(0,rgi/40-1)*8;f+=X*.0030*(rgi<38)*(tt>.12);ru=np.zeros_like(X)
        if tt>.02: ru=gf(rng.standard_normal(X.shape),(2,0))*1.5*min(1,tt*3)
        vel=.80*vel+.20*f+.16*ru;X=X+np.clip(vel*.6,-1,1)
    fr.append(X.copy())
fr=np.array(fr);print('Klenow',n,'giro inicial/final',np.sqrt((fr[0]**2).sum(1).mean()).round(1),np.sqrt((fr[-1]**2).sum(1).mean()).round(1),'máx',np.abs(fr).max().round(),'enlace máx',np.linalg.norm(np.diff(fr[-1],axis=0),axis=1).max().round(1))
fr.astype('<f4').tofile('fuente/klenow.bin');H.append('static const int NKL=%d,KKL=%d;\n'%(n,len(fr)))
open('src/moles.h','w').writelines(H)
