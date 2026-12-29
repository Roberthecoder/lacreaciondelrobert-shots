import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const G='rgba(255,255,255,.82)';
// clave, texto (html), x centro, y, tamaño, color, t0, t1
const H='#ffbe72',Z='#7cc6ff',V='#7df5a8';
const L=[
 ['tu','tú',270,235,104,H,-1,4.75],['bot','bot',815,235,104,Z,-1,4.75],
 ['per','personas: 50 a 85 %',540,200,84,H,6.3,8.35],['per2','de acierto, 2023',540,290,48,G,6.3,8.35],
 ['est','bots: estudios de 2014 a 2021',540,400,58,Z,9.5,11.7,1],
 ['pe3','personas: 50 a 85 %',540,150,68,H,13.15,14.2],['bo3','la mayoría de los bots: más de 96 %',540,1000,56,Z,12.75,14.2],
 ['uci','Universidad de California en Irvine, 2023',540,200,50,'#fff',14.8,17.4,1],['mil','1,400 personas',540,190,104,'#fff',17.75,19.3],['mil2','esquema',540,290,46,G,17.75,19.3],
 ['goo','IA de Google, 2014',540,215,76,'#fff',19.75,22.6],['nn','99.8 %',540,235,170,V,24.05,26.15],['nn2','en las letras más difíciles',540,365,52,'#fff',24.05,26.15],['es1','esquema',540,310,46,G,19.75,22.6],
 ['pq','¿para qué?',540,120,80,'#fff',26.95,28.35,1],
 ['vie','palabra de un libro viejo',540,110,60,'#fff',29.1,31.2,1],
 ['ile','la computadora no la leía',540,230,68,'#fff',34.5,36.05],
 ['cua','más de 440 millones',540,215,92,'#fff',37.75,40.1],['cua2','de palabras, hasta 2008',540,315,52,'#fff',37.75,40.1],
 ['cas','números de casas',540,130,76,'#fff',41.35,43.2,1],['cas2','experimento de Google, 2012',540,240,46,'#fff',41.6,43.2,1],
 ['dd','desde 2014',540,215,80,'#fff',43.65,45.6],['ant','antes',540,215,104,H,47.6,48.2],['dur','durante',540,215,104,H,48.25,48.83],['des','después',540,215,104,H,48.88,50.1],['es2','esquema',540,315,46,G,43.65,55.3],
 ['v3','versión 3: ni pregunta',540,215,76,'#fff',50.45,52.0],['ce','0 · bot',235,425,72,Z,53.25,55.3],['un','1 · humano',800,425,72,H,54.45,55.3],
 ['lee','lee mejor',540,215,84,Z,56.1,57.15],['por','cómo te portas',540,120,76,H,58.1,59.75,1],['es3','esquema',540,285,46,G,58.1,59.75]];
const POS=JSON.parse(fs.existsSync('rot/pos.json')?fs.readFileSync('rot/pos.json'):'{}');
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1300,height:1200}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x0,y0,s,c,t0,t1,pl] of L){let [x,y]=POS[k]||[x0,y0];const [w,h]=await shot(k,`<span style="${pl?"background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;":""}font:700 ${s}px Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</span>`);const X=k.startsWith('um')?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(w>1080)console.log('ANCHO',k,w);}
const svg=fs.readFileSync('fuente/logo_ia.svg').toString('base64');
{const [w,h]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,60.1,64,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w,h]=await shot('robert',`<img height=236 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1400,60.8,61.75,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
