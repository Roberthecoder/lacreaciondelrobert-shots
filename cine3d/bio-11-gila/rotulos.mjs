import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.88)',O='#ffc14d',T='#5ff0e2',K='#ff9ad5',R='#ff9a9a';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const L=[
 ['g1','venenoso… y algo más',540,235,82,'#fff',.7,2.2,1],['g2','su saliva',540,235,92,T,2.45,3.7,1],['g3','la primera medicina de su tipo',540,235,66,'#fff',4.0,5.65,1],
 ['s1','monstruo de Gila',540,205,92,O,6.2,8.25,1],['s2','<i>Heloderma suspectum</i> · unos 50 cm',540,315,48,G,6.35,8.25,1],['s3','Sonora, México',540,215,96,'#fff',8.45,9.85,1],
 ['i1','tu intestino por dentro',540,235,76,'#fff',10.3,12.0,1],['i2','GLP-1',540,205,104,O,12.2,13.4,1],['i3','esquema, no a escala',540,320,46,G,12.2,13.4,1],
 ['p1','páncreas',540,215,96,'#fff',13.6,14.95,1],['p2','insulina',540,205,100,K,15.1,16.55,1],['p3','esquema, no a escala',540,315,46,G,15.1,16.55,1],
 ['d1','DPP-4, la enzima tijera',540,205,76,R,17.75,19.95,1],['d2','forma real, en corte (PDB 1NU6)',540,305,46,G,17.9,19.95,1],
 ['m1','2 minutos: la mitad, ya cortada',540,225,64,'#fff',20.15,21.75,1],['q1','¿y si no la pudiera cortar?',540,225,70,'#fff',22.1,25.05,1],
 ['e1','Nueva York, 1992',540,205,88,'#fff',25.5,28.9,1],['e2','John Eng · hospital en el Bronx',540,310,50,G,27.1,28.9,1],
 ['x1','exendina-4',540,205,100,T,31.65,33.2,1],['x2','39 aminoácidos · forma real (PDB 1JRJ)',540,315,46,G,31.9,33.2,1],
 ['r1','receptor de GLP-1',540,205,82,'#d3b5ff',33.35,37.4,1],['r2','formas reales, en corte (PDB 7LLL y 6X18)',540,305,46,G,33.5,35.0,1],['r3','GLP-1',290,335,58,O,35.6,37.4,1],['r4','exendina-4',775,335,58,T,35.85,37.4,1],
 ['r5','señal dentro de la célula',540,1790,50,'#fff',36.1,37.4,1],['v1','del veneno del lagarto',540,225,80,T,29.35,31.2,1],
 ['a1','GLP-1: alanina',540,205,80,O,37.75,39.55,1],['a2','exendina-4: glicina',540,1075,80,T,38.3,39.55,1],
 ['a3','la bolita rosa: lo que cambia en el 2.º aminoácido',540,300,44,G,37.9,39.55,1],
 ['c1','casi no la puede cortar',540,225,80,T,39.95,41.8,1],
 ['h1','exenatida, 2005',540,215,90,T,43.0,45.05,1],['h2','GLP-1',265,650,54,O,45.25,47.1,1],['h3','≈ 2 minutos',265,740,54,O,45.45,47.1,1],['h4','exenatida ≈ 2.4 horas',540,205,72,T,45.25,47.1,1],['h5','vida media: lo que tarda en irse la mitad',540,300,46,G,45.45,47.1,1],
 ['n1','no se ordeñan lagartos',540,225,78,'#fff',47.45,48.75,1],['n2','se fabrica en laboratorio',540,225,76,T,48.95,50.65,1],
 ['z1','el Ozempic no sale del lagarto',540,225,66,'#fff',51.1,52.75,1],['y1','GLP-1',300,1290,58,O,51.1,52.3,1],['y2','exendina-4',775,1340,58,T,51.1,52.1,1],['z2','GLP-1 humano, retocado',540,205,78,O,53.6,56.0,1],['z3','2 cambios y una cadena de grasa',540,305,50,G,54.15,56.0,1],
 ['n3','cadena ampliada, no a escala',540,320,46,G,48.95,50.65,1],['f3','cadena ampliada, no a escala',540,325,46,G,63.6,65.3,1],
 ['l1','come pocas veces',540,225,84,'#fff',56.8,57.9,1],['l2','hasta ⅓ de su peso',540,225,88,O,58.05,59.8,1],
 ['f1','la primera medicina de su tipo',540,225,66,'#fff',60.1,61.9,1],['f2','salió de su saliva',540,225,88,T,63.6,65.3,1],
 ['u1','2 nm',0,1660,54,'#fff',17.1,19.9],['u2','2 nm',0,1660,54,'#fff',22.1,25.0],['u3','1 nm',0,1660,54,'#fff',31.6,33.2],['u4','2 nm',0,1660,54,'#fff',33.5,37.3],['u6','2 nm',0,1660,54,'#fff',39.8,41.8],['u7','1 nm',0,1660,54,'#fff',51.0,55.9]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px"></div><span style="font-family:Archivo">a</span><span style="font-family:Anton">a</span>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);
const out=[];const shot=async(k,html)=>{await p.evaluate(async h=>{const a=document.getElementById('a');a.innerHTML=h;await Promise.all([...a.querySelectorAll('img')].map(i=>i.decode()));},html);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=/^u\d$/.test(k)?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_bioquimica.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,65.45,70,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=360 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1270,66.35,67.3,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
