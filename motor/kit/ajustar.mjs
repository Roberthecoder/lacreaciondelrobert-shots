// ajustar.mjs — mide cada escena de un shot y la encoge o la mueve lo justo para que nada quede cortado en el celular.
// Uso: node motor/kit/ajustar.mjs shots/<clave> [--seco]
// Escribe window.CINE_AJUSTE = { Escena: [k, dx, dy] } en los .dc.html narrados (lo aplica cine.jsx). Lista lo que no puede arreglar solo.
import fs from 'node:fs'; import path from 'node:path'; import { abrir } from './inspeccionar.mjs';
const seco = process.argv.includes('--seco');
for (const dir of process.argv.slice(2).filter((a) => !a.startsWith('--'))) {
  const cfg = JSON.parse(fs.readFileSync(path.join(dir, 'narracion.json'), 'utf8')), a = await abrir(dir, cfg.salida), p = a.p;
  await p.evaluate(() => { window.CINE_SIN_AJUSTE = true; });
  // el video avanza en segundos reales (dur) y las escenas se declaran en segundos de guion (nat): aquí se convierten
  const os = await p.evaluate(() => JSON.parse(window.OM_SCENES)); let c0 = 0, r0 = 0;
  const tr = os.map((s) => { const x = { c: c0, r: r0, n: s.nat || s.dur, d: s.dur }; c0 += x.n; r0 += x.d; return x; });
  const real = (c) => { const x = tr.findLast((q) => c >= q.c - 1e-6) || tr[0]; return x.r + (Math.min(c - x.c, x.n) / x.n) * x.d; };
  const dur = await p.evaluate(() => JSON.parse(window.OM_SCENES).reduce((s, x) => s + x.dur, 0));
  for (let t = 0.3; t < dur; t += 1.3) await a.ir(t);
  const escs = Object.values(await p.evaluate(() => window.CINE_ESCS || {})).sort((x, y) => x.a - y.a), aj = {}, avisos = [];
  for (const e of escs) {
    const ts = [0.22, 0.4, 0.58, 0.76, 0.95].map((f) => e.a + 0.2 + (e.b - e.a - 0.3) * f), ms = [];
    for (const t of ts) { await a.ir(real(t)); ms.push(await p.evaluate((ea) => {
      const R = document.querySelector('[data-om-exportable-video-with-duration-secs]'), S = R.getBoundingClientRect(), f = S.width / 1080;
      const E = [...R.querySelectorAll('[data-cine-esc]')].find((x) => Math.abs(+x.dataset.cineEsc - ea) < 0.001); if (!E) return null;
      const op = (el) => { let o = 1; for (let q = el; q && q !== E; q = q.parentElement) o *= +getComputedStyle(q).opacity; return o; };
      let izq = 0, der = 0, anc = [null, null], g = [1e9, -1e9], tx = [1e9, -1e9], bg = [0, 1080, 1920], hayBg = false, quien = ['', ''];
      const pon = (u, l, r, q) => { if (l < u[0]) { u[0] = l; if (u === g || u === tx) quien[0] = q; } if (r > u[1]) { u[1] = r; quien[1] = q; } };
      E.querySelectorAll('path,circle,ellipse,rect,line,polyline,polygon,text,div,span,img').forEach((el) => {
        if (el.closest('defs,clipPath,mask,pattern,[data-cine-fijo]')) return;
        const html = el instanceof HTMLElement, T = el.tagName === 'text' || (html && [...el.childNodes].some((n) => n.nodeType === 3 && n.nodeValue.trim()));
        const cH = html && !T && el.tagName !== 'IMG' ? getComputedStyle(el) : null;
        if (cH && cH.backgroundImage === 'none' && !/^rgb\(/.test(cH.backgroundColor)) return;
        const b = el.getBoundingClientRect(), l = (b.left - S.left) / f, r = (b.right - S.left) / f, to = (b.top - S.top) / f, bo = (b.bottom - S.top) / f;
        if (r < 6 || l > 1074 || bo < 0 || to > 1920 || (r - l < 46 && bo - to < 46 && !T)) return;
        const cs = getComputedStyle(el); if (!html && !T && (cs.fill === 'none' || +cs.fillOpacity < 0.2) && (cs.stroke === 'none' || +cs.strokeOpacity < 0.2)) return;
        if (cs.visibility === 'hidden' || op(el) < 0.3) return;
        let rec = el.parentElement, L = l, RR = r;                       // recortes (lupas, marcos): cuenta solo lo visible
        for (; rec && rec !== E; rec = rec.parentElement) if (rec instanceof HTMLElement && getComputedStyle(rec).overflow === 'hidden') { const k = rec.getBoundingClientRect(); L = Math.max(L, (k.left - S.left) / f); RR = Math.min(RR, (k.right - S.left) / f); }
        const cp = !html && el.closest('[clip-path]'); if (cp) { const m = /#([^)"']+)/.exec(cp.getAttribute('clip-path')), c = m && document.getElementById(m[1]); if (c && c.firstElementChild) { try { const bb = c.firstElementChild.getBBox(), M = cp.getScreenCTM(), P = [[bb.x, bb.y], [bb.x + bb.width, bb.y + bb.height]].map(([x, y]) => new DOMPoint(x, y).matrixTransform(M)); L = Math.max(L, (Math.min(P[0].x, P[1].x) - S.left) / f); RR = Math.min(RR, (Math.max(P[0].x, P[1].x) - S.left) / f); } catch {} } }
        if (RR - L < 8) return;
        if (!T && !cH && (bo - to) > 1500 && RR - L > 300 && (L < 60 || RR > 1020)) { hayBg = true; return; }   // cielo o panel de media pantalla
        const nom = T ? '«' + el.textContent.slice(0, 24) + '»' : el.tagName + ' ' + (el.getAttribute('fill') || el.getAttribute('stroke') || '');
        if (!T && (cH ? RR - L > 980 : L <= 25 && RR >= 1055)) { if (bo < 1860) return; hayBg = true; bg = [Math.min(bg[0], L), Math.max(bg[1], RR), Math.max(bg[2], bo)]; return; }   // fondo de lado a lado
        if (cH && RR - L > 700) return;
        if (!T && L < -12) izq++; if (!T && RR > 1092) der++;
        if (Math.min(RR, 1080) - Math.max(L, 0) < 0.45 * (RR - L)) return;                  // casi todo afuera: está entrando o es escenario
        // pieza grande que sale por un lado (un dedo, un brazo, una hoja): debe seguir saliendo por ahí, no mostrar su corte
        if (!T && !cH && cs.fill !== 'none' && RR - L > 280 && bo - to > 260) { if (L <= 2) { anc[0] = Math.max(anc[0] ?? -1e9, L); L = 56; } if (RR >= 1078) { anc[1] = Math.min(anc[1] ?? 1e9, RR); RR = 1024; } if (RR <= L) return; }
        if (!T) { if (L < -110) L = 56; if (RR > 1190) RR = 1024; if (RR <= L) return; }   // sale mucho del cuadro: es a propósito (rama, cable, puerta)
        pon(T ? tx : g, L, RR, nom);
      });
      if (izq >= 4 && der >= 4) { hayBg = true; bg = [0, 1080, 1920]; g = [1e9, -1e9]; }   // textura de lado a lado (tejido, células, suelo): solo cuentan los letreros
      return { anc, g, tx, bg, hayBg, quien };
    }, e.a)); }
    const ok = ms.filter(Boolean); if (!ok.length) continue;
    const seg = (v, i) => { const x = v.slice().sort((p, q) => (i ? q - p : p - q)); return x[Math.min(1, x.length - 1)]; };   // segundo más extremo: un paso fugaz no cuenta
    const G = [seg(ok.map((m) => m.g[0]), 0), seg(ok.map((m) => m.g[1]), 1)], X = [seg(ok.map((m) => m.tx[0]), 0), seg(ok.map((m) => m.tx[1]), 1)];
    const u0 = Math.min(G[0] - 56, X[0] - 88), u1 = Math.max(G[1] + 56, X[1] + 88);     // márgenes: dibujo 56, letras 88
    if (u0 >= -4 && u1 <= 1084) continue;
    let k = Math.min(1, 1080 / (u1 - u0)); const q = ok.map((m) => m.quien.join(' ↔ ')).at(-1);
    const conBg = ok.some((m) => m.hayBg), ext = ok.filter((m) => m.hayBg);
    if (k < 0.86) { avisos.push(`${e.cues[0]}@${e.a.toFixed(0)}s muy ancho (${u0.toFixed(0)}…${u1.toFixed(0)}) ${q}`); k = 0.86; }
    let dx = 0; const l = 540 + (u0 - 540) * k, r = 540 + (u1 - 540) * k; if (l < 0) dx = -l; if (r > 1080) dx = l < 0 ? (1080 - r - l) / 2 : 1080 - r;
    if (Math.abs(dx) > 45) { avisos.push(`${e.cues[0]}@${e.a.toFixed(0)}s cargado a un lado (dx ${dx.toFixed(0)}) ${q}`); dx = 45 * Math.sign(dx); }
    const aI = Math.max(...ok.map((m) => m.anc[0] ?? -1e9)), aD = Math.min(...ok.map((m) => m.anc[1] ?? 1e9));
    const lI = 540 + (aI - 540) * k + dx, lD = 540 + (aD - 540) * k + dx;
    if (aI > -1e8 && lI > 0) dx -= lI; if (aD < 1e8 && lD < 1080) { if (aI > -1e8) { avisos.push(`${e.cues[0]}@${e.a.toFixed(0)}s pieza de lado a lado (k ${k.toFixed(2)}) ${q}`); continue; } dx += 1080 - lD; }
    if (conBg) {   // hay un piso o cielo dibujado de lado a lado: solo se puede encoger hasta donde ese fondo siga cubriendo el cuadro
      const cubre = ext.every((m) => 540 + (m.bg[0] - 540) * k + dx <= 0 && 540 + (m.bg[1] - 540) * k + dx >= 1080 && 864 + (m.bg[2] - 864) * k >= (m.bg[2] >= 1919 ? 1919 : 0));
      if (!cubre) { avisos.push(`${e.cues[0]}@${e.a.toFixed(0)}s fondo de lado a lado, a mano (k ${k.toFixed(2)} dx ${dx.toFixed(0)}) ${q}`); continue; }
    }
    aj[e.cues[0]] = [+k.toFixed(3), Math.round(dx), 0];
  }
  // ajuste.json (opcional, a mano): { "Escena": [k, dx, dy] } manda sobre lo medido; null = no tocar esa escena
  const fm = path.join(dir, 'ajuste.json'); if (fs.existsSync(fm)) for (const [e, v] of Object.entries(JSON.parse(fs.readFileSync(fm, 'utf8')))) if (v) aj[e] = v; else delete aj[e];
  await a.cerrar();
  if (!seco) for (const h of new Set([cfg.salida, cfg.dcHtml])) { const f = path.join(dir, h); if (!h || !fs.existsSync(f)) continue; let s = fs.readFileSync(f, 'utf8').replace(/\nwindow\.CINE_AJUSTE = .*?;(?=\n|<)/g, '');
    if (Object.keys(aj).length) s = s.replace(/(window\.OM_SCENES = '.*?';)/, (m) => m + `\nwindow.CINE_AJUSTE = ${JSON.stringify(aj)};`); fs.writeFileSync(f, s); }
  console.log(`${path.basename(dir)}: ${JSON.stringify(aj)}${avisos.length ? '\n   A MANO: ' + avisos.join('\n           ') : ''}${a.errs.length ? '\n   ERROR ' + [...new Set(a.errs)].join(' · ') : ''}`);
}
