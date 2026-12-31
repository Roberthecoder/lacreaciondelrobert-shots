# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=71.0; N=int(SR*DUR); rng=np.random.default_rng(1983); t=np.arange(N)/SR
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
liq=ruido(120,800);sala=ruido(60,420);vie=ruido(160,900);gri=ruido(3800,5200)
agua=env(8.5,11.3)+env(13.05,44.2)+env(48.5,56.8);lab=env(-1,8.6)+env(11.2,13.2)+env(62.9,80);campo=env(44.1,48.6);noche=env(56.7,63.0)
for c in (0,1):
    d=1+.30*np.sin(2*np.pi*.11*t+c*1.7)+.18*np.sin(2*np.pi*.23*t+c)
    amb[:,c]+=.026*np.roll(liq,c*777)*agua*(1+.14*np.sin(2*np.pi*.08*t+c*2.1))+.020*np.roll(sala,c*333)*lab+.012*np.roll(vie,c*911)*campo*d+.0024*np.roll(gri,c*500)*noche*np.clip(np.sin(2*np.pi*17*t)*np.clip(np.sin(2*np.pi*1.45*t+c*.6),0,1),0,1)
# motor del coche: ruido grave que respira con la curva, sin nota fija
mo=fft_filtro(rng.standard_normal(N),70,240);mo/=np.sqrt(np.mean(mo**2));rod=ruido(300,1500)
for c in (0,1): amb[:,c]+=noche*(.050*mo*(1+.35*np.sin(2*np.pi*.33*t))*(1+.3*np.sin(2*np.pi*(26*t+1.5*np.sin(2*np.pi*.21*t))))+.010*np.roll(rod,c*400))
# ---- efectos en el cuadro
def vidrio(te,f,g,pan=0): pon(sfx,ping(f,.8,.001,((1,1),(2.32,.5),(4.25,.25))),te,g,pan)
def tic(te,f,g,pan=0): pon(sfx,golpe(f,.05,95,.7),te,g,pan)
def burb(te,g,pan=0): gota(rng.uniform(180,420),g,te,pan)
soplo(.02,.9,300,1500,.030,.7);vidrio(.12,1480,.030,.1);gota(520,.05,.35);soplo(1.0,2.2,260,700,.018,.8)
for k in range(7):
    te=2.50+.28*k
    for j in range(min(8,1+k)): pon(sfx,ping(587.3*2**([0,2,4,7,9,12,14][k]/12),.35,.003),te+.03*j,.013,(-1)**j*min(.8,.12*(k+1)))
soplo(2.4,4.7,300,2400,.034,.9);pon(sfx,golpe(90,.35,11,.3),4.6,.10)
soplo(5.45,6.1,1800,500,.030,.4);cruj(5.7,6.5,10,.020,900,3000);gota(300,.10,6.62);gota(420,.07,6.74,.2);soplo(6.65,7.5,500,240,.030,.2)
for i in range(16): burb(6.9+.10*i,.014,rng.uniform(-.5,.5))
for i in range(14): pon(sfx,ping(880*2**([0,3,7,10][i%4]/12),.3,.003),6.9+.11*i,.008,rng.uniform(-.7,.7))
soplo(8.3,9.0,260,1300,.030,.6);pon(sfx,golpe(130,.25,14,.7),8.78,.09,-.3);soplo(8.8,10.1,500,1500,.026,.6)
for i in range(18): tic(10.08+.072*i,700+35*i,.030,(-1)**i*.35)
soplo(11.1,11.5,1400,400,.024,.4);pon(sfx,golpe(420,.06,60,1.),11.2,.05)
for k in range(5): pon(sfx,ping(440*2**([0,2,4,7,9][k]/12),.4,.004),11.37+.22*k,.016+.004*k,-.4+.2*k);pon(sfx,golpe(70,.16,20,.2),11.37+.22*k,.05)
vidrio(12.44,1318.5,.040,-.2);vidrio(12.50,1760,.030,.3);soplo(12.1,12.9,500,3000,.030,.45)
soplo(14.3,15.6,200,1100,.040,.6);cruj(14.6,16.2,16,.012,500,1800)
for i in range(30): tic(16.0+1.5*(i/30)**.8,1500-24*i,.034,(-1)**i*min(.8,.05*i))
soplo(16.0,17.7,300,1700,.040,.55);pon(sfx,golpe(75,.4,9,.3),17.45,.11)
soplo(19.4,20.6,1500,240,.034,.3);soplo(20.8,22.4,300,900,.020,.8)
for te,p,f in ((22.42,-.4,220),(22.85,.4,262)):
    pon(sfx,golpe(f,.14,26,.7),te,.13,p);vidrio(te+.03,f*4,.022,p)
soplo(24.9,25.9,300,800,.026,.6);soplo(25.7,26.6,240,700,.034,.8);pon(sfx,golpe(120,.22,16,.5),26.58,.12,-.3)
def frente(x): return 10+7*np.clip((x-26.75)/1.5,0,1)+29*.4*np.clip((x-27.9)/1.85,0,1)**3+29*.6*ss(28.1,29.7,x)
fq=np.linspace(26.7,29.8,4000);fv=frente(fq)
for n in range(11,46): tic(float(fq[np.argmax(fv>=n)]),900+[0,140,260,420][int(azar(n,77)*3.999)],.045 if n<18 else .024,(-1)**n*.3)
for te,k in ((31.17,1),(31.80,2),(32.50,3)):
    pon(sfx,golpe(95,.28,13,.3),te,.12)
    for j in range(2**k): pon(sfx,ping(523.3*2**([0,4,7,12,2,9,14,16][j]/12),.5,.003),te+.035*j,.018,(-1)**j*.15*(j+1)*.5)
soplo(33.1,35.15,200,3200,.050,.93)
for i in range(27): pon(sfx,ping(392*2**([0,2,4,7,9][i%5]/12+i//5*.4),.22,.002),33.40+.0623*i,.014,rng.uniform(-.8,.8))
pon(sfx,golpe(58,.7,6,.3),35.04,.16);vidrio(35.05,1568,.026,-.3);vidrio(35.1,1174.7,.026,.3)
soplo(36.2,37.8,260,1000,.034,.7);cruj(37.4,38.9,14,.014,400,1500);soplo(39.35,40.2,260,1200,.040,.7);cruj(39.7,40.6,16,.018,400,1500)
cruj(41.2,43.4,34,.024,350,1700);soplo(40.9,43.6,1200,220,.036,.3)
for i in range(9): pon(sfx,golpe(rng.uniform(110,210),.12,28,.8),41.3+.24*i,.06,rng.uniform(-.6,.6))
soplo(44.0,45.4,300,1300,.030,.5)
for i in range(26): burb(44.6+.15*i,.022*rng.uniform(.4,1),rng.uniform(-.7,.7))
soplo(48.0,48.8,1500,250,.050,.6);gota(260,.09,48.45);gota(380,.06,48.6,.3)
for i in range(16): burb(48.8+.26*i,.018,rng.uniform(-.7,.7))
soplo(52.4,53.4,250,1300,.036,.8);pon(sfx,golpe(100,.3,12,.4),53.4,.10);vidrio(53.95,784,.030,-.2);vidrio(54.0,1174.7,.022,.2)
soplo(54.4,55.3,240,1200,.038,.8);soplo(55.9,56.4,300,1200,.030,.7);pon(sfx,golpe(150,.2,18,.4),55.42,.09);vidrio(55.45,987.8,.026)
soplo(56.6,57.5,500,1100,.030,.5)
for i in range(16): pon(sfx,ping(587.3*2**([0,2,4,7,9,12][i%6]/12),.35,.003),57.8+.05*i,.012,-.5+.06*i)
vidrio(58.95,1174.7,.030,-.4);vidrio(58.98,1174.7,.030,.4);soplo(58.8,59.8,400,1800,.026,.5)
soplo(61.0,62.4,260,1900,.030,.8)
for k,f in enumerate((392,493.9,587.3,784)): vidrio(62.0+.06*k,f*2,.016,(-1)**k*.3)
soplo(62.6,63.3,1300,300,.028,.4)
for i in range(20): pon(sfx,ping(587.3*2**([0,2,4,7,9,12][i%6]/12),.35,.002),63.6+.16*i,.011,rng.uniform(-.7,.7))
for k,f in enumerate((196,293.7,392,493.9,587.3,784)): pon(sfx,ping(f,2.9,.03),68.0+.03*k,.034,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),68.87,.05)
# ---- música: tema propio (motivo, respuesta, secuencia, cadencia), 104 pulsos por minuto, cada parte con su textura
from collections import defaultdict
B=60/104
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
# Sol mayor con mi menor. El tema es la PCR hecha música: una voz sola que se copia en canon (1, 2, 4 voces). Quinta que sube y vuelve por grados.
mA=[(67,.5),(74,1),(71,.5),(72,.5),(69,.5),(71,1)];rA=[(71,.5),(69,.5),(66,.5),(67,.5),(64,1),(62,1)];sA=[(69,.5),(76,1),(72,.5),(74,.5),(71,.5),(72,1)];cA=[(74,.5),(72,.5),(69,.5),(66,.5),(67,2)]
def tres(t0,ac,v,ins='p',pan=.35):
    x=t0
    for j,a in enumerate(ac):
        for q,k in zip((0,1,1.5,2.5,3,3.5),((0,2,1,3,2,1),(0,3,1,2,3,2),(0,1,2,3,1,2),(0,2,3,1,2,3))[j%4]): nota(ins,a[k],x+q*B,1.1*B,v*(1.15 if k==0 else .85),pan*(-1)**k)
        x+=4*B
G_=(43,55,59,62);Em=(40,55,59,64);C_=(48,55,60,64);D_=(50,57,62,66);Am=(45,57,60,64);Bm=(47,54,59,62);F_=(41,57,60,65);B7=(47,57,63,66);Cm=(48,55,60,63);Eb=(51,58,63,67)
# 1 una voz de cristal sola; desde que se copia, dos y luego cuatro
frase('c',.12,mA,.046,0);nota('a',43,.1,2.3,.050)
frase('c',2.50,sA,.040,-.3);frase('p',2.50+B,sA,.058,.3,-12);nota('a',45,2.5,1.4,.056);frase('p',3.65,[(72,.5),(74,.5),(76,.5),(79,1)],.062,-.4);frase('a',3.95,[(64,1),(66,1),(67,1.4)],.042,.4);nota('a',50,4.0,1.7,.056)
# 2 el hisopo y el virus: mi menor, con la segunda menor que incomoda
x=5.85;tres(x,[Em,C_],.036);frase('a',x+B,[(71,1.5),(72,.5),(71,1),(67,1.5)],.046,-.1);nota('a',40,x,2.2,.056);nota('a',36,x+4*B,2.2,.050)
frase('p',8.75,[(64,.5),(65,.5),(64,.5),(70,1)],.058,-.3);nota('a',41,8.7,1.4,.052);frase('a',10.05,[(69,.5),(71,.5),(72,.5),(74,1)],.046,.2);nota('a',45,10.05,1.3,.052)
# 3 la máquina: cinco escalones
for k,m in enumerate((62,64,67,69,71)): nota('p',m,11.37+.22*k,.6,.050+.006*k,-.4+.2*k);nota('p',m-12,11.37+.22*k,.5,.036,.2)
nota('a',50,11.3,1.2,.050);nota('c',74,12.46,1.2,.040,.2);nota('a',43,12.46,.9,.056);nota('a',59,12.46,.9,.036,-.3)
# 4 separar: dos voces salen de la misma nota y se alejan
x=13.2;tres(x,[Am,B7],.034);nota('a',45,x,2.2,.054);nota('a',47,x+4*B,2.4,.054);frase('p',14.4,[(69,.5),(68,.5),(69,.5),(71,.5)],.056,0)
frase('a',15.95,[(69,.5),(71,.5),(72,.5),(74,.5),(76,1),(79,1)],.050,.45);frase('a',15.95,[(69,.5),(67,.5),(64,.5),(62,.5),(57,1),(52,1)],.050,-.45)
# 5 pegar: bajan de temperatura y dos llamadas encajan
x=18.4;tres(x,[C_,G_],.036,'p',.45);frase('a',x,[(76,1.5),(74,.5),(71,1),(69,1),(67,2)],.044,.1);nota('a',36,x,2.2,.052);nota('a',43,x+4*B,2.2,.052)
frase('p',22.42-2*B,[(62,.5),(64,.5),(66,.5),(67,.5),(74,.9)],.064,-.4);frase('p',22.85-1.5*B,[(74,.5),(72,.5),(71,.5),(79,1)],.058,.4);nota('a',50,21.4,2.3,.050)
# 6 copiar: letra por letra, corcheas que aprietan el paso
x=23.95;tres(x,[Em],.040);frase('a',x,[(67,1),(71,1),(74,2)],.044,-.2);nota('a',40,x,2.4,.054)
sec=[64,67,71,69,72,71,74,72,76,74,71,72,69,71,67,69,72,74,76,78,79];x=26.65
for i,m in enumerate(sec): nota('p',m,x,.5,.058+.0012*i,(-1)**i*.3);x+=.5*B*(1 if i<8 else .5)
bajo(26.6,[45,47,48,50],.056,1.3);nota('a',57,26.6,1.4,.034,.3);nota('a',62,28.2,1.4,.036,-.3)
# 7 cada ciclo duplica: el tema en canon a dos, a cuatro; todo sube hasta el acorde grande
frase('p',29.75,mA,.066,-.3);nota('a',43,29.75,1.4,.052)
frase('p',31.17,[(67,.5),(74,.5)],.060,-.4);frase('c',31.17+.5*B,[(67,.5)],.036,.4)
frase('p',31.80,[(69,.5),(76,.5)],.060,.4);frase('c',31.80+.25*B,[(69,.5),(76,.5)],.036,-.4);frase('p',32.50,[(71,.5),(78,.5),(74,.5)],.064,-.4);frase('c',32.50+.25*B,[(71,.5),(78,.5),(74,.5)],.038,.4);frase('a',31.17,[(55,1.1),(57,1.2),(59,1.5)],.046,0);bajo(31.17,[40,41,43],.056,1.1)
for i in range(13): nota('p',[62,66,69,72,74,78,69,74,76,78,81,78,81][i],33.38+.125*i,.4,.050+.002*i,(-1)**i*.5)
nota('a',50,33.35,1.7,.060);nota('a',57,33.35,1.7,.040,.4);nota('a',66,33.9,1.1,.036,-.4)
for k,m in enumerate((43,50,59,62,67,71,74,79)): nota('a' if k<4 else 'p',m,35.04+.02*k,1.5,.054 if k<4 else .066,(-1)**k*.4)
# 8 la pregunta: acorde sin resolver; luego el tema se deshace
frase('p',36.75,[(66,.5),(67,.5),(70,.5),(76,1.5)],.060,.1);nota('a',46,36.7,2.0,.052);nota('a',52,36.7,2.0,.036,.3);frase('p',39.0,[(76,.5),(75,.5),(70,.5),(67,1)],.054,-.2);nota('a',45,38.9,1.8,.052)
frase('a',40.8,[(74,.75),(70,.75),(69,.5),(66,1)],.050,.1,-1);frase('a',41.2,[(62,1),(60,1),(58,1),(55,1.6)],.044,-.3,-1);frase('p',42.9,[(63,.5),(None,.25),(60,.5),(None,.5),(54,.8)],.056,.2);bajo(40.8,[39,38,36],.056,1.8)
# 9 Yellowstone: se abre el cielo; arco amplio
x=44.25;tres(x,[Eb,Cm],.040,'p',.5);frase('a',x,[(67,1.5),(70,.5),(75,2),(74,1),(72,1),(67,1.4)],.052,.1);frase('a',x+4*B,[(60,2),(63,1.4)],.036,-.3);bajo(x,[39,36],.058,4)
x=48.6;frase('c',x,[(67,1),(74,.5),(71,.5),(72,1),(69,1)],.034,.2);tres(x,[C_,D_],.032);frase('a',50.9,[(69,1),(71,1),(72,1),(74,1)],.044,-.1);nota('a',48,x,2.2,.050);nota('a',50,x+4*B,2.2,.052)
# 10 la Taq: el tema firme, en dos octavas, sin moverse aunque cambie el calor
x=53.35;frase('p',x,mA,.076,.15);frase('p',x,mA,.056,-.25,-12);nota('a',43,x,2.2,.060);frase('p',55.42,[(74,.5),(74,.5),(79,1.2)],.072,.1);nota('a',50,55.42,1.2,.056);nota('a',59,55.42,1.2,.036,.3)
# 11 de noche: bajo pulsado que camina, tema largo; amanece en sol
x=56.8;wal=[45,52,55,57,41,48,53,52,48,55,52,50,43,50,47,50]
for i,m in enumerate(wal): nota('p',m,x+i*.5*B*1.0,.5,.066*(1.1 if i%4==0 else .85),-.1)
frase('a',57.3,[(64,1),(69,1),(72,1),(71,.5),(69,.5)],.046,.15);frase('c',58.42,[(76,.5),(79,.5),(81,1)],.030,-.3);frase('c',58.42+B,[(76,.5),(79,.5),(81,1)],.030,.3)
x=61.3;bajo(60.15,[36],.050,2);frase('a',60.3,[(67,.75),(69,.75),(71,.5)],.044,.1);tres(61.95,[G_],.040);frase('a',61.6,[(74,1),(79,1.4)],.050,.1);nota('a',43,61.95,1.5,.058);nota('a',50,61.95,1.5,.040,-.3)
# 12 regreso: el tema completo y su copia
x=63.05;frase('p',x,mA+[(69,.5),(66,.5),(67,.5),(69,.5)],.074,-.35);frase('c',x+B,mA,.036,.35);tres(x,[C_,D_],.036);bajo(x,[36,38],.058,4);frase('a',x+2*B,[(64,2),(66,2),(69,1.5)],.040,.2)
for k,m in enumerate((31,43,50,55,59,62,67,71,74,79)): nota('a' if k<5 else 'p',m,67.98+.03*k,2.6,.054 if k<5 else .072,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(70.0,70.95,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
