// Textos que van impresos dentro de la escena (etiqueta del frasco sin marca y letrero): blanco = tinta
import { createRequire } from 'module'; import fs from 'fs'; const require = createRequire(import.meta.url); const { chromium } = require('playwright');
const f=n=>fs.readFileSync(`../../motor/cine3d/tipografias/${n}.ttf`).toString('base64');const b=await chromium.launch();const p=await b.newPage();
const css=`@font-face{font-family:Archivo;src:url(data:font/ttf;base64,${f('Archivo')});font-weight:100 900}body{margin:0;background:#000;color:#fff;font-family:Archivo;text-align:center}`;
for(const [k,w,h,t] of [['eti',1024,512,`<div style="padding-top:58px;font:900 138px/1 Archivo;letter-spacing:.01em">SUERO</div><div style="font:900 70px/1.15 Archivo">ANTIALACRÁN</div><div style="font:600 40px/1.5 Archivo">de caballo </div>`],['cen',1408,296,`<div style="font:800 142px/290px Archivo;letter-spacing:.02em">CENTRO DE SALUD</div>`]]){await p.setViewportSize({width:w,height:h});await p.setContent(`<style>${css}</style>${t}`);await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(80);await p.screenshot({path:`rot/${k}.png`});}
await b.close();
