import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.88)',R='#ff6a5c',V='#6dff8c',A='#7ea6ff',Y='#ffd84a',N='#ffa04a',C='#8fe9ff';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa oscura
const L=[
 ['no','no es pintura',540,215,92,'#fff',1.72,2.85,1],['est','es estroncio',540,215,96,R,3.1,4.75,1],['est2','Sr, un metal',540,330,54,'#fff',3.96,4.75,1],
 ['sal','sales de metales',540,150,84,'#fff',6.1,9.25],['e1','esquema de un cohete',540,1775,46,G,5.7,9.25,1],
 ['c1','estroncio: rojo',540,205,84,R,9.75,11.10,1],['c2','bario: verde',540,205,84,V,11.30,12.42,1],['c3','cobre: azul',540,205,84,A,12.62,13.70,1],['c4','sodio: amarillo',540,205,84,Y,13.88,15.15,1],['c5','calcio: naranja',540,205,84,N,15.35,16.55,1],
 ['at','átomo de estroncio',540,195,78,'#fff',18.45,19.62],['el','electrón',540,195,86,C,19.78,21.10],['mas','más energía',540,195,86,'#fff',21.95,23.25],['luz','al bajar, luz',540,195,86,R,23.75,25.65],['e2','esquema, no a escala',540,1775,46,G,18.45,30.75,1],
 ['p3','cobre',860,330,60,A,28.9,30.75,1],['p2','bario',870,800,60,V,28.4,30.75,1],['p1','estroncio',880,1340,60,R,27.9,30.75,1],
 ['q','¿y el azul?',540,205,92,'#fff',32.0,33.65,1],
 ['cl','cloro',800,250,64,'#8ff0a0',34.55,36.0,1],['cu','cobre',290,1560,64,N,34.55,36.0,1],['par','juntos brillan azul',540,190,78,'#fff',36.1,37.3,1],['cal','demasiado calor',540,190,84,Y,37.42,38.85,1],['rom','se rompe la pareja',540,190,80,'#fff',39.0,40.6,1],['e3','esquema, no a escala',540,1775,46,G,34.0,40.6,1],
 ['hei','Heidelberg, hacia 1860',540,190,80,'#fff',41.1,43.35],['bk','Bunsen y Kirchhoff',540,190,86,'#fff',43.5,45.5],['pri','prisma',540,190,86,'#fff',45.95,46.9,1],
 ['l1','sodio',215,460,58,Y,47.2,49.8],['l2','estroncio',240,960,58,R,47.8,49.8],['l3','bario',215,1450,58,V,48.45,49.8],
 ['agua','agua mineral',540,190,86,'#fff',50.95,52.6],['ces','cesio',540,190,110,A,53.26,55.4,1],['ces2','sus dos líneas azules',540,315,54,'#fff',53.95,55.4,1],
 ['n1','1',540,250,190,'#fff',58.28,59.18],['n2','2',540,250,190,'#fff',59.28,60.18],['n3','3 ¡pum!',540,250,170,'#fff',60.28,61.0],['km','3 segundos ≈ 1 km',540,230,86,'#fff',61.1,62.25,1],
 ['f1','no es pintura',540,215,92,'#fff',65.45,66.5,1],['f2','es estroncio',540,215,96,R,66.65,67.55,1],['f3','¡Feliz Año Nuevo!',540,215,104,'#fff',67.65,69.0,1]];
const POS=JSON.parse(fs.existsSync('rot/pos.json')?fs.readFileSync('rot/pos.json'):'{}');
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x0,y0,s,c,t0,t1,pl] of L){let [x,y]=POS[k]||[x0,y0];const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.70);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);out.push([k,Math.max(6,Math.min(1074-w,Math.round(x-w/2))),Math.round(y-h/2),t0,t1,.2,.2,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_quimica.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,69.1,72.2,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=236 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1400,69.75,70.70,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
