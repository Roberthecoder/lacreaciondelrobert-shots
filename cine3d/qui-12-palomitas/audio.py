# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=64.25; N=int(SR*DUR); rng=np.random.default_rng(2015); t=np.arange(N)/SR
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
def pop(t0,g,pan=0,f=430): # reventón: chasquido seco, cuerpo hueco que baja y soplo corto de vapor
    n=int(.20*SR);q=np.arange(n)/SR;x=np.sin(2*np.pi*np.cumsum(f*(1+1.6*np.exp(-q*70)))/SR)*np.exp(-q*34)+.55*fft_filtro(rng.standard_normal(n),900,7000)*np.exp(-q*95)+.16*fft_filtro(rng.standard_normal(n),2500,9000)*np.exp(-q*22);pon(sfx,x*np.minimum(1,q/.0008),t0,g,pan)
def frito(a,b,g,dens=60): # aceite: chispas cortas irregulares
    cruj(a,b,int((b-a)*dens),g,1800,8500)
# ---- ambientes
ol=ruido(1200,7500);hor=ruido(70,420);lab=ruido(90,700);den=ruido(140,900);sis=ruido(2600,8500);agua=ruido(300,1500)
for c in (0,1):
    d=1+.16*np.sin(2*np.pi*.11*t+c*2.1)
    amb[:,c]+=.0075*np.roll(ol,c*511)*(env(-1,5.0)+env(17.4,21.6)+.8*env(25.6,28.3))*d
    amb[:,c]+=.030*np.roll(den,c*777)*env(10.8,15.4)*(1+.9*ss(13.8,15.2,t))*d
    amb[:,c]+=.020*np.roll(agua,c*99)*env(12.0,14.6)*(.6+.4*np.sin(2*np.pi*3.1*t+c))
    amb[:,c]+=.013*np.roll(sis,c*313)*env(15.3,17.6)*(.75+.25*np.sin(2*np.pi*2.7*t))
    amb[:,c]+=.020*np.roll(hor,c*333)*env(34.6,40.2)*d+.010*np.roll(lab,c*211)*(env(28.2,34.6)+env(40.2,45.0))
# ---- efectos en el cuadro
frito(0,5.0,.010,45)
for te,g,pa,f in ((.42,.30,-.4,430),(1.05,.17,.5,520),(1.75,.13,-.3,610),(2.62,.26,-.2,400),(3.15,.16,.5,560)): pop(te,g,pa,f)
soplo(3.2,4.4,300,1500,.028,.6)
for i in range(12): pon(sfx,ping(1318*2**([0,4,7,9][i%4]/12),.35,.002),3.6+.09*i,.011,rng.uniform(-.6,.6))
soplo(4.7,5.4,900,260,.026,.4);cruj(5.02,5.12,6,.05,1200,5000)
for i in range(18): gota(700+500*rng.random(),.012,6.5+.055*i+.03*rng.random(),rng.uniform(-.5,.4))
gota(330,.085,7.62,-.3);pon(sfx,ping(988,.7,.002),7.66,.018,-.3)
soplo(8.7,9.7,300,1300,.024,.6);pon(sfx,ping(1480,.6,.002),9.80,.020,.1)
soplo(10.5,11.4,260,900,.040,.7)
for i in range(46): te=12.05+2.1*rng.random();gota(190+260*rng.random(),.022,te,rng.uniform(-.6,.6))
soplo(12.4,14.3,500,3800,.050,.75);soplo(13.7,15.35,130,620,.090,.9)
for i,te in enumerate((14.25,14.55,14.80,15.0)): cruj(te,te+.09,5,.034,300,1400)
for i in range(8): pon(sfx,golpe(900,.05,130,.8),15.45+.27*i,.030,.05)
soplo(15.2,17.6,3200,5200,.032,.5)
frito(17.5,19.75,.013,55);soplo(17.8,19.8,160,900,.075,.96)
for i in range(10): pon(sfx,ping(233*2**(i*1.0/12),.30,.003),18.0+.16*i,.010+.0012*i,(-1)**i*.3)
cruj(19.2,19.8,9,.030,900,4000);pop(19.85,.42,0,330);pon(sfx,golpe(74,.8,6,.3),19.86,.16);soplo(19.9,21.6,2600,420,.075,.12);cruj(20.0,21.2,22,.016,500,2400)
soplo(21.4,22.6,300,1600,.034,.6)
for i in range(16): pon(sfx,ping(880*2**([0,2,4,7,9][i%5]/12),.22,.002),21.75+.06*i,.009,rng.uniform(-.7,.7))
pon(sfx,ping(587,.9,.003),22.95,.028,-.3);pon(sfx,ping(1174.7,.9,.003),23.16,.028,.3)
soplo(23.7,24.4,350,1500,.034,.6);gota(240,.12,24.70,-.2);cruj(24.68,24.86,10,.022,700,3000,-.2);gota(520,.055,24.72,.3);gota(700,.030,24.98,.3);pon(sfx,golpe(1250,.07,90,.5),25.16,.045,-.2)
for i in range(17): pop(25.62+2.55*(i+.7*rng.random())/17,.06+.08*rng.random(),rng.uniform(-.7,.7),380+300*rng.random())
soplo(28.0,28.9,900,260,.026,.35);pon(sfx,golpe(1700,.05,140,.8),28.65,.05,-.3);soplo(30.8,32.2,250,900,.026,.7)
for i in range(7): pon(sfx,golpe(2100,.035,190,1.2),32.35+.26*i,.075,-.6+.2*i);pon(sfx,ping(659*2**([0,2,4,7,9,7,4][i]/12),.4,.002),32.36+.26*i,.022,-.6+.2*i)
soplo(34.4,35.2,240,700,.030)
for i in range(17): pop(35.35+1.75*(i+.25)/17,.085,rng.uniform(-.6,.6),400+260*rng.random())
soplo(37.6,38.2,300,900,.026)
for i in range(48): pop(38.15+1.30*(i+.25)/48,.062,rng.uniform(-.8,.8),380+320*rng.random())
cruj(41.0,41.5,7,.030,900,3500);n=int(1.05*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*np.cumsum(150+150*(q/1.05)**1.5)/SR)*np.sin(np.pi*q/1.05)**.8,41.45,.045)
n=int(1.0*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*np.cumsum(300-190*q+6*np.sin(2*np.pi*9*q))/SR)*np.sin(np.pi*q/1.0)**.7,42.75,.050);cruj(42.9,43.8,12,.012,400,1500)
n=int(.55*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*np.cumsum(170+620*q**.7)/SR)*np.exp(-q*5)*np.minimum(1,q/.004),44.0,.13);soplo(44.0,45.0,500,2200,.040,.25)
# las grietas van en silencio a propósito: solo se oye el pop, 48.95
pop(48.95,.46,0,360);soplo(48.97,50.3,3000,900,.050,.08)
for k_ in range(3): pon(sfx,ping(392*2**(k_*5/12),.9,.004),49.08+.13*k_,.020,-.3+.3*k_)
soplo(50.4,51.3,900,240,.026,.3);cruj(50.9,51.5,8,.022,1400,5000)
soplo(52.2,53.5,260,900,.026,.6);soplo(54.0,56.0,2400,5200,.024,.5)
for i in range(14): gota(900-28*i,.011,54.1+.125*i,.4)
soplo(55.7,56.6,300,1100,.028,.6)
for i in range(10): pon(sfx,ping(1318*2**([0,4,7,9][i%4]/12),.35,.002),56.6+.08*i,.010,-.3)
pop(58.80,.36,-.2,380);soplo(58.82,60.0,2600,700,.040,.1);pop(59.45,.07,.6,560);pop(60.02,.05,-.7,640)
for k,f in enumerate((146.8,220,293.7,370,440,587.3)): pon(sfx,ping(f,2.9,.03),61.03+.03*k,.036,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),61.72,.05)
# ---- música: tema propio en re mayor, 116 pulsos por minuto; el motivo «brinca» en el contratiempo, como la palomita
from collections import defaultdict
B=60/116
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
# motivo (salto de sexta), respuesta, secuencia y cadencia
mA=[(62,.5),(71,1),(69,.5),(66,.5),(69,.5),(74,1)];rA=[(73,.5),(71,.5),(67,1),(69,.5),(66,.5),(64,1)];sA=[(64,.5),(73,1),(71,.5),(69,.5),(71,.5),(76,1)];cA=[(74,.5),(73,.5),(71,.5),(73,.5),(74,2)]
# 1 olla
x=frase('p',.10,mA,.084,-.2);x=frase('p',x,rA,.078,.2);bajo(.10,[50,47,43,45],.066);nota('p',66,.10+B*1.5,1,.036,.4);nota('p',67,.10+B*5.5,1,.036,.4)
# 2 el grano cortado: arpegio que cambia de acorde y melodía cantada
roto(5.05,[(50,57,62,66),(47,54,62,66),(43,55,59,67),(45,57,61,64)],[(0,2,1,3),(0,3,2,1),(1,0,3,2),(0,1,2,3)],.040)
x=5.05
for m,p in [(69,1.5),(66,.5),(74,1.5),(73,.5),(71,2),(69,1),(67,.5),(64,.5)]: nota('a',m,x,p*B*1.02,.042,.1);x+=p*B
frase('c',9.2,[(78,.5),(76,.5),(74,1)],.024,-.3)
# 3 calor adentro: si menor, sube por grados con la presión
x=frase('p',10.85,[(59,.5),(62,.5),(66,1),(64,.5),(62,.5),(61,1)],.066,-.3);x=frase('p',x,[(62,.5),(66,.5),(69,1),(67,.5),(66,.5),(64,1)],.068,.3);bajo(10.85,[47,43,45,46],.064);frase('p',14.95,[(66,.25),(67,.25)],.05)
# 4 olla exprés y tensión: notas repetidas que suben, sin resolver
for i in range(9): nota('p',[59,62,66,61,64,67,62,66,69][i],15.25+i*B*.5,.5,.056,(-1)**i*.35)
nota('a',47,15.25,2.2,.050);
for i in range(15): nota('p',[57,61,64,58,62,65,59,62,67,60,64,67,61,64,70][i],17.65+i*B*.27+.0*i,.4,.036+.0022*i,(-1)**i*.4)
nota('a',45,17.6,2.1,.056)
# 5 revienta: el tema se abre en re mayor
for k,m in enumerate((50,57,62,66,69,74)): nota('p' if k>1 else 'a',m,19.90+.022*k,1.8,.078,(-1)**k*.3)
x=frase('a',20.35,[(69,.5),(78,1.5),(76,.5),(74,.5),(76,1)],.052,.1);roto(20.9,[(43,55,59,67),(45,57,61,64)],[(0,1,3,2),(0,2,1,3)],.042);x=frase('p',22.95,[(74,.5),(73,.5),(71,.5),(69,.5)],.062,-.2);frase('p',23.95,[(67,.5),(66,.5),(64,.5),(62,.75)],.062,.2);bajo(22.95,[43,45,50],.060,1.7)
# 6 preguntas
frase('p',25.75,[(62,.5),(66,.5),(69,.5),(73,1)],.068,-.2);frase('p',27.3,[(64,.5),(67,.5),(71,.5),(76,.8)],.068,.2);bajo(25.75,[47,45],.060,2.9)
# 7 laboratorio: canon a dos voces, seco
x=28.45;frase('p',x,[(66,.5),(74,1),(73,.5),(69,.5),(71,.5),(66,1)],.064,-.4);frase('c',x+B*2,[(66,.5),(74,1),(73,.5),(69,.5),(71,.5),(66,1)],.026,.4);bajo(x,[47,42,43,45],.056)
nota('a',57,32.4,2.0,.040,-.2);nota('a',61,32.4,2.0,.034,.2)
# 8 horno: el motivo pequeño y luego lleno
x=frase('p',34.75,[(62,.5),(71,1),(69,.5),(66,1)],.056,-.1);frase('p',36.45,[(64,.5),(67,.5),(66,1)],.052,.2);bajo(34.75,[50,43,45],.052);x=frase('p',38.1,sA,.080,-.1);bajo(38.1,[45,50],.070);roto(38.1,[(57,61,64,69),(54,57,62,66)],[(0,1,2,3),(3,2,1,0)],.034,'c')
# 9 brinco: vals corto que se agacha y salta
x=frase('p',40.3,[(50,.5),(66,.5),(69,.5),(45,.5),(64,.5),(69,.5)],.056,-.2);frase('a',41.9,[(62,.5),(64,.5),(66,.5),(67,.5)],.040,.1);frase('a',43.0,[(66,.5),(64,.5),(61,.75)],.042,.1);frase('p',44.05,[(62,.25),(66,.25),(69,.25),(74,.25),(78,.8)],.080,.2);nota('a',50,44.05,1.0,.06)
# 10 grietas sin ruido: casi nada; el pop trae el acorde
nota('a',59,46.6,1.9,.022,-.2);nota('a',66,46.9,1.7,.018,.2)
for k,m in enumerate((47,54,62,66,71)): nota('p',m,49.05+.03*k,1.7,.050,(-1)**k*.3)
# 11 las que no revientan: si menor tranquilo
x=50.75
for m,p in [(66,1),(62,.5),(64,.5),(61,1),(59,1.5),(62,.5),(67,1),(66,.5),(64,.5),(62,1),(61,1)]: nota('p',m,x,p*B,.058,-.1);x+=p*B
bajo(50.75,[47,43,40,42,45],.054,2)
# 12 regreso y cadencia
x=frase('p',55.95,mA,.084,-.15);x=frase('p',x,sA[:5],.080,.15);bajo(55.95,[50,43,45,47],.074);x=frase('p',58.9,mA[:4],.080,-.1);frase('p',x,[(67,.5),(73,.5)],.076,.1);bajo(60.0,[45],.07,2)
q0=55.95
for m,p in [(62,2),(59,2),(61,2),(62,2)]: nota('a',m,q0,p*B*.97,.040,.25);q0+=p*B
for k,m in enumerate((50,57,62,66,69,74,78)): nota('a' if k<3 else 'p',m,61.03+.035*k,2.2,.058 if k<3 else .078,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(63.3,64.2,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
