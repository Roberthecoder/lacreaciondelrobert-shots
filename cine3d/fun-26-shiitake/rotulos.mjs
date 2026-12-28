import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.82)';
// clave, texto (html), x centro, y, tamaño, color, t0, t1
const L=[
 ['cru0','¿crudo?',540,250,96,'#fff',1.45,2.6],
 ['der','dermatitis flagelada',540,215,82,'#fff',8.2,9.55,1],['der2','flagelo = látigo',540,318,48,'#fff',8.2,9.55,1],
 ['le','<i>Lentinula edodes</i>',540,220,82,'#fff',9.75,10.95,1],['le2','shiitake',540,330,50,'#fff',9.75,10.95,1],
 ['hor','de 1 hora a 7 días',540,150,82,'#fff',12.2,14.2,1],['hor2','después de comerlo',540,258,48,'#fff',12.2,14.2,1],
 ['com','mucha comezón',540,215,80,'#fff',15.6,16.85,1],
 ['hif','célula del shiitake',540,215,72,'#fff',19.5,20.45,1],['len','lentinano',540,200,92,'#fff',20.6,22.0,1],['len2','cadena de azúcares · esquema',540,312,48,'#fff',20.95,22.0,1],['par','pared de la célula',540,215,76,'#ffd28a',22.3,23.65,1],
 ['nad','nadie lo sabe con certeza',540,215,70,'#fff',25.1,26.45,1],
 ['h1','hipótesis 1: inflamación',540,190,72,'#fff',27.3,30.6,1],['se','señales',330,1000,54,'#ffe08a',27.9,29.3,1],['va','el vasito se abre',640,1420,56,'#fff',29.45,30.6,1],
 ['h2','hipótesis 2: alergia',540,190,72,'#fff',30.95,32.3,1],['lt','linfocitos T',600,880,56,'#c9cbff',31.15,32.35,1],
 ['cr','crudo',540,215,96,'#fff',33.75,34.98,1],['po','poco cocido',540,215,96,'#fff',35.05,36.1,1],
 ['cal','≈ 140 °C en laboratorio',540,200,78,'#ffcf8a',36.5,38.35,1],['cal2','la triple hélice se separa · esquema',540,318,46,'#fff',36.95,38.35,1],
 ['fra','Francia, 2014 a 2019',540,220,82,'#fff',38.6,40.95,1],
 ['cin','59 casos',540,185,120,'#ff8f78',42.75,44.65,1],['cin2','de 125 exposiciones registradas',540,312,50,'#fff',43.0,44.65,1],['cin3','una figura = una exposición',540,1700,46,'#fff',41.35,44.65,1],
 ['dia','días con rayas (mediana)',540,150,58,'#fff',44.95,48.65,1],['d4','4 días',760,300,64,'#fff',45.65,48.65,1],['d7','7 días',760,820,64,'#fff',46.2,48.65,1],['d15','15 días',760,1400,64,'#fff',47.35,48.65,1],
 ['mcr','crudo',300,1500,64,'#ff9d86',49.4,50.9,1],['mco','cocido: nada',205,456,56,'#9ff0c0',51.4,53.1,1],['mcs','Boels et al., 2014',540,1770,46,'#fff',49.4,53.1,1],
 ['bi','bien cocido',540,215,92,'#fff',55.0,56.1,1],
 ['fcr','crudo',300,330,64,'#ff9d86',56.5,57.7,1],['fco','bien cocido',620,1640,72,'#9ff0c0',58.0,59.6,1],
 ['um1','2 µm',0,1660,54,'#fff',22.5,23.6],['um2','20 µm',0,1660,54,'#fff',27.6,32.1]];
const POS=JSON.parse(fs.existsSync('rot/pos.json')?fs.readFileSync('rot/pos.json'):'{}');
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x0,y0,s,c,t0,t1,pl] of L){let [x,y]=POS[k]||[x0,y0];const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=k.startsWith('um')?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_biologia.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 48px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,59.85,63.6,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=236 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1400,60.5,61.45,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
