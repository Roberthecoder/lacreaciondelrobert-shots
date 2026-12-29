# Voz aprobada (sin regenerar, solo atempo 1.08 como el máster) + efectos y cama sintetizados aquí (originales). Sin muestras externas.
import numpy as np, subprocess, sys
SR=48000; DUR=3296/48; N=int(SR*DUR); rng=np.random.default_rng(1922); t=np.arange(N)/SR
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
prado=ruido(250,1700);cuarto=ruido(80,500);hondo=ruido(70,320);bosque=ruido(400,3000);plaza=fft_filtro(rng.standard_normal(N),300,1400)*(1+.5*np.sin(2*np.pi*3.1*t)*np.sin(2*np.pi*.7*t));plaza/=np.sqrt(np.mean(plaza**2))
for c in (0,1):
    d=1+.18*np.sin(2*np.pi*.09*t+c*2.1)
    amb[:,c]+=.014*np.roll(prado,c*777)*(env(-1,4.7)+env(41.6,46.2)+env(64.2,80))*d+.014*np.roll(plaza,c*901)*env(4.7,7.2)
    amb[:,c]+=.012*np.roll(cuarto,c*500)*(env(7.2,20.5)+env(23.6,35.1)+env(55.1,64.2))*d+.020*np.roll(hondo,c*333)*(env(20.5,23.6)+env(49.8,55.1))*d+.010*np.roll(bosque,c*999)*env(35.1,41.6)*d+.012*np.roll(plaza,c*400)*env(46.2,49.8)
def pajaro(t0,g,pan,f=2600):
    for i,k in enumerate((1,1.18,.92)):
        n=int(.11*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*(f*k*q+1800*q*q))*np.sin(np.pi*q/.11)**2,t0+i*.15,g,pan)
def grillos(a,b,g):
    x=np.sin(2*np.pi*4300*t)*(np.sin(2*np.pi*22*t)>.2)*(np.sin(2*np.pi*.9*t)>.55);sfx[:]+=(fft_filtro(x,3000,6000)*env(a,b,.4,.4)*g)[:,None]
def tic(t0,g=.05,pan=0,f=2400): pon(sfx,golpe(f*(.8+.5*rng.random()),.035,190,.5),t0,g,pan)
def papel(t0,g=.05,pan=0): cruj(t0,t0+.16,14,g,1500,6000,pan)
def vidrio(t0,g=.05,pan=0): pon(sfx,ping(1760,.7,.001,((1,1),(2.32,.5),(4.25,.25),(6.6,.1))),t0,g,pan)
def lluvia(a,b,n,g,f=2000):
    for i in range(n): tic(a+(b-a)*rng.random(),g*(.5+rng.random()*.7),rng.uniform(-.8,.8),f)
# ---- efectos en el cuadro
pajaro(.7,.014,-.6);pajaro(3.2,.012,.5,3000);lluvia(.05,4.6,60,.016);soplo(4.3,5.2,1500,350,.030,.3)
for i in range(46): tu=4.75+2.2*(i/46)**.8;pon(sfx,golpe(260+240*rng.random(),.07,60,.4),tu,.020+.02*(i<8),rng.uniform(-.8,.8))
soplo(8.5,9.5,900,300,.030,.7);pon(sfx,golpe(150,.16,30,.8),9.58,.16);papel(9.58,.035)
soplo(12.8,13.6,600,1500,.020,.8);vidrio(13.66,.050,-.1);pon(sfx,golpe(210,.10,45,.6),13.66,.09)
grillos(14.1,15.1,.004)
for i in range(8): tic(13.95+.17*i,.045,(-1)**i*.3,2700)
vidrio(15.16,.026,.1);soplo(15.15,15.8,700,2200,.024,.4);soplo(15.5,16.8,500,1300,.026,.5);pon(sfx,golpe(170,.14,34,.7),16.92,.08,.5)
for i,m in enumerate((1046.5,1318.5,1568)): pon(sfx,ping(m,1.0,.004),16.55+.12*i,.020,(-1)**i*.3)
soplo(19.9,22.0,280,1300,.034,.7);lluvia(20.5,22.4,40,.014,1300);tic(21.55,.04);tic(21.98,.05)
for i in range(3): papel(23.62+.16*i,.030,(-1)**i*.4)
pon(sfx,golpe(140,.16,26,.5),25.75,.07,-.4);pon(sfx,golpe(120,.2,20,.4),25.95,.08,.4);pon(sfx,golpe(82,.7,6,.1),26.38,.11,.2)
lluvia(27.9,31.3,46,.012,3000)
for i in range(7): tic(29.8+.75*i,.018,.6,1500)
pon(sfx,golpe(95,.3,16,.5),32.55,.08,.3);papel(33.2,.02,.3)
lluvia(35.1,41.6,150,.013,1500);pajaro(35.7,.010,.6)
for i in range(6): pon(sfx,golpe(300+30*i,.09,45,.4),38.45+.5*i,.045,(-1)**i*.35);soplo(38.4+.5*i,38.88+.5*i,500,1100,.012,.5)
pon(sfx,golpe(70,.5,8,.2),41.75,.12);tic(42.9,.04,-.6);tic(43.45,.045,.6)
cruj(43.8,45.4,70,.026,500,2600);soplo(44.2,46.3,260,900,.040,.25)
lluvia(46.1,49.8,90,.017,1700);gota(520,.07,46.75,-.1);gota(640,.05,47.35,.1);gota(480,.05,47.8,-.2);pon(sfx,ping(1318.5,1.0,.005),48.85,.024,.2)
soplo(49.7,51.8,350,1000,.036,.6);pon(sfx,ping(1568,1.4,.004),52.82,.034);pon(sfx,ping(2093,1.2,.004),52.94,.018,.3)
cruj(53.4,54.5,34,.014,500,2000);n=int(1.0*SR);q=np.arange(n)/SR;pon(sfx,np.sin(2*np.pi*np.cumsum(190+210*q)/SR)*np.sin(np.pi*q)**1.5,54.0,.035)
for a,b_ in ((55.27,56.03),(56.44,57.13),(57.54,58.38)):
    n=int((b_-a)*SR);x=fft_filtro(rng.standard_normal(n),1500,5200);q=np.arange(n)/SR;x*=(.35+.65*np.abs(np.sin(2*np.pi*6.5*q)))/np.sqrt(np.mean(x**2));pon(sfx,x*ss(0,.03,q)*(1-ss(b_-a-.05,b_-a,q)),a,.016,.1)
for i in range(12): papel(62.0+.125*i,.030,(-1)**i*.5);pon(sfx,golpe(230,.06,60,.6),62.12+.125*i,.030,(-1)**i*.5)
for i,m in enumerate((784,1046.5,1318.5,1568)): pon(sfx,ping(m,1.3,.003),63.62+.07*i,.030,(-1)**i*.3)
soplo(63.9,65.0,1300,400,.022);pajaro(66.4,.010,-.5)
pon(sfx,golpe(1200,.05,150,.6),65.92,.05)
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
def bajo(t0,notas,v=.10,paso=2):
    for i,m in enumerate(notas): nota('a',m,t0+i*paso*B,paso*B*.96,v*.68,(-.15 if i%2 else .15))
def arp(t0,acs,v,pats=((0,2,1,3),(3,1,2,0),(0,1,3,2)),ins='c',paso=B):
    for k in range(len(acs)*4):
        ac=acs[k//4];n=ac[pats[(k//4)%len(pats)][k%4]];nota(ins,n,t0+k*paso,paso*1.5,v,(-1)**k*.42)
        if k%8==6: nota(ins,n+12,t0+(k+.5)*paso,.5,v*.55,.2)
# Tema «la lotería»: tres notas que caen (esporas) y una que se queda arriba. Fa mayor, 100 pulsos.
mot=[(77,.5),(74,.5),(72,.5),(76,1.5),(74,1)];resp=[(74,.5),(70,.5),(69,.5),(72,1.5),(70,1)];sec=[(79,.5),(76,.5),(74,.5),(77,1.5),(76,1)];cad=[(72,.5),(74,.5),(76,.5),(79,.5),(77,2)]
# 1 campo: tema en cuerda pulsada sobre bajo caminante
bajo(0,[41,46,43,48],.060,1.0);x=frase('p',.10,mot,.074,-.25);frase('p',x,resp[:4],.066,.2);frase('c',1.4,[(84,1),(81,1),(82,1)],.022,.35)
# 2 la plaza: marcha de notas repartidas entre todos
bajo(4.7,[41,45,46,48],.066,.5);arp(4.8,[(65,69,72,77),(67,70,74,79)],.048,ins='p',paso=.30)
# 3 la cocina: vals juguetón, después la noche en arcos y campanas, y amanece
bajo(7.2,[50,46,43,48,41],.058,.93);x=frase('p',7.3,sec,.060,-.2);x=frase('p',x+.3,[(77,.5),(74,.5),(70,1),(72,1),(76,.5)],.056,.2);frase('c',10.2,[(81,1),(79,1),(77,1.5)],.022,.3)
bajo(12.0,[46,48],.050,1.6);nota('a',65,13.8,1.7,.034,-.2);nota('a',69,13.9,1.6,.030,.2);frase('c',13.9,[(89,.5),(84,.5),(86,.5),(81,.5)],.022,.3)
bajo(15.3,[41,46,48,41],.062,1.3);x=frase('p',15.6,cad,.072,-.15);frase('a',17.2,[(81,1.5),(79,.5),(77,1),(76,1),(77,1.5)],.032,.2);arp(17.6,[(65,69,72,77),(65,70,74,77)],.034,ins='p',paso=.36)
# 4 el grano: agua quieta en modo menor
bajo(20.5,[38,43],.058,2.6);arp(20.6,[(62,65,69,74),(62,67,70,74)],.036,ins='c',paso=.38)
# 5 colores: tres llamadas, una por huella; luego la duda
for k,m in enumerate((69,72,77)): nota('p',m,23.7+.62*k,1.1,.070,(-1)**k*.35);nota('c',m+12,23.95+.62*k,.8,.022,(-1)**k*-.35)
bajo(23.6,[46,45],.054,1.8);nota('a',62,25.8,2.0,.038,-.2);nota('a',68,26.2,1.7,.036,.2);frase('p',26.4,[(71,1),(68,1),(65,1)],.052,.1);nota('a',38,25.8,2.0,.050)
# 6 la pregunta y Buller: compás de reloj, tema en arcos como de salón de 1922
frase('c',28.1,[(76,.5),(79,.5),(82,1.5)],.030,.2);nota('a',55,28.0,1.6,.040);bajo(29.7,[48,45,50,46,43,48],.054,.93);x=frase('a',29.8,mot,.040,-.15);frase('a',x+.2,resp,.038,.15);arp(30.1,[(64,67,72,76),(65,69,74,77),(65,70,74,79)],.030,ins='p',paso=.42)
# 7 la repisa: pulso que no para (soltaba todo el día); sube un tono a mitad
bajo(35.1,[41,46,48],.066,1.1);arp(35.2,[(65,69,72,77),(65,70,74,77)],.046,ins='p',paso=.40);frase('a',35.4,[(72,2),(74,1),(77,2)],.032,.2)
bajo(38.4,[43,48,50],.070,1.1);arp(38.4,[(67,71,74,79),(67,72,76,79),(69,74,78,81)],.052,((0,1,2,3),(3,2,1,0),(0,2,3,1)),'p',.27);frase('c',38.6,[(86,1),(83,1),(88,1),(86,1.5)],.026,-.3)
# 8 el bejín: metal grave y paso de gigante, estalla en acorde
bajo(41.7,[43,42,40,38],.076,.6);frase('p',41.8,[(55,1),(59,1),(62,1)],.074,-.1);nota('a',62,43.7,.8,.040)
for k,m in enumerate((50,57,62,66,69,74,78)): nota('a' if k<2 else 'p',m,44.35+.035*k,1.9,.056,(-1)**k*.35)
frase('c',45.0,[(86,.5),(85,.5),(81,1)],.024,.3)
# 9 la caída: el tema baja solo, cada vez más abajo
bajo(46.2,[47,45,43,41],.054,1.0)
for k,m in enumerate((86,83,79,81,77,74,76,72,69,70,67,65)): nota('c' if k<3 else 'p',m,46.35+k*.285,.7,.026 if k<3 else .052,(-1)**k*.35)
# 10 la lotería: casi silencio; una sola nota encendida y de ahí nace el tema
bajo(49.8,[38,36],.050,2.0);nota('a',62,50.0,2.6,.028,-.2);nota('a',65,50.8,1.9,.026,.2);nota('c',84,52.84,1.8,.034);bajo(53.0,[46,48],.062,1.1);x=frase('p',53.1,[(65,.5),(69,.5),(72,.5),(77,.5),(81,1)],.064)
# 11 la libreta: cuentas al paso del lápiz
bajo(55.2,[41,43,45],.054,1.25);x=frase('p',55.3,resp,.050,-.2);frase('p',x,[(72,.5),(76,.5),(79,1)],.050,.2)
# 12 la mancha: tema completo a dos voces y cadencia abierta
bajo(58.9,[46,45,43,48],.066,1.35);x=frase('p',59.0,mot,.074,-.2);x=frase('p',x,sec,.074,.2);frase('a',59.0,[(65,2),(69,2),(70,2),(67,2)],.030,.1);frase('c',61.6,[(84,.5),(86,.5),(88,.5),(84,.5),(86,.5)],.022,.35)
# 13 cierre
for k,m in enumerate((29,41,53,60,65,69,72,77,81)): nota('a' if k<4 else 'p',m,65.12+.022*k,2.7,.056 if k<4 else .072,(-1)**k*.3)
frase('c',66.2,[(84,.5),(81,.5),(89,2)],.026,.25)
# sala: eco corto y difuso
R=np.zeros_like(mus)
for dl,g in ((.031,.30),(.047,.26),(.071,.22),(.103,.17),(.149,.13),(.211,.10),(.293,.07)):
    k=int(dl*SR);R[k:,0]+=mus[:-k,1]*g;R[k:,1]+=mus[:-k,0]*g
mus+=R;mus*=(1-ss(67.8,68.6,t))[:,None];mus*=.028/(np.sqrt(np.mean(mus**2))+1e-9)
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
