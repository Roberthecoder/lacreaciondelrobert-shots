import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.82)';
// clave, texto (html), x centro, y, tamaño, color, t0, t1
const L=[
 ['aci','acitrón',540,300,104,'#ffd68a',1.6,3.35,1],['no','no es fruta',540,425,72,'#fff',2.4,3.45,1],['cac','es un cactus',540,300,104,'#fff',3.75,5.0,1],
 ['biz','biznaga de dulce',540,205,86,'#fff',5.75,9.6],['esp','<i>Echinocactus platyacanthus</i>',540,300,56,G,6.1,9.6],['mxo','solo vive en México',540,392,58,'#ffd68a',8.4,9.7],
 ['des','desierto chihuahuense',540,250,80,'#fff',10.5,11.95,1],['teh','valle de Tehuacán',540,250,86,'#fff',12.05,14.2,1],['pue','Puebla y Oaxaca',540,350,56,'#fff',13.2,14.2,1],
 ['pul','pulpa',540,215,96,'#fff',16.1,16.95],['cel','células de la pulpa',540,215,78,'#fff',17.1,18.95],['gua','guardan agua',540,308,56,'#9fe8f5',17.3,18.95],
 ['med','más de medio metro',540,215,80,'#fff',19.9,21.35],['cos','sin costillas',540,215,86,'#fff',21.9,22.95],['pu2','la pulpa, en trozos',540,215,80,'#fff',23.15,24.1],
 ['alm','almíbar cada vez más espeso',540,215,68,'#fff',25.3,27.2,1],['sem','puede tardar una semana',540,215,72,'#fff',27.5,29.55,1],
 ['sag','sale agua',300,215,72,'#8fd0ff',30.55,32.2,1],['eaz','entra azúcar',770,215,72,'#ffc56b',31.85,34.1,1],['pct','70 a 75 %',540,215,150,'#ffc56b',34.4,36.95,1],['pc2','de azúcar en la pulpa',540,345,58,'#fff',35.7,36.95,1],['nes','moléculas no a escala',540,1775,46,G,30.2,36.9],
 ['que','¿y la biznaga?',540,215,92,'#fff',37.5,39.2],['ent','se arranca entera',540,215,82,'#fff',40.85,42.05],['mue','la planta muere',540,215,86,'#fff',42.25,43.3],
 ['tes','tesis de la UNAM, 2008',540,215,72,'#fff',43.8,46.5,1],['te2','valle de Tehuacán',540,308,52,'#fff',45.2,46.5,1],
 ['y5','5 años',540,215,96,'#fff',46.95,47.55],['y10','10 años',540,215,96,'#fff',47.6,48.2],['y15','15 años',540,215,96,'#fff',48.25,48.85],['y20','20 años',540,215,96,'#fff',48.9,49.45],['y25','≈ 25 años',540,215,110,'#ffd68a',49.5,50.2],['y2b','medio metro',540,320,58,'#fff',49.5,50.2],
 ['nom','lista oficial de especies en riesgo',540,190,58,'#fff',50.7,55.6,1],['sub','sube de categoría de riesgo',540,285,66,'#ffd68a',52.35,55.6,1],
 ['rec','una receta tradicional',540,190,66,'#fff',56.2,60.95,1],['kgb','1 kg de biznaga',290,1490,58,'#e6f2b8',57.3,60.95,1],['kga','1.5 kg de azúcar',775,1490,58,'#fff',58.4,60.95,1],
 ['cua','no es fruta: es un cactus',540,215,74,'#fff',62.6,64.2],['aos','de 25 años o más',540,215,86,'#ffd68a',64.35,66.3],['ate','ate',250,300,92,'#ff8d7a',67.35,68.65,1],['pap','papaya',760,300,92,'#ffb163',67.9,68.65,1],
 ['sig','sigue en el desierto',540,215,82,'#fff',69.35,71.1],
 ['um1','100 µm',0,1660,54,'#fff',17.0,19.1],['um2','100 µm',0,1660,54,'#fff',29.85,36.9]];
const POS=JSON.parse(fs.existsSync('rot/pos.json')?fs.readFileSync('rot/pos.json'):'{}');
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x0,y0,s,c,t0,t1,pl] of L){let [x,y]=POS[k]||[x0,y0];const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=k.startsWith('um')?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_biologia.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,71.35,74.2,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=236 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1400,72.0,72.95,.12,.14,2]);}
// años labrados en los escalones (textura): blanco = piedra lisa, negro = hueco (se invierte al final)
await p.setViewportSize({width:1100,height:1180});await p.setContent(`<style>${css}body{margin:0;background:#000;width:1100px;height:1180px;color:#fff;text-align:center;font:400 400px/590px Anton;letter-spacing:.02em}div{height:590px}</style><div>2010</div><div>2019</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(100);await p.screenshot({path:'rot/anios.png'});
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
