// MODO CINE (22 nov 2026) — capa de estilo que se carga DESPUÉS de todos los kits (kit-robert, fungi-kit…) y antes del .jsx del shot.
// Por qué existe: la comparación con 1Cell1Life / 1Bit1Pixel (mismos ganchos y duración que nosotros,
// mediana de 126 mil vistas por Short contra ~800 nuestras) mostró que la diferencia está en la imagen:
// ellos usan fondo oscuro continuo, un solo punto de atención, casi nada de texto y nadie tapando la escena.
// Esta capa cambia eso de raíz sin tocar la voz ni los tiempos:
//   1. Todos los fondos pasan a oscuro, con un tinte leve del color de marca de la escena.
//   2. Subtítulo chico, sin caja, debajo del sujeto (ya no tapa el dibujo).
//   3. Robert sale solo en la tarjeta de cierre (el sticker tapaba ~30 % del tiempo el punto de atención).
//   4. Tarjetas y chips de papel pasan a vidrio oscuro; contornos negros pasan a línea clara.
// Para apagarla en un shot: quitar ./cine.jsx de la línea <x-import> de su .dc.html.

const CINE = { fondo: '#0a0f1c', borde: '#070a12', linea: '#dfe7ff', texto: '#f3f6ff', acento: '#ffd166' };
// Interruptores (22 nov 2026, tras revisar tres videos de la referencia cuadro por cuadro: no llevan subtítulo quemado ni
// logo durante el video, y sus trazos tienen un resplandor suave). Cambiar aquí afecta a todos los shots al re-renderizar.
const CINE_OPC = { subtitulos: false, logo: true, resplandor: true, volumen: true };
const CINE_ENC = { max: 1.7, ancho: 0.93, alto: 0.72, centroY: 0.47, bajar: 0.17 };
// Referencia 22 nov 2026 (6 videos revisados segundo a segundo: 1Cell1Life óvulo/zinc, barba/calvicie, piojo; 1Bit1Pixel vida en
// semanas, ir a 120, granjero): paleta apagada, etiquetas de texto chico monoespaciado con borde fino, números grandes blancos con
// una línea chica abajo y la barra de escala siempre abajo a la izquierda.
const CINE_REF = { saturacion: 0.9, escalaX: 96, escalaY: 1500 };
const CINE_VOL = { suave: 10, relieve: 7, filo: 2, filoFuerza: 0.6, halo: 12, haloFuerza: 0.32 };
const CINE_SEG = 96;   // zona segura a cada lado: un celular alargado recorta ~97 px por lado al llenar la pantalla
const CINE_TINTA = '#10172a';

function cineMix(a, b, t) {
  const p = (h) => [1, 3, 5].map((i) => parseInt(h.slice(i, i + 2), 16));
  if (!/^#[0-9a-f]{6}$/i.test(a) || !/^#[0-9a-f]{6}$/i.test(b)) return b;
  const A = p(a), B = p(b);
  return '#' + A.map((v, i) => Math.round(v + (B[i] - v) * t).toString(16).padStart(2, '0')).join('');
}

// Los contornos del kit usan KC.ink (negro). Sobre fondo oscuro se pierden: pasan a línea clara.
KC.ink = CINE.linea;
KC.paper = '#131b2e';

// Fondo oscuro con motas que flotan despacio: ninguna escena se queda sin movimiento (como en la referencia).
// Escenas de «Pregunta» (el re-gancho de ~2 s): en casi todos los shots eran una lámina (un signo de interrogación sobre
// un fondo vacío). Ahora la escena anterior se queda en pantalla, atenuada bajo un velo, y la pregunta va encima:
// el sujeto del video nunca desaparece. CineCtx le avisa al fondo que debe ser velo y no fondo opaco.
const CineCtx = React.createContext({ velo: false, a: null });

function FondoMarca({ color = '#1b2a44', patron = 'puntos', T }) {
  const ctx = React.useContext(CineCtx);
  const comp = typeof useComposition === 'function' ? useComposition() : null;
  if (ctx && ctx.velo) return cineFija(<div data-cine-fijo="1" style={{ position:'absolute', inset:0, background:'rgba(8,12,22,.46)' }}></div>, ctx.enc);
  // Disolvencia larga: el fondo de una escena nueva tarda ~1.2 s en volverse sólido, y mientras tanto la escena anterior
  // (que dura 0.9 s más) se sigue viendo detrás. Así no hay pantalla vacía mientras entra el dibujo nuevo.
  const tt = T != null && T !== 0 ? T : (comp ? comp.T : 0);
  const solido = ctx && ctx.a != null && ctx.a > 0.5 ? 0.25 + 0.75 * kprog(tt, ctx.a + 0.25, ctx.a + 1.2, kEase.suave) : 1;
  const t = T != null && T !== 0 ? T : (comp ? comp.T : 0);
  const tinte = patron === 'oscuro' ? '#18233a' : cineMix(color, CINE.fondo, 0.8);
  const seed = [...String(color)].reduce((a, ch) => a + ch.charCodeAt(0), 3);
  return cineFija(<div data-cine-fijo="1" style={{ position:'absolute', inset:0, opacity:solido, background:`radial-gradient(ellipse 90% 60% at 50% 46%, ${tinte} 0%, ${CINE.fondo} 62%, ${CINE.borde} 100%)` }}>
    <Ambiente T={t} n={26} seed={seed} color="rgba(223,231,255,.2)" tam={[3, 9]} vel={16} />
  </div>, ctx && ctx.enc);
}

// La cámara nunca está quieta (toda escena avanza al menos 10 %) y la escena previa a una «Pregunta» dura hasta que
// la pregunta termina. Vale para Escena y sus variantes de otros kits.
function cineEscena(Kit) {
  return function EscenaCine(p) {
    const comp = typeof useComposition === 'function' ? useComposition() : null;
    React.useLayoutEffect(cineSignos);
    React.useLayoutEffect(cineTinta);
    let b = p.b, velo = false, gancho = false;
    if (comp && comp.CUES) {
      const cs = Object.entries(comp.CUES).sort((x, y) => x[1] - y[1]);
      const iA = cs.findIndex((c) => Math.abs(c[1] - p.a) < 0.08), iB = cs.findIndex((c) => Math.abs(c[1] - p.b) < 0.08);
      if (iA >= 0 && /^Pregunta/i.test(cs[iA][0])) velo = true;
      if (iA >= 0 && /^Gancho/i.test(cs[iA][0])) gancho = true;
      if (!velo && iB >= 0 && /^Pregunta/i.test(cs[iB][0]) && cs[iB + 1]) b = cs[iB + 1][1];
      else if (!velo && iB >= 0 && !/^Outro/i.test(cs[iB][0])) b = p.b + 0.9;   // disolvencia larga hacia la escena que sigue
    }
    // 23 dic 2026 (Robert: «lo amplificaste tanto que perdimos detalles»): antes era 10 % y 20 % en el gancho y sacaba piezas y
    // letreros del cuadro. Ahora la cámara solo respira: 3 %, 5 % en el gancho, nunca más de 5 %.
    const zf = Math.min(0.05, Math.max(p.zoom == null ? 0.03 : p.zoom, gancho ? 0.05 : 0.03));
    // Encuadre automático: motor/kit/encuadrar.py midió, escena por escena, la caja que ocupa el dibujo; aquí se agranda
    // y se centra para que el sujeto llene el cuadro (regla del modo cine), sin que nada se salga.
    let enc = null;
    const E = window.CINE_ENCUADRE;
    if (E && !window.CINE_SIN_ENCUADRE && comp && comp.CUES) {
      let x0 = 1e9, y0 = 1e9, x1 = -1e9, y1 = -1e9, n = 0;
      Object.entries(comp.CUES).forEach(([nom, t]) => { const c = E[nom]; if (c && t >= p.a - 0.08 && t < p.b - 0.08) { x0 = Math.min(x0, c[0]); y0 = Math.min(y0, c[1]); x1 = Math.max(x1, c[2]); y1 = Math.max(y1, c[3]); n++; } });
      if (n) {
        const w = Math.max(40, x1 - x0), h = Math.max(40, y1 - y0);
        const k = Math.min(CINE_ENC.max, (KW * CINE_ENC.ancho) / (w * (1 + zf)), (KH * CINE_ENC.alto) / (h * (1 + zf)));
        const kk = k >= 1.06 ? k : 1, cx = (x0 + x1) / 2, cy = (y0 + y1) / 2;
        const dx = Math.min(0, Math.max(KW * (1 - kk), KW / 2 - kk * cx));
        // Hacia abajo sí se permite bajar el dibujo aunque no se agrande: los shots dejaban libre la franja del subtítulo
        // viejo y por eso todo quedaba en la mitad de arriba. La franja que se descubre arriba se rellena con el fondo.
        const dy = Math.min(KH * CINE_ENC.bajar, Math.max(KH * (1 - kk), KH * CINE_ENC.centroY - kk * cy));
        if (kk > 1 || dy > 24) enc = { k: kk, dx, dy: dy > 0 && dy <= 24 ? 0 : dy };
      }
    }
    // Ajuste a mano o medido (motor/kit/ajustar.mjs): window.CINE_AJUSTE = { Escena: [k, dx, dy] } encoge o mueve el dibujo de esa
    // escena para que quepa completo en la zona segura; el fondo oscuro, la escala y el logo se quedan en su lugar.
    const A = window.CINE_AJUSTE;
    if (A && !window.CINE_SIN_AJUSTE && comp && comp.CUES) {
      const c = Object.entries(comp.CUES).find(([nom, t]) => A[nom] && t >= p.a - 0.08 && t < p.b - 0.08);
      if (c) { const [k, dx = 0, dy = 0] = A[c[0]]; const e0 = enc || { k: 1, dx: 0, dy: 0 };
        enc = { k: k * e0.k, dx: k * e0.dx + KW / 2 * (1 - k) + dx, dy: k * e0.dy + KH * 0.45 * (1 - k) + dy }; }   // se suma al encuadre automático
    }
    // Los fondos planos de la escena (div inset 0 sin nada adentro) no se encogen con el dibujo: siempre cubren el cuadro.
    const esFondo = (c) => c && c.type === 'div' && c.props.style && c.props.style.inset === 0 && (c.props.style.background || c.props.style.backgroundColor) && !React.Children.count(c.props.children);
    const ninos = React.Children.map(p.children, (c) => (esFondo(c) ? cineFija(React.cloneElement(c, { 'data-cine-fijo': '1' }), enc) : c));
    const hijos = enc ? <React.Fragment><div style={{ position:'absolute', left:0, top:0, width:KW, height:KH, transform:`translate(${enc.dx}px,${enc.dy}px) scale(${enc.k})`, transformOrigin:'0 0' }}>{ninos}</div></React.Fragment> : ninos;
    // El `fondo` de color de la Escena se veía como un destello saturado al entrar (durante la disolvencia): pasa a su versión oscura.
    const fondo = (typeof p.fondo === 'string' && /^#[0-9a-f]{6}$/i.test(p.fondo)) ? cineMix(p.fondo, CINE.fondo, 0.82) : p.fondo;
    if (comp && comp.CUES) (window.CINE_ESCS = window.CINE_ESCS || {})[p.a] = { a: p.a, b: p.b, cues: Object.entries(comp.CUES).filter(([, t]) => t >= p.a - 0.08 && t < p.b - 0.08).map((c) => c[0]) };
    const el = Kit({ ...p, b, fondo, zoom: zf, children: <div data-cine-esc={p.a} style={{ position:'absolute', inset:0 }}>{hijos}</div> });
    return el ? <CineCtx.Provider value={{ velo, a: p.a, enc }}>{el}</CineCtx.Provider> : null;
  };
}
const Escena = cineEscena(window.Escena);
const CINE_ESCENAS = { Escena };
['EscenaC', 'EscenaD', 'EscenaFundido'].forEach((n) => { if (typeof window[n] === 'function') CINE_ESCENAS[n] = cineEscena(window[n]); });

// Mundos del kit que traían cielo o fondo de color: pasan a su versión oscura.
const CINE_MUNDOS = {};
[['MundoPiel', 'fondo', '#00d2ff'], ['MundoPanMacro', 'fondo', '#ffd92e'], ['MundoSuelo', 'cielo', '#2fe6a7'], ['MundoBiorreactor', 'fondo', '#00d2ff']].forEach(([n, k, d]) => {
  const W = window[n]; if (typeof W === 'function') CINE_MUNDOS[n] = (p) => W({ ...p, [k]: cineMix((p && typeof p[k] === 'string' && /^#[0-9a-f]{6}$/i.test(p[k])) ? p[k] : d, CINE.fondo, 0.78) });
});

function Subtitulo({ T, at, until, texto, idx, color = CINE.acento, tam = 50 }) {
  if (!CINE_OPC.subtitulos) return null;
  const o = idx != null && window.SUBS && window.SUBS[idx]; if (o) { at = o.at; until = o.until; }
  if (T < at || T > until) return null;
  const out = kprog(T, until - 0.2, until, kEase.suave);
  let on = false;
  const palabras = texto.split(' ').map((w, i) => {
    let p = w; if (p.startsWith('*')) { on = true; p = p.slice(1); }
    const acc = on; if (p.includes('*')) { p = p.replace('*', ''); on = false; }
    const t0 = at + i * 0.04, e = kprog(T, t0, t0 + 0.25, kEase.sale);
    return <span key={i} style={{ display:'inline-block', opacity:e, transform:`translateY(${(1 - e) * 12}px)`, color: acc ? color : CINE.texto }}>{p}</span>;
  });
  // Va en la franja que todos los shots ya dejaban libre para el subtítulo viejo (termina en y≈1350), sin la caja.
  return <div style={{ position:'absolute', left:0, right:0, bottom:570, zIndex:47, display:'flex', justifyContent:'center', opacity:1 - out }}>
    <div style={{ maxWidth:900, display:'flex', flexWrap:'wrap', justifyContent:'center', columnGap:'0.26em', rowGap:4,
      font:`800 ${tam}px/1.16 ${KF.texto}`, textAlign:'center', textShadow:'0 2px 0 rgba(0,0,0,.9), 0 0 22px rgba(4,6,12,.95), 0 0 44px rgba(4,6,12,.9)' }}>{palabras}</div>
  </div>;
}

// Robert ya no entra durante el video: solo en la tarjeta de cierre (CierreMarca robert=…). Muchos shots lo ponen con
// <Sticker> directo (o <RobertF>), así que también se apagan.
function Robert() { return null; }
function Sticker() { return null; }
function RobertF() { return null; }

// Texto dentro de los dibujos (SVG): con KC.ink claro, una palabra sobre una pieza blanca (una etiqueta, un frasco) se
// perdería. Un contorno oscuro fino la deja legible sobre cualquier color.
if (typeof document !== 'undefined' && !document.getElementById('cine-css')) {
  const st = document.createElement('style'); st.id = 'cine-css';
  st.textContent = '[data-cine-esc] svg[width="1080"]{overflow:visible} .cine-esc div{font-size:34px !important;font-weight:800 !important} svg text{paint-order:stroke;stroke:rgba(7,10,18,.8);stroke-width:.1em;stroke-linejoin:round}'
    + (CINE_OPC.resplandor ? ' [data-om-exportable-video-with-duration-secs] svg{filter:' + (CINE_OPC.volumen ? 'url(#cine-vol)' : 'drop-shadow(0 0 7px rgba(150,195,255,.30))') + ' saturate(' + CINE_REF.saturacion + ')}' : '');
  document.head.appendChild(st);
}

// Tipografía y signos como la referencia (22 nov 2026, 2.ª revisión): los títulos y números usaban «Anton» (alta, condensada,
// con contorno y sombra dura de caricatura); la referencia usa una sans gruesa y limpia, blanca, sin contorno. Se cambia la
// fuente de títulos de TODOS los shots y se quitan contornos y sombras duras del texto HTML.
if (typeof document !== 'undefined' && !document.getElementById('cine-fuente')) {
  // 23 dic 2026: «Archivo Black» es ~45 % más ancha que la «Anton» con la que se midieron todos los letreros, y por eso nombres,
  // cifras y rótulos se salían de sus tarjetas y de la pantalla. «Titulo Cine» es Archivo igual de gruesa pero angosta.
  const lk = document.createElement('style'); lk.id = 'cine-fuente';
  const G = 'https://fonts.gstatic.com/s/archivo/v25/k3kQo8UDI-1M0wlSf';
  lk.textContent = [['dfoLnnA', 'U+0100-02BA,U+1E00-1E9F,U+2020,U+20A0-20AB'], ['dnoLg', 'U+0000-00FF,U+0131,U+0152-0153,U+02C6,U+02DA,U+02DC,U+2000-206F,U+20AC,U+2122,U+2191,U+2193,U+2212,U+2215']]
    .map(([f, u]) => `@font-face{font-family:'Titulo Cine';font-weight:880;font-stretch:74%;src:url(${G}${f}.woff2) format('woff2');unicode-range:${u}}`).join('');
  document.head.appendChild(lk);
  try { document.fonts.load("400 40px 'Titulo Cine'", 'Añ1'); } catch (e) {}
  const st2 = document.createElement('style'); st2.id = 'cine-css-texto';
  st2.textContent = '[data-om-exportable-video-with-duration-secs] div, [data-om-exportable-video-with-duration-secs] span'
    + '{-webkit-text-stroke:0 !important;text-shadow:none !important}';
  document.head.appendChild(st2);
}
if (typeof KF !== 'undefined') KF.titulo = "'Titulo Cine', 'Archivo', 'Arial Black', sans-serif";
// El «?» gigante de las escenas «Pregunta» (dibujado dentro de cada shot) se vuelve chico y blanco: la referencia no usa
// signos gigantes. Se hace después de cada cuadro, sobre lo que ya se dibujó.
function cineSignos() {
  if (typeof document === 'undefined') return;
  document.querySelectorAll('[data-om-exportable-video-with-duration-secs] text, [data-om-exportable-video-with-duration-secs] div').forEach((el) => {
    if (el.children.length || !/^[¿?]{1,2}$/.test((el.textContent || '').trim())) return;
    const fs = parseFloat(getComputedStyle(el).fontSize) || 0;
    if (fs < 150) return;
    el.style.fontSize = '150px'; el.style.fill = CINE.texto; el.style.color = CINE.texto; el.style.opacity = '0.9';
  });
}

// Volumen y línea luminosa (22 nov 2026): la referencia dibuja con sombreado y contornos que brillan; las piezas de los
// shots son rellenos planos. Este filtro se aplica a cada dibujo (SVG) completo y le da, sin tocar ningún shot:
// 1) relieve: luz desde arriba a la izquierda, calculada con la silueta y con los cambios de brillo de adentro;
// 2) brillo especular suave en los bordes que miran a la luz;
// 3) halo del color de cada pieza (no azul fijo), que es lo que hace que la línea "brille" sobre el fondo oscuro.
if (typeof document !== 'undefined' && CINE_OPC.volumen && !document.getElementById('cine-vol-svg')) {
  const d = document.createElement('div'); d.id = 'cine-vol-svg';
  d.style.cssText = 'position:absolute;width:0;height:0;overflow:hidden';
  // 23 dic 2026: el relieve se calculaba con el BRILLO interior de cada pieza y emborronaba letras, dedos y líneas finas. Ahora
  // sale solo de la SILUETA (una luz suave que redondea los bordes), lo de adentro queda intacto, y un filo claro de 2 px separa
  // la pieza del fondo oscuro, así los contornos pueden volver a ser de tinta oscura.
  d.innerHTML = '<svg width="0" height="0"><defs><filter id="cine-vol" x="-4%" y="-4%" width="108%" height="108%" color-interpolation-filters="sRGB">'
    // «cuerpo» = la silueta sin lo delgado (letras, líneas): el filo y la luz solo tocan piezas con cuerpo, las letras salen limpias
    // (con dos desenfoques y umbral en vez de feMorphology: se ve igual y el render tarda la tercera parte)
    + '<feGaussianBlur in="SourceAlpha" stdDeviation="4.5" result="b1"/><feComponentTransfer in="b1" result="flaco"><feFuncA type="linear" slope="14" intercept="-12.6"/></feComponentTransfer>'
    + '<feGaussianBlur in="flaco" stdDeviation="4.5" result="h"/><feComponentTransfer in="h" result="gordo"><feFuncA type="linear" slope="14" intercept="-0.35"/></feComponentTransfer>'
    + '<feComposite in="gordo" in2="SourceAlpha" operator="in" result="abierto"/>'
    + '<feFlood flood-color="#dfe7ff" flood-opacity="' + CINE_VOL.filoFuerza + '"/><feComposite in2="gordo" operator="in" result="filo"/>'
    + '<feDiffuseLighting in="h" surfaceScale="' + CINE_VOL.relieve + '" diffuseConstant="1.22" lighting-color="#ffffff" result="dif"><feDistantLight azimuth="232" elevation="56"/></feDiffuseLighting>'
    + '<feComposite in="dif" in2="abierto" operator="in" result="difC"/><feFlood flood-color="#ffffff" result="bl"/><feMerge result="difIn"><feMergeNode in="bl"/><feMergeNode in="difC"/></feMerge>'
    + '<feBlend in="SourceGraphic" in2="difIn" mode="multiply" result="sombra"/>'
    + '<feComposite in="sombra" in2="SourceAlpha" operator="in" result="luz"/>'
    + '<feGaussianBlur in="SourceGraphic" stdDeviation="' + CINE_VOL.halo + '" result="g"/>'
    + '<feColorMatrix in="g" type="matrix" values="1.2 0 0 0 0  0 1.2 0 0 0  0 0 1.2 0 0  0 0 0 ' + CINE_VOL.haloFuerza + ' 0" result="haloC"/>'
    + '<feMerge><feMergeNode in="haloC"/><feMergeNode in="filo"/><feMergeNode in="luz"/></feMerge>'
    + '</filter></defs></svg>';
  (document.body || document.documentElement).appendChild(d);
}

function MarcaAgua({ T, num, hasta, tema, logo }) {
  if (!CINE_OPC.logo) return null;
  logo = logo || klogo(tema);
  if (hasta != null && T >= hasta) return null;
  return <div style={{ position:'absolute', left:CINE_SEG, top:190, zIndex:50, opacity:.85 }}>
    <div style={{ background:'#fff', borderRadius:16, padding:6 }}><img src={logo} alt="La Creación del Robert" style={{ width:66, height:66, display:'block' }} /></div>
  </div>;
}

function TarjetaEstudio({ T, at, until, anio, quien, revista, x = KW / 2, y = 600 }) {
  const ref = useSeguro();
  if (!kvisible(T, at, until)) return null;
  const e = kentrada(T, at, until, 'pop');
  return <div ref={ref} style={{ position:'absolute', left:x, top:y, zIndex:43, width:'max-content', maxWidth:800, boxSizing:'border-box', transform:`translate(-50%,-50%) scale(${e.s})`, opacity:e.o,
    background:'rgba(16,23,40,.92)', border:`3px solid rgba(223,231,255,.35)`, borderRadius:26, padding:'18px 44px 22px', textAlign:'center', boxShadow:'0 24px 60px rgba(0,0,0,.6)' }}>
    <div style={{ font:`400 104px/1 ${KF.titulo}`, color:CINE.acento }}>{anio}</div>
    {quien && <div style={{ font:`800 38px/1.2 ${KF.texto}`, color:CINE.texto, marginTop:6 }}>{quien}</div>}
    {revista && <div style={{ font:`700 28px/1.25 ${KF.texto}`, color:'rgba(223,231,255,.78)', marginTop:8, fontStyle:'italic' }}>{revista}</div>}
  </div>;
}

function MitoTachado({ T, at, tacharEn, until, texto, x = KW / 2, y = 760, tam = 46 }) {
  if (!kvisible(T, at, until)) return null;
  const e = kentrada(T, at, until, 'pop'), raya = kprog(T, tacharEn, tacharEn + 0.35, kEase.sale);
  return <div style={{ position:'absolute', left:x, top:y, zIndex:42, transform:`translate(-50%,-50%) scale(${e.s}) rotate(${raya * -3}deg)`, opacity:e.o }}>
    <div style={{ position:'relative', background:'rgba(16,23,40,.9)', color:CINE.texto, border:'3px solid rgba(223,231,255,.5)', borderRadius:18, padding:'12px 30px', font:`800 ${tam}px ${KF.texto}`, whiteSpace:'nowrap', opacity:1 - raya * 0.35 }}>
      {texto}
      <div style={{ position:'absolute', left:-12, top:'50%', height:10, width:`calc(${raya * 100}% + 24px)`, background:KC.red, borderRadius:6, transform:'translateY(-50%) rotate(-4deg)' }}></div>
    </div>
  </div>;
}

// La barra de escala va abajo a la izquierda, siempre, como en 1Cell1Life (ya no hay subtítulo con el que choque).
const EscalaKit = window.Escala;
function cineEsc(el) { return el ? <div className="cine-esc" data-cine-fijo="1">{el}</div> : el; }
function cineFija(el, enc) {   // deshace el encuadre para una pieza que debe quedarse en su esquina
  return enc && el ? <div style={{ position:'absolute', left:0, top:0, width:KW, height:KH, transform:`scale(${1 / enc.k}) translate(${-enc.dx}px,${-enc.dy}px)`, transformOrigin:'0 0', pointerEvents:'none' }}>{el}</div> : el;
}
function Escala(p) {
    const enc = React.useContext(CineCtx).enc;
  return cineFija(cineEsc(EscalaKit({ ...p, z: (p.z == null ? 1 : p.z) * (enc ? enc.k : 1), x: CINE_REF.escalaX, y: CINE_REF.escalaY })), enc);
}

// Variantes de otros kits (fungi-kit, series C y D): mismo trato. Por eso cine.jsx va al final de los kits.
function FondoLunares({ color }) { return FondoMarca({ color, patron: 'puntos' }); }
const BarraKit = window.BarraEscala;
function BarraEscala(p) {
  if (!BarraKit || window.CINE_MIDIENDO) return null;
  const enc = React.useContext(CineCtx).enc, L = (p.largo == null ? 200 : p.largo) * (enc ? enc.k : 1);
  return cineFija(cineEsc(BarraKit({ ...p, largo: L, x: CINE_REF.escalaX, y: CINE_REF.escalaY })), enc);
}

// Chips, etiquetas y números grandes al estilo de la referencia (22 nov 2026).
function cineClaro(c) {   // un color de texto oscuro se vuelve claro sobre el fondo oscuro
  const m = /^#([0-9a-f]{6})$/i.exec(String(c || ''));
  if (!m) return CINE.texto;
  const n = parseInt(m[1], 16), l = 0.299 * (n >> 16) + 0.587 * ((n >> 8) & 255) + 0.114 * (n & 255);
  return l < 110 ? CINE.texto : c;
}
// Todo letrero se mide después de dibujarse y, si se sale de la zona segura, se recorre lo justo hacia adentro.
function cineEscala(el) { const p = el.offsetParent; return p && p.offsetWidth ? p.getBoundingClientRect().width / p.offsetWidth : 1; }
function cineRecorre(el, st, m) {
  el.style.translate = '0px 0px';
  const S = st.getBoundingClientRect(), f = S.width / KW, r = el.getBoundingClientRect();
  const l = (r.left - S.left) / f, d = (r.right - S.left) / f;
  if (d < 0 || l > KW) return;                       // está fuera a propósito (va a entrar o ya salió)
  // el logo vive arriba a la izquierda (x 96–176, y 190–270): ningún letrero se le encima
  const t0 = (r.top - S.top) / f, t1 = (r.bottom - S.top) / f, junto = t0 < 275 && t1 > 185 && l < 196 && d - l < KW - 196 - m;
  let c = 0;
  if (junto) c = 200 - l; else if (d - l > KW - 2 * m) c = KW / 2 - (l + d) / 2; else if (d > KW - m) c = KW - m - d; else if (l < m) c = m - l;
  if (c) el.style.translate = `${(c * f) / (cineEscala(el) || 1)}px 0px`;
}
function useSeguro(m = CINE_SEG) {
  const ref = React.useRef(null);
  React.useLayoutEffect(() => {
    const el = ref.current, st = el && el.closest('[data-om-exportable-video-with-duration-secs]');
    if (st) cineRecorre(el, st, m);
  });
  return ref;
}
function Chip({ T, at, until, texto, x = KW / 2, y = 420, color, borde = CINE.acento, tam = 40 }) {
  const ref = useSeguro();
  if (!kvisible(T, at, until)) return null;
  const e = kentrada(T, at, until, 'sube'), b = cineClaro(borde);
  return <div ref={ref} style={{ position:'absolute', left:x, top:y, zIndex:42, transform:`translate(-50%,-50%) translateY(${e.y * 0.3}px)`, opacity:e.o,
    background:'rgba(10,15,28,.82)', color:cineClaro(color || borde), border:`3px solid ${b}`, borderRadius:14, width:'max-content', maxWidth:KW - 2 * CINE_SEG,
    padding:'10px 22px 12px', font:`800 ${Math.round(kclamp(tam * 0.95, 34, 44))}px/1.2 ${KF.texto}`, textAlign:'center', boxSizing:'border-box' }}>{texto}</div>;
}
function Etiqueta({ T, at, until, x, y, texto, it = false, lado = 'der', color = CINE.texto, tam = 34 }) {
  const ref = useSeguro();
  if (!kvisible(T, at, until)) return null;
  const e = kentrada(T, at, until, 'sube');
  return <div ref={ref} style={{ position:'absolute', left:x, top:y, zIndex:41, opacity:e.o, display:'flex', alignItems:'center', gap:10, width:'max-content',
    flexDirection: lado === 'der' ? 'row' : 'row-reverse', transform:`translate(${lado === 'der' ? 0 : '-100%'}, -50%)` }}>
    <div style={{ width:56 * kprog(T, at, at + 0.4, kEase.sale), height:3, background:cineClaro(color), opacity:.8, flex:'none' }}></div>
    <div style={{ font:`800 ${Math.round(Math.max(34, tam))}px/1.1 ${KF.texto}`, fontStyle: it ? 'italic' : 'normal', color:cineClaro(color),
      whiteSpace:'nowrap', background:'rgba(8,12,22,.62)', borderRadius:10, padding:'3px 10px 5px' }}>{texto}</div>
  </div>;
}
const Etq = Etiqueta, EtqC = Etiqueta, EtqD = Etiqueta;
function NumeroGigante({ T, at, until, valor, desde = 0, dur = 0.9, dec = 0, prefijo = '', sufijo = '', etiqueta, x = KW / 2, y = 560, tam = 300 }) {
  const ref = useSeguro();
  if (!kvisible(T, at, until)) return null;
  const e = kentrada(T, at, until, 'sube'), v = klerp(desde, valor, kprog(T, at, at + dur, kEase.sale));
  return <div ref={ref} style={{ position:'absolute', left:x, top:y, zIndex:41, width:'max-content', maxWidth:KW - 2 * CINE_SEG, transform:`translate(-50%,-50%) translateY(${e.y * 0.3}px)`, opacity:e.o, textAlign:'center' }}>
    <div style={{ font:`800 ${Math.round(tam * 0.62)}px/0.95 ${KF.texto}`, color:CINE.texto, letterSpacing:'-.01em', whiteSpace:'nowrap' }}>{prefijo}{kformato(v, dec)}{sufijo}</div>
    {etiqueta && <div style={{ font:`700 38px/1.2 ${KF.texto}`, color:'rgba(236,241,255,.9)', marginTop:12 }}>{etiqueta}</div>}
  </div>;
}
const CapituloKit = window.Capitulo;
function Capitulo(p) { const y = p.y == null ? 330 : p.y; return CapituloKit({ ...p, y, x: y < 280 ? Math.max(p.x || 0, CINE_SEG + 100) : Math.max(p.x || 0, CINE_SEG) }); }

function Medidor({ T, at, until, valor, etiqueta, texto, x = CINE_SEG, y = 450, ancho = 888, color = KC.mint }) {
  if (!kvisible(T, at, until)) return null;
  const e = kentrada(T, at, until, 'sube'), v = kclamp(typeof valor === 'function' ? valor(T) : valor, 0, 1);
  const w = Math.min(ancho, KW - 2 * CINE_SEG), X = kclamp(x, CINE_SEG, KW - CINE_SEG - w);
  return <div style={{ position:'absolute', left:X, top:y, width:w, zIndex:42, opacity:e.o, transform:`translateY(${e.y * 0.5}px)` }}>
    <div style={{ display:'flex', justifyContent:'space-between', gap:20, font:`800 ${w < 420 ? 30 : 36}px/1.15 ${KF.texto}`, color:CINE.texto, marginBottom:12 }}>
      <span>{etiqueta}</span><span style={{ color:cineClaro(color), textAlign:'right' }}>{texto ? texto(v) : Math.round(v * 100) + ' %'}</span>
    </div>
    <div style={{ height:34, borderRadius:17, background:'rgba(0,0,0,.55)', border:`3px solid ${CINE.linea}`, overflow:'hidden' }}>
      <div style={{ width:`${v * 100}%`, height:'100%', background:color }}></div>
    </div>
  </div>;
}

// Cierre (23 dic 2026): con la letra nueva el nombre del canal medía 1070 px de 1080 y el celular lo cortaba. Va en dos líneas,
// dentro de la zona segura, y Robert al centro, donde ningún celular ni botón de la app lo corta.
function CierreMarca({ T, at, frase = 'Sígueme para más ciencia', usuario = '@lacreaciondelrobert', tema, logo, robert }) {
  logo = logo || klogo(tema);
  if (T < at) return null;
  const osc = kprog(T, at, at + 0.7, kEase.suave), s = klerp(0.5, 1, kprog(T, at + 0.2, at + 0.8, kEase.rebote)), t2 = kprog(T, at + 0.6, at + 1.1, kEase.sale);
  return <div style={{ position:'absolute', inset:0, zIndex:60, background:`rgba(8,9,12,${0.86 * osc})` }}>
    <div style={{ position:'absolute', left:0, right:0, top:300, display:'flex', flexDirection:'column', alignItems:'center', gap:34 }}>
      <div style={{ background:'#fff', borderRadius:44, padding:22, transform:`scale(${s})`, opacity:osc, boxShadow:'0 30px 70px rgba(0,0,0,.6)' }}>
        <img src={logo} alt="" style={{ width:240, height:240, display:'block' }} />
      </div>
      <div style={{ opacity:t2, transform:`translateY(${(1 - t2) * 30}px)`, textAlign:'center' }}>
        <div style={{ font:`400 124px/1.02 ${KF.titulo}`, color:CINE.texto }}>La Creación<br />del Robert</div>
        <div style={{ font:`800 46px/1.2 ${KF.texto}`, color:CINE.acento, marginTop:26 }}>{frase}</div>
        <div style={{ font:`700 36px/1.2 ${KF.mono}`, color:'rgba(246,243,236,.85)', marginTop:12 }}>{usuario}</div>
      </div>
    </div>
    {robert && <img src={robert} alt="" style={{ position:'absolute', left:KW / 2 - 290, bottom:-30, width:580, opacity:osc,
      transform:`translateY(${(1 - kprog(T, at + 0.3, at + 0.9, kEase.rebote)) * 700}px)`, filter:'drop-shadow(0 22px 34px rgba(0,0,0,.55))' }} />}
  </div>;
}

// TINTA (23 dic 2026). El modo cine volvió blanca toda la tinta negra (KC.ink) para que no se perdiera en el fondo oscuro, y con eso
// se borraron los detalles dibujados ENCIMA de piezas claras: dedos, ojos, uñas, letras negras sobre papel blanco. Ahora cada trazo
// de tinta se decide según lo que tiene debajo: sobre una pieza clara (o como contorno de una pieza de color) es oscuro, como en el
// dibujo original; suelto sobre el fondo oscuro sigue siendo claro. A los textos se les cuida el contraste igual.
const cineLumCache = {};
function cineLum(c) {   // brillo 0–1 de un color CSS o de un degradado; null si no pinta
  if (!c || c === 'none' || c === 'transparent') return null;
  if (c in cineLumCache) return cineLumCache[c];
  let v = null;
  const u = /url\(["']?#([^"')]+)/.exec(c);
  if (u) {
    const g = document.getElementById(u[1]), st = g ? [...g.querySelectorAll('stop')] : [];
    const ls = st.map((x) => { const q = getComputedStyle(x); return +q.stopOpacity < 0.35 ? null : cineLum(q.stopColor); }).filter((x) => x != null);
    return ls.length ? ls.reduce((a, b) => a + b, 0) / ls.length : null;
  }
  const m = /rgba?\(([^)]+)\)/.exec(c);
  if (m) { const n = m[1].split(/[ ,/]+/).map(Number); if (n.length < 4 || n[3] > 0.45) v = (0.299 * n[0] + 0.587 * n[1] + 0.114 * n[2]) / 255; }
  return (cineLumCache[c] = v);
}
const cineTintaHecha = new WeakMap(), CINE_LEAF = 'path,circle,ellipse,rect,line,polyline,polygon,text';
const CINE_INKRGB = 'rgb(223, 231, 255)';
function cineTinta() {
  const raiz = document.querySelector('[data-om-exportable-video-with-duration-secs]'); if (!raiz) return;
  const hojas = [...raiz.querySelectorAll(CINE_LEAF)].filter((el) => !el.closest('defs,clipPath,mask,pattern'));
  const info = new Array(hojas.length);
  const dato = (j) => {   // qué pinta la hoja j (se calcula una vez por cuadro y solo si hace falta)
    if (info[j] !== undefined) return info[j];
    const h = hojas[j]; if (h.tagName === 'text') return (info[j] = null);
    const q = getComputedStyle(h);
    const lf = +q.fillOpacity * +q.opacity > 0.45 && h.tagName !== 'line' ? cineLum(q.fill) : null, ls = parseFloat(q.strokeWidth) >= 14 ? cineLum(q.stroke) : null;
    return (info[j] = lf == null && ls == null ? null : { lf, ls, r: h.getBoundingClientRect() });
  };
  const escDe = hojas.map((h) => h.closest('[data-cine-esc]'));   // durante una disolvencia, lo de la otra escena no cuenta
  const debajo = (i, px, py, esc = escDe[i]) => {   // brillo de la última pieza opaca dibujada antes que i y que contiene el punto
    for (let j = i - 1; j >= 0; j--) {
      if (escDe[j] !== esc) continue; const c = dato(j); if (!c || px < c.r.left - 1 || px > c.r.right + 1 || py < c.r.top - 1 || py > c.r.bottom + 1) continue;
      try { const q = new DOMPoint(px, py).matrixTransform(hojas[j].getScreenCTM().inverse());
        if (c.lf != null && hojas[j].isPointInFill(q)) return c.lf; if (c.ls != null && hojas[j].isPointInStroke(q)) return c.ls; } catch (e) {}
    }
    return null;
  };
  hojas.forEach((el, i) => {
    const clave = (el.getAttribute('fill') || '') + '|' + (el.getAttribute('stroke') || ''), previa = cineTintaHecha.get(el);
    if (previa === clave) return;
    if (previa != null) { el.style.fill = ''; el.style.stroke = ''; }
    const esTxt = el.tagName === 'text', cs = getComputedStyle(el), sInk = cs.stroke === CINE_INKRGB, fInk = cs.fill === CINE_INKRGB;
    if (!esTxt && !sInk && !fInk) { cineTintaHecha.set(el, clave); return; }
    const r = el.getBoundingClientRect(); if (r.width + r.height < 3) return;      // todavía no aparece: se decide después
    if (esTxt) {
      const L = cineLum(cs.fill), y = r.top + r.height * 0.55;
      if (L != null) {
        const Bs = [0.06, 0.28, 0.5, 0.72, 0.94].map((q) => debajo(i, r.left + r.width * q, y)), claros = Bs.filter((b) => b != null && b > 0.5).length;
        if (claros === 5) { if (L > Math.min(...Bs) - 0.42) el.style.fill = CINE_TINTA; el.style.stroke = 'none'; }
        else { if (L < 0.4) el.style.fill = CINE.texto; if (!claros && Bs.every((b) => b == null || b < 0.3)) el.style.stroke = 'none'; }
      }
    } else {
      let px = r.left + r.width / 2, py = r.top + r.height / 2;
      if (!fInk && el.getTotalLength) { try { const q = el.getPointAtLength(el.getTotalLength() * 0.5).matrixTransform(el.getScreenCTM()); px = q.x; py = q.y; } catch (e) {} }
      const own = sInk && !fInk && +cs.fillOpacity > 0.45 ? cineLum(cs.fill) : null, B = own != null ? null : debajo(i, px, py);
      const cf = own != null && own <= 0.2 ? cs.fill.match(/\d+/g) : null, calido = cf && +cf[0] > +cf[2] + 8;   // pelo, tierra, madera, boca: oscuros cálidos, con contorno oscuro (el azul noche de las tarjetas conserva su borde claro)
      if (sInk && (calido || own != null ? calido || own > 0.2 : B != null && B > 0.34)) el.style.stroke = CINE_TINTA;
      if (fInk && B != null && B > 0.34) el.style.fill = CINE_TINTA;
    }
    cineTintaHecha.set(el, clave);
  });
  // Tamaño mínimo en celular: una letra de menos de 27 px se agranda hasta 1.35 veces.
  const minimo = (el, cs, esc) => { const fs = parseFloat(cs.fontSize), ef = fs * esc; if (ef > 4 && ef < 27) el.style.fontSize = (fs * Math.min(1.35, 30 / ef)).toFixed(1) + 'px'; };
  hojas.forEach((el) => { if (el.tagName !== 'text' || el.dataset.cineMin) return; const r = el.getBoundingClientRect(); if (r.width < 8) return; const m = el.getScreenCTM(); if (!m) return;
    let o = 1; for (let q = el; q && q !== raiz; q = q.parentElement) o *= +getComputedStyle(q).opacity; if (o < 0.95) return;   // ya terminó de entrar (su escala es la final)
    el.dataset.cineMin = 1; minimo(el, getComputedStyle(el), Math.hypot(m.a, m.b)); });
  // Letras sueltas en HTML (tarjetas, notas) que quedaron oscuro sobre oscuro o claro sobre claro.
  raiz.querySelectorAll('div,span').forEach((el) => {
    if (el.dataset.cineSeg) { cineRecorre(el, raiz, CINE_SEG - 26); return; }
    if (cineTintaHecha.has(el) && cineTintaHecha.get(el) === el.style.color) return;
    if (![...el.childNodes].some((n) => n.nodeType === 3 && n.nodeValue.trim())) return;
    { const c = getComputedStyle(el); if (c.position === 'absolute' && c.whiteSpace === 'nowrap' && !el.closest('[data-cine-fijo]')) { el.dataset.cineSeg = 1; cineRecorre(el, raiz, CINE_SEG - 26); }
      if (!el.closest('[data-cine-fijo]')) minimo(el, c, 1); }
    const L = cineLum(getComputedStyle(el).color); if (L == null) return;
    let B = null, img = false;
    for (let q = el; q && q !== raiz && B == null; q = q.parentElement) { const c = getComputedStyle(q); if (c.backgroundImage !== 'none' && q !== el.closest('[data-cine-fondo]')) { img = !q.dataset.cineFijo && !/radial-gradient\(90% 60%/.test(c.backgroundImage); if (img) break; } B = cineLum(c.backgroundColor); }
    if (!img) {
      if (B == null) { const r = el.getBoundingClientRect(); if (r.width < 2) return; B = debajo(hojas.length, r.left + r.width / 2, r.top + r.height / 2, el.closest('[data-cine-esc]')); if (B == null) B = 0.06; }
      if (L < 0.3 && B < 0.3) el.style.color = CINE.texto; else if (L > 0.72 && B > 0.72) el.style.color = CINE_TINTA;
    }
    cineTintaHecha.set(el, el.style.color);
  });
}

Object.assign(window, { Chip, Etiqueta, Etq, EtqC, EtqD, NumeroGigante, Capitulo, Medidor, CierreMarca, CINE_REF, CINE_SEG, useSeguro, cineTinta });
Object.assign(window, CINE_ESCENAS, CINE_MUNDOS, { CINE, CINE_OPC, cineMix, CineCtx, FondoMarca, FondoLunares, Sticker, RobertF, Subtitulo, Robert, MarcaAgua, TarjetaEstudio, MitoTachado, Escala, BarraEscala });
