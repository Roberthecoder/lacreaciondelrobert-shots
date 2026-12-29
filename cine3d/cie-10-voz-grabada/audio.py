# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=66.5; N=int(SR*DUR); rng=np.random.default_rng(2013); t=np.arange(N)/SR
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
sala=ruido(80,420);aire=ruido(300,2400);bajo_r=ruido(40,160);carne=ruido(60,360)
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.012*sala*(env(-1,6.4)+env(28.9,36.1)+env(56.5,80))*d+.012*np.roll(aire,c*777)*(env(6.4,15.2)+.5*env(29,33.7))*d
    amb[:,c]+=.030*np.roll(carne,c*555)*(env(15.2,17.7)+env(20.7,22.6)+env(54,56.7))*d+.022*np.roll(bajo_r,c*333)*(env(17.6,20.8)+env(25.5,29)+env(51.8,54.1))*d
# ---- efectos en el cuadro
def onda_aire(t0,g,f=900,pan=0): # frente azul: soplo corto y claro
    n=int(.30*SR);q=np.arange(n)/SR;x=fft_filtro(rng.standard_normal(n),f*.6,f*2.6);x/=np.sqrt(np.mean(x**2));pon(sfx,x*np.sin(np.pi*q/.30)**2,t0,g*.5,pan);pon(sfx,ping(f,.35,.03),t0+.03,g*.55,pan)
def onda_hueso(t0,g,f=98,pan=0): # frente dorado: golpe grave y redondo
    pon(sfx,golpe(f,.42,8,.05),t0,g,pan);pon(sfx,ping(f*2,.5,.02,((1,1),(2.02,.3))),t0,g*.35,pan)
pon(sfx,golpe(900,.06,120,.5),0,.10)
for k in range(13): onda_aire(.18+.46*k,.034 if k<9 else .022,[1174,988,1318,1174][k%4]*.75,-.3)
soplo(3.6,4.7,700,2600,.045);soplo(4.9,6.2,2600,260,.075,.45);
for i,f in enumerate((587.3,493.9,440,370,293.7,246.9,196)): pon(sfx,ping(f,.7,.01),4.98+i*.16,.030,.25)
soplo(6.0,6.8,300,1500,.045)
for k in range(7): onda_aire(6.44+.42*k,.038,740,.35)
for k in range(4): onda_hueso(8.15+.42*k,.12)
for k in range(9): onda_aire(9.55+.36*k,.040,660+40*(k%3),.3-.06*k)
soplo(12.0,13.0,500,2400,.060,.85);cruj(12.2,12.9,20,.020,2500,7000)
for k in range(9): pon(sfx,golpe(230,.10,45,.4),12.98+.150*k,.055,-.2);pon(sfx,golpe(1500,.03,220,.3),13.03+.150*k,.030,.1)
for k in range(8): gota(600+90*k,.026,13.3+.1*k,.4)
for k in range(4): onda_aire(14.0+.40*k,.045,587,(-1)**k*.5)
soplo(14.9,15.8,1400,220,.060,.3)
q=np.arange(int(2.7*SR))/SR;gl=np.clip(np.sin(17*(q+15.1-15.2)),0,1)**2;x=sum(np.sin(2*np.pi*110*h*q)/h for h in range(1,9))*gl;pon(sfx,x*np.sin(np.pi*q/2.7)**.5,15.1,.030)
for k in range(6): onda_hueso(15.75+.37*k,.13,92)
for k in range(9): onda_hueso(17.55+.40*k,.15+.006*k,98 if k%2 else 82)
soplo(17.4,18.4,160,700,.040);soplo(19.9,20.95,200,1300,.055,.85)
for k in range(5): onda_hueso(20.75+.34*k,.10,98)
for i in range(16): pon(sfx,ping(196*2**([0,2,4,7,9,12,14,16,19,21,24,26,28,31,33,36][i]/12),.5,.01),20.98+i*.092,.022,-.2+.04*i)
soplo(22.3,22.9,900,240,.045)
q=np.arange(int(1.5*SR))/SR;e=np.sin(np.pi*q/1.5)**.6;pon(sfx,(np.sin(2*np.pi*130.8*q)+.30*np.sin(2*np.pi*1046*q+3*np.sin(2*np.pi*13*q))*(1-ss(.5,1.15,q)))*e,22.75,.075)
q=np.arange(int(1.5*SR))/SR;pon(sfx,(np.sin(2*np.pi*98*q)+.4*np.sin(2*np.pi*196*q))*np.sin(np.pi*q/1.5)**.6,24.2,.080,.3)
for k in range(5): onda_hueso(25.65+.72*k,.15+.02*k,65.4 if k%2 else 73.4)
pon(sfx,golpe(1300,.05,150,.6),29.02,.05,-.4)
for k in range(9): onda_aire(29.0+.34*k,.036,698,-.35)
for k in range(5): onda_aire(32.1+.36*k,.036,587,(-1)**k*.5)
soplo(34.1,35.4,400,1100,.030)
soplo(36.2,39.6,220,1500,.055,.7)
for k in range(10): pon(sfx,golpe(1100+60*k,.04,170,.5),37.75+.215*k,.040,(-1)**k*.5);pon(sfx,ping(392*2**([0,2,4,5,7,9,11,12,14,16][k]/12),.4),37.75+.215*k,.020,(-1)**k*.4)
for k in range(8): pon(sfx,ping([784,659,880,740,988,587,831,698][k],.28,.004,((1,1),(2,.5),(3,.3))),41.1+.32*k,.022,[-.5,0,.5][k%3])
for tt,pn in ((43.6,0),(44.0,.5),(44.4,-.5)): pon(sfx,ping(880,1.3,.006),tt,.050,pn);pon(sfx,ping(1318.5,1.1,.006),tt+.06,.035,pn)
q=np.arange(int(1.5*SR))/SR;pon(sfx,np.sin(2*np.pi*np.cumsum(180+260*ss(0,1.5,q))/SR)*np.sin(np.pi*q/1.5),46.5,.055,-.4);pon(sfx,golpe(90,.4,10,.2),48.0,.14,-.4)
q=np.arange(int(1.2*SR))/SR;pon(sfx,np.sin(2*np.pi*np.cumsum(180+110*ss(0,1.2,q))/SR)*np.sin(np.pi*q/1.2),48.0,.050,.4);pon(sfx,golpe(90,.4,10,.2),49.2,.11,.4)
soplo(50.3,51.35,1800,300,.045,.8);pon(sfx,golpe(120,.25,16,.7),51.33,.16)
for k in range(5): onda_hueso(51.75+.60*k,.13+.03*k,61.7 if k%2 else 73.4)
for k in range(7): onda_hueso(54.0+.44*k,.15,73.4 if k%2 else 65.4)
soplo(56.3,57.0,300,1700,.050)
for k in range(8): onda_aire(56.75+.46*k,.030,[880,740,988,880][k%4],-.3)
soplo(60.4,62.3,220,2200,.055,.8)
for i,f in enumerate((146.8,196,246.9,293.7,370,440,587.3)): pon(sfx,ping(f,.9,.01),60.85+i*.20,.030,.25)
for k in range(2): onda_hueso(61.85+.62*k,.14,73.4)
for k,f in enumerate((98,196,293.7,392,493.9,587.3)): pon(sfx,ping(f,2.9,.03),63.30+.03*k,.045,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),63.97,.05)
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
# Dos voces: el AIRE (cuerda pulsada y campanita, arriba) y el HUESO (cuerda frotada, abajo). Sol mayor / mi menor. Solo juntas suenan llenas.
A1=[(74,.5),(79,.5),(78,.5),(76,.5),(74,1),(71,1)];A2=[(72,.5),(76,.5),(79,.5),(76,.5),(74,1.5),(0,.5)];A3=[(69,.5),(72,.5),(76,.5),(74,.5),(72,.5),(71,.5),(69,1)];A4=[(66,.5),(69,.5),(74,1),(71,1),(67,1)]
H1=[(43,1.5),(47,.5),(50,1),(52,1)];H2=[(48,1.5),(52,.5),(50,2)];H3=[(45,1),(48,1),(47,1),(45,1)];H4=[(50,1.5),(48,.5),(43,2)]
# 1 gancho: el aire solo, con un bajo que se retira en «sin tus huesos»
x=frase('p',.30,A1,.070,-.25);frase('p',x,A2,.070,.2);bajo(.30,[43,47],.075);bajo(2.6,[48],.065,2)
nota('c',78,5.05,1.2,.035,.3);nota('c',74,5.63,1.4,.030,-.3)
# 2 dos caminos: primero habla uno, después contesta el otro
frase('p',6.45,[(74,.5),(79,.5),(78,.5),(76,.5)],.070,-.35);frase('a',8.15,[(43,.75),(47,.5),(50,1)],.090,.3)
# 3 aire: arpegio que sube y da la vuelta, nunca el mismo dibujo
AC=[(67,71,74,79),(64,67,71,76),(60,64,67,72),(62,66,69,74),(64,67,72,76)];PT=[(0,1,2,3,2,1),(3,1,2,0,1,2),(0,2,1,3,2,3)]
x=9.45;j=0
for ac in AC:
    for i in PT[j%3][:4]: nota('c',ac[i]+(12 if j%2==0 and i==0 else 0),x,.7,.034,(-1)**i*.45);x+=B/2
    j+=1
frase('p',10.6,[(79,1),(78,.5),(76,.5),(74,1),(71,.5),(72,.5),(74,2)],.055,.15)
# 4 hueso: el chelo toma el tema abajo
x=frase('a',15.30,H1,.100,-.1);x=frase('a',x,H2,.100,.1);x=frase('a',x,H3,.100,-.1);
for i,(m,tt) in enumerate(((55,16.4),(59,17.6),(57,18.7),(60,19.9),(59,21.0),(62,21.8))): nota('p',m,tt,1.0,.045,(-1)**i*.35)
# 5 pared: lo agudo se apaga nota por nota, queda lo grave
for i,(m,v) in enumerate(((86,.040),(83,.036),(81,.030),(79,.022),(76,.014),(74,.008))): nota('c',m,22.75+i*.36,.6,v,-.4+.1*i)
frase('a',22.7,[(52,2),(48,1.5),(45,1.6)],.090,.15)
# 6 llena: las dos voces juntas con acorde completo
for i,(bs,ch) in enumerate((((43),(55,59,62)),((48),(55,60,64)),((50),(54,57,62)))):
    nota('a',bs,25.75+i*2*B,2*B,.115)
    for k,m in enumerate(ch): nota('a',m,25.75+i*2*B+.04*k,2*B,.040,(-1)**k*.35)
frase('p',25.75,[(74,.5),(79,.5),(78,.5),(76,.5),(76,.5),(74,.5),(72,1),(74,1),(69,.5),(74,.5)],.060,-.2)
# 7 micrófono: vuelve el aire solo, más delgado
x=frase('p',29.1,[(79,.5),(76,.5),(74,.5),(71,.5),(72,1),(76,1)],.055,-.4);frase('c',x,[(74,.5),(71,.5),(69,1),(67,1)],.030,.3)
# 8 pregunta: dos notas suspendidas
nota('a',52,33.75,1.9,.070,-.2);nota('a',59,34.3,1.6,.055,.2);nota('p',66,35.1,1.2,.050)
# 9 estudio: paso de curiosidad, bajo que camina y respuestas cortas
W=[40,43,47,45,48,52,50,47,45,43,42,38,40,47,52,50];x=36.3
for i,m in enumerate(W): nota('p',m+12*(i%5==4),x,.6,.080,-.15);x+=B
frase('p',37.45,[(76,.25),(79,.25),(83,.5),(0,1),(81,.5),(78,.5)],.045,.4);frase('p',40.3,[(74,.5),(0,.5),(76,.25),(78,.25),(79,1)],.045,-.4);frase('c',42.6,[(71,.5),(76,.5),(79,1),(78,1)],.032,.3)
# 10 resultado: secuencia que sube
x=45.5
for i,(a,b) in enumerate(((40,64),(42,66),(43,67),(45,69),(47,71),(48,72))):
    nota('a',a,x,B*1.2,.075);nota('p',b,x,.6,.055,-.2);nota('p',b+3+(i in (0,3)),x+B/2,.6,.045,.25);x+=B*1.18
nota('p',67,49.25,.8,.055,.4)
# 11 prueba: todo se vuelve grave
frase('p',50.0,[(59,.5),(62,.5),(67,1)],.055,-.2);x=frase('a',51.8,[(43,1.5),(47,.5),(50,1),(48,1)],.120,-.05);frase('a',x,[(45,1),(43,1),(38,2.2)],.120,.05);nota('a',55,53.4,2.2,.045,.35);nota('a',50,55.0,1.6,.045,-.35)
# 12 regreso: el tema del aire y, al final, las dos voces en cadencia
x=frase('p',56.85,A1,.075,-.2);x=frase('p',x,A3,.070,.2);x=frase('p',x,[(66,.5),(69,.5),(74,.6)],.070);
frase('a',58.0,[(43,2),(47,2)],.055);frase('a',60.45,H4[:2]+[(50,1.2)],.105);nota('a',38,62.2,1.0,.100)
for k,m in enumerate((31,43,50,55,59,62,67,74,79)): nota('a' if k<5 else 'p',m,63.27+.025*k,2.7,.055 if k<5 else .070,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(65.6,66.45,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
