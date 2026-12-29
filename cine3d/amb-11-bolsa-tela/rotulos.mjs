import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.9)';
// clave, texto (html), x centro, y, tamaño, color, t0, t1, placa
const L=[
 ['n71','7,100 compras',540,190,116,'#fff',.12,3.5,1],['tod','para empatarle en todo',540,190,68,'#fff',4.1,5.35,1],['pla','plástico delgado',540,190,84,'#fff',6.1,7.4,1],
 ['din','Dinamarca, 2018',540,180,92,'#fff',8.25,10.7,1],['fab','de la fábrica a la basura',540,180,70,'#fff',11.0,12.9,1],
 ['gos','<i>Gossypium hirsutum</i>',540,175,62,'#fff',13.4,15.1,1],['agu','mucha agua',540,180,92,'#fff',15.95,17.05,1],['con','y contamina',540,180,92,'#d9f7a0',17.2,18.15,1],
 ['c52','solo clima: 52 usos',540,165,88,'#fff',22.95,24.55,1],
 ['ind','15 indicadores',540,180,88,'#fff',24.95,26.2,1],['oz','un solo indicador: 7,100',540,170,72,'#fff',26.35,27.7,1],['otr','los otros: de 50 a 1,400',540,1690,64,'#fff',26.5,27.7,1],['esq','alturas intermedias: esquema',540,1790,46,G,24.95,27.7,1],
 ['cap','capa de ozono',540,180,88,'#fff',28.2,29.3,1],['cal','daño calculado, no medido',540,180,66,'#fff',29.45,30.65,1],['esq2','esquema, no a escala',540,1790,46,G,28.2,30.65,1],
 ['ru','Reino Unido, datos de 2006',540,170,68,'#fff',32.0,34.0,1],['c131','solo clima: 131 usos',540,170,86,'#fff',34.4,36.1,1],
 ['bas','basura tirada: no se midió',540,180,70,'#fff',37.1,39.3,1],
 ['jap','estudio de Japón, 2018',540,170,68,'#fff',40.2,42.1,1],['m10','10,898 m',540,180,120,'#fff',43.15,44.5,1],['fos','Fosa de las Marianas',540,180,78,'#fff',44.65,46.0,1],
 ['mej','la que ya tienes',540,170,84,'#fff',47.45,48.45,1],['reu','reúsala muchas veces',540,170,76,'#fff',48.55,50.1,1],['fin','al final, para la basura',540,170,72,'#fff',51.4,53.1,1],
 ['cas','que no se quede en casa',540,170,72,'#fff',56.6,58.2,1]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1,pl] of L){const [w,h]=await shot(k,`<span style="display:inline-block;text-align:center;line-height:1.16;${pl?"background:rgba(8,12,18,.76);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px/1.16 Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=k=='um'?52:Math.round(x-w/2);if(X<30&&k!='um'||X+w>1050)console.log('ANCHO',k,X,w);out.push([k,X,Math.round(y-h/2),t0,t1,.2,.2,1]);}
const svg=fs.readFileSync('fuente/logo_quimica.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block;transform:translateX(27px)" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,58.45,61.7,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=340 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),830,59.15,60.1,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
