import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.88)';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const L=[
 ['pla','un plástico: poliuretano',540,250,72,'#fff',.15,1.55,1],['d1','día 1',540,250,120,'#ffe45c',1.75,2.35,1],['d3','día 3',540,250,120,'#ffe45c',2.4,3.0,1],['d5','≈ 5 días',540,240,130,'#ffe45c',3.1,4.25,1],['mit','la mitad',540,1690,96,'#fff',1.7,4.25,1],['sin','sin hongo',190,1500,50,'#fff',.4,2.3,1],['con','con hongo',700,1500,50,'#ffe45c',.4,2.3,1],
 ['pes','<i>Pestalotiopsis microspora</i>',540,220,66,'#fff',6.95,8.75,1],['spo','sus esporas',540,1785,54,G,7.2,8.75,1],['um1','10 µm',0,1660,50,'#fff',6.95,8.9],
 ['tal','dentro del tallo',540,230,86,'#ffe45c',9.2,10.45,1],['ecu','Ecuador',540,230,100,'#fff',10.55,11.3,1],['es1','células ampliadas · esquema',540,1785,46,G,9.2,11.3,1],
 ['yal','Universidad de Yale',540,220,76,'#fff',11.85,13.2,1],['n59','59 hongos',540,215,120,'#ffe45c',13.35,14.4,1],['a11','2011',540,215,150,'#fff',15.0,16.1,1],
 ['enz','la enzima corta',540,220,88,'#ffe45c',16.75,18.65,1],['pu','poliuretano',540,1690,76,'#fff',17.55,18.65,1],['es2','esquema',540,1785,46,G,16.5,18.65,1],
 ['co','con oxígeno',300,1740,62,'#fff',18.9,21.3,1],['so','sin oxígeno',790,1740,62,'#ffe45c',20.4,21.3,1],
 ['pre','¿limpiarán el planeta?',540,240,80,'#ffe45c',22.6,24.0,1],
 ['sus','poliuretano en agua',540,230,80,'#fff',25.0,26.6,1],['lab','en laboratorio',540,230,88,'#ffe45c',26.75,27.55,1],['es4','esquema',540,1785,46,G,25.9,27.5,1],['bol','no una bolsa tirada',540,240,82,'#fff',27.75,29.2,1],
 ['pak','Pakistán, 2017',540,220,84,'#fff',29.4,30.4,1],['asp','<i>Aspergillus tubingensis</i>',540,220,72,'#ffe45c',30.5,31.4,1],['um3','50 µm',0,1660,50,'#fff',29.6,31.4],
 ['mes','2 meses',540,225,120,'#ffe45c',31.55,32.8,1],['pel','película de poliuretano',540,225,70,'#fff',32.95,34.45,1],['azu','+ azúcar',540,225,110,'#ffe45c',34.8,35.7,1],
 ['r22','revisión de 2022',540,220,80,'#fff',35.95,37.5,1],['n66','664',540,215,190,'#ffe45c',37.7,40.05,1],['rep','reportes de microbios',540,1770,66,'#fff',38.95,40.05,1],
 ['pru','sin pruebas de que',540,215,72,'#fff',40.45,43.0,1],['mu','se lo coman mucho',540,325,72,'#ffe45c',41.2,43.0,1],['um4','5 µm',0,1660,50,'#fff',40.1,42.8],['pe','polietileno puro',540,1500,66,'#fff',41.9,43.0,1],
 ['sup','bolsas del súper: polietileno',540,235,64,'#fff',43.4,45.0,1],
 ['pm','pesa menos',540,220,96,'#fff',46.1,47.1,1],['adi','suelta aditivos',540,220,92,'#ffe45c',47.2,48.25,1],['noc','no porque se lo coman',540,220,74,'#fff',48.4,49.55,1],['es3','esquema',540,1785,46,G,45.3,49.5,1],
 ['usa','usar menos',540,220,100,'#ffe45c',50.95,52.3,1],['reu','reusar',540,220,110,'#ffe45c',52.42,53.0,1],['sep','separar para reciclar',540,220,78,'#ffe45c',53.2,54.6,1],['bp','plástico',285,1690,60,'#fff',53.2,54.6,1],['bc','papel',800,1690,60,'#fff',53.2,54.6,1],
 ['pis','una pista',540,220,104,'#ffe45c',55.5,56.5,1],['per','no un permiso',540,220,92,'#fff',56.7,58.1,1],
 ['c5','≈ 5 días',540,240,120,'#ffe45c',60.6,61.8,1],['tub','en un tubo',540,240,100,'#ffe45c',62.0,62.85,1],['bas','no en tu basura',540,240,92,'#fff',62.95,64.0,1]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=/^(um|cm|mm)/.test(k)?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_biologia.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,64.2,67.9,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=290 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1370,64.95,65.9,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
