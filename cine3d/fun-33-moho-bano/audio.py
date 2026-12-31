# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=3252/48; N=int(SR*DUR); rng=np.random.default_rng(2010); t=np.arange(N)/SR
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
# ---- ambientes por lugar
bano=ruido(150,900);hondo=ruido(70,320);labo=ruido(120,650);vap=ruido(900,4200);ven=ruido(110,520)
for c in (0,1):
    d=1+.16*np.sin(2*np.pi*.09*t+c*2.1)
    amb[:,c]+=.011*np.roll(bano,c*777)*(env(-1,8.1)+env(10.1,11.4)+env(17.5,20.1)+env(47.7,80))*d+.018*np.roll(hondo,c*333)*(env(8.1,10.1)+env(15.5,17.5)+env(20.1,30.7)+env(39.1,41.7))*d
    amb[:,c]+=.010*np.roll(labo,c*901)*(env(11.4,15.5)+env(30.7,39.1)+env(41.7,47.7))*d+.010*np.roll(vap,c*555)*env(47.7,51.5,.5,2)*d+.020*np.roll(ven,c*211)*env(49.4,53.2,.6,.4)*(1+.18*np.sin(2*np.pi*11*t))
def tic(t0,g=.05,pan=0,f=2400): pon(sfx,golpe(f*(.8+.5*rng.random()),.035,190,.5),t0,g,pan)
def papel(t0,g=.05,pan=0): cruj(t0,t0+.16,14,g,1500,6000,pan)
def vidrio(t0,g=.05,pan=0): pon(sfx,ping(1760,.7,.001,((1,1),(2.32,.5),(4.25,.25),(6.6,.1))),t0,g,pan)
def lluvia(a,b,n,g,f=2000):
    for i in range(n): tic(a+(b-a)*rng.random(),g*(.5+rng.random()*.7),rng.uniform(-.8,.8),f)
def frota(a,b,f=9.5,g=.03,lo=900,hi=4200,pan=0.): # cerdas o esponja de ida y vuelta, al ritmo de la imagen
    n=int((b-a)*SR);q=np.arange(n)/SR;x=fft_filtro(rng.standard_normal(n),lo,hi);x*=(.12+np.abs(np.cos(f*(a+q)))**1.5)/np.sqrt(np.mean(x**2));pon(sfx,x*ss(0,.06,q)*(1-ss(b-a-.08,b-a,q)),a,g,pan)
# ---- efectos en el cuadro
gota(520,.10,.12,.3);gota(690,.06,.62,-.3);gota(450,.07,1.15,.4);cruj(.1,3.2,90,.016,900,3800);soplo(1.7,3.0,380,1700,.050,.7);cruj(2.3,3.9,70,.018,2500,7000);soplo(3.7,4.7,1500,350,.034,.4);cruj(3.8,5.5,80,.022,500,2400,.2)
for i in range(5): gota(760+70*i,.022,4.3+.23*i,.3)
soplo(5.2,6.4,300,1300,.034,.6)
for i in range(26): pon(sfx,ping([1174.7,1318.5,1568,1760,2093][i%5],.5,.01),5.7+.095*i,.006+.004*(i%3),(-1)**i*.7)
soplo(7.4,8.3,1200,260,.034,.5);gota(330,.16,8.97,.3);gota(470,.06,9.12,.4);cruj(9.2,10.2,46,.020,400,1700,.4)
frota(10.3,11.5,8.5,.020,1200,5000,-.1)
for i in range(113): pon(sfx,ping([392,440,493.9,587.3,659.3,784,880,987.8][min(7,i//15)]*(1 if i%2 else 2),.16,.002,((1,1),(2.7,.3))),11.45+1.35*i/113+.27,.0085+.004*rng.random(),rng.uniform(-.7,.7))
pon(sfx,ping(987.8,1.2,.004),13.1,.030);soplo(14.1,15.5,350,1500,.045,.75);cruj(12.6,14.6,60,.010,600,2400)
for i in range(6): gota(440+80*i,.030,15.75+i*.17,(-1)**i*.5)
soplo(15.35,16.6,1300,300,.026,.4)
gota(400,.09,17.7,-.2);gota(560,.06,18.35,.3);gota(480,.06,19.2,-.3);cruj(17.5,19.6,40,.013,350,1300);soplo(19.4,20.6,320,1400,.040,.6)
for i in range(24): gota(260+190*rng.random(),.018,20.2+3.*rng.random(),rng.uniform(-.7,.7))
pon(sfx,golpe(900,.05,140,.7),23.12,.12);pon(sfx,golpe(58,1.1,4,.1),23.2,.13)
for i in range(3): gota(410+30*i,.06,23.6+.9*i,.4)
soplo(25.0,26.0,350,1500,.036,.7);cruj(25.6,27.2,60,.020,350,1500)
for i in range(3): gota(410+25*i,.07,28.0+.87*i,.4)
cruj(27.9,30.5,80,.015,500,2200,-.2);papel(30.75,.05);pon(sfx,golpe(180,.12,34,.6),30.95,.05,.4)
vidrio(31.0,.030,-.1);tic(32.05,.05);tic(32.25,.04);pon(sfx,golpe(120,.3,14,.3),33.9,.07);soplo(33.9,34.8,400,1100,.026,.5)
frota(34.8,36.1,9.,.034,600,3000)
soplo(36.3,38.4,500,1700,.040,.45);lluvia(36.9,39.1,30,.010,1700)
for i in range(3): pon(sfx,golpe(72,.35,9,.1),37.75+.52*i,.07)
x=39.2
for i in range(3):
    n=int(.75*SR);q=np.arange(n)/SR;y=fft_filtro(rng.standard_normal(n),500,1500);y=y/np.sqrt(np.mean(y**2))*np.sin(np.pi*q/.75)**2;pon(sfx,y*(.020+.006*i)+.010*i*np.sin(2*np.pi*(620+90*i)*q+3*np.sin(2*np.pi*5*q))*np.sin(np.pi*q/.75)**2,x+.86*i,1,.1)
pon(sfx,golpe(50,1.1,4,.1),41.0,.12)
vidrio(41.95,.030,-.3);vidrio(42.2,.024,.3);gota(620,.13,43.48,-.2)
for i in range(16): tic(43.5+.9*rng.random(),.010,rng.uniform(-.5,.2),4200)
cruj(44.0,46.4,110,.017,450,2100,-.3);soplo(46.0,47.0,900,350,.022,.4);tic(47.2,.03,.4,1500)
pon(sfx,golpe(1100,.05,150,.7),49.17,.12,-.3);soplo(49.2,51.6,300,1100,.034,.35);cruj(49.85,50.65,40,.022,700,2400,.4);pon(sfx,golpe(150,.18,25,.7),50.68,.09,.4)
for i in range(8): tic(50.75+.2*i,.028,-.1,1900)
pon(sfx,ping(1318.5,1.1,.004),52.35,.030)
frota(53.1,54.45,9.5,.040);soplo(54.3,55.2,1500,380,.030,.4);lluvia(54.9,57.0,34,.007,3400);frota(57.05,59.0,9.5,.042)
for i in range(9): gota(700+60*(i%4),.016,57.4+.17*i,rng.uniform(-.5,.5))
gota(520,.08,59.3,.3);gota(690,.05,60.1,-.3);soplo(60.6,62.6,380,1200,.032,.7);gota(450,.09,61.75,.2);gota(610,.08,62.35,-.2);gota(400,.10,63.25,.1);soplo(63.8,64.9,1500,450,.030,.4)
pon(sfx,golpe(1200,.05,150,.6),65.07,.05)
# ---- música: tema propio en sol mayor / mi menor, 104 pulsos por minuto; cada lugar con su textura
B=.577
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
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v*.68,(-.15 if i%2 else .15))
def arp(t0,acs,v,pats=((0,2,1,3),(3,1,2,0),(0,1,3,2)),ins='c',paso=B):
    for k in range(len(acs)*4):
        ac=acs[k//4];n=ac[pats[(k//4)%len(pats)][k%4]];nota(ins,n,t0+k*paso,paso*1.5,v,(-1)**k*.42)
        if k%8==6: nota(ins,n+12,t0+(k+.5)*paso,.5,v*.55,.2)
# Tema «gota y mancha»: una gota que cae (cuarta abajo), rebota y sube por grado. Bajo y acordes con función; nunca más de 4 compases iguales
mot=[(79,.5),(74,.5),(76,.5),(78,.5),(79,1.5),(76,.5)];resp=[(76,.5),(72,.5),(74,.5),(76,.5),(74,1.5),(71,.5)];sec=[(81,.5),(76,.5),(78,.5),(79,.5),(81,1.5),(79,.5)];cad=[(78,.5),(76,.5),(74,.5),(69,.5),(71,2)]
G=(55,62,67,71);Em=(52,59,64,71);C=(48,60,64,67);D7=(50,57,66,72);Am=(45,60,64,69);Bm=(47,59,62,66);B7=(47,57,63,66);Cm=(48,60,63,67)
# 1 la mancha: tema pícaro en mi menor, con respuesta de campanas
bajo(0,[40,47,45,47],.066,1.1);x=frase('p',.08,[(76,.5),(71,.5),(72,.5),(74,.5),(76,1.5),(71,.5)],.078,-.25);frase('p',x,[(72,.5),(69,.5),(71,.5),(66,.5),(64,1)],.068,.2);bajo(2.7,[36,43,38,43],.060,1.2);frase('c',2.75,[(88,1),(83,1),(84,1.5)],.022,.35);frase('p',4.1,[(76,.5),(79,.5),(78,.5),(74,1)],.060,.1)
# 2 el aire: arcos largos y campanas sueltas
nota('a',60,5.5,2.4,.036,-.3);nota('a',67,5.6,2.3,.032,.3);bajo(5.5,[36,43],.050,2.2);frase('c',5.8,[(83,1),(79,.5),(86,1),(84,.5)],.026,.2)
# 3 dos esporas: una nota quieta y otra que crece
bajo(8.05,[40,45],.050,1.9);frase('p',8.4,[(71,1.5)],.050,-.4);arp(9.15,[(64,67,71,76)],.044,ins='p',paso=.23);nota('p',79,10.1,1.2,.055,.3)
# 4 las 113: marcha rápida que sube y se abre en sol mayor
bajo(10.4,[43,40,48,50],.064,1.0);arp(11.4,[(67,71,74,79),(69,72,76,81)],.046,((0,1,2,3),(1,2,3,0)),'p',.19);x=frase('p',12.95,mot,.066,-.1);bajo(12.95,[43,47,48,50],.062,1.1);frase('c',14.3,[(86,.5),(88,.5),(91,1.5)],.024,.3)
# 5 Cladosporium: canon de dos voces que se ramifica
bajo(15.6,[36,38],.056,1.8);frase('p',15.7,resp,.056,-.4);frase('p',16.28,resp[:4],.048,.4,7)
# 6 la mancha rosa: vals ligero en la menor
bajo(17.6,[45,38,43,48],.056,1.3)
for i,a in enumerate((Am,D7,G)):
    for q in (1,2): nota('p',a[2],17.6+i*3*.38+q*.38,.5,.040,.3);nota('p',a[3],17.6+i*3*.38+q*.38,.5,.036,-.3)
frase('a',17.7,[(76,1.4),(74,.6),(72,1.4),(71,1)],.034,.1);arp(20.7,[(64,69,72,76),(66,69,74,78)],.034,ins='c',paso=.29)
# 7 tensión: el nombre temido, cromático y grave
nota('a',40,23.1,2.4,.060);nota('a',46,23.6,1.9,.044,.3);frase('p',23.3,[(64,1),(63,1),(62,.5),(58,1.2)],.060,-.2);bajo(25.6,[36,35,40,39],.060,2.1);arp(25.7,[(60,64,67,71),(59,63,66,69)],.034,((3,1,2,0),(0,2,1,3)),'c',.31);frase('p',28.2,[(76,.5),(75,.5),(71,1),(69,.5),(66,1)],.056,.2)
# 8 se deshace el mito: baja la guardia y resuelve
bajo(30.6,[45,38,43,40],.056,1.7);x=frase('p',30.8,[(72,.5),(71,.5),(69,1),(74,.5),(72,.5),(71,1)],.056,-.2);frase('c',33.2,[(78,.5),(81,.5),(79,1)],.026,.3);bajo(34.6,[43,48,50],.062,1.0);frase('p',34.7,[(79,.5),(74,.5),(79,.5),(83,1.2)],.072,.1)
# 9 la nariz y el bronquio: pulso que se cierra
bajo(36.4,[45,41,40],.056,1.7);frase('p',36.6,[(72,.5),(76,.5),(75,.5),(76,1),(72,1)],.052,-.2)
for i in range(9): nota('p',(57,60,57,59,56,59,57,60,56)[i],39.2+.29*i-.012*i*i*.4,.3,.050,(-1)**i*.3)
nota('a',45,39.2,2.5,.050);nota('a',56,40.3,1.4,.036,.2)
# 10 Osaka: pentatónica en cuerda pulsada, sobre quintas
nota('a',45,41.8,2.6,.044,-.2);nota('a',52,41.9,2.5,.038,.2);x=frase('p',41.95,[(81,.5),(79,.5),(76,1),(74,.5),(76,1.5)],.064,-.2);bajo(44.4,[43,48,45],.054,1.7);x=frase('p',44.2,[(79,.5),(81,.5),(83,.5),(86,1),(83,.5),(81,.5)],.060,.2);frase('p',46.5,[(76,1),(74,1.2)],.040,-.3)
# 11 lo que sirve: sol mayor abierto, tema completo en arcos
bajo(47.9,[43,50,48,50,43],.066,1.1);arp(47.95,[(67,71,74,79),(66,69,74,78),(67,72,76,79)],.036,ins='p',paso=.31);x=frase('a',48.0,mot,.044,-.1);x=frase('a',x,sec,.044,.1);frase('c',51.6,[(83,.5),(86,.5),(91,1)],.026,.3)
# 12 a tallar: ritmo a contratiempo; en medio, aire
for a,b_ in ((53.15,54.3),(57.1,59.0)):
    q=a;i=0
    while q<b_: nota('p',(43,62,50,67)[i%4]+(5 if (i//4)%2 else 0),q,.3,.062 if i%2==0 else .044,(-1)**i*.3);q+=B*.5;i+=1
bajo(54.4,[45,47],.050,2.2);frase('c',54.9,[(79,1),(78,1),(76,1)],.024,-.2);frase('p',57.2,[(74,.5),(76,.5),(78,.5),(79,.5),(81,1)],.062,.1)
# 13 regreso: el tema de la mancha, ahora en mayor, y cadencia
bajo(59.1,[43,47,48,50],.068,1.15);x=frase('p',59.2,mot,.080,-.2);x=frase('p',x,resp,.074,.2);frase('c',62.3,[(83,.5),(81,.5),(79,.5),(78,.5)],.026,.3);nota('a',50,62.0,2.1,.050)
for k_,m_ in enumerate((43,50,59,62,67,71,79)): nota('a' if k_<4 else 'p',m_,64.3+.025*k_,2.7,.058 if k_<4 else .074,(-1)**k_*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(66.9,67.7,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
