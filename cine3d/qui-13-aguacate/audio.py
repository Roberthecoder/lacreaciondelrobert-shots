# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=63.75; N=int(SR*DUR); rng=np.random.default_rng(1975); t=np.arange(N)/SR
subprocess.run(['ffmpeg','-nostdin','-y','-loglevel','error','-i','fuente/narracion.mp3','-af','atempo=1.08','-ar',str(SR),'-ac','1','-f','f32le','tmp/voz.f32'],check=True)
v=np.fromfile('tmp/voz.f32',np.float32).astype(float); voz=np.zeros(N); voz[:len(v)]=v[:N]
sfx=np.zeros((N,2)); amb=np.zeros((N,2)); air=np.zeros((N,2)); mus=np.zeros((N,2))
def ss(a,b,x): q=np.clip((x-a)/(b-a),0,1); return q*q*(3-2*q)
def azar(i,k):
    m=0xffffffff; h=(i*374761393+k*668265263)&m; h=((h^(h>>13))*1274126177)&m; h^=h>>16; return (h&0xffffff)/16777216.
def fft_filtro(x,lo,hi,o=2):
    X=np.fft.rfft(x); f=np.fft.rfftfreq(len(x),1/SR)+1e-3; H=1/np.sqrt(1+(f/hi)**(2*o)); H*=1/np.sqrt(1+(lo/f)**(2*o)); return np.fft.irfft(X*H,len(x))
def ruido(lo,hi): x=fft_filtro(rng.standard_normal(N),lo,hi); return x/np.sqrt(np.mean(x**2))
def pon(b,x,t0,g=1,pan=0):
    i=int(t0*SR); n=min(len(x),N-i)
    if n<=0:return
    b[i:i+n,0]+=x[:n]*g*np.sqrt((1-pan)/2)*1.414; b[i:i+n,1]+=x[:n]*g*np.sqrt((1+pan)/2)*1.414
def ping(f,d,a=.002,ar=((1,1),(2.76,.35),(5.4,.12))):
    q=np.arange(int(SR*d))/SR; return sum(g*np.sin(2*np.pi*f*m*q)*np.exp(-q*(4.5/d)*(1+.5*m)) for m,g in ar)*np.minimum(1,q/a)
def soplo(t0,t1,f0,f1,g,pico=.6): # barrido de aire
    n=int((t1-t0)*SR); q=np.linspace(0,1,n); x=rng.standard_normal(n); y=np.zeros(n); e=np.where(q<pico,(q/pico)**2,((1-q)/(1-pico))**1.5); fc=f0*(f1/f0)**q
    a=1-np.exp(-2*np.pi*fc/SR); s1=s2=0.; o=np.empty(n)
    for i in range(n): s1+=a[i]*(x[i]-s1); s2+=a[i]*(s1-s2); o[i]=s1-s2*.6
    o/=np.sqrt(np.mean(o**2))+1e-9; pon(air,o*e,t0,g) # sin-viento

OBJ=float(sys.argv[1]) if len(sys.argv)>1 else -11.0
def env(a,b,fa=.4,fb=.5): return ss(a-fa/2,a+fa/2,t)*(1-ss(b-fb/2,b+fb/2,t))
def golpe(f,d,rap=9,ruid=.0):
    n=int(d*SR);q=np.arange(n)/SR;x=np.sin(2*np.pi*f*q*(1+.5*np.exp(-q*30)))*np.exp(-q*rap);return (x+ruid*np.convolve(rng.standard_normal(n),np.ones(20)/20,'same')*np.exp(-q*rap*2))*np.minimum(1,q/.002)
def gota(f,g,t0,pan=0): # gota de agua: tono que sube
    n=int(.16*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*(f*q+f*2.2*q*q*3))*np.exp(-q*32)*np.minimum(1,q/.002),t0,g,pan)
def cruj(t0,t1,n,g,lo=900,hi=5000,pan=0.):
    for i in range(n):
        te=t0+(t1-t0)*rng.random();m=int((.006+.02*rng.random())*SR);x=rng.standard_normal(m)*np.exp(-np.arange(m)/SR*260);f=lo*(hi/lo)**rng.random();x=x*np.sin(2*np.pi*f*np.arange(m)/SR)+.4*x;pon(sfx,x,te,g*(.4+.6*rng.random()),pan+rng.uniform(-.5,.5))
def pop(t0,g,pan=0,f=430): # reventón: chasquido seco, cuerpo hueco que baja y soplo corto de vapor
    n=int(.20*SR);q=np.arange(n)/SR;x=np.sin(2*np.pi*np.cumsum(f*(1+1.6*np.exp(-q*70)))/SR)*np.exp(-q*34)+.55*fft_filtro(rng.standard_normal(n),900,7000)*np.exp(-q*95)+.16*fft_filtro(rng.standard_normal(n),2500,9000)*np.exp(-q*22);pon(sfx,x*np.minimum(1,q/.0008),t0,g,pan)
def frito(a,b,g,dens=60): # aceite: chispas cortas irregulares
    cruj(a,b,int((b-a)*dens),g,1800,8500)
# ---- ambientes
coc=ruido(110,800);den=ruido(140,900);lab=ruido(90,700);agua=ruido(300,1500)
for c in (0,1):
    d=1+.16*np.sin(2*np.pi*.11*t+c*2.1)
    amb[:,c]+=.0065*np.roll(coc,c*511)*(env(-1,8.0)+env(21.8,25.5)+env(36.9,39.3)+env(42.0,51.1)+env(55.3,64))*d
    amb[:,c]+=.013*np.roll(den,c*777)*(env(7.9,21.9)+env(25.4,28.2)+env(39.2,42.1)+env(51,55.4))*d
    amb[:,c]+=.007*np.roll(lab,c*211)*env(28.0,37.0)
def humedo(t0,g,pan=0,f=150): # aplastar pulpa: golpe blando y burbujas
    pon(sfx,golpe(f,.22,20,.5),t0,g,pan);cruj(t0,t0+.16,9,g*.30,250,1500,pan)
def o2(t0,g=.012,pan=0): pon(sfx,ping(1760*2**(rng.integers(0,4)*2/12),.22,.002),t0,g,pan)
# ---- efectos en el cuadro
soplo(.10,1.75,420,900,.050,.5);cruj(.15,1.75,26,.016,300,1700);pon(sfx,golpe(2300,.05,120,.4),.20,.035,.3);soplo(1.8,2.6,500,1500,.022,.5)
for i in range(11): o2(3.7+.21*i,.010,rng.uniform(-.6,.6))
soplo(4.2,6.0,1500,500,.018,.6)
for i,h in enumerate((6.42,6.95,7.48)): humedo(h,.20,(-.2,.2,0)[i],140+12*i);pon(sfx,golpe(420,.10,55,1.),h,.10,(-.2,.2,0)[i])
soplo(7.7,8.3,700,250,.040,.5)
for i in range(17): te=8.1+1.1*(i/17)+.05*rng.random();gota(210+260*rng.random(),.045,te,rng.uniform(-.7,.7));cruj(te,te+.05,3,.022,600,2600)
for i in range(22): gota(500+500*rng.random(),.010,9.1+2.2*rng.random(),rng.uniform(-.7,.7))
soplo(11.3,12.3,260,900,.030,.6);soplo(13.8,14.85,300,1100,.030,.8);pon(sfx,golpe(190,.22,16,.2),14.86,.13);pon(sfx,ping(523,.5,.003),14.88,.022)
soplo(15.4,16.3,900,2600,.022,.85);pon(sfx,ping(784,1.1,.002),16.31,.045);pon(sfx,ping(1175,1.1,.002),16.36,.032,.3);pon(sfx,golpe(95,.5,9,.2),16.31,.12);soplo(16.8,17.9,1300,400,.026,.3)
for i in range(44):
    t0=18.15+.17*i if i<10 else 19.40+.034*(i-10);pon(sfx,golpe(620-9*i,.07,60,.4),t0,.060 if i<10 else .026,rng.uniform(-.5,.5))
soplo(20.0,22.0,900,220,.030,.5)
for i in range(12): o2(22.2+.27*i,.009,rng.uniform(-.7,.7))
soplo(24.2,25.7,700,180,.032,.7)
for i in range(3): pon(sfx,golpe(1500,.05,130,.8),31.0+.32*i,.05,(-.2,0,.2)[i]);soplo(31.0+.32*i,31.7+.32*i,500,1500,.020,.4);humedo(30.98+.32*i,.05)
for i in range(3): soplo(33.15+.12*i,34.4+.12*i,300+120*i,900,.020,.8);pon(sfx,ping((784,587,440)[i],.6,.003),34.35+.12*i,.030,.4)
for i in range(18): pon(sfx,golpe(2100 if i%2 else 1700,.03,200,.8),34.55+.128*i,.038,.1)
cruj(35.0,36.8,14,.010,300,1200);pon(sfx,ping(330,.8,.004),36.45,.026)
for i in range(18): gota(420+520*rng.random(),.030,38.0+.095*i+.03*rng.random(),rng.uniform(-.3,.3))
humedo(37.55,.045,0,230);humedo(38.45,.045,0,230);soplo(39.1,40.3,1600,500,.030,.4)
for i in range(16): pon(sfx,ping(2093*2**(-i*.7/12),.18,.002),39.3+.055*i,.009,rng.uniform(-.7,.7))
pon(sfx,golpe(150,.3,12,.2),41.72,.06);n=int(1.9*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*np.cumsum(165-55*q/1.9)/SR)*np.sin(np.pi*q/1.9)**.8,40.0,.030)
soplo(42.0,43.3,2400,4200,.034,.75);cruj(42.3,44.2,46,.017,2600,8500)
for i in range(13): pon(sfx,golpe(880+400*rng.random(),.05,75,.1),43.35+.15*i,.030,rng.uniform(-.7,.7))
humedo(45.58,.17,0,120);soplo(46.1,47.3,1200,360,.022,.6);humedo(47.32,.09,0,190);soplo(47.3,48.2,350,1200,.020,.5);pon(sfx,ping(784,.8,.003),47.75,.028)
soplo(48.7,49.5,500,1300,.026,.5);humedo(49.68,.15,0,130);pon(sfx,golpe(1350,.07,70,.2),49.68,.07);humedo(50.48,.08,0,190);pon(sfx,ping(880,.7,.003),50.75,.028)
soplo(51.6,53.6,260,1500,.040,.8);cruj(52.3,53.5,10,.010,500,1800);pon(sfx,ping(659,1.6,.003),53.58,.040,-.3);pon(sfx,ping(988,1.6,.003),53.88,.040,.3)
soplo(55.1,55.9,900,300,.022,.4);soplo(56.0,57.15,420,900,.045,.5);cruj(56.0,57.15,18,.015,300,1700);soplo(57.42,58.05,500,1000,.040,.5);cruj(57.42,58.05,12,.015,300,1700)
humedo(58.92,.08,0,210);cruj(58.88,59.15,14,.030,1500,6000);soplo(59.0,60.0,350,1100,.020,.5)
for k,f in enumerate((130.8,196,261.6,329.6,392,523.3)): pon(sfx,ping(f,2.9,.03),60.6+.03*k,.034,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),61.38,.05)
# ---- música: tema propio en sol mayor, 104 pulsos por minuto; son tranquilo de cocina, con bajo que camina y respuesta en cuerdas
from collections import defaultdict
B=60/104
def hz(m): return 440*2**((m-69)/12)
def cuerda(m,d,br=.5): # cuerda pulsada (Karplus-Strong)
    f=hz(m);n=int(d*SR);P=SR/f;L=int(P);x=rng.uniform(-1,1,L);x=np.convolve(np.r_[x,x],np.ones(3)/3,'same')[:L];o=np.zeros(n);buf=x.copy();dec=.5**(1/(f*(1.6-.012*(m-50))));i=0
    while i<n:
        k=min(L,n-i);o[i:i+k]=buf[:k];buf=dec*(br*buf+(1-br)*np.roll(buf,1));i+=L
    return o*np.minimum(1,(n-np.arange(n))/(.05*SR))
def arco(m,d,vib=.006): # cuerda frotada con vibrato que entra tarde
    n=int((d+.25)*SR);q=np.arange(n)/SR;v=vib*np.sin(2*np.pi*5.3*q)*ss(.22,.7,q);ph=2*np.pi*np.cumsum(hz(m)*(1+v))/SR;x=sum(np.sin(k*ph+k)*(1/k**1.25)*np.exp(-max(0,k*hz(m)-1500)/1500) for k in range(1,12));e=ss(0,.16,q)*(1-ss(d-.05,d+.25,q));return x*e*.5
def nota(ins,m,t0,d,v,pan=0):
    x=cuerda(m,max(d,1.2)*1.5) if ins=='p' else arco(m,d) if ins=='a' else ping(hz(m),max(.9,d*1.6),.004,((1,1),(3.0,.18),(5.1,.05)));pon(mus,x*v*(1+.12*rng.uniform(-1,1)),t0+rng.uniform(-.008,.010)+(.0),1,pan)
def frase(ins,t0,seq,v,pan=0,tr=0):
    x=t0
    for m,p in seq:
        if m: nota(ins,m+tr,x,p*B,v*(1.12 if abs((x-t0)/B%2)<.01 else .95),pan)
        x+=p*B
    return x
def bajo(t0,notas,v=.10,paso=2):
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v,(-.15 if i%2 else .15))
def roto(t0,ac,pat,v,ins='p',paso=.5,pan=.35): # acorde desgranado: ac por compás, pat = orden de las voces
    x=t0
    for j,a in enumerate(ac):
        for k in pat[j%len(pat)]:
            if k is not None: nota(ins,a[k],x,paso*B*1.6,v*(1.1 if k==0 else .9),pan*(-1)**k)
            x+=paso*B
# motivo (tercera que baja y salta), respuesta, secuencia y cadencia
mA=[(71,.75),(69,.25),(67,.5),(74,1),(72,.5),(71,1)];rA=[(69,.75),(67,.25),(66,.5),(72,1),(71,.5),(69,1)];sA=[(72,.75),(71,.25),(69,.5),(76,1),(74,.5),(72,1)];cA=[(71,.5),(72,.5),(69,.5),(66,.5),(67,2)]
def son(t0,ac,v=.036): # bajo en 1 y 2y, rasgueo en los huecos
    for j,(b,*h) in enumerate(ac):
        x=t0+j*2*B;nota('p',b,x,.9,v*1.7,-.1);nota('p',b+7 if j%2 else b+12,x+1.5*B,.5,v*1.2,-.1)
        for w,o in ((.75,0),(1.25,1)):
            for q_,m in enumerate(h): nota('p',m+0*o,x+w*B+.012*q_,.5,v*(.9 if o else 1.05),.35)
# 1 la cocina
x=frase('p',.12,mA,.082,-.15);x=frase('p',x,rA,.078,.15);son(.12,[(43,59,62,67),(48,60,64,67),(50,60,66,69),(43,59,62,67)]);frase('p',4.75,[(67,.5),(69,.5),(71,.75)],.066,.1);nota('a',52,4.75,1.3,.05)
# 2 tejolote: golpes en mi menor
for i,h in enumerate((6.42,6.95,7.48)):
    for q_,m in enumerate(((40,59,64),(43,59,67),(47,63,66))[i]): nota('p',m,h+.01*q_,.6,.078,(-1)**q_*.3)
# 3 células: se deshace el acorde y vuelve a juntarse
roto(8.05,[(52,59,64,67),(48,60,64,71),(45,60,64,69)],[(0,2,1,3),(3,1,2,0),(0,1,3,2)],.036,'c',.5)
x=8.1
for m,p in [(76,1.5),(74,.5),(72,1),(71,1.5),(67,.5),(69,1.5)]: nota('a',m,x,p*B,.036,.1);x+=p*B
bajo(8.05,[40,36,45],.052)
# 4 enzima: motivo en espejo, con pausa antes de oxidar
x=frase('p',11.75,[(64,.75),(66,.25),(67,.5),(60,1),(62,.5),(64,1)],.064,-.3);x=frase('p',14.25,[(66,.75),(67,.25),(69,.5),(62,1),(64,.5),(66,.5)],.064,.3);bajo(11.75,[45,48,42,47],.054)
for k,m in enumerate((40,55,59,64,67,71)): nota('a' if k<2 else 'p',m,16.32+.02*k,1.4,.062,(-1)**k*.3)
# 5 cadena: canon que se va llenando y bajando
x=17.95
frase('p',x,[(76,.5),(74,.5),(71,.5),(74,.5),(72,.5),(69,.5),(71,.5),(67,.5)],.056,-.4);frase('c',x+B,[(76,.5),(74,.5),(71,.5),(74,.5),(72,.5),(69,.5)],.026,.4);frase('p',x+4*B,[(69,.5),(66,.5),(67,.5),(64,.5),(62,.5),(59,.5)],.056,.2);bajo(x,[48,45,42],.056)
# 6 pregunta: sube y queda abierta; abajo, casi nada
frase('p',22.1,[(62,.5),(67,.5),(71,.5),(74,1),(73,1)],.066,-.2);nota('a',50,22.1,2.2,.05);frase('p',24.0,[(69,.5),(66,.5),(62,1)],.054,.2);nota('a',45,24.2,1.3,.045)
nota('a',52,25.45,2.6,.044,-.2);nota('a',59,25.9,2.1,.030,.2);frase('c',26.4,[(71,1),(67,1)],.024,.3)
# 7 Israel 1975: laboratorio, tres voces que entran una por variedad
x=28.35;frase('p',x,mA,.062,-.4);frase('p',x+4*B,[(67,.75),(66,.25),(64,.5),(71,1),(69,.5),(67,1)],.060,0);son(x,[(43,59,62,67),(40,59,64,67)],.028)
for i,m in enumerate((67,71,74)): nota('p',m,31.0+.32*i,1.2,.060,(-.3,0,.3)[i])
frase('p',33.0,[(74,.5),(71,.5),(67,.5),(69,.5),(66,.5)],.058,.2);bajo(31.9,[36,38],.050)
for i in range(14): nota('p',[64,67,71,67,66,69,72,69,67,71,74,71,75,78][i],34.55+i*B*.29,.4,.040+.0012*i,(-1)**i*.35)
nota('a',47,34.55,2.2,.052)
# 8 limón: fresco en do; el ácido frena la frase (cada nota dura más)
x=frase('p',37.0,sA,.076,-.1);son(37.0,[(48,60,64,67),(50,60,66,69)],.032)
x=39.35
for i,m in enumerate((76,74,71,69,67,64)): d=.20+.10*i;nota('p',m,x,d*2.5,.058,(-1)**i*.3);x+=d
nota('a',45,39.35,2.6,.048)
# 9 plástico y hueso: juguetón
frase('p',42.15,[(74,.5),(72,.5),(71,.5),(69,.5),(71,1)],.062,.2);bajo(42.15,[43,47],.050);frase('p',43.95,[(67,.5),(69,.5),(66,1)],.058,-.2)
x=frase('p',45.6,[(59,.5),(62,.5),(67,1),(66,.5),(64,.5),(62,1)],.070,-.2);frase('p',x,[(60,.5),(64,.5),(69,1),(67,.5)],.068,.2);son(45.6,[(43,59,62,67),(47,59,62,66),(48,60,64,67)],.034)
for q_,m in enumerate((38,57,62,66,72)): nota('p',m,49.70+.012*q_,.9,.070,(-1)**q_*.3)
frase('p',50.2,[(71,.25),(72,.25),(69,.75)],.060,.1)
# 10 cobre: lento y brillante
for k,m in enumerate((45,52,60,64,71)): nota('a' if k<2 else 'c',m,51.3+.25*k,2.6,.036 if k<2 else .026,(-1)**k*.3)
nota('a',69,52.4,1.2,.034,.1);nota('a',71,53.6,1.5,.040,.1)
for k,m in enumerate((41,53,60,64,72,76)): nota('a' if k<2 else 'p',m,53.6+.03*k,1.7,.054,(-1)**k*.3)
# 11 regreso y cadencia
x=frase('p',55.6,mA,.084,-.15);x=frase('p',x,sA[:5],.080,.15);son(55.6,[(43,59,62,67),(40,59,64,67),(48,60,64,67),(50,60,66,69)],.036);frase('p',58.75,cA[:4],.080,-.1);nota('a',50,59.2,1.3,.06)
q0=55.6
for m,p in [(62,2),(64,2),(67,2),(66,2)]: nota('a',m,q0,p*B*.97,.036,.25);q0+=p*B
for k,m in enumerate((43,50,59,62,67,71,79)): nota('a' if k<2 else 'p',m,60.6+.035*k,2.2,.058 if k<2 else .078,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(62.8,63.7,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
# mezcla: la voz manda (baja todo lo demás mientras habla)
en=np.sqrt(np.convolve(voz**2,np.ones(2400)/2400,'same')); en=en/np.percentile(en,95); k=np.clip(en*2.2,0,1); w=int(.18*SR); k=np.convolve(k,np.hanning(w)/np.hanning(w).sum(),'same'); du=1-.42*k
rms=np.sqrt(np.mean(voz[np.abs(voz)>.01]**2)); vz=voz*(.115/rms)
fon=air*.38+amb*.54
hue=np.stack([fft_filtro(fon[:,c],300,5000) for c in (0,1)],1); fon=fon-hue*(.75*k)[:,None] # hueco para la voz mientras habla
mix=vz[:,None]+ (sfx*.95+fon)*du[:,None]+mus*(1-.25*k)[:,None]
mix[:int(.004*SR)]*=np.linspace(0,1,int(.004*SR))[:,None]; f=int(.25*SR); mix[-f:]*=np.linspace(1,0,f)[:,None]
mix.astype(np.float32).tofile('tmp/mezcla.f32'); ((sfx*.95+fon)*du[:,None]+mus*(1-.25*k)[:,None]).astype(np.float32).tofile('tmp/fondo.f32')
def lufs(p):
    r=subprocess.run(['ffmpeg','-nostdin','-hide_banner','-f','f32le','-ar',str(SR),'-ac','2','-i',p,'-af','ebur128=peak=true','-f','null','-'],capture_output=True,text=True).stderr.split('Summary:')[1]; return [l.strip() for l in r.splitlines() if 'I:' in l or 'Peak:' in l]
I=float(lufs('tmp/mezcla.f32')[0].split()[1]); g=OBJ-I
subprocess.run(['ffmpeg','-nostdin','-y','-loglevel','error','-f','f32le','-ar',str(SR),'-ac','2','-i','tmp/mezcla.f32','-af',f'volume={g}dB,aresample=192000,alimiter=limit=0.84:attack=3:release=60:level=false,aresample={SR}','-c:a','pcm_s24le','salida/mezcla.wav'],check=True)
r=subprocess.run(['ffmpeg','-nostdin','-hide_banner','-i','salida/mezcla.wav','-af','ebur128=peak=true','-f','null','-'],capture_output=True,text=True).stderr.split('Summary:')[1]; print('ganancia',round(g,2),[l.strip() for l in r.splitlines() if 'I:' in l or 'Peak:' in l or 'LRA:' in l]); print('fondo solo',lufs('tmp/fondo.f32'))
