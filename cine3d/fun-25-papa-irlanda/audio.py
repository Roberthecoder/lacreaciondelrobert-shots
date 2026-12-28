# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=72.4; N=int(SR*DUR); rng=np.random.default_rng(1845); t=np.arange(N)/SR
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
coc=ruido(80,500);aire=ruido(250,1800);agua=ruido(90,700);hiss=ruido(2500,9000);viento=ruido(120,900);mar=ruido(150,2200)
raf=.55+.45*np.sin(2*np.pi*.11*t+.6)*np.sin(2*np.pi*.043*t+2)
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.014*coc*(env(-1,6.4)+env(62.7,80))*d+.018*aire*env(6.4,11.3)*raf*d+.016*aire*env(11.3,15.1)*d
    amb[:,c]+=.050*np.roll(agua,c*777)*(env(15.1,20)+.5*env(20,24.3)+.55*env(29.3,34.7))*d
    amb[:,c]+=.050*np.roll(viento,c*555)*env(34.7,43.8,.6,.8)*raf*d*(1+.8*ss(37,40,t))+.028*np.roll(mar,c*333)*env(41,43.8,1.2,.8)*(.6+.4*np.sin(2*np.pi*.21*t))
    amb[:,c]+=.010*coc*env(43.8,51)+.022*aire*env(51,62.8)*.6*d
# ---- efectos en el cuadro
cruj(0,3.1,150,.050,500,2600);pon(sfx,golpe(70,.5,8,.5),0,.16);pon(sfx,golpe(95,.35,12,.3),1.70,.11);gota(700,.11,3.08);gota(980,.07,3.26,.3)
soplo(3.6,5.1,300,1100,.040);cruj(4.6,6.2,70,.040,400,2000,.2)
soplo(6.0,6.8,400,2200,.050);cruj(7.8,9.4,60,.022,1500,6000);soplo(9.05,10.05,500,3200,.075,.55);cruj(9.6,10.9,90,.016,3500,9000);soplo(10.0,11.5,250,2600,.055,.85)
esc=[587.3,698.5,880,1046.5,1174.7,1396.9]
for i in range(5): pon(sfx,ping(esc[i]*.5,.7,.02),11.6+i*.27,.030,(-1)**i*.4)
for i in range(6): gota(520+110*i,.050,13.35+i*.17,(-1)**i*.4)
pon(sfx,golpe(300,.12,40,.5),14.36,.10);soplo(14.4,15.2,1400,300,.045);gota(240,.20,15.12);soplo(15.0,15.9,900,150,.070,.2)
for i in range(16): gota(260+260*rng.random(),.028,16.05+i*.075,rng.uniform(-.5,.5))
pon(sfx,golpe(190,.16,30,.4),16.98,.13)
for i in range(10):
    te=17.15 if i==0 else 17.15+.235*i; gota(430*2**([0,3,5,7,10,12,15,17,19,22][i]/12),.075,te+.5,(-1)**i*.35)
for i in range(60): gota(700+900*rng.random(),.010,17.9+2.6*rng.random(),rng.uniform(-.7,.7))
gota(300,.12,20.72);cruj(20.9,22.4,50,.030,300,1200);pon(sfx,golpe(120,.3,14,.3),20.95,.08)
soplo(21.3,24.4,200,2400,.055,.8)
for i in range(70): pon(sfx,ping(esc[int(rng.random()*6)]*2,.25),21.9+2.3*(i/70)**.8,.006+.006*rng.random(),rng.uniform(-.8,.8))
soplo(24.2,26.0,180,700,.040,.6);soplo(26.3,27.3,3200,700,.065,.5);cruj(26.35,27.3,60,.030,1500,6000);pon(sfx,ping(440,1.2,.01),27.45,.045,-.4);pon(sfx,ping(659.3,1.6,.01),28.38,.050,.4)
soplo(28.9,29.8,900,200,.045);pon(sfx,ping(587.3,.9),31.95,.030,-.5);pon(sfx,ping(740,.9),32.87,.030,.1);soplo(33.3,34.6,900,250,.045,.3);pon(sfx,ping(293.7,1.2),33.75,.030,.6)
soplo(36.3,40.2,160,520,.090,.75);cruj(36.8,40.2,150,.028,300,1800);pon(sfx,golpe(48,1.4,2.6,.1),40.65,.22);cruj(41.3,43.6,14,.050,180,500,-.4);pon(sfx,golpe(55,1.2,3,.1),42.25,.12)
cruj(43.6,44.4,40,.024,2500,8000);soplo(44.9,46.6,500,3000,.040,.8)
for i in range(18): pon(sfx,ping(880*2**([0,2,3,5,7,10][i%6]/12+i//6*.5),.5),44.95+i*.09,.014,(-1)**i*.4)
q=np.arange(int(1.1*SR))/SR;pon(sfx,np.sin(2*np.pi*np.cumsum(440*(.5)**ss(0,1,q))/SR)*np.sin(np.pi*q/1.1)**2,49.85,.045)
soplo(50.6,52.6,2200,250,.050,.3)
for tt,f in ((54.25,587.3),(54.9,440),(59.0,587.3),(60.85,440)):
    for k,m in enumerate((1,1.5,2)): pon(sfx,ping(f*m,1.8,.02),tt+.05*k,.030,-.35 if f>500 else .35)
for k in range(4): pon(sfx,ping(587.3 if k%2==0 else 440,.8),61.75+k*.3,.022,-.5 if k%2==0 else .5)
soplo(62.4,63.2,600,1800,.045);cruj(65.6,69.0,150,.034,450,2400);soplo(65.2,68.6,200,900,.040,.7)
for k,f in enumerate((146.8,293.7,440,587.3,740)): pon(sfx,ping(f,3.0,.03),69.3+.03*k,.045,(-1)**k*.2)
clic=golpe(1200,.05,150,.6);pon(sfx,clic,69.92,.05)
# ---- Robert 3D: pasos, sorpresa y saludo
def pasos(t0,t1,n,g,pan0,pan1):
    for i in range(n): k=i/max(1,n-1);pon(sfx,golpe(210 if i%2 else 180,.09,45,.5),t0+(t1-t0)*k,g,pan0+(pan1-pan0)*k)
pasos(3.75,4.45,4,.050,0,.1);pon(sfx,ping(880,.35,.01),4.97,.022,.1);pasos(46.65,47.35,4,.040,.7,.4);pasos(66.95,68.6,7,.075,.8,0);soplo(69.0,69.6,700,2200,.020)
# ---- música: tema propio (motivo, respuesta, secuencia, cadencia), 100 pulsos por minuto, cada parte con su textura
from collections import defaultdict
B=.6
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
mot=[(62,.5),(65,.5),(69,1),(67,.5),(65,.5),(64,1)];resp=[(65,.5),(69,.5),(74,1),(72,.5),(69,.5),(70,1)];sec=[(70,.5),(67,.5),(64,1),(69,.5),(65,.5),(62,1)];cad=[(64,.5),(67,.5),(65,.5),(64,.5),(62,2)]
def bajo(t0,notas,v=.10,paso=2):
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v,(-.15 if i%2 else .15))
# 1 cocina: bajo que late y dos notas inquietas
for i in range(10): pon(mus,golpe(55 if i%4 else 73.4,.5,7,.0),i*B,.10)
frase('p',.6,[(62,1),(63,1),(62,.5),(0,.5),(69,1),(68,1),(62,1)],.055,-.3);bajo(3.0,[38,41,45],.07)
# 2 hoja y pelusa: tema en cuerda pulsada
x=6.3;bajo(x,[38,43,41,45,38,46,43],.060)
x=frase('p',6.3,mot,.075,-.2);x=frase('p',x,resp,.075,.2);x=frase('p',x,sec,.075,-.2);x=frase('p',x,[(62,.5),(65,.5),(69,1)],.07,.2)
# 3 agua: arpegio de campanitas, el tema sale en fragmentos
pr=[(50,57,62,65),(46,53,58,65),(53,60,65,69),(48,55,64,67)]
for k in range(16):
    ac=pr[(k//4)%4];pat=(0,2,1,3) if (k//4)%2==0 else (3,1,2,0);n=ac[pat[k%4]]+12;nota('c',n,15.1+k*B/1,.8,.040,(-1)**k*.45)
    if k%4==3: nota('c',n+12,15.1+k*B+B/2,.6,.026,.2)
bajo(15.1,[38,34,41,36],.075,4)
# 4 paredes: dos voces iguales que se separan
x=frase('p',24.5,[(62,.5),(65,.5),(69,1),(67,1)],.065,-.45);frase('p',24.65,[(62,.5),(65,.5),(69,1),(67,1)],.055,.45);frase('p',x+.3,[(65,.5),(64,.5),(61,1.5)],.065,-.45);frase('p',x+.3+1.1,[(69,.5),(71,.5),(74,1.5)],.065,.45);bajo(24.5,[38,41,43,45],.060)
# 5 pregunta y parientes
nota('p',57,29.6,2,.07);nota('p',63,30.0,2,.06,.3);frase('c',31.0,[(62,.5),(65,.5),(69,1),(70,.5),(69,.5),(65,1)],.045,-.2);bajo(31.0,[34,41,38],.060)
# 6 Irlanda: el tema, lento, en cuerda frotada
bajo(34.8,[38,38,34,33,31,33,38],.085,2.1);x=34.9
for m,p in [(62,1),(65,1),(69,2),(67,1),(65,1),(64,2),(65,1),(62,1),(58,1.5),(57,2.6)]: nota('a',m,x,p*B*1.02,.070,.1);x+=p*B
# 7 herbario: cajita de música
frase('c',44.1,mot,.040,-.3);frase('c',46.6,resp,.040,.3);frase('c',49.0,[(70,.5),(67,.5),(64,2)],.032,-.1);bajo(44.1,[38,43,41,33],.050,2.8)
# 8 mapa: el tema en mayor y menor, pregunta y respuesta
ma=[(62,.5),(66,.5),(69,1),(67,.5),(66,.5),(64,1)]
x=frase('p',51.2,mot,.070,-.3);x=frase('p',x,[(69,.5),(72,.5),(76,1),(74,1)],.065,.3);bajo(51.2,[38,41,43,45],.060);frase('p',57.6,ma,.075,-.45);frase('p',60.5,[(57,.5),(61,.5),(64,1),(62,.5),(61,.5),(59,1)],.075,.45);bajo(57.0,[38,43,40,45,45],.060)
# 9 regreso y cadencia
x=frase('p',62.9,mot,.080,-.15);x=frase('p',x,sec,.080,.15);x=frase('p',x,cad[:4],.080);bajo(62.9,[38,43,41,45,38],.085)
for k,m in enumerate((38,50,57,62,66,69,74)): nota('a' if k<4 else 'p',m,69.25+.02*k,2.6,.060 if k<4 else .075,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(71.6,72.35,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
