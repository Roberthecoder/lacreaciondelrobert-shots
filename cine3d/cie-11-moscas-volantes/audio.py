# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=64.0; N=int(SR*DUR); rng=np.random.default_rng(1101); t=np.arange(N)/SR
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
aire=ruido(300,2400);carne=ruido(60,360);sala=ruido(80,420);agua=ruido(120,700);hojas=ruido(1800,6000)
for c in (0,1):
    d=1+.16*np.sin(2*np.pi*.09*t+c*2.1)
    amb[:,c]+=.012*np.roll(aire,c*777)*(env(-1,4.5)+env(29.9,38.4)+env(46.9,52.5)+env(54.9,57.6))*d+.006*np.roll(hojas,c*900)*(env(-1,4.4)+1.6*env(33.2,35.4))*d
    amb[:,c]+=.026*np.roll(carne,c*555)*(env(4.4,6.3)+env(8.6,12.2)+env(21.4,29.9)+env(57.5,59.4))*d+.024*np.roll(agua,c*333)*env(12.1,21.5)*d
    amb[:,c]+=.012*np.roll(sala,c*99)*(env(38.4,46.9)+env(52.4,54.9)+env(59.4,80))*d
# ---- efectos en el cuadro
def vidrio(f,t0,g,pan=0,d=.9): pon(sfx,ping(f,d,.004,((1,1),(2.71,.30),(5.2,.10))),t0,g,pan)
def paso(t0,g,pan=0,f=700): # la mirada salta y las manchitas se arrastran detrás
    soplo(t0,t0+.55,f,f*.45,g,.3);vidrio(1174,t0+.22,g*.45,pan,.6);vidrio(988,t0+.38,g*.30,-pan,.7)
pon(sfx,golpe(700,.06,110,.4),0,.07)
for k,(tt,pn) in enumerate(((.05,-.2),(.52,.3),(1.57,.4),(2.77,-.3),(3.82,-.1))): paso(tt,.045,pn,700+60*k)
soplo(4.2,6.0,2400,240,.090,.6);pon(sfx,golpe(70,.7,6,.05),5.75,.16)
soplo(6.0,6.5,400,900,.035);pon(sfx,golpe(190,.09,50,.6),6.42,.060);pon(sfx,golpe(230,.09,50,.6),6.62,.045);soplo(6.7,8.6,200,900,.040,.8)
soplo(8.5,9.95,1800,420,.065,.7);cruj(8.7,9.8,16,.016,1500,5000);vidrio(784,9.95,.040,.3);vidrio(1046,10.03,.034,-.1);vidrio(523,10.10,.040,0)
gota(420,.050,9.35,-.2);gota(560,.045,9.62,.2);gota(380,.050,10.75);soplo(11.7,12.7,300,1500,.050,.8)
for i in range(26): pon(sfx,ping(880*2**(((i*5)%14)/12),.22,.002,((1,1),(3.1,.4))),12.55+i*.095+.03*azar(i,2),.013,azar(i,3)*1.4-.7)
for i in range(9): gota(260+40*(i%4),.040,17.2+i*.26,azar(i,5)*1.4-.7)
for i in range(30): pon(sfx,golpe(1500+900*azar(i,6),.03,190,.7),18.3+i*.075,.018,azar(i,7)*1.2-.6)
for k in range(4): pon(sfx,golpe(150-12*k,.35,11,.2),19.6+.30*k,.10,(-1)**k*.4)
soplo(21.2,23.3,500,3200,.050,.8)
for i in range(9): vidrio([1318,1174,988,1318,1480,1174,988,880,784][i],21.6+.17*i,.022,-.6+.15*i,.7)
for k in range(5): pon(sfx,golpe(120,.22,18,.2),23.05+.05*k,.040,-.4+.2*k)
soplo(24.0,25.2,900,260,.045);pon(sfx,golpe(62,.9,4,.04),26.42,.18);soplo(26.1,27.3,300,120,.050,.3)
for tt,pn in ((27.95,.4),(28.75,-.5),(29.6,.2)): soplo(tt,tt+.35,300,1400,.060,.5);pon(sfx,golpe(105,.30,12,.1),tt+.30,.11,pn);gota(300,.040,tt+.42,-pn);gota(250,.030,tt+.70,pn)
for k,(tt,pn) in enumerate(((30.15,.3),(30.85,.4),(31.5,.5),(32.5,-.3))): paso(tt,.050,pn,800+90*k)
vidrio(1568,30.0,.022);soplo(33.65,34.5,1200,300,.055);cruj(34.0,35.0,26,.013,2500,7000);soplo(35.1,36.2,300,1500,.065,.6);vidrio(880,36.0,.034,-.3);vidrio(1318,36.12,.030,.3);paso(36.6,.035,.3);paso(37.5,.030,-.3)
soplo(38.2,38.8,900,300,.040);pon(sfx,golpe(1400,.04,170,.5),39.88,.085,.2);vidrio(1174,39.92,.045,.2);vidrio(1568,40.02,.040,.2)
soplo(40.4,43.2,250,1700,.060,.7)
for i in range(16): pon(sfx,golpe(900+500*azar(i,8),.03,180,.6),40.7+.14*i,.018,azar(i,9)*1.4-.7)
for i in range(29): vidrio(523.25*2**([0,2,4,7,9,12,14,16,19,21][i%10]/12),44.36+.035*i*1.1,.014,-.7+.05*i,.5)
vidrio(1046,45.5,.040);vidrio(1318,45.55,.034,.3)
for i in range(30): pon(sfx,golpe(420+300*azar(i,10),.06,80,.5),48.25+1.3*azar(i,71)*.85,.034,azar(i,73)*1.6-.8)
for tt,pn in ((49.98,.7),(50.24,-.7),(50.50,.7),(50.86,.7)): cruj(tt,tt+.10,9,.050,2500,8000,pn*.6);vidrio(2093,tt,.030,pn,.35)
soplo(50.9,52.3,700,90,.110,.75);pon(sfx,golpe(55,1.2,3,.03),51.7,.17,-.4)
soplo(52.4,53.5,260,520,.028);pon(sfx,golpe(800,.05,120,.5),53.55,.060,.2);pon(sfx,golpe(1700,.03,220,.4),53.62,.045,-.1);vidrio(988,53.7,.028,-.2)
for k,(tt,pn) in enumerate(((54.95,-.2),(55.75,.3),(56.8,-.3))): paso(tt,.040,pn,720+70*k)
soplo(57.35,59.2,2300,240,.080,.6);soplo(59.1,60.7,240,900,.045,.8);pon(sfx,golpe(70,.8,5,.05),59.1,.12)
for k,f in enumerate((146.8,220,293.7,370,440,554.4,659.3)): pon(sfx,ping(f,2.9,.03),60.78+.035*k,.040,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),61.47,.05);pon(sfx,golpe(200,.08,50,.6),60.57,.045)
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
# «Lo que se va con la mirada»: re mayor con cuarta aumentada. Una voz (cuerda pulsada) mira; la otra (campanita) llega siempre tarde, como las manchitas.
def canon(t0,seq,v,ret=.75,tr=12,pan=.3): # la segunda voz repite con retraso y se va acercando
    x=frase('p',t0,seq,v,-pan);y=t0+ret*B
    for i,(m,p) in enumerate(seq):
        if m and i%4!=3: nota('c',m+tr,y,p*B,v*.42,pan)
        y+=p*B*(1-.012*i)
    return x
A1=[(69,.75),(74,.25),(78,1),(76,.5),(73,.5),(74,1)];A2=[(71,.75),(74,.25),(80,1),(78,.5),(76,.5),(73,1)];A3=[(67,.5),(71,.5),(74,.5),(78,1),(76,.5),(69,1)];A4=[(66,.5),(69,.5),(73,.5),(76,.5),(74,2)]
# 1 cielo: la mirada y su eco
x=canon(.15,A1,.072);frase('p',x,[(71,.75),(74,.25),(80,.9)],.066,.2);nota('a',50,.2,2.5,.070,-.1);nota('a',55,2.75,1.7,.065,.1)
# 2 adentro: baja por terceras hasta quedarse en el fondo
for i,m in enumerate((74,71,67,64,61,57,54)): nota('p',m,4.35+i*.24,.9,.060-.003*i,-.3+.1*i)
nota('a',42,5.9,2.6,.110);nota('a',54,6.1,2.4,.050,.3);frase('c',6.75,[(81,.5),(78,.5),(76,.75),(73,.75)],.030,-.2)
# 3 gel: acordes anchos que respiran, tema en el chelo
for i,(bs,ch) in enumerate(((43,(59,62,66)),(45,(57,61,64)),(38,(57,62,66)))):
    t0=8.55+i*1.27;nota('a',bs,t0,1.3,.095)
    for k,m in enumerate(ch): nota('a',m,t0+.05*k,1.25,.036,(-1)**k*.4)
frase('p',9.9,[(78,.5),(74,.5),(76,1),(73,.5),(69,.5)],.052,.2)
# 4 fibras: tejido de arpegios cruzados que nunca repite el dibujo; al juntarse, las notas se aprietan
AC=[(62,66,69,73),(59,62,66,71),(55,59,62,66),(57,61,64,69),(54,57,61,66),(55,59,64,67),(52,55,59,64),(57,62,64,67)];PT=[(0,2,1,3),(3,1,2,0),(1,3,0,2),(2,0,3,1),(0,3,1,2)]
x=12.35;j=0
for ac in AC:
    ju=max(0,(j-3)/5)
    for q in range(2):
        for i in PT[(j*2+q)%5]:
            m=ac[i]+(12 if (i+j+q)%3==0 and ju<.5 else 0);nota('p' if (i+q)%2 else 'c',m,x,.7,(.050 if (i+q)%2 else .026),(-1)**i*(.5-.4*ju));x+=B*(.5 if j<5 else .42)*.75
    if x>21: break
    j+=1
for i,(m,d) in enumerate(((50,2.3),(47,2.1),(43,1.9),(45,1.6),(40,1.5))): nota('a',m,12.4+[0,2.1,4.1,6.0,7.6][i],d,.080,.1)
# 5 luz y sombra: sube clara y se apaga en grave
frase('p',21.65,[(74,.5),(78,.5),(81,.5),(80,.5),(78,1)],.062,-.2);nota('a',55,21.5,2.6,.060,-.2);nota('a',62,21.6,2.4,.042,.3)
frase('a',24.2,[(66,1),(64,.75),(61,.75),(59,1)],.062,.2);nota('a',47,24.2,2.1,.075,-.1);nota('a',40,26.35,1.5,.130);nota('a',55,26.5,1.3,.045,-.3);nota('c',79,26.75,1.4,.020,.3)
# 6 el ojo se mueve: pregunta corta, eco tarde
x=frase('p',27.75,[(69,.5),(74,.5),(0,.25),(78,.5),(73,.5),(0,.25),(71,.5),(74,.5)],.066,-.2);bajo(27.75,[50,47],.080,2)
x=canon(30.1,A2,.062,1.0);nota('a',52,30.1,1.6,.060);nota('a',57,31.7,1.2,.050,.3)
# 7 ¿por qué en el cielo?: suspenso y respuesta que se abre
nota('a',55,32.5,1.7,.055,-.2);nota('a',61,32.9,1.5,.045,.3);nota('p',68,33.5,1.1,.045)
x=frase('p',34.55,[(66,.25),(69,.25),(71,.25),(73,.25),(76,.5),(0,.5)],.050,.2);x=canon(35.95,A3,.064,.5);
for i,(m,d) in enumerate(((50,1.4),(47,1.3),(43,1.4))): nota('a',m,34.5+i*1.33,d,.080,.1)
# 8 estudio: bajo que camina, respuestas de campanita; al 76 % se abre el acorde
W=[38,42,45,47,43,47,50,49,45,42,40,45,38];x=38.6
for i,m in enumerate(W): nota('p',m+12,x,.6,.078,-.15);x+=B*.72 if i<12 else 0
frase('c',39.95,[(81,.25),(85,.25),(86,.75)],.030,.4);frase('p',41.3,[(74,.5),(76,.25),(78,.25),(81,.75),(0,.5),(80,.25),(78,.5)],.045,.3)
for k,m in enumerate((38,50,57,62,66,69,74)): nota('a' if k<4 else 'p',m,44.4+.05*k,2.3,.060,(-1)**k*.4)
frase('p',45.2,[(78,.5),(81,.5),(80,.5),(76,.5)],.050,-.3)
# 9 aviso: menor, seco, con espacios
frase('p',47.0,[(66,.5),(0,.5),(65,.5),(0,.25),(62,.75)],.060,-.2);nota('a',46,47.6,2.3,.080)
for i,m in enumerate((74,73,70,68,66,65,62,61)): nota('c',m+12,48.35+i*.17,.5,.026,(-1)**i*.5)
nota('a',45,49.95,1.1,.090,.2);nota('a',52,50.0,1.0,.045,-.3);nota('a',41,51.05,1.7,.125,-.2);nota('a',53,51.2,1.5,.045,.3)
frase('p',52.6,[(62,.5),(66,.5),(69,.5),(71,.5),(74,1)],.056,.1);nota('a',43,52.6,1.3,.080);nota('a',45,53.9,1.1,.080)
# 10 regreso: el tema del cielo; ahora las dos voces llegan juntas
x=canon(55.0,A1,.072,.75);frase('p',x,A4[:4],.064,.2);nota('a',50,55.0,2.5,.070,-.1);nota('a',47,57.5,1.5,.075,.1)
x=57.95
for m,p in ((78,.5),(76,.5),(73,.5),(74,1.2)): nota('p',m,x,p*B,.066,-.2);nota('c',m+12,x,p*B,.030,.25);x+=p*B
nota('a',43,59.0,1.0,.085);nota('a',45,59.95,.9,.095);nota('a',61,59.95,.9,.040,.3)
for k,m in enumerate((38,45,50,57,62,66,69,74,80,81)): nota('a' if k<5 else 'p',m,60.78+.03*k,2.7,.052 if k<5 else .062,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(63.1,63.95,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
