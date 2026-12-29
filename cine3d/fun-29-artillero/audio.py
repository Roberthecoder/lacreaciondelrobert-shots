"""Fungi Mati 29. La voz se lee del blob aprobado. Música y foley originales a 48 kHz."""
from pathlib import Path
import json
import re
import subprocess as sp
import sys
import numpy as np

cfg = json.loads(Path('shot.json').read_text(encoding='utf8'))
sr = 48000
n = cfg['cuadros'] * sr // cfg['fps']
objetivo = float(sys.argv[1]) if len(sys.argv)>1 else cfg['sonoridad']
rng = np.random.default_rng(2904)
for p in ['tmp','salida']:
    Path(p).mkdir(exist_ok=True)
ff = ['ffmpeg','-nostdin','-hide_banner','-loglevel','error','-y']
raw = ['-f','f32le','-ar',str(sr),'-ac','2']
datos = sp.check_output(ff+['-i','fuente/narracion.mp3','-af','atempo=1.08',
                             '-ar',str(sr),'-ac','1','-f','f32le','-'])
v = np.frombuffer(datos,dtype='<f4')
assert 63*sr < len(v) < n, 'Revisar el MP3 aprobado antes de mezclar'
voz = np.pad(v,(0,n-len(v)))
ef = np.zeros((n,2),np.float32)
mus = np.zeros_like(ef)

def poner(bus,instante,x,vol,pan=0):
    i = round(instante*cfg['fps'])*sr//cfg['fps']
    m = min(len(x), n-i)
    if m>0:
        bus[i:i+m] += (vol*x[:m,None]*np.sqrt([1-pan,1+pan])).astype('f')

def tiempo(d):
    return np.arange(int(d*sr))/sr

def golpe(s,f0,f1,d,g,pan=0):
    t=tiempo(d)
    r=d*.17
    fase=2*np.pi*(f1*t+(f0-f1)*r*(1-np.exp(-t/r)))
    poner(ef,s,np.sin(fase)*np.exp(-5*t/d)*np.minimum(t/.0013,1),g,pan)

def ruido(s,d,lo,hi,g,pan=0,ataque=.012):
    t=tiempo(d)
    x=rng.normal(size=len(t))
    fr=np.fft.rfftfreq(len(x),1/sr)
    a=np.exp(-(fr/hi)**4)*(1-np.exp(-(fr/lo)**4))
    x=np.fft.irfft(np.fft.rfft(x)*a,len(x))
    env=np.minimum(1,t/ataque)*np.minimum(1,(d-t)/min(.09,d*.6))
    poner(ef,s,x*env/(x.std()+1e-10),g,pan)

# Puntos de sincronía de la animación. Film y mezcla comparten el reloj de 48 fps.
for s in [.375,40.25,58.95833]:
    golpe(s,665,103,.093,.084)
    ruido(s,.047,900,6200,.034)
for s in [3.39,4.84,8.76,18.91,28.74,35.63,44.74,54.53,61.21]:
    ruido(s,.47,180,1800,.013,.22,.29)
for i in range(11):
    s=6.46+i*.037
    golpe(s,720+rng.uniform(0,660),242,.077,.039*(1-i/13),.42-i*.08)
    ruido(s,.052,600,7400,.012)
for i in range(7):
    ruido(14.28+i*.171,.13,800,5360,.013,-.46+i*.15)
for i in range(8):
    golpe(19.98+i*.241,240+i*47,630+i*102,.128,.038,i*.11-.40)
ruido(21.39,2.48,93,433,.019,0,2.16)
golpe(23.93,165,558,.39,.073)
golpe(26.15,148,625,.216,.102)
golpe(26.95833,462,65,.38,.172)
ruido(26.95833,.123,540,8100,.047)
ruido(26.98,.65,670,2200,.02,.25,.052)
for i in range(16):
    ruido(36+i*.246,.31,215,710+i*135,.008,-.72+i*.09,.15)
ruido(42.93,.88,1510,7440,.022,.18,.11)
for s in [43.12,43.37,43.58]:
    golpe(s,1330,650,.099,.024)
for i in range(9):
    ruido(48+i*.21,.13,650,2900,.012,i*.1-.4)
for i in range(15):
    golpe(50.89+i*.224,635,210,.059,.043,.46*np.sin(i*2.1))
for i in range(4):
    golpe(55.23+i*1.03,1089,614,.087,.029)

# Partitura específica, sin bucle. Pizzicato de madera, respuesta de vidrio y contrabajo.
# Los espacios entre ataques se abren en el corte y dejan libre el golpe de la copa.
def nota(s,midi,d,g,pan,timbre):
    t=tiempo(d)
    f=440*2**((midi-69)/12)
    parciales=[[(1,1),(2,.24),(3.04,.17)],[(1,1),(2.71,.22),(4.12,.12)],
               [(1,1),(2,.36),(3,.19),(4,.08)]][timbre]
    x=sum(a*np.sin(2*np.pi*f*h*t)*np.exp(-(3.4+.77*h)*t/d) for h,a in parciales)
    poner(mus,s,x*np.minimum(1,t/(.004 if timbre<2 else .028))*np.minimum(1,(d-t)/.08),g,pan)

# Cada entrada contiene tiempo inicial, duración del compás, bajo y alturas en corcheas.
partitura=[
(0,2.5,40,'64 - - 71 67 - - 66'),(2.5,2.5,36,'60 - 64 - - 67 71 -'),
(5,2,43,'62 67 - - 71 - 69 -'),(7,2,38,'66 - 62 - - 57 - 62'),
(9,2.32,40,'71 - 76 - - 74 - 71'),(11.32,2.32,45,'69 - - 72 76 - - -'),
(13.64,2.82,36,'67 - 71 - 72 - 76 79'),(16.46,2.82,43,'78 - - 74 - 71 - 67'),
(19.28,2.5,38,'62 - - 66 - 69 - 72'),(21.78,2.5,35,'63 - 66 - 69 71 75 -'),
(24.28,2.42,35,'71 - - 66 - 63 - -'),(27.36,1.76,40,'76 - 71 - 67 - - -'),
(29.12,2.20,36,'64 67 - 72 - 71 - -'),(31.32,2.2,43,'67 - 71 74 - - 78 -'),
(33.52,2.24,38,'69 - - 74 78 - 81 -'),(35.76,2.24,45,'72 - 76 - 79 - - 83'),
(38,2.24,35,'81 78 - 75 - 71 - -'),(40.24,2.4,40,'67 - - 64 - 59 - -'),
(42.64,2.4,33,'60 - - - 64 - 69 -'),(45.04,2.44,38,'66 - 69 74 - 72 - 69'),
(47.48,2.44,43,'71 - 67 - 62 - 67 71'),(49.92,2.44,36,'72 - 76 79 - 76 72 -'),
(52.36,2.44,35,'71 75 - 78 81 - 78 -'),(54.8,1.94,40,'76 - - - 71 - - 67'),
(56.74,1.94,36,'72 - - 67 - - 64 -'),(58.68,2.4,45,'69 - - 76 72 - - 71'),
(61.08,2.4,35,'66 - 71 - 75 - 78 -'),(63.48,3.27,40,'76 - 71 67 64 - - -')]
for j,(s,d,bajo,mel) in enumerate(partitura):
    nota(s,bajo,d*.73,.039,0,2)
    if j not in [10,11,27]:
        nota(s+d*.52,bajo+7,d*.37,.018,.16,2)
    for i,sil in enumerate(mel.split()):
        if sil=='-':continue
        vidrio=int(4<=j<=9 or 13<=j<=16 or j>=23)
        nota(s+d*i/8,int(sil),d*(.48 if vidrio else .25),.029 if i else .036,
             .32*np.sin(i+j),vidrio)

# Envolvente vocal en bloques de 10 ms para reservar espacio a la narración.
bloques=np.sqrt(np.mean(voz.reshape(-1,480)**2,axis=1))
k=np.hanning(21)
duck=np.convolve(np.clip(bloques/.065,0,1),k/k.sum(),mode='same')
duck=np.interp(np.arange(n)/480,np.arange(len(duck)),duck)[:,None]
fondo=mus*(1-.29*duck)+ef*(1-.23*duck)
fondo[-sr//3:]*=np.linspace(1,0,sr//3)[:,None]
mezcla=voz[:,None]*(.126/np.sqrt(np.mean(voz[abs(voz)>.01]**2)))+fondo
# El adelanto ocupa los primeros 240 cuadros. Conservar la sílaba inicial
# de «Vienen» y todo lo que sigue, sin desplazar la pista original.
inicio = round(5.0*sr)
rampa = round(.008*sr)
mezcla[:inicio-rampa] = 0
mezcla[inicio-rampa:inicio] *= np.linspace(0,1,rampa)[:,None]
assert not mezcla[:inicio-rampa].any()
mezcla.astype('<f4').tofile('tmp/mezcla.f32')
def medir(args):
    r=sp.run(['ffmpeg','-nostdin','-hide_banner',*args,'-af','ebur128=peak=true',
              '-f','null','-'],capture_output=True,check=True).stderr.decode(errors='replace').split('Summary:')[-1]
    return [float(re.search(tag+r':\s*(-?[0-9.]+)',r)[1]) for tag in ['I','Peak']]
entrada=raw+['-i','tmp/mezcla.f32']
gain=objetivo-medir(entrada)[0]
# El limitador puede restar sonoridad. Se mide el WAV real y se corrige la entrada.
for pasada in range(3):
    filtro=f'volume={gain}dB,aresample=192000,alimiter=limit=0.83:attack=3:release=60:level=false:latency=true,aresample={sr}'
    sp.run(ff+entrada+['-af',filtro,'-t',str(cfg['duracion']),'-c:a','pcm_s24le','salida/mezcla.wav'],check=True)
    i,peak=medir(['-i','salida/mezcla.wav'])
    if abs(i-objetivo) <= .2:
        break
    gain += (objetivo-i)*1.17
print(i,'LUFS',peak,'dBTP')
assert peak<=-1 and abs(i-objetivo)<.55
