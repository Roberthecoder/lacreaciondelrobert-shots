# escala del termómetro (27 a 32 °C) como textura en gris: 1120×204
from PIL import Image,ImageDraw,ImageFont
W,H=1120,204;a=Image.new('L',(W,H),0);d=ImageDraw.Draw(a);f=ImageFont.truetype('../../motor/cine3d/tipografias/Archivo.ttf',74)
for i in range(51):
    x=W*(.10+i/50*.80);L=26 if i%10==0 else 18 if i%5==0 else 10;d.line([(x,80),(x,80+L)],fill=255,width=5 if i%10==0 else 3)
for k in range(27,33): x=W*(.10+(k-27)/5*.80);d.text((x,148),f'{k}°',font=f,fill=255,anchor='mm',stroke_width=1,stroke_fill=255)
a.save('rot/termo.png')
a=Image.new('L',(320,200),0);ImageDraw.Draw(a).text((160,100),'NIDO',font=ImageFont.truetype('../../motor/cine3d/tipografias/Archivo.ttf',104),fill=255,anchor='mm',stroke_width=3,stroke_fill=255);a.save('rot/nido.png')
