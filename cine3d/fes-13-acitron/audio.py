# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=74.0; N=int(SR*DUR); rng=np.random.default_rng(1306); t=np.arange(N)/SR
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
aire=ruido(250,1800);agua=ruido(90,700);viento=ruido(120,900);coc=ruido(80,500);grillo=ruido(4200,5200)
raf=.55+.45*np.sin(2*np.pi*.11*t+.6)*np.sin(2*np.pi*.043*t+2)
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1);gr=np.clip(np.sin(2*np.pi*13*t+c),0,1)*np.clip(np.sin(2*np.pi*.9*t),0,1)
    des=env(4.6,9.9)+env(14.3,17.0)+env(36.9,55.7)+env(68.7,80)
    amb[:,c]+=.012*coc*(env(-1,4.7)+env(19,29.5)+env(55.7,68.8))*d+.030*np.roll(viento,c*555)*des*raf*d+.0035*np.roll(grillo,c*999)*des*gr
    amb[:,c]+=.016*aire*env(9.9,14.4)*d+.034*np.roll(agua,c*777)*(env(17.0,19.1)+env(24.8,27.2)*1.3+env(29.6,37.0))*d
# ---- efectos en el cuadro
pon(sfx,golpe(120,.35,14,.4),.32,.20);pon(sfx,golpe(150,.2,20,.3),.69,.07);cruj(.34,1.2,70,.030,3500,9000)
soplo(3.4,4.8,300,1600,.055,.8);cruj(4.8,6.4,40,.012,2500,7000);soplo(9.6,10.6,400,1800,.045)
for tt,f in ((10.6,440),(12.05,587.3)):
    for k,m in enumerate((1,1.5,2)): pon(sfx,ping(f*m,1.8,.02),tt+.05*k,.028,-.3 if f<500 else .3)
soplo(11.7,13.4,900,350,.035);cruj(14.45,15.3,90,.045,300,1500);pon(sfx,golpe(75,.5,8,.5),15.5,.16);soplo(15.7,17.2,250,2200,.055,.85)
for i in range(16): gota(420+500*rng.random(),.030,17.0+i*.12,rng.uniform(-.6,.6))
soplo(17.6,18.9,900,250,.030);soplo(19.6,20.5,700,1400,.025);pon(sfx,golpe(500,.10,45,.5),20.45,.08)
for tt in (21.55,21.95,22.2): soplo(tt-.25,tt+.05,1500,5000,.045,.8);cruj(tt-.05,tt+.22,34,.075,500,3200)
for tt in (22.2,22.5,22.75,22.95,23.1): pon(sfx,golpe(105+rng.uniform(-15,20),.3,13,.5),tt,.13,rng.uniform(-.4,.4))
pon(sfx,golpe(180,.16,26,.7),23.1,.18);cruj(23.1,23.6,50,.05,400,2500)
soplo(24.8,27.1,500,900,.050,.3)
for i in range(26): gota(300+300*rng.random()-6*i,.035,25.0+i*.085,rng.uniform(-.3,.3))
for i in range(7): pon(sfx,ping(587.3*2**([0,2,4,5,7,9,12][i]/12),.7),27.45+i*.27,.024,(-1)**i*.3)
for i in range(22): gota(500+45*(i%9),.026,30.1+i*.11,(-1)**i*.4)
for i in range(20): pon(sfx,ping(880*2**([0,3,5,7,10][i%5]/12),.45),31.5+i*.13,.012,(-1)**i*.5)
soplo(33.4,36.6,250,1100,.035,.8);pon(sfx,ping(392,1.6,.02),34.4,.05);pon(sfx,ping(587.3,1.6,.02),34.5,.035)
cruj(39.4,40.2,30,.04,900,3500);pon(sfx,ping(1250,.5,.002),40.05,.035,-.4);cruj(40.25,41.4,130,.075,200,1500);pon(sfx,golpe(52,1.0,4,.4),40.75,.22);soplo(40.7,41.6,180,700,.07,.5);cruj(41.0,42.6,90,.035,400,2600);pon(sfx,golpe(58,.9,6,.5),42.05,.28);soplo(42.1,43.4,700,180,.045,.2)
pon(sfx,golpe(420,.12,40,.5),45.65,.10);soplo(46.5,49.8,250,1300,.045,.85)
for i in range(5): pon(sfx,ping(392*2**([0,3,5,7,12][i]/12),1.0,.01),46.95+i*.65,.030,(-1)**i*.3)
soplo(51.9,53.1,300,1200,.055,.6);pon(sfx,golpe(70,.6,7,.4),53.12,.22);cruj(53.1,53.6,40,.03,300,1800)
for i in range(260): pon(sfx,fft_filtro(rng.standard_normal(700),3000,9000)*np.exp(-np.arange(700)/140),57.55+1.9*rng.random(),.008+.008*rng.random(),.35+rng.uniform(-.2,.2))
cruj(58.6,59.6,16,.018,1200,3000);pon(sfx,ping(740,.9,.002),59.68,.035,.4)
soplo(60.9,61.9,1200,300,.035);soplo(66.4,67.2,500,2200,.045);pon(sfx,golpe(115,.3,14,.4),67.38,.17,-.3);pon(sfx,golpe(135,.3,14,.4),67.98,.17,.3);cruj(67.4,68.5,40,.02,3500,9000);soplo(68.4,69.6,300,900,.04)
for k,f in enumerate((196,293.7,392,493.9,587.3)): pon(sfx,ping(f,3.0,.03),71.4+.03*k,.045,(-1)**k*.2)
clic=golpe(1200,.05,150,.6);pon(sfx,clic,72.02,.05)
# ---- música: tema propio (motivo, respuesta, secuencia, cadencia), 100 pulsos por minuto, cada parte con su textura
from collections import defaultdict
B=.6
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
def ac(ins,t0,ns,d,v,rasg=.028):
    for i,m in enumerate(ns): nota(ins,m,t0+i*rasg,d,v,(i-1.5)*.18)
def vals(t0,armon,v=.050,P=.6): # vals: bajo y dos rasgueos; el compás varía para no repetirse
    for i,(b,ns) in enumerate(armon):
        x=t0+i*3*P;nota('p',b,x,2*P,v*1.5,-.1)
        if i%4!=3: ac('p',x+P,ns,P,v);ac('p',x+2*P,ns[::-1] if i%2 else ns,P,v*.8)
        else: ac('p',x+P,ns[:2],P*.8,v*.9);nota('p',b+7,x+2*P,P,v,.2);nota('p',b+9,x+2.5*P,P*.5,v*.8,.2)
G=(55,59,62);C=(55,60,64);D=(57,60,66);Em=(55,59,64);Am=(57,60,64);Gm=(55,58,62);Cm=(55,60,63);Bb=(58,62,65);Dm=(57,62,65)
mot=[(67,1),(71,.5),(74,1.5),(72,1),(71,.5),(69,1.5)];resp=[(69,1),(72,.5),(76,1.5),(74,1),(72,.5),(71,1.5)];sec=[(71,1),(74,.5),(79,1.5),(76,1),(74,.5),(72,1.5)];cad=[(74,.5),(72,.5),(71,.5),(69,1),(66,.5),(67,3)]
# 1 rosca: vals de cuerdas, tema de Reyes en sol mayor
vals(.25,[(43,G),(48,C),(50,D)],.045);frase('c',.55,[(67,.5),(71,.5),(74,1),(76,.5),(74,.5),(71,1)],.034,.2)
# 2 desierto y planta: el tema en cuerda pulsada, bajo frotado
vals(4.7,[(43,G),(40,Em),(48,C)],.040);frase('p',4.75,mot,.070,-.2);frase('p',8.35,[(76,.5),(74,.5),(72,1),(71,.5),(69,.5)],.060,.25)
# 3 mapa: respuesta en campanitas
frase('c',10.4,resp,.034,-.3);bajo(10.2,[45,50,43,48],.060);frase('p',13.2,[(71,.5),(69,.5),(67,1),(62,1)],.055,.3)
# 4 por dentro y células: arpegio que baja al faltar agua
for k in range(14):
    n=[67,71,74,79,76,72,69,76,74,71,67,64,62,59][k];nota('c',n,16.9+k*.17 if k<7 else 18.05+(k-7)*.20,.8,.034,(-1)**k*.4)
bajo(14.6,[40,45,38,43],.065,1.9)
# 5 corte: ritmo seco, modo menor
for i in range(8): nota('p',[43,50,46,50,41,48,45,50][i],19.3+i*.6,.4,.075,(-1)**i*.2)
frase('p',19.6,[(67,.5),(70,.5),(74,1),(72,.5),(70,.5),(69,1),(66,1)],.060,.2)
# 6 almíbar: vals lento y denso
vals(24.3,[(48,C),(45,Am),(50,D)],.042);frase('a',24.6,[(76,1.5),(74,.5),(72,1),(71,1.5),(69,.5),(74,2.5)],.040,.15)
# 7 ósmosis: dos voces que se cruzan, una baja (agua) y otra sube (azúcar)
frase('c',30.1,[(83,.5),(81,.5),(79,.5),(76,.5),(74,.5),(72,.5),(71,.5),(69,.5),(67,1)],.030,-.4);frase('p',31.6,[(55,.5),(57,.5),(59,.5),(62,.5),(64,.5),(67,.5),(69,.5),(71,.5),(74,1.5)],.060,.4);bajo(30.0,[43,40,45,50,43],.065,2.2);ac('c',34.45,(67,71,74),1.6,.030);frase('p',35.1,[(74,.5),(76,.5),(74,1)],.05,-.2)
# 8 se arranca: el tema en menor, cuerda frotada, y silencio
nota('p',62,37.4,1.6,.06);nota('p',63,38.1,1.6,.055,.3);bajo(38.6,[43,39,38],.080,2.0)
x=39.4
for m,p in [(67,1),(70,.5),(74,1.5),(72,.5),(70,.5),(69,1),(67,1.6)]: nota('a',m,x,p*B*1.02,.062,.1);x+=p*B
# 9 veinticinco años: el tema crece nota a nota, subiendo de registro
for i,(m,b) in enumerate([(55,43),(59,43),(62,40),(64,40),(67,48),(69,48),(71,45),(74,45),(76,50),(78,50),(79,43)]): nota('p',m,44.0+i*.56,1.0,.058+.002*i,(-1)**i*.25);(i%2==0) and nota('a',b,44.0+i*.56,1.1,.062)
# 10 la lista: escalones
frase('c',50.5,[(62,1),(66,1),(69,1)],.034,-.2);ac('p',53.12,(55,62,67,71),1.8,.060);bajo(50.4,[50,45,43],.065,2.6);frase('p',53.8,[(74,.5),(72,.5),(71,1),(69,1)],.055,.2)
# 11 balanza: juguetón, pizzicato que se inclina
for i,(m,s) in enumerate([(67,-.6),(74,.6),(69,-.6),(76,.6),(71,-.6),(79,.6),(72,-.6),(81,.6)]): nota('p',m,56.0+i*.45,.35,.055,s)
bajo(56.0,[48,50,43],.055,2.6);frase('p',59.7,[(74,.5),(71,.5),(67,1)],.055)
# 12 regreso a la rosca: vals completo y cadencia
vals(61.2,[(43,G),(40,Em),(48,C),(50,D),(43,G)],.045);frase('p',61.25,mot,.068,-.15);frase('p',64.9,sec,.066,.15)
frase('a',68.6,cad,.050,0);bajo(68.5,[48,50],.075,2.3)
for k,m in enumerate((31,43,50,55,59,62,67,71)): nota('a' if k<4 else 'p',m,71.3+.02*k,2.5,.055 if k<4 else .070,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(73.1,73.95,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
