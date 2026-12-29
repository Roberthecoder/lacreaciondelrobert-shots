# viento.py audio.py : baja el «viento» de la mezcla (Robert, 29 dic 2026: «la musiquita está perfecta, pero el viento opaca un poquito a la narración»).
# Cambia el archivo una sola vez: ruidos de aire al 25 %, los demás ambientes (agua, sala, sartén) al 60 %, barridos de transición al 40 % y,
# mientras Robert habla, un hueco de 300 a 5000 Hz en todo ese grupo. La voz, la música y los golpes o gotas no se tocan.
import re,sys
p=sys.argv[1]; s=open(p).read()
if '# sin-viento' in s or 'def soplo(' not in s or 'amb*.9' not in s: print('viento.py: sin cambios'); sys.exit()
s=s.replace("o/=np.sqrt(np.mean(o**2))+1e-9; pon(sfx,o*e,t0,g)","o/=np.sqrt(np.mean(o**2))+1e-9; pon(air,o*e,t0,g) # sin-viento",1)
assert '# sin-viento' in s
s=s.replace("amb=np.zeros((N,2));","amb=np.zeros((N,2)); air=np.zeros((N,2));",1)
AIRE=r'\b(aire|viento|campo|prado|bosque|hueco|hondo|hondoR|selva|ciudad|calle)=ruido\(([^()]*)\)'
s=re.sub(AIRE,lambda m:f'{m[1]}=.42*ruido({m[2]})',s)   # .42 × .60 ≈ 25 %
i=s.index("mix=vz[:,None]")
s=s[:i]+"""fon=air*.38+amb*.54
hue=np.stack([fft_filtro(fon[:,c],300,5000) for c in (0,1)],1); fon=fon-hue*(.75*k)[:,None] # hueco para la voz mientras habla
"""+s[i:].replace('sfx*.95+amb*.9','sfx*.95+fon')
open(p,'w').write(s); print('viento.py: listo')
