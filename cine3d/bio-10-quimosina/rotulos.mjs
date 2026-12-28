import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.85)',Q='#7df0ee',K='#ffa36b',O='#ffc966';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const L=[
 ['no','no salió de un becerro',540,235,80,'#fff',.35,2.6,1],['mi','lo hizo un microbio',540,235,86,'#ffb9ea',2.95,4.35,1],
 ['cua','la leche se cuaja',540,235,82,'#fff',5.6,6.8,1],
 ['ab','cuarto estómago',540,235,82,O,8.75,11.0,1],['ab2','abomaso',540,335,52,'#fff',9.0,11.0,1],
 ['al','no alcanzaba',540,235,86,'#fff',11.7,12.75,1],['ot','¿otras fuentes?',540,235,86,O,13.0,14.2,1],
 ['q','quimosina',540,215,96,Q,16.4,17.55],['q2','enzima · forma real (PDB 4AA8)',540,310,46,G,16.6,17.55,1],
 ['mic','micelas de caseína',540,235,80,'#fff',18.6,20.05,1],['pel','con «pelitos»',540,235,80,K,20.25,21.85,1],
 ['kap','kappa-caseína',540,235,84,K,23.1,26.4,1],
 ['c5','105',330,1112,84,'#ffe04a',29.8,31.7,1],['c6','106',330,985,84,'#fff',30.8,31.7,1],['co','la quimosina corta aquí',540,235,74,Q,27.6,29.6,1],['e1','esquema a escala aproximada',540,325,46,G,27.6,29.6,1],
 ['ca','calcio',540,235,86,'#d4ff9a',33.45,34.6,1],['cu','cuajada',540,215,92,'#fff',34.95,36.1,1],['cu2','red de micelas con grasa atrapada',540,320,46,'#fff',35.05,36.1,1],
 ['ec','<i>Escherichia coli</i>',540,225,80,'#ffb9ea',36.5,38.9,1],['ec2','bacteria',540,322,48,'#fff',36.5,38.9,1],
 ['gen','copia del gen del becerro',540,235,74,O,39.4,41.15,1],['pla','anillo de ADN (plásmido)',540,980,50,'#fff',39.7,41.15,1],
 ['fab','fabrica quimosina',540,235,82,Q,42.3,44.15,1],['e2','moléculas agrandadas',540,325,46,G,42.3,44.15,1],
 ['mar','marzo de 1990',540,235,92,'#fff',44.75,46.7,1],['apr','EE. UU. la aprueba',540,235,84,'#fff',47.2,49.5,1],
 ['pri','primer ingrediente hecho con',540,200,60,'#fff',50.3,54.2,1],['pri2','ADN recombinante',540,300,84,O,51.3,54.2,1],['pri3','aprobado para comida en EE. UU.',540,405,50,'#fff',52.65,54.2,1],
 ['lev','levadura',540,215,86,'#ffe2a0',54.55,56.0,1],['lev2','<i>Kluyveromyces lactis</i>',540,315,50,'#fff',54.6,56.0,1],
 ['moh','moho',540,215,86,'#fff',56.4,58.9,1],['moh2','<i>Aspergillus niger</i>',540,315,50,'#fff',56.5,58.9,1],
 ['qf','queso fresco',540,235,88,'#fff',59.55,61.0,1],['qf2','cuajado, quizá, por un microbio',540,235,64,'#ffb9ea',61.3,63.9,1],
 ['um0','1 µm',0,1660,54,'#fff',3.1,4.2],['um1','2 nm',0,1660,54,'#fff',16.0,17.5],['um2','100 nm',0,1660,54,'#fff',18.2,21.65],['um3','100 nm',0,1660,54,'#fff',22.5,26.45],['um4','2 nm',0,1660,54,'#fff',27.2,31.65],['um5','100 nm',0,1660,54,'#fff',32.8,34.65],['um6','1 µm',0,1660,54,'#fff',34.9,36.1],['um7','1 µm',0,1660,54,'#fff',36.7,38.65],['um8','0.5 µm',0,1660,54,'#fff',41.8,43.85],['um9','2 µm',0,1660,54,'#fff',54.7,56.0],['uma','50 µm',0,1660,54,'#fff',57.1,58.65]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px"></div><span style="font-family:Archivo">a</span><span style="font-family:Anton">a</span>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);
const out=[];const shot=async(k,html)=>{await p.evaluate(async h=>{const a=document.getElementById('a');a.innerHTML=h;await Promise.all([...a.querySelectorAll('img')].map(i=>i.decode()));},html);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=k.startsWith('um')?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_bioquimica.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,64.05,67.5,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=236 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1400,64.7,65.65,.12,.14,2]);}
// etiqueta del frasco (textura): blanco = papel, negro = tinta
await p.setViewportSize({width:900,height:740});await p.setContent(`<style>${css}body{margin:0;background:#fff;width:900px;height:740px;color:#000;text-align:center}</style><div style="border:12px solid #000;margin:26px;height:664px;display:flex;flex-direction:column;justify-content:center"><div style="font:400 250px/1 Anton">CUAJO</div><div style="font:800 118px/1.1 Archivo;margin-top:34px">quimosina</div><div style="font:600 66px Archivo;margin-top:14px">por fermentación</div></div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(100);await p.screenshot({path:'rot/etiqueta.png'});
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
