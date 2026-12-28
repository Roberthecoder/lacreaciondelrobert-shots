# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=3152/48; N=int(SR*DUR); rng=np.random.default_rng(2016); t=np.arange(N)/SR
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
coc=ruido(80,500);aire=ruido(250,1800);agua=ruido(90,900);chorro=ruido(350,4200);hiss=ruido(2500,9000)
giro=.5+.5*np.sin(2*np.pi*1.75/(2*np.pi)*3*t) # tres paletas por vuelta: el agua golpea al ritmo del tambor
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.055*np.roll(agua,c*777)*(env(-1,5.4)+.8*env(59.3,62.6,.4,1.6))*(.45+.75*giro)*d+.016*np.roll(hiss,c*99)*(env(-1,5.2)+env(59.3,62.4))*giro
    amb[:,c]+=.030*np.roll(agua,c*300)*env(5.3,10.5)*d+.006*aire*env(10.4,15.6)*d
    amb[:,c]+=.040*np.roll(chorro,c*431)*env(15.55,17.75,.3,.3)+.030*np.roll(agua,c*900)*env(15.55,17.9)
    amb[:,c]+=.016*aire*env(17.8,21.4)*d+.030*np.roll(agua,c*601)*env(21.2,31.0)*d+.030*np.roll(chorro,c*77)*env(23.6,26.9,.8,.6)*d
    amb[:,c]+=.018*aire*env(31.1,33.4)+.030*coc*env(31.1,33.4)+.008*coc*env(33.3,45.1)*d+.007*aire*env(38,45.1)
    amb[:,c]+=.030*np.roll(agua,c*777)*(env(45.1,49.2)+2.0*env(49.2,51))*(.5+.6*giro)*d+.026*np.roll(chorro,c*431)*env(51,56.3)*d+.020*np.roll(aire,c*50)*env(56.3,59.4)*d
# ---- efectos en el cuadro
pon(sfx,golpe(62,.6,7,.5),0,.18);gota(420,.10,.05)
for i in range(3): te=1.15+1.2*i; pon(sfx,golpe(74-6*i,.42,9,.6),te,.10,(-1)**i*.3);gota(380+90*i,.05,te+.07,(-1)**i*.4)
cruj(2.9,5.2,60,.014,1500,6000);soplo(3.0,5.6,260,2100,.055,.85)
for i in range(110): x=(i/110)**.6; pon(sfx,ping([1318.5,1568,1760,1975.5,2349.3][int(rng.random()*5)],.18),5.4+4.0*x,.004+.007*x,rng.uniform(-.8,.8))
pon(sfx,golpe(110,.4,9,.3),7.85,.12);pon(sfx,ping(659.3,1.2),7.87,.030)
pon(sfx,golpe(900,.06,90,.8),10.75,.07);_=[pon(sfx,golpe(2400,.02,240,.4),11.05+.11*i,.020,-.5+.07*i) for i in range(14)]
soplo(12.4,14.4,300,3600,.075,.8);pon(sfx,ping(987.8,1.4),14.2,.030)
pon(sfx,golpe(90,.4,10,.7),15.62,.15)
for i in range(34): gota(240+420*rng.random(),.030,15.75+1.95*rng.random(),rng.uniform(-.6,.6))
soplo(16.9,18.1,1200,140,.080,.7);soplo(17.9,19.4,300,800,.030);pon(sfx,ping(329.6,1.4),18.15,.030)
soplo(20.2,21.6,700,180,.050,.6);gota(200,.18,21.3)
for i in range(26): gota(330-6*i+60*rng.random(),.022,21.6+.075*i,rng.uniform(-.5,.5))
pon(sfx,golpe(130,.3,12,.4),21.75,.10);soplo(23.1,24.8,300,1500,.040,.7);pon(sfx,golpe(98,.4,9,.3),24.75,.10)
for i in range(30): gota(700+800*rng.random(),.016,24.0+2.8*rng.random(),rng.uniform(-.2,.8))
soplo(26.5,28.4,900,120,.060,.7);pon(sfx,ping(466.2,1.0),28.25,.028);cruj(28.4,30.6,40,.016,200,900)
pon(sfx,golpe(70,.5,8,.6),31.05,.15);mo=np.sin(2*np.pi*(46+3*np.sin(2*np.pi*.4*t))*t+.8*np.sin(2*np.pi*23*t));sfx+=(.030*mo*env(31.1,33.4))[:,None]
for i in range(60): pon(sfx,golpe(120+160*rng.random(),.07,50,1.4),31.2+2.1*rng.random(),.030,rng.uniform(-.7,.7))
soplo(33.0,33.7,900,250,.040)
for i in range(10): te=33.9+2.1*(.075*i+.10); gota(300+34*i,.075,te,(-1)**i*.45)
pon(sfx,golpe(900,.05,120,.6),35.75,.05)
for i,(te,f) in enumerate(((38.55,196),(38.75,246.9),(38.95,329.6))): pon(sfx,golpe(f,.16,26,.4),te,.08,(i-1)*.5)
cruj(38.6,41.5,110,.010,2500,8000)
for te,f,pa in ((40.2,493.9,-.5),(40.9,392,0),(42.9,329.6,.5)): pon(sfx,ping(f,1.3),te,.034,pa)
for i in range(3): pon(sfx,golpe(620-90*i,.10,45,.6),42.5+.03*i,.060,(i-1)*.5)
for te in (46.38,46.60,46.82,47.02,47.22,47.43): pon(sfx,golpe(1500,.04,170,.7),te,.075,-.35 if te<46.9 else .35)
for i in range(6): pon(sfx,golpe(105+12*i,.2,18,.9),47.8+.14*i,.07,(-1)**i*.4)
for te in (49.0,49.2,49.4,49.62): pon(sfx,golpe(1300,.04,170,.7),te,.070,.35)
soplo(49.2,50.8,200,1400,.070,.7);cruj(49.6,50.9,60,.014,1800,6000)
pon(sfx,golpe(85,.4,10,.5),51.0,.11);soplo(51.0,52.0,1600,400,.045,.3);cruj(51.7,55.5,150,.013,1200,5000)
for i,f in enumerate((329.6,415.3,493.9,659.3)): pon(sfx,ping(f,1.5),54.6+.05*i,.028,(-1)**i*.3)
for i in range(6): pon(sfx,golpe(150 if i%2 else 135,.10,40,1.3),56.35+.604*i,.050,(-1)**i*.25)
cruj(56.4,59.2,60,.010,3000,9000)
soplo(58.9,59.7,900,200,.060,.5);pon(sfx,golpe(62,.6,7,.5),59.45,.15)
for i in range(22): gota(420-10*i+80*rng.random(),.030,60.9+.075*i,rng.uniform(-.5,.5))
soplo(61.2,63.2,900,110,.050,.4)
for k,f in enumerate((164.8,329.6,493.9,659.3,830.6)): pon(sfx,ping(f,3.0,.03),62.5+.03*k,.042,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),63.12,.05)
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
mot=[(64,.5),(67,.5),(71,1),(69,.5),(67,.5),(66,1)];resp=[(67,.5),(71,.5),(76,1),(74,.5),(71,.5),(73,1)];sec=[(71,.5),(69,.5),(66,1),(69,.5),(67,.5),(64,1)];cad=[(66,.5),(69,.5),(67,.5),(66,.5),(64,2)]
def bajo(t0,notas,v=.10,paso=2):
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v,(-.15 if i%2 else .15))
# 1 tambor: tres notas por vuelta, como las paletas; el tema asoma entero en la segunda frase
for i,m in enumerate((52,59,55, 52,59,57, 50,57,54, 52,59,64)): nota('p',m,.05+i*.4,.5,.060,(-1)**i*.35)
x=frase('p',2.4,mot,.070,.2);bajo(0,[40,40,38,40],.055)
# 2 malla: el arpegio se llena de notas igual que el agua de fibras
ac=[(52,59,64,67),(48,55,64,67),(50,57,62,66),(47,54,63,66)]
for k in range(8): nota('c',ac[k//4%4][(0,2,1,3)[k%4]]+12,5.4+k*.3,.6,.035,(-1)**k*.4)
for k in range(16): nota('p',ac[2+k//8][(3,1,2,0,2,3,1,0)[k%8]]+12,7.8+k*.15,.4,.030+.001*k,(-1)**k*.5)
bajo(5.4,[40,36,38,35],.060)
# 3 fibra: notas largas y altas, casi vacío
for m,p,te in ((76,2.2,10.6),(74,1.1,12.0),(79,2.4,12.7),(78,1.8,14.2)): nota('a',m,te,p,.032,.2)
frase('c',10.8,[(71,1),(76,.5),(74,1.5),(71,1)],.034,-.3);nota('a',52,12.7,2.6,.05)
# 4 coladera: el tema se va de cabeza al drenaje
frase('p',15.7,[(76,.33),(74,.33),(71,.34),(69,.33),(67,.33),(66,.34),(64,.5),(59,.5),(52,1)],.075,0)
# 5 planta: tema en cuerda frotada con bajo que camina
x=frase('a',18.0,mot,.052,-.2);x=frase('a',x,resp,.052,.2);bajo(18.0,[40,43,45,42,48,47,45,47],.062)
x=frase('p',23.4,[(76,.5),(74,.5),(71,1),(74,.5),(71,.5),(69,1)],.058,.35);frase('a',x,[(67,1),(66,1.2)],.05)
# 6 pregunta: queda en el aire
for m,te,pa in ((59,27.1,-.3),(65,27.5,.3),(64,28.3,0),(70,28.7,.2)): nota('p',m,te,1.6,.060,pa)
# 7 lodo y campo: tema grave; luego una nota por cada microplástico (la décima, distinta)
x=frase('a',29.7,[(52,.5),(55,.5),(59,1),(57,.5),(55,.5),(54,1)],.075,-.1);frase('a',x+.1,[(55,.5),(54,.5),(52,1.4)],.07,.1);bajo(29.7,[40,36,35],.05)
for i,m in enumerate((64,67,71,69,67,66,64,67,71,70)): nota('c' if i<9 else 'p',m+12,33.9+2.1*(.075*i+.10),.7,.036 if i<9 else .06,(-1)**i*.4)
bajo(33.6,[40,38,36,35],.050)
# 8 Plymouth: tres voces, cada una más baja y más callada, como los frascos
frase('p',38.4,[(71,.5),(74,.5),(76,1),(74,1)],.070,-.5);frase('p',40.3,[(67,.5),(69,.5),(71,1),(69,1)],.055,0);frase('p',42.6,[(59,.5),(62,.5),(64,1),(62,.5),(59,1)],.045,.5);bajo(38.4,[40,43,45,38,47,40],.052)
# 9 qué ayuda: pasa a mi mayor
ma=[(64,.5),(68,.5),(71,1),(69,.5),(68,.5),(66,1)]
x=frase('p',45.4,ma,.072,-.25);x=frase('p',x,[(68,.5),(71,.5),(76,1)],.07,.25);bajo(45.4,[40,45,47],.060);frase('p',49.1,[(75,.33),(74,.33),(73,.34),(72,.33),(71,.33),(70,.34),(69,1)],.055,.2)
# 10 filtro: el tema en mayor, frotado, con eco de campanitas
x=frase('a',51.1,ma,.052,-.2);frase('a',x,[(68,.5),(71,.5),(76,1),(75,.5),(71,.5),(76,1.4)],.054,.1);bajo(51.1,[40,45,42,47],.058)
for i,m in enumerate((80,83,88,83,85,80,83,76)): nota('c',m,52.0+i*.45,.6,.020,(-1)**i*.5)
# 11 puesto: vuelve a menor, a solas y al paso de quien camina
frase('p',56.4,[(64,1),(67,1),(71,1),(69,1)],.062,.1);nota('a',52,56.4,2.8,.045)
# 12 regreso y cadencia
x=frase('p',59.4,mot,.078,-.1);x=frase('p',x,cad[:2],.074,.1);bajo(59.4,[40,38,35],.070,1.7)
for k,m in enumerate((40,52,59,64,68,71,76)): nota('a' if k<4 else 'p',m,62.45+.02*k,2.5,.055 if k<4 else .07,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(64.7,65.6,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
