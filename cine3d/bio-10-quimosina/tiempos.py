# Tiempos por palabra de la voz aprobada a 1.08x → fuente/palabras.txt
import json
a=json.load(open('fuente/tiempos.json'))['alignment'];c=a['characters'];s=a['character_start_times_seconds'];e=a['character_end_times_seconds'];o=[];w='';t0=0
for ch,x,y in zip(c,s,e):
    if ch.isspace():
        if w:o.append((t0/1.08,t1/1.08,w));w=''
    else:
        if not w:t0=x
        w+=ch;t1=y
if w:o.append((t0/1.08,t1/1.08,w))
open('fuente/palabras.txt','w').write('\n'.join(f'{x:.2f} {y:.2f} {z}' for x,y,z in o))
