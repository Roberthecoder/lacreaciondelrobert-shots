import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.88)',O='#ffc14d',K='#ff7fb0',V='#7df0b4',W='#fff',C='#6fe0f5',M='#d79bff',H='#ff9a5c';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa. El recuadro del logo (x 96–176, y 355–435) queda libre.
const L=[
 ['g1','una sola molécula de ADN',540,225,78,O,.35,2.3,1],['g2','más de mil millones',540,215,94,C,3.6,4.5,1],['g3','en unas horas',540,215,94,W,4.65,5.7,1],['g4','esquema, no a escala',540,310,46,G,.5,5.7,1],
 ['h1','prueba PCR de COVID',540,215,88,W,6.35,8.45,1],
 ['v1','ARN del virus',540,215,96,M,8.75,10.2,1],['v2','copia en ADN',540,215,96,O,10.45,11.25,1],['v3','esquema, no a escala',540,315,46,G,8.8,11.25,1],
 ['m1','brilla: hay virus',540,215,92,V,12.4,13.15,1],['m2','cada ciclo, más copias',540,215,80,W,11.4,12.3,1],
 ['a1','1 · separar',540,190,84,W,13.35,18.1,1],['a2','95 °C',540,305,96,H,14.85,18.1,1],
 ['b1','2 · pegar las guías',540,190,84,W,18.45,23.7,1],['b2','55 °C',540,305,96,C,20.1,23.7,1],
 ['c1','3 · copiar',540,190,84,W,24.0,26.4,1],['c2','72 °C',540,305,96,O,25.45,26.4,1],['c3','polimerasa',540,190,90,V,26.55,28.25,1],['c4','la enzima que copia · forma real (PDB 3KTQ)',540,290,46,G,26.65,28.25,1],
 ['c5','<span style="color:#8fe08a">A</span> con <span style="color:#ff8478">T</span> · <span style="color:#8db2ff">C</span> con <span style="color:#ffd35a">G</span>',540,205,92,W,28.35,29.65,1],
 ['q1','¿qué enzima aguanta 95 °C?',540,215,72,W,36.85,40.4,1],
 ['k1','polimerasa de <i>E. coli</i>',540,190,78,'#b9c8ff',40.8,42.45,1],['q2','una polimerasa, forma real (PDB 2KFN)',540,302,46,G,36.95,38.6,1],['k2','la de las primeras PCR · fragmento de Klenow',540,285,44,G,40.9,42.45,1],['k3','95 °C la desbarata',540,215,84,H,42.6,44.05,1],
 ['y1','1969',540,190,110,W,44.35,45.8,1],['y2','Yellowstone, Estados Unidos',540,300,54,O,44.5,45.8,1],['y3','Thomas Brock y Hudson Freeze',540,215,64,W,45.9,48.2,1],
 ['t1','<i>Thermus aquaticus</i>',540,205,84,O,48.7,51.2,1],['t2','crece mejor a 70 °C',540,215,84,H,51.4,52.95,1],
 ['x1','Taq',540,190,110,V,53.85,55.25,1],['x2','la enzima de <i>T. aquaticus</i> · forma real (PDB 1TAQ)',540,300,42,G,53.95,55.25,1],['x3','95 °C y sigue entera',540,215,84,V,55.4,56.75,1],
 ['n1','Kary Mullis',540,205,96,W,57.0,58.3,1],['n2','la idea de la PCR',540,215,88,C,58.45,60.05,1],['n3','1983',540,205,110,W,60.2,61.65,1],['n4','Nobel de Química 1993',540,205,78,O,61.8,63.0,1],
 ['z1','de una sola molécula…',540,215,84,O,64.5,66.2,1],['z2','más de mil millones',540,215,92,C,66.35,67.8,1],
 ['u1','5 nm',0,1660,54,W,17.5,20.3],['u2','5 nm',0,1660,54,W,41.1,43.9],['u3','2 µm',0,1660,54,W,49.2,52.5]];
// contador: 2, 4, 8 … 1,073,741,824 (2 a la 30)
{const te=[31.15,31.78,32.48];for(let k=1;k<=30;k++){const a=k<=3?te[k-1]:33.40+(k-4)*(1.62/26),b=k<3?te[k]:k==3?33.40:k<30?33.40+(k-3)*(1.62/26):36.6;L.push([`cu${k}`,`<div style="text-align:center;line-height:1.02"><div style="font-size:54px;color:#fff">ciclo ${k}</div>${(2**k).toLocaleString('en-US')}</div>`,540,235,k<20?130:k<27?118:112,C,Math.round(a*48)/48-.005,k==30?b:Math.round(b*48)/48-.006,k==30?2:3]);}}
L.push(['kt','en teoría',540,382,60,W,35.8,36.6,1]);
const b=await chromium.launch();const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px"></div><span style="font-family:Archivo">a</span><span style="font-family:Anton">a</span>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);
const out=[];const shot=async(k,html)=>{await p.evaluate(async h=>{const a=document.getElementById('a');a.innerHTML=h;await Promise.all([...a.querySelectorAll('img')].map(i=>i.decode()));},html);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="${pl>1?"display:inline-block;":""}${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=/^u\d$/.test(k)?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,pl==3?.001:pl==2?.001:.25,pl==3?.001:.25,pl>1?0:1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_biologia.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,67.95,72,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=360 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(390-w/2),1270,68.85,69.8,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
