# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=62.0; N=int(SR*DUR); rng=np.random.default_rng(1212); t=np.arange(N)/SR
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
# ---- ambientes
aire=ruido(300,2400);carne=ruido(60,360);sala=ruido(80,420);agua=ruido(120,700)
for c in (0,1):
    d=1+.16*np.sin(2*np.pi*.09*t+c*2.1)
    amb[:,c]+=.009*np.roll(sala,c*99)*(env(-1,4.4)+env(27.6,30.4)+env(32.8,35.0)+env(42.3,53.7)+env(53.8,80))*d
    amb[:,c]+=.022*np.roll(agua,c*333)*(env(4.5,17.4)+env(30.4,32.8)+env(35.0,42.2))*d+.012*np.roll(carne,c*555)*env(4.5,17.4)*d
    amb[:,c]+=.020*np.roll(carne,c*77)*env(17.5,24.3)*d+.006*np.roll(sala,c*31)*env(24.3,27.5)
# ---- efectos en el cuadro
def crac(t0,g,pan=0,tam=1.): # el tronido: chasquido doble y seco (dos picos muy juntos) con cuerpo corto
    for dt,a in ((0,1),(.011,.75),(.026,.35)):
        n=int(.09*SR);q=np.arange(n)/SR;x=rng.standard_normal(n);x=fft_filtro(x,350/tam,4200/tam)
        y=x/np.sqrt(np.mean(x**2))*np.exp(-q*150/tam)*.5+np.sin(2*np.pi*(310/tam)*q)*np.exp(-q*75/tam)+.6*np.sin(2*np.pi*(870/tam)*q)*np.exp(-q*120/tam);pon(sfx,y*np.minimum(1,q/.0004),t0+dt,g*a*.72,pan)
def vidrio(f,t0,g,pan=0,d=.9): pon(sfx,ping(f,d,.004,((1,1),(2.71,.30),(5.2,.10))),t0,g,pan)
def roce(t0,t1,g,f=900): soplo(t0,t1,f,f*1.7,g,.7)
crac(.30,.34,.1);roce(.02,.32,.030)
soplo(1.3,2.1,500,2600,.045,.7);vidrio(1174,1.75,.030,-.2);vidrio(1480,1.86,.024,.2)
soplo(2.4,4.3,240,700,.040,.8);gota(330,.075,3.10,.1);gota(520,.050,3.22,-.1)
soplo(4.3,5.0,900,300,.040)
for i,tt in enumerate((5.6,7.4,9.2)): soplo(tt-.5,tt+.7,260,520,.034,.5);gota(240+30*i,.028,tt,(-1)**i*.4)
pon(sfx,golpe(420,.05,90,.5),5.4,.040);pon(sfx,golpe(620,.05,90,.5),6.5,.036,.3);gota(420,.045,8.2)
cruj(10.2,11.7,12,.010,300,1200);soplo(9.8,11.9,120,260,.060,.92);pon(sfx,golpe(78,.7,6,.08),11.95,.20);soplo(11.8,13.9,700,160,.070,.2)
for i in range(7): gota(520-45*i,.026,12.7+.17*i,(-1)**i*.4)
for i in range(22): pon(sfx,ping(660*2**([0,3,5,7,10,12,15][i%7]/12),.18,.002,((1,1),(3.1,.35))),14.6+2.05*(i/22)**.72,.010+.0006*i,azar(i,3)*1.4-.7)
soplo(15.4,16.78,300,2400,.050,.96);crac(16.79,.52,0,1.35);pon(sfx,golpe(58,1.1,4,.04),16.80,.24);soplo(16.82,17.5,2600,300,.050,.1);gota(190,.080,16.86)
for k in range(9): pon(sfx,golpe(210,.10,34,.25),17.7+.36*k,.026,-.2 if k%2 else .2) # ritmo sordo del aparato
soplo(18.9,21.1,200,420,.035,.7);pon(sfx,golpe(150,.16,24,.4),21.15,.070)
for k in range(8): pon(sfx,golpe(480 if k%2 else 420,.07,50,.3),21.35+.155*k,.026)
cruj(22.4,23.55,16,.016,500,2200,-.1);soplo(22.5,23.6,180,420,.050,.95);crac(23.60,.42,.05,1.1)
pon(sfx,golpe(900,.03,190,.6),24.35,.040);crac(25.35,.13,0,1.2);vidrio(988,25.55,.022,.3);pon(sfx,golpe(700,.03,190,.6),26.32,.034);crac(26.93,.36,0,1.2);vidrio(1318,27.05,.026,.3)
for a in (28.40,29.10,29.62): roce(a,a+.35,.040,700);pon(sfx,golpe(120,.12,30,.3),a+.24,.060) # jala y no truena: solo piel
for i in range(20): gota(300+26*(i%6),.022,30.8+2.0*azar(i,5),azar(i,6)*1.4-.7)
for k in range(20): pon(sfx,golpe(1900 if k%2 else 1500,.025,240,.4),32.95+.08*k,.034,.35) # el minutero corre
vidrio(1568,34.6,.035,.3,1.2)
soplo(36.6,37.8,400,2000,.040,.8)
for i in range(12): pon(sfx,golpe(1300+60*i,.02,260,.3),36.75+.085*i,.016,-.6+.1*i)
crac(40.10,.40,0,1.25);pon(sfx,golpe(66,.8,5,.04),40.10,.16);soplo(40.12,41.0,900,200,.045,.15);gota(260,.030,41.2);crac(41.62,.20,.1,1.25)
for i,(a,g) in enumerate(((45.36,.36),(45.98,.32),(46.52,.30),(46.95,.27),(47.28,.24),(47.54,.21),(47.76,.19),(47.96,.17),(48.14,.15))): crac(a,g,.12*(-1)**i,1+.05*(i%3))
soplo(44.8,48.2,300,900,.035,.9);pon(sfx,golpe(140,.14,30,.4),48.6,.060,-.3);pon(sfx,golpe(150,.14,30,.4),48.72,.055,.3)
for tt,pn in ((49.75,-.4),(50.1,.4)): pon(sfx,golpe(260,.05,70,.5),tt+.3,.030,pn)
vidrio(1174,50.8,.030,-.2);vidrio(1760,50.9,.022,.2);soplo(52.0,52.7,1400,500,.050,.6);pon(sfx,golpe(240,.07,60,.6),52.72,.060)
roce(54.1,54.5,.030);crac(54.50,.40,.1);soplo(55.2,56.0,500,2600,.040,.7);vidrio(1174,55.6,.026,-.2);gota(330,.070,56.75,.1);gota(520,.045,56.87,-.1)
pon(sfx,golpe(1200,.05,150,.6),59.37,.05);pon(sfx,golpe(200,.08,50,.6),58.5,.045)
# ---- música: tema propio (motivo, respuesta, secuencia, cadencia), 104 pulsos por minuto, cada parte con su textura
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
# «Nudillos»: sol mayor que coquetea con sol lidio. El motivo es un tirón: tres notas que se estiran y una pausa seca donde truena (la música calla en cada tronido).
def mar(m,t0,v,pan=0,d=.7): pon(mus,ping(hz(m),d,.002,((1,1),(3.93,.26),(9.6,.06)))*v,t0+rng.uniform(-.006,.008),1,pan) # marimba
def mari(t0,seq,v,pan=0):
    x=t0
    for m,p in seq:
        if m: mar(m,x,v*(1+.14*rng.uniform(-1,1)),pan)
        x+=p*B
    return x
def ac(t0,ms,d,v): [nota('a',m,t0+.04*k,d,v,(-1)**k*.4) for k,m in enumerate(ms)]
# 1 tronido y respuesta: el motivo contesta al hueso
x=mari(.62,[(67,.5),(71,.5),(74,.75),(0,.25),(73,.5),(69,1)],.070,-.2);ac(.75,(43,55,59),2.4,.046)
frase('p',2.35,[(64,.5),(67,.5),(71,.75),(69,.25),(66,1)],.055,.2);nota('a',45,3.1,1.5,.080);nota('c',85,3.15,1.4,.022,.3);nota('c',78,3.5,1.2,.018,-.3)
# 2 por dentro: vals lento que resbala, melodía de chelo sobre marimba en contratiempo
for i,(bs,ch) in enumerate(((43,(62,66,71)),(47,(62,66,69)),(48,(64,67,71)))):
    x=4.75+i*1.62;nota('a',bs,x,1.5,.085,-.1)
    for q,(k,dt) in enumerate(((0,.54),(2,.81),(1,1.08),(2,1.35))): mar(ch[k]+(12 if q==3 and i==1 else 0),x+dt,.040,.35-.2*q)
frase('a',5.0,[(74,1.5),(73,.5),(71,1),(69,.75),(66,.75),(67,1.6)],.044,.2)
# 3 el tirón: sube por semitonos, cada vez más apretado, y se corta
x=9.65;p=.62
for i,m in enumerate((55,56,57,58,59,60)): nota('a',m,x,p*.95,.052+.004*i,-.2);mar(m+12,x+p*.5,.034,.3);mar(m+19,x+p*.75,.026,-.3);x+=p;p*=.84
nota('a',36,11.98,1.9,.120);frase('c',12.35,[(82,.35),(78,.35),(75,.35),(72,.35),(69,.35),(66,.8)],.026,.3);nota('a',52,12.6,1.5,.045,.3)
# 4 el gas se junta: racimo que se cierra hacia una sola nota; silencio y golpe
hi=[(86,14.5),(62,14.72),(83,14.98),(64,15.2),(81,15.4),(66,15.58),(79,15.74),(67,15.89),(76,16.03),(69,16.15),(74,16.26),(71,16.35),(73,16.44),(72,16.52)]
for i,(m,x) in enumerate(hi): mar(m,x,.040+.0015*i,.6*(-1)**i*(1-i/14))
nota('a',50,14.2,2.3,.060);nota('a',51,15.6,1.0,.050,.3);ac(16.98,(31,43,55,62,69),.9,.060)
# 5 el estudio: máquina de precisión, ostinato que cambia de acento cada compás, tema en cuerda pulsada
W=[43,50,55,47,52,59,48,55,60,45,52,57,50,57,62];x=17.75
for i,m in enumerate(W): nota('p',m,x,.5,.066 if i%[3,4,5][i//5] else .084,-.2);mar(m+24-(12 if i%4==2 else 0),x+.18,.024,.35);x+=.325
frase('p',19.0,[(79,.5),(78,.5),(74,1),(76,.5),(73,.5),(71,1)],.052,.25);ac(20.0,(48,59,64),1.9,.032)
for i,m in enumerate((62,63,64,65,66)): nota('a',m,22.55+.2*i,.19,.040+.004*i,.2)
nota('a',38,22.5,1.0,.085);frase('c',24.0,[(74,.35),(78,.35)],.024,-.3)
# 6 el video: dos compases suspendidos
nota('a',52,24.6,2.2,.055,-.2);nota('a',59,24.8,2.0,.040,.3);mari(24.75,[(76,.5),(74,.5),(0,.4)],.040,.2);mari(25.75,[(71,.35),(73,.35)],.036,-.2);ac(27.1,(43,55,62,66),.9,.040)
# 7 la pregunta: el motivo sale chueco, sin su golpe
mari(27.9,[(67,.5),(71,.5),(75,.6)],.052,-.2);mari(28.95,[(66,.5),(70,.5),(74,.5)],.044,.2);nota('p',54,29.9,.8,.060);nota('a',46,28.0,2.2,.055)
# 8 la espera: gotas de campanita que bajan; luego el reloj marca y la armonía gira por terceras
for i,m in enumerate((86,83,79,78,74,71,69,67,66)): nota('c',m,30.5+.255*i,.9,.024-.001*i,(-1)**i*.5)
ac(30.5,(40,55,59),2.3,.042)
for i,m in enumerate((67,71,74,71,66,69,73,69,64,67,71,76)): mar(m,32.9+.16*i,.040,.3-.05*i)
nota('a',48,32.85,1.0,.070);nota('a',45,33.8,1.1,.070);nota('a',62,33.9,1.0,.038,.3)
# 9 el debate: dos voces que se contradicen a la misma distancia (imitación en espejo)
S=[(62,.5),(66,.5),(69,.75),(68,.25),(64,.5),(66,1.0)];y=frase('p',35.15,S,.056,-.35);x=35.15+B
for m,q in S: nota('c',136-m,x,q*B,.026,.4);x+=q*B
S2=[(71,.5),(69,.5),(66,.75),(67,.25),(71,.5),(74,1.0)];frase('p',37.85,S2,.054,-.35);x=37.85+B*.75
for m,q in S2[:5]: nota('c',148-m,x,q*B,.024,.4);x+=q*B
for i,(m,d) in enumerate(((50,1.6),(47,1.3),(45,1.5),(42,1.0))): nota('a',m,35.05+[0,1.35,2.75,3.95][i],d,.066,.1)
ac(40.35,(43,54,61),1.1,.040);mari(41.75,[(73,.35),(74,.6)],.034,.3)
# 10 el médico: paseo de contrabajo; los tronidos son la batería y todo se apura
frase('p',42.6,[(67,.35),(70,.35),(74,.9)],.050,.2);bj=[43,46,48,49,50,53,55,58,60,61,62,65,67];x=44.05;p=.50
for i,m in enumerate(bj):
    nota('p',m,x,.5,.076,-.2)
    if i%2: mar(m+19,x+p*.5,.028,.35)
    x+=p;p*=.935
frase('p',44.3,[(74,.35),(73,.35),(70,.5),(67,.7)],.048,.3)
# 11 las dos manos: la misma melodía a dos voces iguales (décimas), sin diferencia entre una y otra
S=[(67,.75),(71,.25),(74,1),(73,.5),(71,.5),(69,1)];frase('p',48.9,S,.056,-.45);frase('p',48.9,[(m-15 if m in(74,67,71) else m-16,q) for m,q in S],.056,.45);ac(48.85,(43,59),1.5,.040);ac(50.75,(48,57,64),1.2,.044)
for i,m in enumerate((67,74,79,78,83,86)): mar(m,51.95+.13*i,.044,-.4+.16*i) # redoble del premio
ac(52.75,(38,50,57,66,72),1.0,.044)
# 12 regreso y cadencia
x=mari(54.75,[(67,.5),(71,.5),(74,.75),(0,.25),(76,.5),(73,.5)],.068,-.2);ac(54.8,(43,55,62),1.9,.046);frase('p',x,[(71,.5),(69,.35)],.052,.2);nota('a',45,56.7,.9,.080);nota('a',50,57.6,1.0,.085);frase('p',57.0,[(74,.35),(73,.35),(69,.35),(66,.35)],.050,.25)
for k,m in enumerate((31,43,50,55,59,66,69,74,79,83)): nota('a' if k<5 else 'p',m,58.62+.035*k,2.6,.052 if k<5 else .062,(-1)**k*.3)
mar(91,59.4,.030,.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(61.1,61.95,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
