# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=2954/48; N=int(SR*DUR); rng=np.random.default_rng(7100); t=np.arange(N)/SR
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
    i=max(0,int(t0*SR)); n=min(len(x),N-i)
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
coc=ruido(90,500);aire=ruido(250,1800);agua=ruido(120,1100);chorro=ruido(350,4200);hiss=ruido(2500,9000);hondoR=ruido(50,260)
ola=.5+.5*np.sin(2*np.pi*(1.15/6.283)*t+.6)
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.007*coc*(env(-1,7.5)+env(18,27.6)+env(45.9,56.1))*d+.016*np.roll(aire,c*50)*env(7.4,13)*d+.022*np.roll(agua,c*777)*env(7.4,13)*d
    amb[:,c]+=.012*np.roll(aire,c*90)*env(12.9,18.1)*d+.034*np.roll(chorro,c*431)*env(14.5,18.2,1.0,.4)*d+.010*np.roll(aire,c*31)*env(27.5,30.7)*d
    amb[:,c]+=.018*np.roll(aire,c*300)*env(30.6,36.2)*d+.016*np.roll(agua,c*201)*env(30.6,36.2)*d
    amb[:,c]+=(.050*np.roll(chorro,c*77)*ola+.030*np.roll(aire,c*12))*env(36.0,39.9)*d+.045*np.roll(hondoR,c*600)*env(39.6,46.1)*d+.020*np.roll(agua,c*99)*env(39.6,41.5,.4,1.5)*d
    amb[:,c]+=.020*np.roll(aire,c*50)*env(55.9,61.2)*d
# ---- efectos en el cuadro
def papel(te,g,pan=0.):
    m=int(.07*SR);q=np.arange(m)/SR;x=rng.standard_normal(m);x=x-np.convolve(x,np.ones(9)/9,'same');pon(sfx,x*np.exp(-q*60)*np.minimum(1,q/.002),te,g,pan);pon(sfx,golpe(420,.05,90,.3),te+.004,g*.6,pan)
papel(0,.10)
for i in range(44): papel(.05+3.05*(i/44)**.95,.045+.02*rng.random(),.35+rng.uniform(-.2,.2))
pon(sfx,golpe(120,.4,10,.5),3.2,.10,.3)
cruj(5.4,6.5,150,.020,1800,8000,.3);pon(sfx,golpe(95,.35,12,.6),6.02,.13,.3);papel(6.85,.09,.1)
soplo(7.1,8.2,900,240,.045,.4);mo=np.sin(2*np.pi*58*t+.7*np.sin(2*np.pi*29*t));sfx+=(.012*mo*env(7.6,13.0))[:,None]
for i in range(5): te=7.9+i*5.2/4.3; pon(sfx,golpe(105,.3,14,.9),te,.09,-.3);cruj(te,te+.15,10,.02,300,2500,-.3)
soplo(12.4,13.5,300,1200,.04,.7);cruj(13.0,14.6,40,.007,2500,8000)
for i in range(20): gota(300+330*rng.random(),.024,14.8+2.2*rng.random(),rng.uniform(-.6,.6))
soplo(16.6,18.1,700,160,.045,.6);pon(sfx,ping(233.1,1.3),17.2,.028)
pon(sfx,golpe(66,.6,7,.4),18.2,.13);soplo(20.1,22.0,260,1300,.05,.8)
for i in range(52): papel(21.9+1.85*(i+3)/55.5,.050,-.5+(i%7)/6)
pon(sfx,ping(784,1.2),23.8,.030)
for i in range(15): papel(24.4+.07*i,.05,(i%5-2)*.3)
for i in range(30): papel(25.05+1.85*i/30,.045+.001*i,rng.uniform(-.15,.15))
pon(sfx,golpe(60,.8,6,.4),26.95,.20);pon(sfx,ping(311.1,1.3),26.97,.030)
soplo(27.2,28.4,240,2400,.05,.7)
for i in range(4): te=28.35+.22*i; pon(sfx,ping(1480-130*i,.4),te,.030,(-1)**i*.3);cruj(te,te+.1,8,.015,3000,9000)
n=np.sin(2*np.pi*(740*t+6*np.sin(2*np.pi*3*t)));sfx+=(.0045*n*env(28.9,30.5,.8,.5))[:,None]
soplo(30.3,31.2,1200,300,.04,.4)
for k,(f0,te) in enumerate(((329.6,30.75),(261.6,31.45),(293.7,32.15),(196,32.85))): pon(sfx,ping(f0,2.6,.006,((1,1),(2.0,.5),(2.4,.35),(3.0,.2),(4.5,.12))),te,.032,.25)
for i in range(131):
    if i%2==0: papel(31.2+3.8*(i+3)/134.5,.036,-.5+(i%10)/9)
pon(sfx,ping(659.3,1.2),35.05,.030)
soplo(35.8,37.6,300,1100,.075,.5)
for te in (36.25,37.9,38.6): cruj(te,te+.35,40,.022,1500,7000)
for te in (37.45,39.0): pon(sfx,golpe(180,.12,40,1.2),te,.05)
soplo(39.2,40.2,1600,200,.09,.4)
for i in range(16): gota(260+500*rng.random(),.030,39.6+1.6*rng.random(),rng.uniform(-.6,.6))
q=np.clip((t-40.5)/3.4,0,1);ph=2*np.pi*np.cumsum(118*(.46)**q)/SR;sfx+=(.030*np.sin(ph)*env(40.6,44.1,1.0,.5))[:,None]
for te in (42.9,44.9): pon(sfx,ping(1046.5,1.8,.004,((1,1),)),te,.022,.3);pon(sfx,ping(1046.5,1.5,.004,((1,1),)),te+.4,.008,-.3)
pon(sfx,golpe(800,.05,120,.4),43.45,.05,.3);pon(sfx,golpe(52,.9,5,.5),44.6,.14)
soplo(45.6,46.4,300,1300,.04,.6)
for t0,sl in ((46.35,1.),(48.45,.55),(49.35,.55)):
    for i in range(4): pon(sfx,golpe(120+22*i,.18,22,.9),t0+(.45+.16*i)*sl,.10,-.25);cruj(t0+(.4+.16*i)*sl,t0+(.55+.16*i)*sl,10,.010,1200,5000,-.25)
    papel(t0+1.15*sl,.10,.35)
soplo(49.8,51.2,900,260,.045,.5);pon(sfx,golpe(150,.2,20,1.2),51.62,.12,.1);cruj(51.6,52.0,50,.022,1800,7000)
pon(sfx,golpe(70,.5,8,.4),53.2,.11);soplo(55.4,56.5,260,1200,.05,.7)
for i in range(8): pon(sfx,golpe(150 if i%2 else 132,.10,40,1.2),56.0+.6283*i,.050,(-1)**i*.2)
for k,f0 in enumerate((174.6,349.2,523.3,698.5,880)): pon(sfx,ping(f0,3.0,.03),58.5+.03*k,.040,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),59.17,.05)
# ---- música: tema propio en fa mayor / re menor (pregunta, respuesta, secuencia, cadencia), pasos de compra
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
mot=[(69,.5),(72,.5),(77,1),(76,.5),(72,.5),(74,1)];resp=[(74,.5),(70,.5),(67,1),(69,.5),(70,.5),(72,1)];sec=[(70,.5),(74,.5),(79,1),(77,.5),(74,.5),(76,1)];cad=[(77,.5),(76,.5),(72,.5),(74,.5),(69,1),(65,2)]
men=[(62,.5),(65,.5),(69,1),(68,.5),(65,.5),(62,1)]
def bajo(t0,notas,v=.10,paso=2):
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v,(-.15 if i%2 else .15))

# 1 mesa: el tema sube con la torre; cada nota es una compra
for i,m in enumerate((53,60,65,69, 53,60,67,70, 52,60,67,72, 53,60,69,77)): nota('p',m,.05+i*.2,.4,.052,(-1)**i*.35)
x=frase('p',3.4,mot,.070,.2);frase('p',x,[(74,.5),(72,.5),(70,.5),(67,.5)],.058,-.2);bajo(0,[41,41,46,48,41,43],.055)
# 2 muelle: vals corto de cuerda pulsada, con bajo que camina
x=frase('a',7.6,resp,.050,-.2);x=frase('a',x,sec,.050,.2)
for k in range(16): nota('p',((58,62,65),(53,60,65),(55,62,67),(48,58,64))[k//4][(0,1,2,1)[k%4]],7.6+k*.3,.4,.040,(-1)**k*.45)
bajo(7.6,[46,41,43,48],.058)
# 3 algodón: frotado amplio; la contaminación lo oscurece
x=frase('a',13.0,[(77,1),(76,.5),(74,.5),(72,1.5),(69,.5)],.050,.15);frase('a',x,[(70,1),(68,.5),(65,1.5)],.05,-.15);bajo(13.0,[41,38,46,37],.058)
# 4 pregunta en menor; 52 pasos ligeros
frase('p',18.1,men,.075,0);bajo(18.1,[38,36],.055);nota('a',57,20.2,1.5,.045)
for k in range(12): nota('c',(65,69,72,77,76,72,70,74,77,81,79,77)[k]+(0),21.9+k*.155,.4,.030,(-1)**k*.45)
frase('p',23.8,[(77,.5),(72,.5),(69,.6)],.06,.2);bajo(21.9,[46,48],.050)
# 5 pilas: escalera cromática que se dispara
for k in range(13): nota('p',62+k,24.9+k*.158,.35,.044+.002*k,(-1)**k*.3)
bajo(24.6,[38,37],.06);nota('a',50,27.0,1.3,.055)
# 6 ozono: vidrio, casi vacío, y se le caen notas
for m,te,p in ((81,27.6,1.4),(77,28.5,1.2),(75,29.3,1.0),(68,30.0,1.0)): nota('a',m,te,p,.028,.2)
frase('c',27.8,[(89,.5),(86,.5),(82,.5),(80,.5),(77,1),(74,1)],.026,-.3);nota('a',46,27.7,2.6,.045)
# 7 Reino Unido: marcha tranquila en contrapunto
x=frase('p',31.0,mot,.060,-.3);x=frase('p',x,resp,.058,.3);frase('a',32.2,[(65,2),(62,2),(64,2)],.036,.1);bajo(31.0,[41,46,43,48],.056)
# 8 playa y fosa: el tema en menor baja de octava en octava
frase('p',36.3,men,.066,.1);frase('p',38.8,[(69,.5),(65,.5),(62,1)],.055,-.1);bajo(36.3,[38,34,33],.055)
frase('a',40.2,[(62,1),(57,1),(53,1),(50,1.4)],.058,0);frase('a',42.9,[(50,1),(45,1),(38,2.6)],.062,0);frase('c',44.7,[(74,.6),(69,.6),(65,1)],.022,.4)
# 9 cocina: regresa en mayor, saltarín
x=frase('p',46.1,mot,.072,-.25);x=frase('p',x,sec,.070,.25);x=frase('p',x,resp,.066,-.1);bajo(46.1,[41,46,43,48,41,46],.058)
for k in range(10): nota('c',(84,81,77,81,82,79,76,79,81,77)[k],48.4+k*.3,.5,.018,(-1)**k*.5)
# 10 regreso, salida a la calle y cadencia
x=frase('p',53.2,mot,.074,.1);frase('a',x,[(74,1),(70,.5),(72,1.4)],.048,-.1);bajo(53.2,[41,43],.062)
x=frase('p',56.0,cad,.076,0);frase('a',56.0,[(65,2),(64,2)],.034,.3);bajo(56.0,[46,48],.062)
for k,m in enumerate((41,53,60,65,69,72,77)): nota('a' if k<4 else 'p',m,58.45+.02*k,2.3,.052 if k<4 else .07,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(60.6,61.5,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
