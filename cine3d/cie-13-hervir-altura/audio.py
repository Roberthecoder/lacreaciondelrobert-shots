# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=61.6; N=int(SR*DUR); rng=np.random.default_rng(2240); t=np.arange(N)/SR
subprocess.run(['ffmpeg','-nostdin','-y','-loglevel','error','-i','fuente/narracion.mp3','-af','atempo=1.08','-ar',str(SR),'-ac','1','-f','f32le','tmp/voz.f32'],check=True)
v=np.fromfile('tmp/voz.f32',np.float32).astype(float); voz=np.zeros(N); voz[:len(v)]=v[:N]
sfx=np.zeros((N,2)); amb=np.zeros((N,2)); mus=np.zeros((N,2))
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
    o/=np.sqrt(np.mean(o**2))+1e-9; pon(sfx,o*e,t0,g)

OBJ=float(sys.argv[1]) if len(sys.argv)>1 else -11.0
def env(a,b,fa=.4,fb=.5): return ss(a-fa/2,a+fa/2,t)*(1-ss(b-fb/2,b+fb/2,t))
def golpe(f,d,rap=9,ruid=.0):
    n=int(d*SR);q=np.arange(n)/SR;x=np.sin(2*np.pi*f*q*(1+.5*np.exp(-q*30)))*np.exp(-q*rap);return (x+ruid*np.convolve(rng.standard_normal(n),np.ones(20)/20,'same')*np.exp(-q*rap*2))*np.minimum(1,q/.002)
def gota(f,g,t0,pan=0): # gota de agua: tono que sube
    n=int(.16*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*(f*q+f*2.2*q*q*3))*np.exp(-q*32)*np.minimum(1,q/.002),t0,g,pan)
def cruj(t0,t1,n,g,lo=900,hi=5000,pan=0.):
    for i in range(n):
        te=t0+(t1-t0)*rng.random();m=int((.006+.02*rng.random())*SR);x=rng.standard_normal(m)*np.exp(-np.arange(m)/SR*260);f=lo*(hi/lo)**rng.random();x=x*np.sin(2*np.pi*f*np.arange(m)/SR)+.4*x;pon(sfx,x,te,g*(.4+.6*rng.random()),pan+rng.uniform(-.5,.5))
# ---- ambientes: hervor (burbujas), flama, mar, viento de la cima
coc=ruido(80,500);campo=ruido(200,2600);fl=ruido(120,900);ola=ruido(250,3200);viento=ruido(160,900);hondo=ruido(50,260);sis=ruido(2600,8500)
hv=[(-1,5.6,1.),(6.6,7.9,1.),(28.0,30.2,.9),(31.6,33.8,.8),(39.5,46.1,.45),(48.3,51.5,1.),(51.5,80,1.)] # cuándo se oye la olla
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.010*np.roll(coc,c*211)*(env(-1,5.6)+env(33.8,46)+env(51.4,80))*d+.012*np.roll(fl,c*511)*sum(env(x,y)*g for x,y,g in hv)*(.8+.3*np.sin(2*np.pi*11*t+c))
    amb[:,c]+=.050*np.roll(ola,c*777)*(env(5.5,8.0)+env(31.3,33.9)+.6*env(13.2,17.2)+.35*env(30.1,31.4))*(.35+.65*np.clip(np.sin(2*np.pi*.21*t+c*.4),0,1)**2)
    amb[:,c]+=.030*np.roll(viento,c*999)*(env(46.0,51.5)+.5*env(17.4,19.4))*(.6+.4*np.sin(2*np.pi*.31*t+c)*np.sin(2*np.pi*.17*t))
    amb[:,c]+=.022*np.roll(hondo,c*333)*(env(7.9,13.2)+env(19.3,24.0))*d+.010*np.roll(campo,c*99)*(env(25.5,30.2)+.5*env(24,25.5))*d
    amb[:,c]+=.020*np.roll(sis,c*313)*env(42.8,45.9,.25,.4)*(.6+.4*np.sin(2*np.pi*5.4*t+c*.3)**2)
for x,y,g in hv: # burbujas sueltas del hervor, cada una con su tono
    y=min(y,61.0); x=max(x,0.02)
    for k in range(int((y-x)*17)): gota(170+330*rng.random()**1.6,.016*g*(.4+.8*rng.random()),x+(y-x)*rng.random(),rng.uniform(-.6,.6))
# ---- efectos en el cuadro
for i in range(5): gota(240+60*i,.030,.05+.11*i,rng.uniform(-.4,.4))
soplo(5.1,6.0,400,2200,.040,.6)
for k in range(8): pon(sfx,ping(523.25*2**(k*1.0/12),.30,.002),6.0+.12*k,.013,.25) # la columna sube
pon(sfx,ping(1046.5,1.0,.002),7.05,.030,.25)
soplo(7.6,8.4,1600,260,.050,.45)
n=int(2.4*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*(95*q+16*q*q))*ss(0,.6,q)*(1-ss(2.1,2.4,q)),8.15,.030) # crece la burbuja
pon(sfx,golpe(150,.5,8),10.78,.07);soplo(10.8,12.2,220,900,.045,.8)
for k in range(9): gota(300+40*k,.022,10.9+.14*k,.3*(-1)**k)
for te,pa in ((12.18,-.3),(12.36,.3),(12.52,0)): pon(sfx,ping(880,.35,.002),te,.014,pa)
gota(210,.17,12.93);pon(sfx,golpe(260,.22,18,.7),12.93,.09);cruj(12.95,13.3,8,.020,1500,6000)
soplo(13.8,15.3,900,180,.050,.5)
for te in (15.32,16.22,17.12): pon(sfx,golpe(58,.8,5.5,.1),te,.12,.35)
soplo(17.0,18.0,300,1500,.034,.7);pon(sfx,ping(1174.7,1.1,.004),17.95,.024,-.5)
soplo(19.6,21.6,1400,300,.036,.3)
for k in range(30): gota(230+260*rng.random(),.030*(.5+.5*k/30),20.9+3.0*(k/30)**.7,rng.uniform(-.7,.7))
for te,f,pa in ((24.08,587.3,0),(24.28,784,.5),(24.44,659.3,-.4),(24.56,880,.7)): pon(sfx,ping(f,.6,.002),te,.026,pa)
soplo(24.9,25.8,500,2400,.045,.6)
for te in (25.95,27.3): pon(sfx,ping(392,2.6,.004,((1,1),(2.0,.5),(2.4,.35),(3.0,.2),(4.5,.1))),te,.030,.35) # campana lejana
for k in range(6): pon(sfx,ping(493.9*2**(k*1.2/12),.28,.002),27.2+.22*k,.012,-.2)
soplo(29.8,30.5,1500,400,.036,.4);pon(sfx,ping(784,.7,.002),30.4,.024,-.4);pon(sfx,ping(880,.7,.002),30.95,.024,.5);soplo(31.0,31.9,400,1900,.040,.6)
soplo(33.4,34.1,1300,400,.030,.4)
for k in range(26): gota(110+90*rng.random(),.036*(.5+.5*rng.random()),33.9+2.0*rng.random(),rng.uniform(-.4,.4)) # caldo espeso
soplo(35.4,36.4,400,1500,.030,.6);pon(sfx,ping(1318.5,.5,.001),36.35,.018,-.4);pon(sfx,ping(1244.5,.5,.001),36.95,.018,.4)
for k in range(6): pon(sfx,golpe(1900,.03,190,.8),36.5+.5*k,.024,.1) # minutero
soplo(39.2,39.9,1500,300,.034,.4);pon(sfx,golpe(330,.3,14,.4),40.85,.09);pon(sfx,golpe(520,.12,30,.6),41.55,.08)
for k in range(28): pon(sfx,golpe(1500+400*(k%2),.05,110,.5),42.85+.105*k,.026*(.6+.4*rng.random()),.1) # contrapeso
n=int(3.0*SR);q=np.arange(n)/SR;pon(sfx,(np.sin(2*np.pi*(1180*q+40*q*q))+.3*np.sin(2*np.pi*(2370*q+80*q*q)))*ss(0,.8,q)*(1-ss(2.5,3.0,q))*(1+.2*np.sin(2*np.pi*23*q)),42.9,.006)
soplo(45.6,46.8,300,1600,.070,.5);soplo(47.2,48.6,350,1800,.055,.6)
for k in range(16): pon(sfx,golpe(300+80*rng.random(),.05,70,1.4),48.5+2.7*rng.random(),.018,-.5) # banderas
soplo(49.2,51.3,900,200,.030,.4);soplo(51.0,51.9,400,1700,.040,.5)
pon(sfx,ping(1046.5,1.2,.002),55.60,.024,.25)
for k,f in enumerate((146.8,220,293.7,370,440,587.3)): pon(sfx,ping(f,2.9,.03),58.12+.03*k,.038,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),58.77,.05)
# ---- música: tema propio (motivo, respuesta, secuencia, cadencia), 102 pulsos por minuto, cada parte con su textura
from collections import defaultdict
B=60/102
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
mot=[(67,1),(71,.5),(74,.5),(72,.5),(71,.5),(69,1)];resp=[(66,.5),(69,.5),(72,1),(71,.5),(69,.5),(67,1)];sec=[(64,1),(67,.5),(71,.5),(69,.5),(67,.5),(66,1)];cad=[(69,.5),(72,.5),(71,.5),(66,.5),(67,2)]
def bajo(t0,notas,v=.10,paso=2):
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v,(-.15 if i%2 else .15))
def roto(t0,ac,pat,v,ins='p',paso=.5,pan=.35): # acorde desgranado: ac por compás, pat = orden de las voces
    x=t0
    for j,a in enumerate(ac):
        for k in pat[j%len(pat)]:
            if k is not None: nota(ins,a[k],x,paso*B*1.6,v*(1.1 if k==0 else .9),pan*(-1)**k)
            x+=paso*B
# re mayor. Motivo: salto de sexta que hierve y baja por grados; la respuesta se queda un tono abajo (el agua que no llega a 100)
mA=[(69,.5),(78,1),(76,.5),(74,.5),(73,.5),(74,1)];rA=[(71,.5),(79,1),(78,.5),(76,.5),(74,.5),(73,1)];sA=[(73,.5),(76,1),(74,.5),(71,.5),(69,.5),(71,1)];cA=[(71,.5),(74,.5),(73,.5),(69,.5),(74,2)]
# 1 cocina
x=frase('p',.10,mA,.084,-.2);x=frase('p',x,rA,.078,.2);bajo(.10,[50,57,55,45],.066);roto(.10+B*8,[(55,62,66,71)],[(0,2,1,3)],.030)
# 2 mar: la nota que faltaba, un tono más alto
frase('c',5.75,[(74,.5),(76,.5),(78,.5),(81,1.5)],.032,.3);roto(5.7,[(50,57,62,66),(50,57,64,69)],[(0,1,2,3)],.038,'p',.45);nota('a',50,5.7,2.1,.052)
# 3 dentro del agua: si menor, voces que entran una tras otra y suben con la burbuja
for te,sq,v,pn in ((8.0,[(59,1.5),(62,.5),(66,1.5)],.044,-.2),(9.75,[(62,1),(66,.5),(71,1.5)],.044,.2),(11.2,[(66,.75),(71,.5),(74,.6),(78,1.0)],.046,0)):
    xx=te
    for m,p in sq: nota('a',m,xx,p*B*1.04,v,pn);xx+=p*B
roto(8.3,[(47,54,59,62),(43,50,59,62),(45,52,57,61)],[(0,2,1,3),(1,3,0,2)],.030);bajo(8.0,[47,43,45,52],.054,2)
# 4 columna: acordes que bajan (pesa) y luego arpegio ligero arriba (pesa menos)
for k,(ac,te) in enumerate((((50,57,65,69),13.6),((48,55,64,67),14.85),((46,53,62,65),16.1))):
    for j,m in enumerate(ac): nota('a',m,te+.02*j,1.22,.046 if j else .062,(-1)**j*.25)
frase('p',14.0,[(77,.5),(76,.5),(74,1),(72,.5),(70,.5),(69,1)],.060,.2)
x=17.45;roto(x,[(62,69,74,78),(64,71,76,79)],[(0,1,2,3),(3,1,2,0)],.030,'c',.5,.5);nota('a',55,x,1.7,.044)
# 5 menos aire: la secuencia sube de grado en grado y se acelera
x=frase('p',19.5,[(66,.5),(69,.5),(71,1)],.070,-.2);x=frase('p',x,[(67,.5),(71,.5),(74,1)],.072,.2);x=frase('p',x,[(69,.25),(73,.25),(76,.25),(79,.25),(78,.5),(76,.5)],.074,0);frase('p',x,[(74,.5),(78,.5),(81,1)],.076,.2);bajo(19.5,[47,52,45,50],.062)
# 6 pregunta: dominante sin resolver
nota('a',57,24.1,1.3,.046,-.2);nota('a',61,24.15,1.25,.040,.2);nota('a',67,24.2,1.2,.036)
# 7 Guadalajara: el tema en terceras paralelas, compás de tres
x=25.45
for ac,ml in (((50,66,69),[(78,1),(76,.5),(74,1.5)]),((55,67,71),[(79,1),(78,.5),(76,1.5)]),((57,64,67),[(76,.5),(78,.5),(79,.5),(81,1.5)])):
    nota('p',ac[0],x,1.2,.070);[nota('p',m,x+B*1,.6,.036,.3) for m in ac[1:]];[nota('p',m,x+B*2,.6,.032,-.3) for m in ac[1:]];y=x
    for m,p in ml: nota('p',m,y,p*B,.064,-.15);nota('p',m-(3 if m in (79,76) else 4),y+.012,p*B,.044,.2);y+=p*B
    x+=3*B*.93
# 8 costa: campanas abiertas, vuelve la nota alta del mar
frase('c',30.35,[(74,.5),(78,.5),(76,.5),(81,.5)],.030,-.3);frase('p',31.6,[(81,.5),(78,.5),(76,.5),(78,1.5)],.066,.2);roto(31.4,[(50,57,62,66),(55,62,66,71)],[(0,1,2,3)],.036,'p',.45);bajo(30.3,[43,50,55],.056,2.1)
# 9 mesa: paso lento y redondo en sol; espera que se alarga
x=frase('p',33.95,[(62,.75),(66,.25),(67,.5),(71,.5),(69,1)],.066,-.2);x=frase('p',x,[(67,.5),(66,.5),(64,.5),(62,1.5)],.062,.2);bajo(33.9,[43,48,50,43],.062,2.4)
frase('p',37.2,[(71,.5),(74,.5),(73,1),(71,.5),(69,1.2)],.060,.1)
# 10 presión: bajo cromático que sube, figura cada vez más corta
for k,m in enumerate((45,46,47,48,49)): nota('a',m,39.6+1.25*k,1.27,.060,.1*(-1)**k)
x=39.7
for k,(sq) in enumerate(([(64,.5),(67,.5),(73,1)],[(65,.5),(69,.5),(74,1)],[(67,.5),(71,.5),(76,.5),(74,.5)],[(69,.25),(72,.25),(77,.5),(76,.25),(72,.25)],[(71,.25),(74,.25),(79,.25),(78,.25),(76,.25),(79,.25)],[(73,.25),(76,.25),(79,.25),(82,.25),(81,.75)])): x=frase('p',x,sq,.058+.004*k,.25*(-1)**k)
# 11 Everest: espacio; melodía cantada en cuerdas sobre quintas abiertas
for m,te,d in ((38,46.1,2.6),(50,46.1,2.6),(57,46.2,2.5),(43,48.7,2.6),(55,48.7,2.6),(62,48.8,2.5)): nota('a',m,te,d,.050,(-1)**m*.25)
x=46.5
for m,p in ((69,1),(78,1.5),(76,.5),(74,1),(79,1.5),(78,.5),(74,1.6)): nota('a',m,x,p*B*1.03,.052,-.05);x+=p*B
# 12 regreso y cadencia
x=frase('p',51.45,mA,.084,-.2);x=frase('p',x,sA,.078,.2);x=frase('p',x,[(69,.5),(74,.5),(73,.5),(71,.5),(69,1)],.072,-.1);bajo(51.45,[50,47,43,45,57],.070,2.2)
q0=51.5
for m,p in [(62,2),(66,2),(67,2),(64,2),(61,1.6)]: nota('a',m,q0,p*B*1.05,.038,.25);q0+=p*B*1.08
for k,m in enumerate((38,50,57,62,66,69,74,78)): nota('a' if k<3 else 'p',m,58.13+.035*k,2.3,.056 if k<3 else .076,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(60.6,61.55,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
# mezcla: la voz manda (baja todo lo demás mientras habla)
en=np.sqrt(np.convolve(voz**2,np.ones(2400)/2400,'same')); en=en/np.percentile(en,95); k=np.clip(en*2.2,0,1); w=int(.18*SR); k=np.convolve(k,np.hanning(w)/np.hanning(w).sum(),'same'); du=1-.42*k
rms=np.sqrt(np.mean(voz[np.abs(voz)>.01]**2)); vz=voz*(.115/rms)
mix=vz[:,None]+ (sfx*.95+amb*.9)*du[:,None]+mus*(1-.25*k)[:,None]
mix[:int(.004*SR)]*=np.linspace(0,1,int(.004*SR))[:,None]; f=int(.25*SR); mix[-f:]*=np.linspace(1,0,f)[:,None]
mix.astype(np.float32).tofile('tmp/mezcla.f32'); ((sfx*.95+amb*.9)*du[:,None]+mus*(1-.25*k)[:,None]).astype(np.float32).tofile('tmp/fondo.f32')
def lufs(p):
    r=subprocess.run(['ffmpeg','-nostdin','-hide_banner','-f','f32le','-ar',str(SR),'-ac','2','-i',p,'-af','ebur128=peak=true','-f','null','-'],capture_output=True,text=True).stderr.split('Summary:')[1]; return [l.strip() for l in r.splitlines() if 'I:' in l or 'Peak:' in l]
I=float(lufs('tmp/mezcla.f32')[0].split()[1]); g=OBJ-I
subprocess.run(['ffmpeg','-nostdin','-y','-loglevel','error','-f','f32le','-ar',str(SR),'-ac','2','-i','tmp/mezcla.f32','-af',f'volume={g}dB,aresample=192000,alimiter=limit=0.84:attack=3:release=60:level=false,aresample={SR}','-c:a','pcm_s24le','salida/mezcla.wav'],check=True)
r=subprocess.run(['ffmpeg','-nostdin','-hide_banner','-i','salida/mezcla.wav','-af','ebur128=peak=true','-f','null','-'],capture_output=True,text=True).stderr.split('Summary:')[1]; print('ganancia',round(g,2),[l.strip() for l in r.splitlines() if 'I:' in l or 'Peak:' in l or 'LRA:' in l]); print('fondo solo',lufs('tmp/fondo.f32'))
