# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=68.5; N=int(SR*DUR); rng=np.random.default_rng(1992); t=np.arange(N)/SR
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
vie=ruido(160,900);liq=ruido(120,800);sala=ruido(60,420);burb=ruido(300,1600);gri=ruido(3800,5200)
des=env(-1,9.9)+env(47.1,48.8)+env(56,80);dent=env(9.9,25.1)+env(31.4,41.8)+env(50.7,56);lab=env(25.1,31.4)+env(48.8,50.7);noc=env(41.8,47.1)
for c in (0,1):
    d=1+.30*np.sin(2*np.pi*.11*t+c*1.7)+.18*np.sin(2*np.pi*.23*t+c)
    amb[:,c]+=.017*np.roll(vie,c*911)*des*d+.0032*np.roll(gri,c*500)*(des+.8*noc)*np.clip(np.sin(2*np.pi*17*t)*np.clip(np.sin(2*np.pi*1.45*t+c*.6),0,1),0,1)
    amb[:,c]+=.034*np.roll(liq,c*777)*dent*(1+.14*np.sin(2*np.pi*.08*t+c*2.1))+.024*np.roll(sala,c*333)*(lab+.8*noc)+.011*np.roll(burb,c*99)*env(48.8,50.7)*(.6+.4*np.sin(2*np.pi*3.1*t+c))
# ---- efectos en el cuadro
def lengua(te,g=.05): soplo(te,te+.26,900,3200,g,.5);pon(sfx,golpe(330,.08,50,1.2),te+.18,g*.9);soplo(te+.55,te+.82,2600,800,g*.7,.4)
def paso(te,g=.05,p=0): pon(sfx,golpe(120,.10,34,1.6),te,g,p);cruj(te,te+.10,5,g*.35,900,4200,p)
def tijera(te,g,pan=0): pon(sfx,golpe(1900,.05,130,1.2),te,g,pan);pon(sfx,golpe(1250,.07,90,1.0),te+.055,g*.9,pan)
def frasco(te,f,g,pan=0): pon(sfx,ping(f,.8,.001,((1,1),(2.32,.5),(4.25,.25))),te,g,pan)
pon(sfx,golpe(95,.35,10,.3),.0,.10);lengua(.0,.055);lengua(1.35,.06);soplo(2.2,2.7,500,900,.022)
for i in range(4): gota(300+30*i,.012,2.6+.28*i)
gota(330,.17,3.98);gota(620,.08,4.07);frasco(4.0,1174.7,.030);frasco(4.12,1760,.020,.2);soplo(4.1,5.3,400,1700,.020)
P=1.35
for i in range(8): # pasos de las patas en el momento en que bajan
    te=5.6+.12+i*P/2
    if te<9.9: paso(te,.050 if i%2 else .042,(-1)**i*.35)
lengua(6.5,.034);lengua(8.5,.034);soplo(9.5,10.2,1500,260,.045,.4)
for i in range(16): gota(240+22*(i%5),.022,10.15+.11*i,rng.uniform(-.6,.6))
for i in range(22): pon(sfx,ping(784*2**([0,3,5,7,10][i%5]/12),.28,.002),11.45+.070*i,.010,rng.uniform(-.6,.6))
soplo(12.0,13.3,300,900,.032)
for te in (13.55,14.35,15.15,15.95): pon(sfx,golpe(62,.22,14,.2),te,.10);pon(sfx,golpe(52,.20,15,.2),te+.20,.07) # latido de la arteria
for i in range(20): pon(sfx,ping(1046.5*2**([0,2,4,7,9][i%5]/12),.35,.002),15.05+.06*i,.010,rng.uniform(-.7,.7))
soplo(16.3,17.3,1600,240,.050,.35);soplo(17.0,18.6,260,900,.026,.7);pon(sfx,golpe(150,.18,20,.5),18.55,.05);tijera(19.02,.17);tijera(19.10,.06,.3)
soplo(19.3,20.1,700,2200,.028)
for te,p in ((20.15,.4),(20.5,.4),(20.85,-.4)): tijera(te,.11,p);pon(sfx,ping(587.3*2**(-(te-20.15)*4/12),.4,.002),te+.03,.018,p)
soplo(21.5,22.3,1400,300,.032,.3);soplo(22.0,23.9,240,760,.030,.85)
for i in range(4): pon(sfx,golpe(58,.20,15,.2),23.9+.36*i,.085*(1-.12*i))
soplo(24.7,25.4,800,2600,.036,.6)
for i in range(1,5):
    te=25.35+.62*i;pon(sfx,golpe(420,.05,60,.8),te-.22,.026,-.2);gota(520+70*i,.13,te+.26);frasco(te+.27,1318.5*2**([0,2,5,9][i-1]/12),.022,.1)
for k,f in enumerate((659.3,880,1318.5)): pon(sfx,ping(f,1.6,.02),29.1+.09*k,.030,(-1)**k*.3)
soplo(30.2,31.5,300,2400,.055,.85)
for i in range(39): # una nota por aminoácido, como se van armando en la imagen
    u=(i+.5)/39;x=.5-np.sin(np.arcsin(1-2*u)/3);pon(sfx,ping(440*2**([0,3,5,7,10,12][i%6]/12+(i//13)*.0),.22,.001),31.2+1.25*x,.013,rng.uniform(-.5,.5))
soplo(33.0,34.5,900,240,.026,.4);soplo(34.0,35.6,900,240,.026,.4)
for te,p in ((34.55,-.35),(35.75,.35)): pon(sfx,golpe(210,.16,24,.7),te,.13,p);pon(sfx,golpe(1100,.05,110,.9),te+.05,.055,p);frasco(te+.10,880 if p<0 else 1174.7,.030,p);soplo(te+.1,te+1.0,1500,240,.026,.2)
for i in range(18): gota(420+30*(i%6),.018,35.2+.11*i,rng.uniform(-.6,.6))
soplo(37.1,37.9,500,2600,.032,.7);frasco(37.75,698.5,.03,-.1);frasco(38.35,1046.5,.03,.1)
soplo(39.2,40.3,260,900,.026,.7)
for te in (40.55,41.0): tijera(te,.10);pon(sfx,ping(1480,.5,.001,((1,1),(1.51,.6),(2.7,.3))),te+.05,.045,.1);pon(sfx,golpe(150,.16,24,.4),te,.06)
soplo(41.1,41.9,600,2600,.036,.7)
are=ruido(2600,7000)
for c in (0,1): amb[:,c]+=np.roll(are,c*1234)*(.0070*env(41.9,46.3,.5,.4)+.0035*env(41.9,47.1))
for i in range(9): pon(sfx,golpe(1900 if i%2 else 1450,.03,200,.7),42.2+.5*i,.030,(-1)**i*.15)
frasco(45.3,659.3,.028,.3);frasco(46.35,440,.020,-.4)
pon(sfx,ping(540,1.3,.001,((1,1),(2.71,.7),(5.1,.4),(8.3,.2))),47.15,.050,-.3);lengua(47.05,.03);soplo(47.7,48.3,500,1300,.030);pon(sfx,golpe(90,.14,24,.8),48.3,.05,.2)
for i in range(18): pon(sfx,ping(523.3*2**([0,2,4,7,9,12][i%6]/12),.26,.001),48.75+.095*i,.013,rng.uniform(-.5,.5))
for i in range(12): gota(260+160*rng.random(),.018,48.9+.15*i,rng.uniform(-.4,.4))
soplo(50.4,51.1,1500,300,.030,.3);soplo(51.9,53.3,300,2200,.045,.85)
pon(sfx,golpe(700,.06,90,.8),54.00,.09,-.1);frasco(54.02,1174.7,.03,-.1);pon(sfx,golpe(620,.06,90,.8),54.25,.08,.1);frasco(54.27,1480,.03,.1)
for i in range(12): pon(sfx,ping(587.3*2**(i/12),.2,.001),54.42+.085*i,.012,-.2)
soplo(55.7,56.4,1400,300,.032,.3);lengua(55.9,.03);soplo(56.9,57.7,300,700,.026)
pon(sfx,golpe(520,.07,60,.9),57.97,.12,-.1);pon(sfx,golpe(300,.09,40,.6),58.05,.08,.1);cruj(58.15,58.7,8,.030,700,2600);pon(sfx,golpe(110,.2,18,.5),58.95,.07)
soplo(59.4,60.1,900,300,.026,.4);lengua(59.75,.035)
for i in range(6): gota(280+22*i,.016,61.1+.36*i)
soplo(62.0,64.2,240,1500,.034,.85)
for k,f in enumerate((659.3,880,1108.7,1318.5)): pon(sfx,ping(f,1.6,.02),63.45+.08*k,.024,(-1)**k*.4)
for k,f in enumerate((110,220,277.2,329.6,440,659.3)): pon(sfx,ping(f,2.9,.03),65.5+.03*k,.038,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),66.37,.05)
# ---- música: tema propio (motivo, respuesta, secuencia, cadencia), 104 pulsos por minuto, cada parte con su textura
from collections import defaultdict
B=60/96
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
# La menor (con si natural y fa sostenido de paso) → La mayor al final. Motivo del lagarto: tercera que sube, nota que se inclina y paso lento (3+3+2).
G=[(57,1.5),(60,1.5),(64,1)];mA=[(69,1.5),(72,.5),(71,1),(67,.5),(69,.5)];rA=[(67,1.5),(71,.5),(69,1),(64,1)];sA=[(65,1.5),(69,.5),(67,1),(64,.5),(62,.5)];cA=[(64,1),(62,.5),(59,.5),(57,2)]
def tres(t0,ac,v,ins='p',pan=.35): # acompañamiento 3+3+2 en corcheas; cada compás con otro orden
    x=t0
    for j,a in enumerate(ac):
        for q,k in zip((0,.5,1.5,2,3,3.5),((0,2,3,1,2,3),(0,3,2,1,3,2),(0,1,3,2,1,3),(0,2,1,3,2,1))[j%4]): nota(ins,a[k],x+q*B,1.1*B,v*(1.15 if k==0 else .85),pan*(-1)**k)
        x+=4*B
Am=(45,52,57,60);F_=(41,53,57,60);C_=(48,52,55,64);Gm=(43,50,55,59);Dm=(50,57,62,65);E_=(40,52,56,59);Em=(40,52,55,59)
# 1 el lagarto: guitarra sola, luego responde un arco grave
frase('p',.10,mA,.085,-.15);frase('p',.10+4*B,rA,.080,.15);bajo(.10,[45,41,40],.060,2.7);tres(.10,[Am,Em],.034)
# 2 Sonora: camina, el tema una cuarta arriba y a dos voces
x=5.35;tres(x,[Dm,Am],.048);x2=frase('p',x,[(m+5,p) for m,p in mA],.076,-.2);frase('p',x2,rA[:2]+[(72,1),(71,1)],.074,.2);frase('a',x+2*B,[(62,2),(60,2),(57,2)],.036,.3);bajo(x,[38,45],.062,4)
# 3 intestino y páncreas: se vuelve líquido, campanas en contratiempo sobre arco
x=10.2;frase('a',x,[(65,2),(64,1),(60,1),(62,2),(67,1.5),(69,1.5),(65,2)],.050,.05);tres(x,[F_,C_],.030,'c',.5);tres(x+8*B,[Gm],.038,'p');bajo(x,[41,48,43],.056,3.6)
# 4 la tijera: intervalos filosos, el motivo roto
frase('p',16.6,[(64,.5),(65,.5),(71,1),(70,.5),(64,.5)],.066,-.25);frase('p',19.02,[(76,.25),(70,.25),(65,.5)],.070,.25)
for te,m in ((16.6,40),(17.85,41),(19.02,34)): nota('a',m,te,1.2,.070)
for te,m in ((20.15,74),(20.5,70),(20.85,65)): nota('p',m,te,.5,.066,.3);nota('p',m-12,te+.12,.5,.040,-.3)
nota('a',40,20.2,1.5,.060)
# 5 la pregunta: sube y queda abierta
frase('p',21.9,[(64,.5),(68,.5),(71,.5),(74,1),(77,1.8)],.070,.1);frase('a',22.1,[(52,2),(53,2.3)],.052,-.2);nota('c',88,24.3,1.0,.022,.4)
# 6 el hospital: pulso de péndulo, mayor claro (do), línea que busca y encuentra
x=25.35;tres(x,[C_,Gm],.040,'p',.45);frase('p',x+B,[(67,.5),(72,.5),(71,1),(67,.5),(74,1),(72,1),(71,.5),(76,1.4)],.062,-.1);bajo(x,[48,43],.056,4);frase('a',30.0,[(57,1),(62,1),(65,.8)],.050,.1)
# 7 exendina: el motivo completo en campanas, ya sin tensión
frase('c',31.75,mA,.034,.2);frase('a',31.4,[(53,1.6),(57,1.6)],.050,-.2);nota('a',41,31.4,2.0,.060)
# 8 la misma cerradura: canon exacto, primero la humana y después la del lagarto
frase('p',34.0,mA,.072,-.45);frase('p',35.2,mA,.066,.45,0);bajo(33.3,[45,41,43],.062,2.3);nota('a',52,33.3,4*B,.030,.3)
# 9 el aminoácido y la tijera que resbala
frase('c',37.7,[(72,.5),(76,.5),(77,1),(74,1)],.030,-.2);tres(37.55,[Dm],.036);bajo(37.55,[38,40],.058,2.8)
for te,m in ((40.55,76),(41.0,79)): nota('p',m,te,.7,.066,.2);nota('p',m-7,te,.7,.046,-.2)
# 10 relojes de arena: ostinato que se alarga
x=42.05;frase('p',x,[(69,.5),(72,.5),(76,.5),(74,.5),(72,.5),(71,.5),(69,1)],.064,-.2);frase('a',x+4*B,[(64,3),(67,1),(69,3)],.054,.15);tres(x+4*B,[F_],.036);bajo(x,[45,41],.060,4)
# 11 la cubeta: broma corta; el matraz sube en escala
frase('p',47.2,[(57,.25),(60,.25),(64,.5),(63,.5),(57,.5)],.074,-.1);nota('a',45,47.2,.8,.05);frase('c',48.85,[(60,.5),(64,.5),(67,.5),(71,1.2)],.032,.2);nota('a',48,48.85,1.6,.054)
# 12 Ozempic: canto de cuerda en fa, con cadencia
frase('a',50.9,[(65,1),(69,1),(72,1.5),(71,.5),(67,2),(69,.5),(71,.5),(72,1.4)],.056,0);tres(50.9,[F_,Gm],.036,'p',.4);bajo(50.9,[41,43],.058,4)
# 13 come: baile pesado
tres(56.05,[Am],.050);frase('p',56.05,[(57,.5),(60,.5),(64,.5),(62,.5),(60,.5),(59,.5),(57,.5)],.074,-.15);bajo(56.05,[33,40],.070,2)
for te,m in ((57.97,64),(58.3,60)): nota('p',m,te,.5,.07,.2)
frase('p',58.6,[(62,.5),(64,.5),(59,.6)],.066,.1)
# 14 regreso: tema entero a dos voces y cambio a la mayor
x=frase('p',59.75,mA,.084,-.15);x=frase('p',x,sA,.080,.15);frase('p',x,[(69,.5),(71,.5),(68,.5)],.080,0);frase('a',59.75,[(57,2),(60,2),(57,2),(53,2),(52,1.4)],.046,.25);tres(59.75,[Am,Dm],.040);bajo(59.75,[45,38,40],.066,3.6)
for k,m in enumerate((33,45,52,57,61,64,69,73)): nota('a' if k<4 else 'p',m,65.48+.035*k,2.4,.058 if k<4 else .078,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(67.5,68.45,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
