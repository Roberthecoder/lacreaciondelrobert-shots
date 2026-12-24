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
  st.textContent = '[data-cine-esc] svg[width="1080"]{overflow:visible} .cine-esc div{font-size:34px !important;font-weight:800 !important;text-shadow:0 0 3px #070a12,0 0 5px #070a12,0 0 9px #070a12} svg text{paint-order:stroke;stroke:rgba(7,10,18,.8);stroke-width:.1em;stroke-linejoin:round}'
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
    + '<feComponentTransfer in="SourceAlpha" result="solido"><feFuncA type="linear" slope="2.6"/></feComponentTransfer><feGaussianBlur in="solido" stdDeviation="8" result="b1"/><feComponentTransfer in="b1" result="flaco"><feFuncA type="linear" slope="14" intercept="-12.6"/></feComponentTransfer>'
    + '<feGaussianBlur in="flaco" stdDeviation="8" result="h"/><feComponentTransfer in="h" result="gordo"><feFuncA type="linear" slope="14" intercept="-0.35"/></feComponentTransfer>'
    + '<feComposite in="gordo" in2="SourceAlpha" operator="in" result="abierto"/>'
    + '<feFlood flood-color="#dfe7ff" flood-opacity="' + CINE_VOL.filoFuerza + '"/><feComposite in2="gordo" operator="in" result="filo0"/><feComposite in="filo0" in2="solido" operator="out" result="filo"/>'
    + '<feDiffuseLighting in="h" surfaceScale="' + CINE_VOL.relieve + '" diffuseConstant="1.22" lighting-color="#ffffff" result="dif"><feDistantLight azimuth="232" elevation="56"/></feDiffuseLighting>'
    + '<feComposite in="dif" in2="abierto" operator="in" result="difC"/><feFlood flood-color="#ffffff" result="bl"/><feMerge result="difIn"><feMergeNode in="bl"/><feMergeNode in="difC"/></feMerge>'
    // producto directo (no «multiply», que mezclaba blanco en lo semitransparente y volvía grises las sombras y los fondos atenuados)
    + '<feComposite in="SourceGraphic" in2="difIn" operator="arithmetic" k1="1" k2="0" k3="0" k4="0" result="luz"/>'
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
  return <div data-cine-marca="1" style={{ position:'absolute', left:CINE_SEG, top:190, zIndex:50, opacity:.85 }}>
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
  const ref = useSeguro();
  if (!kvisible(T, at, until)) return null;
  const e = kentrada(T, at, until, 'pop'), raya = kprog(T, tacharEn, tacharEn + 0.35, kEase.sale);
  return <div ref={ref} style={{ position:'absolute', left:x, top:y, zIndex:42, transform:`translate(-50%,-50%) scale(${e.s}) rotate(${raya * -3}deg)`, opacity:e.o }}>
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
const EscalaFijaKit = window.EscalaFija;   // amb-kit: la nota de escala también respeta el borde que recorta el celular
function EscalaFija(p) { return EscalaFijaKit && !(p.o === 0) ? cineEsc(EscalaFijaKit({ ...p, x: Math.max(p.x == null ? 60 : p.x, CINE_SEG) })) : null; }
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
  const t0 = (r.top - S.top) / f, t1 = (r.bottom - S.top) / f, junto = t0 < 275 && t1 > 185 && l < 196 && d - l < KW - 196 - 70;
  let c = 0;
  if (junto) c = 200 - l; else if (d - l > KW - 2 * m) c = KW / 2 - (l + d) / 2; else if (d > KW - m) c = KW - m - d; else if (l < m) c = m - l;
  if (c) el.style.translate = `${(c * f) / (cineEscala(el) || 1)}px 0px`;
}
function useSeguro(m = CINE_SEG) {
  const ref = React.useRef(null);
  React.useLayoutEffect(() => {
    const el = ref.current, st = el && el.closest('[data-om-exportable-video-with-duration-secs]');
    if (st) { cineRecorre(el, st, m); cineSepara(el, st); }
  });
  return ref;
}
// Dos letreros nunca se enciman: el que llega después se acomoda arriba o abajo del que ya estaba (hasta 90 px) y ahí se queda.
const CINE_LETREROS = new Set();
function cineSepara(el, st) {
  const mide = (e) => { const S = st.getBoundingClientRect(), f = S.width / KW, r = e.getBoundingClientRect(), ty = /translateY\((-?[\d.]+)px\)/.exec(e.style.transform || '');
    const o = ty ? +ty[1] * (cineEscala(e) || 1) : 0; return { l: (r.left - S.left) / f, r: (r.right - S.left) / f, t: (r.top - S.top) / f - o, b: (r.bottom - S.top) / f - o }; };
  if (el._dy == null) {
    const y = mide(el); if (y.r - y.l < 4) return;
    let dy = 0;
    for (const q of [...CINE_LETREROS, ...[...st.querySelectorAll('.cine-esc > *')], ...st.querySelectorAll('[data-cine-marca]')]) {
      if (!q.isConnected) { CINE_LETREROS.delete(q); continue; }
      if (q === el || q.contains(el) || (CINE_LETREROS.has(q) && q.closest('[data-cine-esc]') !== el.closest('[data-cine-esc]'))) continue;
      const z = mide(q), a = { t: y.t + dy, b: y.b + dy };
      if (Math.min(y.r, z.r) - Math.max(y.l, z.l) < 4 || Math.min(a.b, z.b) - Math.max(a.t, z.t) < 3) continue;
      const baja = z.b + 8 - a.t, sube = z.t - 8 - a.b, d = (a.t + a.b >= z.t + z.b) ? (baja <= 90 ? baja : sube) : (-sube <= 90 ? sube : baja);
      if (Math.abs(d) <= 90) dy += d;
    }
    el._dy = Math.abs(dy) <= 130 ? dy : 0; CINE_LETREROS.add(el);
  }
  if (el._dy) { const S = st.getBoundingClientRect(), f = S.width / KW, x = parseFloat(el.style.translate) || 0; el.style.translate = `${x}px ${(el._dy * f) / (cineEscala(el) || 1)}px`; }
}
/* ---------- MANO: una mano de verdad (dorso, dedos de distinto largo, uñas) ----------
   Origen (0,0) en la muñeca; la mano sube. pose: 'abierta' | 'puno' | 'senala' | 'pinza'. brazo = largo del antebrazo. */
const CINE_POSES = {
  abierta: { d: [[[-43,-122],[-60,-196],[-66,-236]], [[-14,-132],[-18,-215],[-19,-262]], [[16,-130],[24,-208],[28,-248]], [[43,-118],[62,-172],[70,-202]]], p: [[-30,-44],[-82,-88],[-116,-142]] },
  puno: { d: [], p: [[-34,-44],[-62,-84],[-30,-104],[2,-98]], c: 4 },
  senala: { d: [[[-43,-122],[-48,-200],[-50,-248]]], p: [[-34,-44],[-62,-84],[-30,-104],[2,-98]], c: 3 },
  pinza: { d: [[[-43,-122],[-66,-182],[-102,-212]]], p: [[-30,-44],[-88,-92],[-110,-186]], c: 3 },
};
function CineMano({ x = 0, y = 0, s = 1, rot = 0, flip = false, pose = 'abierta', piel = '#f2c19b', manga, brazo = 180, anchoBrazo = 84, trazo = 8 }) {
  const P = CINE_POSES[pose] || CINE_POSES.abierta, w = [31, 32, 31, 27], suave = (q) => 'M' + q.map((a) => a.join(' ')).join(' L ');
  const palma = 'M -42 6 Q -66 -62 -56 -126 Q -52 -142 -36 -144 L 36 -142 Q 54 -138 56 -122 Q 62 -60 42 6 Z', T2 = 2 * trazo;
  const dedos = P.d.map((q, i) => [suave(q), w[i]]), pulgar = [suave(P.p), 34], n = P.c || 0;
  const nud = Array.from({ length: n }, (_, i) => { const j = 4 - n + i; return [-42 + j * 28, -132 + Math.abs(j - 1.3) * 5]; });
  const linea = { fill: 'none', strokeLinecap: 'round', strokeLinejoin: 'round' };
  const sombra = 'rgba(90,35,20,.42)';
  return <g data-cine-mano="1" transform={`translate(${x} ${y}) rotate(${rot}) scale(${flip ? -s : s} ${s})`}>
    {brazo > 0 && <path d={`M 0 0 L 0 ${brazo}`} {...linea} strokeLinecap="butt" stroke={CINE_TINTA} strokeWidth={anchoBrazo + T2} />}
    {dedos.map(([d, a], i) => <path key={i} d={d} {...linea} stroke={CINE_TINTA} strokeWidth={a + T2} />)}
    {nud.map(([a, b], i) => <circle key={'n' + i} cx={a} cy={b} r={16 + trazo} fill={CINE_TINTA} />)}
    <path d={pulgar[0]} {...linea} stroke={CINE_TINTA} strokeWidth={pulgar[1] + T2} />
    <path d={palma} fill={CINE_TINTA} stroke={CINE_TINTA} strokeWidth={T2} strokeLinejoin="round" />
    {brazo > 0 && <path d={`M 0 -6 L 0 ${brazo}`} {...linea} strokeLinecap="butt" stroke={piel} strokeWidth={anchoBrazo} />}
    <path d={palma} fill={piel} />
    {dedos.map(([d, a], i) => <path key={i} d={d} {...linea} stroke={piel} strokeWidth={a} />)}
    {nud.map(([a, b], i) => <circle key={'m' + i} cx={a} cy={b} r={16} fill={piel} />)}
    {nud.slice(0, -1).map(([a], i) => <path key={'l' + i} d={`M ${a + 14} -126 L ${a + 13} -96`} {...linea} stroke={sombra} strokeWidth={5} />)}
    {n === 0 && [-28, 1, 30].map((a, i) => <path key={'e' + i} d={`M ${a} -138 L ${a * 0.9} -112`} {...linea} stroke={sombra} strokeWidth={5} />)}
    {n > 0 && pose !== 'pinza' && <path d={pulgar[0]} {...linea} stroke={CINE_TINTA} strokeWidth={44} />}
    <path d={pulgar[0]} {...linea} stroke={piel} strokeWidth={pulgar[1]} />
    {P.d.map((q, i) => { const [a, b] = q.slice(-2), an = Math.atan2(b[1] - a[1], b[0] - a[0]) * 180 / Math.PI; return <ellipse key={'u' + i} cx={b[0]} cy={b[1]} rx={10} ry={8} fill="rgba(255,236,226,.85)" transform={`rotate(${an} ${b[0]} ${b[1]})`} />; })}
    <path d="M -30 -4 Q 0 4 30 -4" {...linea} stroke={sombra} strokeWidth={4} />
    {manga && brazo > 70 && <g><path d={`M ${-anchoBrazo / 2 - 10} 70 L ${anchoBrazo / 2 + 10} 70 L ${anchoBrazo / 2 + 14} ${brazo} L ${-anchoBrazo / 2 - 14} ${brazo} Z`} fill={manga} stroke={CINE_TINTA} strokeWidth={trazo} strokeLinejoin="round" /><path d={`M ${-anchoBrazo / 2 - 8} 92 L ${anchoBrazo / 2 + 8} 92`} stroke="rgba(0,0,0,.25)" strokeWidth={6} /></g>}
  </g>;
}
// Persona sencilla de cuerpo completo, de frente: cuello, hombros, brazos con manos, piernas y zapatos. (x, yPies) = pies; brazos 0..1 = levanta los brazos.
function CinePersona({ x = 0, yPies = 0, alto = 600, color = '#ff3d81', brazos = 0, piel = '#f0b48c', pelo = '#2b2017', pantalon = '#3f4768', cara = 'normal', trazo = 8 }) {
  const h = alto - 128, cy = -alto + 64, hom = -h + 30, cad = -h * 0.47, L = h * 0.24, T2 = 2 * trazo, o = CINE_TINTA;
  const lin = { fill: 'none', strokeLinecap: 'round', strokeLinejoin: 'round' }, a1 = (14 + brazos * 118) * Math.PI / 180, a2 = (4 + brazos * 166) * Math.PI / 180;
  const brazo = (g) => { const p = [g * 66, hom + 8], c = [p[0] + g * Math.sin(a1) * L, p[1] + Math.cos(a1) * L], m = [c[0] + g * Math.sin(a2) * L * 0.95, c[1] + Math.cos(a2) * L * 0.95]; return { p, c, m, d: `M ${p} L ${c} L ${m}`, mg: `M ${p} L ${c} L ${[c[0] + (m[0] - c[0]) * 0.62, c[1] + (m[1] - c[1]) * 0.62]}` }; };
  const B = [brazo(-1), brazo(1)], torso = `M -52 ${hom - 26} Q -92 ${hom - 20} -90 ${hom + 26} L -72 ${cad + 24} L 72 ${cad + 24} L 90 ${hom + 26} Q 92 ${hom - 20} 52 ${hom - 26} Z`;
  return <g data-cine-mano="1" transform={`translate(${x} ${yPies})`}>
    {[-1, 1].map((g) => <g key={g}><path d={`M ${g * 36} ${cad + 14} L ${g * 40} -26`} {...lin} strokeLinecap="butt" stroke={o} strokeWidth={56 + T2} /><path d={`M ${g * 36} ${cad} L ${g * 40} -22`} {...lin} strokeLinecap="butt" stroke={pantalon} strokeWidth={56} />
      <path d={`M ${g * 40 - 30} -2 L ${g * 40 - 30} -24 Q ${g * 40} -40 ${g * 40 + 30} -24 L ${g * 40 + 30} -2 Z`} fill="#f4f1ea" stroke={o} strokeWidth={trazo} strokeLinejoin="round" /></g>)}
    {B.map((b, i) => <g key={i}><path d={b.d} {...lin} stroke={o} strokeWidth={40 + T2} /><circle cx={b.m[0]} cy={b.m[1]} r={23 + trazo} fill={o} /><circle cx={b.m[0]} cy={b.m[1]} r={23} fill={piel} /><path d={b.d} {...lin} stroke={piel} strokeWidth={34} />
      <path d={b.mg} {...lin} strokeLinecap="butt" stroke={o} strokeWidth={46 + T2} /><path d={b.mg} {...lin} strokeLinecap="butt" stroke={color} strokeWidth={46} /></g>)}
    <path d={`M 0 ${cy + 40} L 0 ${hom - 12}`} stroke={o} strokeWidth={44 + T2} /><path d={`M 0 ${cy + 40} L 0 ${hom - 6}`} stroke={piel} strokeWidth={44} />
    <path d={torso} fill={color} stroke={o} strokeWidth={trazo} strokeLinejoin="round" />
    <path d={`M -28 ${hom - 27} Q 0 ${hom + 8} 28 ${hom - 27} Z`} fill={piel} stroke={o} strokeWidth={trazo * 0.7} strokeLinejoin="round" />
    {B.map((b, i) => <g key={'m' + i}><path d={b.mg} {...lin} strokeLinecap="butt" stroke={o} strokeWidth={56} opacity={0.38} /><path d={b.mg} {...lin} strokeLinecap="round" stroke={color} strokeWidth={45} /></g>)}
    {[-1, 1].map((g) => <ellipse key={g} cx={g * 58} cy={cy + 6} rx={11} ry={15} fill={piel} stroke={o} strokeWidth={trazo * 0.8} />)}
    <path d={`M -56 ${cy - 8} Q -58 ${cy - 62} 0 ${cy - 62} Q 58 ${cy - 62} 56 ${cy - 8} Q 56 ${cy + 40} 24 ${cy + 58} Q 0 ${cy + 68} -24 ${cy + 58} Q -56 ${cy + 40} -56 ${cy - 8} Z`} fill={piel} stroke={o} strokeWidth={trazo} />
    <path d={`M -60 ${cy + 2} Q -70 ${cy - 76} 4 ${cy - 76} Q 70 ${cy - 74} 60 ${cy + 2} Q 54 ${cy - 26} 34 ${cy - 34} Q -8 ${cy - 24} -40 ${cy - 34} Q -54 ${cy - 24} -60 ${cy + 2} Z`} fill={pelo} stroke={o} strokeWidth={6} strokeLinejoin="round" />
    {[-1, 1].map((g) => <g key={g}><ellipse cx={g * 21} cy={cy + 4} rx={7} ry={9} fill="#241a14" /><circle cx={g * 21 + 2} cy={cy} r={2.4} fill="#fff" /><path d={`M ${g * 12} ${cy - 13 - (cara === 'o' ? 5 : 0)} L ${g * 31} ${cy - 14 - (cara === 'o' ? 5 : 0)}`} stroke={pelo} strokeWidth={5} strokeLinecap="round" /></g>)}
    <path d={cara === 'sonrie' ? `M -18 ${cy + 28} Q 0 ${cy + 46} 18 ${cy + 28}` : cara === 'o' ? `M -8 ${cy + 34} a 8 10 0 1 0 16 0 a 8 10 0 1 0 -16 0` : `M -14 ${cy + 34} L 14 ${cy + 34}`} fill={cara === 'o' ? '#5a1f22' : 'none'} stroke={o} strokeWidth={5} strokeLinecap="round" />
  </g>;
}
// Cabeza de perfil de las piezas «cie» (mismas medidas y argumentos): cara natural, oreja, ceja, cuello completo y cuello de la camisa.
function CabezaPerfil({ x = 0, y = 0, s = 1, boca = 0, gesto = 'normal', corte = 0, pelo = '#2b2017', piel = '#f0b48c', ojo = 1, camisa = '#2f5bd8', busto = true, children }) {
  const hx = /^#(..)(..)(..)$/.exec(piel), sil = !!hx && (parseInt(hx[1], 16) + parseInt(hx[2], 16) + parseInt(hx[3], 16)) / 765 < 0.2, o = sil ? '#dfe7ff' : CINE_TINTA, L = { fill: 'none', stroke: o, strokeLinecap: 'round', strokeLinejoin: 'round' }, m = gesto === 'mueca' ? 6 : 0;
  return <g data-cine-mano="1" transform={`translate(${x} ${y}) scale(${s})`}>
    <path d="M -92 110 L -84 262 L 74 262 L 62 150 Z" fill={piel} stroke={o} strokeWidth={9} strokeLinejoin="round" />
    {busto && !sil && <path d="M -104 226 Q -10 262 82 222 L 104 262 Q 108 288 84 288 L -110 288 Q -132 288 -126 262 Z" fill={camisa} stroke={o} strokeWidth={9} strokeLinejoin="round" />}
    <path d="M -150 -40 C -150 -155 -56 -206 40 -198 C 124 -190 162 -134 162 -82 C 162 -64 168 -54 176 -38 L 202 22 C 207 34 198 41 184 43 L 177 45 C 187 58 188 66 177 74 C 188 84 186 95 173 99 C 180 124 172 158 136 163 C 96 168 52 170 14 160 C -88 158 -150 66 -150 -40 Z" fill={piel} stroke={o} strokeWidth={10} strokeLinejoin="round" />
    {corte > 0 && <g opacity={corte}>
      <path d="M -125 -40 C -125 -150 -40 -185 35 -168 C 110 -152 145 -95 140 -30 L 100 40 L -60 80 C -110 60 -125 20 -125 -40 Z" fill="#f4ecd8" stroke={o} strokeWidth={7} />
      <path d="M -105 -40 C -105 -130 -35 -158 30 -145 C 95 -132 120 -85 116 -35 L 80 25 L -55 58 C -95 42 -105 10 -105 -40 Z" fill="#f7b7c8" stroke={o} strokeWidth={5} />
    </g>}
    <path d={corte > 0 ? 'M -150 -40 C -160 -140 -60 -225 50 -200 C 120 -185 160 -140 160 -100 C 100 -130 20 -120 -40 -90 C -80 -70 -110 -60 -120 0 Z' : 'M -157 22 C -182 -124 -84 -224 40 -214 C 114 -208 158 -172 163 -122 C 114 -146 50 -136 0 -112 C -20 -98 -26 -68 -30 -38 C -56 -46 -82 -32 -86 -2 C -88 32 -96 58 -114 70 C -140 64 -152 46 -157 22 Z'} fill={pelo} stroke={o} strokeWidth={8} strokeLinejoin="round" />
    <path d="M -24 -14 C -56 -40 -88 -10 -76 26 C -68 58 -36 62 -30 36" fill={piel} stroke={o} strokeWidth={8} strokeLinecap="round" /><path d="M -42 0 C -60 4 -62 24 -50 32" {...L} strokeWidth={5} opacity={0.6} />
    {ojo > 0 && !sil && <g>{gesto === 'sonrie' || ojo < 0.4 ? <path d="M 90 -28 Q 114 -46 142 -28" {...L} strokeWidth={8} />
      : <g><path d="M 90 -34 Q 114 -62 146 -40 Q 140 -14 114 -12 Q 96 -16 90 -34 Z" fill="#fff" stroke={o} strokeWidth={6} /><circle cx={125} cy={-34} r={10.5} fill="#3b2414" /><circle cx={129} cy={-38} r={3.4} fill="#fff" /></g>}
      <path d={gesto === 'mueca' ? 'M 82 -88 Q 116 -84 152 -66' : 'M 82 -76 Q 114 -96 152 -80'} {...L} stroke={pelo} strokeWidth={12} /></g>}
    {!sil && <path d="M 168 26 q 10 2 16 -4" {...L} strokeWidth={5} />}
    {boca > 0.05 ? <path d={`M 175 ${72 + m - boca * 8} Q 126 ${68 + m - boca * 10} 130 ${82 + m + boca * 8} Q 136 ${94 + m + boca * 22} 173 ${86 + m + boca * 14} Z`} fill="#5a1f22" stroke={o} strokeWidth={6} strokeLinejoin="round" />
      : <path d={gesto === 'sonrie' ? 'M 178 70 Q 156 96 128 80' : gesto === 'mueca' ? 'M 177 80 Q 152 70 132 86' : 'M 177 74 L 134 79'} {...L} stroke={sil ? '#dfe7ff' : o} strokeWidth={7} />}
    {children}
  </g>;
}
// Brazo que se dobla (hombro → codo → muñeca) con manga y mano de verdad. pts = [hombro, codo, muñeca]; g = grosor; mano = pose de CineMano o null.
function CineBrazo({ pts, g = 70, manga = '#2f5bd8', piel = '#f0b48c', mano = 'puno', flip = false, trazo = 8, giro = 0 }) {
  const [a, b, c] = pts, an = Math.atan2(c[1] - b[1], c[0] - b[0]), q = [c[0] - Math.cos(an) * g * 0.5, c[1] - Math.sin(an) * g * 0.5], s = g / 86;
  const l = { fill: 'none', strokeLinecap: 'round', strokeLinejoin: 'round' }, d = `M ${a} L ${b} L ${q}`, px = -Math.sin(an) * g * 0.55, py = Math.cos(an) * g * 0.55;
  return <g data-cine-mano="1">
    {mano && <CineMano x={c[0]} y={c[1]} s={s} rot={an * 180 / Math.PI + 90 + giro} flip={flip} pose={mano} piel={piel} brazo={g * 0.7 / s} anchoBrazo={64} trazo={trazo / s} />}
    <path d={d} {...l} stroke={CINE_TINTA} strokeWidth={g + 2 * trazo} /><path d={d} {...l} stroke={manga} strokeWidth={g} />
    <path d={`M ${q[0] + px} ${q[1] + py} L ${q[0] - px} ${q[1] - py}`} {...l} stroke={CINE_TINTA} strokeWidth={22 + 2 * trazo} /><path d={`M ${q[0] + px} ${q[1] + py} L ${q[0] - px} ${q[1] - py}`} {...l} stroke={manga} strokeWidth={22} />
    <path d={`M ${b[0] - g * 0.24} ${b[1] - g * 0.1} q ${g * 0.2} ${g * 0.14} ${g * 0.42} 0`} {...l} stroke="rgba(0,0,0,.28)" strokeWidth={6} />
  </g>;
}
// Persona chica de busto (ícono con cara): cabeza en (0,-62) r 26, hombros de −38 a 38, base en y = 20. gesto: normal | sonrie | triste | o.
const CINE_PIELES = ['#f2c29b', '#d99a6c', '#b9764a', '#f0b48c', '#8f5a3a'], CINE_PELOS = ['#2b2017', '#1b1512', '#5a3a22', '#3a2a1e', '#20160f'];
function CineBusto({ x = 0, y = 0, s = 1, color = '#8fb6ff', piel, pelo, gesto = 'normal', largo, seed = 0, o = 1 }) {
  const t = CINE_TINTA, P = piel || CINE_PIELES[0], H = pelo || CINE_PELOS[seed % 5], L = largo == null ? seed % 2 === 1 : largo;
  const boca = { sonrie: 'M -8 -50 Q 0 -42 8 -50', triste: 'M -7 -45 Q 0 -52 7 -45', normal: 'M -6 -48 L 6 -48', o: 'M -4 -47 a 4 5 0 1 0 8 0 a 4 5 0 1 0 -8 0' }[gesto] || 'M -6 -48 L 6 -48';
  return <g data-cine-mano="1" transform={`translate(${x} ${y}) scale(${s})`} opacity={o}>
    {L && <path d="M -30 -66 Q -32 -96 0 -96 Q 32 -96 30 -66 L 33 -30 Q 20 -22 0 -22 Q -20 -22 -33 -30 Z" fill={H} stroke={t} strokeWidth={4.5} strokeLinejoin="round" />}
    <path d="M -9 -44 L -9 -22 L 9 -22 L 9 -44 Z" fill={P} stroke={t} strokeWidth={4.5} />
    <path d="M -42 20 Q -44 -14 -22 -22 L -11 -27 Q 0 -14 11 -27 L 22 -22 Q 44 -14 42 20 Z" fill={color} stroke={t} strokeWidth={4.5} strokeLinejoin="round" />
    {!L && [-1, 1].map((g) => <ellipse key={g} cx={g * 25} cy={-60} rx={5} ry={7} fill={P} stroke={t} strokeWidth={4} />)}
    <path d="M -24 -66 Q -25 -90 0 -90 Q 25 -90 24 -66 Q 24 -46 11 -38 Q 0 -32 -11 -38 Q -24 -46 -24 -66 Z" fill={P} stroke={t} strokeWidth={4.5} />
    <path d={L ? 'M -26 -60 Q -30 -94 0 -94 Q 30 -94 26 -60 Q 20 -76 4 -80 Q -12 -74 -26 -60 Z' : 'M -26 -62 Q -32 -95 2 -94 Q 32 -92 26 -62 Q 22 -76 12 -78 Q -4 -72 -18 -78 Q -24 -72 -26 -62 Z'} fill={H} stroke={t} strokeWidth={3.5} strokeLinejoin="round" />
    {[-9, 9].map((a) => <circle key={a} cx={a} cy={-61} r={3} fill="#241a14" />)}
    <path d={boca} fill={gesto === 'o' ? '#5a1f22' : 'none'} stroke={t} strokeWidth={3} strokeLinecap="round" />
  </g>;
}
// Cabeza con cara en lugar de un círculo liso: mismo centro y radio que el círculo que reemplaza.
function CineCara({ cx = 0, cy = 0, r = 26, gesto = 'normal', piel, pelo, seed = 0, largo = false }) {
  const t = CINE_TINTA, P = piel || CINE_PIELES[0], H = pelo || CINE_PELOS[seed % 5];
  const boca = { sonrie: 'M -8 12 Q 0 20 8 12', triste: 'M -7 17 Q 0 10 7 17', normal: 'M -6 14 L 6 14', o: 'M -4 15 a 4 5 0 1 0 8 0 a 4 5 0 1 0 -8 0' }[gesto];
  return <g data-cine-mano="1" transform={`translate(${cx} ${cy}) scale(${r / 26})`}>
    {largo && <path d="M -30 -4 Q -32 -34 0 -34 Q 32 -34 30 -4 L 33 30 Q 20 38 0 38 Q -20 38 -33 30 Z" fill={H} stroke={t} strokeWidth={3} strokeLinejoin="round" />}
    {!largo && [-1, 1].map((g) => <ellipse key={g} cx={g * 25} cy={2} rx={5} ry={7} fill={P} stroke={t} strokeWidth={2.6} />)}
    <path d="M -25 -4 Q -26 -28 0 -28 Q 26 -28 25 -4 Q 25 17 11 25 Q 0 30 -11 25 Q -25 17 -25 -4 Z" fill={P} stroke={t} strokeWidth={3} />
    <path d="M -26 0 Q -32 -33 2 -32 Q 32 -30 26 0 Q 22 -14 12 -16 Q -4 -10 -18 -16 Q -24 -10 -26 0 Z" fill={H} stroke={t} strokeWidth={2.6} strokeLinejoin="round" />
    {[-9, 9].map((a) => <g key={a}><ellipse cx={a} cy={1} rx={2.8} ry={3.4} fill="#241a14" /><path d={`M ${a - 5} -7 Q ${a} -9.5 ${a + 5} -7`} fill="none" stroke={H} strokeWidth={2.4} strokeLinecap="round" /></g>)}
    <path d="M 0 5 q 3 3 -1 4" fill="none" stroke={t} strokeWidth={1.6} strokeLinecap="round" opacity={0.6} />
    <path d={boca} fill={gesto === 'o' ? '#5a1f22' : 'none'} stroke={t} strokeWidth={2.4} strokeLinecap="round" />
  </g>;
}
// Mano que sostiene un celular desde atrás (se dibuja ANTES del celular). (0,0) = base del celular; ancho = medio ancho del celular.
function ManoCelular({ x = 0, y = 0, s = 1, rot = 0, ancho = 170, piel = '#f2c19b', manga = '#2f5bd8', largo = 330 }) {
  const L = { fill: 'none', strokeLinecap: 'round', strokeLinejoin: 'round' }, a = ancho;
  const dedos = [-250, -186, -122, -60].map((yy, i) => `M ${a - 70} ${yy + 34} L ${a + 12 - (i === 3 ? 6 : 0)} ${yy}`), pulgar = `M -40 130 L ${-a + 6} 10 L ${-a - 14} -120`;
  const cuerpo = `M -64 ${largo} L -66 190 Q -120 120 ${-a + 20} 20 L ${-a + 50} -200 L ${a - 60} -250 L ${a - 34} 10 Q 100 110 72 190 L 72 ${largo} Z`;
  return <g data-cine-mano="1" transform={`translate(${x} ${y}) rotate(${rot}) scale(${s})`}>
    {dedos.map((d, i) => <path key={i} d={d} {...L} stroke={CINE_TINTA} strokeWidth={70} />)}<path d={pulgar} {...L} stroke={CINE_TINTA} strokeWidth={78} />
    <path d={cuerpo} fill={piel} stroke={CINE_TINTA} strokeWidth={16} strokeLinejoin="round" />
    {dedos.map((d, i) => <path key={'p' + i} d={d} {...L} stroke={piel} strokeWidth={54} />)}<path d={pulgar} {...L} stroke={piel} strokeWidth={62} />
    <path d="M -30 60 Q -70 110 -40 160 M 20 70 Q 60 90 76 60" {...L} stroke="rgba(90,35,20,.35)" strokeWidth={6} />
    <path d={`M -86 ${largo - 90} L 92 ${largo - 90} L 100 ${largo + 60} L -94 ${largo + 60} Z`} fill={manga} stroke={CINE_TINTA} strokeWidth={8} strokeLinejoin="round" /><path d={`M -84 ${largo - 62} L 92 ${largo - 62}`} stroke="rgba(0,0,0,.25)" strokeWidth={7} />
  </g>;
}
// Cara de perfil mirando a la derecha: frente, nariz, labios, barbilla, oreja y pelo. r ≈ 210. ojo: 1 abierto, 0 cerrado; boca 0..1 abierta.
function CaraPerfil({ x = 0, y = 0, s = 1, ojo = 1, boca = 0, piel = '#f2c19b', pelo = '#3a2a1e', gesto = 0, camisa = '#2f5bd8' }) {
  const L = { fill: 'none', stroke: CINE_TINTA, strokeLinecap: 'round', strokeLinejoin: 'round' };
  return <g data-cine-mano="1" transform={`translate(${x} ${y}) scale(${s})`}>
    <path d="M -150 330 Q -140 262 -70 240 L 70 240 Q 120 262 128 330 Z" fill={camisa} stroke={CINE_TINTA} strokeWidth={9} strokeLinejoin="round" />
    <path d="M -96 110 L -92 250 Q -10 286 70 250 L 62 150 Z" fill={piel} stroke={CINE_TINTA} strokeWidth={9} strokeLinejoin="round" />
    <path d="M -170 -40 C -170 -160 -70 -212 30 -206 C 120 -200 160 -140 160 -84 C 160 -66 166 -58 176 -40 L 206 18 C 211 30 203 38 188 40 L 180 42 C 190 56 192 64 180 72 C 192 82 190 94 176 98 C 182 122 176 160 138 164 C 96 168 50 170 10 158 C -100 160 -170 70 -170 -40 Z" fill={piel} stroke={CINE_TINTA} strokeWidth={10} strokeLinejoin="round" />
    <path d="M -178 20 C -206 -130 -100 -236 30 -226 C 110 -220 158 -180 162 -126 C 110 -150 40 -140 -14 -116 C -34 -100 -40 -70 -44 -40 C -70 -46 -96 -34 -98 -4 C -100 30 -110 60 -130 70 C -158 66 -172 48 -178 20 Z" fill={pelo} stroke={CINE_TINTA} strokeWidth={8} strokeLinejoin="round" />
    <path d="M -34 -14 C -66 -40 -98 -10 -86 26 C -78 58 -46 62 -40 36" fill={piel} stroke={CINE_TINTA} strokeWidth={8} strokeLinecap="round" /><path d="M -52 0 C -70 4 -72 24 -60 32" {...L} strokeWidth={5} opacity={0.6} />
    {ojo > 0.4 ? <g><path d="M 88 -34 Q 112 -62 144 -40 Q 138 -14 112 -12 Q 94 -16 88 -34 Z" fill="#fff" stroke={CINE_TINTA} strokeWidth={6} /><circle cx={124} cy={-34} r={11} fill="#3b2414" /><circle cx={128} cy={-38} r={3.5} fill="#fff" /></g> : <path d="M 88 -30 Q 114 -10 142 -30" {...L} strokeWidth={7} />}
    <path d={`M 80 ${-76 + gesto * 12} Q 112 ${-96 - gesto * 4} 150 ${-78 - gesto * 6}`} {...L} stroke={pelo} strokeWidth={12} />
    <path d="M 172 22 q 10 2 16 -4" {...L} strokeWidth={5} />
    {boca > 0.08 ? <path d={`M 178 ${70 - boca * 8} Q 128 ${66 - boca * 10} 132 ${80 + boca * 8} Q 138 ${92 + boca * 22} 176 ${84 + boca * 14} Z`} fill="#5a1f22" stroke={CINE_TINTA} strokeWidth={6} strokeLinejoin="round" /> : <path d="M 180 72 L 134 78" {...L} strokeWidth={7} />}
  </g>;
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
  // «más de», «hasta», «litros en Guadalajara:» se leen antes del número; «especies de hongos», «la radiación normal», después
  const antes = /(:|\b(de|del|hasta|casi|unos|unas|cada|a|en|son|más|menos|solo))\s*$/i.test(etiqueta || '');
  const rot = <div style={{ font:`700 38px/1.2 ${KF.texto}`, color:'rgba(236,241,255,.9)', [antes ? 'marginBottom' : 'marginTop']:12 }}>{etiqueta}</div>;
  return <div ref={ref} style={{ position:'absolute', left:x, top:y, zIndex:41, width:'max-content', maxWidth:KW - 2 * CINE_SEG, transform:`translate(-50%,-50%) translateY(${e.y * 0.3}px)`, opacity:e.o, textAlign:'center' }}>
    {etiqueta && antes && rot}
    <div style={{ font:`800 ${Math.round(tam * 0.62)}px/0.95 ${KF.texto}`, color:CINE.texto, letterSpacing:'-.01em', whiteSpace:'nowrap' }}>{prefijo}{kformato(v, dec)}{sufijo}</div>
    {etiqueta && !antes && rot}
  </div>;
}
// Cronómetro: letrero legible que respeta a los demás letreros.
function Cronometro({ T, at, until, inicio = 0, factor = 1, x = KW / 2, y = 300, etiqueta }) {
  const ref = useSeguro();
  if (!kvisible(T, at, until)) return null;
  const e = kentrada(T, at, until, 'fundido'), q = Math.max(0, inicio + (T - at) * factor), f2 = (n) => String(n).padStart(2, '0');
  return <div ref={ref} style={{ position:'absolute', left:x, top:y, zIndex:42, width:'max-content', transform:'translate(-50%,-50%)', opacity:e.o, textAlign:'center' }}>
    {etiqueta && <div style={{ font:`800 30px/1.2 ${KF.texto}`, color:CINE.acento, marginBottom:8 }}>{etiqueta}</div>}
    <div style={{ display:'inline-block', font:`700 64px/1.15 ${KF.mono}`, color:CINE.texto, background:'rgba(10,15,28,.82)', border:'3px solid rgba(223,231,255,.8)', borderRadius:14, padding:'4px 22px' }}>{f2(Math.floor(q / 3600))}:{f2(Math.floor(q / 60) % 60)}:{f2(Math.floor(q) % 60)}</div>
  </div>;
}
const CapituloKit = window.Capitulo;
function Capitulo(p) { const y = p.y == null ? 330 : p.y; return CapituloKit({ ...p, y, x: y < 280 ? Math.max(p.x || 0, CINE_SEG + 100) : Math.max(p.x || 0, CINE_SEG) }); }

function Medidor({ T, at, until, valor, etiqueta, texto, x = CINE_SEG, y = 450, ancho = 888, color = KC.mint }) {
  const ref = useSeguro();
  if (!kvisible(T, at, until)) return null;
  const e = kentrada(T, at, until, 'sube'), v = kclamp(typeof valor === 'function' ? valor(T) : valor, 0, 1);
  const w = Math.min(ancho, KW - 2 * CINE_SEG), X = kclamp(x, CINE_SEG, KW - CINE_SEG - w);
  return <div ref={ref} style={{ position:'absolute', left:X, top:y, width:w, zIndex:42, opacity:e.o, transform:`translateY(${e.y * 0.5}px)` }}>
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
  return <div data-cine-cierre="1" style={{ position:'absolute', inset:0, zIndex:60, background:`rgba(8,9,12,${0.86 * osc})` }}>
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
const cineTintaPos = new WeakMap(), cineTintaHecha = new WeakMap(), CINE_LEAF = 'path,circle,ellipse,rect,line,polyline,polygon,text';
const CINE_INKRGB = 'rgb(223, 231, 255)';
function cineTinta() {
  const raiz = document.querySelector('[data-om-exportable-video-with-duration-secs]'); if (!raiz) return;
  const hojas = [...raiz.querySelectorAll(CINE_LEAF)].filter((el) => !el.closest('defs,clipPath,mask,pattern'));
  const info = new Array(hojas.length);
  const dato = (j) => {   // qué pinta la hoja j (se calcula una vez por cuadro y solo si hace falta)
    if (info[j] !== undefined) return info[j];
    const h = hojas[j]; if (h.tagName === 'text') return (info[j] = null);
    const q = getComputedStyle(h);
    if (q.fill === CINE_INKRGB && q.stroke === 'none') return (info[j] = null);   // tinta lisa (ya aclarada): otra tinta encima es la misma figura, no un fondo claro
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
    const esTxt = el.tagName === 'text';
    if (previa === clave) {   // un texto que viaja (sube con su barra, entra desde afuera) se vuelve a decidir al llegar a su lugar
      if (!esTxt) return; const q = cineTintaPos.get(el), b = el.getBoundingClientRect(), f = raiz.getBoundingClientRect().width / 1080 || 1;
      if (!q || Math.hypot(b.left + b.width / 2 - q[0], b.top - q[1]) < 30 * f) return;
    }
    if (previa != null) { el.style.fill = ''; el.style.stroke = ''; if (esTxt) { el.style.strokeWidth = ''; el.style.paintOrder = ''; } }
    const cs = getComputedStyle(el), sInk = cs.stroke === CINE_INKRGB, fInk = cs.fill === CINE_INKRGB;
    if (!esTxt && !sInk && !fInk) { cineTintaHecha.set(el, clave); return; }
    const r = el.getBoundingClientRect(); if (r.width + r.height < 3) return;      // todavía no aparece: se decide después
    if (esTxt) {
      cineTintaPos.set(el, [r.left + r.width / 2, r.top]);
      const L = cineLum(cs.fill), y = r.top + r.height * 0.55;
      if (L != null) {
        const Bs = [0.06, 0.28, 0.5, 0.72, 0.94].map((q) => debajo(i, r.left + r.width * q, y)), claros = Bs.filter((b) => b != null && b > 0.5).length;
        if (claros === 5) { if (L > Math.min(...Bs) - 0.42) el.style.fill = CINE_TINTA; el.style.stroke = 'none'; }
        else { if (L < 0.4) el.style.fill = CINE.texto; if (!claros && Bs.every((b) => b == null || b < 0.3)) el.style.stroke = 'none';
          else if (claros) { el.style.stroke = CINE_TINTA; el.style.strokeWidth = Math.max(7, parseFloat(cs.strokeWidth) || 0) + 'px'; el.style.paintOrder = 'stroke'; } }   // mitad sobre claro y mitad sobre oscuro: borde oscuro
      }
    } else {
      let px = r.left + r.width / 2, py = r.top + r.height / 2;
      if (!fInk && el.getTotalLength) { try { const q = el.getPointAtLength(el.getTotalLength() * 0.5).matrixTransform(el.getScreenCTM()); px = q.x; py = q.y; } catch (e) {} }
      const own = sInk && !fInk && +cs.fillOpacity > 0.45 ? cineLum(cs.fill) : null, B = own != null ? null : debajo(i, px, py);
      const cf = own != null && own <= 0.2 ? cs.fill.match(/\d+/g) : null, calido = cf && +cf[0] > +cf[2] + 8;   // pelo, tierra, madera, boca: oscuros cálidos, con contorno oscuro (el azul noche de las tarjetas conserva su borde claro)
      if (sInk && (calido || own != null ? calido || own > 0.2 : B != null && B > 0.34)) el.style.stroke = CINE_TINTA;
      if (fInk && B != null && B > 0.34) el.style.fill = CINE_TINTA;
      else if (fInk) { const R = raiz.getBoundingClientRect(); if (r.width > R.width * 0.92 && r.height > R.height * 0.4) el.style.fill = '#0a0f1c'; }   // sombra o fondo que cubre la pantalla: se queda oscuro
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
    if (el.closest('[data-cine-cierre]')) return;   // logo y nombre del cierre: siempre claros sobre su fondo oscuro
    if (el.dataset.cineSeg) { cineRecorre(el, raiz, CINE_SEG - 26); return; }
    if (cineTintaHecha.has(el) && cineTintaHecha.get(el) === el.style.color) return;
    if (![...el.childNodes].some((n) => n.nodeType === 3 && n.nodeValue.trim())) return;
    { const c = getComputedStyle(el); if (c.position === 'absolute' && c.whiteSpace === 'nowrap' && !el.closest('[data-cine-fijo]')) { el.dataset.cineSeg = 1; cineRecorre(el, raiz, CINE_SEG - 26); }
      if (!el.closest('[data-cine-fijo]')) minimo(el, c, 1); }
    const L = cineLum(getComputedStyle(el).color); if (L == null) return;
    let B = null, img = false;
    const re = el.getBoundingClientRect(), mx = re.left + re.width / 2, my = re.top + re.height / 2;
    for (let q = el; q && q !== raiz && B == null; q = q.parentElement) { if (q !== el) { const rq = q.getBoundingClientRect(); if (rq.width > 0 && (my < rq.top || my > rq.bottom || mx < rq.left || mx > rq.right)) continue; }   // un letrero que cuelga fuera de su caja no está sobre ella
      const c = getComputedStyle(q); if (c.backgroundImage !== 'none' && q !== el.closest('[data-cine-fondo]')) { img = !q.dataset.cineFijo && !/radial-gradient\(90% 60%/.test(c.backgroundImage); if (img) break; } B = cineLum(c.backgroundColor); }
    if (!img) {
      if (B == null) { const r = el.getBoundingClientRect(); if (r.width < 2) return; B = debajo(hojas.length, r.left + r.width / 2, r.top + r.height / 2, el.closest('[data-cine-esc]')); if (B == null) B = 0.06; }
      if (L < 0.3 && B < 0.3) el.style.color = CINE.texto; else if (L < 0.46 && B < 0.2) el.style.color = '#b9c2d8'; else if (L > 0.72 && B > 0.72) el.style.color = CINE_TINTA;
    }
    cineTintaHecha.set(el, el.style.color);
  });
}

window.CabezaPerfil = CabezaPerfil;
if (EscalaFijaKit) window.EscalaFija = EscalaFija;
// Personita del kit químico (ícono liso): grande (s ≥ 1.4) se vuelve una persona con cara; chica (pictogramas de conteo) se queda igual.
if (window.Personita && !window.Personita.cine) { const vieja = window.Personita;
  window.Personita = (q) => ((q.s == null ? 1 : q.s) >= 1.4 ? <CineBusto x={q.x} y={q.y + 8 * q.s} s={q.s * 0.62} color={q.color || CINE.texto} seed={Math.abs(Math.round((q.x || 0) / 37 + (q.y || 0) / 53)) % 5} piel={CINE_PIELES[Math.abs(Math.round((q.x || 0) / 29)) % 4]} gesto="normal" o={q.o == null ? 1 : q.o} /> : vieja(q));
  window.Personita.cine = true; }
Object.assign(window, { CineCara, CineBusto, CINE_PIELES, CineBrazo, Cronometro, CineMano, CinePersona, ManoCelular, CaraPerfil, Chip, Etiqueta, Etq, EtqC, EtqD, NumeroGigante, Capitulo, Medidor, CierreMarca, CINE_REF, CINE_SEG, useSeguro, cineTinta });
Object.assign(window, CINE_ESCENAS, CINE_MUNDOS, { CINE, CINE_OPC, cineMix, CineCtx, FondoMarca, FondoLunares, Sticker, RobertF, Subtitulo, Robert, MarcaAgua, TarjetaEstudio, MitoTachado, Escala, BarraEscala });
