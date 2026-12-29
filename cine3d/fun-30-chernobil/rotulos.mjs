import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.88)';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const L=[
 ['no','no es hollín',540,270,96,'#fff',1.25,2.2,1],['hon','es un hongo',540,270,100,'#ffe45c',2.32,3.3,1],['che','Chernóbil, reactor 4',540,250,84,'#fff',4.3,5.7,1],
 ['ano','1997–1998',540,1700,92,'#fff',6.0,7.5,1],['edi','el edificio que lo cubre',540,240,72,'#fff',7.85,9.85,1],
 ['n37','37',540,215,210,'#ffe45c',10.75,12.75],['esp','especies de hongos',540,372,76,'#fff',11.55,12.75,1],
 ['mas','más radiación',540,240,88,'#ffd45c',13.55,14.95,1],['osc','hongos oscuros',540,240,88,'#fff',15.15,17.05,1],['chi','las chispas dibujan la radiación: no se ve',540,1785,46,G,14.3,17.05,1],
 ['mel','melanina',540,215,104,'#ffe45c',17.4,20.95,1],['elh','el hongo',340,1450,72,'#fff',17.65,19.3,1],['fam','misma familia, no idéntica',540,335,62,'#fff',18.5,20.95,1],['pie','tu piel',830,1190,80,'#fff',19.95,20.95,1],
 ['cla','<i>Cladosporium sphaerospermum</i>',540,215,64,'#fff',21.1,22.55,1],['um1','10 µm',0,1660,50,'#fff',21.1,22.6,1],
 ['arm','melanina en su pared',540,230,82,'#ffe45c',23.0,24.85,1],['cor','una hifa por dentro · esquema',540,1785,46,G,22.9,27.8,1],['apr','¿la aprovecha?',540,230,92,'#ffe45c',26.85,27.8,1],
 ['ny','Nueva York, 2007',540,220,88,'#fff',28.25,30.7,1],['x5','≈ 500×',540,205,150,'#ffe45c',32.0,34.1],['x6','la radiación normal',540,330,68,'#fff',32.9,34.1,1],
 ['cm','con melanina',300,1640,74,'#ffe45c',34.75,36.85,1],['sm','sin melanina',790,1080,74,'#fff',35.05,36.85,1],
 ['cry','<i>Cryptococcus neoformans</i>',540,1655,62,'#fff',37.35,41.95,1],['dos','las dos con melanina y poca comida',540,1752,50,G,37.9,41.95,1],['v25','2.5× más colonias',540,205,92,'#ffe45c',39.5,41.95,1],['sr','sin radiación',540,1545,66,'#fff',38.9,41.95,1],['cr','con radiación',540,330,66,'#fff',38.9,41.95,1],
 ['rad','¿radiación → energía?',540,230,80,'#ffe45c',43.0,44.55,1],['luz','luz → energía',540,230,84,'#8ff08a',44.75,46.1,1],['hip','HIPÓTESIS',540,225,120,'#ffe45c',46.75,48.95,1],['com','no está comprobado',540,365,68,'#fff',47.8,48.95,1],
 ['iss','Estación Espacial, 2018',540,240,80,'#fff',49.25,51.6,1],
 ['cl2','<i>Cladosporium sphaerospermum</i>',540,215,62,'#fff',52.1,53.4,1],['men','un poquito menos',540,215,88,'#ffe45c',53.5,55.15,1],['s1','147',325,1370,110,'#ffe45c',53.0,55.15,1],['s2','151',755,1370,110,'#fff',53.0,55.15,1],['s3','bajo el hongo',325,1480,54,'#fff',53.0,55.15,1],['s4','sin hongo',755,1480,54,'#fff',53.0,55.15,1],['s5','cuentas por minuto',540,1580,48,G,53.0,55.15,1],
 ['bli','blindado con melanina',540,250,80,'#ffe45c',58.35,60.05,1]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=/^(um|cm|mm)/.test(k)?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_biologia.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,60.15,63.9,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=290 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1370,60.85,61.8,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
