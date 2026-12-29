# Costo · ia-11 foto de noche en 3D
Lectura de `get_session` (29 dic, 3:53 am de México): **5.66 USD** (`usage.cost_usd`, estimación, no factura). Salida 97,498 tokens · caché leída 6,065,284 · caché escrita 351,779. No se comprobó si incluye al subagente.
- Cálculos en GitHub: 1 (~12 min). Revisión externa: 1, sobre cuadros fijos. ElevenLabs: nada.
- Final: 3096 cuadros, 64.5 s, sin repetidos; los «saltos» del control son el primer disparo (18.0 s) y la rejilla que tiembla (45.3–47.5 s), a propósito. −10.7 LUFS, pico −1.2 dB. sha256 `bb4b39895c99dd1786d5c1e61401795eba7a39fab41490896fd10e80a395ada8`
## Piezas para reutilizar (`src/`)
- `mundos.h`: `Calle` (callejón mexicano de noche: papel picado, faroles, bugambilia, macetas, iglesia) y su gato atigrado sentado; `retrato` convierte cualquier escena 3D en foto o textura.
- `com.h`: `Tex3` (textura a color), `toma`/`grano` (ruido de foto que baja al promediar), `Mano` (de ia-10).
- `celu.h`: `Celu` (celular en mano por los dos lados, con pantalla de cámara, tomas que salen, temblor y barrido), `Pila` (mosaicos que se acomodan).
- `dentro.h`: `Modulo` (cámara de celular en corte con lentes y rayos), `Pix` (sensor con microlentes y pozos), `Placa` (celular abierto con chips).
- `ideas.h`: `Ondas`, `Muro` (5,000 fotos), `Reja` (pixeles que se llenan), `Red` (red neuronal que cruza una foto).
