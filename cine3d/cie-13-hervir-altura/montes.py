# Relieve real (teselas de elevación «terrarium», Mapzen/AWS Open Data: SRTM y otras) → texturas de los montes.
# Everest desde Gokyo Ri, vista desde la cima, Pico de Orizaba con la costa de Veracruz, y volcanes desde el centro de la Ciudad de México.
import subprocess,numpy as np,io,math
from PIL import Image,ImageDraw,ImageFilter
from concurrent.futures import ThreadPoolExecutor
def tile(z,x,y):
    for _ in range(4):
        r=subprocess.run(['curl','-sf','-m','25',f'https://s3.amazonaws.com/elevation-tiles-prod/terrarium/{z}/{x}/{y}.png'],capture_output=True)
        if r.returncode==0:
            a=np.array(Image.open(io.BytesIO(r.stdout)).convert('RGB')).astype(float); return a[:,:,0]*256+a[:,:,1]+a[:,:,2]/256-32768
    raise SystemExit('tesela')
def px(lon,lat,z): n=256*2**z; return (lon+180)/360*n,(1-math.asinh(math.tan(math.radians(lat)))/math.pi)/2*n
def zona(lon,lat,kx,ky,z,W,H): # recuadro con el norte arriba, en metros
    cx,cy=px(lon,lat,z); mpp=40075016.7*math.cos(math.radians(lat))/(256*2**z); hx,hy=kx*500/mpp,ky*500/mpp
    x0,x1,y0,y1=int((cx-hx)//256),int((cx+hx)//256),int((cy-hy)//256),int((cy+hy)//256); k=[(x,y) for y in range(y0,y1+1) for x in range(x0,x1+1)]
    with ThreadPoolExecutor(8) as e: t=list(e.map(lambda a:tile(z,*a),k))
    M=np.zeros(((y1-y0+1)*256,(x1-x0+1)*256),np.float32)
    for (x,y),a in zip(k,t): M[(y-y0)*256:(y-y0+1)*256,(x-x0)*256:(x-x0+1)*256]=a
    return np.array(Image.fromarray(M).resize((W,H),Image.BICUBIC,box=(cx-hx-x0*256,cy-hy-y0*256,cx+hx-x0*256,cy+hy-y0*256)))
def g16(a,lo,hi,n): v=np.clip((a-lo)/(hi-lo),0,1)*255; Image.fromarray(np.floor(v).astype(np.uint8)).save(f'rot/{n}a.png'); Image.fromarray(((v%1)*255).astype(np.uint8)).save(f'rot/{n}b.png')
def rgb3(I,n):
    for c,k in enumerate('rgb'): Image.fromarray((np.clip(I[:,:,c],0,1)*255+.5).astype(np.uint8)).save(f'rot/{n}{k}.png')
def pano(D,km,ox,oy,h0,az0,az1,el0,el1,W,H,sun,color,d0=60,d1=None,kv=1.): # ox,oy = observador en metros desde el centro (este, norte)
    N=D.shape[0]; m=km*1000/N; gy,gx=np.gradient(D,m); a=np.radians(np.linspace(az0,az1,W)); I=np.full((H,W,3),np.nan); top=np.full(W,H,int); d=d0; d1=d1 or km*600; yy=np.arange(H)[:,None]
    while d<d1:
        X,Y=ox+d*np.sin(a),oy+d*np.cos(a); u=X/m+N/2; w=N/2-Y/m; ok=(u>1)&(u<N-2)&(w>1)&(w<N-2); i=np.clip(u,1,N-3).astype(int); j=np.clip(w,1,N-3).astype(int); fu=np.clip(u-i,0,1); fw=np.clip(w-j,0,1)
        b=lambda A:(A[j,i]*(1-fu)+A[j,i+1]*fu)*(1-fw)+(A[j+1,i]*(1-fu)+A[j+1,i+1]*fu)*fw
        z=b(D); el=np.degrees(np.arctan2(z-h0-d*d/1.49e7,d))*kv; y=np.clip(((el1-el)/(el1-el0)*H).astype(int),0,H); y=np.where(ok,y,H); n=np.minimum(y,top)
        if (n<top).any(): q=color(z,b(gx),b(gy),d,X,Y); mk=(yy>=n[None])&(yy<top[None]); I=np.where(mk[:,:,None],q[None],I)
        top=n; d*=1.0016 if d>3000 else 1.004
    return I
ru=np.random.default_rng(13)
def nsuave(n,s): r=ru.standard_normal((n,n)).astype(np.float32); f=np.fft.rfft2(r); k=np.hypot(np.fft.fftfreq(n)[:,None],np.fft.rfftfreq(n)[None]); a=np.fft.irfft2(f*np.exp(-(k*s)**2*20),(n,n)); return a/a.std()
R1=nsuave(1024,3)
def luz(gx,gy,sun): n=np.stack([-gx,-gy,np.ones_like(gx)],-1); n/=np.linalg.norm(n,axis=-1,keepdims=True); s=np.array(sun)/np.linalg.norm(sun); return np.clip((n*s).sum(-1),0,1),n[...,2]
if __name__=='__main__':
    import sys; Q=sys.argv[1:] or ['1','2','3','4']
    # 1. Everest en 3D: 34 × 17 km (Gokyo Ri al poniente, Everest y Lhotse al oriente)
    if '1' in Q:
        E=zona(86.822,27.972,34,17,13,2048,1024); print('everest',E.min(),E.max()); g16(E,3800,8900,'ev')
    # 2. Veracruz – Pico de Orizaba
    if '2' in Q:
        O=zona(-96.80,19.115,170,35,11,3400,700) # franja de 170 × 35 km; la llanura de en medio va comprimida: 48 km alrededor del volcán y 18 km de costa a escala
        ti=(O>.6).astype(int); ti=(ti+np.roll(ti,1,1)+np.roll(ti,2,1)+np.roll(ti,3,1))>3; ma=np.cumsum(ti[:,::-1],1)[:,::-1]==0 # mar = de la orilla oriente hasta la primera tierra
        O=np.where(ma,0,np.maximum(O,45)); print('mar',ma.mean()) # la costa, mínimo 45 m para que se distinga
        kO,kV=85-.47*105.2,85+.67*105.2; u=np.linspace(0,1,1600); K=np.interp(u,[0,.55,.80,1],[kO-24,kO+24,kV-12,kV+6]); K=np.convolve(np.pad(K,60,'edge'),np.hanning(121)/np.hanning(121).sum(),'valid') if False else K
        X=np.clip(K/170*3400,0,3398); i=X.astype(int); O=O[:,i]*(1-(X-i))+O[:,i+1]*(X-i); O=np.array(Image.fromarray(O.astype(np.float32)).resize((1600,640),Image.BICUBIC)); print('orizaba',O.min(),O.max()); g16(np.where(O<1,0,O),0,5700,'or')
    if '3' in Q:
        # 3. desde la cima del Everest hacia Lhotse y Makalu
        S=zona(87.0,27.80,120,120,11,4096,4096); q=np.tile(nsuave(1024,2)*7+nsuave(1024,6)*16+nsuave(1024,16)*28,(4,4)); S=S+q*np.clip((S-4600)/900,0,1); x0,y0=(86.925-87.0)*98500,(27.9881-27.80)*110900
        def cE(z,gx,gy,d,X,Y):
            l,ny=luz(gx,gy,(.75,.25,.55)); nz=R1[(Y/60).astype(int)%1024,(X/60).astype(int)%1024]; sn=np.clip((z-5000+nz*250)/500,0,1)*np.clip((ny-.66+nz*.04)/.07,0,1); ro=np.array([.24,.20,.17])*(1+.22*nz[:,None]); va=np.array([.20,.19,.13])
            c=np.where((z<4300)[:,None],va,ro); c=c+(np.array([.93,.95,1.])-c)*sn[:,None]; c=c*(l[:,None]*np.array([.95,.88,.80])+np.array([.17,.23,.34])); k=1-math.exp(-d/52000); c=c*(1-k)+np.array([.62,.75,.92])*k
            nu=np.clip((4700+R1[(Y/500).astype(int)%1024,(X/500).astype(int)%1024]*330-z)/260,0,1)[:,None]; return c*(1-nu)+np.array([.90,.93,.98])*nu
        W,H=1280,1100; P=pano(S,120,x0,y0,8862,100,175,-42,22,W,H,None,cE,d0=250,d1=95000); el=np.linspace(22,-42,H)[:,None]; k=np.clip((el+6)/28,0,1)**.8; ci=np.array([.70,.82,.96])*(1-k[...,None])+np.array([.045,.13,.38])*k[...,None]; P=np.where(np.isnan(P),np.broadcast_to(ci,(H,W,3)),P); rgb3(P,'ci')
        a=np.stack([np.array(Image.open(f'rot/ci{k}.png')) for k in 'rgb'],-1); Image.fromarray(a).save('tmp/ci.jpg')
    if '4' in Q:
        # 4. Popocatépetl e Iztaccíhuatl desde el centro de la Ciudad de México (altura de los volcanes ×2, como con telefoto) y la ciudad con la Torre Latinoamericana
        D=zona(-98.85,19.20,130,130,10,2048,2048); x0,y0=(-99.1405+98.85)*105100,(19.4335-19.20)*110700
        def cM(z,gx,gy,d,X,Y):
            l,ny=luz(gx,gy,(-.35,.75,.55)); nz=R1[(Y/90).astype(int)%1024,(X/90).astype(int)%1024]; sn=np.clip((z-4750+nz*170)/260,0,1); b=np.array([.10,.13,.10]); t=np.array([.30,.27,.25]); q=np.clip((z-3700+nz*120)/500,0,1)[:,None]; c=b*(1-q)+t*q; c=c+(np.array([.95,.96,1.])-c)*sn[:,None]
            c=c*(l[:,None]*1.15*np.array([1.05,1.,.95])+np.array([.30,.36,.46])); k=1-math.exp(-d/95000); return c*(1-k)+np.array([.62,.74,.88])*k
        W,H=2140,1000; ela,elb=12,-9; P=pano(D,130,x0,y0,2330,100,150.4,elb,ela,W,H,None,cM,d0=9000,d1=100000,kv=2.); el=np.linspace(ela,elb,H)[:,None]; k=np.clip(el/12,0,1)[...,None]; ci=np.array([.74,.84,.95])*(1-k)+np.array([.25,.50,.86])*k; P=np.where(np.isnan(P),np.broadcast_to(ci,(H,W,3)),P)
        I=Image.fromarray((np.clip(P,0,1)*255).astype(np.uint8)); I=I.resize((W*2,H*2),Image.BICUBIC); d=ImageDraw.Draw(I); r=np.random.default_rng(7); W2,H2=W*2,H*2; hz=int(ela/(ela-elb)*H2)
        co=[(196,186,170),(178,160,146),(206,200,190),(150,146,146),(170,120,96),(188,176,150),(140,150,160)]
        for f in range(26): # hileras de lejos a cerca
            q=f/25; y=hz-8+int((H2-hz+60)*q**1.5); s=8+95*q**1.25; ha=.78*(1-q)**1.3; x=-20.
            while x<W2:
                w=s*r.uniform(.8,2.1); h=s*r.uniform(.5,1.6)*(1+(r.random()<.10)*r.uniform(.8,2.)); c=np.array(co[r.integers(7)])*r.uniform(.72,1.02); c=c*(1-ha)+np.array([168,188,214])*ha; X0,X1,Y0=x,x+w,y-h
                d.rectangle([X0,Y0,X1,y+s*1.5],fill=tuple(int(v) for v in c)); d.rectangle([X1-w*.28,Y0,X1,y+s*1.5],fill=tuple(int(v*.74) for v in c)); d.rectangle([X0,Y0,X1,Y0+max(1,s*.05)],fill=tuple(int(min(255,v*1.12)) for v in c))
                if s>15:
                    st=s*.20
                    for yy in np.arange(Y0+st*.7,y+s*1.3,st*1.25):
                        for xx in np.arange(X0+st*.45,X1-w*.30-st*.5,st*1.1): d.rectangle([xx,yy,xx+st*.55,yy+st*.62],fill=tuple(int(v*.52) for v in c))
                    if r.random()<.35: d.ellipse([X0+w*.2,Y0-s*.20,X0+w*.2+s*.22,Y0+2],fill=(58,54,56)) # tinaco
                x+=w*r.uniform(1.0,1.12)
            if f==17: # Torre Latinoamericana: base escalonada, cuerpo de vidrio azul gris con franjas, remate y antena (foto Commons)
                cx,by=680+int(2800*.47),y+30; e=3.5; hh=lambda v:by-v*e
                def bl(w,a,b,c1=(118,138,156)):
                    d.rectangle([cx-w*e/2,hh(b),cx+w*e/2,hh(a)],fill=c1); d.rectangle([cx+w*e*.5-w*e*.30,hh(b),cx+w*e/2,hh(a)],fill=tuple(int(v*.70) for v in c1))
                    for v in np.arange(a+1.5,b,3.7): d.rectangle([cx-w*e/2,hh(v+1.35),cx+w*e*.20,hh(v)],fill=(214,220,222)); d.rectangle([cx+w*e*.20,hh(v+1.35),cx+w*e/2,hh(v)],fill=(146,152,158))
                    for xx in np.linspace(cx-w*e/2,cx+w*e*.2,9): d.line([xx,hh(b),xx,hh(a)],fill=(92,110,126),width=1)
                bl(58,0,28);bl(48,28,44);bl(33,44,139);bl(36,139,142,(150,158,162));bl(25,142,151);bl(17,151,160)
                for w,a,b in ((7,160,170),(3.2,170,184),(1.5,184,204)): d.rectangle([cx-w*e/2,hh(b),cx+w*e/2,hh(a)],fill=(170,120,112) if w<7 else (120,128,136))
            if f==20: # cúpula de Bellas Artes: gajos naranja y amarillo
                cx,by,Rr=680+int(2800*.30),y+20,130; d.rectangle([cx-300,by-60,cx+300,by+200],fill=(226,222,214)); d.rectangle([cx-150,by-120,cx+150,by],fill=(214,210,202))
                for xx in range(cx-290,cx+290,38): d.rectangle([xx,by-40,xx+16,by+40],fill=(150,146,142))
                for q2,c in ((1.,(196,92,38)),(.86,(232,160,60)),(.70,(204,104,44)),(.52,(238,176,78)),(.34,(206,112,50))): d.pieslice([cx-Rr*q2,by-120-Rr*1.02*q2-(1-q2)*70,cx+Rr*q2,by-120+Rr*1.02*q2-(1-q2)*70],180,360,fill=c)
                for k2 in (-.55,-.2,.2,.55): d.line([cx+k2*Rr,by-122,cx+k2*Rr*.25,by-120-Rr],fill=(150,70,34),width=4)
                d.rectangle([cx-16,by-120-Rr-34,cx+16,by-120-Rr+6],fill=(200,190,170)); d.polygon([(cx-12,by-120-Rr-34),(cx,by-120-Rr-66),(cx+12,by-120-Rr-34)],fill=(90,80,70))
        I=I.resize((W,H),Image.LANCZOS); fu=Image.new('L',(W,H),0); f=ImageDraw.Draw(fu); xp=int((math.degrees(math.atan2((-98.6278+99.1405)*105100,(19.0222-19.4335)*110700))-100)/50.4*W)
        yp=int(np.argmax(np.abs(np.diff(P[:int(H*.55),xp].sum(1)))>.06)) # fumarola del Popocatépetl
        for k in range(16): f.ellipse([xp+k*5-6-k*1.6,yp-14-k*3.2-k*1.3,xp+k*5+6+k*1.6,yp+2-k*3.2+k*1.3],fill=150-7*k)
        I.paste((236,238,242),(0,0),fu.filter(ImageFilter.GaussianBlur(4))); rgb3(np.array(I)/255.,'df'); I.save('tmp/df.jpg')
