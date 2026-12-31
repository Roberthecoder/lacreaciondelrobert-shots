import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.88)',O='#ffc14d',T='#5ff0e2',K='#ff9ad5',R='#ff9a9a';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const L=[
 ['g1','la misma cepa',540,235,96,O,1.95,3.75,1],
 ['g2','<i>Candida albicans</i>',540,205,96,O,3.85,5.5,1],['g3','levadura: un hongo de una célula',540,310,50,G,4.05,5.5,1],
 ['c1','boca',540,235,104,'#fff',5.7,6.2,1],['c2','intestino',540,235,104,'#fff',6.6,7.35,1],['c3','piel',540,235,104,'#fff',7.5,8.45,1],['c4','casi siempre, sin síntomas',540,235,72,'#fff',9.2,10.75,1],
 ['v1','tus bacterias',540,205,92,T,11.15,12.95,1],['v2','levadura',540,1180,58,O,12.0,12.95,1],['v3','compiten con ella',540,205,84,'#fff',13.1,14.35,1],['v4','es lo que se cree',540,305,48,G,13.2,14.35,1],
 ['b1','antibiótico',540,235,92,T,14.75,15.75,1],['b2','barre bacterias',540,235,84,T,15.9,16.8,1],['b3','puede ganar terreno',540,235,84,O,17.2,18.55,1],
 ['f1','cambia de forma',540,235,88,'#fff',19.55,20.6,1],['f2','brota',540,235,96,O,20.9,21.9,1],['f3','hifa',540,235,110,O,22.6,24.3,1],
 ['p1','¿por qué importa?',540,235,84,'#fff',24.5,26.0,1],['h2','la hifa se mete',540,205,88,O,28.7,30.2,1],['h3','tejido de tu boca, en corte',540,310,50,G,28.0,30.2,1],
 ['e1','2016',540,205,108,'#fff',30.45,31.9,1],['e2','Londres y Jena, Alemania',540,315,56,G,31.3,33.6,1],
 ['x1','candidalisina',540,205,96,R,35.6,37.0,1],['x2','una toxina de la hifa',540,310,50,G,35.7,37.0,1],
 ['m1','daña la membrana',540,205,76,R,37.4,38.95,1],['m2','esquema',540,300,46,G,37.5,38.95,1],
 ['r1','en ratones, sin esa toxina',540,205,72,'#fff',39.2,41.75,1],['r2','no enfermaba la boca',540,305,64,T,40.45,41.75,1],
 ['a1','algodoncillo',540,205,100,'#fff',43.9,46.0,1],['a2','candidiasis oral',540,310,52,G,44.2,46.0,1],['a3','lengua y cachetes',540,235,76,'#fff',46.1,47.5,1],
 ['q1','recién nacidos',540,235,84,'#fff',48.25,49.15,1],['q2','dentadura postiza',540,235,84,'#fff',49.3,50.15,1],['q3','tras antibióticos',540,235,84,'#fff',50.6,51.4,1],['q4','inhalador de corticoides',540,235,72,'#fff',51.75,53.25,1],
 ['s1','puede sentirse como algodón',540,235,68,'#fff',53.9,55.9,1],
 ['z1','no es tu enemiga',540,235,84,O,57.75,59.1,1],['z2','espera un descuido',540,235,84,O,59.6,61.1,1],
 ['u1','5 µm',0,1660,54,'#fff',3.1,5.4],['u2','5 µm',0,1660,54,'#fff',11.3,14.3],['u3','5 µm',0,1660,54,'#fff',16.0,18.6],['u4','5 µm',0,1660,54,'#fff',18.9,22.1],['u5','5 µm',0,1660,54,'#fff',22.5,24.3],['u6','10 µm',0,1660,54,'#fff',25.0,30.1],['u7','2 µm',0,1660,54,'#fff',34.3,36.9],['u8','4 nm',0,1660,54,'#fff',37.1,38.95],['u9','5 µm',0,1660,54,'#fff',56.6,60.7]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px"></div><span style="font-family:Archivo">a</span><span style="font-family:Anton">a</span>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);
const out=[];const shot=async(k,html)=>{await p.evaluate(async h=>{const a=document.getElementById('a');a.innerHTML=h;await Promise.all([...a.querySelectorAll('img')].map(i=>i.decode()));},html);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=/^u\d$/.test(k)?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_biologia.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,61.55,66,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=360 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1270,62.4,63.35,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
