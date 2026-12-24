// inspeccionar.mjs — abre un shot en el navegador, va al segundo t y corre una expresión. Uso: node inspeccionar.mjs <carpeta> <html> <t> <js>
import { chromium } from 'playwright'; import http from 'node:http'; import fs from 'node:fs'; import path from 'node:path'; import { fileURLToPath } from 'node:url';
const NM = path.join(path.dirname(fileURLToPath(import.meta.url)), '..', 'node_modules');
export async function abrir(dir, html) {
  const root = path.resolve(dir), M = { '.html':'text/html', '.js':'application/javascript', '.jsx':'application/javascript', '.svg':'image/svg+xml', '.png':'image/png', '.webp':'image/webp', '.jpg':'image/jpeg' };
  const srv = http.createServer((q, r) => { const f = path.join(root, decodeURIComponent(new URL(q.url, 'http://x').pathname));
    if (!f.startsWith(root) || !fs.existsSync(f) || fs.statSync(f).isDirectory()) { r.writeHead(404); return r.end(); } r.writeHead(200, { 'Content-Type': M[path.extname(f)] || 'application/octet-stream' }); fs.createReadStream(f).pipe(r); }).listen(0);
  const b = await chromium.launch({ channel: process.env.NAVEGADOR || undefined, executablePath: process.env.PW_CHROMIUM || undefined });
  const p = await b.newPage({ viewport: { width: 1080, height: 1990 } }); const errs = [];
  await p.route(/unpkg\.com/, (r) => { const u = r.request().url(); r.fulfill({ path: path.join(NM, u.includes('react-dom') ? 'react-dom/umd/react-dom.production.min.js' : u.includes('babel') ? '@babel/standalone/babel.min.js' : 'react/umd/react.production.min.js'), contentType: 'application/javascript' }); });
  p.on('pageerror', (e) => errs.push(e.message));
  await p.goto(`http://localhost:${srv.address().port}/${encodeURIComponent(html)}`);
  const SEL = '[data-om-exportable-video-with-duration-secs]'; await p.waitForSelector(SEL, { timeout: 40000 }); await p.evaluate(() => document.fonts.ready); await p.waitForTimeout(700);
  const ir = async (t) => { await p.evaluate(({ SEL, t }) => document.querySelector(SEL).dispatchEvent(new CustomEvent('data-om-seek-to-time-frame', { detail: { time: t, sync: true, playing: false } })), { SEL, t }); await p.waitForTimeout(40); };
  return { p, ir, errs, cerrar: async () => { await b.close(); srv.close(); } };
}
if (process.argv[1] === fileURLToPath(import.meta.url)) {
  const [, , dir, html, t, js] = process.argv, a = await abrir(dir, html); await a.ir(+t); console.log(JSON.stringify(await a.p.evaluate(js), null, 1)); if (a.errs.length) console.log(a.errs); await a.cerrar();
}
