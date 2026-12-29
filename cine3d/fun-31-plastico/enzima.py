# Serina hidrolasa real de tamaño parecido (cutinasa de hongo, PDB 1CEX, ~22 kDa) → rejilla de distancias 64³ (fuente/enz.bin). Forma de referencia, no la de P. microspora.
import numpy as np, sys
A=[];S=None
for l in open(sys.argv[1]):
    if l.startswith('ATOM') and l[76:78].strip()!='H':
        p=[float(l[30:38]),float(l[38:46]),float(l[46:54])];A.append(p)
        if l[12:16].strip()=='OG' and int(l[22:26])==120:S=np.array(p)
A=np.array(A)/10;c=A.mean(0);d=S/10-c;d/=np.linalg.norm(d);A-=c  # nm; el sitio activo mira a -y
b=np.array([0,-1.,0]);v=np.cross(d,b);k=d@b;V=np.array([[0,-v[2],v[1]],[v[2],0,-v[0]],[-v[1],v[0],0]]);R=np.eye(3)+V+V@V/(1+k);A=A@R.T
n=64;g=np.linspace(-3,3,n);Z,Y,X=np.meshgrid(g,g,g,indexing='ij');P=np.stack([X,Y,Z],-1).reshape(-1,3);D=np.full(len(P),9.)
kk=14.;s=np.zeros(len(P))
for a in A: s+=np.exp(-kk*(np.linalg.norm(P-a,axis=1)-.19))
D=-np.log(s+1e-30)/kk
np.clip((D+1)/3*65535,0,65535).astype(np.uint16).tofile('fuente/enz.bin');print(len(A),A.min(0),A.max(0))
