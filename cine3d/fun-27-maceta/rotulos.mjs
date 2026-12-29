import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.88)';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const L=[
 ['no','no mata a tu planta',540,250,84,'#fff',1.65,3.3,1],['si','come lo que ya está muerto',540,250,70,'#ffe45c',4.0,5.5,1],
 ['nom','<i>Leucocoprinus birnbaumii</i>',540,215,70,'#ffe45c',6.15,9.7,1],['nom2','hongo amarillo de las macetas',540,318,50,'#fff',8.1,9.7,1],['cm1','1 cm',0,1660,50,'#fff',7.0,9.8,1],
 ['aire','una espora, por el aire',540,250,70,'#fff',12.15,13.75,1],['um0','10 µm',0,1660,50,'#fff',12.4,13.9,1],
 ['mic','micelio',540,215,92,'#fff6d0',16.05,18.8,1],['mue','deshace los restos muertos',540,330,52,'#fff',17.1,18.8,1],['mm2','2 mm',0,1660,50,'#fff',15.4,18.8,1],
 ['cal','calor + humedad',540,250,80,'#fff',19.2,21.0,1],['rep','su parte para reproducirse',540,250,66,'#ffe45c',21.9,23.75,1],['mm1','1 cm',0,1660,50,'#fff',21.0,23.8,1],
 ['hue','«huevito»',540,250,84,'#fff',24.4,25.45,1],['cam','campana',540,250,84,'#fff',26.1,26.95,1],['esp','esporas blancas',540,190,80,'#fff',27.25,28.6,1],['um1','10 µm',0,1660,50,'#fff',27.5,28.8,1],
 ['tox','se considera tóxico',540,250,80,'#ffb09a',31.85,33.3,1],['mal','comerlo puede caer muy mal',540,220,66,'#fff',33.75,35.7,1],['est','corte del estómago · esquema',540,1775,46,G,33.75,35.7,1],
 ['nin','¿niños o mascotas?',540,215,76,'#fff',36.05,37.25,1],['qui','quítalo',540,215,96,'#ffe45c',37.35,38.35,1],
 ['mun','Múnich, 2005',540,240,88,'#fff',38.7,40.95,1],['ext','el alcohol le saca el color',540,240,68,'#ffe45c',41.45,43.1,1],
 ['pig','dos pigmentos raros',540,200,76,'#fff',43.45,45.2,1],['bir','birnbauminas',540,200,92,'#ffe45c',45.45,46.6,1],['ba','A',150,690,80,'#fff',44.2,46.6,1],['bb','B',150,1440,80,'#fff',44.4,46.6,1],['e1','esquema, no a escala',540,1775,46,G,43.6,46.6,1],
 ['noc','1 noche, papel negro',540,230,76,'#fff',48.45,50.2,1],['dib','dibujo de sus esporas',540,230,76,'#fff',50.75,52.3,1],
 ['sig','el micelio sigue abajo',540,230,76,'#fff6d0',54.3,55.65,1],['fun','fungicidas: casi no sirven',540,230,70,'#fff',55.95,57.75,1],
 ['rec','recicla su tierra',540,230,84,'#ffe45c',61.9,63.75,1]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=/^(um|cm|mm)/.test(k)?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_biologia.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,64.0,67.4,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=290 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1370,64.7,65.65,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
