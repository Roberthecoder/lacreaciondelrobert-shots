# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=63.5; N=int(SR*DUR); rng=np.random.default_rng(1977); t=np.arange(N)/SR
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
coc=ruido(80,500);aire=ruido(250,1800);agua=ruido(90,700);sart=ruido(2200,9500);noc=ruido(3500,5200)
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.013*coc*(env(-1,2.6)+env(18.6,19.6)+env(44.5,53.2)+env(55.9,80))*d+.013*aire*(env(2.4,9.5)+env(11,18.8)+env(23.5,26.7)+env(40.9,44.7)*.7)*d
    amb[:,c]+=.026*np.roll(aire,c*901)*env(9.3,11)*d+.045*np.roll(agua,c*777)*(env(19.4,23.8)*.8+env(26.5,32.4))*d+.020*np.roll(aire,c*333)*env(38.2,41.1)*d
    for a in (11.35,12.75): amb[:,c]+=.010*noc*env(a-.3,a+.3,.3,.3)*(.5+.5*np.sign(np.sin(2*np.pi*23*t+c)))*(.5+.5*np.sin(2*np.pi*4.1*t))
    ch=(.35+.65*np.clip(np.convolve(rng.random(N)<.0012,np.exp(-np.arange(1200)/260.),'same'),0,2)) if c==0 else ch
    amb[:,c]+=np.roll(sart,c*999)*ch*(.012*env(32.6,34.6)+.024*env(34.6,36.4)+.030*env(52.95,56.2)+.006*env(56,59.5))+.030*np.roll(agua,c*444)*env(36.2,38.5)
# ---- efectos en el cuadro
soplo(0,.42,2500,600,.05,.5);cruj(.06,.46,60,.055,700,3600);pon(sfx,golpe(160,.22,22,.7),.46,.26);soplo(.6,1.1,900,3800,.045,.6);cruj(.7,1.5,34,.024,500,2200);pon(sfx,golpe(120,.25,18,.4),1.62,.10,.4)
soplo(2.2,2.9,500,1800,.035)
for i,(a,p) in enumerate(((3.60,-.3),(3.85,.3),(4.40,-.35),(4.62,.35),(4.86,-.1),(5.25,.2))): # latigazo: silbido corto + chasquido suave
    soplo(a-.12,a+.05,900,6500,.085,.85);pon(sfx,golpe(900,.07,70,1.2),a,.11,p);pon(sfx,golpe(150,.16,26,.4),a+.005,.08,p)
soplo(5.4,8.0,1200,220,.040,.4);soplo(9.1,9.8,400,1600,.030)
cruj(9.3,10.6,60,.024,300,1500)
for i in range(8): gota(300*2**([0,3,5,7,10,12,15,17][i]/12),.040,9.4+i*.14,(-1)**i*.4)
for i in range(11): pon(sfx,golpe(1500 if i%2 else 1150,.05,95,.5),10.85+i*.235,.050,(-1)**i*.25)
cruj(12.95,14.2,60,.014,1200,4000);soplo(13.0,14.3,300,1400,.022)
for i in range(12): cruj(15.72+i*.0925,15.77+i*.0925,9,.040,1500,5200,.3)
soplo(17.0,18.6,900,260,.030);soplo(18.7,19.8,260,2600,.060,.85);gota(240,.12,19.42);cruj(19.4,20.2,45,.022,500,2500)
soplo(20.0,20.7,500,3000,.035,.8)
for i in range(14): pon(sfx,ping(784*2**([0,2,4,7,9,12][i%6]/12),.5),20.4+i*.115,.014,(-1)**i*.45)
soplo(21.8,22.5,2600,400,.040,.3);pon(sfx,ping(392,1.4,.02),22.35,.045);pon(sfx,ping(587.3,1.4,.02),22.42,.030,.3)
soplo(23.4,24.0,300,900,.030);soplo(25.7,27.0,1800,200,.060,.7);gota(200,.16,26.75)
for i in range(20): gota(620+420*azar(i,3),.020,27.55+i*.09,rng.uniform(-.6,.2))
for k in range(8): pon(sfx,golpe(62,.24,12),26.95+.72*k,.085+.055*(k>2));pon(sfx,golpe(50,.22,13),27.16+.72*k,.055+.040*(k>2))
soplo(29.0,30.2,160,620,.050,.8)
for i in range(9): gota(210+40*i,.055,30.85+i*.09,(-1)**i*.4)
for i in range(9): te=32.35+.13*i+.36;pon(sfx,golpe(210+25*(i%4),.12,34,.8),te,.10,(-1)**i*.35);cruj(te,te+.15,10,.030,1500,6000)
soplo(34.4,35.4,700,3000,.035,.8);soplo(35.4,36.6,300,3200,.060,.85)
for i in range(26): pon(sfx,ping(1318.5*2**(-[0,2,4,7,9,12][i%6]/12-i//9*.35),.35),36.5+i*.060,.013,rng.uniform(-.8,.8));
cruj(36.5,38.1,50,.026,900,4200);soplo(38.0,38.7,2400,300,.045,.3);pon(sfx,golpe(58,.9,4,.2),39.0,.13)
soplo(40.7,41.5,300,1200,.030)
for i in range(59): pon(sfx,golpe(700+500*azar(i,6),.05,85,.4),42.45+1.35*(i/59)**.9,.030,rng.uniform(-.8,.8)) # 59 toques, uno por caso
for d_,f in ((4,523.3),(7,587.3),(15,784)): te=45.25+3.1*d_/15;pon(sfx,ping(f,1.3,.01),te,.055,-.3+.02*d_);pon(sfx,ping(f*1.5,1.0,.01),te+.06,.028,.2)
for i in range(16): pon(sfx,golpe(1300,.035,120,.5),45.25+3.1*i/15,.032,-.2)
for a,p in ((48.8,-.4),(49.35,.3),(50.75,.3),(51.5,-.3)): pon(sfx,ping(2093*(1+.12*p),.5,.001,((1,1),(2.7,.5),(5.2,.3))),a,.020,p)
soplo(50.7,52.4,300,1100,.030);soplo(52.8,53.4,600,2600,.045)
soplo(54.5,54.95,500,2200,.075,.6)
for i in range(9): te=55.17+.035*azar(i,2)*4;pon(sfx,golpe(230+20*i,.10,36,.8),te,.085,(-1)**i*.35);cruj(te,te+.2,14,.040,1500,6500)
soplo(57.2,58.8,300,1000,.028)
for k,f in enumerate((196,293.7,392,493.9,587.3,784)): pon(sfx,ping(f,2.8,.02),59.9+.035*k,.038,(-1)**k*.25)
pon(sfx,golpe(1200,.05,150,.6),60.52,.05)
# ---- música: tema propio de este shot, 100 pulsos por minuto, cada parte con su textura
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
# tema en sol mayor: salto de cuarta que sube, y respuesta que baja por grados. Antecedente (a) y consecuente (b)
a1=[(62,.5),(67,.5),(69,.5),(71,1),(69,.5),(67,1)];a2=[(64,.5),(69,.5),(71,.5),(72,1),(71,.5),(69,1)];b1=[(74,.75),(72,.25),(71,.5),(69,.5),(67,.5),(64,.5),(66,1)];b2=[(67,.5),(66,.5),(64,.5),(62,.5),(67,2)]
def bajo(t0,notas,v=.10,paso=2):
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v,(-.15 if i%2 else .15))
# 1 cuchillo y rayas: mi menor, bajo que camina y notas cortadas; cada latigazo cae en un acorde seco
bajo(.03,[40,43,45,47],.085,2);frase('p',.6,[(64,.5),(0,.5),(71,.5),(70,.5),(71,1)],.065,-.3)
for a,ch in ((3.60,(52,59,64)),(4.40,(48,55,64)),(4.86,(47,54,63))):
    for k,n in enumerate(ch): nota('p',n+12,a+.015*k,1.0,.055,(k-1)*.4)
# 2 el grupo y el tronco: entra el tema
x=frase('p',5.6,a1,.075,-.25);x=frase('p',x,a2[:4],.070,.25);bajo(5.6,[43,40,45,43,38],.060)
frase('c',9.35,[(74,.5),(76,.5),(79,1)],.040,.3)
# 3 los días y la comezón: respuesta en cuerda frotada y trinos cortos que pican
x=frase('a',11.0,b1,.050,.2);bajo(11.0,[36,38,40],.055)
for a,n in ((14.4,71),(15.75,72),(17.0,69)):
    for k in range(5): nota('p',n+(k%2)*(1 if n!=69 else 2),a+k*.12,.35,.042,.35)
bajo(14.6,[33,35,38,31],.065)
# 4 dentro de la célula: campanitas en arpegios que cambian de forma, tema aumentado en el arco
pr=[(55,59,62,67),(52,59,64,67),(48,55,64,67),(50,57,62,66)];fo=((0,2,1,3),(3,1,2,0),(1,3,0,2),(0,1,3,2))
for k in range(16): nota('c',pr[k//4][fo[k//4][k%4]]+12,18.9+k*.3,.6,.036,(-1)**k*.45)
frase('a',18.9,[(67,2),(71,2),(72,1.5),(69,2)],.040,-.2);bajo(18.9,[31,28,36,38],.065)
# 5 la pregunta y dos ideas: una sube, la otra le contesta en espejo; ninguna resuelve
nota('p',66,23.7,2,.07);nota('p',72,24.2,2,.06,.3);nota('p',75,24.75,2,.05,-.3);frase('a',25.0,[(64,1),(63,1.5)],.045)
x=frase('p',26.9,[(64,.5),(66,.5),(67,.5),(71,1),(70,1)],.065,-.4);frase('c',29.2,[(76,.5),(74,.5),(71,.5),(72,1)],.038,-.2);frase('p',30.9,[(71,.5),(69,.5),(67,.5),(64,1)],.065,.4);bajo(26.9,[40,39,38,36,35],.060)
# 6 sartén y calor: ritmo de cuerda pulsada que acelera; la hélice baja por tonos
for k,n in enumerate((43,50,47,50,45,52,48,52,43,55,47,55)): nota('p',n+12,32.4+k*.3,.5,.050,(-1)**k*.3)
bajo(32.4,[31,33,35],.060)
for k,n in enumerate((79,76,74,71,69,67,64,62)): nota('c',n,36.45+k*.21,.7,.040,(k-3.5)*.18)
bajo(36.1,[36,34,31],.075,1.25)
# 7 Francia y los casos: melodía cantada en el arco, a tres tiempos
frase('a',38.4,[(67,1),(71,.5),(74,1),(72,.5),(71,1),(69,.5),(67,.5),(69,2)],.055,.15)
for k in range(10):
    r=(43,47,48,45,38)[k//2];nota('p',r if k%2==0 else r+16,38.4+k*.6,.6,.050,-.2)
# 8 cuatro, siete y quince días: tres respuestas cada vez más largas; luego la mesa, con el tema claro
frase('p',44.8,[(74,.25),(72,.25),(71,.5)],.060,-.35);frase('p',45.75,[(76,.25),(74,.25),(72,.25),(71,.25),(69,.5)],.060,0);frase('p',46.9,[(79,.25),(78,.25),(76,.25),(74,.25),(72,.25),(71,.25),(69,.25),(67,.75)],.060,.35);bajo(44.8,[36,33,38],.055)
x=frase('p',49.0,a1,.072,-.2);x=frase('p',x,b1[2:],.070,.2);bajo(49.0,[43,40,36,38],.060)
# 9 regreso y cadencia
x=frase('p',53.1,a1,.080,-.15);x=frase('c',x-.6,[(79,.5),(76,.5)],.035,.3);x=frase('p',55.5,b1,.080,.15);frase('p',57.9,b2,.085);bajo(53.1,[43,40,36,38,43],.080);nota('a',50,57.9,1.2,.06)
for k,m in enumerate((31,43,50,59,62,67,71,79)): nota('a' if k<4 else 'p',m,59.9+.022*k,2.8,.055 if k<4 else .070,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(62.6,63.45,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
