# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=64.7083333; N=int(SR*DUR); rng=np.random.default_rng(2010); t=np.arange(N)/SR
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
sala=ruido(60,420);liq=ruido(120,800);burb=ruido(300,1600);cuarto=ruido(160,900);regad=ruido(700,5200)
cas=env(-1,8.1)+env(19.6,23.0)+env(42.8,46.3)+env(55.8,80);mic=env(8.1,11.6)+env(15.7,19.6);cor=env(11.6,15.7)+env(23.0,30.9);lab=env(30.9,42.8);alb=env(46.3,51.3);reg=env(51.2,54.0,.4,1.0)
for c in (0,1):
    amb[:,c]+=.022*np.roll(sala,c*333)*(cas+1.2*lab)+.028*np.roll(liq,c*777)*(mic+.6*cor+.8*alb)*(1+.14*np.sin(2*np.pi*.08*t+c*2.1))+.008*np.roll(burb,c*99)*(mic+alb)*(.6+.4*np.sin(2*np.pi*.7*t+c))+.006*np.roll(cuarto,c*911)*(cas+lab)+.015*np.roll(regad,c*501)*reg
# ---- efectos en el cuadro
def tac(te,g=.1,p=0,f=1500): pon(sfx,golpe(f,.05,110,.7),te,g,p);pon(sfx,golpe(230,.09,40,.4),te,g*.8,p)
def crece(t0,t1,n,g,f=392): # la uña que crece: roce fino con notas que suben
    for i in range(n): pon(sfx,ping(f*2**([0,2,4,7,9,12,14,16,19][i%9]/12),.4,.004),t0+(t1-t0)*i/n,g,-.4+.8*i/n)
soplo(0,.45,1800,500,.022,.8);tac(.42,.15,-.3);tac(.77,.075,-.25,1700);tac(1.08,.035,-.2,1800)
for i in range(14): te=2.87+.108*i;pon(sfx,golpe(900+25*i,.045,120,1.1),te,.060,-.4+.06*i);cruj(te,te+.03,2,.018,2500,7000)
crece(3.0,4.6,6,.009);soplo(4.7,6.2,300,900,.026,.6);soplo(7.7,8.5,1200,300,.032,.4)
cruj(8.2,11.5,60,.012,400,1600)
for i in range(16): gota(300+35*(i%7),.016,8.5+.19*i,rng.uniform(-.6,.6))
soplo(11.3,12.1,300,1300,.030,.5);pon(sfx,golpe(90,.4,8,.4),13.0,.09);cruj(13.0,15.7,70,.020,500,2600)
soplo(15.3,16.1,1400,260,.034,.5)
for i in range(26): gota(420+45*(i%6),.017,16.1+.13*i,rng.uniform(-.6,.6))
cruj(16.4,19.6,80,.028,700,4200)
soplo(19.2,19.9,300,1200,.026,.5);cruj(20.0,21.4,20,.012,600,2000);pon(sfx,golpe(110,.4,9,.6),21.45,.10)
for te in (22.32,22.45,22.62): cruj(te,te+.08,9,.050,1200,6000)
pon(sfx,golpe(330,.08,45,1.0),22.34,.09)
soplo(22.6,23.4,1200,300,.028,.4);soplo(23.4,24.6,900,200,.030,.35)
for i in range(9): pon(sfx,ping(784*2**(-[0,2,3,5,7,8,10,12,14][i]/12),.35,.003),23.45+.11*i,.010,rng.uniform(-.5,.5))
crece(26.6,28.4,7,.009,330);pon(sfx,golpe(98,.6,6,.2),28.65,.11);soplo(28.3,29.0,300,1100,.022,.7);crece(29.0,30.9,12,.013,392);cruj(29.0,30.9,24,.011,500,1700)
soplo(30.5,31.4,1300,300,.030,.4)
for i in range(11): tac(31.15+.085*i,.022,-.5 if i%2 else .5,700)
soplo(33.5,34.7,300,900,.024,.6);tac(34.95,.05,-.1,2100);soplo(35.0,36.1,2400,3600,.020,.5);tac(36.18,.03,-.1,2100)
soplo(36.5,37.2,900,300,.024,.4)
for i in range(14): pon(sfx,golpe(1900,.03,160,.5),37.5+2.0*i/14,.030,-.4)
for i in range(7): pon(sfx,golpe(1500,.03,160,.5),40.8+1.35*i/7,.030,.4)
pon(sfx,ping(784,.8,.003),39.6,.024,-.3);pon(sfx,ping(587.3,.8,.003),42.2,.024,.3)
soplo(42.4,43.2,300,1000,.026,.5);crece(43.1,45.9,18,.012,330)
for i in range(3): soplo(43.1+.93*i,44.0+.93*i,400,1100,.016,.5)
soplo(46.0,48.5,260,1000,.040,.55)
for i in range(5): gota(260+30*i,.030,46.5+.42*i,-.5+.25*i)
pon(sfx,golpe(82,.5,7,.4),48.5,.12);cruj(48.6,51.1,50,.020,600,2600)
soplo(51.0,51.95,700,240,.030,.7);pon(sfx,golpe(120,.25,14,1.0),51.94,.18,-.3);cruj(51.95,52.5,40,.030,1500,7000,-.3)
for i in range(7): gota(500+60*(i%4),.022,52.05+.09*i,rng.uniform(-.7,.7))
soplo(53.4,54.3,300,1000,.022,.6);pon(sfx,golpe(190,.12,26,.8),54.2,.07,.2);cruj(54.2,55.6,18,.012,600,2000)
soplo(55.4,56.1,1100,300,.026,.4);tac(56.4,.05,-.2,900)
crece(57.9,61.3,20,.012,392);pon(sfx,ping(1174.7,1.2,.003),61.35,.024)
for k,f in enumerate((98,196,246.9,293.7,392,587.3)): pon(sfx,ping(f,2.7,.03),61.80+.03*k,.036,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),62.62,.05)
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
# Sol mayor, compás de 3. Motivo de la uña: sube despacio por grado y se detiene (paciencia). El hongo la dobla en menor con segundas.
B=60/96
def vals(t0,ac,v,ins='p',pan=.35): # bajo y desgranado de 3; el orden cambia cada compás
    x=t0
    for j,a in enumerate(ac):
        for q,k in zip((0,1,1.5,2,2.5),((0,2,3,1,2),(0,1,3,2,3),(0,3,2,1,2),(0,2,1,3,1))[j%4]): nota(ins,a[k],x+q*B,1.1*B,v*(1.15 if k==0 else .85),pan*(-1)**k)
        x+=3*B
G_=(43,50,55,59);D_=(42,50,57,62);Em=(40,52,55,59);C_=(48,55,60,64);Am=(45,52,57,60);Bm=(47,54,59,62);Gm=(43,50,55,58);Eb=(39,51,55,58);Cm=(48,55,60,63);A_=(45,52,57,61);D7=(50,57,60,66)
m1=[(67,1),(69,1),(71,1.5),(69,.5),(71,2)];r1=[(74,1),(71,1),(69,1.5),(67,.5),(69,2)];s1=[(69,1),(71,1),(72,1.5),(71,.5),(74,2)];c1=[(72,.5),(71,.5),(69,1),(66,1),(67,3)]
# 1 gancho: pregunta ligera; el año entero queda en una nota larga
frase('p',.42,m1,.078,-.2);vals(.42,[G_,Em],.036);bajo(.42,[43,40],.054,3);frase('c',2.88,[(79,.5),(83,.5),(81,.5),(78,.5)],.024,.3)
frase('p',4.6,r1,.072,-.1);vals(4.6,[C_,D_],.034,'p',.45);bajo(4.6,[48,42],.054,3);frase('a',5.9,[(62,1.5),(64,1.5)],.040,.2)
# 2 cultivo: el mismo motivo en menor, voces que se ramifican en canon
x=8.1;frase('p',x,[(m-(1 if m in(71,64) else 0),p) for m,p in m1],.068,-.35);frase('p',x+1.5*B,[(m-12-(1 if m in(71,) else 0),p) for m,p in m1[:4]],.052,.35);vals(x,[Gm,Eb],.030,'c',.5);bajo(x,[43,39],.058,2.8)
# 3 entra: línea que baja y se mete por debajo
x=11.65;frase('a',x,[(62,1),(60,1),(58,1),(57,1.4),(55,1.4)],.054,.1);vals(x,[Cm,Gm],.036,'p',.4);bajo(x,[36,43],.058,3.1)
# 4 enzimas: notas cortas que muerden, con el bajo quieto
for i,m in enumerate((79,78,75,74,72,70,75,74,69,67,66,63)): nota('p' if i%3 else 'c',m,15.8+.31*i,.5,.050 if i%3 else .022,(-1)**i*.45)
frase('a',15.75,[(51,3),(50,3)],.054,0);nota('a',39,15.75,1.9,.056);nota('a',38,17.65,1.8,.056)
# 5 daño: tres golpes, tres acordes
for te,a in ((20.26,Eb),(21.41,Cm),(22.30,(38,50,56,60))):
    for k,m in enumerate(a): nota('p',m+(12 if k>1 else 0),te+.03*k,1.0,.062,(-1)**k*.3)
nota('a',39,19.7,1.7,.050);nota('a',36,21.4,.9,.054);nota('a',38,22.3,.9,.054)
# 6 la pregunta: suspendida, casi sola
frase('p',23.2,[(62,1),(67,1),(69,1),(66,1.2)],.066,.1);nota('a',50,23.2,2.4,.040)
# 7 la raíz: el motivo nace desde abajo y sube en secuencia a mayor
x=25.75;frase('a',x,[(55,1),(57,1),(59,2),(60,.6)],.050,-.2);vals(x,[Em,C_],.032);bajo(x,[40,48],.052,2.4)
x=28.6;x2=frase('p',x,[(m-5,p*.62) for m,p in m1],.074,-.1);vals(x,[G_,D_],.036,'p',.45);bajo(x,[43,50],.054,1.9);frase('p',29.5,[(72,.5),(74,.5),(76,.5),(78,.7)],.060,.3)
# 8 el estudio: pulso claro, voces que contestan de un lado y del otro
x=30.95;vals(x,[C_,G_,Am],.040,'p',.55)
for i,(m,p) in enumerate(((76,-.5),(72,.5),(74,-.5),(71,.5),(72,-.5),(69,.5))): nota('p',m,x+.62*i,.9,.054,p)
bajo(x,[48,43,45],.054,3);frase('a',34.9,[(66,1),(69,1),(72,1.2)],.044,.1);nota('a',38,35.0,1.7,.050)
# 9 la carrera: manos en notas rápidas, pies a la mitad
x=36.95;frase('p',x,[(74,.5),(76,.5),(78,.5),(79,.5),(81,.5),(83,1)],.062,-.35);vals(x,[G_,Bm],.034);bajo(x,[43,47],.052,2.6)
x=40.3;frase('p',x,[(62,1),(64,1),(66,1),(67,1)],.066,.35);vals(x,[C_],.032);bajo(x,[48,38],.052,2.0)
# 10 el año: el motivo completo sube una octava
x=42.9;frase('p',x,[(55,.5),(59,.5),(62,.5),(67,.5),(69,.5),(71,1)],.068,-.2);vals(x,[G_,C_],.036,'p',.45);bajo(x,[43,48],.054,2.6);frase('a',44.4,[(74,1.4),(76,1.4)],.038,.2)
# 11 regresa: paseo tranquilo y, en el quinto, se nubla
x=46.4
for i,m in enumerate((71,72,74,76)): nota('p',m,x+.46*i,.8,.062,-.5+.3*i)
nota('p',70,48.45,1.6,.066,.3);nota('p',63,48.48,1.6,.052,.1);vals(46.4,[Am],.034);nota('a',45,46.4,1.8,.050);bajo(48.45,[39,38],.056,2.2);frase('a',49.2,[(58,1),(57,1),(54,1)],.046,-.1)
# 12 cuidado: paso firme
x=51.4;frase('p',x,[(67,.5),(71,.5),(74,1),(72,.5),(71,.5),(69,1)],.064,-.1);vals(x,[G_,C_],.038,'p',.4);bajo(x,[43,48],.054,3);frase('p',53.85,[(72,.5),(76,.5),(74,1),(69,1)],.058,.2);nota('a',45,54.9,1.0,.048)
# 13 cierre: motivo, respuesta y cadencia
x=55.95;x=frase('p',x,s1[:4],.074,-.2);vals(55.95,[C_,G_],.036,'p',.45);bajo(55.95,[48,43],.054,3);x=59.0;frase('p',x,[(74,.75),(72,.75),(71,.75),(69,.75),(66,1.2)],.072,.1);vals(x,[Am,D7],.036,'p',.45);bajo(x,[45,38],.056,2.2);frase('a',59.7,[(60,1.5),(57,1.6)],.042,-.2)
for k,m in enumerate((31,43,50,55,59,62,67,71,79)): nota('a' if k<4 else 'p',m,61.8+.035*k,2.3,.052 if k<4 else .070,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(63.7,64.65,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
