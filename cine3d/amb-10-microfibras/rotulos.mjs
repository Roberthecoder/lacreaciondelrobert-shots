import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.88)';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const L=[
 ['plas','acrílico = plástico',540,215,80,'#fff',3.55,5.1,1],
 ['kg','6 kg de ropa acrílica',540,190,66,'#fff',5.55,7.35,1],
 ['n700','+700,000 fibras',540,200,112,'#fff',7.85,10.2,1],['n700b','pueden soltarse en una lavada',540,310,48,'#fff',7.95,10.2,1],
 ['lar','5 a 8 mm de largo',540,190,80,'#fff',11.0,12.75],['lar2','en promedio',540,275,48,G,11.0,12.75],
 ['gru','menos de 0.02 mm de grueso',540,190,66,'#fff',13.75,15.4,1],['gru2','en promedio',540,280,48,'#fff',13.75,15.4,1],
 ['um','0.02 mm',0,1660,54,'#fff',14.0,15.5],
 ['dre','al drenaje',540,190,80,'#fff',16.1,17.4,1],
 ['esc','Escocia',540,170,96,'#fff',18.1,20.9,1],['esc2','estudio de 2016',540,275,50,'#fff',18.3,20.9,1],
 ['p98','98 % atrapado',540,190,88,'#fff',21.75,23.35,1],['p98b','de los microplásticos',540,290,48,'#fff',21.75,23.35,1],
 ['m65','65 millones al día',540,190,84,'#fff',24.75,26.7,1],['m65b','microplásticos que se escapan al agua',540,290,48,'#fff',24.75,26.7,1],
 ['e0','imagen ilustrativa',540,1770,46,G,18.3,20.9,1],['e1','esquema, no a escala',540,1770,46,G,21.75,26.7,1],
 ['preg','¿desaparecen?',540,200,92,'#fff',28.25,29.45,1],['lod','se quedan en el lodo',540,200,80,'#fff',30.0,31.05,1],
 ['abo','abono para el campo',540,190,80,'#fff',31.6,33.05,1],
 ['chi','lodos de Chile, 2019',540,170,74,'#fff',33.6,37.95,1],['n9','9 de cada 10: fibras',540,1665,86,'#fff',35.7,37.95,1],['n9b','de los microplásticos hallados',540,1765,48,'#fff',35.7,37.95,1],
 ['ply','Plymouth, 2016',540,170,82,'#fff',39.9,44.95,1],['ply2','fibras por 6 kg de ropa (estimado)',540,265,46,'#fff',39.9,44.95,1],
 ['f1','acrílico<br><b>728,789</b>',190,1500,50,'#fff',40.2,44.95,1],['f2','poliéster<br><b>496,030</b>',540,1500,50,'#fff',40.9,44.95,1],['f3','poliéster +<br>algodón<br><b>137,951</b>',885,1528,50,'#ffe3a8',42.9,44.95,1],
 ['s1','en frío',540,190,92,'#a9e6ff',46.5,47.1,1],['s2','ciclo corto',540,190,92,'#fff',47.2,47.9,1],['s3','carga llena',540,190,92,'#fff',48.3,49.15,1],
 ['s4','delicado: más agua',540,170,80,'#ffb59a',49.5,50.9,1],['s4b','y más fibras sueltas',540,265,56,'#fff',49.8,50.9,1],
 ['fi','filtro en la salida, 2020',540,170,68,'#fff',51.4,54.3,1],['f78','≈ 78 % atrapado',540,190,92,'#fff',54.6,56.25,1],['f78b','de las fibras',540,295,48,'#fff',54.6,56.25,1],
 ['pue','también al usarlo',540,130,72,'#fff',57.3,59.1,1]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="display:inline-block;text-align:center;line-height:1.16;${pl?"background:rgba(8,12,18,.76);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px/1.16 Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=k=='um'?52:Math.round(x-w/2);if(X<30&&k!='um'||X+w>1050)console.log('ANCHO',k,X,w);out.push([k,X,Math.round(y-h/2),t0,t1,.2,.2,1]);}
const svg=fs.readFileSync('fuente/logo_quimica.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block;transform:translateX(27px)" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,62.45,65.8,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=340 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),830,63.1,64.05,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
