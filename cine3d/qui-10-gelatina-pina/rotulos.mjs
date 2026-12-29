import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.85)',Q='#7df0ee',K='#ffa36b',O='#ffc966';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const L=[
 ['no','¿echada a perder?',540,235,84,'#fff',.75,2.0,1],['si','la piña fresca la corta',540,235,80,O,2.4,4.85,1],
 ['pi','piel',800,1290,66,'#fff',6.75,8.1,1],['ho','hueso',270,1290,66,'#fff',7.4,8.1,1],
 ['co','colágeno',540,235,88,'#fff',8.85,9.75,1],['ge','gelatina: 3 cadenas',540,235,78,K,9.95,10.9,1],
 ['ca','cadenas sueltas',540,235,80,K,11.3,12.3,1],['he','triple hélice',540,235,86,K,12.9,14.0,1],['re','red',540,225,100,'#fff',14.45,15.4,1],['ag','agua atrapada',540,235,86,'#8fd4ff',15.6,17.4,1],['es1','esquema · gotas agrandadas',540,330,46,G,15.6,17.4,1],
 ['br','bromelina',540,215,96,O,19.95,22.7,1],['br2','forma real (tallo de piña, PDB 6YCF)',540,315,46,G,20.1,22.7,1],
 ['cor','pedazos cortos',540,235,84,K,24.2,26.4,1],['li','se queda líquida',540,235,84,'#fff',26.75,27.75,1],
 ['pl','con piña de lata',540,235,84,O,28.3,30.45,1],
 ['ta','Tailandia, 2010',540,215,90,'#fff',30.95,33.3,1],['ex','extracto de piña con bromelina',540,315,50,O,32.5,34.1,1],
 ['c4','40 °C · 1 hora',540,215,88,'#a8f5c4',34.7,37.4,1],['c5','no perdió nada',540,320,66,'#fff',36.4,37.4,1],
 ['c8','80 °C · 8 minutos',540,215,88,'#ffa58a',37.95,39.6,1],['ap','se apagó casi toda',540,235,84,'#ffa58a',39.85,41.25,1],['ap2','la bromelina se desarma',540,335,50,'#fff',40.1,41.25,1],
 ['cl','calor',540,225,100,'#ffa58a',42.2,43.6,1],['ya','ya no corta',540,235,90,O,44.3,46.2,1],['ya2','bromelina desarmada · red entera',540,335,48,'#fff',44.6,46.2,1],
 ['ja','Japón, 2002',540,215,92,'#fff',47.45,48.8,1],['k13','jugo de 13 variedades',540,235,78,'#c9f27a',50.2,51.5,1],['kd','la mayoría la deshizo',540,235,80,'#fff',51.95,53.3,1],
 ['cx','la cortó la piña fresca',540,235,80,O,56.2,57.5,1],['ul','de lata',540,235,96,'#fff',59.0,59.95,1],['uc','o cocida',540,235,96,'#fff',60.1,61.1,1],
 ['u1','2 nm',0,1660,54,'#fff',9.2,11.0],['u2','5 nm',0,1660,54,'#fff',11.4,17.6],['u3','2 nm',0,1660,54,'#fff',20.2,22.9],['u4','5 nm',0,1660,54,'#fff',23.1,27.9],['u5','2 nm',0,1660,54,'#fff',39.95,41.3],['u6','5 nm',0,1660,54,'#fff',44.1,46.35]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px"></div><span style="font-family:Archivo">a</span><span style="font-family:Anton">a</span>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);
const out=[];const shot=async(k,html)=>{await p.evaluate(async h=>{const a=document.getElementById('a');a.innerHTML=h;await Promise.all([...a.querySelectorAll('img')].map(i=>i.decode()));},html);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=/^u\d$/.test(k)?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_quimica.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,61.2,66,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=360 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1270,61.9,62.85,.12,.14,2]);}
// texturas: etiqueta de la lata (blanco = fondo, negro = tinta) y pantallas de los baños (blanco = encendido)
const tex=async(k,w,h,html)=>{await p.setViewportSize({width:w,height:h});await p.setContent(`<style>${css}body{margin:0;width:${w}px;height:${h}px;text-align:center;overflow:hidden}</style>${html}`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(100);await p.screenshot({path:`rot/${k}.png`});};
await tex('etiqueta',1200,600,`<div style="background:#fff;color:#000;height:600px"><div style="font:800 96px/180px Archivo">en almíbar</div><div style="font:400 330px/390px Anton;letter-spacing:.02em">PIÑA</div></div>`);
for(const n of [40,80]) await tex('p'+n,560,184,`<div style="background:#000;color:#fff;height:184px;font:400 150px/184px Anton;letter-spacing:.04em">${n} °C</div>`);
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
