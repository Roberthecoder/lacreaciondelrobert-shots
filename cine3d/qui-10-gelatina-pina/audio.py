# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=64.5; N=int(SR*DUR); rng=np.random.default_rng(2010); t=np.arange(N)/SR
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
coc=ruido(80,500);liq=ruido(120,800);sala=ruido(60,420);burb=ruido(300,1600)
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.012*coc*(env(-1,8.7)+env(17.6,19.7)+env(28,30.7)+env(46.4,80))*d
    amb[:,c]+=.036*np.roll(liq,c*777)*(env(8.7,17.6)+env(19.7,28)+env(39.8,41.2)+env(43.8,46.4))*d
    amb[:,c]+=.028*np.roll(sala,c*333)*(env(30.6,39.9)+1.3*env(41.1,43.8))*d+.013*np.roll(burb,c*99)*(env(37.5,39.9)+1.1*env(41.1,43.8)+1.4*env(59.9,80,.8))*(.6+.4*np.sin(2*np.pi*3.1*t+c)*np.sin(2*np.pi*.7*t))
# ---- efectos en el cuadro
pon(sfx,ping(620,.9,.002),.03,.045,.1);pon(sfx,golpe(190,.12,24,.6),.02,.10);soplo(.05,1.3,900,220,.075,.3)
for i in range(6): te=.36+.05*i;pon(sfx,golpe(210-9*i,.14,24,.7),te+.05,.060,(-1)**i*.4);gota(300+40*i,.05,te+.10,(-1)**i*.4)
gota(260,.10,2.70);pon(sfx,ping(1900,.5,.001),2.72,.018,.3);soplo(2.9,3.5,300,1200,.025)
for i in range(13): gota(380+260*rng.random(),.030,3.85+.09*i,rng.uniform(-.3,.3))
soplo(4.9,5.6,1200,300,.035,.3);pon(sfx,golpe(130,.2,18,.5),6.96,.06,.3);pon(sfx,golpe(420,.10,40,.6),7.59,.06,-.3);soplo(7.8,9.0,260,2600,.055,.8)
for k,f in enumerate((440,554.4,659.3)): pon(sfx,ping(f,1.3,.01),9.05+.45*k,.030,(k-1)*.5)
soplo(9.1,10.7,300,1300,.028);soplo(10.9,12.2,2200,260,.045,.3)
for i in range(18): pon(sfx,ping(880*2**([0,2,4,7,9][i%5]/12),.30,.002),12.2+.085*i,.011,rng.uniform(-.7,.7))
for i in range(10): gota(520+200*rng.random(),.030,14.6+.12*i,rng.uniform(-.6,.6))
for k,f in enumerate((293.7,440,587.3,740)): pon(sfx,ping(f,1.6,.01),16.78+.05*k,.028,-.2+.1*k)
soplo(17.4,18.2,900,300,.030,.3);soplo(18.6,19.9,260,3000,.062,.85);gota(200,.13,19.75)
for k,f in enumerate((587.3,740,880,1174.7)): pon(sfx,ping(f,1.4,.02),19.95+.07*k,.020,(-1)**k*.5)
def tijera(te,g,pan=0): pon(sfx,golpe(1900,.05,130,1.2),te,g,pan);pon(sfx,golpe(1250,.07,90,1.0),te+.055,g*.9,pan)
tijera(21.33,.11);tijera(22.13,.11)
for s in range(3):
    for m in range(5): tijera(23.03+.24*s+.72*m,.050,(s-1)*.6)
soplo(24.4,27.6,900,170,.040,.5)
for i in range(16): gota(420-14*i,.034,25.4+.15*i,rng.uniform(-.6,.6))
soplo(27.6,28.05,400,900,.025);pon(sfx,golpe(120,.35,11,.5),28.05,.13)
for te in (28.05,29.65):
    n=int(.7*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*170*q+3*np.sin(2*np.pi*8.5*q)*np.exp(-q*3))*np.exp(-q*5)*np.minimum(1,q/.006),te+.02,.10)
soplo(30.4,31.1,900,260,.030,.3)
for i in range(22): pon(sfx,golpe(2100 if i%2 else 1700,.03,200,.7),34.9+.1*i,.030,.1)
pon(sfx,ping(1318.5,.9,.002),37.1,.040);pon(sfx,ping(1760,.9,.002),37.22,.034)
for i in range(8): pon(sfx,golpe(1900 if i%2 else 1500,.03,200,.7),38.05+.2*i,.034,.1)
soplo(39.2,40.1,260,2600,.055,.85)
for i in range(14): pon(sfx,ping(988*2**(-i*1.2/12),.35,.002),40.1+.075*i,.022,(-1)**i*.4)
soplo(40.0,41.2,1500,200,.045,.4)
for i in range(4): pon(sfx,golpe(300+40*(i%2),.12,30,.8),41.35+.62*i,.050,(-1)**i*.5);pon(sfx,ping(1450+90*i,.4,.001),41.36+.62*i,.012,(-1)**i*.5)
soplo(41.6,43.8,1800,3600,.040,.6);soplo(43.5,44.3,1500,240,.040,.3)
for i in range(3): pon(sfx,golpe(1500,.04,150,.8),44.85+.3*i,.030,(i-1)*.5)
soplo(46.2,47.0,1200,300,.030,.3)
for i in range(13): pon(sfx,ping(440*2**([0,2,4,7,9,12][i%6]/12),.4,.002),47.1+.075*i,.018,rng.uniform(-.6,.6))
for te in (49.72,50.32,52.52): gota(420,.16,te);gota(740,.07,te+.1)
soplo(52.4,53.5,700,180,.045,.5)
for i in range(8): gota(330-14*i,.036,52.7+.1*i,rng.uniform(-.4,.4))
gota(260,.09,54.35);pon(sfx,ping(1900,.5,.001),54.37,.016,.3)
for i in range(15): gota(380+260*rng.random(),.028,56.0+.09*i,rng.uniform(-.3,.3))
soplo(57.5,58.8,300,900,.030)
for te in (58.75,59.5):
    n=int(.7*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*170*q+3*np.sin(2*np.pi*8.5*q)*np.exp(-q*3))*np.exp(-q*5)*np.minimum(1,q/.006),te+.02,.085)
soplo(59.7,60.5,300,900,.030)
for i in range(30): gota(170+230*rng.random(),.024,60.0+3.4*rng.random(),rng.uniform(-.5,.5))
for k,f in enumerate((146.8,220,293.7,370,440,587.3)): pon(sfx,ping(f,2.9,.03),61.25+.03*k,.038,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),61.92,.05)
# ---- música: tema propio (motivo, respuesta, secuencia, cadencia), 104 pulsos por minuto, cada parte con su textura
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
# re mayor: el tema tiembla (corcheas que rebotan) y se vuelve red cuando las voces se enlazan
mA=[(62,.5),(66,.5),(69,.5),(71,.5),(69,1),(66,1)];rA=[(64,.5),(67,.5),(71,.5),(69,.5),(67,.5),(66,.5),(64,1)];sA=[(66,.5),(69,.5),(74,1),(73,.5),(71,.5),(69,1)];cA=[(71,.5),(69,.5),(67,.5),(64,.5),(62,2)]
# 1 cocina
x=frase('p',.15,mA,.082,-.2);frase('p',x,rA,.078,.2);bajo(.15,[38,45,43,45],.070);nota('p',57,.15+B*1.5,1,.04,.4);nota('p',57,.15+B*5.5,1,.04,.4)
# 2 piel, hueso, colágeno: canto en cuerda frotada, si menor
x=5.1
for m,p in [(71,1),(74,1),(73,.5),(71,.5),(69,1),(67,1),(66,1)]: nota('a',m,x,p*B*1.03,.060,.1);x+=p*B
bajo(5.1,[35,43,38],.060,2);roto(5.1,[(47,54,59,62),(43,50,59,62)],[(0,2,1,3),(0,3,2,1)],.038)
for k,l in enumerate(((62,1.5),(66,1.2),(69,1.0))): nota('p',l[0]+12,9.05+.45*k,l[1],.050,(k-1)*.5)
# 3 la red: tres voces separadas que se van enlazando en canon
x=11.0
frase('c',x,[(74,.5),(0,.5),(71,.5),(0,.5),(66,.5)],.030,-.5);frase('p',x+B*2.5,mA,.060,-.45);frase('p',x+B*4.5,mA,.050,.45,12);frase('a',x+B*6.5,[(50,1),(54,1),(57,1),(59,1)],.050,0)
bajo(x+B*2.5,[38,43,45,38],.062);frase('p',x+B*8.5,cA,.066,.2)
# 4 piña y bromelina: mi menor, saltos
frase('p',17.7,[(64,.5),(71,.5),(67,.5),(76,1.2)],.066,-.2);bajo(17.7,[40,36],.058,1.8)
roto(20.0,[(52,59,64,67),(48,55,64,67),(45,52,60,64)],[(0,2,1,3),(3,1,2,0)],.036,'c',.5);bajo(20.0,[40,36,33],.058)
# 5 cortes: el tema se parte en pedazos cada vez más cortos y baja
for te,sq in ((23.0,[(62,.5),(66,.5),(69,.5)]),(24.1,[(71,.5),(69,.5)]),(24.9,[(66,.5),(65,.5)]),(25.6,[(62,.4),(60,.4)]),(26.3,[(59,.3)]),(26.8,[(57,.3)])): frase('p',te,sq,.070,rng.uniform(-.4,.4))
bajo(23.0,[43,42,41,40],.064,1.9)
# 6 la pregunta: rebote que se queda abierto
frase('p',28.1,[(62,.25),(66,.25),(69,.5),(74,.5),(73,1.6)],.078,.1);nota('a',45,28.1,2.2,.058)
# 7 laboratorio: reloj de cuerdas, cuatro dibujos distintos, luego sube medio tono con los 80 grados
ac=[(38,50,57,62),(43,50,59,62),(40,52,55,64),(45,52,57,61)];pt=[(0,2,1,3),(0,3,1,2),(0,1,3,2),(0,2,3,1)];x=30.75
for j in range(6):
    a=ac[j%4];roto(x,[a],[pt[(j+j//4)%4]],.042,'p',.5,.45);nota('a',a[0],x,2*B*.95,.055);x+=2*B
frase('a',33.1,sA,.040,.1);frase('c',35.4,[(74,.5),(78,.5),(81,1),(79,.5),(78,.5)],.030,-.3)
for j,a in enumerate(((39,51,58,63),(42,54,58,63))): roto(37.75+j*2*B,[a],[pt[j+1]],.046,'p',.5,.45);nota('a',a[0],37.75+j*2*B,2*B,.062)
frase('p',40.1,[(75,.25),(72,.25),(69,.25),(66,.25),(63,.25),(58,.6)],.056,.2)
# 8 lata y red entera: vuelve re mayor, firme
x=frase('p',41.25,mA,.074,-.2);frase('p',x,sA,.074,.2);bajo(41.25,[38,43,40,45],.072)
# 9 kiwis: campanitas saltarinas en sol, respuesta en cuerda
x=frase('c',46.5,[(67,.5),(71,.25),(74,.25),(79,.5),(76,.5),(74,1)],.036,-.3);frase('p',x,[(72,.5),(71,.5),(69,.5),(67,.5),(66,1)],.062,.3);bajo(46.5,[43,40,36,38],.056)
x=frase('c',51.1,[(74,.5),(71,.25),(67,.25),(69,1)],.034,.3);frase('p',52.3,[(66,.5),(64,.5),(62,.5),(59,.6)],.056,-.2);nota('a',43,51.1,1.2,.056);nota('a',38,52.3,1.1,.056)
# 10 regreso: tema completo a dos voces, secuencia y cadencia
x=frase('p',53.6,mA,.084,-.15);x=frase('p',x,sA,.082,.15);x=frase('p',x,rA,.082,-.1)
q0=53.6
for m,p in [(50,2),(54,2),(55,2),(57,2),(55,2),(57,2)]: nota('a',m,q0,p*B*.97,.044,.25);q0+=p*B
bajo(53.6,[38,43,40,38,43,45],.078);frase('p',60.55,[(64,.5),(61,.5)],.08)
for k,m in enumerate((38,50,57,62,66,69,74)): nota('a' if k<4 else 'p',m,61.22+.03*k,2.3,.058 if k<4 else .078,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(63.6,64.45,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
