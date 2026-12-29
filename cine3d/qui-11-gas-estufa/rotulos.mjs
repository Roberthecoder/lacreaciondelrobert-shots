import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.85)',Q='#7df0ee',K='#ffa36b',O='#ffc966';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const A='#ffcf3a',L=[
 ['ol','¿el olor del gas?',540,235,88,'#fff',.15,2.3,1],['al','es una alarma',540,235,96,A,2.7,4.7,1],
 ['pr','propano · C₃H₈',540,235,80,'#fff',6.05,7.5,1],['bu','butano · C₄H₁₀',540,1010,80,'#fff',6.7,7.7,1],
 ['no','norma mexicana NOM-016',540,215,72,'#fff',7.75,10.7,1],['in','«esencialmente inodoro»',540,320,66,Q,8.95,10.7,1],
 ['et','etil mercaptano · C₂H₆S',540,215,76,A,12.7,15.55,1],['es','esquema · en realidad, ≈ 1 por cada 50 000',540,310,46,G,13.0,14.7,1],['az','azufre',720,1330,80,A,14.85,15.6,1],
 ['na','aquí hueles: el techo de la nariz',540,235,60,'#fff',16.25,17.35,1],['ne','neuronas del olfato',540,215,84,Q,17.65,20.55,1],['es2','esquema · moléculas agrandadas',540,310,46,G,17.8,20.55,1],
 ['pe','más pesado que el aire',540,215,80,'#fff',21.1,23.2,1],['pi','se junta en el piso',540,215,86,'#fff',23.45,25.2,1],['iv','el gas es invisible: aquí va pintado',540,315,48,G,22.0,25.2,1],
 ['si','¿y si no huele a nada?',540,235,80,'#fff',26.2,27.95,1],
 ['a37','1937',540,215,120,'#fff',28.25,32.9,1],['nl','New London, Texas',540,335,64,'#fff',29.75,32.9,1],['go','gas sin olor',540,235,84,'#fff',33.15,34.6,1],
 ['li','al parecer, una lijadora eléctrica',540,235,60,'#fff',34.8,37.1,1],['ca','casi 300 personas',540,235,90,'#fff',38.7,40.55,1],['ce','cenotafio de New London',540,340,48,G,38.9,40.55,1],
 ['le','ley de Texas, 1937',540,215,86,'#fff',41.1,44.05,1],['le2','ponerle olor al gas',540,325,66,A,42.6,44.05,1],
 ['ja','Japón',540,215,96,'#fff',44.6,47.95,1],['ja2','mediciones publicadas en 2003',540,325,54,G,45.4,47.95,1],
 ['em','etil mercaptano',540,215,88,A,48.1,50.0,1],['mi','unas 170 millones de veces menos',540,215,60,'#fff',50.2,52.6,1],['mp','para notarlos: 1 cucharada contra 1 alberca olímpica',540,310,39,G,50.6,53.5,1],['pp','propano',540,215,92,'#fff',52.75,53.5,1],
 ['h1','cierra la llave',540,215,92,'#fff',54.75,55.7,1],['h2','abre ventanas',540,215,92,'#fff',55.85,56.95,1],['h3','ni prendas ni apagues la luz',540,215,72,'#ffb08f',57.1,58.35,1],['em9','sal y llama al 911 desde afuera',540,320,50,A,57.3,58.35,1],
 ['fi','es una alarma',540,235,92,A,60.45,61.4,1],['fi2','el detector es tu nariz',540,235,80,'#fff',61.7,63.25,1],
 ['u1','0.2 nm',0,1660,54,'#fff',6.2,15.6],['u2','10 µm',0,1660,54,'#fff',17.6,20.7]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px"></div><span style="font-family:Archivo">a</span><span style="font-family:Anton">a</span>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);
const out=[];const shot=async(k,html)=>{await p.evaluate(async h=>{const a=document.getElementById('a');a.innerHTML=h;await Promise.all([...a.querySelectorAll('img')].map(i=>i.decode()));},html);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=/^u\d$/.test(k)?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_quimica.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,63.35,68,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=360 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1270,64.05,65.0,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
