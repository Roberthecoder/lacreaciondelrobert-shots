import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.88)',A='#8fe9f7',H='#ffc861',W='#fff';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const A2='#ffd45a';const L=[
 ['g1','hasta 13 tomas',540,205,96,W,3.3,5.3,1],['g2','modo noche, 2019',540,205,84,A,5.9,8.0,1],
 ['m1','lentes',190,760,60,W,9.1,10.35,1],['m2','sensor',540,1640,64,A,9.45,10.5,1],
 ['p1','un pixel',540,1560,64,W,10.95,12.3,1],['p2','poca luz',540,205,92,A2,11.5,12.7,1],['p3','ruido',540,205,104,W,13.25,14.05,1],['e1','esquema',540,1745,46,G,10.95,12.3,1],
 ['b1','1 foto larga = movida',540,205,80,W,15.0,16.95,1],
 ['r1','hasta ⅓ de segundo cada una',540,205,66,A2,19.2,20.95,1],
 ['a1','pedacito por pedacito',540,205,80,W,21.8,23.45,1],['a2','el ruido baja',540,205,92,A,24.4,26.1,1],
 ['q1','¿dónde está la IA?',540,205,88,W,26.85,28.7,1],
 ['o1','2019: matemática clásica',540,205,74,A2,29.5,31.35,1],['o2','no es red neuronal',540,205,84,W,31.55,32.85,1],['e2','esquema',540,1745,46,G,29.0,32.85,1],
 ['c1','el color sí se aprendió',540,205,78,W,33.35,35.1,1],['c2','5,000 fotos',540,205,104,A2,36.2,38.55,1],
 ['x1','0.3 lux',540,205,108,A,39.9,41.25,1],['x2','tu ojo casi no ve color',540,205,78,W,41.6,43.6,1],
 ['z1','zoom, estudio de 2019',540,205,78,W,44.6,46.8,1],['e3','esquema',540,1745,46,G,44.0,47.6,1],['z2','8 a 12 veces por segundo',540,205,74,A,48.7,50.8,1],
 ['n1','desde 2023: red neuronal',540,205,74,A2,51.2,54.3,1],['e4','esquema',540,1745,46,G,51.1,54.4,1],
 ['f1','muchas tomas',540,205,92,W,56.65,57.9,1],['f2','matemática + IA',540,205,92,A,58.5,61.1,1]];
const POS=JSON.parse(fs.existsSync('rot/pos.json')?fs.readFileSync('rot/pos.json'):'{}');
const b=await chromium.launch();const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x0,y0,s,c,t0,t1,pl] of L){let [x,y]=POS[k]||[x0,y0];const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.84);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.22,.22,1]);if(w>1060)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_ia.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,61.35,64.8,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=400 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(830-w/2),1330,62.05,63.0,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
