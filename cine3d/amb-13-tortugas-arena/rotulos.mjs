import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.9)',H='#ffb27a',M='#8fc6ff';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const L=[
 ['tu','tú: cromosomas',540,190,92,'#fff',2.0,3.55,1],['ella','ella: la arena',540,190,92,H,4.75,6.1,1],
 ['esp','<i>Chelonia mydas</i>',540,180,70,'#fff',6.45,8.0,1],
 ['emb','a media incubación',540,180,72,'#fff',10.45,11.7,1],['par','sin cromosomas sexuales distintos',540,180,55,'#fff',12.15,14.05,1],['esq','algunos pares · esquema',540,1790,46,G,12.15,14.05,1],
 ['ses','unos 60 días en la arena',540,180,72,'#fff',14.6,16.0,1],['ter','el tercio de en medio',540,180,78,H,16.35,18.15,1],['esq2','el mismo huevo, tres edades',540,1790,46,G,14.6,16.0,1],
 ['c29','cerca de 29 °C: mitad y mitad',540,180,64,'#fff',18.8,21.25,1],['fre','más fresco: más machos',540,180,72,M,21.6,22.95,1],['cal','más caliente: más hembras',540,180,68,H,23.35,24.95,1],['cla',`el color es una clave: <span style="color:${H}">hembra</span> · <span style="color:${M}">macho</span>`,540,1795,46,G,19.7,24.95,1],
 ['nid','la arena, más caliente',540,180,76,H,25.75,27.35,1],
 ['jen','<i>Current Biology</i>, 2018',540,180,72,'#fff',28.1,30.9,1],['gbr','Gran Barrera de Coral',540,180,78,'#fff',32.3,33.7,1],
 ['jov','jóvenes nacidas en el norte',540,180,66,'#fff',34.0,35.8,1],['n99','del norte: 99 de 100, hembras',540,180,64,H,36.2,39.0,1],
 ['oax','Oaxaca, 2014 a 2017',540,180,78,'#fff',39.35,41.1,1],['lau','laúd · <i>Dermochelys coriacea</i>',540,180,60,'#fff',41.25,42.55,1],
 ['dos','dos criaderos, calor de cada nido',540,180,58,'#fff',42.8,44.9,1],['n96','cálculo: 96 % hembras',540,180,76,H,45.95,48.15,1],['de25',`<span style="color:${H}">hembra</span> · <span style="color:${M}">macho</span> · 24 de cada 25 · esquema`,540,1790,46,G,45.95,48.15,1],
 ['som','sombra',540,180,96,'#fff',51.0,52.05,1],['agu','o agua',540,180,96,M,52.15,52.9,1],
 ['fin','la decidió la arena',540,180,80,H,57.05,58.35,1]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="display:inline-block;text-align:center;line-height:1.16;${pl?"background:rgba(8,12,18,.76);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px/1.16 Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=Math.round(x-w/2);if(X<30||X+w>1050)console.log('ANCHO',k,X,w);out.push([k,X,Math.round(y-h/2),t0,t1,.2,.2,1]);}
const svg=fs.readFileSync('fuente/logo_biologia.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block;transform:translateX(27px)" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,58.55,61.7,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=340 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),830,59.2,60.15,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
