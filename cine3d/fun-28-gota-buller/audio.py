# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=70.5; N=int(SR*DUR); rng=np.random.default_rng(2005); t=np.arange(N)/SR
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
prado=ruido(250,1700);hondo=ruido(60,320);aire=ruido(300,2400);cuarto=ruido(80,500);bosque=ruido(400,3000)
for c in (0,1):
    d=1+.18*np.sin(2*np.pi*.09*t+c*2.1)
    amb[:,c]+=.022*np.roll(prado,c*777)*(env(-1,4.8)+env(61.1,80))*d+.030*np.roll(hondo,c*333)*(env(4.8,34.3)+env(37.6,39.5))*d+.012*aire*env(31.2,34.3)*d
    amb[:,c]+=.014*np.roll(cuarto,c*500)*(env(34.3,37.6)+env(40.8,43.2))*d+.018*np.roll(bosque,c*999)*(env(39.5,40.8)+env(57.7,61.1))*d+.026*np.roll(hondo,c*111)*env(43.2,57.7)*d+.010*aire*env(47,57.7)*d
def grillos(a,b,g):
    x=np.sin(2*np.pi*4300*t)*(np.sin(2*np.pi*22*t)>.2)*(np.sin(2*np.pi*.9*t)>.55);sfx[:]+=(fft_filtro(x,3000,6000)*env(a,b,.6,.5)*g)[:,None]
def pajaro(t0,g,pan,f=2600):
    for i,k in enumerate((1,1.18,.92)):
        n=int(.11*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*(f*k*q+1800*q*q))*np.sin(np.pi*q/.11)**2,t0+i*.15,g,pan)
def tic(t0,g=.05,pan=0,f=2400): pon(sfx,golpe(f*(.8+.5*rng.random()),.035,190,.5),t0,g,pan)
def chasquido(t0,g=.14): pon(sfx,golpe(330,.16,30,.9),t0,g);tic(t0,g*.9,0,3000);gota(900,g*.5,t0+.01)
# ---- efectos en el cuadro
notas=[523.3,659.3,784,987.8,1174.7,1318.5,1568]
pajaro(.5,.016,-.6);pajaro(3.0,.012,.6,3000);pajaro(62.3,.014,.5);pajaro(65.2,.010,-.5,2900)
for i in range(16): tic(.08+i*.28*(1-.012*i),.030+.02*(i>7),rng.uniform(-.6,.6))
for i in range(9): tic(2.42+i*.24,.055,(-1)**i*.45)
soplo(2.6,4.9,300,2200,.045,.85);soplo(4.6,5.6,1500,250,.040,.3)
for i in range(14): tic(5.4+4.0*rng.random(),.014,rng.uniform(-.7,.7),1500)
for i in range(4): pon(sfx,ping(notas[i+1],.8,.004),8.72+i*.16,.030,(-1)**i*.35)
pon(sfx,golpe(120,.4,11,.2),10.05,.12);soplo(9.7,10.9,900,260,.030,.4)
for i in range(7): pon(sfx,ping(notas[i]*2,.5,.003),12.75+.17*i,.016,(-1)**i*.3)
for i in range(30): gota(620+500*rng.random(),.030+.02*rng.random(),13.5+.23*i+2.0,rng.uniform(-.5,.5))
n=int(4.0*SR);q=np.arange(n)/SR;f=170+45*q+7*np.sin(2*np.pi*3*q);pon(sfx,np.sin(2*np.pi*np.cumsum(f)/SR)*np.sin(np.pi*q/4)**1.5,16.8,.028)
pon(sfx,golpe(120,.4,11,.2),21.02,.12)
gota(230,.22,24.55);gota(410,.13,24.66,.2);pon(sfx,golpe(95,.5,9,.1),24.56,.16)
for i in range(7): gota(300+70*i*rng.random(),.055*np.exp(-i*.25),24.85+.16*i,(-1)**i*.3)
pon(sfx,golpe(120,.4,11,.2),26.85,.12)
soplo(29.1,31.1,140,900,.055,.95);n=int(1.9*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*np.cumsum(110*2**(q*.9))/SR)*(q/1.9)**2*(1-ss(1.8,1.9,q)),29.2,.055)
chasquido(31.12,.24);soplo(31.12,33.4,2400,350,.085,.08)
# laboratorio y cámara rápida
for i in range(5): tic(34.5+i*.62,.022,.2,1700)
pon(sfx,ping(1318.5,.5,.004),34.8,.020,.3)
gota(280,.07,37.75);gota(380,.05,38.5,.3);cruj(39.5,40.8,40,.012,600,2600)
for i in range(5):
    for j in range(5): tic(40.78+.36*i+j*.026,.050,(-1)**i*.15,2000)
for i in range(6): pon(sfx,golpe(300+60*i,.12,34,.7),43.5+.42*i,.10,(-.5+.2*i));soplo(43.5+.42*i,43.9+.42*i,900+300*i,2600,.026,.15)
pon(sfx,golpe(62,1.1,4.2,.15),44.86,.30);pon(sfx,golpe(124,.5,9,.2),44.86,.10)
pon(sfx,golpe(120,.4,11,.2),47.12,.12)
chasquido(49.35,.15);soplo(49.35,50.0,2200,500,.050,.15);pon(sfx,ping(784,.9,.004),50.32,.026)
for i in range(22): tic(47.7+6.3*rng.random(),.020,rng.uniform(-.7,.7),2000)
chasquido(53.9,.10);soplo(54.5,57.6,1300,260,.050,.4)
for i in range(18): tic(54.6+2.8*rng.random(),.018,rng.uniform(-.7,.7),2000)
for i in range(30): pon(sfx,ping(notas[int(rng.random()*7)],.5,.004),58.2+2.7*(i/30),.007+.007*rng.random(),rng.uniform(-.8,.8))
soplo(57.4,58.6,400,1700,.035);soplo(60.9,62.2,1500,400,.030);grillos(57.8,60.9,.003)
for i in range(44): tic(61.4+5.3*(i/44),.018+.014*rng.random(),rng.uniform(-.8,.8))
for k,f in enumerate((130.8,261.6,392,523.3,659.3)): pon(sfx,ping(f,3.0,.03),67.0+.03*k,.042,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),67.72,.05)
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
# tema propio: salto de catapulta (sube de golpe una sexta y baja por grados). Sol mayor, 100 pulsos
mot=[(67,.5),(76,1),(74,.5),(72,.5),(71,.5),(69,1)];resp=[(66,.5),(74,1),(72,.5),(71,.5),(69,.5),(67,1)];sec=[(69,.5),(78,1),(76,.5),(74,.5),(72,.5),(71,1)];cad=[(71,.5),(79,1),(78,.5),(74,.5),(79,2)]
# 1 campo: el tema, juguetón
bajo(0,[43,48,50],.064,1.65);x=frase('p',.12,mot,.072,-.25);frase('c',x,[(74,.5),(71,.5),(74,1)],.030,.3)
# 2 basidios: arpegio que se teje
bajo(4.9,[40,45,47],.062,1.7);arp(5.0,[(59,64,67,71),(57,60,64,69),(54,59,62,69)],.044,ins='p',paso=.42)
# 3 la gota: notas de agua que se juntan; el tema en campanitas, a la mitad de velocidad
bajo(10.0,[43,47,48,45,43,42],.056,1.85);x=frase('c',10.2,[(79,1),(83,1),(81,1),(78,1.5)],.030,-.3);arp(13.4,[(62,67,71,74),(60,64,67,72)],.036,paso=.44)
x=frase('p',17.0,resp,.058,.2);frase('c',x,[(76,1),(78,1)],.028,-.2)
# 4 la fusión: suspenso, luego se suelta en un acorde
bajo(21.1,[45,38],.064,2.8);nota('a',66,21.3,1.5,.034,-.2);nota('a',69,22.8,1.6,.036,.2)
for k,m in enumerate((62,67,71,74,79,83)): nota('p' if k<4 else 'c',m,24.6+.045*k,1.8,.060 if k<4 else .034,(-1)**k*.35)
frase('p',25.6,[(74,.5),(71,.5)],.055)
# 5 el disparo: escalera que tensa y el salto
bajo(26.9,[40,42,43,45],.070,1.72);x=27.2
for m,p in ((64,1),(66,1),(67,1),(69,1),(71,.5),(72,.5),(74,.5),(76,.5),(78,.75)): nota('p',m,x,p*B,.066,rng.uniform(-.3,.3));x+=p*B
for k,m in enumerate((55,62,67,71,79)): nota('a' if k<2 else 'p',m,31.13+.02*k,1.5,.060,(-1)**k*.3)
nota('c',86,31.35,1.2,.034,.3);nota('p',69,32.75,.7,.050,-.2);nota('p',73,33.2,.9,.050,.2)
# 6 laboratorio: paso de reloj con bajo caminante
bajo(34.4,[45,47,48,50,45,47,43,38],.056,1.0);arp(34.5,[(57,64,69,72),(59,62,67,74),(60,64,67,76)],.036,ins='p',paso=.5)
frase('c',37.7,[(76,.5),(79,.5),(78,.5),(74,.5)],.028,-.3);frase('p',39.6,[(71,.5),(74,.5),(72,.5),(69,.5)],.052,.3);arp(41.0,[(62,66,69,74),(62,66,72,78)],.040,ins='c',paso=.28)
# 7 la fuerza: tema en arcos
bajo(43.3,[40,48,50],.080,2.1);x=frase('a',43.4,mot,.046,-.1);frase('p',x,[(74,.5),(79,1)],.066,.1)
# 8 la caída: el tema se da la vuelta y baja
bajo(47.1,[43,40,45,38],.060,3.0);x=frase('p',47.3,[(71,.5),(74,1),(72,.5),(69,1)],.056,-.2);frase('p',49.4,[(67,.5),(76,1),(74,.5),(72,.5),(71,.5)],.060,.2);frase('c',52.2,[(78,.5),(76,.5),(74,.5),(76,1)],.028,.3)
for k,m in enumerate((83,81,79,76,74,71,69,67,64,62)): nota('c' if k<3 else 'p',m,54.55+k*.29,.6,.030 if k<3 else .052,(-1)**k*.35)
# 9 el bosque: todas las voces
bajo(57.7,[48,50],.074,2.8);x=frase('p',57.8,sec,.066,-.3);frase('c',58.1,[(76,1),(78,.5),(79,.5),(81,1)],.026,.3);frase('p',x,[(74,.5),(78,.5)],.060,.2)
# 10 regreso y cadencia
bajo(61.1,[43,48,45,50],.076,2.4);x=frase('p',61.2,mot,.080,-.15);frase('p',x,cad[:4],.078,.15);frase('c',62.4,[(83,1),(81,1),(79,1),(78,1.5)],.022,.3)
for k,m in enumerate((31,43,55,62,67,71,79)): nota('a' if k<4 else 'p',m,66.95+.02*k,2.7,.058 if k<4 else .075,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(69.6,70.4,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
