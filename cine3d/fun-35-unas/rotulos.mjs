import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.88)',O='#ffc14d',T='#5ff0e2',K='#ff9ad5',R='#ff9a9a';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const L=[
 ['g1','pastilla: 12 semanas',540,235,84,'#fff',3.2,4.75,1],['g2','uña sana: 1 año o más',540,235,84,O,5.95,7.9,1],
 ['c1','dermatofito',540,205,96,T,9.2,10.2,1],['c2','<i>Trichophyton rubrum</i>',540,205,84,T,10.35,11.6,1],['c3','hongo en cultivo, al microscopio',540,310,50,G,9.3,11.6,1],
 ['e0','dedo gordo, en corte',540,205,80,'#fff',11.95,12.95,1],['e1','entra por la punta',540,205,88,T,13.1,14.65,1],['e2','avanza bajo la uña',540,205,88,T,14.85,15.7,1],['e3','esquema: hongo aumentado',540,305,48,G,12.0,15.7,1],
 ['q0','enzimas',540,205,100,'#d8ff9a',16.05,17.0,1],['q1','queratina',540,205,104,O,17.15,19.55,1],['q2','la proteína dura de la uña',540,310,50,G,18.0,19.55,1],
 ['d1','cambia de color',540,235,88,O,20.2,21.2,1],['d2','se engruesa',540,235,96,O,21.4,22.0,1],['d3','se quiebra',540,235,96,O,22.15,23.0,1],
 ['p1','el hongo ya se fue',540,205,84,'#fff',24.0,24.7,1],['p2','¿y la uña?',540,205,96,O,24.85,25.65,1],
 ['r1','raíz de la uña',540,205,92,K,28.55,29.4,1],['r2','la nueva empuja a la vieja',540,205,72,'#fff',29.6,30.9,1],
 ['s1','Estados Unidos, 2010',540,235,80,'#fff',31.8,33.9,1],['s3','marca junto a la cutícula',540,235,66,'#fff',34.35,35.4,1],['s2','22 jóvenes',540,235,100,O,35.55,36.8,1],
 ['m1','3.47 mm al mes',540,205,96,T,38.0,40.2,1],['m2','uñas de las manos, promedio',540,310,52,G,37.3,40.2,1],['m3','1.62 mm al mes',540,205,96,O,41.2,42.75,1],['m4','uñas de los pies, promedio',540,310,52,G,40.7,42.75,1],
 ['t1','12 a 18 meses',540,235,104,O,44.45,46.3,1],
 ['v1','1 de cada 4 o 5 veces',540,235,84,'#fff',46.65,48.3,1],['v2','regresa',540,205,110,O,48.45,51.2,1],['v3','por lo general, antes de 2 años',540,310,52,'#fff',49.45,51.2,1],
 ['w1','en lugares públicos, con sandalias',540,235,58,'#fff',52.45,53.75,1],['w2','pie de atleta: trátalo pronto',540,235,66,'#fff',54.2,55.8,1],
 ['z1','la pastilla: semanas',540,235,84,'#fff',56.35,57.6,1],['z2','uña nueva: hasta año y medio',540,235,68,O,58.2,61.5,1],
 ['u1','10 µm',0,1660,54,'#fff',8.6,11.6],['u2','5 mm',0,1660,54,'#fff',12.6,15.7],['u3','10 µm',0,1660,54,'#fff',16.0,19.6],['u4','5 mm',0,1660,54,'#fff',23.4,30.9]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px"></div><span style="font-family:Archivo">a</span><span style="font-family:Anton">a</span>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);
const out=[];const shot=async(k,html)=>{await p.evaluate(async h=>{const a=document.getElementById('a');a.innerHTML=h;await Promise.all([...a.querySelectorAll('img')].map(i=>i.decode()));},html);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=/^u\d$/.test(k)?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_biologia.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,61.75,66,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=360 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1270,62.6,63.55,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
