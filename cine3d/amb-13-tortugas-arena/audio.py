# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=2956/48; N=int(SR*DUR); rng=np.random.default_rng(2901); t=np.arange(N)/SR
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
    i=max(0,int(t0*SR)); n=min(len(x),N-i)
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
aire=ruido(250,1800);agua=ruido(120,1100);chorro=ruido(350,4200);hondoR=ruido(50,260);grano=ruido(2200,8000)
ola=.45+.55*np.sin(2*np.pi*.17*t+.6)**2
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1);O=np.roll(chorro,c*431)*ola
    amb[:,c]+=.020*O*env(-1,9.1)*d+.045*O*env(8.9,10.2)*d+.030*np.roll(hondoR,c*500)*env(9.9,14.3)*d+.008*np.roll(aire,c*90)*env(14.0,27.7)*d+.022*O*env(24.8,27.7)*d
    amb[:,c]+=.040*np.roll(hondoR,c*600)*env(27.4,39.0)*d+.022*np.roll(agua,c*99)*env(27.4,39.0)*d+.040*O*env(38.9,42.6)*d+.012*O*env(42.3,52.9)*d+.050*O*env(52.8,61.3,1.5,.6)*d
def arena(te,g=.03,pan=0.,du=.16): # aleta que empuja granos
    m=int(du*SR);q=np.arange(m)/SR;x=rng.standard_normal(m);x=x-np.convolve(x,np.ones(7)/7,'same');pon(sfx,x*np.sin(np.pi*q/du)**1.5*(.6+.4*rng.random()),te,g,pan)
def burb(t0,t1,n,g):
    for i in range(n): gota(260+520*rng.random(),g,t0+(t1-t0)*rng.random(),rng.uniform(-.6,.6))
# ---- efectos en el cuadro
cruj(0,1.8,170,.016,1500,8000);soplo(0,.8,300,1500,.05,.35)
for i in range(9): arena(.05+i*.683,.050,(-1)**i*.35)
pon(sfx,ping(587.3,1.4),2.05,.024);pon(sfx,ping(440,1.5),4.8,.030);soplo(4.5,5.8,300,1500,.05,.6)
for i in range(5): arena(5.95+i*.37,.055,(-1)**i*.3,.24)
for i in range(58):
    te=7.62+i*.0245+.42
    if i%2==0: pon(sfx,golpe(250+60*rng.random(),.07,60,.5),te,.034,rng.uniform(-.2,.2))
for te in (9.0,9.6,10.1): arena(te,.055,0,.3)
soplo(9.7,10.6,1300,220,.05,.5)
for i in range(9): te=10.05+i*.604; pon(sfx,golpe(58,.20,18,.1),te,.12);pon(sfx,golpe(50,.18,20,.1),te+.16,.07)
for i in range(12): pon(sfx,ping(880-28*i,.5),12.05+.075*i,.016,(-1)**i*.4)
soplo(13.9,14.8,300,1300,.04,.6);pon(sfx,ping(220,1.8),16.35,.040);soplo(16.0,17.4,220,1500,.06,.7)
for i in range(20): pon(sfx,ping(523.3 if i<10 else 392,.35),19.6+.04*i,.017,-.6+(i%4)*.4)
soplo(21.3,22.4,1500,260,.05,.4)
for i in range(7): pon(sfx,ping(392-9*i,.4),21.75+.06*i,.020,rng.uniform(-.5,.5))
soplo(23.0,24.3,260,1600,.055,.7)
for i in range(14): pon(sfx,ping(466+16*i,.4),23.45+.045*i,.018,rng.uniform(-.5,.5))
for te in (25.0,26.5): soplo(te,te+1.4,300,1200,.035,.5)
pon(sfx,golpe(58,.8,6,.4),25.0,.13)
soplo(27.2,28.4,1500,180,.09,.4);burb(27.4,29.0,18,.030);burb(29,33.6,14,.014)
for i in range(6): soplo(28.2+i*.98,28.9+i*.98,200,500,.030,.5)
soplo(33.3,34.6,260,900,.05,.5)
for i in range(50): pon(sfx,ping(523.3*2**((0,2,4,7,9)[i%5]/12)*(1+(i//25)),.35),35.98+i*.026*1.35,.013,-.6+(i%10)/7.5)
pon(sfx,ping(1174.7,1.4),38.3,.032)
soplo(38.6,39.5,900,220,.05,.5)
for te in (39.0,40.85,42.4): arena(te,.075,-.2,.5);pon(sfx,golpe(62,.35,10,.6),te+.1,.10,-.2)
soplo(42.0,43.9,900,160,.06,.5)
for i in range(4): pon(sfx,ping(1480,.12),43.0+i*.8976,.018,.2)
for i in range(25): pon(sfx,ping(392+14*i,.4),45.75+i*.076,.017,-.5+(i%5)/4)
soplo(48.9,51.8,300,1100,.055,.75)
for i in range(16): pon(sfx,golpe(140,.06,40,1.4),49.0+i*.17,.024,-.5+i/16)
sfx+=(.022*chorro*env(51.75,53.0,.3,.4))[:,None];burb(51.9,53.0,30,.018)
cruj(52.7,54.4,130,.014,1500,8000)
for i in range(26): arena(53.3+i*.30,.040,(-1)**i*.45);arena(53.42+i*.30,.020,rng.uniform(-.7,.7))
for te in (56.3,59.6): soplo(te,te+2.6,300,1100,.060,.4)
for k,f0 in enumerate((146.8,293.7,440,587.3,740)): pon(sfx,ping(f0,3.0,.03),58.6+.03*k,.036,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),59.22,.05)
# ---- música: tema propio en re mayor / si menor (pregunta, respuesta, secuencia, cadencia), pasos de cría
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
mot=[(74,.5),(78,.5),(81,.75),(79,.25),(78,.5),(76,.5),(74,1)];resp=[(71,.5),(74,.5),(79,.75),(78,.25),(76,.5),(73,.5),(74,1)];sec=[(73,.5),(76,.5),(83,.75),(81,.25),(79,.5),(76,.5),(78,1)];cad=[(81,.5),(79,.5),(78,.5),(76,.5),(73,.5),(76,.5),(74,2)]
men=[(71,.5),(74,.5),(78,.75),(77,.25),(74,.5),(73,.5),(71,1)]
def bajo(t0,notas,v=.10,paso=2):
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v,(-.15 if i%2 else .15))

# 1 la cría: pasitos pulsados y el tema
x=frase('p',.1,mot,.074,-.15);x=frase('p',x+.3,resp,.070,.2)
for i in range(10): nota('p',(50,57,62,66,57)[i%5]+(0 if i<5 else 2),.1+i*.6,.4,.036,(-1)**i*.4)
bajo(0,[38,43,45,40,45],.055)
# 2 noche: frotado hondo; huevos en cristal
frase('a',6.1,[(66,1),(69,1),(71,1.5),(69,.5)],.046,.1);bajo(6.1,[35,40,42],.058)
for i,m in enumerate((86,83,81,78,76,74,78,81)): nota('c',m,7.9+i*.15,.4,.022,(-1)**i*.4)
frase('a',9.0,[(66,1),(62,1)],.044,-.2)
# 3 dentro del huevo: casi vacío, latido y dos voces
for m,te,p in ((74,10.2,1.6),(78,11.2,1.4),(76,12.1,1.2),(73,12.9,1.6)): nota('a',m,te,p,.030,.15)
bajo(10.1,[43,40,42],.050);frase('c',12.1,[(86,.5),(90,.5),(85,.5),(83,.5)],.020,-.3)
# 4 el calor: sube por semitonos
frase('a',14.2,[(62,1),(63,1),(64,1),(66,1),(67,1),(69,1.6)],.048,.0);bajo(14.2,[38,39,40,42],.058)
for k in range(12): nota('p',(74,73,76,75,78,77)[k%6],14.8+k*.3,.35,.032,(-1)**k*.4)
# 5 mitad y mitad: contrapunto de dos voces iguales; fresco baja, caliente sube
frase('p',18.4,mot,.062,-.45);frase('p',19.0,[(62,1),(66,1),(69,1),(62,1)],.052,.45);bajo(18.4,[38,43,45],.054)
frase('p',21.6,[(74,.5),(71,.5),(69,.5),(66,.5)],.062,-.3);frase('p',23.4,[(73,.5),(76,.5),(79,.5),(83,.5),(85,.5)],.066,.3);bajo(21.6,[35,45,45],.056)
# 6 pregunta: menor y suspendida
frase('p',25.0,men,.066,0);nota('a',54,25.1,2.4,.044);nota('a',61,26.4,1.3,.036);bajo(25.0,[35,42],.056)
# 7 arrecife: arpegio que flota y tema en cuerda
for k in range(20): nota('c' if k%3==0 else 'p',(62,69,74,78,81,78,74,69)[k%8]+(-1 if 8<=k<16 else 0),27.8+k*.3,.6,.028,(-1)**k*.5)
x=frase('a',28.4,mot,.046,.1);frase('a',x+.2,sec,.044,-.1);bajo(27.8,[43,42,40,45,38],.056)
# 8 cien tortugas: escalera que se amontona y una nota sola
frase('p',33.8,[(66,.5),(67,.5),(69,.5),(71,.5)],.056,-.2)
for k in range(16): nota('p',(62,66,69,74)[k%4]+k//4*2,35.9+k*.15,.3,.038,(-1)**k*.4)
nota('a',59,36.0,2.3,.046);nota('a',74,38.3,.9,.040);bajo(33.8,[43,45,35,35],.058)
# 9 Oaxaca: son lento en seis, con cuerda pulsada
for k in range(14): nota('p',((47,54,59,62,59,54),(43,50,55,59,55,50))[(k//6)%2][k%6],39.1+k*.24,.4,.044,(-1)**k*.3)
frase('a',39.2,[(74,1.5),(73,.5),(71,1),(66,1.6)],.048,.15);frase('p',42.6,resp,.056,.25);bajo(42.5,[43,38,42,35],.056);frase('a',45.6,[(66,1),(69,1),(71,1),(74,1)],.046,-.1)
# 10 sombra y agua: respira, regresa a mayor
x=frase('p',48.3,sec,.062,-.2);frase('a',x,[(74,1),(73,.5),(71,.5),(69,1.2)],.044,.2);bajo(48.3,[40,45,43,45],.056)
for i,m in enumerate((90,86,83,81,78,83,86)): nota('c',m,51.9+i*.14,.5,.020,(-1)**i*.5)
# 11 salen juntas: el tema completo, a dos voces, y cadencia
x=frase('p',53.0,mot,.078,.0);frase('p',53.3,[(66,1),(69,1),(71,1),(66,1)],.046,-.4);x=frase('p',55.4,cad,.080,.1);frase('a',55.4,[(69,1),(67,1),(64,1),(66,2)],.040,.3);bajo(53.0,[38,43,43,45],.062)
for k in range(17): nota('p',(50,57,62,57)[k%4],53.0+k*.3,.35,.034,(-1)**k*.45)
for k,m in enumerate((38,50,57,62,66,69,74)): nota('a' if k<4 else 'p',m,58.55+.02*k,2.3,.050 if k<4 else .068,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(60.6,61.5,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
