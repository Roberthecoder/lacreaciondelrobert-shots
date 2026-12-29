# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=64.5; N=int(SR*DUR); rng=np.random.default_rng(1111); t=np.arange(N)/SR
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
noche=ruido(250,1500);grillo=ruido(3800,5200);cuarto=ruido(80,420);chip=ruido(140,520)
for c in (0,1):
    d=1+.16*np.sin(2*np.pi*.09*t+c*2.1);calle=env(-1,8.6)+env(14.1,20.9)+env(38.6,43.7)+env(47.7,50.9)+env(54.5,80)
    amb[:,c]+=.010*np.roll(noche,c*777)*calle*d+.0035*np.roll(grillo,c*900)*calle*(.5+.5*np.sign(np.sin(2*np.pi*2.3*t+c))*ss(-1,1,np.sin(2*np.pi*2.3*t+c)))
    amb[:,c]+=.020*np.roll(chip,c*555)*(env(8.8,14.1)+env(26.3,29))*d+.012*np.roll(cuarto,c*99)*(env(20.9,26.4)+env(28.9,38.6)+env(43.7,47.7)+env(50.9,54.5))*d
# ---- efectos en el cuadro
def vidrio(f,t0,g,pan=0,d=.9): pon(sfx,ping(f,d,.004,((1,1),(2.71,.30),(5.2,.10))),t0,g,pan)
def disparo(t0,g,pan=0): # obturador: dos chasquidos secos
    pon(sfx,golpe(1700,.035,190,.8),t0,g,pan);pon(sfx,golpe(1050,.05,130,.7),t0+.045,g*.8,pan)
def hoja(t0,g,pan=0): soplo(t0,t0+.16,900,3200,g,.35);pon(sfx,golpe(620,.05,110,.6),t0+.12,g*.7,pan)
disparo(.16,.13)
for i in range(13): hoja(1.80+i*.12,.030,-.6+.05*i)
soplo(5.5,7.0,2600,500,.050,.7);pon(sfx,golpe(150,.16,24,.4),6.95,.09);soplo(6.9,8.5,300,900,.045,.6);soplo(8.2,9.1,500,2600,.070,.85)
for i,f in enumerate((1568,1397,1175,1046,880,784)): vidrio(f,9.0+.13*i,.022,-.4+.16*i,.7)
soplo(10.0,11.0,400,2400,.060,.8)
FT=[(0,10.75),(-2,10.95),(2,11.05),(0,11.2),(1,11.32),(-3,11.4),(2,11.52),(0,11.6),(3,11.7),(-1,11.8),(2,11.9),(-2,12.0),(0,12.05),(2,12.15),(0,12.3),(-3,12.35),(2,12.45)]
for i,(x,tt) in enumerate(FT): gota(620+70*(i%5),.040,tt+.05,x*.2);vidrio([988,1175,1318,1480,1760][i%5],tt+.10,.020,x*.2,.4)
soplo(12.35,13.7,2200,400,.060,.6);cruj(12.8,14.0,70,.014,1500,7000)
disparo(14.35,.08);zz=ruido(120,700);k=env(14.6,16.8,.5,.4)*(.6+.4*np.sin(2*np.pi*10*t));sfx+=(.030*zz*k)[:,None];soplo(15.6,16.9,500,2600,.055,.8)
for i in range(13): disparo(18.0+i*.185,.075,-.4+.06*i)
for i in range(48): pon(sfx,golpe(700+35*(i%12),.04,150,.5),21.98+((i%6)+(i//6))/12*.85+.18*azar(i,20)+.2,.030,(i%6)*.25-.6)
for i in range(13): hoja(23.6+.075*i,.026,.5-.07*i)
pon(sfx,golpe(120,.35,12,.2),24.75,.12);soplo(24.3,26.0,3000,250,.045,.25);vidrio(1175,25.6,.030);vidrio(1760,25.68,.022,.3)
soplo(26.4,27.2,400,1100,.035);soplo(27.15,28.05,1100,350,.035);pon(sfx,golpe(300,.10,45,.5),28.15,.08);
for i,f in enumerate((523,784,1046)): vidrio(f,28.25+.06*i,.034,-.2+.2*i)
for i in range(13): soplo(29.5+.10*i,29.75+.10*i,400+60*i,1300,.018,.5)
pon(sfx,golpe(196,.6,7,.05),31.1,.09);vidrio(622,31.3,.030,-.2,.4);vidrio(740,31.38,.026,.2,.4);pon(sfx,golpe(90,.45,10,.25),31.72,.16);soplo(31.7,32.4,1200,120,.045,.2)
soplo(33.45,35.0,500,900,.022,.5)
for i in range(12): pon(sfx,golpe(1900,.02,260,.5),33.5+i*.125,.016,.4-.03*i)
vidrio(1318,35.0,.036,.1);soplo(35.2,38.0,2400,260,.060,.4)
for i in range(60): pon(sfx,golpe(900+1500*azar(i,6),.03,190,.5),36.2+2.1*(i/60)**.7,.014,azar(i,7)*1.4-.7)
soplo(41.1,42.7,900,110,.060,.6);pon(sfx,golpe(58,1.0,4,.04),42.3,.13);vidrio(880,42.7,.024)
for i in range(9): pon(sfx,golpe(420+45*i,.07,70,.4),45.0+.30*i,.055,(-1)**i*.3);vidrio(784*2**([0,2,4,7,9,12,14,16,19][i]/12),45.15+.30*i,.018,(-1)**i*.3,.45)
for i in range(33): pon(sfx,golpe(230+30*(i%2),.045,90,.6),47.8+i*.0985,.034,(-1)**i*.35)
for i in range(4):
    zz=[52.05,52.75,53.4,54.0][i];soplo(zz-.35,zz+.35,500,2200,.045,.5)
    for j in range(5): vidrio(659*2**([0,3,7,10,14][j]/12)*(1+.12*i),zz+.04*j,.014,-.5+.25*j,.6)
disparo(55.9,.10)
for i in range(13): hoja(57.35+i*.11,.030,-.6+.05*i)
pon(sfx,golpe(150,.2,20,.4),59.0,.10);vidrio(1318,59.2,.030);vidrio(1760,60.65,.036,.2);vidrio(2093,60.75,.026,-.2);soplo(60.2,61.0,900,3000,.030,.7)
for k,f in enumerate((130.8,196,261.6,329.6,392,493.9,587.3)): pon(sfx,ping(f,2.9,.03),61.38+.035*k,.040,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),62.07,.05)
# ---- música: tema propio (motivo, respuesta, secuencia, cadencia), 96 pulsos por minuto, cada parte con su textura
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
# «Trece veces la misma nota»: do mayor con sexta. Un motivo corto se repite corrido (como tomas movidas) y al final suena a la vez.
M1=[(67,.5),(72,.5),(76,.75),(74,.25),(71,1)];M2=[(69,.5),(72,.5),(77,.75),(76,.25),(72,1)];M3=[(74,.5),(71,.25),(67,.25),(69,1),(64,1)];M4=[(65,.5),(69,.5),(74,.5),(71,.5),(72,2)]
def eco(t0,seq,v,n=3,dt=.11): # la misma frase, corrida un poquito: varias tomas
    for i in range(n): x=frase('p' if i%2==0 else 'c',t0+i*dt*B,seq,v*(1,.40,.30,.22)[i],(-1)**i*.12*(i+1),0 if i%2==0 else 12)
    return x-(n-1)*dt*B
# 1 la foto y el abanico
x=eco(.15,M1,.066);x=eco(x,M2,.064,4,.16);nota('a',48,.2,2.0,.070,-.1);nota('a',53,2.2,1.9,.066,.1);nota('a',55,4.1,1.6,.062,-.1);nota('a',62,4.2,1.4,.036,.3)
frase('p',5.65,M3,.060,.2);nota('a',45,5.6,1.8,.075);nota('a',50,7.4,1.3,.070,.1);frase('c',7.5,[(79,.5),(76,.5),(74,.5)],.028,-.3)
# 2 bajar por las lentes
for i,m in enumerate((84,79,76,72,69,64)): nota('c',m,8.95+i*.13,1.1,.034-.002*i,-.4+.15*i)
nota('a',41,8.9,2.1,.095);nota('a',57,9.2,1.7,.045,.3);frase('a',9.9,[(60,.5),(64,.5),(67,.75)],.045,-.3)
# 3 pocas gotas: notas sueltas, compás abierto
nota('a',45,10.9,2.0,.075);nota('a',52,11.1,1.8,.045,-.3)
for i,(m,tt) in enumerate(((76,11.0),(71,11.55),(79,11.95),(72,12.4),(83,12.75))): nota('p',m,tt,1.0,.052,(-1)**i*.4)
nota('a',47,12.9,1.3,.085);nota('a',53,13.0,1.2,.050,.3);nota('a',57,13.1,1.1,.040,-.3)
# 4 la barrida: la melodía tiembla y se embarra
frase('a',14.2,[(69,1),(68,.5),(67,.75),(65,.5),(64,1.2)],.055,.1);frase('a',14.38,[(69,1),(68,.5),(67,.75),(65,.5),(64,1)],.030,-.4);nota('a',45,14.2,1.6,.080);nota('a',44,15.8,1.4,.085)
# 5 ráfaga: trece notas exactas, cada una con su disparo
for i,m in enumerate((60,64,67,71,69,72,76,74,77,76,79,83,84)): nota('p',m,18.0+i*.185,.7,.050+.001*i,-.4+.06*i)
nota('a',48,17.2,1.7,.080);nota('a',53,18.9,1.1,.080,.1);nota('a',55,20.0,1.0,.085)
# 6 se acomodan: contrapunto en dos voces que termina en unísono
x=21.0
for i,(a1,b1,p) in enumerate(((64,72,.5),(65,74,.5),(67,72,.5),(69,77,.5),(71,74,.5),(67,79,.5),(69,76,.5),(72,81,.5))): nota('p',a1,x+.10*(1-i/8),p*B,.052,-.4*(1-i/8));nota('c',b1,x-.06*(1-i/8),p*B,.026,.5*(1-i/8));x+=p*B
bajo(21.0,[45,50],.080,2)
frase('p',23.7,[(71,.5),(74,.5),(79,.5),(76,1.5)],.066);frase('a',23.7,[(59,.5),(62,.5),(67,.5),(64,1.7)],.050,.2);nota('a',43,23.6,1.2,.085);nota('a',48,24.8,1.5,.090)
# 7 la pregunta
nota('a',50,26.5,1.1,.065,-.2);nota('a',56,26.9,1.6,.050,.3);frase('p',26.75,[(74,.5),(77,.5),(80,.5),(0,.5),(79,.25),(83,.75)],.054)
# 8 matemática clásica: tres voces en canon estricto
C1=[(72,.5),(71,.5),(72,.5),(74,.5),(76,1),(72,.5),(69,.5)]
frase('p',29.0,C1,.056,-.4);frase('p',29.0+B,C1[:5],.042,.4,-5);frase('a',29.0+2*B,[(m,p) for m,p in C1[:4]],.040,0,-12);nota('a',45,29.0,1.3,.075);nota('a',41,30.3,1.2,.080);nota('a',43,31.6,1.2,.090);nota('p',55,31.75,1.2,.060);frase('p',32.1,[(67,.5),(71,.5)],.045,.2)
# 9 color: cambia de modo, de tibio a claro
nota('a',44,33.0,1.8,.075);nota('a',51,33.1,1.7,.045,.3);frase('p',33.2,[(68,.5),(72,.5),(75,.5),(74,.5)],.056,-.2);nota('a',43,34.8,1.4,.080);frase('p',34.6,[(71,.5),(74,.5),(79,1)],.060,.2)
AR=[(60,64,67,71),(65,69,72,76),(62,65,69,74),(55,62,65,71)]
x=36.1
for j,ac in enumerate(AR):
    for q in (0,2,1,3): nota('c' if q%2 else 'p',ac[q]+12*(j%2),x,.7,.030 if q%2 else .044,(-1)**q*.5);x+=B*.25
nota('a',48,36.1,1.2,.080);nota('a',50,37.3,1.4,.085)
# 10 casi oscuro: queda una sola voz
frase('a',38.9,[(64,1),(67,.5),(69,1),(71,.75)],.055,.1);nota('a',45,38.9,2.2,.070);nota('a',41,41.1,2.4,.095);frase('p',41.4,[(72,1),(69,1),(65,1.2)],.050,-.2);nota('c',84,42.7,1.3,.022,.3)
# 11 zoom y temblor: escalera que llena huecos; luego trémolo
nota('a',48,44.0,1.7,.075);x=44.1
for m in (60,67,64,71): nota('p',m,x,.8,.050,-.2);x+=B*.33
for i,m in enumerate((72,76,74,77,79,76,81,79,84)): nota('p',m,45.15+.30*i,.7,.046,(-1)**i*.35)
nota('a',53,45.7,1.9,.075)
for i in range(30): nota('p',(69,72)[i%2] if i<16 else (71,74)[i%2],47.85+i*.0985,.35,.026+.010*(i%8==0),(-1)**i*.3)
nota('a',50,47.7,1.6,.080);nota('a',43,49.3,1.5,.085)
# 12 red: cada capa aclara el acorde
for i,(ch,tt) in enumerate((((57,60,64,68),51.0),((57,60,64,67),52.05),((53,60,65,69),52.75),((55,59,65,71),53.4),((60,64,67,72),54.0))):
    for k,m in enumerate(ch): nota('a',m,tt+.03*k,1.0,.034,(-1)**k*.4)
    nota('p',ch[3]+12,tt,1.0,.052,.1)
nota('a',45,51.0,1.6,.075);nota('a',41,52.7,1.2,.080)
# 13 regreso: el motivo corrido se junta hasta sonar como una sola toma
x=eco(54.8,M1,.064,4,.20);x=eco(x,M2,.066,3,.08);nota('a',48,54.8,1.9,.075);nota('a',53,56.8,1.7,.078,.1)
x=58.75
for m,p in ((74,.5),(71,.5),(69,.5),(74,.5),(71,1.4)): nota('p',m,x,p*B,.068,-.1);nota('c',m+12,x,p*B,.028,.2);nota('a',m-12,x,p*B,.030,.1);x+=p*B
nota('a',50,58.7,1.2,.080);nota('a',43,59.9,1.4,.095);nota('a',65,60.0,1.3,.038,.3)
for k,m in enumerate((36,43,48,55,60,64,67,72,76,81)): nota('a' if k<5 else 'p',m,61.38+.03*k,2.7,.052 if k<5 else .062,(-1)**k*.3)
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
