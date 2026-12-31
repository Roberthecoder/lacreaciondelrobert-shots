import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.88)',A='#8fe9f7',H='#ffc861',W='#fff',R='#ff8d7a',V='#8df0b0';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa. «IA:» es la respuesta de la máquina
const L=[
 ['g1','IA: «lobo»',540,205,104,W,.55,1.85,1],['g2','la IA vio esto',540,205,88,A,2.35,3.15,1],['g3','entrenada mal, a propósito',540,205,70,H,3.3,4.4,1],
 ['f1','2016 · U. de Washington',540,205,74,W,4.75,6.75,1],['f2','20 fotos',540,205,108,H,8.0,8.9,1],['f3','lobos: con nieve',540,205,92,A,9.0,10.75,1],['f4','huskies: sin nieve',540,205,92,V,10.95,12.15,1],['e1','esquema',540,1745,46,G,8.6,12.1,1],
 ['r1','IA: «husky»',540,205,104,V,12.6,14.45,1],['r2','IA: «lobo»',540,205,104,R,15.3,16.35,1],['r3','y es un husky',540,205,92,W,16.5,17.5,1],
 ['a1','¿alguien lo nota?',540,205,88,W,18.0,19.5,1],['a2','confiaron: 10 de 27',540,205,88,H,20.1,22.9,1],['a3','vieron la nieve: 25 de 27',540,205,74,A,24.9,26.4,1],
 ['m1','marca de metal',540,205,88,W,28.0,29.2,1],
 ['h1','2018 · Estados Unidos',540,205,78,W,29.6,31.5,1],['h2','cada ventana, una radiografía',540,205,64,A,32.2,34.6,1],['h3','con neumonía: 34 de cada 100',540,205,66,H,36.7,39.0,1],['h4','aquí: 1 de cada 100',540,205,84,H,39.85,41.0,1],
 ['x1','¿de qué hospital es?',540,205,80,W,41.35,42.9,1],['x2','acertó: 99.95, 99.98 y 95.6 %',540,205,62,H,43.1,45.0,1],['x3','esquema',540,1745,46,G,41.3,46.0,1],
 ['l1','2019 · Alemania',540,205,88,W,46.4,48.0,1],['l2','IA: lunar sano',540,205,92,V,48.1,49.25,1],['l3','IA: «melanoma»',540,205,100,R,50.75,51.75,1],
 ['d1','54 % de sanos → «melanoma»',540,205,64,R,52.2,54.6,1],
 ['c1','IA: lunar sano',540,205,96,V,55.95,57.0,1],
 ['o1','datos de otros hospitales',540,205,76,W,58.6,60.6,1],
 ['n1','¿vio al lobo… o la nieve?',540,205,74,W,61.1,62.9,1]];
const b=await chromium.launch();const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.84);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.16,.16,1]);if(w>1060)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_ia.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,63.0,66.3,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=400 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(830-w/2),1330,63.7,64.65,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
