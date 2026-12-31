# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=64.5; N=int(SR*DUR); rng=np.random.default_rng(2016); t=np.arange(N)/SR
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
sala=ruido(60,420);liq=ruido(120,800);burb=ruido(300,1600);cuarto=ruido(160,900)
noc=env(-1,2.6)+env(61.1,80);dent=env(2.6,5.5)+env(10.8,14.3)+env(15.7,30.2)+env(33.8,38.9)+env(55.9,61.2);bo=env(14.3,15.7)+env(41.8,47.5)+env(53.2,55.9);cue=env(5.5,10.8);lab=env(30.2,33.8);cas=env(38.9,41.8)+env(47.5,53.2)
for c in (0,1):
    amb[:,c]+=.022*np.roll(sala,c*333)*(noc+cas+1.2*lab)+.030*np.roll(liq,c*777)*(dent+.6*bo+.7*cue)*(1+.14*np.sin(2*np.pi*.08*t+c*2.1))+.008*np.roll(burb,c*99)*(dent+bo)*(.6+.4*np.sin(2*np.pi*.9*t+c))+.006*np.roll(cuarto,c*911)*(noc+cas)
# ---- efectos en el cuadro
def brote(te,g=.03,p=0): pon(sfx,golpe(210,.22,14,.3),te,g*1.6,p);gota(360,g,te+.10,p)
def frasco(te,f,g,pan=0): pon(sfx,ping(f,.8,.001,((1,1),(2.32,.5),(4.25,.25))),te,g,pan)
soplo(0,1.2,300,700,.020,.7);pon(sfx,golpe(230,.10,34,.9),1.22,.11);gota(520,.06,1.27) # se juntan los labios
for k,f in enumerate((659.3,880)): pon(sfx,ping(f,1.2,.01),1.63+.02*k,.022,(-1)**k*.4)
soplo(1.8,2.8,300,1900,.050,.8)
for te,p in ((3.1,-.3),(3.14,.3),(4.3,-.3),(4.34,.3)): brote(te,.028,p) # las dos brotan a la vez
soplo(5.2,5.9,1500,300,.034,.35)
for te,f in ((5.89,659.3),(6.52,784),(7.48,987.8)):
    pon(sfx,golpe(70,.22,14,.2),te,.08);frasco(te,f,.022)
for i in range(22): pon(sfx,ping(784*2**([0,2,4,7,9][i%5]/12),.24,.002),7.5+.045*i,.007,rng.uniform(-.7,.7))
for te in (8.9,9.9): pon(sfx,golpe(58,.24,12,.2),te,.08);pon(sfx,golpe(50,.20,14,.2),te+.22,.055)
soplo(10.4,11.4,1300,260,.036,.4);cruj(11.0,14.2,60,.012,500,2200)
brote(12.7,.03);cruj(13.1,13.7,16,.026,500,2400);pon(sfx,golpe(120,.18,18,.5),13.75,.05)
soplo(14.2,14.8,500,1200,.026,.7);pon(sfx,golpe(300,.09,40,.6),14.84,.12);gota(420,.05,14.9)
soplo(15.6,17.1,260,2600,.075,.55);cruj(15.8,17.1,70,.026,900,5000)
for i in range(16): gota(260+22*(i%6),.014,15.9+.08*i,rng.uniform(-.7,.7))
for i in range(8): brote(16.95+.17*i,.024,(-1)**i*.4)
soplo(18.3,19.0,1300,300,.028,.35);pon(sfx,golpe(150,.4,8,.3),19.6,.06);soplo(19.4,20.5,220,520,.022,.6)
brote(20.85,.036);brote(21.2,.026,.4)
soplo(21.8,24.0,180,1500,.040,.85);cruj(21.9,24.0,36,.012,400,1500)
for i in range(9): pon(sfx,ping(440*2**([0,2,4,5,7,9,11,12,14][i]/12),.35,.002),21.95+.235*i,.014,-.4+.1*i)
soplo(24.1,24.7,1200,300,.024,.35);cruj(26.4,27.6,14,.012,400,1500)
pon(sfx,golpe(95,.5,7,.7),28.62,.17);cruj(28.5,29.9,40,.034,250,1400);soplo(28.3,29.7,600,180,.05,.6);gota(170,.09,28.75)
soplo(29.9,30.5,300,1500,.030,.6)
for te in (30.5,30.62,31.3): pon(sfx,golpe(1300,.04,150,.7),te,.035,-.2)
soplo(32.4,34.0,300,2000,.045,.85);pon(sfx,ping(932.3,.5,.002),32.95,.030,.2);pon(sfx,ping(932.3,.5,.002),33.35,.030,.2)
for i in range(40): gota(300+40*(i%7),.014,34.0+.065*i,rng.uniform(-.6,.6))
soplo(36.6,37.3,900,240,.034,.4)
for i in range(8): pon(sfx,golpe(420-18*i,.09,45,.8),36.98+.07*i,.05,(-1)**i*.4)
pon(sfx,golpe(70,.5,7,.8),37.6,.17);cruj(37.5,38.2,30,.040,300,2600)
for i in range(20): gota(420+40*(i%5),.018,38.0+.05*i,rng.uniform(-.5,.5))
soplo(38.6,39.2,1400,300,.028,.3)
for i in range(9): soplo(39.35+.17*i,39.35+.17*i+.09,1800,3000,.018,.5) # olfatea
cruj(40.9,41.6,10,.018,900,3000)
soplo(41.5,42.2,900,300,.024,.4);cruj(42.0,45.4,46,.010,700,2600)
for i in range(10): pon(sfx,ping(523.3*2**([0,3,5,7,10][i%5]/12),.5,.01),42.2+.32*i,.010,rng.uniform(-.5,.5))
soplo(46.2,47.2,400,1100,.022,.6)
soplo(47.5,48.4,300,520,.022,.6);soplo(48.5,49.2,480,280,.018,.3) # respira
frasco(49.35,1318.5,.034,-.1);gota(300,.05,49.5);gota(380,.03,49.75)
for i in range(5): pon(sfx,golpe(900+90*i,.05,80,.8),50.43+.13*i,.075,-.2+.1*i);frasco(50.43+.13*i,1174.7+60*i,.013)
soplo(51.1,51.9,500,1300,.020,.6);pon(sfx,golpe(260,.10,34,.6),51.95,.05)
soplo(53.0,53.5,1200,300,.022,.3);soplo(53.4,54.4,300,600,.022,.8);pon(sfx,golpe(130,.25,14,1.2),54.36,.09);cruj(54.4,55.1,18,.010,1800,6000)
soplo(55.6,56.5,1000,260,.028,.35);cruj(56.2,59.2,50,.010,500,2200)
soplo(59.1,60.4,300,1600,.044,.6);cruj(59.2,60.4,40,.018,700,4000);brote(59.95,.03);soplo(60.0,61.3,200,1000,.032,.85)
for k,f in enumerate((130.8,196,261.6,329.6,392,587.3)): pon(sfx,ping(f,2.7,.03),61.62+.03*k,.036,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),62.42,.05)
# ---- música: tema propio (motivo, respuesta, secuencia, cadencia); cada parte con su textura
from collections import defaultdict
B=60/92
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
def roto(t0,ac,pat,v,ins='p',paso=.5,pan=.35): # acorde desgranado: ac por compás, pat = orden de las voces
    x=t0
    for j,a in enumerate(ac):
        for k in pat[j%len(pat)]:
            if k is not None: nota(ins,a[k],x,paso*B*1.6,v*(1.1 if k==0 else .9),pan*(-1)**k)
            x+=paso*B
# Mi dórico → do mayor. Motivo de la levadura: nota, su «brote» a la cuarta y regreso por grado (3+3+2); la hifa lo estira en línea.
B=60/92
def tres(t0,ac,v,ins='p',pan=.35): # acompañamiento 3+3+2; cada compás con otro orden
    x=t0
    for j,a in enumerate(ac):
        for q,k in zip((0,.5,1.5,2,3,3.5),((0,2,1,3,2,1),(0,3,1,2,3,2),(0,1,3,2,1,3),(0,2,3,1,2,3))[j%4]): nota(ins,a[k],x+q*B,1.1*B,v*(1.15 if k==0 else .85),pan*(-1)**k)
        x+=4*B
Em=(40,52,55,59);A_=(45,52,57,61);G_=(43,50,55,59);D_=(50,57,62,66);C_=(48,52,55,64);Am=(45,52,57,60);Bm=(47,54,59,62);F_=(41,53,57,60);Fs=(42,54,57,60)
m1=[(64,1.5),(69,.5),(67,1),(66,.5),(64,.5)];r1=[(66,1.5),(71,.5),(69,1),(64,1)];s1=[(67,1.5),(72,.5),(71,1),(69,.5),(67,.5)];c1=[(66,1),(64,.5),(62,.5),(64,2)]
# 1 dos personas: el motivo a dos voces, exactas (la misma cepa)
frase('p',.10,m1,.080,-.35);frase('c',.10+B,m1,.026,.35);nota('a',40,.10,2.4,.060);nota('a',55,.10,2.4,.034,.2)
frase('p',2.72,r1,.074,-.2);frase('p',2.72+.5*B,[(m-5,p) for m,p in r1],.050,.3);nota('a',45,2.72,2.6,.056)
# 2 el cuerpo: se abre, tres notas para tres lugares
x=5.35;frase('p',x+.54,[(71,.97),(74,1.47),(78,2)],.070,.1);tres(x,[G_,D_],.036,'p',.45);bajo(x,[43,50],.056,4);frase('a',8.6,[(66,1.5),(64,1.7)],.040,-.2)
# 3 entre bacterias: tejido apretado, muchas voces cortas
x=10.75;tres(x,[Em,A_],.046,'p',.5);tres(x+.25*B,[(52,64,67,71)],.022,'c',.6);frase('a',x,[(59,2),(61,1),(62,1),(64,1.5)],.042,.0);bajo(x,[40,45],.058,2.8)
# 4 antibiótico: barrido que vacía; queda la levadura sola y se multiplica en canon
nota('a',42,14.3,1.4,.060);nota('c',78,14.84,1.0,.028);frase('p',15.7,[(78,.25),(76,.25),(74,.25),(71,.25),(69,.25),(66,.25),(64,.5)],.064,-.3)
frase('p',17.0,m1[:3],.066,-.3);frase('p',17.33,[(m-12,p) for m,p in m1[:3]],.054,.3);nota('a',45,17.0,1.6,.054)
# 5 cambia de forma: el motivo se queda quieto y luego se estira en una sola línea que sube
x=18.7;frase('p',x,[(64,1),(69,1.2)],.068,0);nota('a',40,x,1.9,.056);frase('c',20.7,[(76,.5),(81,.5),(79,.5)],.028,.2)
frase('a',21.6,[(59,.6),(61,.6),(62,.6),(64,.6),(66,.6),(69,1.4)],.066,-.1);tres(21.6,[G_],.036,'p',.4);bajo(21.6,[43,45],.056,2.2)
# 6 la pregunta queda abierta; la entrada en la célula baja y aprieta
frase('p',24.45,[(66,.5),(69,.5),(72,.5),(71,1.0)],.070,.1);nota('a',47,24.45,1.6,.044)
x=26.2;frase('p',x,[(m-5,p) for m,p in m1],.066,-.2);nota('a',40,x,2.3,.060);frase('a',28.55,[(60,1),(59,.7),(57,.7)],.060,.1);nota('a',41,28.55,1.6,.066);frase('p',28.6,[(65,.5),(64,.5),(60,.5),(59,.7)],.058,-.2)
# 7 Londres y Jena: pulso de laboratorio, claro
x=30.35;tres(x,[C_],.042,'p',.45);frase('p',x+B,[(67,.5),(72,.5),(71,1),(74,1.2)],.060,-.1);bajo(x,[48,43],.056,2.4);frase('a',33.0,[(65,.7),(66,.6)],.044,.2)
# 8 la toxina: segundas y tritono, gotas
for i,m in enumerate((77,71,76,70,74,68,73,67)): nota('c',m,34.05+.36*i,.4,.026,(-1)**i*.5)
frase('a',33.9,[(53,2),(52,1.6),(50,1)],.056,0);nota('a',41,33.9,2.9,.062);nota('p',59,35.8,1,.060);nota('p',65,35.95,1,.056,.3)
nota('a',34,37.1,1.7,.074);frase('p',37.05,[(70,.25),(69,.25),(65,.25),(64,.25),(59,.8)],.066,.2)
# 9 ratones: ligero, saltado
x=39.05;frase('p',x,[(67,.25),(None,.25),(72,.25),(None,.25),(71,.5),(67,.25),(None,.25),(69,.5),(74,.5),(72,1)],.066,-.1);tres(x,[C_],.034,'p',.4);bajo(x,[48,43],.054,2)
# 10 algodoncillo: denso y sordo, luego respira
x=41.95;frase('a',x,[(57,2),(60,1.5),(59,1.5),(55,1.5),(57,1.5)],.054,.1);tres(x,[Am,F_],.036,'p',.4);bajo(x,[45,41,43],.060,2.7);frase('p',x+4*B,[(69,1),(72,.5),(71,.5),(67,1),(64,1)],.056,-.2)
# 11 cuatro retratos: canción de cuna, vidrio, ficha, aire
x=47.6;frase('p',x,[(64,1),(67,.5),(64,.9)],.060,-.1);nota('a',48,x,1.5,.042);frase('c',49.3,[(76,.5),(79,.5),(83,.5)],.028,.2);nota('a',43,49.3,1.2,.044)
tres(50.4,[G_],.038,'p',.4);frase('p',50.4,[(71,.5),(69,.5),(67,.5),(66,.5),(67,1.5)],.060,.1);frase('a',51.75,[(62,1),(59,1.3)],.044,-.2)
# 12 algodón: suave, amortiguado
x=53.35;frase('a',x,[(60,1),(64,1),(65,1.6)],.050,0);bajo(x,[41,43],.054,2)
# 13 calma: el motivo entero, tranquilo; al descuido vuelve la línea de la hifa
x=55.95;x2=frase('p',x,s1,.076,-.2);tres(x,[C_,G_],.036,'p',.4);bajo(x,[48,43],.056,3);frase('p',x2,[(66,.5),(67,.5),(69,.5)],.070,.2);frase('a',59.75,[(62,.6),(64,.6),(66,.6),(69,.8)],.056,.1)
for k,m in enumerate((36,48,55,60,64,67,74,76)): nota('a' if k<4 else 'p',m,61.6+.035*k,2.3,.056 if k<4 else .076,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(63.5,64.45,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
