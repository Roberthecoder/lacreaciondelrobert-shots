import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.85)',Q='#7df0ee',K='#ffa36b',O='#ffc966';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const A='#ffcf3a',L=[
 ['ag','trae agua adentro',540,235,92,Q,3.65,5.0,1],
 ['mi','≈ 20 mg de agua',540,235,92,Q,7.1,8.55,1],['mi2','gota y grano a la misma escala',540,335,50,G,7.75,8.55,1],
 ['pe','cáscara = pericarpio',540,235,84,'#fff',9.05,10.75,1],['pe2','≈ 0.16 mm de grueso',540,335,54,G,9.75,10.75,1],
 ['va','agua → vapor',540,235,92,Q,12.45,13.85,1],['pr','sube la presión',540,235,92,K,14.0,15.25,1],['e1','esquema · dentro del grano',540,335,46,G,11.2,15.25,1],
 ['ol','como olla exprés',540,235,92,'#fff',16.35,17.45,1],
 ['di','≈ 10 veces',540,215,112,A,18.0,19.75,1],['di2','la presión del aire · estimación',540,335,54,G,18.6,19.75,1],
 ['al','almidón inflado',540,235,92,'#fff',21.0,22.85,1],['al2','espuma con pared delgada · esquema',540,335,46,G,21.95,22.85,1],
 ['an','ancho × 2',540,235,112,A,22.95,23.8,1],['de','8 veces menos denso',540,235,88,A,24.2,25.65,1],
 ['q1','¿a qué temperatura?',540,235,88,'#fff',25.95,27.2,1],['q2','¿y por qué brinca?',540,235,92,'#fff',27.4,28.2,1],
 ['fr','2015 · Francia',540,215,100,'#fff',28.6,31.9,1],['fr2','Virot y Ponomarenko',540,325,54,G,29.5,31.9,1],
 ['cu','2 900 cuadros por segundo',540,235,72,'#fff',32.45,34.55,1],['cu2','esquema del brinco, paso a paso',540,335,46,G,32.8,34.55,1],
 ['t1','170 °C → 34 %',540,215,108,'#fff',35.0,37.75,1],['t1b','reventaron 17 de 50',540,330,56,G,36.6,37.75,1],
 ['t2','180 °C → 96 %',540,215,108,A,38.15,40.15,1],['t2b','reventaron 48 de 50',540,330,56,G,39.15,40.15,1],
 ['pa','una patita de almidón',540,235,84,'#fff',41.65,42.75,1],['ap','se aplasta…',540,235,92,'#fff',42.9,43.95,1],['re','¡y rebota!',540,235,104,A,44.12,45.05,1],
 ['es3','esquema',540,335,46,G,41.65,43.95,1],
 ['gr','la mayoría, sin ruido',540,235,88,'#fff',45.75,47.45,1],['hi','¿el pop? vapor al salir',540,235,80,Q,48.85,50.7,1],['hi2','propuesta de los autores',540,335,54,G,48.85,50.7,1],
 ['no','¿y las que no revientan?',540,235,80,'#fff',50.85,52.1,1],['an5','2005',540,215,108,'#fff',52.3,53.5,1],
 ['pi','cáscara que retiene peor el agua',540,235,62,Q,53.75,55.85,1],['pi2','esquema · estudio en microondas',540,325,46,G,54.0,55.85,1],
 ['f1','no es por quemarse',540,235,88,'#fff',57.1,58.55,1],['f2','es el agua de adentro',540,235,88,Q,58.9,61.1,1],
 ['u1','1 mm',0,1660,54,'#fff',9.4,10.75],['u2','20 µm',0,1660,54,'#fff',11.1,15.25],['u3','50 µm',0,1660,54,'#fff',22.0,22.85],['u4','1 cm',0,1660,54,'#fff',23.0,23.7]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px"></div><span style="font-family:Archivo">a</span><span style="font-family:Anton">a</span>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);
const out=[];const shot=async(k,html)=>{await p.evaluate(async h=>{const a=document.getElementById('a');a.innerHTML=h;await Promise.all([...a.querySelectorAll('img')].map(i=>i.decode()));},html);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=/^u\d$/.test(k)?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_quimica.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,61.0,68,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=360 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1270,61.7,62.65,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
