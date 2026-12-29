# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=63.5; N=int(SR*DUR); rng=np.random.default_rng(2014); t=np.arange(N)/SR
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
def clip(f0=2600,g=.05,t0=0,pan=0): # tecla: golpecito seco con cuerpo de plástico
    n=int(.05*SR);q=np.arange(n)/SR;x=rng.standard_normal(n)*np.exp(-q*420)+.8*np.sin(2*np.pi*f0*.18*q)*np.exp(-q*120)+.35*np.sin(2*np.pi*f0*q)*np.exp(-q*300);pon(sfx,x,t0,g,pan)
sala=ruido(90,420);vent=ruido(300,1400);calle=ruido(150,1500);pap=ruido(1200,5000);sub=ruido(60,260)
for c in (0,1):
    d=1+.14*np.sin(2*np.pi*.08*t+c*2.1)
    amb[:,c]+=.012*np.roll(sala,c*555)*(env(-1,4.8)+env(26.2,32.2)+env(55.5,80))*d+.007*np.roll(vent,c*777)*(env(-1,4.8)+env(26.2,32.2)+env(55.5,80))
    amb[:,c]+=.012*np.roll(sub,c*333)*env(4.8,14.2)+.016*np.roll(sala,c*999)*env(14.2,19.4)*d+.020*np.roll(sub,c*444)*env(19.4,26.2)*(1+.3*np.sin(2*np.pi*.5*t))
    amb[:,c]+=.012*np.roll(vent,c*222)*env(32.2,40.2)+.034*np.roll(calle,c*888)*env(40.2,43.4,.4,.5)*d+.012*np.roll(sub,c*111)*env(43.4,55.5)
# ---- efectos en el cuadro
def botsfx(t0,per,n,g=1.,pan=.45):
    for i in range(n):
        for k in range(5): clip(3400,.022*g,t0+i*per+.02+k*.036,pan)
        a=t0+(i+.5)*per;pon(sfx,ping(1174.7,.35),a,.020*g,pan);pon(sfx,ping(1568,.35),a+.05,.016*g,pan);pon(sfx,golpe(260,.10,40,.5),t0+(i+1)*per+.33,.055*g,pan)
botsfx(.14,.44,10)
for x in (.42,1.45,2.55,3.62): clip(2300,.10,x,-.4)
pon(sfx,ping(880,.6),3.98,.045,-.4);pon(sfx,golpe(220,.14,30,.5),4.55,.09,-.4)
soplo(4.5,5.4,300,1500,.04)
for n in range(0,50,2): clip(1500+n*14,.026,5.97+n*.0155,-.4+.8*(n%10)/9)
for n in range(50,85,2): clip(2000+n*10,.024,6.97+(n-50)*.022,-.4+.8*(n%10)/9)
for n in range(85,100): pon(sfx,golpe(150-n*.4,.10,35,.4),8.02+(n-85)*.02,.022)
soplo(8.4,10.4,250,1800,.055,.5)
for k in range(0,100,2): pon(sfx,golpe(300+200*azar(k,9),.07,55,.7),9.1+azar(k+100,5)*1.1+(k//10)*.06,.030,rng.uniform(-.6,.6))
for n in range(0,96,2): clip(2100+n*16,.026,11.87+n*.015,-.4+.8*(n%10)/9)
pon(sfx,ping(1174.7,1.2),13.35,.05);pon(sfx,ping(880,1.2),13.42,.04)
soplo(14.5,18.6,180,1600,.075,.7)
for i in range(110):
    u=i/110;clip(2200+1500*rng.random(),.010+.008*rng.random(),14.6+4.2*u**.7,rng.uniform(-.9,.9))
ZR=(6.6,5.0,3.4,1.8,.2)
for i,zr in enumerate(ZR):
    x=19+5.4*(9.6-zr)/11.6;pon(sfx,golpe(90+18*i,.5,9,.2),x,.11);[pon(sfx,ping(587.3*2**([0,2,5,7,9][i]/12)*m,.8,.01),x+.05*k,.020,(-1)**k*.5) for k,m in enumerate((1,1.5,2,3))];soplo(x-.35,x+.25,500,2600,.028,.6)
for k,f in enumerate((587.3,740,880,1174.7)): pon(sfx,ping(f,1.8,.01),24.05+.06*k,.035,(-1)**k*.3)
soplo(25.8,26.5,1800,300,.04,.3)
for x in (26.3,26.72,27.12,27.5,27.85,28.15): soplo(x-.02,x+.33,1600,500,.018,.7);pon(sfx,golpe(230,.16,28,.5),x+.34,.10,-.2);pon(sfx,golpe(95,.2,18,.2),x+.34,.06,-.2)
botsfx(26.0,.44,5,.45,.7)
for x in (28.95,29.25,29.55,29.9,30.2,30.5,30.8): clip(2300,.085,x,rng.uniform(-.25,.15))
pon(sfx,ping(880,.8),30.98,.040);pon(sfx,ping(1174.7,.8),31.05,.034);soplo(31.1,32.3,400,2400,.05,.8)
q=np.arange(int(2.2*SR))/SR;pon(sfx,(np.sin(2*np.pi*np.cumsum(210+60*q)/SR)*.5+.25*np.sin(2*np.pi*np.cumsum(420+120*q)/SR))*np.sin(np.pi*q/2.2)**.6,32.3,.020,.1);soplo(32.3,34.5,900,2600,.026,.5)
for i in range(16): pon(sfx,ping(1174.7*2**([0,2,4,7,9][i%5]/12),.25),32.75+i*.10,.010,rng.uniform(-.5,.5))
pon(sfx,golpe(120,.4,10,.3),33.45,.09);pon(sfx,ping(311.1,.8),33.45,.030);cruj(34.6,35.9,40,.022,1500,6000);soplo(34.6,36.0,300,1400,.04,.7)
for i in range(13):
    x=35.6+i*.36;soplo(max(35.9,x+.3),max(35.9,x+.3)+.7,700,2400,.022,.4);pon(sfx,golpe(180+30*(i%3),.15,26,.6),x+2.0,.05,.6 if i%2 else -.6)
for i in range(40): pon(sfx,ping([587.3,740,880,1108.7,1174.7][i%5]*(1+i%2),.4),37.7+2.2*(i/40)**.8,.008,rng.uniform(-.8,.8))
soplo(40.2,42.3,140,480,.085,.55);cruj(40.4,42.0,16,.012,300,900)
pon(sfx,golpe(1100,.05,120,.8),41.49,.14);pon(sfx,golpe(700,.06,110,.8),41.56,.10);pon(sfx,ping(1174.7,.5),41.95,.03);soplo(42.1,43.3,300,1700,.04,.8);cruj(42.15,42.6,30,.03,400,2500)
q=np.arange(int(.5*SR))/SR;pon(sfx,np.sin(2*np.pi*np.cumsum(300+120*np.sin(2*np.pi*5*q))/SR)*np.sin(np.pi*q/.5)**2,42.65,.03)
for i in range(46): pon(sfx,golpe(420+160*rng.random(),.05,70,.3),43.5+4.5*i/46,.020,-.2+.5*np.sin(i*.4))
pon(sfx,golpe(700,.07,90,.7),48.34,.16);pon(sfx,golpe(110,.35,12,.2),48.36,.13);pon(sfx,ping(880,1.),48.5,.045);pon(sfx,ping(1174.7,1.),48.58,.04);soplo(48.4,49.8,900,250,.045,.15)
for i in range(18): pon(sfx,golpe(420+160*rng.random(),.05,70,.3),48.9+1.5*i/18,.018,.2)
soplo(50.4,51.7,700,160,.05,.4);pon(sfx,golpe(75,.6,8,.2),51.6,.11);soplo(51.3,52.2,200,900,.035,.7)
for x,bt,vv in ((51.95,0,.88),(52.25,1,.08),(52.62,0,.72),(52.72,1,.15),(53.15,1,.02),(53.55,0,.80),(54.25,0,.98)):
    clip(2600 if bt else 2000,.07,x,(vv-.5));pon(sfx,golpe(500,.08,60,.3),x+.55,.05,vv-.5);pon(sfx,ping(293.7 if bt else 880*2**((vv-.7)*7/12),.7),x+1.02,.036,vv-.5)
soplo(55.1,55.9,400,1600,.04);botsfx(55.45,.40,7,.8,.25)
for i in range(16): pon(sfx,golpe(900,.02,200,.5),56.9+1.6*i/16,.008,-.3)
pon(sfx,golpe(750,.07,90,.7),58.74,.14,-.2)
for k,f in enumerate((587.3,740,880,1174.7)): pon(sfx,ping(f,1.6,.01),58.82+.06*k,.036,-.2)
for k,f in enumerate((146.8,293.7,440,587.3,740)): pon(sfx,ping(f,3.0,.03),60.1+.03*k,.045,(-1)**k*.2)
pon(sfx,golpe(1200,.05,150,.6),60.84,.05)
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
mot=[(62,.5),(69,.5),(66,1),(67,.5),(71,.5),(69,1)];resp=[(74,.5),(73,.5),(69,1),(71,.5),(67,.5),(64,1)];sec=[(64,.5),(71,.5),(67,1),(69,.5),(73,.5),(71,1)];cad=[(69,.5),(67,.5),(64,.5),(61,.5),(62,2)]
# 1 duelo: la persona, dos notas largas; el bot, dieciseisavos arriba
frase('p',0,[(62,1),(69,1),(66,1),(67,1),(71,1),(69,1),(74,1.5)],.085,-.4)
for i in range(30): nota('c',[74,78,81,83,81,78,76,73][i%8]+(2 if 8<=i<16 else 0),.3+i*B/4,.2,.018,.5)
bajo(0,[38,43,45,38],.075)
# 2 charolas: el tema completo, con contestación
x=frase('p',4.95,mot,.075,-.25);x=frase('p',x,resp,.075,.25);bajo(4.95,[38,35,40,45,43,38,45,38],.065)
x=frase('c',9.8,sec,.045,.3);x=frase('c',x,[(74,.5),(76,.5),(78,1),(81,1.5)],.045,-.2)
# 3 la gente: cuerda frotada que se abre
x=14.4
for m,p in [(62,1),(66,1),(69,1),(74,2),(73,1),(71,1.6)]: nota('a',m,x,p*B*1.02,.060,.1);x+=p*B
bajo(14.4,[38,43,40,45],.070,2.1)
# 4 dentro de la máquina: arpegio que se endereza (empieza torcido, termina en re mayor)
pr=[(50,56,63,66),(52,57,62,67),(47,54,62,66),(45,55,61,67),(50,57,62,66)]
for k in range(44):
    ac=pr[min(4,k//9)];pat=(0,2,1,3,2) if (k//9)%2==0 else (3,1,2,0,1);nota('c',ac[pat[k%5]%4]+12,19.4+k*B/4,.4,.026,(-1)**k*.45)
bajo(19.4,[38,40,35,33,38],.075,2.2);frase('p',24.1,[(66,.5),(69,.5),(74,1),(78,1)],.06)
# 5 la pregunta queda en el aire
frase('p',26.3,[(69,.5),(70,.5),(73,1),(70,1.4)],.075,-.2);bajo(26.3,[45,46],.06)
# 6 libros: vals de cajita, más viejo
for i,(a,b1,c1) in enumerate([(50,62,66),(47,62,66),(43,59,62),(45,61,64),(50,62,66),(52,59,64)]):
    x=28.7+i*3*.42;nota('p',a,x,.9,.070);nota('p',b1,x+.42,.4,.036,.3);nota('p',c1,x+.84,.4,.036,-.3)
x=28.7
for m,p in [(74,2),(78,1),(76,2),(73,1),(71,1.5),(73,.5),(74,1),(69,3),(66,1),(69,1),(74,1),(76,3)]: nota('c',m,x,p*.42,.036,.15);x+=p*.42
x=36.3
for m,p in [(66,1),(69,1),(74,1.5),(73,.5),(71,1),(78,2)]: nota('a',m,x,p*B*1.02,.066,-.1);x+=p*B
bajo(36.3,[43,45,47],.080,2.1)
# 7 calle: caminata
x=frase('p',40.3,[(69,.5),(71,.5),(74,.5),(71,.5),(76,1),(74,.5),(71,.5),(69,1)],.075,.2);bajo(40.3,[38,43,45],.070,1.6)
# 8 la casilla: el motivo por pedazos, luego la medición sube
frase('c',43.7,mot,.040,-.3);frase('p',46.2,[(74,.5),(73,.5),(69,1)],.06,.2);frase('c',48.6,[(74,.5),(78,.5),(81,1.5)],.040);bajo(43.7,[38,35,43,45,38],.060,2.2)
x=frase('p',50.5,sec,.066,-.3);frase('p',x,[(69,.5),(71,.5),(73,.5),(74,.5),(76,.5),(78,1)],.066,.3);bajo(50.5,[40,43,45,45],.065)
# 9 regreso y cadencia
x=frase('p',55.5,mot,.080,.2);x=frase('p',x-.0,cad[:4],.080,-.2);bajo(55.5,[38,43,45,45],.080)
for i in range(12): nota('c',[74,78,81,83][i%4],55.5+i*B/4,.2,.014,.5)
for k,m in enumerate((38,50,57,62,66,69,74)): nota('a' if k<4 else 'p',m,60.1+.02*k,2.6,.060 if k<4 else .075,(-1)**k*.3)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(62.7,63.45,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
