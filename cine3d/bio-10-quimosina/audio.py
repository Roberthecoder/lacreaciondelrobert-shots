# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=67.25; N=int(SR*DUR); rng=np.random.default_rng(1990); t=np.arange(N)/SR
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
coc=ruido(80,500);liq=ruido(120,800);sala=ruido(60,420);burb=ruido(300,1600);campo=ruido(600,4200)
raf=.55+.45*np.sin(2*np.pi*.11*t+.6)*np.sin(2*np.pi*.043*t+2)
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.013*coc*(env(-1,2.8)+env(4.4,6.9)+env(11.1,15)+env(58.9,80))*d+.010*np.roll(campo,c*511)*env(6.9,11.1)*raf*d+.010*coc*env(6.9,11.1)
    amb[:,c]+=.038*np.roll(liq,c*777)*(env(2.8,4.4)+.8*env(15.2,36.1)+env(36.1,44.2)+env(54.3,56.1))*d
    amb[:,c]+=.030*np.roll(sala,c*333)*env(44.2,54.3)*d+.014*np.roll(burb,c*99)*env(45.2,49.7,1.5,.5)*(.6+.4*np.sin(2*np.pi*3.1*t+c)*np.sin(2*np.pi*.7*t))+.012*np.roll(campo,c*311)*env(56.1,59)*raf
# ---- efectos en el cuadro
for te,g in ((.44,.20),(1.78,.18),(5.01,.18),(5.41,.17),(5.76,.15)): gota(430,g,te,-.15);gota(760,g*.45,te+.11,.1);pon(sfx,golpe(150,.16,26,.5),te,g*.5)
soplo(2.45,3.2,300,2200,.050,.6)
for i in range(16): gota(300+500*rng.random(),.018,2.9+1.5*rng.random(),rng.uniform(-.7,.7))
soplo(5.55,6.05,900,260,.035);cruj(5.92,6.40,46,.022,500,2400,-.2);cruj(6.47,6.92,46,.022,500,2400,.2);pon(sfx,ping(1318,.8,.002),5.92,.016,-.2);pon(sfx,ping(1568,.8,.002),6.47,.016,.2)
soplo(6.7,7.4,1400,300,.035,.3);cruj(6.95,8.3,34,.018,900,4200)
for i in range(9): te=7.15+i*.5; pon(sfx,golpe(190-6*(i%3),.13,30,.7),te,.050,.35);gota(230,.040,te+.09,.3)
soplo(8.30,9.0,500,3800,.060,.6)
for k,f in enumerate((392,493.9,587.3,784)): pon(sfx,ping(f,1.4,.01),8.72+.05*k,.030,-.2+.1*k)
n=int(1.45*SR);q=np.arange(n)/SR;x=fft_filtro(rng.standard_normal(n),300,2600);x/=np.std(x);pon(sfx,x*np.sin(np.pi*q/1.45)**.6*(.6+.4*np.sin(2*np.pi*(14+8*q)*q)),11.35,.026)
for i in range(4): pon(sfx,golpe(120-8*i,.25,14,.3),11.55+i*.32,.060,(-1)**i*.3)
cruj(12.66,12.82,10,.050,700,2600);soplo(12.5,14.3,220,900,.038,.7);gota(220,.05,13.95);soplo(14.2,15.4,260,2800,.062,.85);gota(180,.16,15.3)
for k,f in enumerate((587.3,784,987.8,1174.7)): pon(sfx,ping(f,1.6,.02),16.35+.07*k,.022,(-1)**k*.5)
soplo(17.4,18.4,1200,240,.040,.3)
for i in range(26): pon(sfx,ping(1174.7*2**([0,2,4,7,9][i%5]/12),.22,.002),20.2+i*.055,.008,rng.uniform(-.7,.7))
for te in (23.55,25.45):
    n=int(.5*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*(150*q+55*q*q)+2.2*np.sin(2*np.pi*13*q)*np.exp(-q*7))*np.exp(-q*8)*np.minimum(1,q/.006),te-.02,.15);cruj(te-.10,te+.12,22,.018,1400,5200);soplo(te-.8,te,200,700,.030,.95)
soplo(26.6,28.5,240,900,.050,.8);pon(sfx,golpe(105,.35,11,.3),28.45,.12);pon(sfx,ping(784,1.1,.003),29.72,.050,-.2);pon(sfx,ping(880,1.1,.003),30.72,.050,.2)
pon(sfx,golpe(1900,.05,130,1.2),31.30,.11);pon(sfx,golpe(1250,.07,90,1.0),31.36,.10);soplo(31.36,32.2,700,2600,.040,.25)
for i in range(9): pon(sfx,golpe(130+9*i,.20,18,.25),33.0+.09*i,.055,(-1)**i*.4)
for i in range(16): pon(sfx,ping(784*2**([0,4,7,12,16][i%5]/12),.7,.002),33.42+.06*i,.018,(-1)**i*.5)
soplo(34.5,36.0,900,220,.045,.3);cruj(34.8,35.8,26,.012,300,1300)
soplo(35.9,36.6,300,1300,.040);soplo(37.0,38.0,600,3000,.045,.7)
soplo(38.8,39.5,500,2000,.035)
pon(sfx,golpe(330,.10,42,.8),40.74,.10);pon(sfx,ping(1174.7,1.5,.003),40.78,.040,-.3);pon(sfx,ping(1480,1.5,.003),40.84,.036,.3);gota(260,.11,41.55)
for i in range(22): gota(520*2**([0,2,4,7,9,12][i%6]/12),.030,42.2+.062*i,(-1)**i*.4)
pon(sfx,golpe(88,.5,8,.2),43.7,.08);soplo(43.9,44.8,1200,200,.045,.3)
pon(sfx,golpe(62,.8,5,.2),44.78,.15)
for i in range(34): gota(170+230*rng.random(),.026,45.6+4.0*rng.random()**.8,rng.uniform(-.5,.5))
pon(sfx,golpe(74,.6,7,.4),47.22,.12)
for a in (49.35,51.35,53.0): soplo(a,a+.62,260,420,.040,.5);cruj(a,a+.6,24,.016,500,1500);pon(sfx,golpe(210,.10,34,.6),a+.60,.060)
for a,b2 in ((50.0,51.25),(51.98,52.95)):
    n=int((b2-a)*SR);q=np.arange(n)/SR;x=fft_filtro(rng.standard_normal(n),350,3000);x/=np.std(x);pon(sfx,x*np.minimum(1,q/.05)*np.minimum(1,(b2-a-q)/.05)*.5+np.sin(2*np.pi*(240*q+(260/(b2-a))*q*q*.5))*(.35+.3*np.sin(2*np.pi*17*q))*np.minimum(1,(b2-a-q)/.05),a,.034)
for a in (52.44,54.02): pon(sfx,golpe(900,.06,80,.9),a,.075);pon(sfx,golpe(260,.10,32,.4),a,.060)
soplo(54.0,54.7,900,260,.035)
for i in range(26): gota(620*2**([0,3,5,7,10][i%5]/12),.018,54.4+.075*i,rng.uniform(-.6,.6))
soplo(55.8,57.4,180,1500,.048,.8);cruj(56.3,57.6,60,.018,900,3800)
soplo(58.7,59.4,1500,300,.035,.3);cruj(59.95,61.25,80,.026,260,1500,.1);pon(sfx,golpe(115,.3,12,.5),61.25,.080);cruj(60.5,61.6,16,.030,500,1600,.4)
for k,f in enumerate((98,196,293.7,392,493.9,587.3)): pon(sfx,ping(f,2.9,.03),64.1+.03*k,.040,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),64.72,.05)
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
mot=[(67,1),(71,.5),(74,.5),(72,.5),(71,.5),(69,1)];resp=[(66,.5),(69,.5),(72,1),(71,.5),(69,.5),(67,1)];sec=[(64,1),(67,.5),(71,.5),(69,.5),(67,.5),(66,1)];cad=[(69,.5),(72,.5),(71,.5),(66,.5),(67,2)]
def bajo(t0,notas,v=.10,paso=2):
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v,(-.15 if i%2 else .15))
def roto(t0,ac,pat,v,ins='p',paso=.5,pan=.35): # acorde desgranado: ac por compás, pat = orden de las voces
    x=t0
    for j,a in enumerate(ac):
        for k in pat[j%len(pat)]:
            if k is not None: nota(ins,a[k],x,paso*B*1.6,v*(1.1 if k==0 else .9),pan*(-1)**k)
            x+=paso*B
# 1 cocina: el tema en cuerda pulsada, sol mayor (vals de cuatro notas y respuesta)
frase('p',.25,mot,.080,-.2);bajo(.25,[43,38],.070);nota('p',50,.25+B*1.5,1,.045,.4);nota('p',55,.25+B*2.5,1,.045,.4)
frase('c',2.75,[(64,.5),(67,.5),(71,1),(70,.75)],.036,.2);nota('a',40,2.75,1.5,.055)
frase('p',4.5,resp,.080,.2);bajo(4.5,[38,43],.070)
# 2 el becerro: canto largo en cuerda frotada, sexta de campo abajo
x=6.95
for m,p in [(71,1.5),(72,.5),(74,1.5),(71,.5),(69,1),(67,1),(69,1)]: nota('a',m,x,p*B*1.03,.066,.1);x+=p*B
roto(6.95,[(43,50,55,59),(48,55,60,64)],[(0,2,1,3),(0,3,2,1)],.040)
bajo(6.95,[43,48],.050,3.5)
# 3 no alcanza: el motivo baja y pierde notas
frase('p',11.15,[(71,.5),(69,.5),(67,.5),(66,.5),(64,1),(0,.5),(62,.5),(59,1)],.066,-.1);bajo(11.15,[40,36,35],.070)
nota('a',66,13.9,1.35,.045,.2);nota('a',57,13.9,1.35,.045,-.2)
# 4 dentro de la gota: campanitas, el tema abierto en acordes
pr=[(55,62,66,71),(52,59,66,69),(48,55,64,71),(50,57,64,69)]
roto(15.2,[tuple(n+12 for n in a) for a in pr[:2]],[(0,2,1,3),(3,1,2,0)],.032,'c',.5)
bajo(15.2,[43,40],.060);nota('p',74,16.45,1,.05,.2);nota('p',78,16.45+B*.5,1,.05,-.2);nota('p',79,16.45+B,2,.05,.1)
# 5 micelas: cuerda pulsada que flota, luego dos voces que chocan y se separan
x=frase('p',17.75,mot,.070,-.25);x=frase('p',x,sec,.066,.25);bajo(17.75,[36,43,40,38],.060)
for te,a,b2 in ((22.35,(64,67,71),(67,64,60)),(24.35,(66,69,72),(69,66,62))):
    for i in range(3): nota('p',a[i],te+i*.36,.8,.058,-.5);nota('p',b2[i]+12,te+i*.36,.8,.048,.5)
    nota('a',b2[2]-12,te+1.05,1.0,.060)
# 6 el corte: pulso que cuenta, medio tono de tensión, silencio y tijera
for i in range(14):
    te=26.75+i*B*.5
    if te<30.6: nota('p',(52,55,59,58)[i%4] if i<8 else (52,57,60,59)[i%4],te,.5,.046+.002*i,(-1)**i*.3)
nota('a',40,26.75,2.2,.070);nota('a',41,29.0,1.9,.075);nota('a',71,29.7,.95,.036,-.3);nota('a',72,30.7,.55,.040,.3)
# 7 se une la cuajada: secuencia que sube y descansa en sol
x=frase('p',32.05,[(62,.5),(67,.5),(71,1),(64,.5),(69,.5),(72,1)],.074,-.2);x=frase('p',x,cad,.076,.15);bajo(32.05,[43,45,38,43],.075,1.8)
# 8 la pregunta y el gen: mi menor, la frase se queda abierta; al cerrar el anillo pasa a mayor
frase('c',36.3,[(64,.5),(67,.5),(71,1),(70,1.5)],.042,.2);nota('a',52,36.3,1.6,.050);nota('a',46,38.0,.8,.050)
frase('p',39.0,[(64,.5),(66,.5),(67,.5),(71,1.4)],.066,-.3);nota('a',40,39.0,1.6,.060);nota('a',47,40.75,1.2,.060);frase('p',40.78,[(71,.25),(74,.25),(79,.9)],.066,.3)
roto(41.95,[(55,59,62,67),(57,60,64,69)],[(0,1,2,3,2,1),(0,2,1,3)],.050,'p',.25);nota('a',43,41.95,2,.060)
# 9 la planta, 1990: motor de cuerdas pulsadas con cuatro dibujos distintos, el tema encima, más alto
ac9=[(43,50,55,59),(40,52,55,59),(48,52,55,64),(50,54,57,62)]
pt9=[(0,2,1,3),(0,1,3,2),(0,3,1,2),(0,2,3,1)]
x=44.35
for j in range(8):
    a=ac9[j%4]
    if j>=4: a=tuple(n+(2 if j<8 else 0) for n in a)
    roto(x,[a],[pt9[(j+j//4)%4]],.046,'p',.5,.45);nota('a',a[0]-(12 if a[0]>47 else 0),x,2*B*.95,.062);pon(mus,golpe(58,.35,10,.05),x,.075)
    if j%2: pon(mus,golpe(240,.10,34,.9),x+B,.022,.3)
    x+=2*B
x=frase('a',44.35,[(79,1),(83,.5),(86,.5),(84,.5),(83,.5),(81,1)],.044,.1);frase('a',x+.0,[(78,.5),(81,.5),(84,1),(83,.5),(81,.5),(79,1)],.044,-.1)
x=frase('p',49.1,[(69,1),(73,.5),(76,.5),(74,.5),(73,.5),(71,1)],.074,-.2);frase('p',x,[(68,.5),(71,.5),(74,1),(73,.5),(71,.5),(69,1)],.074,.2)
# 10 levadura y moho: campanitas saltarinas, dibujo irregular
frase('c',54.35,[(74,.5),(0,.25),(76,.25),(79,.5),(74,.5),(71,.75),(69,.25)],.040,-.3);frase('p',54.35+B*1.5,[(62,.5),(59,.5),(55,.5)],.05,.4);bajo(54.35,[43,40],.055,1.5)
frase('c',56.25,[(72,.5),(76,.25),(79,.25),(81,1),(79,.5),(76,.5),(78,1)],.038,.3);roto(56.25,[(48,55,60,64),(50,57,60,66)],[(0,2,3,1),(0,1,3,2)],.044);bajo(56.25,[36,38],.060)
# 11 regreso: el tema completo, dos voces y cadencia
x=frase('p',59.0,mot,.086,-.15);x=frase('p',x,sec,.084,.15);x1=x
for m,p in [(59,2),(57,2),(55,2),(54,2)]: pass
q0=59.0
for m,p in [(55,2),(62,2),(59,2),(57,2)]: nota('a',m,q0,p*B*.97,.046,.25);q0+=p*B
bajo(59.0,[43,38,40,38],.080)
frase('p',x1+.0,[(69,.4),(72,.4)],.08)
for k,m in enumerate((43,55,59,62,67,71,79)): nota('a' if k<4 else 'p',m,64.08+.03*k,2.4,.058 if k<4 else .078,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(66.4,67.2,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
