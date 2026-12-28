import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.88)',A='#8fe9f7',H='#ffc861',W='#fff';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const L=[
 ['g1','tu voz grabada',540,235,86,W,.45,2.35,1],['g2','tu voz',540,215,86,W,4.05,5.0,1],['g3','sin tus huesos',540,215,86,H,5.1,6.3,1],
 ['c1','1 · por el aire',540,185,78,A,7.75,8.55,1],['c2','2 · por el hueso',540,185,78,H,8.6,9.4,1],
 ['a1','por el aire',540,215,78,A,10.1,12.5,1],
 ['ti','tímpano',430,1330,58,W,12.95,13.9,1],['x1','esquema',540,1745,46,G,12.95,13.95,1],['x2','esquema',540,1745,46,G,15.5,17.45,1],['x3','esquema',540,1745,46,G,21.0,22.45,1],['x4','esquema',540,1745,46,G,54.2,56.5,1],
 ['de','igual que a los demás',540,215,70,A,14.1,15.3,1],
 ['cv','cuerdas vocales',540,1290,78,W,15.5,17.45,1],
 ['cr','tu cráneo vibra',540,185,78,H,18.95,20.35,1],
 ['co','cóclea',800,1330,58,W,21.4,22.45,1],['oi','oído interno',540,185,78,H,21.15,22.45,1],
 ['ag','agudos',180,640,62,W,23.75,25.45,1],['gv','graves',905,640,62,H,24.2,25.45,1],['hu','hueso',540,215,78,W,22.8,25.45,1],['e1','esquema',540,1745,46,G,22.8,25.45,1],
 ['mg','más grave, más llena',540,185,78,H,27.1,29.0,1],
 ['mi','solo capta el aire',540,185,78,A,29.6,31.05,1],
 ['lo','se parece a la que oyen los demás',540,185,57,A,31.7,33.55,1],
 ['od','¿odias tu voz?',540,215,86,W,34.3,36.05,1],
 ['es','Pensilvania, 2013',540,215,78,W,36.3,38.05,1],['oc','80 personas',540,215,100,W,38.2,40.85,1],
 ['vg','voces grabadas',540,112,78,W,41.2,42.7,1],['su','y la suya, sin avisarles',540,112,74,A,43.45,45.4,1],['e2','esquema',540,1745,46,G,36.6,45.4,1],
 ['ca','qué tan atractiva suena',540,185,70,W,45.7,49.75,1],['c3','según uno mismo',262,400,50,W,46.7,49.75,1],['c4','según los demás',790,700,50,W,48.35,49.75,1],['e3','sin escala',540,1745,46,G,45.7,49.75,1],
 ['pr','haz la prueba',540,185,78,W,49.85,51.6,1],['mf','más fuerte y más grave',540,185,72,H,52.75,54.0,1],
 ['ta','oído tapado',540,215,78,H,54.4,56.6,1],
 ['f1','la que todos conocen',540,215,74,A,58.75,60.15,1],['f2','la que oyes tú, con tu cabeza',540,215,64,H,61.1,63.1,1]];
const POS=JSON.parse(fs.existsSync('rot/pos.json')?fs.readFileSync('rot/pos.json'):'{}');
const b=await chromium.launch();const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x0,y0,s,c,t0,t1,pl] of L){let [x,y]=POS[k]||[x0,y0];const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.84);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.22,.22,1]);if(w>1060)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_biologia.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,63.25,66.7,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=400 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(830-w/2),1330,63.95,64.9,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
