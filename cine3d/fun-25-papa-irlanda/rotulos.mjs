import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.82)';
// clave, texto (html), x centro, y, tamaño, color, t0, t1
const L=[
 ['no','no es un hongo',540,300,86,'#fff',1.72,2.95],['agua1','es un moho de agua',540,300,86,'#8fe9f2',3.1,4.45],
 ['pi','<i>Phytophthora infestans</i>',540,250,78,'#fff',6.75,9.0],['pi2','tizón tardío',540,340,46,G,7.1,9.0],
 ['esp','esporangio',540,150,78,'#fff',12.5,14.7],['esp2','su «limón» mide 0.03 mm',540,232,46,G,12.9,14.7],
 ['fri','agua fría',540,230,78,'#fff',15.35,16.9],['och','8 a 12 nadadores',540,170,78,'#fff',17.45,19.3,1],
 ['est','poro de la hoja',540,250,72,'#fff',20.5,21.75],['est2','estoma',540,335,46,G,20.5,21.75],
 ['tre','300,000',540,250,150,'#fff',22.6,24.25],['tre2','hasta 300 mil «limones» por mancha',540,365,48,'#fff',22.6,24.25,1],
 ['hon','hongo',285,1500,64,'#ffc58a',25.1,29.3,1],['moh','moho de agua',780,1500,64,'#8ff0de',25.1,29.3,1],
 ['qui','quitina',285,1590,76,'#ff9d3c',27.45,29.3,1],['cel','celulosa',780,1590,76,'#3fe6c8',28.35,29.3,1],['e1','esquema, no a escala',540,1775,46,G,25.1,29.3],
 ['alg','alga parda',250,150,58,'#fff',32.0,34.7],['dia','diatomea',600,500,58,'#fff',32.9,34.7],['hgs','hongos',930,430,58,'#ffc58a',33.75,34.7],['zoo','moho de agua',300,1750,58,'#fff',31.6,34.7],['e2','dibujos no a escala',790,1750,46,G,31.2,34.7],
 ['irl','Irlanda, 1845',540,270,86,'#fff',35.3,38.3],['mu','≈ 1 millón de muertes',540,270,80,'#fff',40.3,41.85],['em','más de 1 millón emigró',540,270,80,'#fff',42.05,43.75],
 ['adn','ADN del tizón',540,190,78,'#fff',45.3,48.4,1],['adn2','leído en 2013, en hojas de 1845 a 1896',540,275,46,'#fff',45.9,48.4,1],['ext','¿extinto?',540,190,86,'#fff',50.0,51.0],
 ['ras','su rastro, 2014',540,250,78,'#fff',52.0,56.4],['mex','México',200,760,58,'#fff',54.45,57.0],['sud','Sudamérica',350,1010,58,'#fff',55.0,57.0],
 ['ori','¿de dónde salió?',540,250,78,'#fff',56.25,58.2],['mex2','¿México?',540,250,86,'#ffd28a',59.55,60.55],['and','¿los Andes?',540,250,86,'#ffd28a',60.95,61.85],['dis','aún se discute',540,250,86,'#fff',61.95,63.0],
 ['um1','100 µm',0,1660,54,'#fff',11.9,14.9],['um2','10 µm',0,1660,54,'#fff',15.4,19.6],['um3','20 µm',0,1660,54,'#fff',20.05,21.7],['um4','200 µm',0,1660,54,'#fff',22.45,24.2]];
const POS=JSON.parse(fs.existsSync('rot/pos.json')?fs.readFileSync('rot/pos.json'):'{}');
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x0,y0,s,c,t0,t1,pl] of L){let [x,y]=POS[k]||[x0,y0];const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=k.startsWith('um')?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_biologia.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,69.25,72.6,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=236 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1400,69.9,70.85,.12,.14,2]);}
// tarjeta del herbario (textura): blanco = papel, negro = tinta
await p.setViewportSize({width:1640,height:940});await p.setContent(`<style>body{margin:0;background:#fff;width:1640px;height:940px;font-family:'DejaVu Serif',Georgia,serif;color:#000;text-align:center}</style><div style="border:10px solid #000;margin:40px;height:820px;display:flex;flex-direction:column;justify-content:center"><div style="font-size:300px;font-weight:700;line-height:1">1845</div><div style="font-size:92px;font-style:italic;margin-top:30px">Solanum tuberosum</div><div style="font-size:64px;margin-top:24px">hoja de papa</div></div>`);await p.waitForTimeout(100);await p.screenshot({path:'rot/tarjeta.png'});
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
