# Moléculas reales (Protein Data Bank) → rot/*.png (superficie molecular como distancia con signo) y src/moles.h
# 1IGT anticuerpo IgG completo (ratón; misma forma de Y que el de caballo) · 2YBR toxina Cn2 de Centruroides noxius pegada a un anticuerpo · 4PEP pepsina de cerdo
# La toxina se coloca en las puntas de 1IGT encimando los dominios variables de 2YBR. z volteada porque la imagen es un espejo del sistema matemático.
import numpy as np
from scipy.ndimage import distance_transform_edt as edt,gaussian_filter as gf
from scipy.spatial import cKDTree
from PIL import Image
RV={'C':1.7,'N':1.55,'O':1.52,'S':1.8};N=96
def lee(p):
    A=[]
    for l in open(f'fuente/pdb/{p}.pdb'):
        if l[76:78].strip()=='H': continue
        A.append((l[21],l[22:27].strip(),l[12:16].strip(),l[17:20],np.array([float(l[i:i+8]) for i in(30,38,46)]),l[76:78].strip()))
    return A
def ajusta(P,Q):
    p,q=P.mean(0),Q.mean(0);U,_,V=np.linalg.svd((P-p).T@(Q-q));d=np.sign(np.linalg.det(V.T@U.T));R=V.T@np.diag([1,1,d])@U.T;return R,q-R@p
def cad(A,c): return [(a[3],a[4]) for a in A if a[0]==c and a[2]=='CA']
def par(a,b): # alineación global sencilla por aminoácido
    n,m=len(a),len(b);S=np.zeros((n+1,m+1));S[:,0]=-2*np.arange(n+1);S[0]=-2*np.arange(m+1)
    for i in range(n):
        for j in range(m): S[i+1,j+1]=max(S[i,j]+(4 if a[i][0]==b[j][0] else -1),S[i,j+1]-2,S[i+1,j]-2)
    o=[];i,j=n,m
    while i and j:
        if S[i,j]==S[i-1,j-1]+(4 if a[i-1][0]==b[j-1][0] else -1): o.append((i-1,j-1));i-=1;j-=1
        elif S[i,j]==S[i-1,j]-2: i-=1
        else: j-=1
    return [(a[i][1],b[j][1]) for i,j in o]
def u(v): return v/np.linalg.norm(v)
def volumen(Q,r,L,n,et=None):
    h=L/N;g=(np.arange(N)+.5)*h-L/2;Z,Y,X=np.meshgrid(g,g,g,indexing='ij');G=np.stack([X,Y,Z],-1);D=np.full((N,)*3,99.)
    for q,rr in zip(Q,r):
        i0=np.maximum(0,((q-8+L/2)/h).astype(int));i1=np.minimum(N,((q+8+L/2)/h).astype(int)+2);s=tuple(slice(i0[k],i1[k]) for k in(2,1,0));D[s]=np.minimum(D[s],np.linalg.norm(G[s]-q,axis=-1)-rr-1.4)
    f=-(edt(D<0)-edt(D>=0))*h;F=gf(f+1.4-.5*h*np.sign(f),.7);U=np.clip(32768+F*(32767/12.),0,65535).astype(np.uint16)
    for k,x in((n,U>>8),(n+'2',U&255)): Image.fromarray(x.astype(np.uint8).reshape(N*N,N)).save(f'rot/{k}.png')
    if et is not None: Image.fromarray((gf(et[cKDTree(Q).query(G.reshape(-1,3))[1]].reshape((N,)*3).astype(float),.8)*255).astype(np.uint8).reshape(N*N,N)).save(f'rot/{n}c.png')
    print(n,'mide',np.ptp(Q,axis=0).round(0),'caja',L,'máx',np.abs(Q).max().round(1))
H=['#pragma once\n// lo escribe proteina.py: coordenadas reales en Å (z volteada)\n']
def v3(n,q): H.append('static const f3 %s{%.2ff,%.2ff,%.2ff};\n'%((n,)+tuple(q)))
F=np.array([1,1,-1.]);A=lee('1IGT');T=lee('2YBR')
num=lambda s:int(''.join(c for c in s if c.isdigit()))
fc=np.array([a[0] in'BD' and num(a[1])>248 for a in A]);P=np.array([a[4] for a in A]);r=np.array([RV[a[5]] for a in A]);lig=np.array([a[0] in'AC' for a in A]).astype(np.uint8);c1=np.array([a[0] in'AB' for a in A])
b=np.array([a[0] in'BD' and 235<=num(a[1])<=248 for a in A]);o=P[b].mean(0);m1=P[~fc&c1&~b].mean(0);m2=P[~fc&~c1&~b].mean(0);cf=P[fc].mean(0)
y=u((m1+m2)/2-cf);x=u(m2-m1);x=u(x-y*(x@y));z=np.cross(x,y);M=np.array([x,y,z]);tr=lambda q:((np.atleast_2d(q)-o)@M.T)*F;Q=tr(P)
# la bisagra es flexible: se suben los dos brazos 25 grados, cada uno alrededor de su bisagra, para que la Y se lea como en los esquemas
rn=np.array([num(a[1]) for a in A]);hea=np.array([a[0] in'BD' for a in A]);GI=25.
def sube(q,k,f=1.):
    a=np.radians(-GI if k==0 else GI)*np.asarray(f,float);c,s=np.cos(a),np.sin(a);d=np.atleast_2d(q)-PV[k];return np.stack([d[:,0]*c-d[:,1]*s,d[:,0]*s+d[:,1]*c,d[:,2]],1)+PV[k]
PV=[tr(np.mean([a[4] for a in A if a[0]==h and num(a[1]) in(230,231,232,235)],0))[0] for h in'BD']
for k in(0,1):
    m=~fc&(c1 if k==0 else ~c1);w=np.where(hea[m],np.clip((234-rn[m])/12.,0,1),1.);Q[m]=sube(Q[m],k,w)
print('Fab1',tr(m1).round(),'Fab2',tr(m2).round(),'Fc',tr(cf).round())
cF=(Q[~fc].max(0)+Q[~fc].min(0))/2;cC=(Q[fc].max(0)+Q[fc].min(0))/2;v3('CFAB',cF);v3('CFC',cC)
LF=2*np.abs(Q[~fc]-cF).max()+12;LC=2*np.abs(Q[fc]-cC).max()+12;volumen(Q[~fc]-cF,r[~fc],LF,'fab',lig[~fc]);volumen(Q[fc]-cC,r[fc],LC,'fc')
H.append('static const float LFAB=%.3ff,LFC=%.3ff;\n'%(LF,LC))
# toxina: caja propia centrada en ella; pose = rotación y lugar en cada brazo
t0=np.array([a[4] for a in T if a[0]=='C']);rt=np.array([RV[a[5]] for a in T if a[0]=='C']);ot=t0.mean(0);Lt=2*np.abs(t0-ot).max()+12;volumen((t0-ot)*F,rt,Lt,'tox');H.append('static const float LTOX=%.3ff;\n'%Lt)
S=np.diag(F)
for n,(h,l) in enumerate((('B','A'),('D','C'))):
    pr=par(cad(T,'A'),cad(A,h)[:125])+par(cad(T,'B'),cad(A,l)[:112]);p=np.array([q[0] for q in pr]);q=np.array([q[1] for q in pr]);R,t=ajusta(p,q);e=np.linalg.norm((R@p.T).T+t-q,axis=1);k=e<3;R,t=ajusta(p[k],q[k]);e=np.sqrt(np.mean(np.sum(((R@p[k].T).T+t-q[k])**2,1)))
    W=(R@t0.T).T+t;d=cKDTree(P).query(W)[0];print('brazo',n+1,'pares',k.sum(),'rmsd',e.round(2),'átomos encimados',(d<2.2).sum(),'contactos <4.5',(d<4.5).sum())
    # local del dibujo: q' = S M (R (S^-1 v)+R ot+t - o)
    B=S@M@R@S;an=np.radians(-GI if n==0 else GI);Rz=np.array([[np.cos(an),-np.sin(an),0],[np.sin(an),np.cos(an),0],[0,0,1]]);B=Rz@B;v3('TX%d'%n,sube(tr(R@ot+t),n)[0]);H.append('static const float TR%d[9]={%s};\n'%(n,','.join('%.5ff'%v for v in B.flatten())))
# pepsina: hendidura (Asp32 y Asp215) viendo hacia -x
D=lee('4PEP');P=np.array([a[4] for a in D]);r=np.array([RV[a[5]] for a in D]);asp=np.mean([a[4] for a in D if a[1] in('32','215') and a[2] in('OD1','OD2')],0);o=P.mean(0)
best=min((( ((P-asp)@d>0)&(np.linalg.norm((P-asp)-np.outer((P-asp)@d,d),axis=1)<5)).sum(),tuple(d)) for d in map(u,np.random.default_rng(1).standard_normal((3000,3))));x=-np.array(best[1]);print('salida de la hendidura: átomos',best[0])
_,_,V=np.linalg.svd(P-o);y=V[0];y=u(y-x*(x@y));M=np.array([x,y,np.cross(x,y)]);Q=((P-o)@M.T)*F;L=2*np.abs(Q).max()+12;volumen(Q,r,L,'pep');v3('ASP',((asp-o)@M.T)*F);H.append('static const float LPEP=%.3ff;\n'%L)
open('src/moles.h','w').writelines(H)
