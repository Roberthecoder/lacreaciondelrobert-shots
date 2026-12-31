import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const Y='#ffe45c',W='#fff',C='#ffe9b8';
// clave, texto (html), x centro, y, tamaño, color, t0, t1
const L=[
 ['nom','no es mugre',540,215,92,W,1.3,2.5],['moh','es moho',540,215,104,Y,2.7,3.95],['jab','algunos comen restos de jabón',540,215,62,W,4.2,5.4],
 ['esp','esporas en el aire',540,215,80,W,5.8,7.45],['esp2','agrandadas para verlas',540,1790,46,W,5.9,7.7],
 ['sec','seca',290,1240,66,W,8.35,10.1],['moj','mojada',800,1240,66,Y,9.2,10.1],['agu','sin agua, no crecen',540,215,82,Y,8.5,10.1],['um','10 µm',0,1655,50,W,8.35,10.1],
 ['n113','113 muestras de baños',540,205,74,Y,11.55,14.05],['pai','Países Bajos · Alemania · Austria',540,300,48,W,12.55,14.05],['est','estudio de 2010 · cultivos ilustrados',540,1790,46,W,11.7,14.05],
 ['cul','el más frecuente en cultivo directo',540,205,54,W,14.5,15.95],
 ['cla','<i>Cladosporium</i>',540,205,86,Y,16.15,17.5],['um2','10 µm',0,1655,50,W,15.8,17.5],
 ['ros','¿y la mancha rosa?',540,215,80,W,17.75,19.4],['bac','bacteria, no hongo',540,205,80,W,20.6,23.1],['ser','<i>Serratia marcescens</i>',540,303,58,Y,21.55,23.1],['um3','2 µm',0,1655,50,W,20.5,23.1],
 ['tox','¿el «moho negro tóxico»?',540,215,68,W,23.6,25.6],
 ['sta','<i>Stachybotrys chartarum</i>',540,205,62,Y,25.85,27.65],['um4','10 µm',0,1655,50,W,25.9,27.65],
 ['tab','tablaroca siempre mojada',540,215,68,W,28.2,30.6],
 ['cdc','CDC: ningún análisis lo liga<br>con un síntoma concreto',540,255,56,W,32.0,34.45],
 ['igu','todo moho se trata igual',540,215,72,Y,34.85,36.35],
 ['ale','alergia, si eres sensible',540,215,70,W,37.55,39.1],['asm','ataque de asma, si tienes<br>asma y alergia al moho',540,255,60,W,39.75,41.7],['esq','esquema, no a escala',540,1790,46,W,36.6,41.7],
 ['osa','Osaka, Japón · 2010',540,205,74,W,42.4,44.3],['jch','con jabón y champú',540,215,74,Y,44.95,46.25],['jse','en seco',540,215,86,W,46.6,47.75],['esq2','cultivos ilustrados',540,1790,46,W,43.0,47.7],
 ['ext','extractor',540,215,88,W,49.2,49.8],['ven','o ventana al bañarte',540,215,76,W,49.95,50.9],['hum','humedad: menos de 50 %',540,215,72,Y,51.3,53.1],
 ['mue','muerto, aún puede dar alergia',540,215,62,W,54.9,57.0],['qui','quítalo, no solo lo mates',540,215,70,Y,57.5,59.0],
 ['avi','un aviso: sobra agua',540,215,78,Y,62.2,63.95]];
const b=await chromium.launch({executablePath:'/opt/pw-browsers/chromium'}).catch(()=>chromium.launch());const p=await b.newPage({viewport:{width:1500,height:1500}});
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}@font-face{font-family:Anton;src:url(data:font/ttf;base64,${f('Anton')})}`;
const out=[];const shot=async(k,html)=>{await p.setContent(`<style>${css}body{margin:0;background:transparent}</style><div id=a style="display:inline-block;padding:26px">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(60);const e=await p.$('#a');const r=await e.boundingBox();await e.screenshot({path:`rot/${k}.png`,omitBackground:true});return[Math.ceil(r.width),Math.ceil(r.height)];};
for(const [k,t,x,y,s,c,t0,t1] of L){const [w,h]=await shot(k,`<div style="background:rgba(8,12,18,.74);border-radius:18px;padding:.10em .38em .14em;text-align:center;font:700 ${s}px/1.15 Archivo;color:${c};letter-spacing:-.01em;white-space:nowrap;text-shadow:0 2px 18px rgba(0,0,0,.75),0 0 6px rgba(0,0,0,.6),0 1px 3px rgba(0,0,0,.6)">${t}</div>`);const X=/^um/.test(k)?52:Math.max(6,Math.min(1074-w,Math.round(x-w/2)));out.push([k,X,Math.round(y-h/2),t0,t1,.25,.25,1]);if(X+w>1080||w>1080)console.log('ANCHO',k,X,w);}
// texturas en gris
const tex=async(k,w,h,html)=>{await p.setContent(`<style>${css}body{margin:0;background:#000}</style><div id=a style="position:relative;overflow:hidden;width:${w}px;height:${h}px;color:#fff;background:#000">${html}</div>`);await p.evaluate(()=>document.fonts.ready);await (await p.$('#a')).screenshot({path:`rot/${k}.png`});};
{let h='';for(let k=0;k<=20;k++){const f=k/20,a=(1-f)*4.36-.61,R=k%2?196:190,x=256+216*Math.cos(a),y=256-216*Math.sin(a);h+=`<div style="position:absolute;left:${x-2.5}px;top:${y-14}px;width:5px;height:28px;background:#fff;transform:rotate(${Math.PI/2-a}rad)"></div>`;if(k%4==0){const X=256+112*Math.cos(a),Y2=256-112*Math.sin(a);h+=`<div style="position:absolute;left:${X-50}px;top:${Y2-24}px;width:100px;text-align:center;font:700 42px/48px Archivo">${k*5}</div>`;}}
await tex('dial',512,512,h+`<div style="position:absolute;left:156px;top:356px;width:200px;text-align:center;font:700 40px/1.05 Archivo">humedad<br>%</div>`);}
await tex('hoja',1056,896,`<div style="position:absolute;left:80px;top:80px;font:800 88px Archivo">ANÁLISIS</div><div style="position:absolute;left:80px;top:196px;width:896px;height:7px;background:#fff"></div><div style="position:absolute;left:80px;top:240px;font:600 56px/1.3 Archivo">Moho: <i>Stachybotrys chartarum</i></div><div style="position:absolute;left:80px;top:370px;font:600 56px/1.3 Archivo">¿Causó este síntoma?</div><div style="position:absolute;left:80px;top:490px;width:880px;height:190px;border:6px solid #fff;box-sizing:border-box;display:flex;align-items:center;justify-content:center;font:800 60px Archivo">ningún análisis lo prueba</div>`+[0,1].map(i=>`<div style="position:absolute;left:80px;top:${750+i*56}px;width:${880-i*300}px;height:5px;background:#777"></div>`).join(''));
const svg=fs.readFileSync('fuente/logo_biologia.svg').toString('base64');
{const [w]=await shot('logo',`<div style="width:900px;text-align:center"><div style="display:inline-block;background:#fff;border-radius:44px;padding:20px"><img width=210 height=210 style="display:block" src="data:image/svg+xml;base64,${svg}"></div><div style="font:400 112px/1.02 Anton;color:#fff;margin-top:30px;text-shadow:0 4px 24px rgba(0,0,0,.5)">La Creación<br>del Robert</div><div style="font:700 38px Archivo;color:#fff;opacity:.9;margin-top:20px">@lacreaciondelrobert</div></div>`);out.push(['logo',Math.round(540-w/2),250,64.3,67.9,.45,.1,1]);}
{const png=fs.readFileSync('fuente/robert.png').toString('base64');const [w]=await shot('robert',`<img height=290 style="display:block;-webkit-mask-image:linear-gradient(#000 74%,transparent 98%)" src="data:image/png;base64,${png}">`);out.push(['robert',Math.round(540-w/2),1370,65.05,66.0,.12,.14,2]);}
await b.close();fs.writeFileSync('rot/lista.json',JSON.stringify(out));
