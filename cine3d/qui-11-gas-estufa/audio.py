# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=66.5; N=int(SR*DUR); rng=np.random.default_rng(1937); t=np.arange(N)/SR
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
coc=ruido(80,500);aire=ruido(180,1100);campo=ruido(200,2600);sala=ruido(60,420);fl=ruido(120,900);sis=ruido(2600,8500);agua=ruido(300,1500)
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.011*coc*(env(-1,4.9)+env(20.6,28)+env(53.5,60.3))*d
    amb[:,c]+=.075*np.roll(fl,c*511)*env(-1,.78,.1,.35)*(.8+.35*np.sin(2*np.pi*11*t+c)*np.sin(2*np.pi*3.3*t))
    amb[:,c]+=.0085*np.roll(sis,c*313)*(env(.9,5.0,.5)*(1+1.2*ss(3,4.8,t))+.7*env(20.6,26.6)+1.2*env(33.0,34.7))*d
    amb[:,c]+=.028*np.roll(aire,c*777)*(env(5.9,17.4)+env(17.4,20.7)+.8*env(60.3,80))*d
    amb[:,c]+=.010*np.roll(campo,c*999)*(env(4.8,6.0)+env(28,33)+1.2*env(37.9,40.7)+env(40.6,44.1)+.6*env(56.3,57.0))*d
    amb[:,c]+=.026*np.roll(sala,c*333)*(env(33,37.4)+.7*env(44.1,48))*d+.016*np.roll(agua,c*99)*env(48,53.6)*(.6+.4*np.sin(2*np.pi*.6*t+c))
# ---- efectos en el cuadro
soplo(.15,1.05,1400,300,.085,.55);pon(sfx,golpe(120,.28,16,.5),.86,.09);soplo(1.0,2.6,2500,4200,.018,.3)
for i in range(12): pon(sfx,ping(1175*2**([0,3,7,10][i%4]/12),.35,.002),2.6+.17*i,.013,rng.uniform(-.7,.7))
soplo(4.2,5.1,300,2400,.045,.85);pon(sfx,golpe(330,.5,9,.25),5.02,.07,-.2);pon(sfx,ping(523,1.1,.002),5.02,.020,.1);soplo(5.4,6.3,260,2800,.050,.85)
for te,f in ((6.07,440),(6.74,392)):
    for k in range(3+(te>6.5)): pon(sfx,ping(f*2**([0,4,7,12][k]/12),.7,.003),te+.055*k,.026,-.3+.2*k)
for i in range(16): pon(sfx,ping(587*2**([0,2,5,7,9][i%5]/12),.30,.002),7.0+.11*i,.009,rng.uniform(-.7,.7))
soplo(11.4,13.0,400,1600,.030,.7)
for k,f in enumerate((622.3,739.99,932.3)): pon(sfx,ping(f,1.4,.01),12.72+.06*k,.026,(k-1)*.4)
pon(sfx,ping(1244.5,1.2,.004),14.89,.036,.3);pon(sfx,ping(1864.6,.9,.004),14.95,.020,.3)
soplo(15.4,16.4,500,220,.030,.4);soplo(16.35,17.5,300,2100,.060,.7)
for te,pa in ((18.62,.1),(19.25,-.4),(19.75,.5)):
    gota(620,.05,te,pa)
    for k in range(5): pon(sfx,ping(698.5*2**(k*2.4/12),.45,.002),te+.05+.055*k,.024,pa)
soplo(20.3,21.3,1500,240,.035,.35);soplo(21.4,25.0,500,150,.032,.5)
soplo(25.4,27.2,900,160,.036,.35);pon(sfx,ping(196,2.2,.02),26.9,.040)
soplo(27.7,28.6,300,900,.026);cruj(28.2,29.0,9,.010,700,2500);soplo(32.3,33.3,900,170,.045,.6)
for i in range(6): gota(230+30*(i%3),.018,33.2+.23*i,rng.uniform(-.5,.5))
pon(sfx,golpe(1500,.05,120,1.0),34.90,.10,.3)
for te in (34.96,35.10,35.31): cruj(te,te+.06,7,.075,2500,9000,.25)
n=int(1.7*SR);q=np.arange(n)/SR;f0=95*np.minimum(1,q/.5);mo=sum(np.sin(2*np.pi*k*np.cumsum(f0)/SR)/k for k in (1,2,3,5))*np.minimum(1,q/.3)*(1-ss(1.45,1.7,q));pon(sfx,mo,35.45,.030)
soplo(36.6,38.6,120,420,.13,.42);pon(sfx,golpe(52,1.6,2.6,.5),37.45,.20)
soplo(40.3,41.0,260,800,.024)
for te in (41.35,41.95,42.55,43.15,43.75): gota(410,.050,te+.02,-.3);gota(300,.10,te+.60,-.2);pon(sfx,ping(932.3,.5,.002),te+.63,.018,.1)
soplo(43.9,44.7,900,260,.026,.3);soplo(45.0,46.1,900,2600,.030,.6)
for i in range(9): pon(sfx,ping(1175*2**([0,3,7,10][i%4]/12),.35,.002),45.3+.16*i,.013,rng.uniform(-.5,.5))
pon(sfx,ping(1568,.8,.001),48.05,.030,.2);pon(sfx,ping(2349,.6,.001),48.07,.014,.2)
soplo(50.2,53.2,180,1500,.070,.6)
for k in range(8): pon(sfx,ping(233.1*2**([0,3,7,10,12,15,19,22][k]/12),1.0,.004),50.4+.21*k,.022,(-1)**k*.4)
soplo(53.3,54.0,1200,300,.028,.3);cruj(54.75,55.25,10,.030,500,1800,.0);pon(sfx,golpe(420,.16,26,.7),55.27,.13);pon(sfx,ping(1050,.4,.001),55.27,.018)
soplo(55.35,56.0,400,1300,.040);cruj(56.0,56.5,9,.034,300,1100);pon(sfx,golpe(170,.2,18,.6),56.02,.09);soplo(56.1,57.5,350,1500,.060,.4)
for i in range(7): pon(sfx,ping(2200+300*rng.random(),.16,.003,((1,1),(1.5,.3))),56.35+.13*i+.05*rng.random(),.008,.6)
soplo(56.8,57.3,1200,500,.022,.3);soplo(58.0,58.9,300,900,.024)
soplo(59.9,61.0,300,1700,.040,.6);soplo(61.0,62.3,350,1900,.055,.7)
for k in range(6): pon(sfx,ping(698.5*2**(k*2.4/12),.6,.002),61.8+.09*k,.022,(-1)**k*.3)
for k,f in enumerate((116.5,174.6,233.1,293.7,349.2,466.2)): pon(sfx,ping(f,2.9,.03),63.38+.03*k,.038,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),64.07,.05)
# ---- música: tema propio (motivo, respuesta, secuencia, cadencia), 108 pulsos por minuto, cada parte con su textura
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
mot=[(67,1),(71,.5),(74,.5),(72,.5),(71,.5),(69,1)];resp=[(66,.5),(69,.5),(72,1),(71,.5),(69,.5),(67,1)];sec=[(64,1),(67,.5),(71,.5),(69,.5),(67,.5),(66,1)];cad=[(69,.5),(72,.5),(71,.5),(66,.5),(67,2)]
def bajo(t0,notas,v=.10,paso=2):
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v,(-.15 if i%2 else .15))
def roto(t0,ac,pat,v,ins='p',paso=.5,pan=.35): # acorde desgranado: ac por compás, pat = orden de las voces
    x=t0
    for j,a in enumerate(ac):
        for k in pat[j%len(pat)]:
            if k is not None: nota(ins,a[k],x,paso*B*1.6,v*(1.1 if k==0 else .9),pan*(-1)**k)
            x+=paso*B
# si bemol mayor: motivo que sube de cuarta (la alarma) y baja por grados; en sol menor cuando el gas no huele
mA=[(65,.5),(70,1),(72,.5),(74,.5),(72,.5),(70,1)];rA=[(67,.5),(72,1),(70,.5),(69,.5),(67,.5),(65,1)];sA=[(69,.5),(74,1),(75,.5),(77,.5),(75,.5),(74,1)];cA=[(72,.5),(75,.5),(74,.5),(69,.5),(70,2)]
# 1 hornilla
x=frase('p',.12,mA,.082,-.2);frase('p',x,rA,.078,.2);bajo(.12,[46,51,48,53],.066);nota('p',58,.12+B*1.5,1,.04,.4);nota('p',60,.12+B*5.5,1,.04,.4)
# 2 moléculas: canon a dos voces con campanas y cuerda, armonía que se mueve
roto(5.0,[(51,58,63,67),(48,55,63,67),(53,57,60,65)],[(0,2,1,3),(0,3,2,1),(1,0,3,2)],.036);bajo(5.0,[51,48,53],.056,2)
x=8.35;frase('c',x,[(74,.5),(77,1),(75,.5),(74,.5),(72,.5)],.028,-.4);frase('p',x+B*1.5,[(62,.5),(67,1),(65,.5),(63,.5),(62,1)],.056,.4);bajo(x,[43,51,48],.054,2)
x=11.7;frase('a',x,[(67,1),(69,.5),(70,1.5),(74,1.2)],.046,.1);roto(x,[(48,55,60,63),(53,57,63,69)],[(0,1,3,2),(3,1,2,0)],.034,'c');bajo(x,[48,53,46],.054,2.3)
# 3 nariz y neuronas: tres entradas, una por molécula
x=frase('p',15.55,[(70,.5),(74,.5),(77,1),(75,.5),(74,.5),(72,1)],.066,-.2);bajo(15.55,[46,50,51],.056,2.4)
for te,sq in ((18.62,[(65,.25),(70,.25),(74,.6)]),(19.25,[(67,.25),(72,.25),(75,.5)]),(19.75,[(69,.25),(74,.25),(77,.9)])): frase('p',te+.04,sq,.060,rng.uniform(-.4,.4))
nota('a',53,18.7,1.9,.050)
# 4 el gas baja al piso: secuencia descendente
x=frase('p',20.65,[(74,.5),(72,.5),(70,1),(72,.5),(70,.5),(69,1)],.070,-.25);x=frase('p',x,[(70,.5),(69,.5),(67,1),(65,.5),(63,.5),(62,1)],.066,.25);bajo(20.65,[46,45,43,41],.066)
# 5 pregunta y escuela: sol menor, espacio, melodía cantada
nota('a',43,25.5,2.4,.056);frase('p',25.6,[(62,.5),(67,.5),(70,.5),(69,2)],.060,.1)
x=28.15
for m,p in [(67,1.5),(70,.5),(74,2),(72,.5),(70,.5),(69,1),(65,1),(67,1.5)]: nota('a',m,x,p*B*1.03,.056,-.1);x+=p*B
bajo(28.15,[43,39,48],.056,3);roto(29.2,[(50,58,62,67),(51,58,63,67)],[(0,2,3,1),(1,3,0,2)],.030)
nota('a',50,33.0,1.7,.050);nota('a',51,33.0,1.7,.032);frase('p',33.2,[(62,.75),(63,.75),(62,1)],.044,.3)
# 6 después: casi silencio, dos acordes largos
nota('a',55,38.3,1.4,.044,-.2);nota('a',62,38.45,1.3,.040,.2);nota('a',70,38.6,1.2,.034);nota('a',53,39.65,1.0,.044,-.2);nota('a',60,39.65,1.0,.038,.2);nota('a',69,39.65,1.0,.032)
# 7 la ley: vuelve si bemol mayor, pulso de gotas
x=frase('p',40.75,mA,.076,-.2);frase('p',x,sA[:4],.074,.2);bajo(40.75,[46,51,53],.066)
# 8 Japón: pentatónica en campanas y cuerda pulsada
x=frase('c',44.2,[(74,.5),(77,.5),(79,1),(77,.25),(74,.25),(72,.5),(70,1)],.030,-.3);frase('p',x,[(65,.5),(67,.5),(70,.5),(72,.5),(74,1.2)],.060,.3);bajo(44.2,[43,51,46],.054,2.4)
# 9 cucharada y alberca: el tema se abre de registro mientras sube la cámara
x=frase('p',47.95,mA,.074,-.1);roto(50.2,[(39,51,58,67),(41,53,60,69),(46,58,65,74)],[(0,1,2,3),(0,2,1,3),(0,1,3,2)],.050,'p',.5,.4);frase('a',50.2,[(67,1),(70,1),(72,1),(74,1),(77,1.8)],.044,.1);bajo(47.95,[46,43],.060)
# 10 qué hacer: tres pasos claros
frase('p',53.6,[(65,.5),(70,.5),(74,.5),(72,.5)],.074,-.2);frase('p',55.0,[(67,.5),(72,.5),(75,.5),(74,.5)],.074,.2);frase('p',56.5,[(69,.5),(74,.5),(77,.5),(75,.5),(74,.8)],.074,0);bajo(53.6,[46,48,53],.066,2.6)
# 11 regreso y cadencia
x=frase('p',58.35,mA,.084,-.15);x=frase('p',x,rA,.080,.15);bajo(58.35,[46,43,51,53],.076);frase('p',62.65,[(69,.5),(72,.6)],.076)
q0=58.35
for m,p in [(58,2),(62,2),(63,2),(60,2)]: nota('a',m,q0,p*B*.97,.042,.25);q0+=p*B
for k,m in enumerate((46,53,58,62,65,70,74)): nota('a' if k<3 else 'p',m,63.40+.035*k,2.2,.058 if k<3 else .078,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(65.5,66.45,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
