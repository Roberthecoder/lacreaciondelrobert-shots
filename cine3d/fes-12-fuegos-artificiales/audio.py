# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=72.0; N=int(SR*DUR); rng=np.random.default_rng(1860); t=np.arange(N)/SR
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
coc=ruido(80,500);aire=ruido(250,1800);hiss=ruido(2500,9000);viento=ruido(120,900);fueg=ruido(120,1500)
raf=.55+.45*np.sin(2*np.pi*.11*t+.6)*np.sin(2*np.pi*.043*t+2);cre=np.interp(t,np.arange(0,DUR+.1,.04),.35+rng.random(int((DUR+.1)/.04)+1)**2)
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.012*np.roll(viento,c*555)*(env(-1,2.9)+env(9.3,16.5)+env(30.8,33.8)+env(55.4,80))*raf*d+.010*np.roll(coc,c*333)*(env(4.7,9.3)+env(40.7,55.3))
    amb[:,c]+=.042*np.roll(fueg,c*777)*cre*(env(2.8,4.8)+env(16.6,18.3)+.35*env(18.3,25.8)+.45*env(33.8,37.2)+1.1*env(37.2,40.7,1.0))+.020*np.roll(fueg,c*777)*(env(41,46.6)+env(49.9,53))
# ---- efectos en el cuadro
def estallido(t0,g,tono=1.,pan=0,lejos=0):
    n=int(2.6*SR);q=np.arange(n)/SR;x=np.sin(2*np.pi*(46*tono*q+9*tono*(1-np.exp(-q*16))))*np.exp(-q*4.2);r=fft_filtro(rng.standard_normal(n),60,420 if lejos else 1500);r/=np.sqrt(np.mean(r**2));y=x*1.0+.42*r*np.exp(-q*(3.2 if lejos else 6))
    if not lejos: h=fft_filtro(rng.standard_normal(n),1800,8000);h/=np.sqrt(np.mean(h**2));y+=.10*h*np.exp(-q*26)
    pon(sfx,y*np.minimum(1,q/.003),t0,g*.7,pan)
def silbo(t0,t1,g,pan=0,f0=900,f1=2300):
    n=int((t1-t0)*SR);q=np.linspace(0,1,n);f=f0*(f1/f0)**(q**.6)*(1+.012*np.sin(2*np.pi*13*q*(t1-t0)));x=np.sin(2*np.pi*np.cumsum(f)/SR);pon(sfx,x*np.sin(np.pi*np.minimum(1,q*1.02))**.7*(1-.6*q),t0,g,pan)
def crepita(t0,g,n=70,pan=0): cruj(t0+.7,t0+2.4,n,g,1800,7000,pan)
estallido(0,.30,1.1,-.2);crepita(-.3,.018);silbo(.1,.95,.020,.2);estallido(.95,.36,.95,.1);crepita(1.0,.020)
soplo(2.2,3.2,300,1500,.070,.7);cruj(2.9,4.7,130,.026,500,3500)
soplo(4.5,5.2,1200,300,.045);cruj(5.2,6.75,110,.034,1500,7000)
for i,(tt,f) in enumerate(((7.5,587.3),(7.8,740),(8.1,880),(8.4,987.8),(8.7,1174.7))): pon(sfx,ping(f,1.0),tt,.040,(-1)**i*.35)
cruj(8.55,9.5,90,.034,2500,9000)
for i,(l,e,tn) in enumerate(((8.9,9.62,1.),(10.1,11.22,1.12),(11.45,12.55,1.26),(12.7,13.82,1.41),(14.1,15.28,.94))): silbo(l+.15,e,.013,(-1)**i*.35,850+60*i,2100+110*i);estallido(e,.26,tn,(-1)**(i+1)*.35);crepita(e,.014,50,(-1)**(i+1)*.35)
estallido(16.88,.32,.85);soplo(16.6,18.6,250,1500,.060,.6)
def choque(tt,g): pon(sfx,golpe(420,.18,26,.4),tt,g);pon(sfx,ping(1318.5,.6),tt+.01,g*.35)
soplo(18.5,19.1,700,2600,.030,.9);choque(19.07,.15)
for k in range(3): gota(620-60*k,.035/(k+1),19.55+.42*k)
soplo(20.85,21.42,700,2800,.032,.9);choque(21.40,.16)
def glis(t0,d,f0,f1,g,pan=0):
    n=int(d*SR);q=np.linspace(0,1,n);f=f0*(f1/f0)**q;x=np.sin(2*np.pi*np.cumsum(f)/SR)+.25*np.sin(4*np.pi*np.cumsum(f)/SR);pon(sfx,x*np.sin(np.pi*q)**.6,t0,g,pan)
glis(21.42,.62,440,880,.045);pon(sfx,ping(880,1.2),22.05,.045);glis(23.41,.52,880,440,.045)
for k,f in enumerate((293.7,440,587.3)): pon(sfx,ping(f,2.2,.01),23.93+.02*k,.050)
glis(23.95,1.5,330,520,.022)
for tt,f in ((26.95,293.7),(28.25,392.0),(29.55,587.3),(28.85,293.7),(30.15,392.0)): glis(tt,.40,f*2,f,.026);pon(sfx,ping(f*2,1.4),tt+.40,.036,.2)
silbo(31.05,32.55,.012);estallido(30.5,.16,1.,-.4);estallido(31.2,.16,1.12,.4);estallido(32.55,.20,1.3)
soplo(34.6,35.6,300,900,.035,.9);pon(sfx,golpe(210,.35,12,.2),35.60,.13);pon(sfx,ping(493.9,2.2,.02),35.62,.045);pon(sfx,ping(740,2.2,.02),35.66,.035)
soplo(36.5,38.9,220,1500,.085,.93)
q=np.arange(int(1.7*SR))/SR;pon(sfx,np.sin(2*np.pi*(150*q+30*q*q))*(q/1.7)**2*(.6+.4*np.sin(2*np.pi*(14+6*q)*q)),37.22,.060)
pon(sfx,golpe(900,.12,45,1.0),38.90,.22);pon(sfx,golpe(95,.6,7,.4),38.92,.20)
for tt in (38.4,38.9,39.2,39.5,39.9): pon(sfx,golpe(700+400*rng.random(),.10,50,.8),tt+.1*rng.random(),.045,rng.uniform(-.6,.6))
glis(39.0,1.3,740,392,.026)
pon(sfx,golpe(330,.10,40,.6),42.9,.07);soplo(42.95,43.7,300,1200,.050,.3);soplo(44.68,45.4,400,1400,.050,.3)
for k in range(8): pon(sfx,ping(880*2**([0,2,4,7,9,12,14,16][k]/12),.9),46.05+.05*k,.014,(k-4)*.15)
pon(sfx,ping(740,1.6),47.2,.050,.2)
for k in range(5): pon(sfx,ping([370,587.3,659.3,740,880][k],1.2),47.78+.045*k,.026,-.2+.1*k)
for k in range(6): pon(sfx,ping([493.9,554.4,587.3,659.3,740,830.6][k],1.2),48.43+.045*k,.022,-.2+.1*k)
for i in range(26): gota(700+900*rng.random(),.010,49.9+2.2*rng.random(),rng.uniform(-.7,.2))
gota(300,.09,50.42);gota(620,.05,50.62);soplo(51.95,52.7,500,1600,.055,.25);cruj(51.95,52.2,14,.03,2500,7000)
pon(sfx,ping(1174.7,2.0),53.42,.040,-.1);pon(sfx,ping(1318.5,2.0),53.72,.040,.1)
for k in range(3): pon(sfx,golpe(1500,.05,140,.5),58.30+k,.075 if k<2 else .0);pon(sfx,golpe(1100,.05,140,.4),57.80+k,.022)
estallido(60.30,.50,.72,0,1);soplo(60.25,61.6,140,420,.055,.15)
silbo(62.4,63.95,.012);estallido(63.95,.36,.95);crepita(63.95,.020)
for i,(e,tn,g) in enumerate(((66.62,1.,.26),(67.62,1.12,.26),(67.95,1.41,.24),(68.25,1.26,.24),(68.50,.9,.30),(69.35,1.05,.16),(69.95,1.12,.13),(70.45,.95,.10))): estallido(e,g,tn,(-1)**i*.4);crepita(e,.015*g/.26,50,(-1)**i*.4)
pon(sfx,golpe(1200,.05,150,.6),69.77,.05)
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
def bajo(t0,notas,v=.10,paso=2):
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v,(-.15 if i%2 else .15))
# Tema propio en re mayor (festivo); cada sección con otra textura. Motivo → respuesta → secuencia → cadencia
mot=[(62,.5),(66,.5),(69,1),(71,.5),(69,.5),(66,1)];resp=[(67,.5),(71,.5),(74,1),(73,.5),(71,.5),(69,1)];sec=[(71,.5),(74,.5),(78,1),(76,.5),(74,.5),(73,1)];cad=[(74,.5),(71,.5),(69,.5),(66,.5),(62,2)]
men=[(59,.5),(62,.5),(66,1),(67,.5),(66,.5),(62,1)];rme=[(64,.5),(67,.5),(71,1),(69,.5),(67,.5),(66,1)]
# 1 cielo: entra de golpe el motivo en campanas y cuerdas
for k,m in enumerate((38,50,57,62,66)): nota('a',m,0+.01*k,2.5,.05,(-1)**k*.3)
frase('c',.3,mot,.045,-.2);frase('p',2.7,[(67,.5),(71,.5),(74,1.5)],.07,.2);bajo(2.7,[43,45],.06)
# 2 cohete: pizzicato juguetón que sube con cada bolita
x=frase('p',4.8,[(50,.5),(57,.5),(62,.5),(57,.5),(52,.5),(57,.5),(64,.5),(57,.5)],.07,-.2);x=frase('p',x,[(54,.5),(57,.5),(66,.5),(69,.5),(74,1)],.07,.2)
# 3 cinco metales: el motivo cambia de acorde con cada estallido
for (tt,ac),ml in zip(((9.62,(38,57,62,66)),(11.22,(43,59,62,67)),(12.55,(47,59,62,66)),(13.82,(40,59,64,67)),(15.28,(45,57,61,64))),(((69,.5),(74,.5),(78,1)),((71,.5),(74,.5),(79,1)),((74,.5),(71,.5),(66,1)),((67,.5),(71,.5),(76,1)),((73,.5),(76,.5),(81,1)))):
    for k,m in enumerate(ac): nota('a',m,tt+.015*k,1.25,.058,(-1)**k*.3)
    frase('p',tt+.3,ml,.065,.1)
# 4 átomo: arpegio de campanitas que sube con el electrón y baja con la luz
pr=[(47,59,62,66),(43,59,62,67),(40,59,64,67),(45,57,61,64)]
for k in range(14):
    ac=pr[(k//4)%4];pat=((0,2,1,3),(3,1,2,0),(1,3,2,1))[(k//4)%3];nota('c',ac[pat[k%4]]+(12 if k<8 else 24),17.0+k*B,.8,.036,(-1)**k*.45)
bajo(17.0,[47,43,40,45],.060,3.5);frase('a',23.95,[(66,1),(69,1),(74,1.2)],.055,.1)
# 5 tres pozos: canon a tres voces, una por metal
frase('p',25.9,mot,.065,-.4);frase('p',27.1,[(m+5,p) for m,p in mot],.060,.0);frase('c',28.3,[(m+12,p) for m,p in mot[:4]],.034,.4);bajo(25.9,[38,43,47,45],.060)
# 6 pregunta suspendida
nota('p',57,30.95,2,.07);nota('p',64,31.35,2,.06,.3);nota('a',58,32.5,1.5,.05);nota('a',64,32.55,1.4,.045,.2)
# 7 cobre y cloro: dúo en menor; el calor aprieta y se corta
frase('a',33.9,men,.058,-.35);frase('a',35.7,[(66,1),(71,1),(69,1)],.055,-.3);frase('p',35.7,[(62,.5),(66,.5),(71,.5),(66,.5),(62,.5),(66,.5)],.055,.35);bajo(33.9,[47,43],.06,3)
for k in range(8): nota('p',(59,62,65,62,59,63,66,68)[k],37.5+k*.17,.4,.035+.004*k,(-1)**k*.3)
frase('a',39.2,[(67,1),(64,1.4)],.048,.1);bajo(39.2,[40],.055,2.4)
# 8 Heidelberg: vals de laboratorio (cuerda frotada y cajita)
W=.5;vals=[(74,2),(73,1),(71,2),(69,1),(67,1),(69,1),(71,1),(66,3),(64,1),(66,1),(67,1),(69,2),(62,1)];x=41.1
for m,p in vals: nota('a',m,x,p*W*1.02,.056,.15);x+=p*W
for i,(b0,a1,a2) in enumerate(((38,57,62),(43,59,62),(40,59,64),(47,59,62),(45,57,61),(42,57,62),(43,59,62),(45,61,64))):
    nota('p',b0,41.1+i*3*W,1.2,.060);nota('p',a1,41.1+(i*3+1)*W,.6,.032,-.3);nota('p',a2,41.1+(i*3+2)*W,.6,.032,.3)
for i,m in enumerate((74,78,81,79,76,73,74,69)): nota('c',m,47.2+i*W*.75,.8,.028,(-1)**i*.3)
bajo(53.0-3.2,[43,38],.05,2.6)
# 9 cesio: campanitas con la nota nueva
frase('c',50.0,[(71,.5),(74,.5),(78,1),(0,.5),(76,.5),(74,1)],.036,-.3);frase('c',53.3,[(83,.5),(85,.5),(78,1),(81,1.2)],.030,.2);bajo(53.1,[45,40],.05,2)
# 10 contar: casi vacío hasta el ¡pum!
frase('p',55.5,[(62,.5),(66,.5),(69,1),(67,1)],.060,-.2);nota('a',45,57.4,2.7,.050);nota('a',57,58.3,1.9,.040,.3);nota('a',61,59.3,1.0,.045,-.3)
for k,m in enumerate((38,50,57,62)): nota('a',m,60.3+.01*k,1.7,.055,(-1)**k*.3)
# 11 regreso: el tema completo, crece y cierra
x=frase('p',62.3,mot,.080,-.15);x=frase('p',x,resp,.080,.15);frase('a',64.7,[(57,2),(59,2)],.045,-.3);frase('p',x,cad[:4],.075);bajo(62.3,[38,43,47,45],.080)
for k,(tt,m) in enumerate(((67.62,74),(67.92,76),(68.22,78),(68.52,81),(68.82,79),(69.0,81))): nota('c',m,tt,1.,.045,(-1)**k*.3);nota('p',m-12,tt,1.,.06,(-1)**k*-.3)
for k,m in enumerate((38,50,57,62,66,69,74,78)): nota('a' if k<4 else 'p',m,69.10+.02*k,2.5,.060 if k<4 else .075,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(71.2,71.95,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
