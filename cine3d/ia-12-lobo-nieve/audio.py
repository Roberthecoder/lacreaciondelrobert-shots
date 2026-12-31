# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=66.0; N=int(SR*DUR); rng=np.random.default_rng(1212); t=np.arange(N)/SR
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
# ---- ambientes (casi imperceptibles)
bosque=.42*ruido(200,900);aula=ruido(90,420);hosp=ruido(110,300);cuarto=ruido(120,500)
for c in (0,1):
    d=1+.16*np.sin(2*np.pi*.09*t+c*2.1)
    amb[:,c]+=.006*np.roll(bosque,c*777)*(env(-1,4.5)+env(12.2,17.6)+env(60.8,80))*d+.010*np.roll(aula,c*555)*env(17.5,26.4)*d+.010*np.roll(hosp,c*333)*(env(29.4,41.1)+env(57,60.8))*d+.007*np.roll(cuarto,c*99)*(env(4.5,12.2)+env(26.4,29.4)+env(41.1,57))*d
# ---- efectos en el cuadro
def vidrio(f,t0,g,pan=0,d=.9): pon(sfx,ping(f,d,.004,((1,1),(2.71,.30),(5.2,.10))),t0,g,pan)
def hoja(t0,g,pan=0): soplo(t0,t0+.16,900,3200,g,.35);pon(sfx,golpe(620,.05,110,.6),t0+.12,g*.7,pan)
def sello(t0,g,alto=True):
    pon(sfx,golpe(210,.16,24,.5),t0,g);vidrio(1175 if alto else 392,t0+.02,g*.34,.1,.5);vidrio(1568 if alto else 415,t0+.07,g*.26,-.1,.6)
def escaner(a,b,g): # la línea de luz que recorre la escena
    n=int((b-a)*SR);q=np.arange(n)/SR;u=q/(b-a);f=300+260*u;x=(np.sin(2*np.pi*np.cumsum(f)/SR)+.4*np.sin(2*np.pi*np.cumsum(f*2.01)/SR))*np.sin(np.pi*u)*(.75+.25*np.sin(2*np.pi*22*q));pon(sfx,x,a,g)
escaner(.02,1.35,.030);sello(.58,.10);soplo(.1,1.1,700,300,.016,.5)
soplo(1.5,2.75,1800,300,.055,.6)
for i in range(16): vidrio(1568*2**([0,3,5,7,10][i%5]/12),2.15+.055*i,.013,-.7+.09*i,.5)
pon(sfx,golpe(74,.7,6,.1),2.3,.12)
soplo(4.3,5.0,600,1500,.022);hoja(6.8,.05,-.3)
for i in range(20): hoja(7.05+.082*i,.034,(-.4 if i%2==0 else .4))
for i in range(20): pon(sfx,golpe(300,.05,80,.5),7.55+.082*i,.045,(-.4 if i%2==0 else .4))
soplo(8.9,9.3,500,1400,.026);soplo(10.85,11.25,500,1400,.026);vidrio(1318,9.25,.018,-.4);vidrio(988,11.2,.018,.4)
sello(12.63,.08)
soplo(13.6,15.2,2600,700,.030,.5);cruj(13.9,15.4,60,.010,1500,6000)
escaner(14.55,15.5,.028);sello(15.33,.11,False);soplo(15.8,17.2,400,900,.022)
for i in range(10): soplo(19.83+.13*i,20.1+.13*i,500,1300,.013,.4)
soplo(23.3,24.4,500,2600,.040,.7);pon(sfx,golpe(90,.5,8,.1),24.35,.09)
for i in range(25): soplo(24.72+.04*i,24.98+.04*i,500,1300,.011,.4)
soplo(26.9,27.7,900,400,.020,.6);pon(sfx,golpe(1250,.12,38,.35),27.76,.10,.3);pon(sfx,golpe(330,.10,45,.5),27.76,.10,.3);vidrio(2093,27.78,.022,.3,.5)
for i in range(3): pon(sfx,golpe(120,.25,14,.3),29.6+.28*i,.07,[-.5,.5,0][i])
for i in range(26): pon(sfx,golpe(1500+700*azar(i,3),.018,230,.5),29.6+.9*azar(i,4),.014,azar(i,5)*1.4-.7)
soplo(31.6,33.2,400,1500,.034,.6);escaner(32.3,35.2,.012);soplo(34.7,36.2,1300,400,.030,.5)
for i in range(34): vidrio(523*2**([0,2,4,7,9][i%5]/12+(i//5)*.08),36.5+1.62*i/34,.011,azar(i,8)*1.2-.6,.35)
soplo(38.6,39.6,500,1200,.028);vidrio(784,39.68,.040,.1,.9)
pon(sfx,golpe(900,.05,120,.7),41.0,.06);pon(sfx,golpe(120,.3,14,.1),41.05,.06)
soplo(42.0,43.3,250,900,.032,.8);soplo(43.4,45.5,400,1700,.034,.7);pon(sfx,golpe(1250,.12,38,.35),45.35,.09,.2);vidrio(2093,45.37,.024,.2,.6)
k=env(49.1,50.5,.1,.1)*(.55+.45*np.sin(2*np.pi*3.1*t));sfx+=(.020*ruido(1500,4200)*k)[:,None]
sello(48.15,.08);sello(50.8,.12,False);pon(sfx,golpe(66,.6,7,.1),50.8,.12)
for i in range(58): pon(sfx,golpe(300+240*azar(i,2),.05,75,.4),51.45+1.66*i/58,.024,azar(i,9)*1.4-.7)
def tijera(t0,g): soplo(t0,t0+.12,2500,5200,g,.7);pon(sfx,golpe(2600,.05,90,.6),t0+.12,g*.8,.2)
for i in range(3): tijera(54.68+.27*i,.055)
hoja(55.5,.05,.4);sello(55.98,.09)
for i in range(20): hoja(57.35+.13*i,.015,azar(i,4)*1.2-.6);vidrio(784*2**([0,2,4,7,9][i%5]/12),58.55+.13*i,.010,-.3,.35)
soplo(61.2,62.6,1800,300,.040,.6)
for i in range(16): vidrio(1568*2**([0,3,5,7,10][i%5]/12),61.85+.05*i,.013,-.7+.09*i,.5)
pon(sfx,golpe(74,.7,6,.1),62.05,.12)
for k_,f in enumerate((146.8,220,293.7,370,440,554.4,659.3)): pon(sfx,ping(f,2.9,.03),63.03+.035*k_,.036,(-1)**k_*.2)
pon(sfx,golpe(1200,.05,150,.6),63.72,.05)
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
# «Huellas»: mi dórico. El motivo del lobo (quinta que sube y se queda) y su sombra; la nieve son notas agudas sueltas.
L1=[(64,.5),(71,1),(69,.5),(66,.5),(67,1.5)];L2=[(62,.5),(69,1),(67,.5),(64,.5),(66,1.5)];L3=[(67,.5),(74,.75),(73,.25),(71,.5),(69,.5),(71,1.5)];L4=[(69,.5),(67,.5),(66,.5),(62,.5),(64,2)]
def nieve(t0,ms,v=.020,dt=.31):
    for i,m in enumerate(ms): nota('c',m,t0+i*dt+(.06 if i%3==1 else 0),.9,v*(1-.03*i),(-1)**i*.45)
# 1 el lobo y la nieve
frase('a',.05,L1[:4],.064,-.1);nota('a',40,.05,2.0,.090);nota('p',64,.05,1,.060,.2);nota('p',71,.36,1,.055,.2)
nieve(2.1,(88,83,86,81,78,83,76),.030,.26);nota('a',45,2.1,2.3,.095);nota('a',57,2.25,2.1,.045,.3);frase('p',3.05,[(69,.5),(67,.5),(66,.75)],.054)
# 2 las veinte fotos: tema completo, cuerda pulsada sobre bajo que camina
x=frase('p',4.45,L1,.066,-.1);nota('a',40,4.4,1.7,.080);nota('a',47,5.6,1.4,.060,.2);nota('a',43,6.3,1.0,.075)
for i in range(20): nota('p',(64,71,67,74,66,73,69,76,71,78)[i%10]-(12 if i>9 and i%2 else 0),7.08+.082*i,.5,.034+.0008*i,(-.4 if i%2==0 else .4))
nota('a',45,7.05,1.8,.080);x=frase('a',8.95,L3,.054,-.3);nota('a',43,8.9,1.9,.080);nieve(9.3,(83,86,90,88),.022,.33)
x=frase('p',11.0,[(66,.5),(69,.5),(73,.5),(71,.5)],.058,.3);nota('a',42,10.9,1.4,.080)
# 3 la regla: la misma frase en mayor sobre pasto; cuando nieva baja medio tono y se enfría
frase('p',12.4,[(68,.5),(71,.5),(76,.75),(75,.25),(71,1)],.062,-.1);nota('a',52,12.35,1.4,.055,.2);nota('a',40,12.35,1.9,.085)
for i,m in enumerate((88,87,85,83,80,78)): nota('c',m,13.75+.26*i,.8,.026,(-1)**i*.4)
nota('a',39,14.3,1.1,.085);frase('a',14.45,[(67,.5),(66,.5),(63,1.2)],.055,-.2);nota('a',40,15.4,1.6,.095);frase('p',15.95,[(64,.5),(71,1),(69,.5),(67,.75)],.060,.1);nota('a',55,15.9,1.6,.045,.3)
# 4 el aula: preguntas y respuestas entre dos voces
frase('p',17.7,[(66,.5),(69,.5),(74,.5),(0,.25),(73,.5)],.056,-.4);frase('c',18.7,[(78,.5),(76,.5),(73,.75)],.030,.4);nota('a',47,17.6,2.0,.075)
for i in range(10): nota('p',(62,66,69,73,64,67,71,74,76,78)[i],19.88+.13*i,.6,.040,(-1)**i*.4)
nota('a',43,19.8,1.7,.080);frase('a',21.4,[(71,.75),(69,.5),(66,1)],.050,-.2);nota('a',45,21.5,1.6,.075)
nieve(23.4,(76,81,83,86,88),.028,.2);nota('a',42,23.1,1.5,.085)
for i,ch in enumerate(((62,66,69),(64,67,71),(66,69,74))):
    for q,m in enumerate(ch): nota('a',m,24.75+.55*i+.02*q,.6,.036,(q-1)*.4)
    nota('p',ch[2]+12,24.75+.55*i,.8,.046,.1)
nota('a',38,24.7,1.6,.090)
# 5 la pregunta: queda abierta
nota('a',40,26.5,1.3,.080);nota('a',58,26.7,2.4,.040,.3);frase('p',26.6,[(64,.5),(70,1),(69,.5),(0,.25),(65,.5)],.056,-.1);nota('c',89,27.8,1.2,.026,.3);nota('a',41,28.0,1.4,.075)
# 6 tres hospitales: ostinato de tres notas, una por edificio, que cambia de armonía
x=29.4
for j,(a_,b_,c_,ba) in enumerate(((52,59,67,40),(52,60,69,45),(54,62,69,50),(55,59,66,43),(52,60,67,48),(54,57,66,42))):
    for q,m in enumerate((a_,b_,c_,b_)): nota('p',m,x+q*B*.5,.8,.046 if q else .054,(-.45,0,.45,.1)[q])
    nota('a',ba,x,B*1.9,.074,.1);x+=2*B
frase('a',31.9,[(71,1),(74,.5),(73,.5),(69,1),(66,1)],.044,-.3)
x=36.9
for j,(ch,ba) in enumerate((((64,67,71,74),40),((62,65,71,74),41),((60,64,69,71),45))):
    for q in range(4): nota('p',ch[q],x+q*B*.25,.9,.044,(-1)**q*.4)
    nota('a',ba,x,B*1.5,.082);x+=1.5*B
nota('a',47,39.6,1.6,.075);frase('c',39.7,[(83,.75),(81,.5),(78,1)],.034,.2)
# 7 la ficha: el ostinato se queda en una sola nota
for i in range(12): nota('p',71 if i%4 else 59,41.2+.3125*i,.5,.030+.0016*i,(-1)**i*.25)
nota('a',43,41.1,1.9,.075);nota('a',42,43.0,1.9,.085);frase('a',42.4,[(66,1),(67,.5),(70,1),(71,1.4)],.048,-.2);nota('a',40,45.0,1.2,.090)
# 8 los lunares: tema en otro color, tercera menor abajo; se tuerce al caer el error
frase('p',46.2,[(61,.5),(68,1),(66,.5),(63,.5),(64,1)],.060,.1);nota('a',37,46.1,2.0,.085);frase('c',47.75,[(80,.5),(78,.5),(75,.5),(73,1)],.030,-.3);nota('a',45,48.2,1.8,.070)
nota('a',44,50.7,1.3,.095);nota('a',50,50.75,1.2,.050,.3);nota('a',59,50.8,1.1,.045,-.3)
for i in range(12): nota('p',(56,59,62,65,68,71,74,77,80,77,74,71)[i],51.45+.145*i,.5,.040,(-1)**i*.45)
nota('a',41,51.4,1.7,.085);nota('a',40,53.1,1.4,.090);frase('a',53.2,[(68,.5),(67,.5),(66,.5),(65,.6)],.045,.2)
# 9 recorte: se limpia el acorde
frase('p',54.65,[(66,.43),(69,.43),(73,.43)],.060,-.2);nota('a',38,54.6,1.3,.085)
for q,m in enumerate((62,66,69,74,78)): nota('p',m,55.98+.05*q,1.4,.050,(-1)**q*.3)
nota('a',50,55.95,1.2,.060)
# 10 datos de otros hospitales: las tres voces se cruzan
for i in range(12): nota('p',((67,71,74),(66,69,74),(64,69,73),(62,66,71))[i//3][i%3],57.05+.3125*i,.8,.048,(-.45,0,.45)[i%3])
nota('a',43,57.0,1.0,.080);nota('a',42,57.95,1.0,.080);nota('a',45,58.9,1.0,.082);nota('a',47,59.8,1.0,.085);frase('a',57.4,[(74,1),(73,.5),(71,1),(69,.5),(71,1.5)],.040,.2)
# 11 regreso del lobo, y la nieve otra vez
frase('a',60.75,L1[:4],.062,-.1);nota('p',64,60.75,1,.060,.2);nota('p',71,61.06,1,.056,.2);nota('a',40,60.7,1.5,.090);nieve(61.85,(88,83,86,81),.030,.24);nota('a',45,62.0,1.0,.090)
for k_,m in enumerate((38,45,50,57,62,66,69,73,76,81)): nota('a' if k_<5 else 'p',m,63.03+.03*k_,2.5,.050 if k_<5 else .060,(-1)**k_*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(65.1,65.95,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
