# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=68.5; N=int(SR*DUR); rng=np.random.default_rng(2011); t=np.arange(N)/SR
subprocess.run(['ffmpeg','-nostdin','-y','-loglevel','error','-i','fuente/narracion.mp3','-af','atempo=1.08','-ar',str(SR),'-ac','1','-f','f32le','tmp/voz.f32'],check=True)
v=np.fromfile('tmp/voz.f32',np.float32).astype(float); voz=np.zeros(N); voz[:len(v)]=v[:N]
sfx=np.zeros((N,2)); amb=np.zeros((N,2)); air=np.zeros((N,2)); mus=np.zeros((N,2))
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
    o/=np.sqrt(np.mean(o**2))+1e-9; pon(air,o*e,t0,g) # sin-viento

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
vie=ruido(160,900);liq=ruido(120,800);sala=ruido(60,420);gri=ruido(3800,5200);aves=ruido(2500,4200)
campo=env(-1,9.9)+env(13.05,16.8)+env(62.1,80);dent=env(9.9,13.1)+env(16.7,26.0);hosp=env(25.9,40.4);noche=env(52.6,62.2)
for c in (0,1):
    d=1+.30*np.sin(2*np.pi*.11*t+c*1.7)+.18*np.sin(2*np.pi*.23*t+c)
    amb[:,c]+=.012*np.roll(vie,c*911)*campo*d+.032*np.roll(liq,c*777)*dent*(1+.14*np.sin(2*np.pi*.08*t+c*2.1))+.024*np.roll(sala,c*333)*(hosp+.6*noche)+.0026*np.roll(gri,c*500)*noche*np.clip(np.sin(2*np.pi*17*t)*np.clip(np.sin(2*np.pi*1.45*t+c*.6),0,1),0,1)
# ---- efectos en el cuadro
def frasco(te,f,g,pan=0): pon(sfx,ping(f,.8,.001,((1,1),(2.32,.5),(4.25,.25))),te,g,pan)
def paso(te,g=.05,p=0): pon(sfx,golpe(120,.10,34,1.6),te,g,p)
def patitas(t0,t1,g,pan=0):
    te=t0
    while te<t1: pon(sfx,golpe(rng.uniform(2200,3400),.012,300,1.0),te,g*rng.uniform(.5,1),pan+rng.uniform(-.2,.2));te+=rng.uniform(.035,.075)
def resuella(te,g,pan=0): # soplido del caballo por los ollares
    n=int(.75*SR);q=np.arange(n)/SR;x=fft_filtro(rng.standard_normal(n),260,1700);x/=np.sqrt(np.mean(x**2));x*=(.6+.4*np.sin(2*np.pi*23*q))*ss(0,.06,q)*np.exp(-q*5);pon(sfx,x,te,g,pan)
def monitor(te,f,g,pan=0): n=int(.09*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*f*q)*np.minimum(1,q/.004)*np.minimum(1,(n/SR-q)/.02),te,g,pan)
def apaga(te,g,pan=0): n=int(.18*SR);q=np.arange(n)/SR;x=fft_filtro(rng.standard_normal(n),700,3800);x/=np.sqrt(np.mean(x**2));pon(sfx,x*np.exp(-q*26)*np.minimum(1,q/.006),te,g,pan)
soplo(.10,.42,900,3000,.05,.7);pon(sfx,golpe(420,.07,50,1.2),.36,.10,.1);patitas(.6,1.4,.030,-.1);soplo(1.52,1.78,900,2800,.035,.7);pon(sfx,golpe(420,.06,60,1.1),1.74,.07,.1);patitas(2.3,3.1,.040,-.2)
soplo(2.9,4.6,300,900,.026,.6);paso(3.5,.07,.4);paso(4.1,.08,.3);resuella(4.75,.085,.05)
paso(5.7,.05,-.3);paso(6.2,.045,.3);soplo(6.05,6.7,500,1600,.024,.7);pon(sfx,golpe(800,.04,120,.6),6.75,.05,-.1);soplo(6.95,7.75,1400,2600,.016,.5);pon(sfx,golpe(300,.05,70,.6),7.78,.05);soplo(8.05,8.6,1400,500,.024,.3)
for i in range(5): gota(300+70*i,.030+.010*i,8.42+.24*i,-.5+.25*i);frasco(8.72+.24*i,587.3*2**([0,2,4,7,9][i]/12),.018+.004*i,-.5+.25*i)
soplo(9.7,10.4,1500,260,.045,.4)
for te in (10.1,10.9,11.7,12.5): pon(sfx,golpe(62,.22,14,.2),te,.10);pon(sfx,golpe(52,.20,15,.2),te+.20,.07) # latido
for i in range(4): pon(sfx,golpe(230,.10,40,.8),10.75+.10*i,.06,(-1)**i*.4)
for i in range(15): gota(330+26*(i%6),.024,10.95+.115*i,rng.uniform(-.7,.7))
soplo(12.8,13.4,900,300,.026,.4);resuella(13.3,.035,.4)
for i in range(11): gota(210+14*(i%4),.030,13.15+.105*i,-.2)
soplo(14.3,15.2,240,700,.026,.7);frasco(15.15,880,.022,-.2)
for i in range(11): gota(300-9*i,.026,15.45+.10*i,.2)
paso(16.2,.045,.4);soplo(16.4,17.2,300,1600,.030,.6)
for i in range(12): pon(sfx,ping(587.3*2**([0,2,4,7,9,12][i%6]/12),.3,.002),16.9+.085*i,.011,rng.uniform(-.5,.5))
soplo(18.7,20.1,240,900,.030,.85)
for te,p in ((20.12,-.5),(20.62,.5)): pon(sfx,golpe(210,.16,24,.7),te,.15,p);pon(sfx,golpe(1100,.05,110,.9),te+.03,.060,p);frasco(te+.06,1174.7 if p>0 else 880,.030,p)
soplo(21.1,23.1,260,800,.028,.8)
pon(sfx,golpe(1900,.05,130,1.2),23.5,.15,.1);pon(sfx,golpe(1250,.07,90,1.0),23.555,.14,.1);pon(sfx,golpe(150,.2,18,.6),23.56,.09);cruj(23.6,24.7,26,.030,700,3000)
frasco(24.75,784,.026,-.3);frasco(24.95,1174.7,.026,.3);soplo(25.6,26.2,1400,300,.030,.3)
for i in range(15): monitor(26.1+.62*i,988 if i%2 else 932,.013 if i<13 else .010,rng.uniform(-.6,.6))
frasco(26.45,1318.5,.016,-.1);soplo(28.6,30.4,240,900,.028,.7);soplo(33.9,35.5,300,1300,.036,.7)
for i,te in enumerate((35.85,36.05,36.3,36.45,36.6,36.75,36.9,37.05)): frasco(te+.1,587.3*2**([0,2,4,5,7,9,11,12][i]/12),.030,-.5+.14*i)
for i in range(4): monitor(37.9+.55*i,466,.016,rng.uniform(-.5,.5))
frasco(39.3,880,.034,-.2);soplo(40.0,40.7,1200,300,.030,.4)
soplo(40.75,41.85,300,2200,.046,.65);frasco(41.86,1174.7,.032,-.3);pon(sfx,golpe(300,.10,40,.6),41.86,.08,-.3);soplo(41.9,43.2,300,900,.024,.5);frasco(42.95,784,.026,.2)
soplo(44.0,45.0,400,2000,.030,.7)
for i in range(30): pon(sfx,golpe(70+3*i,.13,24,1.0),45.35+3.0*(i/30)**1.35,.050,rng.uniform(-.5,.5))
pon(sfx,golpe(85,.4,9,.5),48.5,.10);frasco(50.75,698.5,.034,-.1);frasco(50.85,1046.5,.024,.1);soplo(52.3,53.2,900,240,.030,.4)
for i in range(46): apaga(56.80+1.85*rng.random(),.026,rng.uniform(-.8,.8))
soplo(56.9,59.0,900,240,.020,.4)
soplo(59.72,59.98,900,3000,.045,.7);pon(sfx,golpe(420,.06,60,1.1),59.93,.08,.2);patitas(59.3,59.65,.022,.2)
soplo(60.3,61.1,400,2200,.040,.5)
for i in range(5): paso(60.62+.35*i,.075,(-1)**i*.25)
soplo(61.9,62.6,1200,300,.026,.4);resuella(62.95,.055,.1)
for i in range(16): pon(sfx,ping(587.3*2**([0,2,4,7,9,12][i%6]/12),.35,.002),63.5+.17*i*.7,.011,rng.uniform(-.5,.5))
patitas(62.2,65.2,.012,-.5);resuella(66.0,.030,.1)
for k,f in enumerate((146.8,220,293.7,370,440,587.3)): pon(sfx,ping(f,2.9,.03),65.5+.03*k,.036,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),66.37,.05)
# ---- música: tema propio (motivo, respuesta, secuencia, cadencia), 92 pulsos por minuto, cada parte con su textura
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
# Re menor dórico → Re mayor. Motivo del caballo: trote (corchea con puntillo) que sube una quinta y baja por grados; el alacrán, dos notas vecinas que pican.
mA=[(62,.75),(64,.25),(69,1),(67,.5),(65,.5),(64,1)];rA=[(64,.75),(65,.25),(67,1),(65,.5),(62,1.5)];sA=[(65,.75),(67,.25),(72,1),(71,.5),(69,.5),(67,1)];cA=[(67,.5),(65,.5),(64,.75),(61,.25),(62,2)]
def tres(t0,ac,v,ins='p',pan=.35): # acompañamiento 3+3+2 en corcheas; cada compás con otro orden
    x=t0
    for j,a in enumerate(ac):
        for q,k in zip((0,.5,1.5,2,3,3.5),((0,2,3,1,2,3),(0,3,2,1,3,2),(0,1,3,2,1,3),(0,2,1,3,2,1))[j%4]): nota(ins,a[k],x+q*B,1.1*B,v*(1.15 if k==0 else .85),pan*(-1)**k)
        x+=4*B
Dm=(50,57,62,65);G_=(43,55,59,62);C_=(48,55,60,64);A7=(45,55,61,64);F_=(41,57,60,65);Bb=(46,53,58,62);Am=(45,52,57,60);D_=(50,57,62,66);Em=(40,55,59,64);Gm=(43,55,58,62)
# 1 el alacrán pica (semitonos), el caballo contesta con su trote
for te,m in ((.36,75),(.50,74),(1.74,75),(1.88,74)): nota('p',m,te,.5,.062,-.3)
nota('a',38,.05,2.6,.060);tres(.10,[Dm],.030);frase('p',2.75,mA,.082,.1);nota('a',50,2.75,1.8,.040,.3);nota('a',45,4.35,1.4,.056)
# 2 cada dosis, un escalón
x=5.6;tres(x,[Dm],.044);frase('p',x,rA,.070,-.2);nota('a',43,x,1.3,.056)
for i,m in enumerate((62,64,67,69,74)): nota('p',m,8.42+.24*i,.7,.060+.006*i,-.4+.2*i)
nota('a',45,8.35,1.7,.060);nota('a',57,8.35,1.7,.036,.3)
# 3 la sangre: campanas en contratiempo, cada una un anticuerpo
x=10.1;frase('a',x,[(65,1.5),(69,1.5),(67,1),(72,1)],.050,.05);tres(x,[F_],.034,'c',.5);nota('a',41,x,2.4,.056);nota('a',48,x+4*B,.9,.050)
# 4 la bolsa: se separan dos voces, la aguda se queda y la grave regresa
x=13.1;frase('p',x,[(62,.5),(62,.5),(65,.5),(69,.5)],.060,0);frase('a',x+2*B,[(72,1),(74,1),(76,1.6)],.044,.4);frase('a',x+2*B,[(50,1),(48,1),(46,.8),(45,.8)],.056,-.4);tres(x,[Bb],.032)
# 5 la Y: tres notas que se abren (una abajo, dos arriba)
x=17.0;frase('c',x,[(62,.5),(69,.5),(74,1),(62,.5),(67,.5),(76,1)],.032,.2);frase('a',x,[(57,2),(59,2)],.046,-.2);nota('a',38,x,2.4,.060)
for te,m in ((20.12,81),(20.62,86)): nota('p',m,te,.7,.060,.3);nota('p',m-12,te,.7,.046,-.3)
nota('a',43,19.7,1.5,.056)
# 6 la pepsina: el motivo se corta en seco; quedan las dos notas de arriba
frase('p',21.45,[(62,.5),(64,.5),(65,.5),(68,1)],.066,-.2);nota('a',40,21.45,1.9,.060);nota('p',50,23.52,.3,.080);nota('p',56,23.52,.3,.060)
frase('a',24.3,[(69,1),(74,1.5)],.044,.25);nota('a',42,24.3,1.6,.050)
# 7 la pregunta queda abierta; el hospital camina quedito
frase('p',26.05,[(69,.5),(70,.5),(73,.5),(76,1.6)],.062,.1);nota('a',45,26.05,2.4,.050)
x=28.95;tres(x,[Gm,Dm],.034,'p',.45);frase('a',x+B,[(70,1.5),(69,.5),(67,1),(65,1),(64,.5),(62,1.5)],.044,-.1);bajo(x,[43,50],.050,4)
# 8 ocho de ocho: escala que sube con las luces; placebo, una sola nota
x=34.4;nota('a',41,x,2.2,.054);nota('a',57,x,2.2,.036,.3)
for i,te in enumerate((35.85,36.05,36.3,36.45,36.6,36.75,36.9,37.05)): nota('p',[62,64,65,67,69,71,72,74][i],te,.8,.052+.003*i,-.4+.11*i)
nota('a',43,36.6,1.5,.056);frase('a',38.05,[(62,1.2),(61,1.6)],.046,-.2);nota('p',69,39.2,.9,.062,.2);nota('a',45,38.05,2.0,.050)
# 9 el viaje al norte: tema entero en sol, tres por dos
x=40.55;tres(x,[G_],.046);frase('p',x,[(67,.75),(69,.25),(74,1),(72,.5),(71,.5),(69,1)],.080,.1);frase('a',x+4*B,[(74,1),(71,1)],.044,-.2);bajo(x,[43,48],.060,3)
# 10 las columnas: bajo que sube por grados, acordes pesados
for i,m in enumerate((38,40,41,43,45)): nota('a',m,45.2+i*.68,.75,.070,(-1)**i*.15)
frase('p',45.85,[(62,.5),(65,.5),(69,1),(68,.5),(65,.5),(62,1)],.066,-.1);tres(48.7,[Bb],.040);frase('a',48.7,[(70,1.5),(69,1),(65,1.5)],.044,.2);frase('p',50.75,[(72,.5),(70,.5),(69,1),(64,1)],.062,.1);nota('a',45,51.2,1.4,.056)
# 11 las velas: arco solo, coral de cuatro voces
x=52.9;frase('a',x,[(69,2),(67,1),(65,2),(64,1.6)],.052,.1);frase('a',x,[(65,2),(64,1),(62,2),(61,1.6)],.040,-.3);frase('a',x,[(50,3),(46,2),(45,1.6)],.056,0)
frase('c',57.2,[(74,.75),(69,.5),(67,.75),(62,1)],.028,.2);nota('a',38,57.0,2.3,.050)
# 12 a correr
tres(59.45,[Dm],.048);frase('p',60.75,[(69,.5),(70,.25),(69,.25),(67,.5),(73,.6)],.070,-.1);nota('a',45,60.75,1.2,.060)
# 13 regreso en re mayor
x=62.05;x2=frase('p',x,[(62,.75),(64,.25),(69,1),(67,.5),(66,.5),(64,.75),(61,.25),(62,1)],.084,-.1);frase('a',x,[(57,2),(59,1),(57,1.4)],.044,.25);tres(x,[D_],.040);bajo(x,[38,43],.062,2.5)
for k,m in enumerate((38,45,50,57,62,66,69,74)): nota('a' if k<4 else 'p',m,65.48+.035*k,2.4,.058 if k<4 else .078,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(67.5,68.45,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
# mezcla: la voz manda (baja todo lo demás mientras habla)
en=np.sqrt(np.convolve(voz**2,np.ones(2400)/2400,'same')); en=en/np.percentile(en,95); k=np.clip(en*2.2,0,1); w=int(.18*SR); k=np.convolve(k,np.hanning(w)/np.hanning(w).sum(),'same'); du=1-.42*k
rms=np.sqrt(np.mean(voz[np.abs(voz)>.01]**2)); vz=voz*(.115/rms)
fon=air*.38+amb*.54
hue=np.stack([fft_filtro(fon[:,c],300,5000) for c in (0,1)],1); fon=fon-hue*(.75*k)[:,None] # hueco para la voz mientras habla
mix=vz[:,None]+ (sfx*.95+fon)*du[:,None]+mus*(1-.25*k)[:,None]
mix[:int(.004*SR)]*=np.linspace(0,1,int(.004*SR))[:,None]; f=int(.25*SR); mix[-f:]*=np.linspace(1,0,f)[:,None]
mix.astype(np.float32).tofile('tmp/mezcla.f32'); ((sfx*.95+fon)*du[:,None]+mus*(1-.25*k)[:,None]).astype(np.float32).tofile('tmp/fondo.f32')
def lufs(p):
    r=subprocess.run(['ffmpeg','-nostdin','-hide_banner','-f','f32le','-ar',str(SR),'-ac','2','-i',p,'-af','ebur128=peak=true','-f','null','-'],capture_output=True,text=True).stderr.split('Summary:')[1]; return [l.strip() for l in r.splitlines() if 'I:' in l or 'Peak:' in l]
I=float(lufs('tmp/mezcla.f32')[0].split()[1]); g=OBJ-I
subprocess.run(['ffmpeg','-nostdin','-y','-loglevel','error','-f','f32le','-ar',str(SR),'-ac','2','-i','tmp/mezcla.f32','-af',f'volume={g}dB,aresample=192000,alimiter=limit=0.84:attack=3:release=60:level=false,aresample={SR}','-c:a','pcm_s24le','salida/mezcla.wav'],check=True)
r=subprocess.run(['ffmpeg','-nostdin','-hide_banner','-i','salida/mezcla.wav','-af','ebur128=peak=true','-f','null','-'],capture_output=True,text=True).stderr.split('Summary:')[1]; print('ganancia',round(g,2),[l.strip() for l in r.splitlines() if 'I:' in l or 'Peak:' in l or 'LRA:' in l]); print('fondo solo',lufs('tmp/fondo.f32'))
