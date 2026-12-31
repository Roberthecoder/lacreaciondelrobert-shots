import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.85)',Q='#7df0ee',K='#ffa36b',O='#ffc966';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const A='#ffcf3a',V='#c9a6ff',D='#c8f06a',L=[
 ['po','¿podrido? no',540,235,100,'#fff',.55,2.45,1],['en','una enzima + oxígeno del aire',540,235,68,D,2.75,5.75,1],['cr','cámara rápida',540,325,46,G,4.2,5.75,1],
 ['ro','se rompen las células',540,235,82,'#fff',8.0,9.6,1],['ju','enzima + polifenoles: se juntan',540,235,64,D,9.75,11.6,1],['e1','esquema',540,322,46,G,8.0,11.6,1],['u1','50 µm',0,1660,54,'#fff',8.85,11.5],
 ['pp','polifenol oxidasa',540,225,92,V,12.75,14.05,1],['pp2','forma real: la de la uva, misma familia',540,322,46,G,12.75,14.05,1],
 ['ag','agarra un polifenol',540,235,84,'#7ff0c8',14.2,15.75,1],['ox','lo oxida con O₂',540,235,92,'#ff8f7d',16.0,17.45,1],
 ['qu','quinonas',540,235,104,A,17.95,19.25,1],['me','melaninas: pigmento café',540,235,74,'#f0b27a',19.6,21.95,1],['me2','esquema',540,325,46,G,19.6,21.95,1],
 ['ar','arriba: aire',540,215,88,'#ff8f7d',22.9,25.1,1],['ab','abajo: no llega',540,1180,64,D,23.95,25.1,1],
 ['so','sin O₂ no trabaja',540,235,92,V,25.75,28.0,1],
 ['is','1975 · Israel',540,190,96,'#fff',28.5,33.0,1],['is2','3 variedades · Varda Kahn',540,290,52,G,30.9,33.0,1],
 ['ma','más enzima…',540,190,92,V,33.3,34.75,1],['ra','…más rápido café',540,190,92,'#f0b27a',35.0,36.85,1],['ra2','niveles: esquema',540,290,46,G,33.3,36.85,1],
 ['li','limón: ácido',540,235,96,D,37.7,39.05,1],['ph','el pH baja',540,235,100,A,39.4,40.35,1],['le','la enzima va más lento',540,235,78,V,40.55,42.0,1],['h','celeste: H⁺ del ácido · esquema',540,325,46,G,39.4,42.0,1],
 ['pl','casi no pasa el aire',540,235,84,'#fff',43.6,45.15,1],
 ['hu','¿y el hueso?',540,235,96,'#fff',45.45,46.35,1],['to','solo protege lo que toca',540,235,74,D,46.6,49.1,1],['cr2','cámara rápida',540,325,46,G,46.2,50.95,1],['go','una pelota haría lo mismo',540,235,72,'#fff',49.55,50.95,1],
 ['cu','2 átomos de cobre',540,215,92,'#ffb072',53.55,55.3,1],['cu2','PDB 2P3X · enzima de la uva',540,322,46,G,53.55,55.3,1],
 ['f1','no está podrido',540,235,96,'#fff',57.2,58.5,1],['f2','es química con el aire',540,235,80,D,58.75,60.35,1]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px"></div><span style="font-family:Archivo">a</span><span style="font-family:Anton">a</span>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);
const out=[];const shot=async(k,html)=>{await p.evaluate(async h=>{const a=document.getElementById('a');a.innerHTML=h;await Promise.all([...a.querySelectorAll('img')].map(i=>i.decode()));},html);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=/^u\d$/.test(k)?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_quimica.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,60.65,68,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=360 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(800-w/2),1270,61.35,62.3,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
