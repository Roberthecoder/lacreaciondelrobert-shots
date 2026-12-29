# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=62.0; N=int(SR*DUR); rng=np.random.default_rng(1989); t=np.arange(N)/SR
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
# ---- ambientes (casi imperceptibles: la voz manda)
sala=ruido(80,500);aire=ruido(250,1500);zum=ruido(90,260);coc=ruido(100,900)
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.010*np.roll(sala,c*333)*(env(-1,7.1)+env(23.4,30.7)+env(37.8,48)+env(54,70))*d
    amb[:,c]+=.012*np.roll(zum,c*511)*(env(.4,4.2)+.8*env(7.1,11.3)+.9*env(14.8,23.5))
    amb[:,c]+=.012*np.roll(aire,c*777)*(env(2.8,5,.8)+env(28.3,30.8)+env(42,44.6)+env(50.8,54)+env(57.3,70,1.2))*d
    amb[:,c]+=.012*np.roll(coc,c*99)*env(51.7,53.1)
# ---- efectos en el cuadro
cruj(.1,1.4,8,.010,1500,5000);soplo(.4,1.7,300,1100,.030,.6);pon(sfx,ping(1318.5,.5,.002),1.26,.018,.4)
soplo(2.45,3.6,350,1900,.045,.6);cruj(2.6,3.2,6,.016,500,1700,-.5)
for i in range(10): pon(sfx,golpe(300+40*(i%4),.12,30,.4),4.32+.035*i,.045,rng.uniform(-.2,.6))
for k in range(9): te=4.85+.165*k;pon(sfx,golpe(170+22*k,.18,18,.6),te,.085,.3);pon(sfx,ping(392*2**([0,2,4,7,9,12,14,16,19][k]/12),.35,.002),te+.02,.018,.3)
soplo(6.8,7.8,900,260,.028,.3);pon(sfx,golpe(95,.5,8,.2),7.15,.05)
soplo(11.1,12.6,220,900,.034,.5);pon(sfx,ping(146.8,3,.4),11.5,.030)
soplo(14.6,16.1,700,250,.030,.7);pon(sfx,golpe(120,.35,13,.7),16.13,.16);pon(sfx,golpe(420,.12,30,.5),16.14,.06)
for i in range(8): cruj(16.2+.1*i,16.25+.1*i,2,.028,2200,5200,-.3+.08*i)
soplo(17.65,18.35,500,1500,.022,.6);pon(sfx,golpe(900,.05,90,.8),18.33,.05,-.4);soplo(18.42,19.6,2600,900,.036,.25)
for i in range(18): pon(sfx,golpe(1700 if i%2 else 1450,.035,150,.5),19.95+.155*i,.045,.3)
for k,m in enumerate((79,76,74,71,67)): pon(sfx,ping(440*2**((m-69)/12),.7,.003),21.5+.24*k,.022,.2)
soplo(23.2,24.0,1300,350,.028,.3);soplo(24.6,26.5,300,1000,.026,.6)
for te,pa in ((28.40,.6),(29.0,-.6),(29.68,.6)): soplo(te,te+.75,500,2400,.060,.35);pon(sfx,ping(587.3 if pa>0 else 659.3,.5,.003),te+.05,.020,pa)
soplo(30.4,31.2,900,300,.022,.3)
for i in range(12): te=32.3+.20*i;soplo(te,te+.42,900,3200,.026,.5);pon(sfx,golpe(260,.07,45,1.1),te+.50,.050,-.5+.5*(i%3))
for i in range(196): pon(sfx,ping(1500+900*azar(i,3),.09,.001,((1,1),(2.3,.4))),35.45+.95*azar(i,4)+.51,.0065,rng.uniform(-.6,.6))
pon(sfx,ping(1174.7,1.3,.003),37.35,.036,.1);pon(sfx,ping(1760,1.0,.003),37.42,.020,.1)
soplo(38.7,41.4,1500,500,.022,.5)
for k in range(6): pon(sfx,ping(440*2**(k*2/12),.35,.002),39.95+.24*k,.015,.4)
soplo(41.5,43.6,300,1800,.045,.55)
for i in range(10): pon(sfx,golpe(300+40*(i%4),.12,30,.4),44.62+.035*i,.050,rng.uniform(-.2,.6))
for k in range(9): pon(sfx,golpe(170+22*k,.16,20,.6),45.45+.085*k,.075,.3)
for k in range(9): pon(sfx,golpe(150+22*k,.16,20,.6),46.42+.075*k,.065,-.5)
for k in range(9): pon(sfx,golpe(190+22*k,.16,20,.6),47.07+.068*k,.065,.5)
soplo(47.7,48.4,900,280,.022,.3);soplo(48.2,49.6,1700,600,.022,.4);pon(sfx,golpe(330,.22,22,.6),49.74,.14);pon(sfx,ping(880,.35,.001),49.75,.024);soplo(50.0,50.8,300,700,.030)
cruj(50.75,51.3,9,.030,400,1500,.2);soplo(50.85,51.9,400,2300,.055,.5)
pon(sfx,golpe(1300,.05,100,.8),51.72,.05);soplo(51.75,53.0,180,520,.050,.8);soplo(52.85,54.1,700,2300,.060,.35)
for i in range(5): pon(sfx,golpe(700+90*i,.06,60,.7),52.98+.05*i,.030,-.2)
soplo(53.8,54.6,1100,300,.022,.3);cruj(57.2,57.8,9,.026,400,1500,-.4);soplo(57.2,59.2,300,2300,.065,.45);soplo(59.3,61.2,1400,400,.026,.3)
for k,f in enumerate((146.8,220,293.7,370,440,587.3)): pon(sfx,ping(f,2.9,.03),58.62+.03*k,.034,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),59.42,.05)
# ---- música: tema propio (motivo, respuesta, secuencia, cadencia), 100 pulsos por minuto, cada parte con su textura
from collections import defaultdict
B=60/100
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
# re mayor con color lidio (sol♯): el motivo salta una quinta y baja por grados, como una hoja que cae; se va a si menor en la caja sellada
mA=[(66,.5),(69,.5),(74,1),(73,.5),(71,.5),(69,1)];rA=[(68,.5),(71,.5),(76,1),(74,.5),(73,.5),(71,1)];sA=[(67,.5),(71,.5),(74,.5),(78,1),(76,.5),(74,1)];cA=[(73,.5),(71,.5),(69,.5),(64,.5),(66,2)]
# 1 sala: tema; al crecer las repisas, escalera en sextas
x=frase('p',.15,mA,.082,-.2);frase('p',x,rA[:4],.076,.2);bajo(.15,[50,54,52],.064);nota('p',62,.15+B*1.5,1,.036,.4)
x=frase('p',4.40,[(69,.25),(71,.25),(73,.5),(74,.25),(76,.25),(78,.5),(81,1.5)],.066,.3);frase('p',4.40+B,[(61,.5),(62,.25),(64,.25),(66,.5),(69,1.2)],.046,-.3);bajo(4.40,[45,50],.060,2.3)
# 2 laboratorio: campanas con contratiempo
x=frase('c',7.25,[(74,.75),(78,.75),(76,.5),(73,1),(71,.5),(69,.5)],.030,-.3);frase('p',x,[(67,.5),(69,.5),(71,1),(74,.75)],.056,.3);bajo(7.25,[47,43,45],.056,2.4);roto(7.8,[(59,62,66,69),(55,62,67,71)],[(1,2,0,3),(0,3,1,2)],.028)
# 3 Luna: cuerda larga y lejos, sin pulso
for m,te,du_,pa in ((50,11.3,3.4,-.2),(57,11.6,3.0,.3),(64,12.0,2.6,0),(68,12.9,1.9,-.3)): nota('a',m,te,du_,.036,pa)
frase('c',12.1,[(81,1),(80,.5),(76,1),(73,1.4)],.024,.3)
# 4 caja sellada: si menor, figura apretada que no sale de cuatro notas; el reloj la aprieta
x=frase('p',14.85,[(59,.5),(62,.5),(61,.5),(66,.5),(62,.5),(61,1)],.060,-.2);frase('p',x,[(59,.5),(64,.5),(62,.5),(67,.5),(66,1)],.058,.2);bajo(14.85,[47,46,43],.056,2.2)
nota('a',54,18.45,1.6,.044,-.2);nota('a',55,18.45,1.6,.030,.2)
roto(20.0,[(47,54,59,62),(43,55,59,64),(45,57,61,64)],[(0,2,1,3),(3,1,2,0),(0,1,2,3)],.040,'p',.25,.3);nota('a',66,21.0,1.0,.036);nota('a',69,22.0,1.2,.040)
# 5 la casa: la caja se abre, vuelve re mayor y sube de registro
frase('p',23.5,[(64,.5),(69,.5),(71,.5),(73,1.4)],.062,.1);nota('a',45,23.5,1.9,.050)
x=frase('p',25.05,mA,.072,-.2);frase('p',x,sA,.070,.2);bajo(25.05,[50,47,43,45,50],.062);q0=27.3
for m,p in [(62,2),(67,2),(66,1.6)]: nota('a',m,q0,p*B,.038,.25);q0+=p*B
# 6 estudios: canon a la octava, una entrada por renglón de hojas
sj=[(71,.5),(74,.5),(73,.5),(69,.5),(71,.75),(67,.75)]
x=frase('p',30.75,sj,.060,-.35);frase('c',30.75+2*B,sj,.022,.35);frase('p',x,[(m-2,p) for m,p in sj],.058,-.2);frase('p',x+1.5*B,[(m-14,p) for m,p in sj],.044,.35);bajo(30.75,[43,47,45,50],.054,2.2)
x=35.5;roto(x,[(55,62,67,71),(57,61,64,69)],[(0,2,3,1),(1,3,2,0)],.036,'c',.5);bajo(x,[43,45],.050,2)
# 7 la planta típica: solo cuerda pulsada y mucho aire
frase('p',37.75,[(74,1),(73,.5),(69,1.5),(66,1)],.066,0);frase('p',40.1,[(67,.5),(69,.5),(71,1.4)],.060,.2);nota('a',50,37.75,2.4,.044);nota('a',47,40.1,1.8,.044)
# 8 la cuenta: el tema en aumento, se apila por voces
x=frase('p',42.05,mA,.070,-.2);bajo(42.05,[50,52,43],.060,2.1);frase('p',x,[(68,.5),(71,.5),(74,.5)],.066,.2)
for k,(te,sq) in enumerate(((45.45,[(62,.25),(66,.25),(69,.5),(71,.6)]),(46.42,[(67,.25),(71,.25),(74,.5),(76,.4)]),(47.07,[(69,.25),(73,.25),(76,.25),(81,.9)]))): frase('p',te,sq,.066,(-1)**k*.35)
nota('a',57,45.9,1.9,.042,.2);nota('a',45,46.4,1.5,.050)
# 9 qué sí sirve: tres pasos, cada uno más abierto
frase('p',48.05,[(66,.5),(69,.5),(74,.5),(73,1)],.070,-.2);frase('p',50.55,[(67,.5),(71,.5),(76,.5),(74,1)],.070,.2);frase('p',52.1,[(69,.5),(73,.5),(78,.5),(76,.8)],.070,0);bajo(48.05,[50,47,43,45],.062,2.7)
# 10 regreso y cadencia
x=frase('p',54.1,mA,.082,-.15);frase('p',x,sA,.080,.15);bajo(54.1,[50,47,43],.070);frase('p',57.9,[(73,.5),(71,.4)],.070)
q0=54.1
for m,p in [(66,2),(62,2),(59,2.2)]: nota('a',m,q0,p*B*.97,.040,.25);q0+=p*B
for k,m in enumerate((38,50,57,62,66,69,76)): nota('a' if k<3 else 'p',m,58.62+.035*k,2.3,.054 if k<3 else .076,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(60.9,61.95,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
