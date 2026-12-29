# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=3250/48; N=round(SR*DUR); rng=np.random.default_rng(2011); t=np.arange(N)/SR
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
lab=ruido(160,650);selva=ruido(1500,6500);viento=ruido(140,1000);agua=ruido(90,700);calle=ruido(200,1500)
raf=.55+.45*np.sin(2*np.pi*.13*t+.6)*np.sin(2*np.pi*.047*t+2)
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.011*np.roll(lab,c*911)*(env(-1,6.6)+env(11.3,16.1)+env(18.6,21.3)+env(24,25.6)+env(31.3,40)+env(45,49.5)+env(54.6,80))*d
    amb[:,c]+=.012*np.roll(selva,c*555)*env(8.8,11.3)*raf*d+.030*np.roll(viento,c*333)*(env(21.3,24)+env(27.5,29.2))*raf*d
    amb[:,c]+=.032*np.roll(agua,c*777)*(env(6.6,8.8)+env(16.1,18.6)+env(25.6,27.5)+env(40,43))*d+.012*np.roll(calle,c*99)*(env(43,45)+env(49.5,54.6))*d
def burb(t0,t1,n,g,pan=0):
    for i in range(n): gota(260+520*rng.random(),g*(.5+.5*rng.random()),t0+(t1-t0)*rng.random(),np.clip(pan+rng.uniform(-.4,.4),-1,1))
def vidrio(t0,g,f=2100,pan=0): pon(sfx,ping(f,.7,.001,((1,1),(2.32,.5),(4.25,.3),(6.6,.12))),t0,g,pan)
def plast(t0,g,pan=0,f=310): pon(sfx,golpe(f,.16,26,.5),t0,g,pan);cruj(t0,t0+.12,8,g*.35,700,2600,pan)
# gancho: el tubo, los días pasan, el líquido se aclara; el foco salta al bote y regresa
vidrio(.02,.050,1900);burb(.3,3.8,26,.030)
for i in range(5): pon(sfx,ping(880*2**(i/6),.30,.002),.55+.68*i,.034,(-1)**i*.3)
pon(sfx,ping(1318.5,1.2,.003),3.72,.045);soplo(4.2,5.4,300,1500,.055,.6);plast(4.95,.09,.4);soplo(5.6,6.6,1400,260,.045,.4)
# esporas y selva
soplo(6.5,7.4,1500,260,.055,.4)
for i in range(6): gota(420+80*i,.035,7.0+i*.2,(-1)**i*.5)
soplo(8.6,9.6,250,1200,.045);cruj(9.1,10.9,80,.020,700,3200)
for x,f,p in ((9.05,2400,-.6),(9.75,3100,.6),(10.55,2700,-.4)):
    q=np.arange(int(.22*SR))/SR;pon(sfx,np.sin(2*np.pi*(f*q+500*np.sin(2*np.pi*9*q)/57))*np.sin(np.pi*q/.22)**2,x,.022,p)
# 59 tubos: uno se aclara
esc=[392,440,493.9,587.3,659.3,784,880,987.8]
for i in range(24): vidrio(11.45+.055*i,.010+.006*rng.random(),1500*2**(rng.integers(0,7)/12),rng.uniform(-.7,.7))
soplo(12.6,14.5,260,1300,.040,.8);burb(13.0,15.0,14,.026);pon(sfx,ping(784,1.4,.004),13.6,.040);pon(sfx,ping(1174.7,1.4,.004),14.75,.036)
# la enzima corta dos veces
soplo(15.9,17.3,900,220,.045,.6);
for x,p in ((17.5,-.2),(17.95,.3)): pon(sfx,golpe(1500,.07,90,.8),x,.13,p);pon(sfx,golpe(180,.25,14,.2),x+.01,.12,p);pon(sfx,ping(660 if p<0 else 880,.6),x+.03,.030,p)
# con y sin oxígeno: los dos al mismo tiempo
vidrio(18.7,.034,1700,-.5);pon(sfx,golpe(210,.3,14,.3),19.0,.10,.5)
for i in range(6): gota(360+70*i,.036,19.15+.3*i,-.6);gota(360+70*i,.036,19.15+.3*i,.6)
# basurero: el micelio avanza
cruj(21.3,24.0,130,.024,600,3000);soplo(21.2,23.9,180,800,.050,.8);[pon(sfx,ping(f,1.6,.03),23.2+.12*k,.026,(-1)**k*.4) for k,f in enumerate((587.3,739.9,1108.7))]
# hacia adentro del líquido
soplo(23.9,25.7,200,1700,.060,.85);burb(25.5,27.4,20,.034);cruj(27.6,29.2,60,.026,1500,6000,.1);pon(sfx,golpe(120,.3,12,.4),27.75,.11)
# Aspergillus, película que se rompe, azúcar
soplo(29.1,30.6,240,900,.045);cruj(29.3,30.8,70,.020,1200,4500);vidrio(31.3,.036,1500)
for x in (32.0,32.35,32.6,32.9,33.15,33.45): cruj(x,x+.10,14,.040,500,2600,rng.uniform(-.5,.5));pon(sfx,golpe(240,.12,30,.5),x,.06,rng.uniform(-.4,.4))
for i in range(26): x=34.75+.75*rng.random();pon(sfx,ping(2600+1800*rng.random(),.10,.001),x,.012,rng.uniform(-.5,.5));gota(900+500*rng.random(),.012,x+.12,rng.uniform(-.4,.4))
# 664 fichas
for i in range(150):
    x=35.6+3.35*(i/150)**.62;m=int(.03*SR);pon(sfx,rng.standard_normal(m)*np.exp(-np.arange(m)/SR*150),x,.010+.008*rng.random(),rng.uniform(-.7,.7))
for i in range(12): pon(sfx,ping(esc[i%8]*(1+(i//8)),.3),37.65+.105*i,.022,(-1)**i*.4)
pon(sfx,golpe(66,.8,5,.2),38.95,.13)
# superficie del plástico y bolsa del súper
burb(40.0,42.8,16,.020);cruj(40.0,42.8,50,.012,900,3500);cruj(43.0,44.9,70,.024,1600,6500)
# balanza y aditivos
vidrio(45.0,.030,900);cruj(45.5,48.0,24,.018,300,900)
for i in range(16): pon(sfx,ping(700+90*(i%7),.18,.001,((1,1),(2.7,.3))),46.7+.14*i,.026,-.3+.2*rng.uniform(-1,1))
pon(sfx,golpe(300,.4,10,.2),48.25,.06)
# cocina: tela, chorro que llena la botella (el tono sube)
cruj(49.6,50.9,40,.016,300,1200,-.3);pon(sfx,golpe(95,.3,12,.4),50.0,.10,-.3)
q=np.arange(int(1.25*SR))/SR;ch=fft_filtro(rng.standard_normal(len(q)),500,3800)/.35;pon(sfx,ch*np.minimum(1,q/.1)*np.minimum(1,(1.25-q)/.15)*.6+.4*np.sin(2*np.pi*np.cumsum(330+520*(q/1.25)**2)/SR)*np.sin(np.pi*q/1.25),52.2,.050,.3)
# botes, botellas que caen
plast(53.45,.12,-.4);pon(sfx,golpe(150,.2,20,.6),53.8,.10,.4);plast(54.2,.12,-.4,350)
soplo(54.4,55.8,240,1000,.035);burb(54.8,56.3,10,.022);[pon(sfx,ping(f,1.2,.004),55.5+.07*k,.026) for k,f in enumerate((784,987.8,1174.7))]
for i in range(8): plast(56.8+.15*i,.11-.006*i,(-1)**i*.45,280+25*(i%4))
# regreso
soplo(57.9,59.0,1400,300,.045,.4);vidrio(58.1,.036,1900);burb(58.4,61.0,18,.028)
for i in range(5): pon(sfx,ping(880*2**(i/6),.30,.002),58.65+.50*i,.030,(-1)**i*.3)
soplo(61.4,63.3,300,1200,.050,.75);pon(sfx,golpe(70,.9,5,.2),63.25,.14)
for k,f in enumerate((196,293.7,392,493.9,587.3)): pon(sfx,ping(f,2.8,.03),64.2+.03*k,.040,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),64.97,.05)
# ---- música: tema propio en sol (motivo, respuesta, secuencia, cadencia), 108 pulsos por minuto; cada lugar con su textura
from collections import defaultdict
B=60/108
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
mot=[(67,.5),(71,.5),(74,1),(73,.5),(71,.5),(69,1)];resp=[(69,.5),(73,.5),(76,1),(74,.5),(71,.5),(67,1)];sec=[(71,.5),(74,.5),(78,1),(76,.5),(74,.5),(73,1)];cad=[(74,.5),(72,.5),(71,.5),(69,.5),(67,2)]
def bajo(t0,notas,v=.10,paso=2):
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v,(-.15 if i%2 else .15))
def quieb(t0,ac,v,n=6,ins='c'): # arpegio que cambia de orden en cada acorde
    P=((0,2,1,3,2,1),(1,3,0,2,3,1),(0,1,3,2,0,2))
    x=t0
    for j,a in enumerate(ac):
        for k in range(n): nota(ins,a[P[j%3][k%6]],x,B*.9,v*(1.15 if k==0 else .85),(-1)**k*.4);x+=B*.5
    return x
G=(43,55,62,71);A7=(45,55,61,69);Em=(40,55,59,67);C=(48,55,64,67);D=(50,57,62,66);Bm=(47,54,62,66);Am=(45,57,60,64);F=(53,57,60,69);Cm=(48,55,63,67);D7=(50,54,60,69)
# 1 el tubo: tema con cuerda pulsada; el cromatismo do# deja la duda
bajo(.0,[43,45,48],.080,4);x=frase('p',.12,mot,.078,-.2);x=frase('p',x+.0,resp,.078,.2);frase('a',4.5,[(70,1),(69,1),(66,1.6)],.050,.1)
# 2 esporas: teclas de cristal, sin bajo
quieb(6.7,[Em,C],.030,4);nota('a',52,6.7,2.1,.045)
# 3 selva: canto cálido
bajo(8.85,[40,45],.070,2.3);frase('a',8.95,[(71,1),(76,.5),(74,.5),(73,1),(71,1)],.055,-.2);quieb(9.0,[Em,A7],.020,4)
# 4 los 59 tubos: arpegio que avanza y encuentra
bajo(11.3,[43,47,48,50],.070,2.2);quieb(11.3,[G,Bm,C],.026,5,'p');x=frase('p',13.45,sec,.066,.2);frase('c',14.75,[(78,.5),(81,.5),(83,1.2)],.032,.3)
# 5 la enzima: menor, golpes cortos
bajo(16.05,[40,41],.075,2.4);frase('p',16.2,[(64,.5),(67,.5),(65,1),(0,.4),(76,.45),(77,.5),(72,.8)],.062)
# 6 dos tubos: la misma frase a los dos lados
bajo(18.7,[48,43],.060,2.4)
for p,ins in ((-.55,'p'),(.55,'c')): frase(ins,18.85,[(72,.5),(76,.5),(79,1),(78,.5),(74,1)],.060 if ins=='p' else .028,p)
# 7 basurero: cuerdas lentas, sube y se queda en pregunta
nota('a',45,21.3,2.7,.070,-.3);nota('a',52,21.35,2.6,.055,.3);frase('a',21.5,[(69,1),(72,.5),(71,.5),(76,1),(75,1.6)],.055)
# 8 «ojo»: baja la escalera
frase('p',24.05,[(74,.5),(73,.5),(72,.5),(71,.5),(69,1)],.062,.2);bajo(24.0,[43,42,40,38],.060,2.2);quieb(25.7,[C,Bm],.024,4);frase('p',27.75,[(66,.5),(69,.5),(72,1.4)],.056,-.2)
# 9 Pakistán: mi menor, pulso que insiste y se rompe
bajo(29.2,[40,40,45,41,40,43],.068,2);frase('a',29.4,[(64,.5),(67,.5),(71,1),(72,.5),(71,1)],.052,-.3);x=frase('p',31.4,[(76,.5),(74,.5),(72,1),(71,.5),(72,.5),(69,1)],.064,.25);frase('p',x,[(67,.5),(69,.5),(65,.5),(64,1.4)],.060,-.25);frase('c',34.85,[(83,.25),(79,.25),(76,.25),(79,.5)],.028,.3)
# 10 las 664: marcha ligera que se acumula
bajo(35.7,[43,45,47,48],.072,2);x=frase('p',35.8,mot,.060,-.3);frase('c',35.8+2*B,[(79,.5),(83,.5),(86,1)],.022,.4);x=frase('p',x,sec,.066,.3);quieb(40.1,[Am,Em],.024,5);nota('a',45,40.2,2.7,.055);frase('a',40.6,[(64,1),(67,1),(66,1.6)],.045,.2);bajo(43.0,[48,50],.060,1.7);frase('p',43.1,resp[:4],.058,-.2)
# 11 balanza: dos voces que se equilibran
bajo(45.0,[41,40,45,38],.060,2.1)
frase('p',45.2,[(69,1),(72,1),(71,.5),(67,1)],.056,-.5);frase('p',45.2+B,[(76,1),(77,1),(74,1)],.050,.5);frase('c',47.2,[(88,.25),(84,.25),(81,.25),(77,.25),(76,.5),(72,.5)],.026,-.3);frase('a',48.3,[(65,.5),(64,.5),(62,1)],.045,.1)
# 12 lo que sí sirve: el tema en grande
bajo(49.55,[43,47,48,50,43],.082,2);x=frase('a',49.6,mot,.052,-.25);x=frase('a',x,sec,.054,.25);frase('p',x,[(79,.5),(78,.5),(74,1)],.066);quieb(49.65,[G,Bm,C,D],.024,4,'p')
# 13 la pista: se vacía, y las botellas lo cortan
nota('a',52,54.6,2.0,.050);frase('c',54.7,[(71,.5),(76,.5),(79,1),(78,1)],.032,.2);frase('p',56.7,[(63,.5),(62,.5),(60,1.2)],.066,-.1);nota('a',36,56.7,1.4,.070)
# 14 regreso y cadencia
bajo(58.1,[43,45,48,50,43],.080,2.1);x=frase('p',58.2,mot,.076,-.15);x=frase('p',x,resp[:4],.072,.15);frase('p',61.7,cad,.078)
for k,m in enumerate((43,55,62,67,71,74,81)): nota('a' if k<4 else 'p',m,64.2+.02*k,2.6,.060 if k<4 else .075,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(66.7,67.6,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
