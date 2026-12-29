# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=3056/48; N=round(SR*DUR); rng=np.random.default_rng(1986); t=np.arange(N)/SR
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
# ---- ambientes por lugar
hueco=ruido(70,420);aire=ruido(250,1800);agua=ruido(90,700);viento=ruido(140,1000);maq=ruido(180,700)
raf=.55+.45*np.sin(2*np.pi*.13*t+.6)*np.sin(2*np.pi*.047*t+2)
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.026*np.roll(hueco,c*911)*(env(-1,5.8)+env(12.8,17.1)+env(55.2,80))*d+.036*np.roll(viento,c*555)*env(5.8,9.9)*raf*d+.012*maq*(env(9.9,12.8)+env(17.1,21)+env(27.9,42.1))*d
    amb[:,c]+=.036*np.roll(agua,c*777)*env(21,27.9)*d+.014*aire*env(42.1,49)*d+.016*np.roll(maq,c*333)*env(49,55.2)*d
# ---- contador Geiger: clics al azar, más seguidos donde hay más radiación (una sola clase de sonido en todo el video)
def geiger(t0,t1,r0,r1,g,pan=0.):
    x=t0
    while x<t1:
        r=r0*(r1/r0)**((x-t0)/(t1-t0)); x+=rng.exponential(1/r)
        if x>=t1: break
        m=int(.006*SR);q=np.arange(m)/SR;pon(sfx,(np.sin(2*np.pi*2300*q)+.6*np.sin(2*np.pi*3900*q)+.5*rng.standard_normal(m))*np.exp(-q*900),x,g*(.6+.4*rng.random()),np.clip(pan+rng.uniform(-.35,.35),-1,1))
def paso(t0,g,pan=0): pon(sfx,golpe(105,.14,30,.5),t0,g,pan);cruj(t0,t0+.10,7,g*.5,900,3500,pan)
# gancho: linterna que se enciende, mancha que crece, acercamiento, regreso al cuarto
pon(sfx,golpe(900,.05,140,.7),.02,.16);cruj(.15,2.6,110,.022,1200,5000);soplo(.95,2.6,350,1900,.060,.7);cruj(2.0,3.3,70,.020,3000,8000);soplo(2.95,5.1,1700,220,.060,.4);pon(sfx,golpe(52,1.3,3,.1),4.42,.17);geiger(3.3,5.8,3,6,.050)
# edificio y pasos
soplo(5.6,8.6,250,900,.050,.7)
for i in range(9): paso(6.75+i*.51-(.0 if i%2 else .03),.045+.055*ss(6.4,8.6,6.7+i*.51),(-1)**i*.2)
pon(sfx,golpe(66,.8,5,.2),9.35,.12)
# 37 cajas: una nota por caja, sube por la escala y termina en el último número dicho
esc=[293.7,349.2,392,440,523.3,587.3,698.5,784,880,1046.5]
for i in range(37): pon(sfx,ping(esc[min(9,int(i/3.8))]*(1 if i%2 else 1.5),.35),9.95+1.75*(i/36)**.85,.016+.012*rng.random(),rng.uniform(-.7,.7))
pon(sfx,ping(587.3,1.4,.004),11.35,.050)
# muro: el contador se acelera
soplo(12.7,16.4,250,1100,.040,.75);geiger(12.9,15.0,4,26,.050,-.1);geiger(15.0,17.1,26,60,.050,.25);cruj(14.4,16.8,90,.020,800,3500,.2)
# piel
pon(sfx,golpe(420,.10,45,.4),17.15,.07);soplo(19.7,20.95,500,1500,.045);gota(420,.10,19.95,.3);gota(560,.09,20.3,.35);gota(700,.08,20.65,.4)
# microscopio y pared
soplo(20.8,22.4,1500,240,.060,.4)
for i in range(7): gota(480+90*i,.035,21.15+i*.18,(-1)**i*.5)
soplo(22.3,24.0,300,1100,.040);cruj(22.55,23.5,60,.030,350,1400);pon(sfx,golpe(130,.35,12,.3),23.55,.12)
def choque(x,g,pan): pon(sfx,ping(1244.5*2**(rng.integers(0,5)/12),.22,.001,((1,1),(2.4,.4))),x,g,pan)
x=24.0
while x<27.9: x+=rng.exponential(.16); choque(x,.012+.012*rng.random(),rng.uniform(-.7,.7))
pon(sfx,ping(440,1.4,.05),26.85,.035,-.2);pon(sfx,ping(622.3,1.6,.05),27.1,.030,.2)
# laboratorio: se abre el blindaje, sale la fuente
geiger(28.0,30.9,1.2,2,.055,.3);cruj(30.9,31.4,45,.040,300,1300,.3);pon(sfx,golpe(84,.6,7,.4),30.9,.16,.3);soplo(30.9,32.1,300,1500,.060);geiger(31.1,32.6,3,70,.045,.1);geiger(32.6,37.0,70,55,.030,.1)
for i in range(6): gota(330*2**(i/6),.040,34.6+i*.34,-.4)
cruj(34.4,36.8,80,.018,700,3000,-.4)
# colonias: 12 a la izquierda, 30 a la derecha
pon(sfx,golpe(74,.7,6,.3),36.95,.14)
def az(i,k): return azar(i,k)
for n,s,a,b,pan in ((12,41,37.6,39.9,-.55),(30,47,37.6,40.6,.55)):
    for i in range(n): gota(420+60*(i%7),.030,a+(b-a)*az(i,s+2)+.08,pan)
geiger(37.0,42.1,35,35,.022,.5)
# hipótesis: luz sobre la planta, pregunta, y se apaga
soplo(43.7,45.4,500,2600,.045,.7);[pon(sfx,ping(f,1.3,.02),44.72+.09*k,.022,-.4) for k,f in enumerate((587.3,740,880,1174.7))];cruj(44.7,46.4,40,.018,1200,4200,-.4);geiger(42.1,47.7,22,14,.022,.4)
q=np.arange(int(1.0*SR))/SR;pon(sfx,np.sin(2*np.pi*np.cumsum(523.3*(.5)**ss(0,1,q))/SR)*np.sin(np.pi*q)**2,47.75,.050,.2)
# Estación y sensores
soplo(48.7,51.8,180,620,.055,.6);[pon(sfx,ping(f,2.2,.08),49.25+.16*k,.020,(-1)**k*.6) for k,f in enumerate((440,659.3,987.8))]
for i in range(9): pon(sfx,ping(1318.5,.09,.003,((1,1),)),51.95+i*.36,.022,-.5 if i%2 else .5)
geiger(51.8,55.2,16,16,.026,0)
# regreso
soplo(55.0,57.4,300,1500,.050,.7);geiger(55.2,57.9,5,8,.035);cruj(56.4,58.6,70,.018,2500,8000)
x=57.95
while x<61.5: x+=rng.exponential(.15); choque(x,.014+.012*rng.random(),rng.uniform(-.6,.6))
pon(sfx,golpe(62,1.0,4,.2),58.47,.17)
for k,f in enumerate((146.8,293.7,440,587.3,698.5)): pon(sfx,ping(f,2.8,.03),60.15+.03*k,.040,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),60.87,.05)
# ---- música: tema propio en re dórico (motivo, respuesta, secuencia, cadencia), 96 pulsos por minuto; cada lugar con su textura
from collections import defaultdict
B=.625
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
mot=[(62,1),(69,.5),(67,.5),(64,.5),(65,1.5)];resp=[(69,1),(76,.5),(74,.5),(71,.5),(72,1.5)];sec=[(67,.5),(74,1),(72,.5),(69,.5),(71,1.5)];cad=[(65,.5),(64,.5),(60,.5),(64,.5),(62,2)]
def bajo(t0,notas,v=.10,paso=2):
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v,(-.15 if i%2 else .15))
def quieb(t0,ac,v,n=6,ins='c'): # arpegio que cambia de orden en cada acorde
    P=((0,2,1,3,2,1),(1,3,0,2,3,1),(0,1,3,2,0,2))
    x=t0
    for j,a in enumerate(ac):
        for k in range(n): nota(ins,a[P[j%3][k%6]],x,B*.9,v*(1.15 if k==0 else .85),(-1)**k*.4);x+=B*.5
    return x
Dm=(50,57,65,69);G=(55,59,62,71);C=(48,55,64,67);Am=(45,57,60,64);F=(53,57,60,69);Bb=(46,58,62,65);E7=(52,56,62,71)
# 1 la mancha: tema solo, con sombra grave
nota('a',38,.02,3.0,.070);frase('p',.35,mot,.075,-.2);frase('p',3.1,[(69,.5),(68,.5),(62,1.5)],.065,.25);nota('a',41,3.0,2.6,.070,.2)
# 2 el edificio: marcha a paso de quienes entran
bajo(5.8,[38,41,43],.085);x=frase('a',5.9,mot,.050,-.2);frase('a',x,[(69,.5),(67,.5),(65,.5)],.045,.2)
# 3 las 37: arpegios
bajo(9.85,[41,36,43],.060,1.6);quieb(9.9,[F,C],.030,4)
# 4 el muro: secuencia que sube
bajo(12.75,[38,39,41,43],.080,1.7);x=frase('p',12.9,sec,.065,-.3);frase('p',x,[(71,.5),(74,.5),(77,1.5)],.070,.3)
# 5 la piel: respuesta cálida
x=frase('a',17.3,resp,.055,.1);bajo(17.2,[45,41,40],.060)
frase('p',17.6,[(0,1),(57,1),(60,1),(64,1)],.045,-.4)
# 6 microscopio y pared; queda la pregunta abierta
quieb(21.0,[Am,F,E7],.032);bajo(21.0,[45,41,40],.055,3);frase('p',24.9,[(64,.5),(68,.5),(71,1),(74,2.2)],.055,.1)
# 7 laboratorio: pulso corto y tema en dos voces
bajo(27.9,[38,43,36,41,38,45,43],.062);x=frase('p',28.0,mot,.060,-.35);x=frase('p',x,resp,.060,.35);x=frase('p',x+.2,sec,.062,-.3);frase('c',x,[(74,.5),(76,.5),(77,.5),(81,1)],.030,.3)
# 8 colonias: canon a dos lados
bajo(37.0,[41,43,45,36],.062);frase('p',37.1,[(65,.5),(69,.5),(72,1),(71,.5),(69,1.5)],.058,-.5);frase('p',38.35,[(72,.5),(76,.5),(79,1),(77,.5),(76,1.5)],.058,.5);frase('c',40.6,[(74,.5),(76,.5),(72,1)],.028,.2)
# 9 la planta y la hipótesis: se ilumina y se queda sin resolver
quieb(42.2,[C,G],.034,6);bajo(42.2,[36,43,45,41],.058,2.3);x=frase('a',44.6,[(67,.5),(71,.5),(74,1),(72,1)],.050,-.2);frase('p',46.7,[(69,.5),(70,.5),(64,1.6)],.055,.2)
# 10 en órbita: cuerda larga
nota('a',50,48.9,3.2,.055,-.3);nota('a',57,48.95,3.1,.045,.3);frase('c',49.2,[(74,1),(81,1),(79,.5),(76,1.5)],.034,.2);bajo(52.0,[43,41],.055,2.4);frase('p',52.1,[(67,.5),(71,.5),(74,1),(72,.5),(71,.5),(69,1)],.050,-.2)
# 11 regreso y cadencia
bajo(55.2,[38,43,41,45],.085);x=frase('p',55.3,mot,.080,-.15);x=frase('p',x,cad[:4],.080,.15)
for k,m in enumerate((38,50,57,62,65,69,76)): nota('a' if k<4 else 'p',m,60.15+.02*k,2.5,.060 if k<4 else .075,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(62.8,63.6,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
