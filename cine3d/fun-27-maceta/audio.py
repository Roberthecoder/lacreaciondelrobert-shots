# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=67.25; N=int(SR*DUR); rng=np.random.default_rng(2005); t=np.arange(N)/SR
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
cuarto=ruido(80,500);aire=ruido(250,1800);hondo=ruido(60,320);hiss=ruido(2500,9000);ciudad=ruido(150,1500)
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.012*cuarto*(env(-1,11.9)+env(23.9,27.4)+env(28.5,33.3)+env(35.8,38.3)+env(46.7,52.4)+env(58,80))*d
    amb[:,c]+=.022*np.roll(aire,c*777)*env(11.8,13.8)*d+.030*np.roll(hondo,c*333)*(env(13.8,23.9)+env(52.4,57.9))*d+.014*aire*env(27.3,28.6)*d
    amb[:,c]+=.045*np.roll(hondo,c*999)*env(33.3,35.9)*(.6+.4*np.sin(2*np.pi*1.1*t))+.020*np.roll(ciudad,c*555)*env(38.2,41.0)*d+.012*cuarto*env(41,46.8)*d
# ---- efectos en el cuadro
notas=[523.3,659.3,784,987.8,1174.7,1318.5,1568]
def brote(t0,f,g=.07,pan=0): # hongo que sale: burbuja suave
    gota(f,g,t0,pan);cruj(t0,t0+.12,6,g*.25,600,2600,pan)
for i in range(6): brote(.04+i*.17,250+55*i,.075,(-1)**i*.35)
cruj(0,1.5,60,.020,600,3000);soplo(1.4,3.0,300,1500,.040);soplo(3.2,4.6,1400,350,.035);cruj(3.9,5.8,130,.034,900,5200,-.35)
soplo(5.4,6.2,400,1800,.040);pon(sfx,ping(784,1.1,.01),6.15,.030);pon(sfx,ping(987.8,1.1,.01),6.35,.024,.2)
# costal: tierra que cae
g0=fft_filtro(rng.standard_normal(N),500,5500);g0/=np.sqrt(np.mean(g0**2));gg=np.convolve(rng.random(N)>.9985,np.exp(-np.arange(900)/180),'same');sfx+=(g0*(.35+.8*np.clip(gg,0,2))*env(9.75,11.9,.25,.4)*.052)[:,None]
cruj(9.8,11.9,190,.040,300,2400);pon(sfx,golpe(110,.28,14,.6),11.42,.16)
soplo(11.7,13.9,500,1300,.040,.5)
for i in range(5): pon(sfx,ping(notas[(i*2)%7]*1.5,1.0,.03),12.0+i*.36,.012,(-1)**i*.5)
soplo(13.6,15.2,700,160,.060,.4);cruj(14.2,18.6,210,.013,1800,7000);cruj(17.0,18.9,120,.030,700,3600)
for i in range(14): pon(sfx,ping(notas[int(rng.random()*7)],.5,.01),14.6+4*(i/14),.008,rng.uniform(-.7,.7))
for i in range(12):
    te=19.0+i*.115+.46; gota(420+500*rng.random(),.075,te,rng.uniform(-.5,.5))
soplo(19.0,21.0,200,700,.026)
for i,d in enumerate((0,.1,.2,.3,.35,.45,.5,.6,.65)): brote(20.55+d*1.2,300+40*i,.060,(-1)**i*.4)
cruj(20.8,23.8,90,.014,500,2400);soplo(21.4,23.8,250,1100,.030,.8)
brote(24.0,260,.06);cruj(24.0,25.4,40,.014,500,2000);soplo(25.45,26.6,350,1500,.050,.6);pon(sfx,golpe(180,.22,18,.3),26.45,.07);soplo(26.45,27.4,600,2600,.040,.5)
for i in range(46): pon(sfx,ping(notas[int(rng.random()*7)]*2,.35,.004),26.85+1.7*(i/46),.0045+.005*rng.random(),rng.uniform(-.8,.8))
soplo(27.2,28.0,1600,400,.035)
# perrito: pasos, olfateo
for i in range(4): pon(sfx,golpe(150,.10,34,.7),28.65+i*.24,.075,-.5+.1*i)
for i in range(9):
    te=29.75+i*.21+(.25 if i>4 else 0);n=int(.10*SR);q=np.arange(n)/SR;x=fft_filtro(rng.standard_normal(n),900,3600);x/=np.sqrt(np.mean(x**2));pon(sfx,x*np.sin(np.pi*q/.10)**2,te,.036,-.25)
pon(sfx,ping(196,1.4,.01),31.95,.055);pon(sfx,ping(207.7,1.4,.01),31.98,.035)
# estómago
for i in range(4):
    te=33.2+.26*i;gota(300-30*i,.05,te);gota(170+20*i,.13,te+.93)
for i,(f,te) in enumerate(((74,34.45),(66,34.95),(82,35.3))):
    n=int(.55*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*np.cumsum(f*(1+.35*np.sin(2*np.pi*7*q)))/SR)*np.sin(np.pi*q/.55)**2*(1+.4*np.sin(2*np.pi*23*q)),te,.15,(-1)**i*.2)
for i in range(9): gota(150+160*rng.random(),.045,34.3+1.4*rng.random(),rng.uniform(-.3,.3))
# lo quita
soplo(36.2,37.1,300,900,.030);pon(sfx,golpe(230,.14,34,.7),37.18,.12,.1);cruj(37.18,37.5,34,.05,500,2600,.1);soplo(37.25,38.1,500,1700,.040)
# Múnich: campanas (parciales de campana, no un tono fijo)
for te,f in ((38.55,220),(39.45,196),(40.3,220)): pon(sfx,ping(f,2.6,.004,((.5,.5),(1,1),(1.2,.7),(1.5,.45),(2,.6),(2.67,.22),(4,.12))),te,.060,rng.uniform(-.3,.3))
# matraz
pon(sfx,ping(2093,.7,.001,((1,1),(2.6,.5),(4.3,.25))),41.02,.030)
for i in range(30): gota(500+700*rng.random(),.022,41.15+1.9*rng.random(),rng.uniform(-.4,.4))
soplo(42.8,43.6,400,1800,.040)
for i in range(7): pon(sfx,ping(notas[i],1.0,.004),43.05+i*.075,.020,-.4);pon(sfx,ping(notas[i]*1.122,1.0,.004),43.6+i*.075,.018,.4)
pon(sfx,ping(1318.5,1.4,.01),45.5,.022)
# huella
soplo(46.5,47.5,900,350,.030);pon(sfx,golpe(160,.14,30,.6),47.72,.09);cruj(47.7,47.9,10,.02,2000,6000)
grillo=np.sin(2*np.pi*4300*t)*(np.sin(2*np.pi*22*t)>.2)*(np.sin(2*np.pi*1.15*t)>.35);sfx+=(fft_filtro(grillo,3000,6000)*env(48.35,49.9,.6,.5)*.0055)[:,None]
for i in range(26): pon(sfx,ping(notas[int(rng.random()*7)]*2,.4,.004),48.8+1.4*(i/26),.004+.004*rng.random(),rng.uniform(-.7,.7))
soplo(50.3,51.3,500,2200,.036)
for i in range(6): pon(sfx,ping(notas[i],1.6,.01),50.75+i*.08,.022,(-1)**i*.35)
# arrancarlo
soplo(52.2,53.0,300,900,.028);pon(sfx,golpe(210,.16,30,.7),53.12,.13);cruj(53.12,53.5,44,.05,400,2400);soplo(53.2,54.2,1500,300,.035,.3)
cruj(54.2,55.6,70,.013,1800,7000);soplo(53.6,54.9,700,180,.045,.5)
for te in (55.80,56.24,56.68):
    n=int(.30*SR);q=np.arange(n)/SR;x=fft_filtro(rng.standard_normal(n),2200,9500);x/=np.sqrt(np.mean(x**2));pon(sfx,x*np.exp(-q*11)*np.minimum(1,q/.012),te,.075,.3);pon(sfx,golpe(420,.06,60,.8),te-.02,.05,.4)
for i in range(6): brote(56.62+.09*i,330+60*i,.075,(-1)**i*.35)
soplo(57.8,58.6,500,1700,.036);soplo(59.0,60.9,350,1300,.030);cruj(59.6,63.0,130,.022,900,4200,-.3)
for k,f in enumerate((130.8,261.6,392,523.3,659.3)): pon(sfx,ping(f,3.0,.03),64.05+.03*k,.042,(-1)**k*.2)
clic=golpe(1200,.05,150,.6);pon(sfx,clic,64.72,.05)
# ---- música: tema propio en do mayor (motivo, respuesta, secuencia, cadencia), 100 pulsos por minuto, cada parte con su textura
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
mot=[(64,.5),(67,.5),(72,1),(71,.5),(67,.5),(69,1)];resp=[(69,.5),(72,.5),(76,1),(74,.5),(72,.5),(71,1)];sec=[(65,.5),(69,.5),(74,1),(72,.5),(69,.5),(71,1)];cad=[(67,.5),(71,.5),(74,.5),(71,.5),(72,2)]
def bajo(t0,notas,v=.10,paso=2):
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v*.68,(-.15 if i%2 else .15))
def arp(t0,acs,v,pats=((0,2,1,3),(3,1,2,0),(0,1,3,2)),ins='c',paso=B):
    for k in range(len(acs)*4):
        ac=acs[k//4];n=ac[pats[(k//4)%len(pats)][k%4]];nota(ins,n,t0+k*paso,paso*1.5,v,(-1)**k*.42)
        if k%8==6: nota(ins,n+12,t0+(k+.5)*paso,.5,v*.55,.2)
# 1 la maceta: tema en cuerda pulsada, curioso
bajo(0,[48,45,41,43],.062,2.4);x=frase('p',.15,mot,.070,-.25);x=frase('p',x,resp,.070,.25);frase('p',x,[(65,.5),(69,.5),(67,1)],.062)
# 2 su nombre: el tema con campanitas arriba
bajo(5.8,[48,52,53,43],.060,1.8);x=frase('c',5.95,[(72,.5),(76,.5),(79,1),(77,.5),(76,.5),(74,1)],.036,-.2);frase('p',x-.05,[(67,.5),(71,.5),(74,1)],.060,.25)
# 3 costal y espora: notas sueltas que caen y luego flotan
for k,m in enumerate((79,76,72,69,67,64)): nota('p',m,10.0+k*.3,.6,.055,(-1)**k*.35)
arp(12.0,[(65,69,72,76)],.034,paso=.45)
# 4 bajo la tierra: arcos graves-medios y arpegio que se teje
bajo(13.8,[45,41,48,43],.070,2.2);arp(14.2,[(57,64,69,72),(53,60,65,69),(55,62,67,71)],.045,ins='p',paso=.38)
# 5 calor: sube por grados hasta el hongo
bajo(19.0,[41,43,45,47],.062,2);x=19.1
for m,p in ((65,1),(67,1),(69,1),(71,.5),(72,.5),(74,1),(76,1),(79,2)): nota('p' if m<74 else 'c',m,x,p*B,.066 if m<74 else .040,rng.uniform(-.3,.3));x+=p*B
# 6 se abre: el tema completo con arcos
bajo(23.9,[48,53,45,43],.068,2);x=frase('p',24.0,mot,.074,-.2);frase('a',x,[(76,1),(79,1.5)],.045,.2)
# 7 la pregunta y el cuidado: mismo tema en menor
nota('p',68,28.6,1.6,.055);nota('p',63,29.2,1.6,.050,.3);bajo(29.6,[45,44,41],.062,2.2);frase('p',30.2,[(64,.5),(67,.5),(69,1),(68,.5),(65,.5),(64,1)],.055,-.2)
bajo(33.3,[38,37],.075,2.1);nota('a',68,33.6,1.0,.034,-.2);nota('a',69,34.6,1.1,.034,.2)
frase('p',36.0,[(67,.5),(69,.5),(72,.5),(74,.5),(72,1.2)],.060,.1);bajo(36.0,[43,48],.060)
# 8 Múnich: vals corto de arcos y campanas
for k,(b0,a1,a2) in enumerate(((48,64,67),(43,62,67),(45,64,69),(41,65,69))): nota('a',b0,38.4+k*1.2,1.1,.062);nota('p',a1,38.8+k*1.2,.4,.042,-.3);nota('p',a2,39.2+k*1.2,.4,.042,.3)
frase('c',38.5,[(76,1),(74,.5),(72,.5),(71,1),(74,1),(72,1),(69,1.5)],.032,.15)
# 9 pigmentos: dos voces casi iguales
frase('c',43.3,[(72,.5),(76,.5),(79,1),(83,1)],.032,-.45);frase('c',44.5,[(74,.5),(77,.5),(81,1),(84,1.3)],.032,.45);bajo(43.2,[41,45,43],.055)
# 10 truco: nana en la noche, luego amanece
frase('p',46.8,[(67,.5),(72,.5),(71,.5),(67,.5)],.060,-.1);x=frase('c',48.2,[(76,1),(72,1),(74,1),(69,1)],.026,.2);bajo(46.8,[48,45,41,43],.054,2.3);frase('p',50.7,resp[:3]+[(79,1)],.066,.1)
# 11 no se elimina: bajo terco y respuesta
bajo(52.4,[45,45,41,43,47],.068,1.8);arp(54.2,[(57,60,64,69),(53,57,60,65)],.042,ins='p',paso=.42);nota('p',62,57.0,.5,.05);nota('p',65,57.3,.5,.05);nota('p',67,57.6,.6,.05)
# 12 regreso y cadencia
bajo(58.0,[48,45,41,43,48],.078);x=frase('p',58.0,mot,.082,-.15);x=frase('p',x,sec,.080,.15);frase('p',x,cad[:4],.078);frase('c',60.5,[(76,1),(77,1),(79,1),(74,1)],.022,.3)
for k,m in enumerate((36,48,55,64,67,72,76)): nota('a' if k<4 else 'p',m,64.0+.02*k,2.5,.058 if k<4 else .075,(-1)**k*.3)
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
