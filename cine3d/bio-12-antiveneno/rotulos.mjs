import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.88)',O='#ffc14d',K='#ff8fa6',V='#7df0b4',W='#fff';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa. El recuadro del logo (x 96–176, y 355–435) queda libre.
const L=[
 ['g1','no los hizo una máquina',540,225,80,W,2.35,3.75,1],['g2','los hizo un caballo',540,225,92,O,4.1,5.5,1],
 ['d1','poquito veneno de alacrán',540,225,76,K,6.75,8.35,1],['d2','cada vez un poco más',540,225,84,O,8.65,9.95,1],
 ['s1','su cuerpo aprende',540,225,86,W,10.1,11.1,1],['s2','anticuerpos en la sangre',540,215,78,O,11.3,13.0,1],['s3','célula que los fabrica · esquema, no a escala',540,310,46,G,11.3,13.0,1],
 ['p1','sangre',540,215,96,K,13.2,14.2,1],['p2','plasma, con los anticuerpos',540,215,70,O,14.6,15.4,1],['p3','lo rojo regresa al caballo',540,215,74,K,15.55,16.75,1],
 ['a1','anticuerpo',540,205,100,O,16.95,19.7,1],['a2','estructura real (PDB 1IGT), brazos girados',540,305,46,G,17.1,19.7,1],['a3','toxina de alacrán, atrapada',540,215,72,K,20.0,21.4,1],['a4','forma real (PDB 2YBR)',540,305,46,G,20.2,21.4,1],
 ['e1','pepsina',540,205,100,V,21.65,23.3,1],['e2','enzima, forma real (PDB 4PEP)',540,305,46,G,21.8,23.3,1],['e3','quedan solo los brazos',540,215,80,O,24.3,25.95,1],
 ['q1','¿de verdad funciona?',540,215,86,W,26.1,28.7,1],['h1','Tucson, Arizona',540,205,90,W,29.1,31.9,1],['h2','2004 y 2005',540,310,62,O,29.3,31.9,1],['h3','15 niños graves',540,215,94,W,32.2,34.2,1],
 ['r1','con suero: 8 de 8',540,205,84,V,35.5,38.1,1],['r2','en menos de 4 horas',540,300,54,W,36.5,38.1,1],['r3','con placebo: 1 de 7',540,205,84,K,38.3,40.3,1],['r4','esquema del estudio',540,1003,46,G,34.7,40.3,1],
 ['f1','2011: lo aprueba Estados Unidos',540,215,61,W,40.65,42.65,1],['f2','es un suero mexicano',540,215,84,O,42.85,44.25,1],
 ['m0','y aquí hace falta',540,200,82,W,44.4,45.65,1],['m1','México, 2025',540,200,88,W,45.85,47.6,1],['m2','más de 300 mil intoxicaciones',540,200,66,O,47.75,50.4,1],['m3','altura = casos por estado · cifra preliminar',540,290,46,G,47.95,52.6,1],['m4','Jalisco: casi 48 mil',540,200,84,O,50.65,52.6,1],
 ['v1','fines de los 70',540,200,82,W,52.9,54.2,1],['v2','unas 500 muertes al año',540,200,76,O,54.35,56.2,1],['v3','cada vela, una muerte al año',540,290,46,G,53.1,58.0,1],['v4','estudio de 2020',540,200,76,W,56.5,57.95,1],['v5','menos de 50 al año',540,200,84,O,58.1,59.4,1],
 ['c1','si te pica un alacrán…',540,225,78,W,59.55,60.65,1],['c2','corre al centro de salud',540,215,78,V,60.8,62.1,1],
 ['z1','tu antídoto empezó en un caballo',540,215,64,O,62.5,65.3,1],
 ['u1','5 nm',0,1660,54,W,17.5,21.3],['u2','5 nm',0,1660,54,W,21.8,25.9]];
const b=await chromium.launch();const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px"></div><span style="font-family:Archivo">a</span><span style="font-family:Anton">a</span>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);
const out=[];const shot=async(k,html)=>{await p.evaluate(async h=>{const a=document.getElementById('a');a.innerHTML=h;await Promise.all([...a.querySelectorAll('img')].map(i=>i.decode()));},html);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=/^u\d$/.test(k)?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_bioquimica.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,65.45,70,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=360 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(390-w/2),1270,66.35,67.3,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
