// Texturas de letras (distancia al borde) y página de libro. node tipos.mjs && python3 tipos.py
import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');
const b=await chromium.launch();const p=await b.newPage({viewport:{width:768,height:3072}});
const cel=(s,ft)=>[...s].map((c,i)=>`<span style="position:absolute;left:${i*192}px;width:192px;text-align:center;top:0;line-height:256px;font:${ft}">${c}</span>`).join('');
const F="800 176px/250px Archivo",lib=(s,ft)=>`<div style="text-align:center;font:${ft};white-space:nowrap">${s}</div>`;
const filas=[cel('Rq4T',F),cel('kW7n',F),cel('X3bm',F),cel('h9Ke',F),lib('853','800 210px/250px Archivo'),lib('hidalgo',"700 172px/240px 'Liberation Serif','DejaVu Serif',serif"),lib('no soy un robot','700 100px/250px Archivo'),
 `<svg width=768 height=256><path d="M330 22 L330 206 L372 168 L400 232 L434 216 L406 154 L462 150 Z" fill="#fff"/></svg>`,...['lanza','rocín','adarga','galgo'].map(w=>lib(w,"700 172px/240px 'Liberation Serif','DejaVu Serif',serif"))];
await p.setContent(`<style>@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}body{margin:0;background:#000;color:#fff}.f{position:relative;height:256px;width:768px;overflow:hidden}</style>${filas.map(x=>`<div class=f>${x}</div>`).join('')}`);
await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(150);await p.screenshot({path:'tmp/atlas0.png'});
const T="En un lugar de la Mancha, de cuyo nombre no quiero acordarme, no ha mucho tiempo que vivía un hidalgo de los de lanza en astillero, adarga antigua, rocín flaco y galgo corredor. Una olla de algo más vaca que carnero, salpicón las más noches, duelos y quebrantos los sábados, lentejas los viernes, algún palomino de añadidura los domingos, consumían las tres partes de su hacienda. El resto della concluían sayo de velarte, calzas de velludo para las fiestas, con sus pantuflos de lo mesmo, y los días de entresemana se honraba con su vellorí de lo más fino.";
await p.setViewportSize({width:1000,height:1400});
await p.setContent(`<style>body{margin:0;background:#fff;color:#000;font:49px/68px 'Liberation Serif','DejaVu Serif',serif}#t{position:absolute;left:105px;top:150px;width:790px;text-align:justify}</style><div style="position:absolute;top:70px;width:1000px;text-align:center;font-size:34px;letter-spacing:.2em">CAPÍTULO PRIMERO</div><div id=t>${T.split(' ').map(w=>`<span class=w>${w}</span>`).join(' ')}</div>`);
const r=await p.evaluate(()=>[...document.querySelectorAll('.w')].map(e=>{const q=e.getBoundingClientRect();return[e.textContent,q.x,q.y,q.width,q.height]}));
await p.evaluate(()=>{const e=[...document.querySelectorAll('.w')].find(e=>e.textContent=='hidalgo');e.style.filter='blur(3.2px)';e.style.opacity=.75;});
await p.screenshot({path:'rot/pagina.png'});await p.setContent(`<body style="margin:0;background:#000">${r.map(q=>q[0]=='hidalgo'?'':`<div style="position:absolute;border-radius:10px;background:#fff;left:${q[1]-5}px;top:${q[2]+6}px;width:${q[3]+10}px;height:${q[4]-10}px"></div>`).join('')}`);await p.screenshot({path:'rot/cajas.png'});
console.log(r.find(q=>q[0]=='hidalgo'));await b.close();
